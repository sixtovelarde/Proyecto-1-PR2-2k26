#include "Validaciones.hpp"
#include <cstring>
#include <cctype>

bool Validaciones::noEstaVacio(const char* texto) {
    if (texto == nullptr) return false;
    for (size_t i = 0; texto[i] != '\0'; i++) {
        if (!std::isspace(static_cast<unsigned char>(texto[i]))) {
            return true;
        }
    }
    return false;
}

bool Validaciones::esEnteroNoNegativo(const std::string& texto, int& salida) {
    size_t inicio = 0;
    while (inicio < texto.size() && std::isspace(static_cast<unsigned char>(texto[inicio]))) {
        inicio++;
    }
    size_t fin = texto.size();
    while (fin > inicio && std::isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        fin--;
    }

    if (inicio >= fin) return false;

    for (size_t i = inicio; i < fin; i++) {
        if (!std::isdigit(static_cast<unsigned char>(texto[i]))) {
            return false;
        }
    }

    try {
        salida = std::stoi(texto.substr(inicio, fin - inicio));
        return true;
    } catch (...) {
        return false;
    }
}

bool Validaciones::esPlacaValida(const char* placa) {
    if (placa == nullptr) return false;
    size_t len = std::strlen(placa);
    if (len < 6 || len > 7) return false;

    for (size_t i = 0; i < len; i++) {
        if (!std::isalnum(static_cast<unsigned char>(placa[i]))) {
            return false;
        }
    }
    return true;
}

bool Validaciones::esRangoAnioValido(int anio, int minAnio, int maxAnio) {
    return anio >= minAnio && anio <= maxAnio;
}

bool Validaciones::esFechaValida(const char* fecha) {
    if (fecha == nullptr || std::strlen(fecha) != 10) return false;
    if (fecha[4] != '-' || fecha[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(fecha[i]))) return false;
    }

    int mes = (fecha[5] - '0') * 10 + (fecha[6] - '0');
    int dia = (fecha[8] - '0') * 10 + (fecha[9] - '0');
    return (mes >= 1 && mes <= 12) && (dia >= 1 && dia <= 31);
}

bool Validaciones::esCedulaValida(const char* cedula) {
    if (cedula == nullptr) return false;
    size_t len = std::strlen(cedula);
    if (len < 5 || len > 19) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = static_cast<unsigned char>(cedula[i]);
        if (!std::isalnum(c) && c != '-') return false;
    }
    return true;
}

bool Validaciones::esTelefonoValido(const char* telefono) {
    if (telefono == nullptr) return false;
    size_t len = std::strlen(telefono);
    if (len < 7 || len > 19) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = static_cast<unsigned char>(telefono[i]);
        if (!std::isdigit(c) && c != '-' && c != '+' && c != ' ') return false;
    }
    return true;
}