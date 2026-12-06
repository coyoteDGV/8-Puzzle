# Pruebas de la versión 1.0

## Realizadas en el entorno de desarrollo

- Compilación de Algoritmo.cpp con g++ y C++14, con advertencias `-Wall -Wextra -Wpedantic`.
- 200 configuraciones aleatorias contrastadas con una búsqueda BFS independiente, que calculó todas las 181 440 configuraciones alcanzables para cada una de dos metas (una clásica y otra personalizada).
- Verificación de inicio igual a meta, estado incompatible, valores duplicados, número fuera de rango, una solución de un movimiento y una solución óptima de 31 movimientos.
- Comprobación de la heurística del ejemplo del profesor y de la adyacencia horizontal/vertical.
- Compilación de los tres archivos fuente utilizando una implementación simulada de las funciones de Raylib. Esto verifica sintaxis e integración de C++, no compatibilidad de enlace con la biblioteca real.
- 100 tableros generados por el modo manual (50 Normal y 50 Difícil), verificación de rangos, movimiento inválido, pista, victoria, puntuación, acumulación por alias, orden descendente y lectura de registro malformado.
- Edición por dos clics, búsqueda, navegación por pasos y rechazo de una configuración incompatible con entradas de ratón simuladas.

## Pendientes en la computadora del equipo (Raylib real)

- Compilar y enlazar con MinGW/Raylib instalado. Abrir la ventana y comprobar que todos los textos sean legibles y los botones respondan.
- Completar una partida manual con y sin pistas. Comprobar persistencia al cerrar y volver a abrir el juego.
- Probar el modo inteligente con una meta personalizada, un inicio igual a meta y una meta incompatible (intercambiar solo 7 y 8 de la meta clásica cuando el inicio tenga paridad par).
- Escuchar los tres efectos WAV. Renombrar temporalmente la carpeta de sonidos y comprobar que el programa siga funcionando.
- Revisar el alcance autorizado por el profesor y elaborar la documentación de entrega y bitácora real.

No se ha ejecutado una ventana real ni comprobado la reproducción de audio en este entorno porque Raylib no está instalada.
