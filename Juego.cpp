#include "Juego.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <limits>
#include <sstream>
#include <unordered_map>

// Carga efectos si existen; la ausencia de audio no impide jugar.
Juego::Juego() {
    if (!IsAudioDeviceReady()) return;
    if (FileExists("assets/sonidos/movimiento.wav")) sonidoMovimiento = LoadSound("assets/sonidos/movimiento.wav");
    if (FileExists("assets/sonidos/pista.wav")) sonidoPista = LoadSound("assets/sonidos/pista.wav");
    if (FileExists("assets/sonidos/victoria.wav")) sonidoVictoria = LoadSound("assets/sonidos/victoria.wav");
}

// Libera los efectos antes de cerrar el dispositivo de audio.
Juego::~Juego() {
    if (sonidoMovimiento.frameCount) UnloadSound(sonidoMovimiento);
    if (sonidoPista.frameCount) UnloadSound(sonidoPista);
    if (sonidoVictoria.frameCount) UnloadSound(sonidoVictoria);
}

// Reproduce un efecto solo si se cargo correctamente.
void Juego::reproducir(Sound sonido) const {
    if (IsAudioDeviceReady() && sonido.frameCount) PlaySound(sonido);
}

// Permite al programa principal recuperar el menu sin cerrar la ventana.
bool Juego::debeRegresar() const { return regresarMenu; }

// Detecta un clic dentro del rectangulo de un boton.
bool Juego::botonPulsado(Rectangle area) {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), area);
}

// Dibuja botones con retroalimentacion al pasar el cursor.
void Juego::dibujarBoton(Rectangle area, const std::string& texto, bool habilitado) {
    Color color = !habilitado ? Color{53,61,74,255} :
        CheckCollisionPointRec(GetMousePosition(), area) ? Color{54,133,139,255} : Color{42,89,108,255};
    DrawRectangleRounded(area, 0.22f, 8, color);
    DrawText(texto.c_str(), int(area.x + (area.width - MeasureText(texto.c_str(), 20))/2),
             int(area.y + (area.height - 20)/2), 20, habilitado ? RAYWHITE : GRAY);
}

// Centra un encabezado en la ventana.
void Juego::titulo(const std::string& texto, int y, int tamano) {
    DrawText(texto.c_str(), (GetScreenWidth() - MeasureText(texto.c_str(), tamano))/2, y, tamano, RAYWHITE);
}

// Dibuja cualquier tablero; resaltado es un indice, no el valor de la ficha.
void Juego::dibujarTablero(const Tablero& estado, Rectangle area, int resaltado) const {
    DrawRectangleRounded(area, 0.06f, 8, Color{24,33,46,255});
    float lado = area.width / 3;
    for (int i = 0; i < 9; ++i) {
        Rectangle celda{area.x + (i%3)*lado + 5, area.y + (i/3)*lado + 5, lado-10, lado-10};
        Color color = i == resaltado ? Color{205,146,51,255} :
                      estado[i] ? Color{53,91,125,255} : Color{15,22,32,255};
        DrawRectangleRounded(celda, 0.12f, 8, color);
        if (estado[i]) {
            std::string numero = std::to_string(estado[i]);
            int tam = int(lado*0.43f);
            DrawText(numero.c_str(), int(celda.x+(celda.width-MeasureText(numero.c_str(),tam))/2),
                     int(celda.y+(celda.height-tam)/2), tam, RAYWHITE);
        }
    }
}

// Convierte un clic dentro de un tablero cuadrado en un indice de 0 a 8.
int Juego::detectarCasilla(Rectangle area) const {
    if (!botonPulsado(area)) return -1;
    Vector2 p = GetMousePosition();
    int fila = int((p.y-area.y)/(area.height/3)), col = int((p.x-area.x)/(area.width/3));
    return fila >= 0 && fila < 3 && col >= 0 && col < 3 ? fila*3+col : -1;
}

