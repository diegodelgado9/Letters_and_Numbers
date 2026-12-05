#include <iostream>
#include <fstream>
#include <vector>
#include "Dictionary.h"

using namespace std;

int main(int argc, char *argv[]) {

    if (argc != 2) {
        cout << "Uso: testdiccionario <fichero_diccionario>" << endl;
        return 0;
    }

    ifstream fichero(argv[1]);
    if (!fichero) {
        cout << "No se pudo abrir el fichero" << endl;
        return 0;
    }

    Dictionary diccionario;
    cout << "Cargando diccionario..." << endl;
    fichero >> diccionario;

    cout << "Total de palabras: " << diccionario.size() << endl;

    int longitud;
    cout << "Dime una longitud: ";
    cin >> longitud;

    vector<string> palabras = diccionario.PalabrasLongitud(longitud);

    cout << "Palabras de longitud " << longitud << ":" << endl;
    for (const string& p : palabras)
        cout << p << endl;

    cout << "Total: " << palabras.size() << endl;

    string palabra;
    cout << "Dime una palabra: ";
    cin >> palabra;

    if (diccionario.Esta(palabra))
        cout << "La palabra existe" << endl;
    else
        cout << "La palabra no existe" << endl;

    return 0;
}
