#ifndef DETALLE_ORDEN_HPP
#define DETALLE_ORDEN_HPP

#include <cstddef>
#include <type_traits>

class DetalleOrden {
private:
    int idRepuesto;
    int cantidad;
    float precioUnitario;

public:
    DetalleOrden();
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);

    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;

    bool setIdRepuesto(int nuevoId);
    bool setCantidad(int nuevaCantidad);
    bool setPrecioUnitario(float nuevoPrecio);

    bool agregarCantidad(int extra);
    double calcularSubtotal() const;
    bool esValido() const;

    static constexpr size_t tamano() { return sizeof(DetalleOrden); }
};

static_assert(std::is_trivially_copyable<DetalleOrden>::value,
              "DetalleOrden debe poder escribirse byte a byte");
static_assert(sizeof(DetalleOrden) == 12,
              "El tamano de DetalleOrden debe ser identico al del Proyecto 2 (12 bytes)");

#endif // DETALLE_ORDEN_HPP