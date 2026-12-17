# Taller3_Estructura_De_Datos

# Integrantes

## Integrante 1

* Nombre: Diego Ivan Seco Burgos 

* RUT: 21.892.538-3

* Nombre en GitHub: DiegoSB20

* Carrera: Ingeniería Civil en Computación e Informática

* Paralelo: C1

## Integrante 2

* Nombre: David Sebastián Rodríguez Guevara 

* RUT: 21.806.579-1

* Nombre en GitHub: DatCursed

* Carrera: Ingeniería Civil en Computación e Informática

* Paralelo: C2

# resumen de trabajo 


## Resumen del trabajo

Este trabajo modela una red de 4.604 artículos de la Wikipedia en inglés, conectados por 119.882 hipervínculos, como un **grafo dirigido**: cada artículo es un vértice y cada enlace es un arco que va desde el artículo que lo contiene hasta el artículo al que apunta. Encontrar cómo llegar de un artículo a otro equivale a buscar un camino en ese grafo.

El programa, escrito en C++ con programación orientada a objetos, lee los archivos articulos.txt y enlaces.txt y guarda el grafo de tres formas: matriz de adyacencia, lista de adyacencia y lista de arcos. Las tres comparten una interfaz común (Grafo), de modo que los algoritmos de búsqueda se escriben una sola vez y funcionan con cualquiera de ellas. Sobre esa interfaz se implementaron, sin librerías de grafos, la búsqueda en anchura (BFS) y la búsqueda en profundidad (DFS), ambas con reconstrucción del camino. El programa pregunta por consola un artículo de origen y uno de destino, y muestra para cada algoritmo el camino encontrado (solo los artículos que lo forman) y su cantidad de clics, o indica que no existe camino.

Con el programa se realizaron experimentos sobre 11 pares de artículos, midiendo el largo de los caminos, el tiempo de búsqueda (promedio de 10 repeticiones, compilando con -O2) y la memoria de cada representación. Los resultados principales fueron:

- BFS entrega siempre el camino más corto (entre 2 y 9 clics en los pares con camino), mientras que **DFS entrega caminos mucho más largos** (de cientos a miles de clics), porque toma el primer camino que encuentra al ir en profundidad.
- La lista de adyacencia fue la representación más rápida y la lista de arcos la más lenta, porque la forma de guardar el grafo determina cuánto cuesta obtener los vecinos de un artículo.
- La matriz de adyacencia fue la que más memoria usó, ya que reserva más de 21 millones de celdas aunque el grafo es disperso.
- Por ser un grafo dirigido, el camino de ida y el de vuelta entre dos artículos pueden tener largos distintos, y algunos pares no tienen camino (por ejemplo, un artículo al que nadie enlaza no puede alcanzarse desde ningún otro).


# Instrucciones de ejecución y compilación

## Compilación y ejecución

### Requisitos
- `g++` con soporte C++17 y `make` (el Codespace de GitHub ya los trae).
- `articulos.txt` y `enlaces.txt` en la misma carpeta que el código.

### 1. Compilar
```
make
```
Compila con la opción `-O2` y genera el ejecutable `taller3`. Para recompilar desde cero: `make clean` y luego `make`.

### 2. Consulta de caminos por consola
```
./taller3            # grafo como lista de adyacencia (por defecto)
./taller3 matriz     # grafo como matriz de adyacencia
./taller3 arcos      # grafo como lista de arcos
```
El programa pregunta por consola el artículo de origen y el de destino, y muestra el camino y la cantidad de clics para BFS y DFS (o indica que no existe camino). Los nombres se escriben como en `articulos.txt` (por ejemplo `Tyrannosaurus`). Para terminar, se deja el origen vacío o se escribe `salir`.

```
Origen:  Tyrannosaurus
Destino: Batman

BFS (3 clics): Tyrannosaurus -> London -> Buckingham_Palace -> Batman
DFS (605 clics): Tyrannosaurus -> Advertising -> Africa -> ...
```

### 3. Experimentos de tiempo (Tablas 1 y 2)
```
./taller3 articulos.txt enlaces.txt experimentos AC_DC Chile | tee resultados.txt
```
Ejecuta los 11 pares de la Tabla 1 con BFS y DFS en las tres representaciones. Cada búsqueda se repite 10 veces y se informa el promedio en ms (solo se mide la búsqueda, sin lectura de archivos ni construcción del grafo). Los dos últimos argumentos son el par 11 (libre elección); si se omiten se usa un par por defecto.

