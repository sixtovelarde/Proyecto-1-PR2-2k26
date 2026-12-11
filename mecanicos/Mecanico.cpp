#include "Mecanico.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Mecanico::Mecanico() {
    id = 0;
    nombre[0] = '\0';
    cedula[0] = '\0';
    especialidad[0] = '\0';
    fechaIngreso[0] = '\0';
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Mecanico::Mecanico(const char* nombreIn, const char* cedulaIn, const char* especialidadIn, const char* fechaIngresoIn) : Mecanico() {
    setNombre(nombreIn);
    setCedula(cedulaIn);
    setEspecialidad(especialidadIn);
    setFechaIngreso(fechaIngresoIn);
}

int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::isEliminado() const { return eliminado; }
time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Mecanico::esEspecialidadValida(const char* esp) {
    if (esp == nullptr) return false;
    return std::strcmp(esp, "MOTOR") == 0 ||
           std::strcmp(esp, "FRENOS") == 0 ||
           std::strcmp(esp, "ELECTRICIDAD") == 0 ||
           std::strcmp(esp, "SUSPENSION") == 0 ||
           std::strcmp(esp, "GENERAL") == 0;
}

bool Mecanico::setNombre(const char* nuevoNombre) {
    if (!Validaciones::noEstaVacio(nuevoNombre)) return false;
    Formatos::copiarCadenaSegura(nombre, nuevoNombre, sizeof(nombre));
    return true;
}

bool Mecanico::setCedula(const char* nuevaCedula) {
    if (!Validaciones::esCedulaValida(nuevaCedula)) return false;
    Formatos::copiarCadenaSegura(cedula, nuevaCedula, sizeof(cedula));
    return true;
}

bool Mecanico::setEspecialidad(const char* nuevaEspecialidad) {
    if (nuevaEspecialidad == nullptr) return false;
    char temp[20]{};
    Formatos::copiarCadenaSegura(temp, nuevaEspecialidad, sizeof(temp));
    Formatos::aMayusculasInPlace(temp);
    if (!esEspecialidadValida(temp)) return false;
    Formatos::copiarCadenaSegura(especialidad, temp, sizeof(especialidad));
    return true;
}

bool Mecanico::setFechaIngreso(const char* nuevaFecha) {
    if (!Validaciones::esFechaValida(nuevaFecha)) return false;
    Formatos::copiarCadenaSegura(fechaIngreso, nuevaFecha, sizeof(fechaIngreso));
    return true;
}

void Mecanico::setId(int nuevoId) { id = nuevoId; }
void Mecanico::setEliminado(bool estado) { eliminado = estado; }
void Mecanico::setFechaCreacion(time_t fecha) { fechaCreacion = fecha; }
void Mecanico::setFechaUltimaModificacion(time_t fecha) { fechaUltimaModificacion = fecha; }

bool Mecanico::esValido() const {
    return Validaciones::noEstaVacio(nombre) &&
           Validaciones::esCedulaValida(cedula) &&
           esEspecialidadValida(especialidad) &&
           Validaciones::esFechaValida(fechaIngreso);
}