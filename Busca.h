#ifndef BUSCA_H
#define BUSCA_H

#include "Grafo.h"

class Busca {
protected:
    Grafo* g;

public:
    Busca(Grafo* grafoCompartilhado) { this->g = grafoCompartilhado; }
    virtual ~Busca() {}
    virtual void executar(int raiz) = 0;
};

#endif