#ifndef ORDEN_SERVICIO_HPP
#define ORDEN_SERVICIO_HPP

#include "DetalleOrden.hpp"
#include <ctime>
#include <cstddef>
#include <type_traits>

enum ResultadoLineaOrden {
    LINEA_OK = 0,
    LINEA_DATOS_INVALIDOS = 1,
    LINEA_LIMITE_ALCANZADO = 2,
    LINEA_NO_ENCONTRADA = 3,
    LINEA_ORDEN_NO_ABIERTA = 4
};

class OrdenServicio {
private:
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12]; // "ABIERTA", "CERRADA", "ANULADA"
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden detalles[15];
    int numDetalles;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    static constexpr int MAX_DETALLES = 15;

    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, const char* fechaApertura,
                  int kilometrajeIngreso, float manoObra, const char* descripcionFalla);

    // Getters (const)
    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int getKilometrajeIngreso() const;
    float getManoObra() const;
    int getNumDetalles() const;
    DetalleOrden getDetalle(int indice) const;
    bool isEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // Setters con validacion
    bool setIdVehiculo(int nuevoIdVehiculo);
    bool setIdMecanico(int nuevoIdMecanico);
    bool setFechaApertura(const char* nuevaFecha);
    bool setFechaCierre(const char* nuevaFecha);
    bool setEstado(const char* nuevoEstado);
    bool setDescripcionFalla(const char* nuevaDescripcion);
    bool setKilometrajeIngreso(int nuevoKm);
    bool setManoObra(float nuevaManoObra);

    // Reglas encapsuladas de las lineas de detalle (Seccion 3.3)
    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;
    int buscarIndiceRepuesto(int idRepuesto) const;
    ResultadoLineaOrden agregarOAcumularDetalle(int idRepuesto, int cantidad, float precioUnitario);
    ResultadoLineaOrden quitarDetalle(int idRepuesto, int& cantidadDevuelta);
    double calcularTotalRepuestos() const;
    double calcularTotalGeneral() const;

    // Requeridos por GestorArchivos
    void setId(int nuevoId);
    void setEliminado(bool estado);
    void setFechaCreacion(time_t fecha);
    void setFechaUltimaModificacion(time_t fecha);

    bool esValida() const;
    static constexpr size_t tamano() { return sizeof(OrdenServicio); }
};

static_assert(std::is_trivially_copyable<OrdenServicio>::value,
              "OrdenServicio debe poder escribirse byte a byte");
static_assert(sizeof(OrdenServicio) == 464,
              "El tamano de OrdenServicio debe ser identico al del Proyecto 2 (464 bytes)");

#endif // ORDEN_SERVICIO_HPP