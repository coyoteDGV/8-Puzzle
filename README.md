# 8-Puzzle

**Versión:** 1.0\
**Proyecto:** Programación II y Estructuras de Datos II\
**Lenguaje:** C++14\
**Biblioteca gráfica:** Raylib (API 4.5/5.x)

## Descripción

8-Puzzle es un juego de rompecabezas numérico en una cuadrícula de 3 ×
3. Las fichas se identifican con los números del 1 al 8 y el espacio
vacío se representa con `0`. El objetivo es ordenar las fichas y dejar
el espacio vacío en la última posición.

El programa ofrece dos modalidades: un modo manual, en el que el jugador
resuelve el tablero, y un modo inteligente, que calcula una ruta hacia
la meta mediante el algoritmo A\* con la heurística de distancia
Manhattan.

## Características

-   **Modo manual:** permite jugar con un alias y elegir entre
    dificultad Normal y Difícil.
-   **Pistas:** resalta la ficha que corresponde al siguiente movimiento
    de una solución óptima.
-   **Puntuación:** calcula puntos según la dificultad, los movimientos
    adicionales y las pistas utilizadas.
-   **Modo inteligente:** permite editar el tablero inicial y el tablero
    objetivo, buscar una solución y recorrerla paso a paso.
-   **Clasificación:** acumula las puntuaciones por alias y muestra los
    resultados ordenados.
-   **Efectos de sonido:** incluye sonidos para movimientos, pistas y
    victoria. El audio es opcional.

## Requisitos

-   Compilador `g++` compatible con C++14, por ejemplo MinGW-w64 en
    Windows.
-   Raylib instalada, con `raylib.h` y las bibliotecas de enlace
    correspondientes a la arquitectura del compilador.
-   Ejecutar el programa desde la carpeta del proyecto, donde se
    encuentran `assets/` y `puntuaciones.txt`.

## Estructura del proyecto

``` text
8-Puzzle/
├── main.cpp
├── Juego.h
├── Juego.cpp
├── Algoritmo.h
├── Algoritmo.cpp
├── puntuaciones.txt
├── assets/
│   └── sonidos/
│       ├── movimiento.wav
│       ├── pista.wav
│       └── victoria.wav
└── docs/
    ├── manual y reglas del proyecto
    └── documentación de pruebas
```

-   `main.cpp`: inicialización de Raylib, menú, instrucciones,
    clasificación y ciclo gráfico.
-   `Juego.h` y `Juego.cpp`: clase abstracta `Juego` y los modos
    `ModoManual` y `ModoInteligente`.
-   `Algoritmo.h` y `Algoritmo.cpp`: validación de tableros, generación
    de sucesores, paridad, distancia Manhattan, búsqueda A\* y
    reconstrucción de la ruta.
-   `puntuaciones.txt`: registro de partidas ganadas. Se crea si no
    existe cuando se guarda una victoria.
-   `assets/sonidos/`: efectos de sonido WAV.
-   `docs/`: documentación complementaria del proyecto.

## Uso

### Modo manual

1.  En el menú principal, selecciona **Modo manual**.
2.  Escribe un alias de hasta 20 caracteres y elige la dificultad.
3.  Pulsa **Comenzar partida**.
4.  Haz clic en una ficha que esté junto al espacio vacío para moverla.
    Solo se permiten movimientos horizontales o verticales.
5.  Utiliza **Pista** si necesitas ayuda; se resaltará la ficha del
    siguiente movimiento óptimo.
6.  Al ordenar las fichas del 1 al 8 y dejar el espacio vacío al final,
    se registra la victoria y la puntuación.

La dificultad Normal genera tableros cuya distancia óptima está entre 5
y 12 movimientos. La dificultad Difícil utiliza un rango de 20 a 31
movimientos.

La puntuación inicial es de 100 puntos en Normal y 250 en Difícil. Se
descuentan 2 puntos por cada movimiento adicional respecto al mínimo
óptimo y 5 puntos por cada pista utilizada. La puntuación mínima al
ganar es de 10 puntos.

### Modo inteligente

1.  En el menú principal, selecciona **Modo inteligente**.
2.  Edita el tablero inicial o la meta seleccionando dos casillas del
    mismo tablero para intercambiar sus valores.
3.  Si lo necesitas, utiliza la opción para generar un inicio aleatorio
    o restablecer la meta clásica.
4.  Pulsa **Buscar solución**.
5.  Si existe una ruta, utiliza **Anterior** y **Siguiente** para
    recorrerla. También puedes reiniciar la solución o volver a editar
    los tableros.

