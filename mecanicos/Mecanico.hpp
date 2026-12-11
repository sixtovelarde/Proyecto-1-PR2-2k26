#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

class Mecanico {
private:
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Mecanico();
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);

    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool isEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    bool setNombre(const char* nuevoNombre);
    bool setCedula(const char* nuevaCedula);
    bool setEspecialidad(const char* nuevaEspecialidad);
    bool setFechaIngreso(const char* nuevaFecha);

    // Requeridos por GestorArchivos
    void setId(int nuevoId);
    void setEliminado(bool estado);
    void setFechaCreacion(time_t fecha);
    void setFechaUltimaModificacion(time_t fecha);

    static bool esEspecialidadValida(const char* esp);
    bool esValido() const;
    static constexpr size_t tamano() { return sizeof(Mecanico); }
};

static_assert(std::is_trivially_copyable<Mecanico>::value,
              "Mecanico debe poder escribirse byte a byte");
static_assert(sizeof(Mecanico) == 176,
              "El tamano de Mecanico debe ser identico al del Proyecto 2 (176 bytes)");

#endif // MECANICO_HPP