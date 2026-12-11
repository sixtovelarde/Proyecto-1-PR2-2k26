#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

#include <string>

class Validaciones {
public:
    Validaciones() = delete;

    static bool noEstaVacio(const char* texto);
    static bool esEnteroNoNegativo(const std::string& texto, int& salida);
    static bool esPlacaValida(const char* placa);
    static bool esRangoAnioValido(int anio, int minAnio = 1950, int maxAnio = 2027);
    static bool esFechaValida(const char* fecha); // Formato YYYY-MM-DD
    static bool esCedulaValida(const char* cedula);
    static bool esTelefonoValido(const char* telefono);
};

#endif // VALIDACIONES_HPP