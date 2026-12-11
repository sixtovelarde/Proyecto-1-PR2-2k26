#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>

class Vehiculo {
private:
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio,
             int kilometraje, const char* nombrePropietario,
             const char* cedulaPropietario, const char* telefonoPropietario);

    // Getters (const)
    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool isEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // Setters con validacion (retornan false y conservan valor anterior si es invalido)
    bool setMarca(const char* nuevaMarca);
    bool setModelo(const char* nuevoModelo);
    bool setAnio(int nuevoAnio);
    bool setKilometraje(int nuevoKilometraje);
    bool setNombrePropietario(const char* nuevoNombre);
    bool setCedulaPropietario(const char* nuevaCedula);
    bool setTelefonoPropietario(const char* nuevoTelefono);

    // Metodos requeridos por GestorArchivos
    void setId(int nuevoId);
    void setEliminado(bool estado);
    void setFechaCreacion(time_t fecha);
    void setFechaUltimaModificacion(time_t fecha);

    // Validacion de completitud y tamano binario
    bool esValido() const;
    static constexpr size_t tamano() { return sizeof(Vehiculo); }
};

static_assert(std::is_trivially_copyable<Vehiculo>::value,
              "Vehiculo debe poder escribirse byte a byte");
static_assert(sizeof(Vehiculo) == 288,
              "El tamano de Vehiculo debe ser identico al del Proyecto 2 (288 bytes)");

#endif // VEHICULO_HPP