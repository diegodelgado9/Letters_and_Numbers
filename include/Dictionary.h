#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <iostream>
#include <string>
#include <set>
#include <vector>

// TDA Dictionary (Diccionario)
class Dictionary {
private:
    std::set<std::string> datos; // Palabras del diccionario

public:
    class iterator;
    class const_iterator;

    Dictionary();

    int size() const;
    bool Esta(const std::string& palabra) const;
    std::vector<std::string> PalabrasLongitud(int longitud) const;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;

    friend std::istream& operator>>(std::istream& is, Dictionary& D);
    friend std::ostream& operator<<(std::ostream& os, const Dictionary& D);
};

class Dictionary::iterator {
private:
    std::set<std::string>::iterator it;
public:
    iterator() = default;
    iterator(std::set<std::string>::iterator p) : it(p) {}

    const std::string& operator*() const;
    iterator& operator++();
    bool operator==(const iterator& otro) const;
    bool operator!=(const iterator& otro) const;
};

class Dictionary::const_iterator {
private:
    std::set<std::string>::const_iterator it;
public:
    const_iterator() = default;
    const_iterator(std::set<std::string>::const_iterator p) : it(p) {}

    const std::string& operator*() const;
    const_iterator& operator++();
    bool operator==(const const_iterator& otro) const;
    bool operator!=(const const_iterator& otro) const;
};

#endif
