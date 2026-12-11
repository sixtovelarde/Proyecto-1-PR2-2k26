#include "Formatos.hpp"
#include <cctype>
#include <cstring>

void Formatos::aMayusculasInPlace(char* texto) {
    if (texto == nullptr) return;
    for (size_t i = 0; texto[i] != '\0'; i++) {
        texto[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(texto[i])));
    }
}

std::string Formatos::aMinusculas(const char* texto) {
    if (texto == nullptr) return "";
    std::string res(texto);
    for (char& c : res) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return res;
}

bool Formatos::contieneSubcadenaIgnoreCase(const char* texto, const char* subcadena) {
    std::string base = aMinusculas(texto);
    std::string sub = aMinusculas(subcadena);
    return base.find(sub) != std::string::npos;
}

std::string Formatos::formatearFechaHora(time_t tiempo) {
    if (tiempo <= 0) return "N/A";
    struct tm* info = std::localtime(&tiempo);
    if (info == nullptr) return "N/A";
    char buffer[25];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", info);
    return std::string(buffer);
}

void Formatos::copiarCadenaSegura(char* destino, const char* origen, size_t tamDestino) {
    if (destino == nullptr || tamDestino == 0) return;
    if (origen == nullptr) {
        destino[0] = '\0';
        return;
    }
    std::strncpy(destino, origen, tamDestino - 1);
    destino[tamDestino - 1] = '\0';
}