// Intercambia dos posiciones y reproduce el sonido de movimiento.
void Juego::intercambiarFichas(Tablero& estado, int a, int b) {
    if (a < 0 || a >= 9 || b < 0 || b >= 9 || a == b) return;
    std::swap(estado[a], estado[b]);
    reproducir(sonidoMovimiento);
}

// Baraja y ajusta la paridad para garantizar compatibilidad con la meta.
Tablero Juego::generarAleatorio(const Tablero& objetivo) const {
    Tablero estado = objetivo;
    for (int i = 8; i > 0; --i) std::swap(estado[i], estado[GetRandomValue(0,i)]);
    if (!Algoritmo::esResoluble(estado, objetivo)) {
        int a = int(std::find(estado.begin(), estado.end(), 1)-estado.begin());
        int b = int(std::find(estado.begin(), estado.end(), 2)-estado.begin());
        std::swap(estado[a], estado[b]);
    }
    if (estado == objetivo) estado = Algoritmo::generarSucesores(estado).front();
    return estado;
}

// Genera una partida cuya distancia optima pertenece al rango del nivel.
void ModoManual::nuevaPartida() {
    int minimo = dificultad == 0 ? 5 : 20, maximo = dificultad == 0 ? 12 : 31;
    std::vector<Tablero> camino;
    for (int intento = 0; intento < 60; ++intento) {
        if (dificultad == 0) {
            tablero = meta;
            Tablero anterior = meta;
            int pasos = GetRandomValue(5,12);
            for (int i = 0; i < pasos; ++i) {
                auto vecinos = Algoritmo::generarSucesores(tablero);
                vecinos.erase(std::remove(vecinos.begin(), vecinos.end(), anterior), vecinos.end());
                anterior = tablero;
                tablero = vecinos[GetRandomValue(0,int(vecinos.size())-1)];
            }
        } else tablero = generarAleatorio(meta);
        camino = Algoritmo::resolver(tablero, meta);
        int distancia = int(camino.size())-1;
        if (distancia >= minimo && distancia <= maximo) break;
        camino.clear();
    }
    // Respaldo acotado: una configuracion conocida de distancia 31.
    if (camino.empty()) {
        Tablero dificil{8,6,7,2,5,4,3,0,1};
        camino = Algoritmo::resolver(dificil, meta);
        if (dificultad == 0) {
            tablero = camino[camino.size()-1-GetRandomValue(5,12)];
            camino = Algoritmo::resolver(tablero, meta);
        } else tablero = dificil;
    }
    movimientosOptimos = int(camino.size())-1;
    movimientos = pistasUsadas = puntos = 0;
    fichaSugerida = -1;
    partidaTerminada = configurando = false;
    mensaje.clear();
}

// Solo las fichas vecinas al espacio vacio pueden moverse.
void ModoManual::moverFicha(int casilla) {
    int vacio = int(std::find(tablero.begin(), tablero.end(), 0)-tablero.begin());
    if (!Algoritmo::sonAdyacentes(casilla, vacio)) return;
    intercambiarFichas(tablero, casilla, vacio);
    ++movimientos;
    fichaSugerida = -1;
    comprobarVictoria();
}

// El primer paso de la solucion optima identifica la ficha sugerida.
void ModoManual::solicitarPista() {
    auto camino = Algoritmo::resolver(tablero, meta);
    if (camino.size() < 2) return;
    fichaSugerida = int(std::find(camino[1].begin(), camino[1].end(),0)-camino[1].begin());
    ++pistasUsadas;
    reproducir(sonidoPista);
}

// Aplica las penalizaciones solo al terminar una partida manual.
int ModoManual::calcularPuntuacion() const {
    int base = dificultad == 0 ? 100 : 250;
    long long total = base - 2LL*std::max(0,movimientos-movimientosOptimos) - 5LL*pistasUsadas;
    return int(std::max(10LL,total));
}

