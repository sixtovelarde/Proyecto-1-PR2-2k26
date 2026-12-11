#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include <string>

// Declaraciones anticipadas (Section 7: evitar includes innecesarios en .hpp)
class Vehiculo;
class Mecanico;
class Repuesto;
class OrdenServicio;

class Interfaz {
private:
    const char* carpetaDatos;
    const char* rutaTaller;
    const char* rutaVehiculos;
    const char* rutaMecanicos;
    const char* rutaRepuestos;
    const char* rutaOrdenes;

    static constexpr int MAX_RESULTADOS = 20;
    static constexpr int TOP_REPUESTOS = 10;

    // Lectura segura de opciones de menu y entradas basicas
    int leerOpcionMenu() const;
    bool leerEntero(const char* etiqueta, int& valor) const;
    bool leerFlotante(const char* etiqueta, float& valor) const;

    // Configuracion inicial y menu principal
    void configurarTallerInicial();
    void menuGestionVehiculos();
    void menuGestionMecanicos();
    void menuGestionRepuestos();
    void menuGestionOrdenes();
    void menuReportes();
    void menuMantenimiento();

    // Submenus de Vehiculos
    void mostrarVehiculo(const Vehiculo& v) const;
    void menuRegistrarVehiculo();
    void menuBuscarVehiculoPorID();
    void menuBuscarVehiculoPorPlaca();
    void menuBuscarVehiculoPorPropietario();
    void menuListarVehiculos();
    void menuActualizarVehiculo();
    void menuEliminarVehiculo();

    // Submenus de Mecanicos
    void mostrarMecanico(const Mecanico& m) const;
    void menuRegistrarMecanico();
    void menuBuscarMecanicoPorID();
    void menuListarMecanicos();
    void menuDarDeBajaMecanico();

    // Submenus de Repuestos
    void mostrarRepuesto(const Repuesto& r) const;
    void menuRegistrarRepuesto();
    void menuBuscarRepuestoPorID();
    void menuBuscarRepuestoPorCodigo();
    void menuBuscarRepuestoPorNombre();
    void menuListarRepuestosActivos();
    void menuEntradaMercancia();
    void menuCambiarPrecioRepuesto();
    void menuEliminarRepuesto();

    // Submenus de Ordenes
    void obtenerNombresOrden(int idVehiculo, int idMecanico, std::string& nombreVeh, std::string& nombreMec) const;
    void mostrarOrden(const OrdenServicio& o) const;
    void menuAbrirOrden();
    void menuAgregarRepuestoAOrden();
    void menuQuitarRepuestoDeOrden();
    void menuCerrarOrden();
    void menuAnularOrden();
    void menuBuscarOrdenPorID();
    void menuListarOrdenesPorEstado();
    void menuConsultarHistorialVehiculo();

    // Reportes y Mantenimiento
    void menuReporteHistorialVehiculo();
    void menuReporteTopRepuestos();
    void menuReporteFacturacionMecanicos();
    void verificarIntegridad();
    void crearBackup();

public:
    Interfaz(const char* carpetaDatos,
             const char* rutaTaller,
             const char* rutaVehiculos,
             const char* rutaMecanicos,
             const char* rutaRepuestos,
             const char* rutaOrdenes);

    void ejecutar();
};

#endif // INTERFAZ_HPP