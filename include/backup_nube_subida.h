#pragma once
#include <string>
#include <filesystem>
#include <optional>
#include "errores.h"
#include "config_compartida.h"
namespace fs = std::filesystem;

enum class ResultadoBackupNubeEnum {
    EXITO,
    COMPLETADO_CON_ERRORES,
    FALLIDO
};

struct ResultadoBackupNube {
    ResultadoBackupNubeEnum resultado_backup;
    std::optional<CausaBackup> causa;
};

//subida
std::string iniciarSesion(const std::string& trozo, const std::string& token);

void continuarSecion(const std::string& sessionId, const size_t& offset, const std::string& trozo, const std::string& token);

void finalizarSesion(const std::string& sessionId, const size_t& offset, const std::string& dirrecion,
const std::string& trozo, const std::string& token);

void subirArchivoStreaming(const std::string& ruta, const std::string& rutaRemota, const std::string& token);

ResultadoBackupNube ejecutarBackupNube(const ConfigBackupNube& config);