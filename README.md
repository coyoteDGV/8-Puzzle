# 8-Puzzle — versión 1.0

Proyecto de Programación II y Estructuras de Datos II. C++14 y Raylib (API de Raylib 4.5/5.x).

## Requisitos e instalación

- Compilador g++ compatible con C++14 (por ejemplo, MinGW-w64).
- Raylib instalado, con `raylib.h` y la biblioteca de enlace correspondientes a la arquitectura del compilador.
- Ejecutar el programa desde la carpeta que contiene `assets/` y `puntuaciones.txt`.

En Windows, abrir una terminal en la carpeta del proyecto. Si Raylib ya está configurado en las rutas del compilador:

```cmd
g++ -std=c++14 -O2 main.cpp Juego.cpp Algoritmo.cpp -o 8-Puzzle.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\8-Puzzle.exe
```

Si el compilador no encuentra Raylib, ajustar estas rutas a la instalación real (son ejemplos):

```cmd
g++ -std=c++14 -O2 main.cpp Juego.cpp Algoritmo.cpp -o 8-Puzzle.exe -IC:/raylib/include -LC:/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm
```

Si se utiliza la biblioteca dinámica, colocar la DLL de Raylib correspondiente junto al ejecutable o en PATH. En VS Code o Code::Blocks, añadir los tres `.cpp` al mismo proyecto y configurar los directorios de inclusión y enlace de Raylib. No compilar los `.h` por separado. Si se usa Linux con Raylib instalado mediante pkg-config:

```sh
g++ -std=c++14 -O2 main.cpp Juego.cpp Algoritmo.cpp -o 8-Puzzle $(pkg-config --cflags --libs raylib)
./8-Puzzle
```

## Archivos

- `main.cpp`: inicialización, menú, instrucciones, clasificación y ciclo gráfico.
- `Juego.h` y `Juego.cpp`: clase base abstracta Juego, ModoManual y ModoInteligente.
- `Algoritmo.h` y `Algoritmo.cpp`: A*, Manhattan, sucesores, paridad y reconstrucción.
- `puntuaciones.txt`: registro de partidas ganadas, inicialmente vacío. Se crea si no existe al guardar una victoria.
- `assets/sonidos/`: tres efectos WAV originales generados mediante síntesis de tonos.
- `docs/`: manual, reglas propuestas y estado de las pruebas.

## Assets

Los gráficos se dibujan con primitivas de Raylib; no necesitan imágenes externas. Se incluyen tres efectos de sonido de ejemplo:

- `assets/sonidos/movimiento.wav`
- `assets/sonidos/pista.wav`
- `assets/sonidos/victoria.wav`

Para sustituirlos, conservar los nombres y el formato WAV. No hace falta recompilar: cerrar y ejecutar el juego de nuevo. Si se desea otro nombre o formato compatible, modificar las rutas del constructor `Juego::Juego()` en `Juego.cpp` y recompilar. El destructor libera los efectos y `reproducir()` comprueba que exista un dispositivo y un sonido cargado. Sin archivos de sonido se puede jugar normalmente.

## Diseño

`Juego` es abstracta: declara `actualizar()` y `dibujar()` como virtuales puros y comparte dibujo y detección de casillas. Los dos modos heredan de ella. En `main.cpp`, un `unique_ptr<Juego>` invoca los métodos virtuales del modo activo. `Algoritmo` no depende de Raylib y devuelve una secuencia de tableros que incluye inicio y meta. Una secuencia vacía indica un estado inválido o sin solución. Un camino con un solo estado indica que inicio y meta coinciden.

A* utiliza `priority_queue`, `unordered_map<int,int>`, `vector<Nodo>` y `array<int,9>`. Cada nodo registra el índice del padre. No se crea el grafo completo por anticipado ni se almacenan caminos enteros por nodo. Se descartan rutas que no mejoran el costo y entradas antiguas de la cola. La prioridad es (g+h,h). La distancia Manhattan se calcula respecto a la meta elegida, excluyendo el cero.

## Estado de verificación

El algoritmo se compiló y probó con g++ real bajo C++14. La lógica de ambos modos se probó con una simulación de entradas y funciones gráficas; la compilación y ejecución con Raylib real deben comprobarse en Windows. Consulte `docs/PRUEBAS.md`.

Versión 1.0: dos niveles obligatorios. No incluye nivel extremo, música ni reproducción automática. El reporte final académico, los datos de los integrantes, las referencias investigadas por el equipo y su bitácora real quedan pendientes.
