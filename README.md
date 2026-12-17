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


# Preguntas de hipótesis

## a) ¿Con qué forma de guardar el grafo será más rápida la búsqueda?

La Lista de Adyacencia será la más rápida, luego la Matriz y finalmente la Lista de Arcos sería la más lenta.
En la Lista de Adyacencia los vecinos de un nodo estarían guardados directamente y por ende se recorrerían solo los enlaces que existen. 
En cambio, en la Lista de Arcos no hay forma de saltar a los vecinos de un nodo, así que para cada nodo expandido hay que recorrer todos los arcos buscando los que parten de él.

## b) ¿Cuál ocupará más memoria?

La Matriz de Adyacencia ocupará más, y la Lista de Aydacencia será la que menos ocupe. 
Esto debido a que la Matriz guarda una lista de conexiones por cada nodo existente mostrando la conexión con todos los nodos siendo 0 si no la tiene o 1 si la tiene por lo que lógicamente es la que ocupa mas memoria.
Por otro lado la Lista de Adyacencia guardaría solo los destinos de cada nodo y por eso ocuparía menos memoria.

## c) ¿Encontrarán BFS y DFS caminos del mismo largo?

No. En general, BFS siempre entrega el camino más corto y DFS entregará caminos iguales o más largos o a veces mucho más. 
BFS recorre por niveles y como es un grafo que no tiene peso el primero que llega es la menor cantidad de clicks. 

### Construido: matriz (119882 arcos)
### Construido: lista de adyacencia (119882 arcos)
### Construido: lista de arcos (119882 arcos)

# Tabla 1: Largo del camino encontrado, en clics
    Origen                        Destino                       BFS         DFS         
    1   Isaac_Newton                  The_Simpsons                  3           2427        
    2   Easter_Island                 Star_Wars                     3           2353        
    3   Linux                         Toy_Story                     6           2701        
    4   Toy_Story                     Linux                         3           1649        
    5   Google                        Vampire                       4           2794        
    6   Vampire                       Google                        3           944         
    7   Scheme_programming_language   Black_panther                 9           1016        
    8   Guitar                        AC_DC                         sin camino  sin camino  
    9   Color_Graphics_Adapter        Computer                      sin camino  sin camino  
    10  Chile                         Chile                         0           0           
    11  AC_DC                         Chile                         2           767         

# Tabla 2: Tiempo promedio de cada busqueda (ms), 10 repeticiones
    BFS-Matriz  BFS-Lista   BFS-Arcos   DFS-Matriz  DFS-Lista   DFS-Arcos   
    1   0.5277      0.0168      6.1979      9.0570      0.5793      102.7932    
    2   1.0638      0.0702      17.9850     11.0954     0.6465      106.2083    
    3   12.8040     0.3227      156.2284    11.3930     0.6300      128.5834    
    4   1.7995      0.0328      7.9291      10.4560     0.3274      72.7484     
    5   3.2957      0.0893      38.0954     10.4022     0.4906      126.3513    
    6   1.6396      0.0438      19.4979     3.2398      0.1816      40.4951     
    7   13.1568     0.2638      172.8846    12.7786     0.5431      160.9276    
    8   13.7193     0.2907      162.2013    13.5794     0.5805      183.6852    
    9   0.0036      0.0004      0.0386      0.0033      0.0004      0.0380      
    10  0.0003      0.0003      0.0003      0.0004      0.0004      0.0006      
    11  0.0649      0.0035      0.7298      2.7264      0.1449      36.7522     

# Tabla 3: memoria 
    Ejecución	                Memoria (MB)
    Sin construir ningún grafo	4,1
    Solo matriz de adyacencia	24,4
    Solo lista de adyacencia	4,9
    Solo lista de arcos	        6,0









