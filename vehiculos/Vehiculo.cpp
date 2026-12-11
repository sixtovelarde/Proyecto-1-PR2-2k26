#include "Vehiculo.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Vehiculo::Vehiculo() {
    id = 0;
    placa[0] = '\0';
    marca[0] = '\0';
    modelo[0] = '\0';
    anio = 0;
    kilometraje = 0;
    nombrePropietario[0] = '\0';
    cedulaPropietario[0] = '\0';
    telefonoPropietario[0] = '\0';
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Vehiculo::Vehiculo(const char* placaIn, const char* marcaIn, const char* modeloIn, int anioIn,
                   int kilometrajeIn, const char* nombrePropIn,
                   const char* cedulaPropIn, const char* telefonoPropIn) : Vehiculo() {
    if (Validaciones::esPlacaValida(placaIn)) {
        Formatos::copiarCadenaSegura(placa, placaIn, sizeof(placa));
        Formatos::aMayusculasInPlace(placa);
    }
    setMarca(marcaIn);
    setModelo(modeloIn);
    setAnio(anioIn);
    setKilometraje(kilometrajeIn);
    setNombrePropietario(nombrePropIn);
    setCedulaPropietario(cedulaPropIn);
    setTelefonoPropietario(telefonoPropIn);
}

int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::isEliminado() const { return eliminado; }
time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Vehiculo::setMarca(const char* nuevaMarca) {
    if (!Validaciones::noEstaVacio(nuevaMarca)) return false;
    Formatos::copiarCadenaSegura(marca, nuevaMarca, sizeof(marca));
    return true;
}

bool Vehiculo::setModelo(const char* nuevoModelo) {
    if (!Validaciones::noEstaVacio(nuevoModelo)) return false;
    Formatos::copiarCadenaSegura(modelo, nuevoModelo, sizeof(modelo));
    return true;
}

bool Vehiculo::setAnio(int nuevoAnio) {
    if (!Validaciones::esRangoAnioValido(nuevoAnio)) return false;
    anio = nuevoAnio;
    return true;
}

bool Vehiculo::setKilometraje(int nuevoKilometraje) {
    if (nuevoKilometraje < 0 || nuevoKilometraje < kilometraje) return false;
    kilometraje = nuevoKilometraje;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* nuevoNombre) {
    if (!Validaciones::noEstaVacio(nuevoNombre)) return false;
    Formatos::copiarCadenaSegura(nombrePropietario, nuevoNombre, sizeof(nombrePropietario));
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* nuevaCedula) {
    if (!Validaciones::esCedulaValida(nuevaCedula)) return false;
    Formatos::copiarCadenaSegura(cedulaPropietario, nuevaCedula, sizeof(cedulaPropietario));
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* nuevoTelefono) {
    if (!Validaciones::esTelefonoValido(nuevoTelefono)) return false;
    Formatos::copiarCadenaSegura(telefonoPropietario, nuevoTelefono, sizeof(telefonoPropietario));
    return true;
}

void Vehiculo::setId(int nuevoId) { id = nuevoId; }
void Vehiculo::setEliminado(bool estado) { eliminado = estado; }
void Vehiculo::setFechaCreacion(time_t fecha) { fechaCreacion = fecha; }
void Vehiculo::setFechaUltimaModificacion(time_t fecha) { fechaUltimaModificacion = fecha; }

bool Vehiculo::esValido() const {
    return Validaciones::esPlacaValida(placa) &&
           Validaciones::noEstaVacio(marca) &&
           Validaciones::noEstaVacio(modelo) &&
           Validaciones::esRangoAnioValido(anio) &&
           kilometraje >= 0 &&
           Validaciones::noEstaVacio(nombrePropietario) &&
           Validaciones::esCedulaValida(cedulaPropietario) &&
           Validaciones::esTelefonoValido(telefonoPropietario);
}