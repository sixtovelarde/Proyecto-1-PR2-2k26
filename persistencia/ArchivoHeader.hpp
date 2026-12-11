#ifndef ARCHIVO_HEADER_HPP
#define ARCHIVO_HEADER_HPP

#include <type_traits>

struct ArchivoHeader {
    int cantidadRegistros; // Total historico (incluye eliminados logicamente)
    int proximoID;         // Siguiente ID a asignar
    int registrosActivos;  // Registros con eliminado == false
    int version;           // Version del formato (iniciar en 1)
};

static_assert(std::is_trivially_copyable<ArchivoHeader>::value, "ArchivoHeader debe ser trivialmente copiable");
static_assert(sizeof(ArchivoHeader) == 16, "ArchivoHeader debe medir exactamente 16 bytes");

enum EstadoLecturaRegistro {
    REGISTRO_ENCONTRADO = 0,
    REGISTRO_NO_EXISTE = 1,
    REGISTRO_ELIMINADO = 2,
    REGISTRO_ERROR_ARCHIVO = 3
};

#endif // ARCHIVO_HEADER_HPP