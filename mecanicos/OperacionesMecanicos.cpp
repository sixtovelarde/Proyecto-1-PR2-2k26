#include "OperacionesMecanicos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include <cstring>

bool OperacionesMecanicos::existeCedula(const char* rutaMecanicos, const char* cedula) {
    bool encontrada = false;
    GestorArchivos::recorrerRegistros<Mecanico>(rutaMecanicos, [&](const Mecanico& m) {
        if (std::strcmp(m.getCedula(), cedula) == 0) {
            encontrada = true;
            return false;
        }
        return true;
    });
    return encontrada;
}

ResultadoRegistroMecanico OperacionesMecanicos::registrar(const char* rutaMecanicos, Mecanico& mecanico, int& idGenerado) {
    if (!mecanico.esValido()) {
        return MEC_REG_DATOS_INVALIDOS;
    }
    if (existeCedula(rutaMecanicos, mecanico.getCedula())) {
        return MEC_REG_CEDULA_DUPLICADA;
    }
    if (!GestorArchivos::guardar<Mecanico>(rutaMecanicos, mecanico)) {
        return MEC_REG_ERROR_ARCHIVO;
    }
    idGenerado = mecanico.getId();
    return MEC_REG_OK;
}

EstadoLecturaRegistro OperacionesMecanicos::buscarPorID(const char* rutaMecanicos, int id, Mecanico& salida, long long* offsetUsado) {
    return GestorArchivos::leerPorID<Mecanico>(rutaMecanicos, id, salida, offsetUsado);
}

int OperacionesMecanicos::listarTodos(const char* rutaMecanicos, Mecanico resultados[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<Mecanico>(rutaMecanicos, [&](const Mecanico& m) {
        if (encontrados < maxResultados) {
            resultados[encontrados++] = m;
        } else {
            hayMas = true;
        }
        return true;
    });

    return ok ? encontrados : -1;
}

ResultadoBajaMecanico OperacionesMecanicos::darDeBaja(const char* rutaMecanicos, const char* /*rutaOrdenes*/, int id) {
    Mecanico actual{};
    EstadoLecturaRegistro est = GestorArchivos::leerPorID<Mecanico>(rutaMecanicos, id, actual);
    if (est == REGISTRO_ERROR_ARCHIVO) return MEC_BAJA_ERROR_ARCHIVO;
    if (est == REGISTRO_NO_EXISTE) return MEC_BAJA_NO_EXISTE;
    if (est == REGISTRO_ELIMINADO) return MEC_BAJA_YA_ELIMINADO;

    //Nota: En el Paso 5 conectaremos aqui OperacionesOrdenes::contarOrdenesAbiertasMecanico(rutaOrdenes, id)

    if (!GestorArchivos::marcarEliminado<Mecanico>(rutaMecanicos, id)) {
        return MEC_BAJA_ERROR_ARCHIVO;
    }
    return MEC_BAJA_OK;
}