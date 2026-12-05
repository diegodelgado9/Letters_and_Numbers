#ifndef LETTERBAG_H
#define LETTERBAG_H

#include <vector>
#include <random>
#include "LettersSet.h"

// TDA Bolsa de Letras
class LetterBag {
private:
    std::vector<char> bolsa_letras;   // Letras disponibles
    std::default_random_engine generador; // Generador aleatorio

public:
    LetterBag() = default;
    LetterBag(const LettersSet& conjunto);

    int size() const;

    char extraerLetra();
    std::vector<char> extraerLetras(int n);

    void insertarLetra(char c);
};

#endif
