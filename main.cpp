#include "Juego.h"
#include <algorithm>
#include <memory>
#include <string>

// Una sola ventana; los modos se ejecutan mediante el puntero a la clase base.
int main() {
    InitWindow(960,650,"8-Puzzle | Estructuras de Datos II");
    InitAudioDevice();
    SetTargetFPS(60);
    std::unique_ptr<Juego> modo;
    enum Pantalla { MENU, INSTRUCCIONES, CLASIFICACION, PARTIDA };
    Pantalla pantalla = MENU;
    std::vector<Resultado> clasificacion;
    int pagina = 0;
    while (!WindowShouldClose()) {
        // Procesa las acciones antes de dibujar el nuevo estado.
        if (pantalla == MENU) {
            if (Juego::botonPulsado({300,200,360,62})) {
                modo.reset(new ModoManual()); pantalla = PARTIDA;
            } else if (Juego::botonPulsado({300,282,360,62})) {
                modo.reset(new ModoInteligente()); pantalla = PARTIDA;
            } else if (Juego::botonPulsado({300,390,360,48})) {
                clasificacion = ModoManual::leerClasificacion(); pagina = 0; pantalla = CLASIFICACION;
            } else if (Juego::botonPulsado({300,450,360,48})) pantalla = INSTRUCCIONES;
            else if (Juego::botonPulsado({300,510,360,48})) break;
        } else if (pantalla == PARTIDA) {
            modo->actualizar(); // Polimorfismo: se ejecuta la version del modo activo.
            if (modo->debeRegresar()) { modo.reset(); pantalla = MENU; }
        } else {
            if (Juego::botonPulsado({24,588,180,44})) pantalla = MENU;
            else if (pantalla == CLASIFICACION) {
                if (Juego::botonPulsado({580,588,150,44}) && pagina>0) --pagina;
                if (Juego::botonPulsado({750,588,150,44}) && (pagina+1)*9<int(clasificacion.size())) ++pagina;
            }
        }
        BeginDrawing();
        ClearBackground(Color{18,26,38,255});
        if (pantalla == MENU) {
            Juego::titulo("8-PUZZLE",75,68);
            Juego::titulo("Diego Garcia Vazquez | Diego Ruiz Gonzalez",151,24);
            Juego::dibujarBoton({300,200,360,62},"Modo manual");
            Juego::dibujarBoton({300,282,360,62},"Modo inteligente");
            Juego::dibujarBoton({300,390,360,48},"Clasificacion");
            Juego::dibujarBoton({300,450,360,48},"Instrucciones");
            Juego::dibujarBoton({300,510,360,48},"Salir");
            Juego::titulo("Programacion II  |  Estructuras de Datos II",607,18);
        } else if (pantalla == PARTIDA) modo->dibujar();
        else if (pantalla == INSTRUCCIONES) {
            Juego::titulo("INSTRUCCIONES",35);
            DrawText("MODO MANUAL",70,105,26,Color{116,222,169,255});
            DrawText("1. Escribe tu alias y elige Normal o Dificil.",70,147,22,RAYWHITE);
            DrawText("2. Pulsa una ficha al lado del hueco para moverla.",70,180,22,RAYWHITE);
            DrawText("3. Usa Pista para resaltar un movimiento optimo.",70,213,22,RAYWHITE);
            DrawText("4. Ordena del 1 al 8 con el espacio vacio al final.",70,246,22,RAYWHITE);
            DrawText("Puntos: base 100 / 250, -2 por movimiento extra, -5 por pista.",70,279,20,LIGHTGRAY);
            DrawText("Minimo al ganar: 10. Solo las victorias suman puntos.",70,308,20,LIGHTGRAY);
            DrawText("MODO INTELIGENTE",70,369,26,Color{116,222,169,255});
            DrawText("1. Pulsa dos casillas de un tablero para intercambiarlas.",70,411,22,RAYWHITE);
            DrawText("2. Configura el inicio y la meta o genera un inicio aleatorio.",70,444,22,RAYWHITE);
            DrawText("3. Busca una solucion y avanza o retrocede paso a paso.",70,477,22,RAYWHITE);
            DrawText("Si no son compatibles, el juego te avisara.",70,510,20,LIGHTGRAY);
            Juego::dibujarBoton({24,588,180,44},"Volver al menu");
        } else {
            Juego::titulo("CLASIFICACION",35);
            DrawRectangleRounded({60,100,840,44},0.18f,8,Color{42,89,108,255});
            DrawText("POS.",80,112,20,RAYWHITE); DrawText("JUGADOR",165,112,20,RAYWHITE);
            DrawText("PUNTOS",515,112,20,RAYWHITE); DrawText("ULTIMA PARTIDA",685,112,20,RAYWHITE);
            if (clasificacion.empty()) Juego::titulo("Todavia no hay puntuaciones registradas.",300,24);
            for (int i=pagina*9; i<std::min(int(clasificacion.size()),pagina*9+9); ++i) {
                int y=153+(i-pagina*9)*45;
                DrawRectangleRounded({60,float(y),840,40},0.13f,6,Color{29,42,57,255});
                const Resultado& r=clasificacion[i];
                DrawText(TextFormat("%i",i+1),80,y+10,20,RAYWHITE);
                int tamNombre = 20;
                while (MeasureText(r.alias.c_str(),tamNombre)>335 && tamNombre>10) --tamNombre;
                DrawText(r.alias.c_str(),165,y+10,tamNombre,RAYWHITE);
                std::string total = std::to_string(r.puntos);
                int tam = 20;
                while (MeasureText(total.c_str(),tam)>155 && tam>10) --tam;
                DrawText(total.c_str(),515,y+10,tam,RAYWHITE);
                DrawText(r.fecha.c_str(),685,y+10,20,RAYWHITE);
            }
            DrawText(TextFormat("Pagina %i / %i",pagina+1,std::max(1,(int(clasificacion.size())+8)/9)),350,600,20,LIGHTGRAY);
            Juego::dibujarBoton({24,588,180,44},"Volver al menu");
            Juego::dibujarBoton({580,588,150,44},"Anterior",pagina>0);
            Juego::dibujarBoton({750,588,150,44},"Siguiente",(pagina+1)*9<int(clasificacion.size()));
        }
        EndDrawing();
    }
    modo.reset(); // Los sonidos se liberan antes de cerrar el dispositivo.
    if (IsAudioDeviceReady()) CloseAudioDevice();
    CloseWindow();
    return 0;
}
