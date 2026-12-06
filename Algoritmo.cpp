#include "Algoritmo.h"
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <queue>
#include <unordered_map>
#include <utility>

// Convierte nueve digitos en una clave unica (incluido un cero inicial).
int Algoritmo::codificarTablero(const Tablero& tablero) {
    int clave = 0;
    for (int ficha : tablero) clave = clave * 10 + ficha;
    return clave;
}

// Comprueba que cada numero del 0 al 8 aparezca exactamente una vez.
bool Algoritmo::esValido(const Tablero& tablero) {
    std::array<bool, 9> vistos{};
    for (int ficha : tablero) {
        if (ficha < 0 || ficha > 8 || vistos[ficha]) return false;
        vistos[ficha] = true;
    }
    return true;
}

// Cuenta pares fuera de orden, sin considerar el espacio vacio.
int Algoritmo::contarInversiones(const Tablero& tablero) {
    int inversiones = 0;
    for (int i = 0; i < 9; ++i)
        for (int j = i + 1; j < 9; ++j)
            if (tablero[i] && tablero[j] && tablero[i] > tablero[j]) ++inversiones;
    return inversiones;
}

// En un tablero de ancho impar, las paridades deben coincidir.
bool Algoritmo::esResoluble(const Tablero& inicio, const Tablero& meta) {
    return esValido(inicio) && esValido(meta) &&
           contarInversiones(inicio) % 2 == contarInversiones(meta) % 2;
}

// Suma las distancias horizontal y vertical respecto a la meta elegida.
int Algoritmo::manhattan(const Tablero& tablero, const Tablero& meta) {
    std::array<int, 9> posicion{};
    for (int i = 0; i < 9; ++i) posicion[meta[i]] = i;
    int distancia = 0;
    for (int i = 0; i < 9; ++i) {
        if (!tablero[i]) continue;
        int destino = posicion[tablero[i]];
        distancia += std::abs(i / 3 - destino / 3) + std::abs(i % 3 - destino % 3);
    }
    return distancia;
}

// Evita movimientos diagonales o saltos entre los extremos de dos filas.
bool Algoritmo::sonAdyacentes(int a, int b) {
    return a >= 0 && a < 9 && b >= 0 && b < 9 &&
           std::abs(a / 3 - b / 3) + std::abs(a % 3 - b % 3) == 1;
}

// Genera solo los estados alcanzables con un movimiento legal.
std::vector<Tablero> Algoritmo::generarSucesores(const Tablero& tablero) {
    std::vector<Tablero> sucesores;
    int vacio = int(std::find(tablero.begin(), tablero.end(), 0) - tablero.begin());
    for (int i = 0; i < 9; ++i) {
        if (!sonAdyacentes(i, vacio)) continue;
        Tablero siguiente = tablero;
        std::swap(siguiente[i], siguiente[vacio]);
        sucesores.push_back(siguiente);
    }
    return sucesores;
}

// Sigue los indices de los padres desde la meta y luego invierte el camino.
std::vector<Tablero> Algoritmo::reconstruirCamino(const std::vector<Nodo>& nodos, int indice) {
    std::vector<Tablero> camino;
    while (indice != -1) {
        camino.push_back(nodos[indice].tablero);
        indice = nodos[indice].padre;
    }
    std::reverse(camino.begin(), camino.end());
    return camino;
}

// A*: prioridad f = g + h; en empate se prefiere menor h.
std::vector<Tablero> Algoritmo::resolver(const Tablero& inicio, const Tablero& meta) {
    if (!esResoluble(inicio, meta)) return {};
    using Entrada = std::pair<std::pair<int, int>, int>; // {{f,h}, indice}
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<Entrada>> pendientes;
    std::unordered_map<int, int> mejorCosto;
    std::vector<Nodo> nodos;
    int h = manhattan(inicio, meta);
    nodos.push_back({inicio, 0, h, -1});
    pendientes.push({{h, h}, 0});
    mejorCosto[codificarTablero(inicio)] = 0;

    while (!pendientes.empty()) {
        int indice = pendientes.top().second;
        pendientes.pop();
        // Copia: push_back puede invalidar referencias al vector.
        Nodo actual = nodos[indice];
        if (actual.g != mejorCosto.at(codificarTablero(actual.tablero))) continue;
        if (actual.tablero == meta) return reconstruirCamino(nodos, indice);
        for (const Tablero& siguiente : generarSucesores(actual.tablero)) {
            int clave = codificarTablero(siguiente), g = actual.g + 1;
            auto it = mejorCosto.find(clave);
            // Descarta caminos repetidos que no mejoran el costo conocido.
            if (it != mejorCosto.end() && it->second <= g) continue;
            mejorCosto[clave] = g;
            h = manhattan(siguiente, meta);
            nodos.push_back({siguiente, g, h, indice});
            pendientes.push({{g + h, h}, int(nodos.size()) - 1});
        }
    }
    return {}; // No hay camino.
}
