#include "OperacionesOrdenes.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include <fstream>
#include <cstring>
#include <string>
#include <ctime>

bool OperacionesOrdenes::vehiculoTieneOrdenes(const char* rutaOrdenes, int idVehiculo, bool& errorArchivo) {
    errorArchivo = false;
    bool tiene = false;
    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
        if (o.getIdVehiculo() == idVehiculo) {
            tiene = true;
            return false;
        }
        return true;
    });
    if (!ok) errorArchivo = true;
    return tiene;
}

bool OperacionesOrdenes::vehiculoTieneOrdenAbierta(const char* rutaOrdenes, int idVehiculo, bool& errorArchivo) {
    errorArchivo = false;
    bool tieneAbierta = false;
    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
        if (!o.isEliminado() && o.getIdVehiculo() == idVehiculo && o.estaAbierta()) {
            tieneAbierta = true;
            return false;
        }
        return true;
    });
    if (!ok) errorArchivo = true;
    return tieneAbierta;
}

int OperacionesOrdenes::contarOrdenesAbiertasMecanico(const char* rutaOrdenes, int idMecanico, bool& errorArchivo) {
    errorArchivo = false;
    int abiertas = 0;
    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
        if (!o.isEliminado() && o.getIdMecanico() == idMecanico && o.estaAbierta()) {
            abiertas++;
        }
        return true;
    });
    if (!ok) {
        errorArchivo = true;
        return 0;
    }
    return abiertas;
}

bool OperacionesOrdenes::repuestoEstaEnAlgunaOrden(const char* rutaOrdenes, int idRepuesto, bool& errorArchivo) {
    errorArchivo = false;
    bool enUso = false;
    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
        if (o.buscarIndiceRepuesto(idRepuesto) != -1) {
            enUso = true;
            return false;
        }
        return true;
    });
    if (!ok) errorArchivo = true;
    return enUso;
}

ResultadoAbrirOrden OperacionesOrdenes::abrirOrden(
    const char* rutaOrdenes, const char* rutaVehiculos, const char* rutaMecanicos,
    int idVehiculo, int idMecanico, const char* fechaApertura,
    int kilometrajeIngreso, float manoObra, const char* descripcionFalla,
    int& idGenerado
) {
    OrdenServicio nueva(idVehiculo, idMecanico, fechaApertura, kilometrajeIngreso, manoObra, descripcionFalla);
    if (!nueva.esValida()) {
        return ORD_ABRIR_DATOS_INVALIDOS;
    }

    Vehiculo veh{};
    EstadoLecturaRegistro estVeh = GestorArchivos::leerPorID<Vehiculo>(rutaVehiculos, idVehiculo, veh);
    if (estVeh == REGISTRO_ERROR_ARCHIVO) return ORD_ABRIR_ERROR_ARCHIVO;
    if (estVeh != REGISTRO_ENCONTRADO) return ORD_ABRIR_VEHICULO_INVALIDO;

    if (kilometrajeIngreso < veh.getKilometraje()) {
        return ORD_ABRIR_KM_INVALIDO;
    }

    bool errOrd = false;
    if (vehiculoTieneOrdenAbierta(rutaOrdenes, idVehiculo, errOrd)) {
        return ORD_ABRIR_VEHICULO_TIENE_ABIERTA;
    }
    if (errOrd) return ORD_ABRIR_ERROR_ARCHIVO;

    Mecanico mec{};
    EstadoLecturaRegistro estMec = GestorArchivos::leerPorID<Mecanico>(rutaMecanicos, idMecanico, mec);
    if (estMec == REGISTRO_ERROR_ARCHIVO) return ORD_ABRIR_ERROR_ARCHIVO;
    if (estMec != REGISTRO_ENCONTRADO) return ORD_ABRIR_MECANICO_INVALIDO;

    int abiertasMec = contarOrdenesAbiertasMecanico(rutaOrdenes, idMecanico, errOrd);
    if (errOrd) return ORD_ABRIR_ERROR_ARCHIVO;
    if (abiertasMec >= MAX_ORDENES_ABIERTAS_MECANICO) {
        return ORD_ABRIR_MECANICO_SATURADO;
    }

    if (!GestorArchivos::guardar<OrdenServicio>(rutaOrdenes, nueva)) {
        return ORD_ABRIR_ERROR_ARCHIVO;
    }
    idGenerado = nueva.getId();

    veh.setKilometraje(kilometrajeIngreso);
    if (!GestorArchivos::sobrescribir<Vehiculo>(rutaVehiculos, veh)) {
        return ORD_ABRIR_ERROR_ARCHIVO;
    }

    return ORD_ABRIR_OK;
}

