#include "DetalleOrden.hpp"

DetalleOrden::DetalleOrden() {
    idRepuesto = 0;
    cantidad = 0;
    precioUnitario = 0.0f;
}

DetalleOrden::DetalleOrden(int idRepuestoIn, int cantidadIn, float precioUnitarioIn) : DetalleOrden() {
    setIdRepuesto(idRepuestoIn);
    setCantidad(cantidadIn);
    setPrecioUnitario(precioUnitarioIn);
}

int DetalleOrden::getIdRepuesto() const { return idRepuesto; }
int DetalleOrden::getCantidad() const { return cantidad; }
float DetalleOrden::getPrecioUnitario() const { return precioUnitario; }

bool DetalleOrden::setIdRepuesto(int nuevoId) {
    if (nuevoId <= 0) return false;
    idRepuesto = nuevoId;
    return true;
}

bool DetalleOrden::setCantidad(int nuevaCantidad) {
    if (nuevaCantidad <= 0) return false;
    cantidad = nuevaCantidad;
    return true;
}

bool DetalleOrden::setPrecioUnitario(float nuevoPrecio) {
    if (nuevoPrecio <= 0.0f) return false;
    precioUnitario = nuevoPrecio;
    return true;
}

bool DetalleOrden::agregarCantidad(int extra) {
    if (extra <= 0) return false;
    cantidad += extra;
    return true;
}

double DetalleOrden::calcularSubtotal() const {
    return static_cast<double>(cantidad) * static_cast<double>(precioUnitario);
}

bool DetalleOrden::esValido() const {
    return idRepuesto > 0 && cantidad > 0 && precioUnitario > 0.0f;
}