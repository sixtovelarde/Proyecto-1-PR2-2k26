#ifndef OPERACIONES_MECANICOS_HPP
#define OPERACIONES_MECANICOS_HPP

#include "Mecanico.hpp"
#include "../persistencia/ArchivoHeader.hpp"

enum ResultadoRegistroMecanico {
    MEC_REG_OK = 0,
    MEC_REG_DATOS_INVALIDOS = 1,
    MEC_REG_CEDULA_DUPLICADA = 2,
    MEC_REG_ERROR_ARCHIVO = 3
};

enum ResultadoBajaMecanico {
    MEC_BAJA_OK = 0,
    MEC_BAJA_NO_EXISTE = 1,
    MEC_BAJA_YA_ELIMINADO = 2,
    MEC_BAJA_TIENE_ORDENES_ABIERTAS = 3,
    MEC_BAJA_ERROR_ARCHIVO = 4
};

class OperacionesMecanicos {
public:
    OperacionesMecanicos() = delete;

    static bool existeCedula(const char* rutaMecanicos, const char* cedula);
    static ResultadoRegistroMecanico registrar(const char* rutaMecanicos, Mecanico& mecanico, int& idGenerado);
    static EstadoLecturaRegistro buscarPorID(const char* rutaMecanicos, int id, Mecanico& salida, long long* offsetUsado = nullptr);
    static int listarTodos(const char* rutaMecanicos, Mecanico resultados[], int maxResultados, bool& hayMas);
    static ResultadoBajaMecanico darDeBaja(const char* rutaMecanicos, const char* rutaOrdenes, int id);
};

#endif // OPERACIONES_MECANICOS_HPP