### 4. Medición de memoria (Tabla 3)
Se ejecuta una sola representación por vez, más una ejecución de referencia sin grafo:
```
./taller3 articulos.txt enlaces.txt memoria ninguno
./taller3 matriz
./taller3 lista
./taller3 arcos
```
Mientras el programa espera (en el caso de `memoria ninguno`, basta Enter para terminar), se mide la memoria del proceso desde otra terminal:
```
top -b -n 1 -p $(pgrep taller3) | tail -2
```
La memoria es la columna `RES`. En Windows se usa el Administrador de tareas y en macOS el Monitor de Actividad.



## Descripción de cada función

### Grafo.h

Clase `Articulos` (nombres de artículos y su índice numérico)
- `cargar(ruta)`: lee `articulos.txt`, asigna un índice a cada artículo y devuelve `false` si no se pudo leer.
- `indice(nombre)`: devuelve el índice del artículo, o -1 si no existe.
- `nombre(i)`: devuelve el nombre del artículo con índice `i`.
- `cantidad()`: devuelve el número total de artículos.

Clase `Grafo` (interfaz común de las tres representaciones)
- `Grafo(n)`: crea un grafo con `n` vértices.
- `agregarArco(origen, destino)`: agrega el enlace dirigido origen → destino (cada clase lo guarda a su manera).
- `finalizar()`: se llama tras agregar todos los arcos; ordena y elimina repetidos para que las tres representaciones entreguen los vecinos en el mismo orden.
- `vecinos(u, salida)`: deja en `salida` los artículos a los que se puede llegar desde `u`. Es la operación que usan BFS y DFS.
- `cantidadArcos()`: devuelve el número de enlaces guardados.
- `nombre()`: devuelve el nombre de la representación.
- `cantidadNodos()`: devuelve el número de vértices.

Clase `GrafoMatriz` (matriz de adyacencia de n×n celdas)
- `agregarArco`: marca con 1 la celda (origen, destino).
- `vecinos`: recorre la fila completa de `u` y recoge las celdas con 1.
- `cantidadArcos`, `nombre`: entregan el total de arcos y el nombre de la representación.

Clase `GrafoLista` (lista de adyacencia)
- `agregarArco`: agrega el destino al vector del origen.
- `finalizar`: ordena cada vector, elimina repetidos y cuenta los arcos.
- `vecinos`: copia el vector de destinos de `u`.
- `cantidadArcos`, `nombre`: igual que arriba.

Clase `GrafoArcos` (lista de arcos)
- `agregarArco`: agrega el par (origen, destino) a un único vector.
- `finalizar`: ordena los pares y elimina repetidos.
- `vecinos`: recorre todos los arcos y recoge los destinos de los que parten de `u`.
- `cantidadArcos`, `nombre`: igual que arriba.

### Buscador.h

- `Resultado::clics()`: devuelve la cantidad de clics del camino (cantidad de artículos menos uno), o -1 si no hay camino.
- `Buscador(g)`: crea un buscador asociado a un grafo (cualquiera de las tres representaciones).
- `bfs(origen, destino)`: búsqueda en anchura con una cola, por niveles; entrega el camino más corto o indica que no existe.
- `dfs(origen, destino)`: búsqueda en profundidad con una pila propia; entrega un camino, no necesariamente el más corto.
- `reconstruir(...)`: sigue los padres desde el destino hasta el origen y entrega solo los artículos del camino, en orden origen → destino.

### main.cpp

- `crearGrafo(tipo, n)`: crea la representación pedida (`matriz`, `lista` o `arcos`).
- `cargarEnlaces(ruta, arts, g)`: lee `enlaces.txt`, convierte los nombres a índices, agrega los arcos al grafo y llama a `finalizar()`.
- `caminoComoTexto(r, arts)`: convierte un camino en texto con la forma `A -> B -> C`.
- `imprimirResultado(algoritmo, r, arts)`: imprime la línea `BFS (N clics): ...` o `(sin camino)`.
- `clicsTexto(r)`: devuelve los clics como texto, o "sin camino", para la Tabla 1.
- `modoConsulta(arts, g)`: pregunta origen y destino por consola en ciclo, valida que existan y muestra los resultados de BFS y DFS.
- `modoExperimentos(arts, rutaEnlaces, par11)`: construye las tres representaciones, ejecuta los 11 pares con BFS y DFS (10 repeticiones, midiendo solo la búsqueda con `<chrono>`) e imprime las Tablas 1 y 2.
- `modoMemoria(arts, rutaEnlaces, tipo)`: construye una sola representación (o ninguna) y se detiene para medir la memoria del proceso.
- `uso(prog)`: muestra cómo se usa el programa.
- `main(argc, argv)`: interpreta los argumentos (sin argumentos va directo a la consulta), carga los artículos y llama al modo correspondiente.






