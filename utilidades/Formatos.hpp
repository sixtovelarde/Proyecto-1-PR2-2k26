#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <string>
#include <ctime>

class Formatos {
public:
    Formatos() = delete;

    static void aMayusculasInPlace(char* texto);
    static std::string aMinusculas(const char* texto);
    static bool contieneSubcadenaIgnoreCase(const char* texto, const char* subcadena);
    static std::string formatearFechaHora(time_t tiempo);
    static void copiarCadenaSegura(char* destino, const char* origen, size_t tamDestino);
};

#endif // FORMATOS_HPP