#ifndef GRAFOMATRIZDEADJACENCIA_H
#define GRAFOMATRIZDEADJACENCIA_H

#include "Grafo.h"
#include <vector>

class GrafoMatrizDeAdjacencia : public Grafo {
private:
    std::vector<std::vector<double>> matriz;

public:
    GrafoMatrizDeAdjacencia(int vertices, bool ehPonderado);
    
    void adicionarAresta(int u, int v, double peso) override;
    void print() override;
    std::vector<int> obterVizinhos(int v) override;
    double getPesoAresta(int u, int v) override;
};

#endif