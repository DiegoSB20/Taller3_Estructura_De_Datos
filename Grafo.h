// Grafo.h
// Articulos (nombre <-> indice) y las tres representaciones del grafo dirigido.
#pragma once

#include <algorithm>
#include <fstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Articulos: guarda los nombres leidos de articulos.txt y los asocia a un
// indice 0..n-1, que es el numero de vertice que usa el grafo.
// ---------------------------------------------------------------------------
class Articulos {
public:
    bool cargar(const std::string& ruta) {
        std::ifstream in(ruta);
        if (!in) return false;
        std::string linea;
        while (std::getline(in, linea)) {
            while (!linea.empty() && (linea.back() == '\r' || linea.back() == ' '))
                linea.pop_back();
            if (linea.empty()) continue;
            if (indices_.count(linea)) continue;  // ignora repetidos
            indices_[linea] = static_cast<int>(nombres_.size());
            nombres_.push_back(linea);
        }
        return !nombres_.empty();
    }

    // Devuelve el indice del articulo o -1 si no existe.
    int indice(const std::string& nombre) const {
        auto it = indices_.find(nombre);
        return it == indices_.end() ? -1 : it->second;
    }

    const std::string& nombre(int i) const { return nombres_[i]; }
    int cantidad() const { return static_cast<int>(nombres_.size()); }

private:
    std::vector<std::string> nombres_;
    std::unordered_map<std::string, int> indices_;
};

// ---------------------------------------------------------------------------
// Grafo: interfaz comun. La herencia tiene un proposito real: BFS y DFS
// (clase Buscador) solo dependen de esta interfaz, asi que se escriben una
// sola vez y funcionan con cualquiera de las tres representaciones.
// ---------------------------------------------------------------------------
class Grafo {
public:
    explicit Grafo(int n) : n_(n) {}
    virtual ~Grafo() = default;

    // Agrega el arco origen -> destino (grafo dirigido).
    virtual void agregarArco(int origen, int destino) = 0;

    // Se llama despues de agregar todos los arcos: ordena y elimina
    // duplicados para que las tres representaciones entreguen los vecinos
    // en el mismo orden (indice ascendente) y los resultados sean comparables.
    virtual void finalizar() {}

    // Escribe en 'salida' los vecinos (destinos) de u. Reemplaza su contenido.
    virtual void vecinos(int u, std::vector<int>& salida) const = 0;

    virtual long long cantidadArcos() const = 0;
    virtual std::string nombre() const = 0;

    int cantidadNodos() const { return n_; }

protected:
    int n_;
};

// ---------------------------------------------------------------------------
// Matriz de adyacencia: n*n celdas (1 byte cada una). Vecinos de u = fila u.
// ---------------------------------------------------------------------------
class GrafoMatriz : public Grafo {
public:
    explicit GrafoMatriz(int n)
        : Grafo(n), celdas_(static_cast<size_t>(n) * n, 0) {}

    void agregarArco(int o, int d) override {
        char& c = celdas_[static_cast<size_t>(o) * n_ + d];
        if (!c) {
            c = 1;
            ++m_;
        }
    }

    void vecinos(int u, std::vector<int>& salida) const override {
        salida.clear();
        const char* fila = &celdas_[static_cast<size_t>(u) * n_];
        for (int j = 0; j < n_; ++j)
            if (fila[j]) salida.push_back(j);
    }

    long long cantidadArcos() const override { return m_; }
    std::string nombre() const override { return "matriz"; }

private:
    std::vector<char> celdas_;
    long long m_ = 0;
};

// ---------------------------------------------------------------------------
// Lista de adyacencia: para cada vertice, el vector con sus destinos.
// ---------------------------------------------------------------------------
class GrafoLista : public Grafo {
public:
    explicit GrafoLista(int n) : Grafo(n), ady_(n) {}

    void agregarArco(int o, int d) override { ady_[o].push_back(d); }

    void finalizar() override {
        m_ = 0;
        for (auto& v : ady_) {
            std::sort(v.begin(), v.end());
            v.erase(std::unique(v.begin(), v.end()), v.end());
            v.shrink_to_fit();
            m_ += static_cast<long long>(v.size());
        }
    }

    void vecinos(int u, std::vector<int>& salida) const override {
        salida = ady_[u];  // copia de los vecinos de u
    }

    long long cantidadArcos() const override { return m_; }
    std::string nombre() const override { return "lista de adyacencia"; }

private:
    std::vector<std::vector<int>> ady_;
    long long m_ = 0;
};

// ---------------------------------------------------------------------------
// Lista de arcos: un solo vector con todos los pares (origen, destino).
// Para hallar los vecinos de u hay que recorrer TODOS los arcos.
// ---------------------------------------------------------------------------
class GrafoArcos : public Grafo {
public:
    explicit GrafoArcos(int n) : Grafo(n) {}

    void agregarArco(int o, int d) override { arcos_.emplace_back(o, d); }

    void finalizar() override {
        std::sort(arcos_.begin(), arcos_.end());
        arcos_.erase(std::unique(arcos_.begin(), arcos_.end()), arcos_.end());
        arcos_.shrink_to_fit();
    }

    void vecinos(int u, std::vector<int>& salida) const override {
        salida.clear();
        for (const auto& a : arcos_)
            if (a.first == u) salida.push_back(a.second);
    }

    long long cantidadArcos() const override {
        return static_cast<long long>(arcos_.size());
    }
    std::string nombre() const override { return "lista de arcos"; }

private:
    std::vector<std::pair<int, int>> arcos_;
};
