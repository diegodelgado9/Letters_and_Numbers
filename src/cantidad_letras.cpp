#include <iostream>
#include <fstream>
#include <cmath>
#include <cctype>
#include <limits>
#include "Dictionary.h"
#include "LettersSet.h"

using namespace std;

const double INFINITO = numeric_limits<double>::max();

int main(int argc, char *argv[]) {

    if (argc != 4) {
        cerr << "Uso: " << argv[0] << " <diccionario> <letras_entrada> <salida>" << endl;
        return 1;
    }

    ifstream f_dic(argv[1]);
    ifstream f_letras(argv[2]);
    ofstream f_out(argv[3]);

    if (!f_dic || !f_letras || !f_out) {
        cerr << "Error abriendo ficheros" << endl;
        return 1;
    }

    Dictionary diccionario;
    LettersSet letras_base;
    f_dic >> diccionario;
    f_letras >> letras_base;

    LettersSet resultado = letras_base;
    long long total = 0;

    const Dictionary& d_const = diccionario;

    for (Dictionary::const_iterator it = d_const.begin(); it != d_const.end(); ++it) {
        for (char c : *it) {
            char letra = toupper(c);
            if (letras_base.getCharSet().count(letra)) {
                resultado[letra].cantidad++;
                total++;
            }
        }
    }

    double min_porcentaje = INFINITO;

    for (const auto& par : resultado.getCharSet()) {
        if (par.second.cantidad > 0) {
            double p = (double)par.second.cantidad / total;
            min_porcentaje = min(min_porcentaje, p);
        }
    }

    double min_log = (min_porcentaje < INFINITO) ? -log10(min_porcentaje) : 1.0;

    for (const auto& par : resultado.getCharSet()) {
        int puntos;
        if (par.second.cantidad > 0) {
            double p = (double)par.second.cantidad / total;
            puntos = round(10 * (-log10(p) / min_log));
            puntos = max(1, min(10, puntos));
        } else {
            puntos = 10;
        }
        resultado[par.first].puntos = puntos;
    }

    f_out << resultado;
    return 0;
}
