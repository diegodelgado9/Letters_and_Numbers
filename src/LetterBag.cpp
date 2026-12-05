#include "LetterBag.h"
#include <algorithm>
#include <chrono>

using namespace std;

// Constructor: crea la bolsa de letras a partir del LettersSet
LetterBag::LetterBag(const LettersSet& conjunto) {

    // Inicializamos el generador aleatorio con el tiempo actual
    generador.seed(chrono::system_clock::now().time_since_epoch().count());

    // Añadimos cada letra tantas veces como indique su cantidad
    for (const auto& par : conjunto.getCharSet()) {
        for (int i = 0; i < par.second.cantidad; ++i) {
            bolsa_letras.push_back(par.first);
        }
    }

    // Mezclamos la bolsa
    shuffle(bolsa_letras.begin(), bolsa_letras.end(), generador);
}

// Número de letras disponibles
int LetterBag::size() const {
    return bolsa_letras.size();
}

// Extrae una letra aleatoria sin reemplazamiento
char LetterBag::extraerLetra() {

    if (bolsa_letras.empty())
        return '\0';

    uniform_int_distribution<int> dist(0, bolsa_letras.size() - 1);
    int posicion = dist(generador);

    char letra = bolsa_letras[posicion];

    // Eliminación eficiente
    bolsa_letras[posicion] = bolsa_letras.back();
    bolsa_letras.pop_back();

    return letra;
}

// Extrae N letras
vector<char> LetterBag::extraerLetras(int n) {

    vector<char> resultado;
    n = min(n, (int)bolsa_letras.size());

    for (int i = 0; i < n; ++i)
        resultado.push_back(extraerLetra());

    return resultado;
}

// Inserta una letra de nuevo en la bolsa
void LetterBag::insertarLetra(char c) {
    bolsa_letras.push_back(c);
}