// Guarda un registro por victoria; la fecha usa el reloj local del equipo.
bool ModoManual::guardarPuntuacion() const {
    std::ofstream archivo("puntuaciones.txt", std::ios::app);
    std::time_t ahora = std::time(nullptr);
    std::tm* local = std::localtime(&ahora);
    char fecha[11] = "0000-00-00";
    if (local) std::strftime(fecha,sizeof(fecha),"%Y-%m-%d",local);
    archivo << alias << '\t' << puntos << '\t' << fecha << '\n';
    archivo.flush();
    return bool(archivo);
}

// Registra la victoria una sola vez e informa un posible error de escritura.
void ModoManual::comprobarVictoria() {
    if (tablero != meta || partidaTerminada) return;
    partidaTerminada = true;
    puntos = calcularPuntuacion();
    mensaje = guardarPuntuacion() ? "Puntuacion guardada." : "Error: no se pudo guardar.";
    reproducir(sonidoVictoria);
}

// Agrupa registros por alias y ordena de mayor a menor puntuacion acumulada.
std::vector<Resultado> ModoManual::leerClasificacion() {
    std::ifstream archivo("puntuaciones.txt");
    std::unordered_map<std::string, Resultado> acumulados;
    std::string linea;
    while (std::getline(archivo,linea)) {
        std::istringstream entrada(linea);
        std::string nombre, cantidad, fecha;
        if (!std::getline(entrada,nombre,'\t') || !std::getline(entrada,cantidad,'\t') ||
            !std::getline(entrada,fecha) || nombre.empty() || nombre.size()>20 || fecha.size()!=10) continue;
        std::istringstream numero(cantidad);
        long long puntosLeidos;
        char sobrante;
        if (!(numero >> puntosLeidos) || (numero >> sobrante) || puntosLeidos < 10 || puntosLeidos > 250) continue;
        auto& r = acumulados[nombre];
        r.alias = nombre;
        if (r.puntos <= std::numeric_limits<long long>::max()-puntosLeidos) r.puntos += puntosLeidos;
        if (fecha > r.fecha) r.fecha = fecha;
    }
    std::vector<Resultado> lista;
    for (const auto& par : acumulados) lista.push_back(par.second);
    std::sort(lista.begin(),lista.end(),[](const Resultado& a,const Resultado& b) {
        return a.puntos != b.puntos ? a.puntos > b.puntos : a.alias < b.alias;
    });
    return lista;
}

// Procesa la configuracion inicial o los clics de una partida manual.
void ModoManual::actualizar() {
    if (botonPulsado({24,588,180,44})) { regresarMenu = true; return; }
    if (configurando) {
        for (int c = GetCharPressed(); c > 0; c = GetCharPressed()) {
            if (c < 128 && (std::isalnum(c) || c==' ' || c=='_' || c=='-') && alias.size()<20)
                alias += char(c);
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !alias.empty()) alias.pop_back();
        if (botonPulsado({260,306,210,50})) dificultad = 0;
        if (botonPulsado({490,306,210,50})) dificultad = 1;
        if (botonPulsado({340,407,280,52}) || IsKeyPressed(KEY_ENTER)) {
            size_t primero = alias.find_first_not_of(' '), ultimo = alias.find_last_not_of(' ');
            if (primero == std::string::npos) mensaje = "Escribe un alias valido.";
            else { alias = alias.substr(primero,ultimo-primero+1); nuevaPartida(); }
        }
        return;
    }
    if (botonPulsado({588,478,320,48})) { nuevaPartida(); return; }
    if (botonPulsado({588,534,320,42})) { configurando = true; mensaje.clear(); return; }
    if (partidaTerminada) return;
    if (botonPulsado({588,422,320,48})) { solicitarPista(); return; }
    int casilla = detectarCasilla({52,104,468,468});
    if (casilla != -1) moverFicha(casilla);
}

