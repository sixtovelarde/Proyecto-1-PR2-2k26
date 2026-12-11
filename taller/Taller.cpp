#include "Taller.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"

Taller::Taller() {
    nombre[0] = '\0';
    rif[0] = '\0';
    direccion[0] = '\0';
    telefono[0] = '\0';
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Taller::Taller(const char* nombreIn, const char* rifIn, const char* direccionIn, const char* telefonoIn) : Taller() {
    setNombre(nombreIn);
    setRif(rifIn);
    setDireccion(direccionIn);
    setTelefono(telefonoIn);
}

const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
time_t Taller::getFechaCreacion() const { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Taller::setNombre(const char* nuevoNombre) {
    if (!Validaciones::noEstaVacio(nuevoNombre)) return false;
    Formatos::copiarCadenaSegura(nombre, nuevoNombre, sizeof(nombre));
    return true;
}

bool Taller::setRif(const char* nuevoRif) {
    if (!Validaciones::noEstaVacio(nuevoRif)) return false;
    Formatos::copiarCadenaSegura(rif, nuevoRif, sizeof(rif));
    Formatos::aMayusculasInPlace(rif);
    return true;
}

bool Taller::setDireccion(const char* nuevaDireccion) {
    if (!Validaciones::noEstaVacio(nuevaDireccion)) return false;
    Formatos::copiarCadenaSegura(direccion, nuevaDireccion, sizeof(direccion));
    return true;
}

bool Taller::setTelefono(const char* nuevoTelefono) {
    if (!Validaciones::esTelefonoValido(nuevoTelefono)) return false;
    Formatos::copiarCadenaSegura(telefono, nuevoTelefono, sizeof(telefono));
    return true;
}

void Taller::setFechaCreacion(time_t fecha) { fechaCreacion = fecha; }
void Taller::setFechaUltimaModificacion(time_t fecha) { fechaUltimaModificacion = fecha; }

bool Taller::esValido() const {
    return Validaciones::noEstaVacio(nombre) &&
           Validaciones::noEstaVacio(rif) &&
           Validaciones::noEstaVacio(direccion) &&
           Validaciones::esTelefonoValido(telefono);
}