#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cctype>
#include <map>
#include "Dictionary.h"
#include "LettersSet.h"
#include "LetterBag.h"

using namespace std;

// Guarda cuántas veces aparece cada letra
class InfoPalabra {
private:
    map<char, int> apariciones;

public:
    InfoPalabra(const string& palabra) {
        for (char c : palabra)
            apariciones[toupper(c)]++;
    }

    InfoPalabra(const vector<char>& letras) {
        for (char c : letras)
            apariciones[toupper(c)]++;
    }

    bool compatible(const InfoPalabra& disponibles) const {
        for (const auto& par : apariciones) {
            auto it = disponibles.apariciones.find(par.first);
            if (it == disponibles.apariciones.end() || it->second < par.second)
                return false;
        }
        return true;
    }
};

void mostrarResultados(const vector<string>& soluciones,
                       const LettersSet& letras,
                       char modo) {

    if (soluciones.empty()) {
        cout << "No se encontraron soluciones" << endl;
        return;
    }

    vector<pair<int,string>> ranking;

    for (const string& palabra : soluciones) {
        int valor = 0;
        if (modo == 'L') {
            valor = palabra.length();
        } else {
            for (char c : palabra)
                valor += letras.getScore(toupper(c));
        }
        ranking.push_back({valor, palabra});
    }

    sort(ranking.begin(), ranking.end(),
         [](const pair<int,string>& a, const pair<int,string>& b) {
            if (a.first != b.first) return a.first > b.first;
            return a.second < b.second;
         });

    int mejor = ranking[0].first;

    for (const auto& par : ranking) {
        if (par.first == mejor)
            cout << par.second << "\tPuntuacion: " << par.first << endl;
    }
}

int main(int argc, char *argv[]) {

    if (argc != 5) {
        cerr << "Uso: letras <diccionario> <letras> <N> <L/P>" << endl;
        return 1;
    }

    Dictionary diccionario;
    LettersSet letras;

    ifstream(argv[1]) >> diccionario;
    ifstream(argv[2]) >> letras;

    int n = stoi(argv[3]);
    char modo = toupper(argv[4][0]);

    LetterBag bolsa(letras);

    char seguir;
    do {
        vector<char> letras_disponibles = bolsa.extraerLetras(n);
        InfoPalabra info_disponibles(letras_disponibles);

        cout << "Letras: ";
        for (char c : letras_disponibles) cout << c;
        cout << endl;

        string intento;
        cout << "Tu solucion: ";
        cin >> intento;

        vector<string> mejores;
        int max_valor = -1;

        const Dictionary& d_const = diccionario;

        for (Dictionary::const_iterator it = d_const.begin();
             it != d_const.end(); ++it) {

            string palabra = *it;
            InfoPalabra info_palabra(palabra);

            if (info_palabra.compatible(info_disponibles)) {

                int valor = 0;
                if (modo == 'L') {
                    valor = palabra.length();
                } else {
                    for (char c : palabra)
                        valor += letras.getScore(toupper(c));
                }

                if (valor > max_valor) {
                    max_valor = valor;
                    mejores.clear();
                    mejores.push_back(palabra);
                } else if (valor == max_valor) {
                    mejores.push_back(palabra);
                }
            }
        }

        mostrarResultados(mejores, letras, modo);

        cout << "¿Seguir jugando? (S/N): ";
        cin >> seguir;
        seguir = toupper(seguir);

    } while (seguir == 'S');

    return 0;
}