// Presenta la configuracion, el tablero y el estado de la partida.
void ModoManual::dibujar() const {
    titulo("MODO MANUAL",28);
    dibujarBoton({24,588,180,44},"Volver al menu");
    if (configurando) {
        titulo("Prepara tu partida",112,26);
        DrawText("Alias (max. 20 caracteres)",260,182,20,LIGHTGRAY);
        DrawRectangleRounded({260,216,440,48},0.15f,8,Color{32,45,61,255});
        std::string entrada = alias + "_";
        int tam = 24;
        while (MeasureText(entrada.c_str(),tam)>410 && tam>10) --tam;
        DrawText(entrada.c_str(),275,229+(24-tam)/2,tam,RAYWHITE);
        DrawText("Dificultad",260,280,20,LIGHTGRAY);
        DrawRectangle(dificultad==0?256:486,302,218,58,Color{205,146,51,255});
        dibujarBoton({260,306,210,50},"Normal");
        dibujarBoton({490,306,210,50},"Dificil");
        titulo(dificultad==0?"5 a 12 movimientos optimos":"20 a 31 movimientos optimos",371,20);
        dibujarBoton({340,407,280,52},"Comenzar partida");
        titulo(mensaje,485,20);
        return;
    }
    dibujarTablero(tablero,{52,104,468,468},fichaSugerida);
    DrawText("JUGADOR",588,105,18,LIGHTGRAY);
    int tamAlias = 26;
    while (MeasureText(alias.c_str(),tamAlias)>320 && tamAlias>10) --tamAlias;
    DrawText(alias.c_str(),588,130,tamAlias,RAYWHITE);
    DrawText(dificultad==0?"Nivel: Normal":"Nivel: Dificil",588,177,22,RAYWHITE);
    DrawText(TextFormat("Movimientos: %i",movimientos),588,220,24,RAYWHITE);
    DrawText(TextFormat("Pistas solicitadas: %i",pistasUsadas),588,260,22,RAYWHITE);
    if (partidaTerminada) {
        DrawText("PUZZLE RESUELTO!",588,303,26,Color{116,222,169,255});
        DrawText(TextFormat("Puntos obtenidos: %i",puntos),588,337,24,RAYWHITE);
        DrawText(mensaje.c_str(),588,373,17,LIGHTGRAY);
    } else {
        DrawText("Ordena las fichas del 1 al 8.",588,310,20,LIGHTGRAY);
        DrawText(fichaSugerida>=0?"Mueve la ficha resaltada.":"Puedes solicitar una pista.",588,346,19,Color{238,191,99,255});
    }
    dibujarBoton({588,422,320,48},"Pista",!partidaTerminada);
    dibujarBoton({588,478,320,48},"Nueva partida");
    dibujarBoton({588,534,320,42},"Cambiar jugador / nivel");
}

// El modo inteligente inicia con una configuracion aleatoria y meta clasica.
ModoInteligente::ModoInteligente() { generarInicio(); }

// Selecciona dos casillas del mismo tablero y permite cualquier intercambio.
void ModoInteligente::editarTablero(int numero, int casilla) {
    if (casillaSeleccionada == -1 || tableroSeleccionado != numero) {
        tableroSeleccionado = numero;
        casillaSeleccionada = casilla;
    } else {
        if (casillaSeleccionada != casilla)
            intercambiarFichas(numero==0?tablero:meta,casillaSeleccionada,casilla);
        casillaSeleccionada = tableroSeleccionado = -1;
    }
    mensaje.clear();
}

// Genera el inicio compatible con la meta actual y cancela la seleccion.
void ModoInteligente::generarInicio() {
    tablero = generarAleatorio(meta);
    casillaSeleccionada = tableroSeleccionado = -1;
    mensaje.clear();
}

