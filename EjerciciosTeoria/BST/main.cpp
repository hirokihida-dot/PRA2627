/*
 * Ejercicio BST Clase
 *
 * Integrantes del grupo:
 *   - Carlos Rams Aleixandre
 *   - Jiesen Ji
 *   - Andrea Luisa Calderón Savu
 *
 */
#include <iostream>
#include <fstream>
#include <string>
#include "arbol.h"

using namespace std;

int main(int argc, char *argv[]) {
    string fichero = (argc > 1) ? argv[1] : "input.txt";
    ifstream f(fichero);
    if (!f) {
        cerr << "No se pudo abrir el fichero " << fichero << endl;
        return 1;
    }

    // 1. Leer la línea de instrucciones L/R
    string instr;
    getline(f, instr);
    if (!instr.empty() && instr.back() == '\r') instr.pop_back();
    if (instr.empty()) {
        cerr << "No hay instrucciones" << endl;
        return 1;
    }

    // 2. Leer los nodos y guardarlos en el árbol binario
    //    Formato: AAA = (BBB, CCC)
    Arbol arbol;
    string linea;
    while (getline(f, linea)) {
        if (linea.size() < 16) continue;          // líneas vacías
        string clave = linea.substr(0, 3);
        string izq   = linea.substr(7, 3);
        string der   = linea.substr(12, 3);
        arbol.insertar(clave, izq, der);
    }

    // 3. Recorrer la red desde AAA hasta ZZZ
    NodoArbol *actual = arbol.buscar("AAA");
    if (actual == nullptr) {
        cerr << "No existe el nodo AAA" << endl;
        return 1;
    }

    long pasos = 0;
    while (actual->clave != "ZZZ") {
        char dir = instr[pasos % instr.size()];   // las instrucciones se repiten
        const string &siguiente = (dir == 'L') ? actual->izq : actual->der;
        actual = arbol.buscar(siguiente);
        if (actual == nullptr) {
            cerr << "Nodo " << siguiente << " no encontrado" << endl;
            return 1;
        }
        pasos++;
    }

    cout << "Pasos necesarios para llegar a ZZZ: " << pasos << endl;
    return 0;
}
