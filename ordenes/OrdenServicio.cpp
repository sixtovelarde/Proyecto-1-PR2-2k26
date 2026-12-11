#include "OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

OrdenServicio::OrdenServicio() {
    id = 0;
    idVehiculo = 0;
    idMecanico = 0;
    fechaApertura[0] = '\0';
    fechaCierre[0] = '\0';
    Formatos::copiarCadenaSegura(estado, "ABIERTA", sizeof(estado));
    descripcionFalla[0] = '\0';
    kilometrajeIngreso = 0;
    manoObra = 0.0f;
    numDetalles = 0;
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

OrdenServicio::OrdenServicio(int idVehiculoIn, int idMecanicoIn, const char* fechaAperturaIn,
                             int kilometrajeIngresoIn, float manoObraIn, const char* descripcionFallaIn)
    : OrdenServicio() {
    setIdVehiculo(idVehiculoIn);
    setIdMecanico(idMecanicoIn);
    setFechaApertura(fechaAperturaIn);
    setKilometrajeIngreso(kilometrajeIngresoIn);
    setManoObra(manoObraIn);
    setDescripcionFalla(descripcionFallaIn);
}

int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumDetalles() const { return numDetalles; }
bool OrdenServicio::isEliminado() const { return eliminado; }
time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
time_t OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

DetalleOrden OrdenServicio::getDetalle(int indice) const {
    if (indice < 0 || indice >= numDetalles || indice >= MAX_DETALLES) {
        return DetalleOrden();
    }
    return detalles[indice];
}

bool OrdenServicio::setIdVehiculo(int nuevoIdVehiculo) {
    if (nuevoIdVehiculo <= 0) return false;
    idVehiculo = nuevoIdVehiculo;
    return true;
}

bool OrdenServicio::setIdMecanico(int nuevoIdMecanico) {
    if (nuevoIdMecanico <= 0) return false;
    idMecanico = nuevoIdMecanico;
    return true;
}

bool OrdenServicio::setFechaApertura(const char* nuevaFecha) {
    if (!Validaciones::esFechaValida(nuevaFecha)) return false;
    Formatos::copiarCadenaSegura(fechaApertura, nuevaFecha, sizeof(fechaApertura));
    return true;
}

bool OrdenServicio::setFechaCierre(const char* nuevaFecha) {
    if (!Validaciones::esFechaValida(nuevaFecha)) return false;
    if (std::strlen(fechaApertura) > 0 && std::strcmp(nuevaFecha, fechaApertura) < 0) return false;
    Formatos::copiarCadenaSegura(fechaCierre, nuevaFecha, sizeof(fechaCierre));
    return true;
}

bool OrdenServicio::setEstado(const char* nuevoEstado) {
    if (nuevoEstado == nullptr) return false;
    char temp[12]{};
    Formatos::copiarCadenaSegura(temp, nuevoEstado, sizeof(temp));
    Formatos::aMayusculasInPlace(temp);
    if (std::strcmp(temp, "ABIERTA") != 0 &&
        std::strcmp(temp, "CERRADA") != 0 &&
        std::strcmp(temp, "ANULADA") != 0) {
        return false;
    }
    Formatos::copiarCadenaSegura(estado, temp, sizeof(estado));
    return true;
}

bool OrdenServicio::setDescripcionFalla(const char* nuevaDescripcion) {
    if (!Validaciones::noEstaVacio(nuevaDescripcion)) return false;
    Formatos::copiarCadenaSegura(descripcionFalla, nuevaDescripcion, sizeof(descripcionFalla));
    return true;
}

bool OrdenServicio::setKilometrajeIngreso(int nuevoKm) {
    if (nuevoKm < 0) return false;
    kilometrajeIngreso = nuevoKm;
    return true;
}

bool OrdenServicio::setManoObra(float nuevaManoObra) {
    if (nuevaManoObra < 0.0f) return false;
    manoObra = nuevaManoObra;
    return true;
}

bool OrdenServicio::estaAbierta() const { return std::strcmp(estado, "ABIERTA") == 0; }
bool OrdenServicio::estaCerrada() const { return std::strcmp(estado, "CERRADA") == 0; }
bool OrdenServicio::estaAnulada() const { return std::strcmp(estado, "ANULADA") == 0; }

int OrdenServicio::buscarIndiceRepuesto(int idRepuesto) const {
    int limite = (numDetalles > MAX_DETALLES) ? MAX_DETALLES : numDetalles;
    for (int i = 0; i < limite; i++) {
        if (detalles[i].getIdRepuesto() == idRepuesto) {
            return i;
        }
    }
    return -1;
}

ResultadoLineaOrden OrdenServicio::agregarOAcumularDetalle(int idRepuesto, int cantidad, float precioUnitario) {
    if (!estaAbierta()) return LINEA_ORDEN_NO_ABIERTA;
    if (idRepuesto <= 0 || cantidad <= 0 || precioUnitario <= 0.0f) return LINEA_DATOS_INVALIDOS;

    int pos = buscarIndiceRepuesto(idRepuesto);
    if (pos != -1) {
        detalles[pos].agregarCantidad(cantidad);
        detalles[pos].setPrecioUnitario(precioUnitario);
        return LINEA_OK;
    }

    if (numDetalles >= MAX_DETALLES) {
        return LINEA_LIMITE_ALCANZADO;
    }

    detalles[numDetalles] = DetalleOrden(idRepuesto, cantidad, precioUnitario);
    numDetalles++;
    return LINEA_OK;
}

ResultadoLineaOrden OrdenServicio::quitarDetalle(int idRepuesto, int& cantidadDevuelta) {
    cantidadDevuelta = 0;
    if (!estaAbierta()) return LINEA_ORDEN_NO_ABIERTA;

    int pos = buscarIndiceRepuesto(idRepuesto);
    if (pos == -1) return LINEA_NO_ENCONTRADA;

    cantidadDevuelta = detalles[pos].getCantidad();
    for (int i = pos; i < numDetalles - 1; i++) {
        detalles[i] = detalles[i + 1];
    }
    detalles[numDetalles - 1] = DetalleOrden();
    numDetalles--;
    return LINEA_OK;
}

double OrdenServicio::calcularTotalRepuestos() const {
    double suma = 0.0;
    int limite = (numDetalles < 0) ? 0 : (numDetalles > MAX_DETALLES ? MAX_DETALLES : numDetalles);
    for (int i = 0; i < limite; i++) {
        suma += detalles[i].calcularSubtotal();
    }
    return suma;
}

double OrdenServicio::calcularTotalGeneral() const {
    return static_cast<double>(manoObra) + calcularTotalRepuestos();
}

void OrdenServicio::setId(int nuevoId) { id = nuevoId; }
void OrdenServicio::setEliminado(bool estadoElim) { eliminado = estadoElim; }
void OrdenServicio::setFechaCreacion(time_t fecha) { fechaCreacion = fecha; }
void OrdenServicio::setFechaUltimaModificacion(time_t fecha) { fechaUltimaModificacion = fecha; }

bool OrdenServicio::esValida() const {
    return idVehiculo > 0 &&
           idMecanico > 0 &&
           Validaciones::esFechaValida(fechaApertura) &&
           kilometrajeIngreso >= 0 &&
           manoObra >= 0.0f &&
           Validaciones::noEstaVacio(descripcionFalla);
}