ResultadoOperacionOrden OperacionesOrdenes::agregarRepuesto(
    const char* rutaOrdenes, const char* rutaRepuestos,
    int idOrden, int idRepuesto, int cantidad
) {
    if (cantidad <= 0) return ORD_OP_DATOS_INVALIDOS;

    OrdenServicio orden{};
    EstadoLecturaRegistro estOrd = GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden);
    if (estOrd == REGISTRO_ERROR_ARCHIVO) return ORD_OP_ERROR_ARCHIVO;
    if (estOrd != REGISTRO_ENCONTRADO) return ORD_OP_NO_EXISTE;
    if (!orden.estaAbierta()) return ORD_OP_ESTADO_INVALIDO;

    Repuesto rep{};
    EstadoLecturaRegistro estRep = GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRepuesto, rep);
    if (estRep == REGISTRO_ERROR_ARCHIVO) return ORD_OP_ERROR_ARCHIVO;
    if (estRep != REGISTRO_ENCONTRADO) return ORD_OP_REPUESTO_INVALIDO;
    if (rep.getStock() < cantidad) return ORD_OP_SIN_STOCK;

    ResultadoLineaOrden resLinea = orden.agregarOAcumularDetalle(idRepuesto, cantidad, rep.getPrecio());
    if (resLinea == LINEA_LIMITE_ALCANZADO) return ORD_OP_LIMITE_DETALLES;
    if (resLinea != LINEA_OK) return ORD_OP_DATOS_INVALIDOS;

    rep.descontarStock(cantidad);
    if (!GestorArchivos::sobrescribir<Repuesto>(rutaRepuestos, rep)) {
        return ORD_OP_ERROR_ARCHIVO;
    }
    if (!GestorArchivos::sobrescribir<OrdenServicio>(rutaOrdenes, orden)) {
        return ORD_OP_ERROR_ARCHIVO;
    }

    return ORD_OP_OK;
}

ResultadoOperacionOrden OperacionesOrdenes::quitarRepuesto(
    const char* rutaOrdenes, const char* rutaRepuestos,
    int idOrden, int idRepuesto
) {
    OrdenServicio orden{};
    EstadoLecturaRegistro estOrd = GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden);
    if (estOrd == REGISTRO_ERROR_ARCHIVO) return ORD_OP_ERROR_ARCHIVO;
    if (estOrd != REGISTRO_ENCONTRADO) return ORD_OP_NO_EXISTE;
    if (!orden.estaAbierta()) return ORD_OP_ESTADO_INVALIDO;

    int cantidadDevuelta = 0;
    ResultadoLineaOrden resLinea = orden.quitarDetalle(idRepuesto, cantidadDevuelta);
    if (resLinea == LINEA_NO_ENCONTRADA) return ORD_OP_NO_ENCONTRADO_EN_ORDEN;
    if (resLinea != LINEA_OK) return ORD_OP_ESTADO_INVALIDO;

    Repuesto rep{};
    EstadoLecturaRegistro estRep = GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRepuesto, rep);
    if (estRep == REGISTRO_ERROR_ARCHIVO || estRep == REGISTRO_NO_EXISTE) return ORD_OP_ERROR_ARCHIVO;

    rep.agregarStock(cantidadDevuelta);
    if (!GestorArchivos::sobrescribir<Repuesto>(rutaRepuestos, rep)) {
        return ORD_OP_ERROR_ARCHIVO;
    }
    if (!GestorArchivos::sobrescribir<OrdenServicio>(rutaOrdenes, orden)) {
        return ORD_OP_ERROR_ARCHIVO;
    }

    return ORD_OP_OK;
}

ResultadoOperacionOrden OperacionesOrdenes::cerrarOrden(
    const char* rutaOrdenes, int idOrden, const char* fechaCierre, float manoObra
) {
    OrdenServicio orden{};
    EstadoLecturaRegistro estOrd = GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden);
    if (estOrd == REGISTRO_ERROR_ARCHIVO) return ORD_OP_ERROR_ARCHIVO;
    if (estOrd != REGISTRO_ENCONTRADO) return ORD_OP_NO_EXISTE;
    if (!orden.estaAbierta()) return ORD_OP_ESTADO_INVALIDO;

    if (orden.getNumDetalles() == 0 && manoObra <= 0.0f) {
        return ORD_OP_DATOS_INVALIDOS;
    }
    if (!orden.setFechaCierre(fechaCierre)) return ORD_OP_DATOS_INVALIDOS;
    if (!orden.setManoObra(manoObra)) return ORD_OP_DATOS_INVALIDOS;
    orden.setEstado("CERRADA");

    if (!GestorArchivos::sobrescribir<OrdenServicio>(rutaOrdenes, orden)) {
        return ORD_OP_ERROR_ARCHIVO;
    }
    return ORD_OP_OK;
}

