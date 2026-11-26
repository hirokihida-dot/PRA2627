#ifndef HASH_H
#define HASH_H

#include <string>
#include <vector>

// Tabla hash que asocia un código corto (clave) con una URL completa (valor).
// Las colisiones se resuelven con direccionamiento abierto (sondeo lineal).
class Hash {
public:
    // Crea una tabla vacía de TAMANO posiciones.
    Hash() : tabla(TAMANO) {}

    // Inserta clave -> url. Devuelve false si la clave ya existe o si la
    // tabla está llena.
    bool insertar(const std::string& key, const std::string& url) {
        int inicio = hash(key);
        for (int i = 0; i < TAMANO; i++) {
            Celda& c = tabla[(inicio + i) % TAMANO];
            if (!c.ocupada) {
                c.ocupada = true;
                c.key = key;
                c.url = url;
                return true;
            }
            if (c.key == key)
                return false;
        }
        return false;
    }

    // Devuelve la url guardada para la clave, o "" si no está en la tabla.
    std::string buscar(const std::string& key) const {
        int inicio = hash(key);
        for (int i = 0; i < TAMANO; i++) {
            const Celda& c = tabla[(inicio + i) % TAMANO];
            if (!c.ocupada)
                return "";
            if (c.key == key)
                return c.url;
        }
        return "";
    }

private:
    // Tamaño de la tabla: primer número primo mayor que 200.
    static const int TAMANO = 211;

    struct Celda {
        bool ocupada = false;
        std::string key;
        std::string url;
    };

    std::vector<Celda> tabla;

    // Código posicional (Horner): h = h * x + char[i], aplicando el módulo
    // en cada paso para que el valor nunca desborde.
    int hash(const std::string& key) const {
        const long x = 31;
        long h = 0;
        for (unsigned char c : key)
            h = (h * x + c) % TAMANO;
        return h;
    }
};

#endif
