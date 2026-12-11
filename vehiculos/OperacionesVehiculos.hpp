#ifndef OPERACIONES_VEHICULOS_HPP
#define OPERACIONES_VEHICULOS_HPP

#include "Vehiculo.hpp"
#include "../persistencia/ArchivoHeader.hpp"

enum ResultadoRegistroVehiculo {
    REG_VEH_OK = 0,
    REG_VEH_DATOS_INVALIDOS = 1,
    REG_VEH_PLACA_DUPLICADA = 2,
    REG_VEH_ERROR_ARCHIVO = 3
};

enum ResultadoEliminarVehiculo {
    ELIM_VEH_OK = 0,
    ELIM_VEH_NO_EXISTE = 1,
    ELIM_VEH_YA_ELIMINADO = 2,
    ELIM_VEH_TIENE_ORDENES = 3,
    ELIM_VEH_ERROR_ARCHIVO = 4
};

class OperacionesVehiculos {
public:
    OperacionesVehiculos() = delete;

    static bool existePlacaActiva(const char* rutaVehiculos, const char* placa);
    static ResultadoRegistroVehiculo registrar(const char* rutaVehiculos, Vehiculo& vehiculo, int& idGenerado);
    static EstadoLecturaRegistro buscarPorID(const char* rutaVehiculos, int id, Vehiculo& salida, long long* offsetUsado = nullptr);
    static EstadoLecturaRegistro buscarPorPlaca(const char* rutaVehiculos, const char* placa, Vehiculo& salida);
    static int buscarPorPropietario(const char* rutaVehiculos, const char* subcadena, Vehiculo resultados[], int maxResultados, bool& hayMas);
    static int listarActivos(const char* rutaVehiculos, Vehiculo resultados[], int maxResultados, bool& hayMas);
    static bool actualizar(const char* rutaVehiculos, int id, const char* marca, const char* modelo, int anio,
                           const char* propietario, const char* cedula, const char* telefono);
    static ResultadoEliminarVehiculo eliminar(const char* rutaVehiculos, const char* rutaOrdenes, int id);
};

#endif // OPERACIONES_VEHICULOS_HPP