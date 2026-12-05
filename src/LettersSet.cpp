#include "LettersSet.h"
#include <cctype>

using namespace std;

// Número de letras distintas
int LettersSet::size() const {
    return conjunto_letras.size();
}

// Devuelve la puntuación de una letra
int LettersSet::getScore(char c) const {
    auto it = conjunto_letras.find(c);
    if (it != conjunto_letras.end())
        return it->second.puntos;
    return 0;
}

// Operador [] no constante (crea la letra si no existe)
InfoLetra& LettersSet::operator[](char c) {
    return conjunto_letras[c];
}

// Operador [] constante
const InfoLetra& LettersSet::operator[](char c) const {
    return conjunto_letras.at(c);
}

// Lectura desde fichero
istream& operator>>(istream& is, LettersSet& ls) {

    string linea;
    getline(is, linea); // Saltamos cabecera

    char letra;
    InfoLetra info;
    ls.conjunto_letras.clear();

    while (is >> letra >> info.cantidad >> info.puntos) {
        ls.conjunto_letras[toupper(letra)] = info;
    }

    return is;
}

// Escritura a fichero
ostream& operator<<(ostream& os, const LettersSet& ls) {

    os << "#Letra\tCantidad\tPuntos" << endl;

    for (const auto& par : ls.conjunto_letras) {
        os << par.first << "\t"
           << par.second.cantidad << "\t"
           << par.second.puntos << endl;
    }

    return os;
}
