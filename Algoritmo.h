#ifndef ALGORITMO_H
#define ALGORITMO_H
#include <array>
#include <vector>

using Tablero = std::array<int, 9>;

class Algoritmo {
private:
    struct Nodo {
        Tablero tablero;
        int g, h, padre;
    };
    static int codificarTablero(const Tablero& tablero);
    static int contarInversiones(const Tablero& tablero);
    static bool esValido(const Tablero& tablero);
    static std::vector<Tablero> reconstruirCamino(const std::vector<Nodo>& nodos, int indice);
public:
    static bool esResoluble(const Tablero& inicio, const Tablero& meta);
    static int manhattan(const Tablero& tablero, const Tablero& meta);
    static bool sonAdyacentes(int a, int b);
    static std::vector<Tablero> generarSucesores(const Tablero& tablero);
    static std::vector<Tablero> resolver(const Tablero& inicio, const Tablero& meta);
};
#endif
