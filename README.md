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