Una configuración incompatible o sin solución se informa al usuario.

## Diseño e implementación

La clase `Juego` es abstracta y declara `actualizar()` y `dibujar()`
como métodos virtuales puros. `ModoManual` y `ModoInteligente` heredan
de ella. En `main.cpp`, un `std::unique_ptr<Juego>` administra el modo
activo y permite invocar sus métodos mediante polimorfismo.

El módulo `Algoritmo` no depende de Raylib. Representa cada tablero
mediante `std::array<int, 9>` y devuelve una secuencia de estados que
incluye el inicio y la meta. Una secuencia vacía indica un estado
inválido o sin solución; una secuencia de un solo estado indica que el
inicio ya coincide con la meta.

### Algoritmo A\*

A\* evalúa los estados mediante:

``` text
f(n) = g(n) + h(n)
```

-   `g(n)`: cantidad de movimientos desde el estado inicial.
-   `h(n)`: distancia Manhattan estimada hasta la meta.

La distancia Manhattan suma, para cada ficha distinta de cero, la
distancia horizontal y vertical entre su posición actual y su posición
objetivo. Se calcula respecto a la meta seleccionada.

La implementación utiliza `std::priority_queue` para seleccionar el
siguiente estado, `std::unordered_map` para conservar el mejor costo
conocido y `std::vector<Nodo>` para almacenar los nodos explorados. Cada
nodo registra el índice de su padre para reconstruir la ruta. La
prioridad utilizada es `(g+h, h)`.

### Estructuras y memoria

Entre las estructuras utilizadas se encuentran `std::array`,
`std::vector`, `std::priority_queue` y `std::unordered_map`. El modo
activo se administra con `std::unique_ptr`, y la clase `Juego` libera
los sonidos que haya cargado en su destructor. Los contenedores estándar
administran automáticamente la memoria de sus elementos.

## Compilación

### Windows

Abre una terminal en la carpeta del proyecto. Si Raylib ya está
configurada en las rutas del compilador, ejecuta:

``` cmd
g++ -std=c++14 -O2 main.cpp Juego.cpp Algoritmo.cpp -o 8-Puzzle.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Después inicia el programa:

``` cmd
.\8-Puzzle.exe
```

Si el compilador no encuentra Raylib, ajusta las rutas de inclusión
(`-I`) y de bibliotecas (`-L`) a la instalación local. Por ejemplo:

``` cmd
g++ -std=c++14 -O2 main.cpp Juego.cpp Algoritmo.cpp -o 8-Puzzle.exe -IC:/raylib/include -LC:/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm
```

Si se utiliza la biblioteca dinámica, coloca la DLL correspondiente de
Raylib junto al ejecutable o en una carpeta incluida en `PATH`.

En VS Code o Code::Blocks, agrega los tres archivos `.cpp` al proyecto y
configura los directorios de inclusión y enlace de Raylib. **No compiles
los archivos `.h` por separado.**

### Linux

Con Raylib instalada y `pkg-config` disponible:

``` sh
g++ -std=c++14 -O2 main.cpp Juego.cpp Algoritmo.cpp -o 8-Puzzle $(pkg-config --cflags --libs raylib)
./8-Puzzle
```

## Recursos de audio

Los archivos de sonido se encuentran en:

-   `assets/sonidos/movimiento.wav`
-   `assets/sonidos/pista.wav`
-   `assets/sonidos/victoria.wav`

Para sustituirlos, conserva los nombres y el formato WAV. No es
necesario recompilar: cierra y vuelve a ejecutar el juego. Si cambias
los nombres o las rutas, modifica las rutas del constructor
`Juego::Juego()` en `Juego.cpp` y recompila.

Los gráficos se dibujan con primitivas de Raylib, por lo que no se
requieren imágenes externas.

## Estado de verificación

De acuerdo con las pruebas documentadas en el proyecto, el algoritmo se
compiló y probó con `g++` bajo C++14. La lógica de ambos modos también
se probó mediante una simulación de entradas y funciones gráficas.

La compilación y ejecución con Raylib real deben comprobarse en Windows.
Para completar la validación se recomienda probar tableros válidos e
inválidos, configuraciones resolubles y no resolubles, movimientos,
pistas, puntuaciones y ejecución sin archivos de audio. Consulta
`docs/PRUEBAS.md` para el estado de las pruebas.

## Documentación adicional

La carpeta `docs/` contiene el manual, las reglas propuestas y el estado
de las pruebas del proyecto.
