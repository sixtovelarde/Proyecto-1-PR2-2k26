#include "OperacionesRepuestos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

bool OperacionesRepuestos::existeCodigoActivo(const char* rutaRepuestos, const char* codigo) {
    char codigoNorm[20]{};
    Formatos::copiarCadenaSegura(codigoNorm, codigo, sizeof(codigoNorm));
    Formatos::aMayusculasInPlace(codigoNorm);

    bool encontrado = false;
    GestorArchivos::recorrerRegistros<Repuesto>(rutaRepuestos, [&](const Repuesto& r) {
        if (!r.isEliminado() && std::strcmp(r.getCodigo(), codigoNorm) == 0) {
            encontrado = true;
            return false;
        }
        return true;
    });
    return encontrado;
}

ResultadoRegistroRepuesto OperacionesRepuestos::registrar(const char* rutaRepuestos, Repuesto& repuesto, int& idGenerado) {
    if (!repuesto.esValido()) {
        return REP_REG_DATOS_INVALIDOS;
    }
    if (existeCodigoActivo(rutaRepuestos, repuesto.getCodigo())) {
        return REP_REG_CODIGO_DUPLICADO;
    }
    if (!GestorArchivos::guardar<Repuesto>(rutaRepuestos, repuesto)) {
        return REP_REG_ERROR_ARCHIVO;
    }
    idGenerado = repuesto.getId();
    return REP_REG_OK;
}

EstadoLecturaRegistro OperacionesRepuestos::buscarPorID(const char* rutaRepuestos, int id, Repuesto& salida, long long* offsetUsado) {
    return GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, id, salida, offsetUsado);
}

EstadoLecturaRegistro OperacionesRepuestos::buscarPorCodigo(const char* rutaRepuestos, const char* codigo, Repuesto& salida) {
    char codigoNorm[20]{};
    Formatos::copiarCadenaSegura(codigoNorm, codigo, sizeof(codigoNorm));
    Formatos::aMayusculasInPlace(codigoNorm);

    bool encontroActivo = false;
    bool encontroEliminado = false;
    Repuesto ultimoEliminado{};

    bool ok = GestorArchivos::recorrerRegistros<Repuesto>(rutaRepuestos, [&](const Repuesto& r) {
        if (std::strcmp(r.getCodigo(), codigoNorm) == 0) {
            if (!r.isEliminado()) {
                salida = r;
                encontroActivo = true;
                return false;
            }
            encontroEliminado = true;
            ultimoEliminado = r;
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

int OperacionesRepuestos::buscarPorNombre(const char* rutaRepuestos, const char* subcadena, Repuesto resultados[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<Repuesto>(rutaRepuestos, [&](const Repuesto& r) {
        if (!r.isEliminado() && Formatos::contieneSubcadenaIgnoreCase(r.getNombre(), subcadena)) {
            if (encontrados < maxResultados) {
                resultados[encontrados++] = r;
            } else {
                hayMas = true;
            }
        }
        return true;
    });

    return ok ? encontrados : -1;
}

int OperacionesRepuestos::listarActivos(const char* rutaRepuestos, Repuesto resultados[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<Repuesto>(rutaRepuestos, [&](const Repuesto& r) {
        if (!r.isEliminado()) {
            if (encontrados < maxResultados) {
                resultados[encontrados++] = r;
            } else {
                hayMas = true;
            }
        }
        return true;
    });

    return ok ? encontrados : -1;
}

bool OperacionesRepuestos::registrarEntradaMercancia(const char* rutaRepuestos, int idRepuesto, int cantidad) {
    Repuesto actual{};
    if (GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRepuesto, actual) != REGISTRO_ENCONTRADO) {
        return false;
    }
    if (!actual.agregarStock(cantidad)) return false;
    return GestorArchivos::sobrescribir<Repuesto>(rutaRepuestos, actual);
}

bool OperacionesRepuestos::cambiarPrecio(const char* rutaRepuestos, int idRepuesto, float nuevoPrecio) {
    Repuesto actual{};
    if (GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRepuesto, actual) != REGISTRO_ENCONTRADO) {
        return false;
    }
    if (!actual.setPrecio(nuevoPrecio)) return false;
    return GestorArchivos::sobrescribir<Repuesto>(rutaRepuestos, actual);
}

ResultadoEliminarRepuesto OperacionesRepuestos::eliminar(const char* rutaRepuestos, const char* /*rutaOrdenes*/, int id) {
    Repuesto actual{};
    EstadoLecturaRegistro est = GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, id, actual);
    if (est == REGISTRO_ERROR_ARCHIVO) return REP_ELIM_ERROR_ARCHIVO;
    if (est == REGISTRO_NO_EXISTE) return REP_ELIM_NO_EXISTE;
    if (est == REGISTRO_ELIMINADO) return REP_ELIM_YA_ELIMINADO;

    // Nota: En el Paso 5 conectaremos aqui OperacionesOrdenes::repuestoEstaEnAlgunaOrden(rutaOrdenes, id)

    if (!GestorArchivos::marcarEliminado<Repuesto>(rutaRepuestos, id)) {
        return REP_ELIM_ERROR_ARCHIVO;
    }
    return REP_ELIM_OK;
}