#include "persistencia/GestorArchivos.hpp"
#include "interfaz/Interfaz.hpp"
#include <iostream>

int main() {
    const char* CARPETA_DATOS  = "datos";
    const char* RUTA_TALLER    = "datos/taller.bin";
    const char* RUTA_VEHICULOS = "datos/vehiculos.bin";
    const char* RUTA_MECANICOS = "datos/mecanicos.bin";
    const char* RUTA_REPUESTOS = "datos/repuestos.bin";
    const char* RUTA_ORDENES   = "datos/ordenes.bin";

    GestorArchivos::asegurarCarpeta(CARPETA_DATOS);

    bool creadoVeh = false, creadoMec = false, creadoRep = false, creadoOrd = false;
    if (!GestorArchivos::inicializarArchivo(RUTA_VEHICULOS, creadoVeh) ||
        !GestorArchivos::inicializarArchivo(RUTA_MECANICOS, creadoMec) ||
        !GestorArchivos::inicializarArchivo(RUTA_REPUESTOS, creadoRep) ||
        !GestorArchivos::inicializarArchivo(RUTA_ORDENES, creadoOrd)) {
        std::cerr << "ERROR: No se pudieron inicializar los archivos binarios en " << CARPETA_DATOS << ".\n";
        return 1;
    }

    Interfaz app(CARPETA_DATOS, RUTA_TALLER, RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES);
    app.ejecutar();
    return 0;
}