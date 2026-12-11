#include "Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"

Repuesto::Repuesto() {
    id = 0;
    codigo[0] = '\0';
    nombre[0] = '\0';
    marca[0] = '\0';
    precio = 0.0f;
    stock = 0;
    stockMinimo = 0;
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Repuesto::Repuesto(const char* codigoIn, const char* nombreIn, const char* marcaIn,
                   float precioIn, int stockIn, int stockMinimoIn) : Repuesto() {
    setCodigo(codigoIn);
    setNombre(nombreIn);
    setMarca(marcaIn);
    setPrecio(precioIn);
    setStock(stockIn);
    setStockMinimo(stockMinimoIn);
}

int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::isEliminado() const { return eliminado; }
time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Repuesto::setCodigo(const char* nuevoCodigo) {
    if (!Validaciones::noEstaVacio(nuevoCodigo)) return false;
    Formatos::copiarCadenaSegura(codigo, nuevoCodigo, sizeof(codigo));
    Formatos::aMayusculasInPlace(codigo);
    return true;
}

bool Repuesto::setNombre(const char* nuevoNombre) {
    if (!Validaciones::noEstaVacio(nuevoNombre)) return false;
    Formatos::copiarCadenaSegura(nombre, nuevoNombre, sizeof(nombre));
    return true;
}

bool Repuesto::setMarca(const char* nuevaMarca) {
    if (!Validaciones::noEstaVacio(nuevaMarca)) return false;
    Formatos::copiarCadenaSegura(marca, nuevaMarca, sizeof(marca));
    return true;
}

bool Repuesto::setPrecio(float nuevoPrecio) {
    if (nuevoPrecio <= 0.0f) return false;
    precio = nuevoPrecio;
    return true;
}

bool Repuesto::setStock(int nuevoStock) {
    if (nuevoStock < 0) return false;
    stock = nuevoStock;
    return true;
}

bool Repuesto::setStockMinimo(int nuevoStockMinimo) {
    if (nuevoStockMinimo < 0) return false;
    stockMinimo = nuevoStockMinimo;
    return true;
}

bool Repuesto::agregarStock(int cantidad) {
    if (cantidad <= 0) return false;
    stock += cantidad;
    return true;
}

bool Repuesto::descontarStock(int cantidad) {
    if (cantidad <= 0 || stock < cantidad) return false;
    stock -= cantidad;
    return true;
}

bool Repuesto::tieneStockBajo() const {
    return stock <= stockMinimo;
}

void Repuesto::setId(int nuevoId) { id = nuevoId; }
void Repuesto::setEliminado(bool estado) { eliminado = estado; }
void Repuesto::setFechaCreacion(time_t fecha) { fechaCreacion = fecha; }
void Repuesto::setFechaUltimaModificacion(time_t fecha) { fechaUltimaModificacion = fecha; }

bool Repuesto::esValido() const {
    return Validaciones::noEstaVacio(codigo) &&
           Validaciones::noEstaVacio(nombre) &&
           precio > 0.0f &&
           stock >= 0 &&
           stockMinimo >= 0;
}