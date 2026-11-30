#include <gtest/gtest.h>
#include "comandos_backup_nube.h"
#include "backup_nube_subida.h"

//Test respuesta a la funcion ejecutarBackupNube
struct RespuestaEspetada {
    std::string nombre;
    std::string mensaje_esperado;
    ResultadoBackupNube dado;
};

class RespuestaResultadoBackupNubeTest
    : public ::testing::TestWithParam<RespuestaEspetada> {
};

TEST_P(RespuestaResultadoBackupNubeTest, respuestas) {
    const auto& respuesta = GetParam();

    EXPECT_EQ(mensajeResultadoBackupNube(respuesta.dado),respuesta.mensaje_esperado);
}

INSTANTIATE_TEST_SUITE_P(
    CasosIgnorar,
    RespuestaResultadoBackupNubeTest,
    ::testing::Values(
        RespuestaEspetada{
            "RespuestaExitosa",
            "El backup se a realizado con exito con la configuración establecida",
            {ResultadoBackupNubeEnum::EXITO, std::nullopt}
        },
        RespuestaEspetada{
            "RespuestaFallidoCarpetaInexistente",
            "El backup a fallado debido a que hay una carpeta inexistente en la lista de carpetas a copiar",
            {ResultadoBackupNubeEnum::FALLIDO, CausaBackup::CARPETA_NO_EXISTE}
        },
        RespuestaEspetada{
            "RespuestaFallidoConfiguracionesNoValidas",
            "EL backup a fallado debido a que la configuración actual es invalida",
            {ResultadoBackupNubeEnum::FALLIDO, CausaBackup::CONFIG_INVALIDA}
        },
        RespuestaEspetada{
            "RespuestaCompletadoConErrores",
            "El backup se a finalizado con errores, revise los logs para información detallada",
            {ResultadoBackupNubeEnum::COMPLETADO_CON_ERRORES, std::nullopt}
        },
        RespuestaEspetada{
            "RespuestaFallidoSinCausa",
            "El backup a dado resultado fallido y no se a encontrado una causa registrada",
            {ResultadoBackupNubeEnum::FALLIDO, std::nullopt}
        },
        RespuestaEspetada{
            "RespuestaFallidoDesconocido",
             "El backup a fallado debido a una causa desconocida",
            {ResultadoBackupNubeEnum::FALLIDO, CausaBackup::DESCONOCIDA}
        }
    ),
    [](const testing::TestParamInfo<RespuestaEspetada>& info) {
        return info.param.nombre;
    }
);