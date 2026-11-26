/*
 * arbol.h
 *
 * Cada nodo del árbol guarda una etiqueta de la red (p. ej. "AAA") como clave,
 * y las etiquetas de sus destinos izquierdo (L) y derecho (R).
 * El árbol se ordena alfabéticamente por la clave.
 */
#ifndef ARBOL_H
#define ARBOL_H

#include <string>

struct NodoArbol {
    std::string clave;     // nombre del nodo de la red
    std::string izq;       // destino si la instrucción es L
    std::string der;       // destino si la instrucción es R
    NodoArbol *hijoIzq;    // subárbol con claves menores
    NodoArbol *hijoDer;    // subárbol con claves mayores

    NodoArbol(const std::string &c, const std::string &i, const std::string &d)
        : clave(c), izq(i), der(d), hijoIzq(nullptr), hijoDer(nullptr) {}
};

class Arbol {
private:
    NodoArbol *raiz;

    // Libera la memoria de un subárbol (recorrido postorden)
    void liberar(NodoArbol *n) {
        if (n == nullptr) return;
        liberar(n->hijoIzq);
        liberar(n->hijoDer);
        delete n;
    }

public:
    Arbol() : raiz(nullptr) {}
    ~Arbol() { liberar(raiz); }

    // No se permite copiar el árbol (evita dobles liberaciones)
    Arbol(const Arbol &) = delete;
    Arbol &operator=(const Arbol &) = delete;

    // Inserta un nodo en el ABB (versión iterativa)
    void insertar(const std::string &clave, const std::string &izq,
                  const std::string &der) {
        if (raiz == nullptr) {
            raiz = new NodoArbol(clave, izq, der);
            return;
        }
        NodoArbol *actual = raiz;
        while (true) {
            if (clave < actual->clave) {
                if (actual->hijoIzq == nullptr) {
                    actual->hijoIzq = new NodoArbol(clave, izq, der);
                    return;
                }
                actual = actual->hijoIzq;
            } else if (clave > actual->clave) {
                if (actual->hijoDer == nullptr) {
                    actual->hijoDer = new NodoArbol(clave, izq, der);
                    return;
                }
                actual = actual->hijoDer;
            } else {
                // Clave repetida: se actualizan los destinos
                actual->izq = izq;
                actual->der = der;
                return;
            }
        }
    }

    // Busca un nodo por su clave. Devuelve nullptr si no existe.
    NodoArbol *buscar(const std::string &clave) const {
        NodoArbol *actual = raiz;
        while (actual != nullptr) {
            if (clave == actual->clave) return actual;
            actual = (clave < actual->clave) ? actual->hijoIzq : actual->hijoDer;
        }
        return nullptr;
    }
};

#endif // ARBOL_H
