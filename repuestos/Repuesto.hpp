#ifndef REPUESTO_HPP
#define REPUESTO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

class Repuesto {
private:
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo);

    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool isEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    bool setCodigo(const char* nuevoCodigo);
    bool setNombre(const char* nuevoNombre);
    bool setMarca(const char* nuevaMarca);
    bool setPrecio(float nuevoPrecio);
    bool setStock(int nuevoStock);
    bool setStockMinimo(int nuevoStockMinimo);

    // Operaciones de inventario sobre el propio registro
    bool agregarStock(int cantidad);
    bool descontarStock(int cantidad);
    bool tieneStockBajo() const;

    // Requeridos por GestorArchivos
    void setId(int nuevoId);
    void setEliminado(bool estado);
    void setFechaCreacion(time_t fecha);
    void setFechaUltimaModificacion(time_t fecha);

    bool esValido() const;
    static constexpr size_t tamano() { return sizeof(Repuesto); }
};

static_assert(std::is_trivially_copyable<Repuesto>::value,
              "Repuesto debe poder escribirse byte a byte");
static_assert(sizeof(Repuesto) == 208,
              "El tamano de Repuesto debe ser identico al del Proyecto 2 (208 bytes)");

#endif // REPUESTO_HPP