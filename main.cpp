
#include <chrono>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Buscador.h"
#include "Grafo.h"

namespace {

// ---------------------------------------------------------------- utilidades

std::unique_ptr<Grafo> crearGrafo(const std::string& tipo, int n) {
    if (tipo == "matriz") return std::make_unique<GrafoMatriz>(n);
    if (tipo == "lista") return std::make_unique<GrafoLista>(n);
    if (tipo == "arcos") return std::make_unique<GrafoArcos>(n);
    return nullptr;
}

// Lee enlaces.txt (origen y destino separados por espacio, uno por linea) y
// agrega cada arco directamente al grafo, sin estructuras temporales.
bool cargarEnlaces(const std::string& ruta, const Articulos& arts, Grafo& g) {
    std::ifstream in(ruta);
    if (!in) return false;
    std::string o, d;
    while (in >> o >> d) {
        int i = arts.indice(o);
        int j = arts.indice(d);
        if (i >= 0 && j >= 0) g.agregarArco(i, j);
    }
    g.finalizar();
    return true;
}

std::string caminoComoTexto(const Resultado& r, const Articulos& arts) {
    std::string s;
    for (size_t i = 0; i < r.camino.size(); ++i) {
        if (i) s += " -> ";
        s += arts.nombre(r.camino[i]);
    }
    return s;
}

void imprimirResultado(const std::string& algoritmo, const Resultado& r,
                       const Articulos& arts) {
    if (!r.encontrado) {
        std::cout << algoritmo << " (sin camino)\n";
    } else {
        std::cout << algoritmo << " (" << r.clics() << " clics): "
                  << caminoComoTexto(r, arts) << "\n";
    }
}

std::string clicsTexto(const Resultado& r) {
    return r.encontrado ? std::to_string(r.clics()) : "sin camino";
}

// ------------------------------------------------------------- modo consulta

int modoConsulta(const Articulos& arts, const Grafo& g) {
    Buscador buscador(g);
    std::cout << "Grafo cargado (" << g.nombre() << "): " << g.cantidadNodos()
              << " articulos, " << g.cantidadArcos() << " enlaces.\n"
              << "Para terminar, deje el origen vacio o escriba 'salir'.\n\n";
    std::string origen, destino;
    while (true) {
        std::cout << "Origen:  ";
        if (!std::getline(std::cin, origen) || origen.empty() || origen == "salir") break;
        std::cout << "Destino: ";
        if (!std::getline(std::cin, destino) || destino.empty() || destino == "salir") break;

        int o = arts.indice(origen), d = arts.indice(destino);
        if (o < 0 || d < 0) {
            std::cout << "\nArticulo no encontrado: " << (o < 0 ? origen : destino)
                      << "\n\n";
            continue;
        }
        std::cout << "\n";
        imprimirResultado("BFS", buscador.bfs(o, d), arts);
        imprimirResultado("DFS", buscador.dfs(o, d), arts);
        std::cout << "\n";
    }
    return 0;
}

// ---------------------------------------------------------- modo experimentos

struct Par {
    std::string origen, destino;
};

int modoExperimentos(const Articulos& arts, const std::string& rutaEnlaces,
                     const Par& par11) {
    const int REPETICIONES = 10;
    const std::vector<std::string> tipos = {"matriz", "lista", "arcos"};

    std::vector<Par> pares = {
        {"Isaac_Newton", "The_Simpsons"},
        {"Easter_Island", "Star_Wars"},
        {"Linux", "Toy_Story"},
        {"Toy_Story", "Linux"},
        {"Google", "Vampire"},
        {"Vampire", "Google"},
        {"Scheme_programming_language", "Black_panther"},
        {"Guitar", "AC_DC"},
        {"Color_Graphics_Adapter", "Computer"},
        {"Chile", "Chile"},
        par11,
    };

    // Se construyen las tres representaciones (la construccion NO se mide).
    std::vector<std::unique_ptr<Grafo>> grafos;
    for (const auto& t : tipos) {
        auto g = crearGrafo(t, arts.cantidad());
        if (!cargarEnlaces(rutaEnlaces, arts, *g)) {
            std::cerr << "No se pudo abrir " << rutaEnlaces << "\n";
            return 1;
        }
        std::cout << "Construido: " << g->nombre() << " (" << g->cantidadArcos()
                  << " arcos)\n";
        grafos.push_back(std::move(g));
    }
    std::cout << "\n";

    const int P = static_cast<int>(pares.size());
    std::vector<Resultado> bfsRes(P), dfsRes(P);
    std::vector<bool> valido(P, false);
    // tiempos[par][algoritmo 0=BFS 1=DFS][representacion]
    std::vector<std::vector<std::vector<double>>> tiempos(
        P, std::vector<std::vector<double>>(2, std::vector<double>(3, 0.0)));
    volatile long long sumidero = 0;  // evita que el compilador elimine las busquedas

    for (int p = 0; p < P; ++p) {
        int o = arts.indice(pares[p].origen), d = arts.indice(pares[p].destino);
        if (o < 0 || d < 0) {
            std::cerr << "Aviso: par " << p + 1 << " (" << pares[p].origen << " -> "
                      << pares[p].destino << ") tiene un articulo que no esta en articulos.txt\n";
            continue;
        }
        valido[p] = true;
        for (int t = 0; t < 3; ++t) {
            Buscador b(*grafos[t]);
            for (int alg = 0; alg < 2; ++alg) {
                double total = 0.0;
                Resultado ultimo;
                for (int rep = 0; rep < REPETICIONES; ++rep) {
                    auto ini = std::chrono::steady_clock::now();
                    Resultado r = (alg == 0) ? b.bfs(o, d) : b.dfs(o, d);
                    auto fin = std::chrono::steady_clock::now();
                    total += std::chrono::duration<double, std::milli>(fin - ini).count();
                    sumidero += r.visitados;
                    ultimo = std::move(r);
                }
                tiempos[p][alg][t] = total / REPETICIONES;
                if (t == 1) (alg == 0 ? bfsRes[p] : dfsRes[p]) = ultimo;  // lista de ady.
                // Verificacion cruzada: las tres estructuras deben dar el mismo largo.
                const Resultado& ref = (alg == 0 ? bfsRes[p] : dfsRes[p]);
                if (t == 2 && ref.clics() != ultimo.clics())
                    std::cerr << "Aviso: par " << p + 1 << " largos distintos entre estructuras\n";
            }
        }
    }

    // ---- Tabla 1
    std::cout << "Tabla 1: Largo del camino encontrado, en clics\n";
    std::cout << std::left << std::setw(4) << "#" << std::setw(30) << "Origen"
              << std::setw(30) << "Destino" << std::setw(12) << "BFS"
              << std::setw(12) << "DFS" << "\n";
    for (int p = 0; p < P; ++p) {
        std::cout << std::left << std::setw(4) << p + 1 << std::setw(30) << pares[p].origen
                  << std::setw(30) << pares[p].destino;
        if (valido[p])
            std::cout << std::setw(12) << clicsTexto(bfsRes[p]) << std::setw(12)
                      << clicsTexto(dfsRes[p]);
        else
            std::cout << "(articulo no encontrado)";
        std::cout << "\n";
    }

    // ---- Tabla 2
    std::cout << "\nTabla 2: Tiempo promedio de cada busqueda (ms), "
              << REPETICIONES << " repeticiones\n";
    std::cout << std::left << std::setw(4) << "#" << std::setw(12) << "BFS-Matriz"
              << std::setw(12) << "BFS-Lista" << std::setw(12) << "BFS-Arcos"
              << std::setw(12) << "DFS-Matriz" << std::setw(12) << "DFS-Lista"
              << std::setw(12) << "DFS-Arcos" << "\n";
    std::cout << std::fixed << std::setprecision(4);
    for (int p = 0; p < P; ++p) {
        std::cout << std::left << std::setw(4) << p + 1;
        for (int alg = 0; alg < 2; ++alg)
            for (int t = 0; t < 3; ++t) {
                if (valido[p]) std::cout << std::setw(12) << tiempos[p][alg][t];
                else std::cout << std::setw(12) << "-";
            }
        std::cout << "\n";
    }

    
    std::cout << "\nApoyo: vertices expandidos por cada busqueda\n";
    std::cout << std::left << std::setw(4) << "#" << std::setw(12) << "BFS"
              << std::setw(12) << "DFS" << "\n";
    for (int p = 0; p < P; ++p) {
        std::cout << std::left << std::setw(4) << p + 1;
        if (valido[p])
            std::cout << std::setw(12) << bfsRes[p].visitados << std::setw(12)
                      << dfsRes[p].visitados;
        std::cout << "\n";
    }
    (void)sumidero;
    return 0;
}

// ------------------------------------------------------------- modo memoria

int modoMemoria(const Articulos& arts, const std::string& rutaEnlaces,
                const std::string& tipo) {
    std::unique_ptr<Grafo> g;
    if (tipo != "ninguno") {
        g = crearGrafo(tipo, arts.cantidad());
        if (!g || !cargarEnlaces(rutaEnlaces, arts, *g)) {
            std::cerr << "No se pudo construir el grafo '" << tipo << "'\n";
            return 1;
        }
        std::cout << "Grafo construido: " << g->nombre() << " (" << g->cantidadNodos()
                  << " nodos, " << g->cantidadArcos() << " arcos)\n";
    } else {
        std::cout << "Ejecucion de referencia: sin construir ningun grafo\n";
    }
    std::cout << "Mida ahora la memoria del proceso 'taller3' (Administrador de tareas,\n"
                 "Monitor de Actividad o top) y presione Enter para terminar.\n";
    std::cin.get();
    return 0;
}

void uso(const char* prog) {
    std::cerr << "Uso:\n"
              << "  " << prog << " [matriz|lista|arcos]    (consulta directa con articulos.txt y enlaces.txt)\n"
              << "  " << prog << " articulos.txt enlaces.txt consulta [matriz|lista|arcos]\n"
              << "  " << prog << " articulos.txt enlaces.txt experimentos [origen11 destino11]\n"
              << "  " << prog << " articulos.txt enlaces.txt memoria <matriz|lista|arcos|ninguno>\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    // articulos.txt y enlaces.txt de la carpeta actual y pregunta por consola.
    auto esTipo = [](const std::string& t) {
        return t == "matriz" || t == "lista" || t == "arcos";
    };
    std::string rutaArticulos = "articulos.txt", rutaEnlaces = "enlaces.txt";
    std::string modo = "consulta", tipoDirecto = "lista";
    if (argc == 1 || (argc == 2 && esTipo(argv[1]))) {
        if (argc == 2) tipoDirecto = argv[1];
    } else if (argc >= 4) {
        rutaArticulos = argv[1];
        rutaEnlaces = argv[2];
        modo = argv[3];
    } else {
        uso(argv[0]);
        return 1;
    }

    Articulos arts;
    if (!arts.cargar(rutaArticulos)) {
        std::cerr << "No se pudo leer " << rutaArticulos
                  << ". Ejecute el programa en la carpeta donde estan articulos.txt y enlaces.txt.\n";
        return 1;
    }

    if (modo == "consulta") {
        std::string tipo = argc > 4 ? argv[4] : tipoDirecto;
        auto g = crearGrafo(tipo, arts.cantidad());
        if (!g || !cargarEnlaces(rutaEnlaces, arts, *g)) {
            std::cerr << "Representacion invalida o enlaces.txt no se pudo leer\n";
            return 1;
        }
        return modoConsulta(arts, *g);
    }
    if (modo == "experimentos") {
        
        Par par11 = {"Chile", "Isaac_Newton"};
        if (argc >= 6) par11 = {argv[4], argv[5]};
        return modoExperimentos(arts, rutaEnlaces, par11);
    }
    if (modo == "memoria") {
        if (argc < 5) {
            uso(argv[0]);
            return 1;
        }
        return modoMemoria(arts, rutaEnlaces, argv[4]);
    }
    uso(argv[0]);
    return 1;
}
    Articulos arts;
    if (!arts.cargar(rutaArticulos)) {
        std::cerr << "No se pudo leer " << rutaArticulos << "\n";
        return 1;
    }

    if (modo == "consulta") {
        std::string tipo = argc > 4 ? argv[4] : "lista";
        auto g = crearGrafo(tipo, arts.cantidad());
        if (!g || !cargarEnlaces(rutaEnlaces, arts, *g)) {
            std::cerr << "Representacion invalida o enlaces.txt no se pudo leer\n";
            return 1;
        }
        return modoConsulta(arts, *g);
    }
    if (modo == "experimentos") {
        Par par11 = {"Chile", "Isaac_Newton"};
        if (argc >= 6) par11 = {argv[4], argv[5]};
        return modoExperimentos(arts, rutaEnlaces, par11);
    }
    if (modo == "memoria") {
        if (argc < 5) {
            uso(argv[0]);
            return 1;
        }
        return modoMemoria(arts, rutaEnlaces, argv[4]);
    }
    uso(argv[0]);
    return 1;
}
