# Taller3_Estructura_De_Datos

### Integrantes: Diego Seco
### Usuario github: DiegoSB20 
### Rut: 21.892.538-3
### Paralelo: C1

# Preguntas de hipótesis

## a) ¿Con qué forma de guardar el grafo será más rápida la búsqueda?

la lista de adyacencia será la más rápida, luego la matriz, y la lista de arcos la más lenta.
en la lista de adyacencia los vecinos de un nodo estarían guardados directamente y por ende se recorrerían solo los enlaces que existen 
mientras que con la lista de arcos no hay forma de saltar a los vecinos de un nodo
así que para cada nodo expandido hay que recorrer todos los arcos buscando los que parten de él

## b) ¿Cuál ocupará más memoria?

la matriz de adyacencia ocupará más, y la lista de adyacencia será la más liviana 
ya que la matriz guarda una lista de conexiones por cada nodo existente mostrando la conexión con todos los nodos siendo 0 si no la tiene 
o 1 si la tiene por lo que lógicamente es la que ocupa mas memoria
mientras que la lista de adyacencia estaría guardando solo los destinos de cada nodo y por eso debería ocupar menos memoria

## c) ¿Encontrarán BFS y DFS caminos del mismo largo?

no en general. BFS siempre entrega el camino más corto, y DFS entregará caminos iguales o más largos, a veces mucho más. 
BFS recorre por niveles y como es un grafo que no tiene peso el primero que llega es la menor cantidad de clicks 
