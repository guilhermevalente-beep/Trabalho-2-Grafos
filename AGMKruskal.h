#ifndef AGMKRUSKAL_H
#define AGMKRUSKAL_H

#include "ArvoreGeradoraMinima.h"
#include <vector>

struct Aresta {
    int u, v;
    double peso;
    bool operator<(const Aresta& outra) const { return peso < outra.peso; }
};

// Estrutura auxiliar para o Union-Find
struct Subconjunto {
    int pai;
    int rank;
};

class AGMKruskal : public ArvoreGeradoraMinima {
private:
    int encontrar(std::vector<Subconjunto>& subconjuntos, int i);
    void unificar(std::vector<Subconjunto>& subconjuntos, int x, int y);

public:
    AGMKruskal(Grafo* grafo);
    void MST() override;
};

#endif