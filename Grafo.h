#ifndef GRAFO_H
#define GRAFO_H

#include <vector>

class Grafo {
protected:
    int numVertices;
    int numArestas;
    bool ponderado;

public:
    Grafo(int vertices, bool ehPonderado);
    virtual ~Grafo() {}

    void info();

    virtual void adicionarAresta(int u, int v, double peso) = 0;
    virtual void print() = 0;
    virtual std::vector<int> obterVizinhos(int v) = 0;
    
    virtual double getPesoAresta(int u, int v) = 0;
    int getNumVertices() { return numVertices; }
    bool ehPonderado() { return ponderado; }
};

#endif