ResultadoOperacionOrden OperacionesOrdenes::anularOrden(
    const char* rutaOrdenes, const char* rutaRepuestos, int idOrden
) {
    OrdenServicio orden{};
    EstadoLecturaRegistro estOrd = GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, idOrden, orden);
    if (estOrd == REGISTRO_ERROR_ARCHIVO) return ORD_OP_ERROR_ARCHIVO;
    if (estOrd != REGISTRO_ENCONTRADO) return ORD_OP_NO_EXISTE;

    if (!orden.estaAbierta() && !orden.estaCerrada()) {
        return ORD_OP_ESTADO_INVALIDO;
    }

    for (int i = 0; i < orden.getNumDetalles(); i++) {
        DetalleOrden det = orden.getDetalle(i);
        Repuesto rep{};
        EstadoLecturaRegistro estRep = GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, det.getIdRepuesto(), rep);
        if (estRep == REGISTRO_ERROR_ARCHIVO || estRep == REGISTRO_NO_EXISTE) return ORD_OP_ERROR_ARCHIVO;

        rep.agregarStock(det.getCantidad());
        if (!GestorArchivos::sobrescribir<Repuesto>(rutaRepuestos, rep)) {
            return ORD_OP_ERROR_ARCHIVO;
        }
    }

    orden.setEstado("ANULADA");
    if (!GestorArchivos::sobrescribir<OrdenServicio>(rutaOrdenes, orden)) {
        return ORD_OP_ERROR_ARCHIVO;
    }
    return ORD_OP_OK;
}

EstadoLecturaRegistro OperacionesOrdenes::buscarPorID(const char* rutaOrdenes, int id, OrdenServicio& salida, long long* offsetUsado) {
    return GestorArchivos::leerPorID<OrdenServicio>(rutaOrdenes, id, salida, offsetUsado);
}

int OperacionesOrdenes::listarPorEstado(const char* rutaOrdenes, const char* estadoFiltro, OrdenServicio resultados[], int maxResultados, bool& hayMas) {
    char estadoNorm[12]{};
    Formatos::copiarCadenaSegura(estadoNorm, estadoFiltro, sizeof(estadoNorm));
    Formatos::aMayusculasInPlace(estadoNorm);

    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
        if (!o.isEliminado() && std::strcmp(o.getEstado(), estadoNorm) == 0) {
            if (encontrados < maxResultados) {
                resultados[encontrados++] = o;
            } else {
                hayMas = true;
            }
        }
        return true;
    });

    return ok ? encontrados : -1;
}

int OperacionesOrdenes::consultarHistorialVehiculo(const char* rutaOrdenes, int idVehiculo, OrdenServicio resultados[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int encontrados = 0;

    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& o) {
        if (!o.isEliminado() && o.getIdVehiculo() == idVehiculo) {
            if (encontrados < maxResultados) {
                resultados[encontrados++] = o;
            } else {
                hayMas = true;
            }
        }
        return true;
    });

    return ok ? encontrados : -1;
}

int OperacionesOrdenes::calcularTopRepuestosConsumidos(const char* rutaOrdenes, const char* rutaRepuestos, ConsumoRepuestoReporte topSalida[], int maxTop) {
    ArchivoHeader headerRep{};
    if (!GestorArchivos::leerHeader(rutaRepuestos, headerRep)) return -1;

    int capacidad = (headerRep.proximoID > 1) ? headerRep.proximoID : 1;
    ConsumoRepuestoReporte* acumulado = new ConsumoRepuestoReporte[capacidad]{};
    int totalDistintos = 0;

    for (int i = 0; i < maxTop; i++) {
        topSalida[i] = ConsumoRepuestoReporte{};
    }

    bool ok = GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& orden) {
        if (orden.isEliminado() || !orden.estaCerrada()) return true;

        for (int j = 0; j < orden.getNumDetalles(); j++) {
            DetalleOrden det = orden.getDetalle(j);
            int idRep = det.getIdRepuesto();
            int cant = det.getCantidad();
            if (idRep <= 0 || idRep >= capacidad || cant <= 0) continue;

            if (acumulado[idRep].idRepuesto == 0) {
                Repuesto rep{};
                EstadoLecturaRegistro est = GestorArchivos::leerPorID<Repuesto>(rutaRepuestos, idRep, rep);
                if (est == REGISTRO_ENCONTRADO || est == REGISTRO_ELIMINADO) {
                    acumulado[idRep].idRepuesto = rep.getId();
                    Formatos::copiarCadenaSegura(acumulado[idRep].codigo, rep.getCodigo(), sizeof(acumulado[idRep].codigo));
                    Formatos::copiarCadenaSegura(acumulado[idRep].nombre, rep.getNombre(), sizeof(acumulado[idRep].nombre));
                    acumulado[idRep].unidadesConsumidas = cant;
                    totalDistintos++;
                }
            } else {
                acumulado[idRep].unidadesConsumidas += cant;
            }
        }
        return true;
    });

    if (!ok) {
        delete[] acumulado;
        return -1;
    }

    ConsumoRepuestoReporte* listaCompacta = new ConsumoRepuestoReporte[totalDistintos > 0 ? totalDistintos : 1]{};
    int idxCompacto = 0;
    for (int id = 1; id < capacidad; id++) {
        if (acumulado[id].idRepuesto > 0) {
            listaCompacta[idxCompacto++] = acumulado[id];
        }
    }
    delete[] acumulado;

    for (int i = 0; i < idxCompacto; i++) {
        int mayor = i;
        for (int j = i + 1; j < idxCompacto; j++) {
            if (listaCompacta[j].unidadesConsumidas > listaCompacta[mayor].unidadesConsumidas) {
                mayor = j;
            }
        }
        if (mayor != i) {
            ConsumoRepuestoReporte aux = listaCompacta[i];
            listaCompacta[i] = listaCompacta[mayor];
            listaCompacta[mayor] = aux;
        }
    }

    int countTop = (idxCompacto < maxTop) ? idxCompacto : maxTop;
    for (int i = 0; i < countTop; i++) {
        topSalida[i] = listaCompacta[i];
    }
    delete[] listaCompacta;

    return countTop;
}

