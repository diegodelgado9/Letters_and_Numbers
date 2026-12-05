#include "Dictionary.h"
#include <fstream>

using namespace std;

Dictionary::Dictionary() = default;

int Dictionary::size() const
{
    return datos.size();
}

bool Dictionary::Esta(const string &palabra) const
{
    return datos.count(palabra) > 0;
}

vector<string> Dictionary::PalabrasLongitud(int longitud) const
{
    vector<string> resultado;
    for (const string &palabra : datos)
    {
        if ((int)palabra.length() == longitud)
            resultado.push_back(palabra);
    }
    return resultado;
}

Dictionary::iterator Dictionary::begin() { return iterator(datos.begin()); }
Dictionary::iterator Dictionary::end() { return iterator(datos.end()); }
Dictionary::const_iterator Dictionary::begin() const { return const_iterator(datos.cbegin()); }
Dictionary::const_iterator Dictionary::end() const { return const_iterator(datos.cend()); }

const string &Dictionary::iterator::operator*() const { return *it; }
Dictionary::iterator &Dictionary::iterator::operator++()
{
    ++it;
    return *this;
}
bool Dictionary::iterator::operator==(const iterator &o) const { return it == o.it; }
bool Dictionary::iterator::operator!=(const iterator &o) const { return it != o.it; }

const string &Dictionary::const_iterator::operator*() const { return *it; }
Dictionary::const_iterator &Dictionary::const_iterator::operator++()
{
    ++it;
    return *this;
}
bool Dictionary::const_iterator::operator==(const const_iterator &o) const { return it == o.it; }
bool Dictionary::const_iterator::operator!=(const const_iterator &o) const { return it != o.it; }

istream &operator>>(istream &is, Dictionary &D)
{
    string palabra;
    D.datos.clear();
    while (getline(is, palabra))
        if (!palabra.empty())
            D.datos.insert(palabra);
    return is;
}

ostream &operator<<(ostream &os, const Dictionary &D)
{
    for (const string &palabra : D.datos)
        os << palabra << endl;
    return os;
}
