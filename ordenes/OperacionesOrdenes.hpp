#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP

#include "OrdenServicio.hpp"
#include "../persistencia/ArchivoHeader.hpp"
#include <cstddef>

constexpr int MAX_ORDENES_ABIERTAS_MECANICO = 3;

struct ConsumoRepuestoReporte {
    int idRepuesto;
    char codigo[20];
    char nombre[100];
    long long unidadesConsumidas;
};

struct FacturacionMecanicoReporte {
    int idMecanico;
    char nombre[100];
    bool dadoDeBaja;
    int ordenesCerradas;
    double totalManoObra;
    double totalRepuestos;
};

enum ResultadoAbrirOrden {
    ORD_ABRIR_OK = 0,
    ORD_ABRIR_VEHICULO_INVALIDO = 1,
    ORD_ABRIR_VEHICULO_TIENE_ABIERTA = 2,
    ORD_ABRIR_MECANICO_INVALIDO = 3,
    ORD_ABRIR_MECANICO_SATURADO = 4,
    ORD_ABRIR_KM_INVALIDO = 5,
    ORD_ABRIR_DATOS_INVALIDOS = 6,
    ORD_ABRIR_ERROR_ARCHIVO = 7
};

enum ResultadoOperacionOrden {
    ORD_OP_OK = 0,
    ORD_OP_NO_EXISTE = 1,
    ORD_OP_ESTADO_INVALIDO = 2,
    ORD_OP_REPUESTO_INVALIDO = 3,
    ORD_OP_SIN_STOCK = 4,
    ORD_OP_LIMITE_DETALLES = 5,
    ORD_OP_NO_ENCONTRADO_EN_ORDEN = 6,
    ORD_OP_DATOS_INVALIDOS = 7,
    ORD_OP_ERROR_ARCHIVO = 8
};

class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    // Consultas de integridad referencial para otros dominios
    static bool vehiculoTieneOrdenes(const char* rutaOrdenes, int idVehiculo, bool& errorArchivo);
    static bool vehiculoTieneOrdenAbierta(const char* rutaOrdenes, int idVehiculo, bool& errorArchivo);
    static int contarOrdenesAbiertasMecanico(const char* rutaOrdenes, int idMecanico, bool& errorArchivo);
    static bool repuestoEstaEnAlgunaOrden(const char* rutaOrdenes, int idRepuesto, bool& errorArchivo);

    // Operaciones compuestas de ordenes
    static ResultadoAbrirOrden abrirOrden(
        const char* rutaOrdenes, const char* rutaVehiculos, const char* rutaMecanicos,
        int idVehiculo, int idMecanico, const char* fechaApertura,
        int kilometrajeIngreso, float manoObra, const char* descripcionFalla,
        int& idGenerado
    );
    static ResultadoOperacionOrden agregarRepuesto(
        const char* rutaOrdenes, const char* rutaRepuestos,
        int idOrden, int idRepuesto, int cantidad
    );
    static ResultadoOperacionOrden quitarRepuesto(
        const char* rutaOrdenes, const char* rutaRepuestos,
        int idOrden, int idRepuesto
    );
    static ResultadoOperacionOrden cerrarOrden(
        const char* rutaOrdenes, int idOrden, const char* fechaCierre, float manoObra
    );
    static ResultadoOperacionOrden anularOrden(
        const char* rutaOrdenes, const char* rutaRepuestos, int idOrden
    );

    // Consultas y reportes
    static EstadoLecturaRegistro buscarPorID(const char* rutaOrdenes, int id, OrdenServicio& salida, long long* offsetUsado = nullptr);
    static int listarPorEstado(const char* rutaOrdenes, const char* estadoFiltro, OrdenServicio resultados[], int maxResultados, bool& hayMas);
    static int consultarHistorialVehiculo(const char* rutaOrdenes, int idVehiculo, OrdenServicio resultados[], int maxResultados, bool& hayMas);
    static int calcularTopRepuestosConsumidos(const char* rutaOrdenes, const char* rutaRepuestos, ConsumoRepuestoReporte topSalida[], int maxTop);
    static int calcularFacturacionPorMecanico(const char* rutaMecanicos, const char* rutaOrdenes, FacturacionMecanicoReporte salida[], int maxResultados, bool& hayMas);
    static bool crearBackup(const char* carpetaDatos, char* nombreCarpetaGenerada, size_t tamNombre);
};

#endif // OPERACIONES_ORDENES_HPP