// Valida ambos tableros y conserva la ruta completa de A*.
void ModoInteligente::buscarSolucion() {
    casillaSeleccionada = tableroSeleccionado = -1;
    if (!Algoritmo::esResoluble(tablero,meta)) { mensaje = "No existe solucion entre estos tableros."; return; }
    solucion = Algoritmo::resolver(tablero,meta);
    if (solucion.empty()) { mensaje = "No se encontro una solucion."; return; }
    pasoActual = 0;
    mostrandoSolucion = true;
    reproducir(sonidoPista);
}

// Gestiona la edicion y la navegacion por la ruta encontrada.
void ModoInteligente::actualizar() {
    if (botonPulsado({24,588,180,44})) { regresarMenu = true; return; }
    if (mostrandoSolucion) {
        if (botonPulsado({570,310,165,48}) && pasoActual>0) { --pasoActual; reproducir(sonidoMovimiento); }
        if (botonPulsado({745,310,165,48}) && pasoActual+1<int(solucion.size())) {
            ++pasoActual;
            reproducir(pasoActual+1==int(solucion.size())?sonidoVictoria:sonidoMovimiento);
        }
        if (botonPulsado({570,372,340,48})) pasoActual = 0;
        if (botonPulsado({570,434,340,48})) { mostrandoSolucion = false; mensaje.clear(); }
        return;
    }
    int a = detectarCasilla({104,120,312,312}), b = detectarCasilla({544,120,312,312});
    if (a!=-1) editarTablero(0,a);
    if (b!=-1) editarTablero(1,b);
    if (botonPulsado({104,448,312,42})) generarInicio();
    if (botonPulsado({544,448,312,42})) {
        meta = {1,2,3,4,5,6,7,8,0};
        casillaSeleccionada = tableroSeleccionado = -1;
        mensaje.clear();
    }
    if (botonPulsado({340,506,280,46})) buscarSolucion();
}

// Dibuja el editor de dos tableros o el estado actual de la solucion.
void ModoInteligente::dibujar() const {
    titulo("MODO INTELIGENTE",28);
    dibujarBoton({24,588,180,44},"Volver al menu");
    if (mostrandoSolucion) {
        int resaltado = -1;
        if (pasoActual > 0) resaltado = int(std::find(solucion[pasoActual-1].begin(),solucion[pasoActual-1].end(),0)-solucion[pasoActual-1].begin());
        dibujarTablero(solucion[pasoActual],{52,104,468,468},resaltado);
        DrawText("SOLUCION ENCONTRADA",570,115,24,RAYWHITE);
        DrawText(TextFormat("Movimiento: %i / %i",pasoActual,int(solucion.size())-1),570,160,24,RAYWHITE);
        DrawText("Algoritmo A* + Manhattan",570,200,20,LIGHTGRAY);
        DrawText(pasoActual+1==int(solucion.size())?"Meta alcanzada!":"Explora el camino optimo.",570,250,22,Color{116,222,169,255});
        dibujarBoton({570,310,165,48},"Anterior",pasoActual>0);
        dibujarBoton({745,310,165,48},"Siguiente",pasoActual+1<int(solucion.size()));
        dibujarBoton({570,372,340,48},"Reiniciar solucion");
        dibujarBoton({570,434,340,48},"Editar tableros");
    } else {
        DrawText("Estado inicial",104,86,24,RAYWHITE);
        DrawText("Estado meta",544,86,24,RAYWHITE);
        dibujarTablero(tablero,{104,120,312,312},tableroSeleccionado==0?casillaSeleccionada:-1);
        dibujarTablero(meta,{544,120,312,312},tableroSeleccionado==1?casillaSeleccionada:-1);
        dibujarBoton({104,448,312,42},"Inicio aleatorio");
        dibujarBoton({544,448,312,42},"Restablecer meta");
        dibujarBoton({340,506,280,46},"Buscar solucion");
        titulo(mensaje.empty()?(casillaSeleccionada==-1?"Selecciona dos casillas del mismo tablero.":"Selecciona la posicion de destino."):mensaje,565,19);
    }
}
