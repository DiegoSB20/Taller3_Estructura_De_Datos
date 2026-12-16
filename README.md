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
