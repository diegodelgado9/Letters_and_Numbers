#ifndef LETTERSSET_H
#define LETTERSSET_H

#include <iostream>
#include <map>

struct InfoLetra {
    int cantidad = 0;
    int puntos = 0;
};

class LettersSet {
private:
    std::map<char, InfoLetra> conjunto_letras;

public:
    LettersSet() = default;

    int size() const;
    int getScore(char c) const;

    InfoLetra& operator[](char c);
    const InfoLetra& operator[](char c) const;

    friend std::istream& operator>>(std::istream& is, LettersSet& ls);
    friend std::ostream& operator<<(std::ostream& os, const LettersSet& ls);

    const std::map<char, InfoLetra>& getCharSet() const {
        return conjunto_letras;
    }
};

#endif
