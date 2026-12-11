#include "Interfaz.hpp"
#include "../taller/Taller.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Validaciones.hpp"
#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

Interfaz::Interfaz(const char* carpetaDatosIn,
                   const char* rutaTallerIn,
                   const char* rutaVehiculosIn,
                   const char* rutaMecanicosIn,
                   const char* rutaRepuestosIn,
                   const char* rutaOrdenesIn)
    : carpetaDatos(carpetaDatosIn),
      rutaTaller(rutaTallerIn),
      rutaVehiculos(rutaVehiculosIn),
      rutaMecanicos(rutaMecanicosIn),
      rutaRepuestos(rutaRepuestosIn),
      rutaOrdenes(rutaOrdenesIn) {}

int Interfaz::leerOpcionMenu() const {
    string entrada;
    getline(cin >> ws, entrada);

    int opcion = -1;
    if (!Validaciones::esEnteroNoNegativo(entrada, opcion)) {
        cout << "Error: seleccione una opcion numerica valida del menu.\n";
        return -1;
    }
    return opcion;
}

bool Interfaz::leerEntero(const char* etiqueta, int& valor) const {
    cout << etiqueta;
    string entrada;
    getline(cin >> ws, entrada);
    if (!Validaciones::esEnteroNoNegativo(entrada, valor)) {
        return false;
    }
    return true;
}

bool Interfaz::leerFlotante(const char* etiqueta, float& valor) const {
    cout << etiqueta;
    string entrada;
    getline(cin >> ws, entrada);
    try {
        size_t pos = 0;
        valor = stof(entrada, &pos);
        while (pos < entrada.size() && isspace(static_cast<unsigned char>(entrada[pos]))) {
            pos++;
        }
        return pos == entrada.size();
    } catch (...) {
        return false;
    }
}

