#include "comandos_backup_nube.h"
#include "backup_nube_listado.h"
#include "backup_nube_subida.h"
#include "logger.h"
#include "errores.h"
#include "comandos_auxiliar.h"
#include "backup_nube_auxiliar_dropbox.h"
#include <vector>

std::string mostrarListadoComando(const ConfigBackupNube& config) {
    try {
        std::vector<ArchivoRemoto> listado = listaArchivosRemotos(config);
        std::string mensaje;

        for (const auto& archivo : listado) {
            mensaje += "\nNombre: " + archivo.nombre + "\n" +
                "Ruta: " + archivo.ruta + "\n" +
                "Carpeta: " + std::to_string(archivo.esCarpeta ) + "\n";
        }
        return mensaje;
    }
    catch (const ErrorBackupAPI& e) {
        if (e.codigoHTTP == 401) {
            std::string token_nuvo = renovarAccessToken(config.refresh_token, config.clienteID, config.clienteSecret);
            actualizarToken(token_nuvo);
            logInfo("Se a actualizado el token", "sentinel.log");
            return "Se a actualizado el token, vuelva a intentarlo";
        }
        else {
            logError("Ocurrio un error con el API del backup a la nube al intentar conseguir el listado de archivos remotos: "
            + std::string(e.what()), "sentinel.log");
            return "Ocurrio un error con el API del backup a la nube al intentar conseguir el listado de archivos remotos: "
                + std::string(e.what());
        }
    }
    catch (const ErrorBackupRED& e) {
        logError("Ocurrio un error con la peticion al servidor al intentar conseguir el listado de archivos remotos: "
            + std::string(e.what()),"sentinel.log");
        return "Ocurrio un error con la peticion al servidor al intentar conseguir el listado de archivos remotos: "
            + std::string(e.what());
    }
}

std::string mensajeResultadoBackupNube(const ResultadoBackupNube& resultado) {
    std::string mensaje;
    if (resultado.resultado_backup == ResultadoBackupNubeEnum::EXITO) {
        mensaje = "El backup se a realizado con exito con la configuración establecida";
    }else if (resultado.resultado_backup == ResultadoBackupNubeEnum::FALLIDO) {
        if (resultado.causa.has_value()) {
            if (resultado.causa == CausaBackup::CONFIG_INVALIDA) {
                mensaje = "EL backup a fallado debido a que la configuración actual es invalida";
            }else if (resultado.causa == CausaBackup::CARPETA_NO_EXISTE) {
                mensaje = "El backup a fallado debido a que hay una carpeta inexistente en la lista de carpetas a copiar";
            }else if (resultado.causa == CausaBackup::DESCONOCIDA) {
                mensaje = "El backup a fallado debido a una causa desconocida";
            }
        }else {
            mensaje = "El backup a dado resultado fallido y no se a encontrado una causa registrada";
        }
    }else if (resultado.resultado_backup == ResultadoBackupNubeEnum::COMPLETADO_CON_ERRORES) {
        mensaje = "El backup se a finalizado con errores, revise los logs para información detallada";
    }
    return mensaje;
}