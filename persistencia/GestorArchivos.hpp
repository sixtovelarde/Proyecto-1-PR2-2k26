#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include "ArchivoHeader.hpp"
#include <fstream>
#include <ctime>
#include <type_traits>

#ifdef _WIN32
    #include <direct.h>
    #define CREAR_CARPETA_BIN(dir) _mkdir(dir)
#else
    #include <sys/stat.h>
    #define CREAR_CARPETA_BIN(dir) mkdir(dir, 0777)
#endif

class GestorArchivos {
public:
    GestorArchivos() = delete;

    static void asegurarCarpeta(const char* carpeta) {
        CREAR_CARPETA_BIN(carpeta);
    }

    static bool inicializarArchivo(const char* ruta, bool& creadoNuevo) {
        creadoNuevo = false;
        std::ifstream entrada(ruta, std::ios::binary);
        if (entrada.good()) {
            entrada.close();
            return true;
        }
        entrada.close();

        std::ofstream salida(ruta, std::ios::binary | std::ios::trunc);
        if (!salida.is_open()) return false;

        ArchivoHeader header{0, 1, 0, 1};
        salida.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        bool ok = salida.good();
        salida.close();
        if (ok) creadoNuevo = true;
        return ok;
    }

    static bool leerHeader(const char* ruta, ArchivoHeader& header) {
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) return false;
        archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
        bool ok = archivo.gcount() == static_cast<std::streamsize>(sizeof(ArchivoHeader));
        archivo.close();
        return ok;
    }

    static bool actualizarHeader(const char* ruta, const ArchivoHeader& header) {
        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) return false;
        archivo.seekp(0, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        bool ok = archivo.good();
        archivo.close();
        return ok;
    }

    template <typename T>
    static long long calcularOffset(int id) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        long long indiceFisico = static_cast<long long>(id) - 1;
        return static_cast<long long>(sizeof(ArchivoHeader)) +
               indiceFisico * static_cast<long long>(T::tamano());
    }

    template <typename T>
    static bool guardar(const char* ruta, T& registro) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) return false;

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) return false;

        time_t ahora = std::time(nullptr);
        registro.setId(header.proximoID);
        registro.setEliminado(false);
        registro.setFechaCreacion(ahora);
        registro.setFechaUltimaModificacion(ahora);

        long long offset = calcularOffset<T>(registro.getId());
        archivo.seekp(offset, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&registro), T::tamano());
        if (!archivo.good()) {
            archivo.close();
            return false;
        }
        archivo.close();

        header.cantidadRegistros++;
        header.registrosActivos++;
        header.proximoID++;
        return actualizarHeader(ruta, header);
    }

    template <typename T>
    static EstadoLecturaRegistro leerPorID(const char* ruta, int id, T& salida, long long* offsetUsado = nullptr) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        if (id <= 0) return REGISTRO_NO_EXISTE;

        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) return REGISTRO_ERROR_ARCHIVO;
        if (id >= header.proximoID) return REGISTRO_NO_EXISTE;

        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) return REGISTRO_ERROR_ARCHIVO;

        long long offset = calcularOffset<T>(id);
        if (offsetUsado != nullptr) *offsetUsado = offset;

        archivo.seekg(offset, std::ios::beg);
        archivo.read(reinterpret_cast<char*>(&salida), T::tamano());
        bool ok = archivo.gcount() == static_cast<std::streamsize>(T::tamano());
        archivo.close();

        if (!ok) return REGISTRO_ERROR_ARCHIVO;
        if (salida.isEliminado()) return REGISTRO_ELIMINADO;
        return REGISTRO_ENCONTRADO;
    }

    template <typename T>
    static bool sobrescribir(const char* ruta, T& registro) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        if (registro.getId() <= 0) return false;

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) return false;

        registro.setFechaUltimaModificacion(std::time(nullptr));
        long long offset = calcularOffset<T>(registro.getId());
        archivo.seekp(offset, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&registro), T::tamano());
        bool ok = archivo.good();
        archivo.close();
        return ok;
    }

    template <typename T>
    static bool marcarEliminado(const char* ruta, int id) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) return false;
        if (id <= 0 || id >= header.proximoID) return false;

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) return false;

        long long offset = calcularOffset<T>(id);
        T actual{};
        archivo.seekg(offset, std::ios::beg);
        archivo.read(reinterpret_cast<char*>(&actual), T::tamano());
        if (archivo.gcount() != static_cast<std::streamsize>(T::tamano()) || actual.isEliminado()) {
            archivo.close();
            return false;
        }

        actual.setEliminado(true);
        actual.setFechaUltimaModificacion(std::time(nullptr));
        archivo.seekp(offset, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&actual), T::tamano());
        bool ok = archivo.good();
        archivo.close();

        if (!ok) return false;

        header.registrosActivos--;
        return actualizarHeader(ruta, header);
    }

    static bool contarActivos(const char* ruta, int& activos) {
        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) return false;
        activos = header.registrosActivos;
        return true;
    }

    // Recorrido generico secuencial: recibe una funcion/lambda que devuelve false si desea detener el recorrido
    template <typename T, typename Funcion>
    static bool recorrerRegistros(const char* ruta, Funcion callback) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        ArchivoHeader header{};
        if (!leerHeader(ruta, header)) return false;

        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) return false;

        archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
        T actual{};
        for (int i = 0; i < header.cantidadRegistros; i++) {
            archivo.read(reinterpret_cast<char*>(&actual), T::tamano());
            if (archivo.gcount() != static_cast<std::streamsize>(T::tamano())) break;
            if (!callback(actual)) {
                break;
            }
        }
        archivo.close();
        return true;
    }

    // Para archivos de registro unico como taller.bin
    template <typename T>
    static bool guardarUnico(const char* ruta, T& registro) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
        if (!archivo.is_open()) return false;

        time_t ahora = std::time(nullptr);
        registro.setFechaCreacion(ahora);
        registro.setFechaUltimaModificacion(ahora);

        archivo.write(reinterpret_cast<const char*>(&registro), T::tamano());
        bool ok = archivo.good();
        archivo.close();
        return ok;
    }

    template <typename T>
    static bool leerUnico(const char* ruta, T& salida) {
        static_assert(std::is_trivially_copyable<T>::value, "El tipo T debe ser trivialmente copiable");
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo.is_open()) return false;
        archivo.read(reinterpret_cast<char*>(&salida), T::tamano());
        bool ok = archivo.gcount() == static_cast<std::streamsize>(T::tamano());
        archivo.close();
        return ok;
    }
};

#endif // GESTOR_ARCHIVOS_HPP