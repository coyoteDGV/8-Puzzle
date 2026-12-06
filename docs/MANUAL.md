# Manual de usuario

## Menú principal

Selecciona Modo manual, Modo inteligente, Clasificación, Instrucciones o Salir. El botón Volver al menú permite abandonar una pantalla. Cerrar la ventana o pulsar Escape termina el programa.

## Modo manual

1. Escribe un alias (hasta 20 caracteres: letras ASCII, números, espacios, guion o guion bajo). Selecciona Normal o Difícil.
2. Pulsa Comenzar partida. El tablero se genera aleatoriamente y tiene solución.
3. Haz clic en una ficha vecina del espacio vacío. Solo se aceptan movimientos horizontales o verticales de una ficha.
4. Pista resalta la ficha que conviene mover. Cada solicitud cuenta como una pista; no mueve la ficha automáticamente.
5. Al alcanzar la configuración ordenada (1 a 8 y el hueco al final), se registra la puntuación una sola vez. Puedes iniciar otra partida o cambiar el jugador o nivel.

Nueva partida descarta el tablero anterior. Abandonar una partida no otorga puntos.

## Modo inteligente

1. El tablero izquierdo comienza con una configuración aleatoria. El derecho contiene la meta clásica.
2. Haz clic en dos casillas del mismo tablero para intercambiarlas. Pulsar de nuevo la misma casilla cancela la selección. Pulsar otro tablero inicia una nueva selección en ese tablero.
3. Inicio aleatorio genera un tablero compatible con la meta actual. Restablecer meta recupera la configuración clásica.
4. Buscar solución valida si existe un camino y ejecuta A*. Si las paridades no coinciden, aparece un mensaje.
5. Usa Anterior, Siguiente o Reiniciar solución para recorrer la secuencia óptima. Editar tableros permite volver al editor. Si el inicio ya es la meta, la solución tiene cero movimientos.

El modo inteligente no otorga puntos.

## Clasificación

Muestra la suma de las victorias de cada alias exacto (distingue mayúsculas de minúsculas), ordenada de mayor a menor. Los empates se ordenan por alias. También muestra la fecha más reciente de cada jugador. Anterior y Siguiente permiten recorrer el reporte.