void Interfaz::ejecutar() {
    Taller t{};
    if (!GestorArchivos::leerUnico<Taller>(rutaTaller, t)) {
        configurarTallerInicial();
    } else {
        cout << "Taller cargado: " << t.getNombre() << " (RIF: " << t.getRif() << ")\n";
    }

    int opcion = -1;
    do {
        cout << "\n=== SISTEMA DE GESTION DE TALLER ===\n";
        cout << "1. Gestion de Vehiculos\n";
        cout << "2. Gestion de Mecanicos\n";
        cout << "3. Inventario de Repuestos\n";
        cout << "4. Ordenes de Servicio\n";
        cout << "5. Reportes\n";
        cout << "6. Mantenimiento y Respaldo\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";

        opcion = leerOpcionMenu();
        if (opcion == -1) continue;

        switch (opcion) {
            case 1: menuGestionVehiculos(); break;
            case 2: menuGestionMecanicos(); break;
            case 3: menuGestionRepuestos(); break;
            case 4: menuGestionOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 0: cout << "Saliendo del sistema...\n"; break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opcion != 0);
}

void Interfaz::configurarTallerInicial() {
    char nombre[100]{};
    char rif[20]{};
    char direccion[200]{};
    char telefono[20]{};

    cout << "\n--- CONFIGURACION INICIAL DEL TALLER ---\n";
    cout << "Nombre del taller: ";
    cin.getline(nombre, sizeof(nombre));
    if (!Validaciones::noEstaVacio(nombre)) {
        std::strcpy(nombre, "Autoservicio El Lago");
    }
    cout << "RIF: ";
    cin.getline(rif, sizeof(rif));
    cout << "Direccion: ";
    cin.getline(direccion, sizeof(direccion));
    cout << "Telefono: ";
    cin.getline(telefono, sizeof(telefono));

    Taller t(nombre, rif, direccion, telefono);
    if (!t.esValido() || !GestorArchivos::guardarUnico<Taller>(rutaTaller, t)) {
        cout << "ERROR: No se pudo guardar la configuracion del taller en " << rutaTaller << ".\n";
    }
}

// ============================================================================
// VEHICULOS
// ============================================================================

void Interfaz::mostrarVehiculo(const Vehiculo& v) const {
    cout << "\n--- Datos del Vehiculo ---\n";
    cout << "ID: " << v.getId() << " | Placa: " << v.getPlaca() << "\n";
    cout << "Marca/Modelo: " << v.getMarca() << " " << v.getModelo() << " (" << v.getAnio() << ")\n";
    cout << "Kilometraje: " << v.getKilometraje() << " km\n";
    cout << "Propietario: " << v.getNombrePropietario()
         << " | CI: " << v.getCedulaPropietario()
         << " | Tel: " << v.getTelefonoPropietario() << "\n";
    cout << "--------------------------\n";
}

void Interfaz::menuRegistrarVehiculo() {
    char placa[10]{}, marca[50]{}, modelo[50]{};
    char propietario[100]{}, cedula[20]{}, telefono[20]{};
    int anio = 0, km = 0;

    cout << "\n--- REGISTRAR NUEVO VEHICULO ---\n";
    cout << "Placa: ";
    cin.getline(placa, sizeof(placa));
    cout << "Marca: ";
    cin.getline(marca, sizeof(marca));
    cout << "Modelo: ";
    cin.getline(modelo, sizeof(modelo));

    if (!leerEntero("Anio: ", anio)) {
        cout << "\nERROR: Anio invalido.\n";
        return;
    }
    if (!leerEntero("Kilometraje: ", km)) {
        cout << "\nERROR: Kilometraje invalido.\n";
        return;
    }

    cout << "Nombre del propietario: ";
    cin.getline(propietario, sizeof(propietario));
    cout << "Cedula del propietario: ";
    cin.getline(cedula, sizeof(cedula));
    cout << "Telefono del propietario: ";
    cin.getline(telefono, sizeof(telefono));

    Vehiculo nuevo(placa, marca, modelo, anio, km, propietario, cedula, telefono);
    int idCreado = 0;
    ResultadoRegistroVehiculo res = OperacionesVehiculos::registrar(rutaVehiculos, nuevo, idCreado);

    if (res == REG_VEH_OK) {
        cout << "\nEXITO: Vehiculo registrado con el ID " << idCreado << ".\n";
    } else if (res == REG_VEH_PLACA_DUPLICADA) {
        cout << "\nERROR: Ya existe un vehiculo activo con esa placa.\n";
    } else if (res == REG_VEH_DATOS_INVALIDOS) {
        cout << "\nERROR: Datos invalidos (verifique placa de 6-7 caracteres, anio 1950-2027, km >= 0 y datos del propietario).\n";
    } else {
        cout << "\nERROR: No se pudo abrir o escribir en " << rutaVehiculos << ".\n";
    }
}

void Interfaz::menuBuscarVehiculoPorID() {
    int idBusqueda = 0;
    if (!leerEntero("Ingrese el ID del vehiculo: ", idBusqueda)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    Vehiculo encontrado{};
    long long offset = 0;
    EstadoLecturaRegistro estado = OperacionesVehiculos::buscarPorID(rutaVehiculos, idBusqueda, encontrado, &offset);

    if (estado == REGISTRO_ENCONTRADO) {
        cout << "[DEBUG] Leido en byte offset: " << offset << "\n";
        mostrarVehiculo(encontrado);
    } else if (estado == REGISTRO_ELIMINADO) {
        cout << "AVISO: El vehiculo con ID " << idBusqueda << " fue eliminado logicamente.\n";
    } else if (estado == REGISTRO_NO_EXISTE) {
        cout << "Vehiculo con ID " << idBusqueda << " no existe.\n";
    } else {
        cout << "ERROR: Fallo al acceder a " << rutaVehiculos << ".\n";
    }
}

void Interfaz::menuBuscarVehiculoPorPlaca() {
    char placa[10]{};
    cout << "Ingrese la placa: ";
    cin.getline(placa, sizeof(placa));

    Vehiculo encontrado{};
    EstadoLecturaRegistro estado = OperacionesVehiculos::buscarPorPlaca(rutaVehiculos, placa, encontrado);

    if (estado == REGISTRO_ENCONTRADO) {
        mostrarVehiculo(encontrado);
    } else if (estado == REGISTRO_ELIMINADO) {
        cout << "AVISO: El vehiculo con placa '" << placa << "' corresponde a un registro eliminado.\n";
    } else if (estado == REGISTRO_NO_EXISTE) {
        cout << "Vehiculo con placa '" << placa << "' no encontrado.\n";
    } else {
        cout << "ERROR: Fallo al acceder a " << rutaVehiculos << ".\n";
    }
}

void Interfaz::menuBuscarVehiculoPorPropietario() {
    char sub[100]{};
    cout << "Ingrese subcadena del nombre del propietario: ";
    cin.getline(sub, sizeof(sub));

    Vehiculo resultados[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesVehiculos::buscarPorPropietario(rutaVehiculos, sub, resultados, MAX_RESULTADOS, hayMas);

    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaVehiculos << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "No se encontraron vehiculos activos con ese propietario.\n";
        return;
    }

    for (int i = 0; i < cant; i++) {
        mostrarVehiculo(resultados[i]);
    }
    if (hayMas) {
        cout << "AVISO: Hay mas resultados disponibles que superan el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuListarVehiculos() {
    Vehiculo lista[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesVehiculos::listarActivos(rutaVehiculos, lista, MAX_RESULTADOS, hayMas);

    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaVehiculos << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "No hay vehiculos activos registrados.\n";
        return;
    }

    cout << "\nID\tPlaca\t\tVehiculo\t\tAnio\tKm\tPropietario\n";
    cout << "---------------------------------------------------------------------------\n";
    for (int i = 0; i < cant; i++) {
        cout << lista[i].getId() << "\t" << lista[i].getPlaca() << "\t\t"
             << lista[i].getMarca() << " " << lista[i].getModelo() << "\t\t"
             << lista[i].getAnio() << "\t" << lista[i].getKilometraje() << "\t"
             << lista[i].getNombrePropietario() << "\n";
    }
    cout << "Mostrados: " << cant << "\n";
    if (hayMas) {
        cout << "AVISO: Existen mas vehiculos activos que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuActualizarVehiculo() {
    int id = 0;
    if (!leerEntero("ID del Vehiculo a actualizar: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    Vehiculo actual{};
    EstadoLecturaRegistro estado = OperacionesVehiculos::buscarPorID(rutaVehiculos, id, actual);
    if (estado == REGISTRO_ELIMINADO) {
        cout << "ERROR: El vehiculo #" << id << " esta eliminado logicamente y no puede actualizarse.\n";
        return;
    }
    if (estado != REGISTRO_ENCONTRADO) {
        cout << "ERROR: Vehiculo #" << id << " no existe.\n";
        return;
    }

    char marca[50]{}, modelo[50]{}, propietario[100]{}, cedula[20]{}, telefono[20]{};
    int anio = 0;

    cout << "Nueva Marca: ";
    cin.getline(marca, sizeof(marca));
    cout << "Nuevo Modelo: ";
    cin.getline(modelo, sizeof(modelo));
    if (!leerEntero("Nuevo Anio: ", anio)) {
        cout << "ERROR: Anio invalido.\n";
        return;
    }
    cout << "Nuevo Propietario: ";
    cin.getline(propietario, sizeof(propietario));
    cout << "Nueva Cedula: ";
    cin.getline(cedula, sizeof(cedula));
    cout << "Nuevo Telefono: ";
    cin.getline(telefono, sizeof(telefono));

    if (OperacionesVehiculos::actualizar(rutaVehiculos, id, marca, modelo, anio, propietario, cedula, telefono)) {
        cout << "EXITO: Vehiculo #" << id << " actualizado.\n";
    } else {
        cout << "ERROR: No se pudo actualizar el vehiculo #" << id << " (verifique los datos ingresados).\n";
    }
}

void Interfaz::menuEliminarVehiculo() {
    int id = 0;
    if (!leerEntero("ID del Vehiculo a eliminar: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    ResultadoEliminarVehiculo res = OperacionesVehiculos::eliminar(rutaVehiculos, rutaOrdenes, id);
    if (res == ELIM_VEH_OK) {
        cout << "EXITO: Vehiculo #" << id << " eliminado logicamente.\n";
    } else if (res == ELIM_VEH_NO_EXISTE) {
        cout << "ERROR: Vehiculo #" << id << " no existe.\n";
    } else if (res == ELIM_VEH_YA_ELIMINADO) {
        cout << "AVISO: Vehiculo #" << id << " ya estaba eliminado logicamente.\n";
    } else if (res == ELIM_VEH_TIENE_ORDENES) {
        cout << "ERROR: El vehiculo #" << id << " tiene ordenes registradas y no puede eliminarse.\n";
    } else {
        cout << "ERROR: Fallo al acceder a los archivos del sistema.\n";
    }
}

void Interfaz::menuGestionVehiculos() {
    int opc = -1;
    do {
        cout << "\n--- GESTION DE VEHICULOS ---\n";
        cout << "1. Registrar Vehiculo\n";
        cout << "2. Buscar Vehiculo por ID\n";
        cout << "3. Buscar Vehiculo por Placa\n";
        cout << "4. Buscar Vehiculo por Propietario\n";
        cout << "5. Listar Vehiculos Activos\n";
        cout << "6. Actualizar Vehiculo\n";
        cout << "7. Eliminar Vehiculo\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opc = leerOpcionMenu();
        if (opc == -1) continue;

        switch (opc) {
            case 1: menuRegistrarVehiculo(); break;
            case 2: menuBuscarVehiculoPorID(); break;
            case 3: menuBuscarVehiculoPorPlaca(); break;
            case 4: menuBuscarVehiculoPorPropietario(); break;
            case 5: menuListarVehiculos(); break;
            case 6: menuActualizarVehiculo(); break;
            case 7: menuEliminarVehiculo(); break;
            case 0: break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opc != 0);
}

// ============================================================================
// MECANICOS
// ============================================================================

void Interfaz::mostrarMecanico(const Mecanico& m) const {
    cout << "\n--- Datos del Mecanico ---\n";
    cout << "ID: " << m.getId() << " | Nombre: " << m.getNombre();
    if (m.isEliminado()) cout << " [BAJA]";
    cout << "\nCedula: " << m.getCedula() << " | Especialidad: " << m.getEspecialidad()
         << " | Ingreso: " << m.getFechaIngreso() << "\n";
    cout << "--------------------------\n";
}

void Interfaz::menuRegistrarMecanico() {
    char nombre[100]{}, cedula[20]{}, especialidad[20]{}, fechaIngreso[11]{};

    cout << "\n--- REGISTRAR MECANICO ---\n";
    cout << "Nombre: ";
    cin.getline(nombre, sizeof(nombre));
    cout << "Cedula: ";
    cin.getline(cedula, sizeof(cedula));
    cout << "Especialidad (MOTOR / FRENOS / ELECTRICIDAD / SUSPENSION / GENERAL): ";
    cin.getline(especialidad, sizeof(especialidad));
    cout << "Fecha de ingreso (YYYY-MM-DD): ";
    cin.getline(fechaIngreso, sizeof(fechaIngreso));

    Mecanico m(nombre, cedula, especialidad, fechaIngreso);
    int idGenerado = 0;
    ResultadoRegistroMecanico res = OperacionesMecanicos::registrar(rutaMecanicos, m, idGenerado);

    if (res == MEC_REG_OK) {
        cout << "EXITO: Mecanico registrado con ID " << idGenerado << ".\n";
    } else if (res == MEC_REG_CEDULA_DUPLICADA) {
        cout << "ERROR: Ya existe un mecanico con esa cedula.\n";
    } else if (res == MEC_REG_DATOS_INVALIDOS) {
        cout << "ERROR: Datos invalidos, fecha incorrecta o especialidad no permitida.\n";
    } else {
        cout << "ERROR: Fallo al acceder a " << rutaMecanicos << ".\n";
    }
}

void Interfaz::menuBuscarMecanicoPorID() {
    int id = 0;
    if (!leerEntero("Ingrese el ID del mecanico: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    Mecanico m{};
    long long offset = 0;
    EstadoLecturaRegistro estado = OperacionesMecanicos::buscarPorID(rutaMecanicos, id, m, &offset);
    if (estado == REGISTRO_ENCONTRADO) {
        cout << "[DEBUG] Leido en byte offset: " << offset << "\n";
        mostrarMecanico(m);
    } else if (estado == REGISTRO_ELIMINADO) {
        cout << "AVISO: El mecanico #" << id << " esta dado de baja.\n";
    } else if (estado == REGISTRO_NO_EXISTE) {
        cout << "Mecanico #" << id << " no existe.\n";
    } else {
        cout << "ERROR: Fallo al leer " << rutaMecanicos << ".\n";
    }
}

void Interfaz::menuListarMecanicos() {
    Mecanico lista[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesMecanicos::listarTodos(rutaMecanicos, lista, MAX_RESULTADOS, hayMas);

    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaMecanicos << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "No hay mecanicos registrados.\n";
        return;
    }

    cout << "\nID\tNombre\t\t\tCedula\t\tEspecialidad\tOrd. Abiertas\tEstado\n";
    cout << "---------------------------------------------------------------------------------------\n";
    for (int i = 0; i < cant; i++) {
        bool errOrd = false;
        int abiertas = OperacionesOrdenes::contarOrdenesAbiertasMecanico(rutaOrdenes, lista[i].getId(), errOrd);
        cout << lista[i].getId() << "\t" << lista[i].getNombre() << "\t\t"
             << lista[i].getCedula() << "\t\t" << lista[i].getEspecialidad() << "\t"
             << abiertas << "\t\t" << (lista[i].isEliminado() ? "BAJA" : "ACTIVO") << "\n";
    }
    if (hayMas) {
        cout << "AVISO: Existen mas mecanicos que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuDarDeBajaMecanico() {
    int id = 0;
    if (!leerEntero("ID del Mecanico a dar de baja: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    ResultadoBajaMecanico res = OperacionesMecanicos::darDeBaja(rutaMecanicos, rutaOrdenes, id);
    if (res == MEC_BAJA_OK) {
        cout << "EXITO: Mecanico #" << id << " dado de baja logicamente.\n";
    } else if (res == MEC_BAJA_TIENE_ORDENES_ABIERTAS) {
        cout << "ERROR: No se puede dar de baja al mecanico #" << id << " porque tiene ordenes ABIERTAS.\n";
    } else if (res == MEC_BAJA_YA_ELIMINADO) {
        cout << "AVISO: El mecanico #" << id << " ya estaba dado de baja.\n";
    } else if (res == MEC_BAJA_NO_EXISTE) {
        cout << "ERROR: Mecanico #" << id << " no existe.\n";
    } else {
        cout << "ERROR: Fallo al acceder a los archivos.\n";
    }
}

void Interfaz::menuGestionMecanicos() {
    int opc = -1;
    do {
        cout << "\n--- GESTION DE MECANICOS ---\n";
        cout << "1. Registrar Mecanico\n";
        cout << "2. Buscar Mecanico por ID\n";
        cout << "3. Listar Todos los Mecanicos\n";
        cout << "4. Dar de Baja Mecanico\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opc = leerOpcionMenu();
        if (opc == -1) continue;

        switch (opc) {
            case 1: menuRegistrarMecanico(); break;
            case 2: menuBuscarMecanicoPorID(); break;
            case 3: menuListarMecanicos(); break;
            case 4: menuDarDeBajaMecanico(); break;
            case 0: break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opc != 0);
}

// ============================================================================
// REPUESTOS
// ============================================================================

void Interfaz::mostrarRepuesto(const Repuesto& r) const {
    cout << "\n--- Datos del Repuesto ---\n";
    cout << "ID: " << r.getId() << " | Codigo: " << r.getCodigo() << "\n";
    cout << "Nombre: " << r.getNombre() << " | Marca: " << r.getMarca() << "\n";
    cout << "Precio: " << r.getPrecio() << " | Stock: " << r.getStock()
         << " (Minimo: " << r.getStockMinimo() << ")";
    if (r.tieneStockBajo()) {
        cout << " [BAJO STOCK]";
    }
    cout << "\n--------------------------\n";
}

void Interfaz::menuRegistrarRepuesto() {
    char codigo[20]{}, nombre[100]{}, marca[50]{};
    float precio = 0.0f;
    int stock = 0, stockMinimo = 0;

    cout << "\n--- REGISTRAR REPUESTO ---\n";
    cout << "Codigo: ";
    cin.getline(codigo, sizeof(codigo));
    cout << "Nombre: ";
    cin.getline(nombre, sizeof(nombre));
    cout << "Marca: ";
    cin.getline(marca, sizeof(marca));

    if (!leerFlotante("Precio: ", precio)) {
        cout << "ERROR: Precio invalido.\n";
        return;
    }
    if (!leerEntero("Stock inicial: ", stock)) {
        cout << "ERROR: Stock invalido.\n";
        return;
    }
    if (!leerEntero("Stock minimo: ", stockMinimo)) {
        cout << "ERROR: Stock minimo invalido.\n";
        return;
    }

    Repuesto r(codigo, nombre, marca, precio, stock, stockMinimo);
    int idGenerado = 0;
    ResultadoRegistroRepuesto res = OperacionesRepuestos::registrar(rutaRepuestos, r, idGenerado);

    if (res == REP_REG_OK) {
        cout << "EXITO: Repuesto registrado con ID " << idGenerado << ".\n";
    } else if (res == REP_REG_CODIGO_DUPLICADO) {
        cout << "ERROR: Ya existe un repuesto activo con ese codigo.\n";
    } else if (res == REP_REG_DATOS_INVALIDOS) {
        cout << "ERROR: Datos invalidos (codigo/nombre no vacios, precio > 0, stock y minimo >= 0).\n";
    } else {
        cout << "ERROR: Fallo al acceder a " << rutaRepuestos << ".\n";
    }
}

void Interfaz::menuBuscarRepuestoPorID() {
    int id = 0;
    if (!leerEntero("Ingrese el ID del repuesto: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    Repuesto r{};
    long long offset = 0;
    EstadoLecturaRegistro estado = OperacionesRepuestos::buscarPorID(rutaRepuestos, id, r, &offset);
    if (estado == REGISTRO_ENCONTRADO) {
        cout << "[DEBUG] Leido en byte offset: " << offset << "\n";
        mostrarRepuesto(r);
    } else if (estado == REGISTRO_ELIMINADO) {
        cout << "AVISO: El repuesto #" << id << " fue eliminado logicamente.\n";
    } else if (estado == REGISTRO_NO_EXISTE) {
        cout << "Repuesto #" << id << " no existe.\n";
    } else {
        cout << "ERROR: Fallo al leer " << rutaRepuestos << ".\n";
    }
}

void Interfaz::menuBuscarRepuestoPorCodigo() {
    char codigo[20]{};
    cout << "Ingrese el codigo del repuesto: ";
    cin.getline(codigo, sizeof(codigo));

    Repuesto r{};
    EstadoLecturaRegistro estado = OperacionesRepuestos::buscarPorCodigo(rutaRepuestos, codigo, r);
    if (estado == REGISTRO_ENCONTRADO) {
        mostrarRepuesto(r);
    } else if (estado == REGISTRO_ELIMINADO) {
        cout << "AVISO: El repuesto con codigo '" << codigo << "' esta eliminado.\n";
    } else if (estado == REGISTRO_NO_EXISTE) {
        cout << "Repuesto con codigo '" << codigo << "' no encontrado.\n";
    } else {
        cout << "ERROR: Fallo al leer " << rutaRepuestos << ".\n";
    }
}

void Interfaz::menuBuscarRepuestoPorNombre() {
    char sub[100]{};
    cout << "Ingrese subcadena del nombre del repuesto: ";
    cin.getline(sub, sizeof(sub));

    Repuesto resultados[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesRepuestos::buscarPorNombre(rutaRepuestos, sub, resultados, MAX_RESULTADOS, hayMas);
    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaRepuestos << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "No se encontraron repuestos activos con ese nombre.\n";
        return;
    }
    for (int i = 0; i < cant; i++) {
        mostrarRepuesto(resultados[i]);
    }
    if (hayMas) {
        cout << "AVISO: Hay mas resultados que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuListarRepuestosActivos() {
    Repuesto lista[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesRepuestos::listarActivos(rutaRepuestos, lista, MAX_RESULTADOS, hayMas);
    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaRepuestos << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "No hay repuestos activos registrados.\n";
        return;
    }

    cout << "\nID\tCodigo\t\tNombre\t\t\tPrecio\tStock\tMin\tEstado Stock\n";
    cout << "--------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < cant; i++) {
        cout << lista[i].getId() << "\t" << lista[i].getCodigo() << "\t\t"
             << lista[i].getNombre() << "\t\t" << lista[i].getPrecio() << "\t"
             << lista[i].getStock() << "\t" << lista[i].getStockMinimo() << "\t"
             << (lista[i].tieneStockBajo() ? "[BAJO STOCK]" : "OK") << "\n";
    }
    if (hayMas) {
        cout << "AVISO: Existen mas repuestos activos que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuEntradaMercancia() {
    int id = 0, cantidad = 0;
    if (!leerEntero("ID del Repuesto: ", id) || !leerEntero("Cantidad a ingresar (> 0): ", cantidad)) {
        cout << "ERROR: Entrada numerica invalida.\n";
        return;
    }

    if (OperacionesRepuestos::registrarEntradaMercancia(rutaRepuestos, id, cantidad)) {
        cout << "EXITO: Entrada de mercancia registrada.\n";
    } else {
        cout << "ERROR: Verifique el ID del repuesto (activo) y que la cantidad sea mayor a 0.\n";
    }
}

void Interfaz::menuCambiarPrecioRepuesto() {
    int id = 0;
    float nuevoPrecio = 0.0f;
    if (!leerEntero("ID del Repuesto: ", id) || !leerFlotante("Nuevo precio (> 0): ", nuevoPrecio)) {
        cout << "ERROR: Entrada numerica invalida.\n";
        return;
    }

    if (OperacionesRepuestos::cambiarPrecio(rutaRepuestos, id, nuevoPrecio)) {
        cout << "EXITO: Precio actualizado (las ordenes anteriores conservan su precio historico).\n";
    } else {
        cout << "ERROR: Verifique el ID del repuesto (activo) y que el precio sea mayor a 0.\n";
    }
}

void Interfaz::menuEliminarRepuesto() {
    int id = 0;
    if (!leerEntero("ID del Repuesto a eliminar: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    ResultadoEliminarRepuesto res = OperacionesRepuestos::eliminar(rutaRepuestos, rutaOrdenes, id);
    if (res == REP_ELIM_OK) {
        cout << "EXITO: Repuesto #" << id << " eliminado logicamente.\n";
    } else if (res == REP_ELIM_EN_USO_EN_ORDEN) {
        cout << "ERROR: No se puede eliminar el repuesto #" << id << " porque figura en alguna orden.\n";
    } else if (res == REP_ELIM_YA_ELIMINADO) {
        cout << "AVISO: El repuesto #" << id << " ya estaba eliminado logicamente.\n";
    } else if (res == REP_ELIM_NO_EXISTE) {
        cout << "ERROR: Repuesto #" << id << " no existe.\n";
    } else {
        cout << "ERROR: Fallo al acceder a los archivos.\n";
    }
}

void Interfaz::menuGestionRepuestos() {
    int opc = -1;
    do {
        cout << "\n--- INVENTARIO DE REPUESTOS ---\n";
        cout << "1. Registrar Repuesto\n";
        cout << "2. Buscar Repuesto por ID\n";
        cout << "3. Buscar Repuesto por Codigo\n";
        cout << "4. Buscar Repuesto por Nombre\n";
        cout << "5. Listar Repuestos Activos\n";
        cout << "6. Registrar Entrada de Mercancia\n";
        cout << "7. Cambiar Precio\n";
        cout << "8. Eliminar Repuesto\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opc = leerOpcionMenu();
        if (opc == -1) continue;

        switch (opc) {
            case 1: menuRegistrarRepuesto(); break;
            case 2: menuBuscarRepuestoPorID(); break;
            case 3: menuBuscarRepuestoPorCodigo(); break;
            case 4: menuBuscarRepuestoPorNombre(); break;
            case 5: menuListarRepuestosActivos(); break;
            case 6: menuEntradaMercancia(); break;
            case 7: menuCambiarPrecioRepuesto(); break;
            case 8: menuEliminarRepuesto(); break;
            case 0: break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opc != 0);
}

// ============================================================================
// ORDENES DE SERVICIO
// ============================================================================

void Interfaz::obtenerNombresOrden(int idVehiculo, int idMecanico, string& nombreVeh, string& nombreMec) const {
    Vehiculo v{};
    EstadoLecturaRegistro estV = GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, idVehiculo, v);
    if (estV == REGISTRO_ENCONTRADO || estV == REGISTRO_ELIMINADO) {
        nombreVeh = string(v.getMarca()) + " " + string(v.getModelo()) + " (" + string(v.getPlaca()) + ")";
    } else {
        nombreVeh = "Vehiculo #" + to_string(idVehiculo);
    }

    Mecanico m{};
    EstadoLecturaRegistro estM = GestorArchivos::leerPorID<Mecanico>(rutaMecanicos, idMecanico, m);
    if (estM == REGISTRO_ENCONTRADO || estM == REGISTRO_ELIMINADO) {
        nombreMec = string(m.getNombre()) + (m.isEliminado() ? " [BAJA]" : "");
    } else {
        nombreMec = "Mecanico #" + to_string(idMecanico);
    }
}

void Interfaz::mostrarOrden(const OrdenServicio& o) const {
    string nomVeh, nomMec;
    obtenerNombresOrden(o.getIdVehiculo(), o.getIdMecanico(), nomVeh, nomMec);

    cout << "\n=== Orden de Servicio #" << o.getId() << " [" << o.getEstado() << "] ===\n";
    cout << "Vehiculo: " << nomVeh << " | Km Ingreso: " << o.getKilometrajeIngreso() << "\n";
    cout << "Mecanico: " << nomMec << "\n";
    cout << "Apertura: " << o.getFechaApertura();
    if (std::strlen(o.getFechaCierre()) > 0) cout << " | Cierre: " << o.getFechaCierre();
    cout << "\nFalla: " << o.getDescripcionFalla() << "\n";
    cout << "Mano de obra: " << o.getManoObra() << " | Lineas detalle: " << o.getNumDetalles() << "\n";

    for (int i = 0; i < o.getNumDetalles(); i++) {
        DetalleOrden det = o.getDetalle(i);
        cout << "  - Repuesto ID #" << det.getIdRepuesto()
             << " | Cant: " << det.getCantidad()
             << " | P.Unit: " << det.getPrecioUnitario()
             << " | Subtotal: " << det.calcularSubtotal() << "\n";
    }
    cout << "Total Orden: " << o.calcularTotalGeneral() << "\n";
    cout << "==============================================\n";
}

void Interfaz::menuAbrirOrden() {
    int idVeh = 0, idMec = 0, km = 0;
    float manoObra = 0.0f;
    char fecha[11]{}, falla[200]{};

    cout << "\n--- ABRIR ORDEN DE SERVICIO ---\n";
    if (!leerEntero("ID Vehiculo: ", idVeh) || !leerEntero("ID Mecanico: ", idMec)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }
    cout << "Fecha apertura (YYYY-MM-DD): ";
    cin.getline(fecha, sizeof(fecha));
    if (!leerEntero("Kilometraje ingreso: ", km) || !leerFlotante("Mano de obra inicial: ", manoObra)) {
        cout << "ERROR: Valor numerico invalido.\n";
        return;
    }
    cout << "Descripcion de la falla: ";
    cin.getline(falla, sizeof(falla));

    int idGenerado = 0;
    ResultadoAbrirOrden res = OperacionesOrdenes::abrirOrden(
        rutaOrdenes, rutaVehiculos, rutaMecanicos,
        idVeh, idMec, fecha, km, manoObra, falla, idGenerado
    );

    if (res == ORD_ABRIR_OK) {
        cout << "EXITO: Orden #" << idGenerado << " abierta.\n";
    } else if (res == ORD_ABRIR_VEHICULO_INVALIDO) {
        cout << "ERROR: Vehiculo inexistente o eliminado.\n";
    } else if (res == ORD_ABRIR_VEHICULO_TIENE_ABIERTA) {
        cout << "ERROR: El vehiculo ya tiene una orden ABIERTA.\n";
    } else if (res == ORD_ABRIR_MECANICO_INVALIDO) {
        cout << "ERROR: Mecanico inexistente o dado de baja.\n";
    } else if (res == ORD_ABRIR_MECANICO_SATURADO) {
        cout << "ERROR: El mecanico ya tiene el maximo de " << MAX_ORDENES_ABIERTAS_MECANICO << " ordenes ABIERTAS.\n";
    } else if (res == ORD_ABRIR_KM_INVALIDO) {
        cout << "ERROR: El kilometraje de ingreso no puede ser menor al actual del vehiculo.\n";
    } else if (res == ORD_ABRIR_DATOS_INVALIDOS) {
        cout << "ERROR: Datos invalidos (verifique fecha YYYY-MM-DD y descripcion).\n";
    } else {
        cout << "ERROR: Fallo al acceder a los archivos.\n";
    }
}

void Interfaz::menuAgregarRepuestoAOrden() {
    int idOrd = 0, idRep = 0, cant = 0;
    if (!leerEntero("ID Orden: ", idOrd) ||
        !leerEntero("ID Repuesto: ", idRep) ||
        !leerEntero("Cantidad: ", cant)) {
        cout << "ERROR: Entrada numerica invalida.\n";
        return;
    }

    ResultadoOperacionOrden res = OperacionesOrdenes::agregarRepuesto(rutaOrdenes, rutaRepuestos, idOrd, idRep, cant);
    if (res == ORD_OP_OK) {
        cout << "EXITO: Repuesto agregado a la orden.\n";
    } else if (res == ORD_OP_NO_EXISTE) {
        cout << "ERROR: Orden no existe.\n";
    } else if (res == ORD_OP_ESTADO_INVALIDO) {
        cout << "ERROR: Solo se pueden agregar repuestos a ordenes ABIERTAS.\n";
    } else if (res == ORD_OP_REPUESTO_INVALIDO) {
        cout << "ERROR: Repuesto inexistente o eliminado.\n";
    } else if (res == ORD_OP_SIN_STOCK) {
        cout << "ERROR: Stock insuficiente.\n";
    } else if (res == ORD_OP_LIMITE_DETALLES) {
        cout << "ERROR: Se alcanzo el limite de " << OrdenServicio::MAX_DETALLES << " lineas en la orden.\n";
    } else {
        cout << "ERROR: Operacion rechazada o fallo de archivo.\n";
    }
}

void Interfaz::menuQuitarRepuestoDeOrden() {
    int idOrd = 0, idRep = 0;
    if (!leerEntero("ID Orden: ", idOrd) || !leerEntero("ID Repuesto a quitar: ", idRep)) {
        cout << "ERROR: Entrada numerica invalida.\n";
        return;
    }

    ResultadoOperacionOrden res = OperacionesOrdenes::quitarRepuesto(rutaOrdenes, rutaRepuestos, idOrd, idRep);
    if (res == ORD_OP_OK) {
        cout << "EXITO: Repuesto quitado y stock devuelto.\n";
    } else if (res == ORD_OP_NO_ENCONTRADO_EN_ORDEN) {
        cout << "ERROR: El repuesto no figura en la orden.\n";
    } else if (res == ORD_OP_ESTADO_INVALIDO) {
        cout << "ERROR: Solo se pueden quitar repuestos de ordenes ABIERTAS.\n";
    } else {
        cout << "ERROR: No se pudo completar la operacion.\n";
    }
}

void Interfaz::menuCerrarOrden() {
    int idOrd = 0;
    float manoObra = 0.0f;
    char fechaCierre[11]{};

    if (!leerEntero("ID Orden a cerrar: ", idOrd)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }
    cout << "Fecha cierre (YYYY-MM-DD): ";
    cin.getline(fechaCierre, sizeof(fechaCierre));
    if (!leerFlotante("Mano de obra final: ", manoObra)) {
        cout << "ERROR: Mano de obra invalida.\n";
        return;
    }

    ResultadoOperacionOrden res = OperacionesOrdenes::cerrarOrden(rutaOrdenes, idOrd, fechaCierre, manoObra);
    if (res == ORD_OP_OK) {
        cout << "EXITO: Orden #" << idOrd << " cerrada.\n";
    } else if (res == ORD_OP_ESTADO_INVALIDO) {
        cout << "ERROR: Solo se pueden cerrar ordenes ABIERTAS.\n";
    } else if (res == ORD_OP_DATOS_INVALIDOS) {
        cout << "ERROR: Datos invalidos (fecha anterior a apertura, o sin detalles ni mano de obra > 0).\n";
    } else {
        cout << "ERROR: No se pudo cerrar la orden.\n";
    }
}

void Interfaz::menuAnularOrden() {
    int idOrd = 0;
    if (!leerEntero("ID Orden a anular: ", idOrd)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    ResultadoOperacionOrden res = OperacionesOrdenes::anularOrden(rutaOrdenes, rutaRepuestos, idOrd);
    if (res == ORD_OP_OK) {
        cout << "EXITO: Orden #" << idOrd << " anulada y stock repuesto.\n";
    } else if (res == ORD_OP_ESTADO_INVALIDO) {
        cout << "ERROR: Solo se pueden anular ordenes ABIERTAS o CERRADAS.\n";
    } else {
        cout << "ERROR: No se pudo anular la orden.\n";
    }
}

void Interfaz::menuBuscarOrdenPorID() {
    int id = 0;
    if (!leerEntero("ID Orden: ", id)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    OrdenServicio o{};
    long long offset = 0;
    EstadoLecturaRegistro est = OperacionesOrdenes::buscarPorID(rutaOrdenes, id, o, &offset);
    if (est == REGISTRO_ENCONTRADO) {
        cout << "[DEBUG] Leido en byte offset: " << offset << "\n";
        mostrarOrden(o);
    } else if (est == REGISTRO_NO_EXISTE) {
        cout << "Orden #" << id << " no existe.\n";
    } else {
        cout << "ERROR: Fallo al leer " << rutaOrdenes << ".\n";
    }
}

void Interfaz::menuListarOrdenesPorEstado() {
    char estado[12]{};
    cout << "Estado a listar (ABIERTA / CERRADA / ANULADA): ";
    cin.getline(estado, sizeof(estado));

    OrdenServicio lista[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesOrdenes::listarPorEstado(rutaOrdenes, estado, lista, MAX_RESULTADOS, hayMas);
    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaOrdenes << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "No hay ordenes en estado " << estado << ".\n";
        return;
    }
    for (int i = 0; i < cant; i++) {
        mostrarOrden(lista[i]);
    }
    if (hayMas) {
        cout << "AVISO: Hay mas ordenes que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuConsultarHistorialVehiculo() {
    int idVeh = 0;
    if (!leerEntero("ID del Vehiculo: ", idVeh)) {
        cout << "ERROR: ID invalido.\n";
        return;
    }

    OrdenServicio lista[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesOrdenes::consultarHistorialVehiculo(rutaOrdenes, idVeh, lista, MAX_RESULTADOS, hayMas);
    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaOrdenes << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "El vehiculo #" << idVeh << " no tiene ordenes registradas.\n";
        return;
    }
    for (int i = 0; i < cant; i++) {
        mostrarOrden(lista[i]);
    }
    if (hayMas) {
        cout << "AVISO: Hay mas ordenes que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuGestionOrdenes() {
    int opc = -1;
    do {
        cout << "\n--- ORDENES DE SERVICIO ---\n";
        cout << "1. Abrir Orden\n";
        cout << "2. Agregar Repuesto a Orden\n";
        cout << "3. Quitar Repuesto de Orden\n";
        cout << "4. Cerrar Orden\n";
        cout << "5. Anular Orden\n";
        cout << "6. Buscar Orden por ID\n";
        cout << "7. Listar Ordenes por Estado\n";
        cout << "8. Consultar Historial de Vehiculo\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opc = leerOpcionMenu();
        if (opc == -1) continue;

        switch (opc) {
            case 1: menuAbrirOrden(); break;
            case 2: menuAgregarRepuestoAOrden(); break;
            case 3: menuQuitarRepuestoDeOrden(); break;
            case 4: menuCerrarOrden(); break;
            case 5: menuAnularOrden(); break;
            case 6: menuBuscarOrdenPorID(); break;
            case 7: menuListarOrdenesPorEstado(); break;
            case 8: menuConsultarHistorialVehiculo(); break;
            case 0: break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opc != 0);
}

// ============================================================================
// REPORTES Y MANTENIMIENTO
// ============================================================================

void Interfaz::menuReporteHistorialVehiculo() {
    char placa[10]{};
    cout << "\n--- REPORTE 1: HISTORIAL DE VEHICULO POR PLACA ---\n";
    cout << "Ingrese la placa: ";
    cin.getline(placa, sizeof(placa));

    Vehiculo v{};
    EstadoLecturaRegistro estVeh = OperacionesVehiculos::buscarPorPlaca(rutaVehiculos, placa, v);
    if (estVeh != REGISTRO_ENCONTRADO && estVeh != REGISTRO_ELIMINADO) {
        cout << "No se encontro un vehiculo con la placa '" << placa << "'.\n";
        return;
    }

    mostrarVehiculo(v);
    if (estVeh == REGISTRO_ELIMINADO) {
        cout << "Nota: El vehiculo figura como ELIMINADO logicamente.\n";
    }

    OrdenServicio ordenes[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesOrdenes::consultarHistorialVehiculo(rutaOrdenes, v.getId(), ordenes, MAX_RESULTADOS, hayMas);
    if (cant < 0) {
        cout << "ERROR: Fallo al leer " << rutaOrdenes << ".\n";
        return;
    }
    if (cant == 0) {
        cout << "El vehiculo no tiene ordenes registradas.\n";
        return;
    }

    double totalFacturadoCerradas = 0.0;
    for (int i = 0; i < cant; i++) {
        mostrarOrden(ordenes[i]);
        if (ordenes[i].estaCerrada()) {
            totalFacturadoCerradas += ordenes[i].calcularTotalGeneral();
        }
    }
    cout << "TOTAL FACTURADO EN ORDENES CERRADAS: " << totalFacturadoCerradas << "\n";
    if (hayMas) {
        cout << "AVISO: Existen mas ordenes que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuReporteTopRepuestos() {
    cout << "\n--- REPORTE 2: TOP 10 REPUESTOS MAS UTILIZADOS (ORDENES CERRADAS) ---\n";
    ConsumoRepuestoReporte top[TOP_REPUESTOS];
    int cant = OperacionesOrdenes::calcularTopRepuestosConsumidos(rutaOrdenes, rutaRepuestos, top, TOP_REPUESTOS);
    if (cant < 0) {
        cout << "ERROR: No se pudieron leer los archivos de ordenes o repuestos.\n";
        return;
    }
    if (cant == 0) {
        cout << "No hay repuestos consumidos en ordenes CERRADAS.\n";
        return;
    }

    cout << "Pos\tID\tCodigo\t\tNombre\t\t\tUnidades\n";
    cout << "-------------------------------------------------------------------------\n";
    for (int i = 0; i < cant; i++) {
        cout << (i + 1) << "\t" << top[i].idRepuesto << "\t" << top[i].codigo << "\t\t"
             << top[i].nombre << "\t\t" << top[i].unidadesConsumidas << "\n";
    }
}

void Interfaz::menuReporteFacturacionMecanicos() {
    cout << "\n--- REPORTE 3: FACTURACION POR MECANICO (ORDENES CERRADAS) ---\n";
    FacturacionMecanicoReporte items[MAX_RESULTADOS];
    bool hayMas = false;
    int cant = OperacionesOrdenes::calcularFacturacionPorMecanico(rutaMecanicos, rutaOrdenes, items, MAX_RESULTADOS, hayMas);
    if (cant < 0) {
        cout << "ERROR: No se pudieron leer los archivos.\n";
        return;
    }
    if (cant == 0) {
        cout << "No hay mecanicos registrados.\n";
        return;
    }

    cout << "ID\tNombre\t\t\tEstado\tOrd. Cerradas\tMano Obra\tRepuestos\tTotal\n";
    cout << "------------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < cant; i++) {
        double totalMec = items[i].totalManoObra + items[i].totalRepuestos;
        cout << items[i].idMecanico << "\t" << items[i].nombre << "\t\t"
             << (items[i].dadoDeBaja ? "[BAJA]" : "ACTIVO") << "\t"
             << items[i].ordenesCerradas << "\t\t"
             << items[i].totalManoObra << "\t\t"
             << items[i].totalRepuestos << "\t\t"
             << totalMec << "\n";
    }
    if (hayMas) {
        cout << "AVISO: Existen mas mecanicos que el limite de " << MAX_RESULTADOS << ".\n";
    }
}

void Interfaz::menuReportes() {
    int opc = -1;
    do {
        cout << "\n--- REPORTES ---\n";
        cout << "1. Historial de Vehiculo por Placa\n";
        cout << "2. Top 10 Repuestos Mas Utilizados\n";
        cout << "3. Facturacion por Mecanico\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opc = leerOpcionMenu();
        if (opc == -1) continue;

        switch (opc) {
            case 1: menuReporteHistorialVehiculo(); break;
            case 2: menuReporteTopRepuestos(); break;
            case 3: menuReporteFacturacionMecanicos(); break;
            case 0: break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opc != 0);
}

void Interfaz::verificarIntegridad() {
    cout << "\n--- VERIFICACION DE INTEGRIDAD DEL SISTEMA ---\n";
    int inconsistencias = 0;

    ArchivoHeader hVeh{}, hMec{}, hRep{}, hOrd{};
    bool okVeh = GestorArchivos::leerHeader(rutaVehiculos, hVeh);
    bool okMec = GestorArchivos::leerHeader(rutaMecanicos, hMec);
    bool okRep = GestorArchivos::leerHeader(rutaRepuestos, hRep);
    bool okOrd = GestorArchivos::leerHeader(rutaOrdenes, hOrd);

    if (!okVeh || !okMec || !okRep || !okOrd) {
        cout << "[ERROR] No se pudieron leer todos los headers de los archivos binarios.\n";
        inconsistencias++;
    }

    if (okVeh) {
        int leidos = 0, activos = 0;
        GestorArchivos::recorrerRegistros<Vehiculo>(rutaVehiculos, [&](const Vehiculo& v) {
            leidos++;
            if (!v.isEliminado()) activos++;
            return true;
        });
        if (leidos != hVeh.cantidadRegistros || activos != hVeh.registrosActivos) {
            cout << "[INCONSISTENCIA] vehiculos.bin header no coincide con disco.\n";
            inconsistencias++;
        }
    }

    if (okMec) {
        int leidos = 0, activos = 0;
        GestorArchivos::recorrerRegistros<Mecanico>(rutaMecanicos, [&](const Mecanico& m) {
            leidos++;
            if (!m.isEliminado()) activos++;
            return true;
        });
        if (leidos != hMec.cantidadRegistros || activos != hMec.registrosActivos) {
            cout << "[INCONSISTENCIA] mecanicos.bin header no coincide con disco.\n";
            inconsistencias++;
        }
    }

    if (okRep) {
        int leidos = 0, activos = 0;
        GestorArchivos::recorrerRegistros<Repuesto>(rutaRepuestos, [&](const Repuesto& r) {
            leidos++;
            if (!r.isEliminado()) activos++;
            if (r.getStock() < 0) {
                cout << "[INCONSISTENCIA] Repuesto #" << r.getId() << " tiene stock negativo.\n";
                inconsistencias++;
            }
            return true;
        });
        if (leidos != hRep.cantidadRegistros || activos != hRep.registrosActivos) {
            cout << "[INCONSISTENCIA] repuestos.bin header no coincide con disco.\n";
            inconsistencias++;
        }
    }

    if (okOrd) {
        int leidos = 0, activos = 0;
        GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
            leidos++;
            if (!o.isEliminado()) activos++;

            Vehiculo v{};
            EstadoLecturaRegistro estV = GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, o.getIdVehiculo(), v);
            if (estV == REGISTRO_NO_EXISTE || estV == REGISTRO_ERROR_ARCHIVO) {
                cout << "[INCONSISTENCIA] Orden #" << o.getId() << " referencia vehiculo inexistente #" << o.getIdVehiculo() << ".\n";
                inconsistencias++;
            } else if (o.estaAbierta() && estV != REGISTRO_ENCONTRADO) {
                cout << "[INCONSISTENCIA] Orden ABIERTA #" << o.getId() << " apunta a vehiculo no activo #" << o.getIdVehiculo() << ".\n";
                inconsistencias++;
            }

            Mecanico m{};
            EstadoLecturaRegistro estM = GestorArchivos::leerPorID<Mecanico>(rutaMecanicos, o.getIdMecanico(), m);
            
            if (estM == REGISTRO_NO_EXISTE || estM == REGISTRO_ERROR_ARCHIVO) {
                cout << "[INCONSISTENCIA] Orden #" << o.getId() << " referencia mecanico inexistente #" << o.getIdMecanico() << ".\n";
                inconsistencias++;
            } else if (o.estaAbierta() && estM != REGISTRO_ENCONTRADO) {
                cout << "[INCONSISTENCIA] Orden ABIERTA #" << o.getId() << " apunta a mecanico no activo #" << o.getIdMecanico() << ".\n";
                inconsistencias++;
            }

            for (int j = 0; j < o.getNumDetalles(); j++) {
                DetalleOrden det = o.getDetalle(j);
                Repuesto r{};
                EstadoLecturaRegistro estR = GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, det.getIdRepuesto(), r);
                if (estR == REGISTRO_NO_EXISTE || estR == REGISTRO_ERROR_ARCHIVO) {
                    cout << "[INCONSISTENCIA] Orden #" << o.getId() << " tiene detalle con repuesto inexistente #" << det.getIdRepuesto() << ".\n";
                    inconsistencias++;
                }
            }
            return true;
        });
        if (leidos != hOrd.cantidadRegistros || activos != hOrd.registrosActivos) {
            cout << "[INCONSISTENCIA] ordenes.bin header no coincide con disco.\n";
            inconsistencias++;
        }
    }

    cout << "Resumen de verificacion: " << inconsistencias << " inconsistencia(s) encontrada(s).\n";
}

void Interfaz::crearBackup() {
    char carpetaBackup[64]{};
    if (OperacionesOrdenes::crearBackup(carpetaDatos, carpetaBackup, sizeof(carpetaBackup))) {
        cout << "EXITO: Backup creado en la carpeta '" << carpetaBackup << "'.\n";
    } else {
        cout << "ERROR: No se pudo crear el backup.\n";
    }
}

void Interfaz::menuMantenimiento() {
    int opc = -1;
    do {
        cout << "\n--- MANTENIMIENTO ---\n";
        cout << "1. Verificar Integridad\n";
        cout << "2. Crear Backup\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        opc = leerOpcionMenu();
        if (opc == -1) continue;

        switch (opc) {
            case 1: verificarIntegridad(); break;
            case 2: crearBackup(); break;
            case 0: break;
            default: cout << "Error: seleccione una opcion numerica valida del menu.\n";
        }
    } while (opc != 0);
}