#pragma once

#include <queue>
#include <stack>
#include <utility>
#include <vector>

#include "Grafo.h"

struct Resultado {
    bool encontrado = false;
    std::vector<int> camino;  
    int visitados = 0;       

    int clics() const { return camino.empty() ? -1 : static_cast<int>(camino.size()) - 1; }
};

class Buscador {
public:
    explicit Buscador(const Grafo& g) : g_(g) {}

    Resultado bfs(int origen, int destino) const {
        Resultado r;
        const int n = g_.cantidadNodos();
        std::vector<int> padre(n, -1);
        std::vector<int> buf;

        padre[origen] = origen;
        if (origen == destino) return reconstruir(padre, origen, destino, 1);

        std::queue<int> cola;
        cola.push(origen);
        int visitados = 0;
        while (!cola.empty()) {
            int u = cola.front();
            cola.pop();
            ++visitados;
            g_.vecinos(u, buf);
            for (int v : buf) {
                if (padre[v] != -1) continue;
                padre[v] = u;
                if (v == destino) return reconstruir(padre, origen, destino, visitados);
                cola.push(v);
            }
        }
        r.visitados = visitados;
        return r;  
    }

    Resultado dfs(int origen, int destino) const {
        Resultado r;
        const int n = g_.cantidadNodos();
        std::vector<int> padre(n, -1);
        std::vector<char> visitado(n, 0);
        std::vector<int> buf;

        std::stack<std::pair<int, int>> pila; 
        pila.push({origen, origen});
        int visitados = 0;
        while (!pila.empty()) {
            auto [u, p] = pila.top();
            pila.pop();
            if (visitado[u]) continue;
            visitado[u] = 1;
            padre[u] = p;
            ++visitados;
            if (u == destino) return reconstruir(padre, origen, destino, visitados);
            g_.vecinos(u, buf);
            for (int i = static_cast<int>(buf.size()) - 1; i >= 0; --i)
                if (!visitado[buf[i]]) pila.push({buf[i], u});
        }
        r.visitados = visitados;
        return r;  
    }

private:
    static Resultado reconstruir(const std::vector<int>& padre, int origen,
                                 int destino, int visitados) {
        Resultado r;
        r.encontrado = true;
        r.visitados = visitados;
        for (int v = destino;; v = padre[v]) {
            r.camino.push_back(v);
            if (v == origen) break;
        }
        std::reverse(r.camino.begin(), r.camino.end());
        return r;
    }

    const Grafo& g_;
};
