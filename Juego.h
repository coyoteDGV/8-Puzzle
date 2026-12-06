#ifndef JUEGO_H
#define JUEGO_H
#include "Algoritmo.h"
#include "raylib.h"
#include <string>
#include <vector>

struct Resultado {
    std::string alias;
    long long puntos;
    std::string fecha;
};

class Juego {
protected:
    Tablero tablero{1,2,3,4,5,6,7,8,0};
    Tablero meta{1,2,3,4,5,6,7,8,0};
    bool regresarMenu = false;
    Sound sonidoMovimiento{}, sonidoPista{}, sonidoVictoria{};
    void dibujarTablero(const Tablero& estado, Rectangle area, int resaltado = -1) const;
    int detectarCasilla(Rectangle area) const;
    void intercambiarFichas(Tablero& estado, int a, int b);
    Tablero generarAleatorio(const Tablero& objetivo) const;
    void reproducir(Sound sonido) const;
public:
    Juego();
    virtual ~Juego();
    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;
    virtual void actualizar() = 0;
    virtual void dibujar() const = 0;
    bool debeRegresar() const;
    static bool botonPulsado(Rectangle area);
    static void dibujarBoton(Rectangle area, const std::string& texto, bool habilitado = true);
    static void titulo(const std::string& texto, int y, int tamano = 32);
};

class ModoManual : public Juego {
private:
    std::string alias, mensaje;
    int dificultad = 0, movimientos = 0, movimientosOptimos = 0;
    int pistasUsadas = 0, fichaSugerida = -1, puntos = 0;
    bool configurando = true, partidaTerminada = false;
    void nuevaPartida();
    void moverFicha(int casilla);
    void solicitarPista();
    void comprobarVictoria();
    int calcularPuntuacion() const;
    bool guardarPuntuacion() const;
public:
    void actualizar() override;
    void dibujar() const override;
    static std::vector<Resultado> leerClasificacion();
};

class ModoInteligente : public Juego {
private:
    int casillaSeleccionada = -1, tableroSeleccionado = -1, pasoActual = 0;
    std::vector<Tablero> solucion;
    bool mostrandoSolucion = false;
    std::string mensaje;
    void editarTablero(int numero, int casilla);
    void generarInicio();
    void buscarSolucion();
public:
    ModoInteligente();
    void actualizar() override;
    void dibujar() const override;
};
#endif
