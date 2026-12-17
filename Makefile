CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

taller3: main.cpp Grafo.h Buscador.h
	$(CXX) $(CXXFLAGS) main.cpp -o taller3

clean:
	rm -f taller3
