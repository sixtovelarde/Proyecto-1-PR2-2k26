#ifndef OPERACIONES_REPUESTOS_HPP
#define OPERACIONES_REPUESTOS_HPP

#include "Repuesto.hpp"
#include "../persistencia/ArchivoHeader.hpp"

enum ResultadoRegistroRepuesto {
    REP_REG_OK = 0,
    REP_REG_DATOS_INVALIDOS = 1,
    REP_REG_CODIGO_DUPLICADO = 2,
    REP_REG_ERROR_ARCHIVO = 3
};

enum ResultadoEliminarRepuesto {
    REP_ELIM_OK = 0,
    REP_ELIM_NO_EXISTE = 1,
    REP_ELIM_YA_ELIMINADO = 2,
    REP_ELIM_EN_USO_EN_ORDEN = 3,
    REP_ELIM_ERROR_ARCHIVO = 4
};

class OperacionesRepuestos {
public:
    OperacionesRepuestos() = delete;

    static bool existeCodigoActivo(const char* rutaRepuestos, const char* codigo);
    static ResultadoRegistroRepuesto registrar(const char* rutaRepuestos, Repuesto& repuesto, int& idGenerado);
    static EstadoLecturaRegistro buscarPorID(const char* rutaRepuestos, int id, Repuesto& salida, long long* offsetUsado = nullptr);
    static EstadoLecturaRegistro buscarPorCodigo(const char* rutaRepuestos, const char* codigo, Repuesto& salida);
    static int buscarPorNombre(const char* rutaRepuestos, const char* subcadena, Repuesto resultados[], int maxResultados, bool& hayMas);
    static int listarActivos(const char* rutaRepuestos, Repuesto resultados[], int maxResultados, bool& hayMas);
    static bool registrarEntradaMercancia(const char* rutaRepuestos, int idRepuesto, int cantidad);
    static bool cambiarPrecio(const char* rutaRepuestos, int idRepuesto, float nuevoPrecio);
    static ResultadoEliminarRepuesto eliminar(const char* rutaRepuestos, const char* rutaOrdenes, int id);
};

#endif // OPERACIONES_REPUESTOS_HPP