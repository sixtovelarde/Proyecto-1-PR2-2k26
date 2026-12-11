#include "OperacionesVehiculos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>
#include "../ordenes/OperacionesOrdenes.hpp"
bool OperacionesVehiculos::existePlacaActiva(const char* rutaVehiculos, const char* placa) {
    char placaNorm[10]{};
    Formatos::copiarCadenaSegura(placaNorm, placa, sizeof(placaNorm));
    Formatos::aMayusculasInPlace(placaNorm);

    bool encontrada = false;
    GestorArchivos::recorrerRegistros<Vehiculo>(rutaVehiculos, [&](const Vehiculo& v) {
        if (!v.isEliminado() && std::strcmp(v.getPlaca(), placaNorm) == 0) {
            encontrada = true;
            return false; // Detener recorrido
        }
        return true;
    });
    return encontrada;
}

ResultadoRegistroVehiculo OperacionesVehiculos::registrar(const char* rutaVehiculos, Vehiculo& vehiculo, int& idGenerado) {
    if (!vehiculo.esValido()) {
        return REG_VEH_DATOS_INVALIDOS;
    }
    if (existePlacaActiva(rutaVehiculos, vehiculo.getPlaca())) {
        return REG_VEH_PLACA_DUPLICADA;
    }
    if (!GestorArchivos::guardar<Vehiculo>(rutaVehiculos, vehiculo)) {
        return REG_VEH_ERROR_ARCHIVO;
    }
    idGenerado = vehiculo.getId();
    return REG_VEH_OK;
}

EstadoLecturaRegistro OperacionesVehiculos::buscarPorID(const char* rutaVehiculos, int id, Vehiculo& salida, long long* offsetUsado) {
    return GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, id, salida, offsetUsado);
}

EstadoLecturaRegistro OperacionesVehiculos::buscarPorPlaca(const char* rutaVehiculos, const char* placa, Vehiculo& salida) {
    char placaNorm[10]{};
    Formatos::copiarCadenaSegura(placaNorm, placa, sizeof(placaNorm));
    Formatos::aMayusculasInPlace(placaNorm);

    bool encontroActivo = false;
    bool encontroEliminado = false;
    Vehiculo ultimoEliminado{};

    bool ok = GestorArchivos::recorrerRegistros<Vehiculo>(rutaVehiculos, [&](const Vehiculo& v) {
        if (std::strcmp(v.getPlaca(), placaNorm) == 0) {
            if (!v.isEliminado()) {
                salida = v;
                encontroActivo = true;
                return false;
            }
            encontroEliminado = true;
            ultimoEliminado = v;
        }
        return true;
    });

    if (!ok) return REGISTRO_ERROR_ARCHIVO;
    if (encontroActivo) return REGISTRO_ENCONTRADO;
    if (encontroEliminado) {
        salida = ultimoEliminado;
        return REGISTRO_ELIMINADO;
    }
    return REGISTRO_NO_EXISTE;
}

int OperacionesVehiculos::buscarPorPropietario(const char* rutaVehiculos, const char* subcadena, Vehiculo resultados[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<Vehiculo>(rutaVehiculos, [&](const Vehiculo& v) {
        if (!v.isEliminado() && Formatos::contieneSubcadenaIgnoreCase(v.getNombrePropietario(), subcadena)) {
            if (encontrados < maxResultados) {
                resultados[encontrados++] = v;
            } else {
                hayMas = true;
            }
        }
        return true;
    });

    return ok ? encontrados : -1;
}

int OperacionesVehiculos::listarActivos(const char* rutaVehiculos, Vehiculo resultados[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<Vehiculo>(rutaVehiculos, [&](const Vehiculo& v) {
        if (!v.isEliminado()) {
            if (encontrados < maxResultados) {
                resultados[encontrados++] = v;
            } else {
                hayMas = true;
            }
        }
        return true;
    });

    return ok ? encontrados : -1;
}

bool OperacionesVehiculos::actualizar(const char* rutaVehiculos, int id, const char* marca, const char* modelo, int anio,
                                      const char* propietario, const char* cedula, const char* telefono) {
    Vehiculo actual{};
    if (GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, id, actual) != REGISTRO_ENCONTRADO) {
        return false;
    }

    // Cada setter valida su propio dato y conserva el valor anterior si falla
    if (!actual.setMarca(marca)) return false;
    if (!actual.setModelo(modelo)) return false;
    if (!actual.setAnio(anio)) return false;
    if (!actual.setNombrePropietario(propietario)) return false;
    if (!actual.setCedulaPropietario(cedula)) return false;
    if (!actual.setTelefonoPropietario(telefono)) return false;

    return GestorArchivos::sobrescribir<Vehiculo>(rutaVehiculos, actual);
}

ResultadoEliminarVehiculo OperacionesVehiculos::eliminar(const char* rutaVehiculos, const char* rutaOrdenes, int id) {
    Vehiculo actual{};
    EstadoLecturaRegistro est = GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, id, actual);
    if (est == REGISTRO_ERROR_ARCHIVO) return ELIM_VEH_ERROR_ARCHIVO;
    if (est == REGISTRO_NO_EXISTE) return ELIM_VEH_NO_EXISTE;
    if (est == REGISTRO_ELIMINADO) return ELIM_VEH_YA_ELIMINADO;

    bool errorOrdenes = false;
    if (OperacionesOrdenes::vehiculoTieneOrdenes(rutaOrdenes, id, errorOrdenes)) {
        return ELIM_VEH_TIENE_ORDENES;
    }
    if (errorOrdenes) return ELIM_VEH_ERROR_ARCHIVO;

    if (!GestorArchivos::marcarEliminado<Vehiculo>(rutaVehiculos, id)) {
        return ELIM_VEH_ERROR_ARCHIVO;
    }
    return ELIM_VEH_OK;
}