int OperacionesOrdenes::calcularFacturacionPorMecanico(const char* rutaMecanicos, const char* rutaOrdenes, FacturacionMecanicoReporte salida[], int maxResultados, bool& hayMas) {
    hayMas = false;
    int totalMecanicos = 0;

    bool ok = GestorArchivos::recorrerRegistros<Mecanico>(rutaMecanicos, [&](const Mecanico& mec) {
        if (totalMecanicos < maxResultados) {
            FacturacionMecanicoReporte item{};
            item.idMecanico = mec.getId();
            Formatos::copiarCadenaSegura(item.nombre, mec.getNombre(), sizeof(item.nombre));
            item.dadoDeBaja = mec.isEliminado();
            item.ordenesCerradas = 0;
            item.totalManoObra = 0.0;
            item.totalRepuestos = 0.0;

            GestorArchivos::recorrerRegistros<OrdenServicio>(rutaOrdenes, [&](const OrdenServicio& orden) {
                if (!orden.isEliminado() && orden.getIdMecanico() == mec.getId() && orden.estaCerrada()) {
                    item.ordenesCerradas++;
                    item.totalManoObra += static_cast<double>(orden.getManoObra());
                    item.totalRepuestos += orden.calcularTotalRepuestos();
                }
                return true;
            });

            salida[totalMecanicos++] = item;
        } else {
            hayMas = true;
        }
        return true;
    });

    return ok ? totalMecanicos : -1;
}

static bool copiarArchivoBinarioByteAByte(const char* origen, const char* destino) {
    std::ifstream in(origen, std::ios::binary);
    if (!in.is_open()) return false;

    std::ofstream out(destino, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        in.close();
        return false;
    }

    char buffer[4096];
    while (in.read(buffer, sizeof(buffer))) {
        out.write(buffer, in.gcount());
        if (!out.good()) {
            in.close();
            out.close();
            return false;
        }
    }
    if (in.gcount() > 0) {
        out.write(buffer, in.gcount());
    }

    bool ok = out.good();
    in.close();
    out.close();
    return ok;
}

bool OperacionesOrdenes::crearBackup(const char* carpetaDatos, char* nombreCarpetaGenerada, size_t tamNombre) {
    time_t ahora = std::time(nullptr);
    struct tm* tmInfo = std::localtime(&ahora);
    if (tmInfo != nullptr) {
        std::strftime(nombreCarpetaGenerada, tamNombre, "backup_%Y-%m-%d_%H-%M", tmInfo);
    } else {
        Formatos::copiarCadenaSegura(nombreCarpetaGenerada, "backup_sin_fecha", tamNombre);
    }

    GestorArchivos::asegurarCarpeta(nombreCarpetaGenerada);

    const char* archivos[] = {
        "taller.bin",
        "vehiculos.bin",
        "mecanicos.bin",
        "repuestos.bin",
        "ordenes.bin"
    };

    bool copioAlMenosUno = false;
    for (const char* nombreArchivo : archivos) {
        std::string rutaOrigen = std::string(carpetaDatos) + "/" + nombreArchivo;
        std::ifstream prueba(rutaOrigen, std::ios::binary);
        if (prueba.good()) {
            prueba.close();
            std::string rutaDestino = std::string(nombreCarpetaGenerada) + "/" + nombreArchivo;
            if (!copiarArchivoBinarioByteAByte(rutaOrigen.c_str(), rutaDestino.c_str())) {
                return false;
            }
            copioAlMenosUno = true;
        } else {
            prueba.close();
        }
    }

    return copioAlMenosUno;
}