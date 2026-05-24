#ifndef ARVOREGERADORAMINIMA_H
#define ARVOREGERADORAMINIMA_H

#include "Grafo.h"

class ArvoreGeradoraMinima {
protected:
    Grafo* g;

public:
    ArvoreGeradoraMinima(Grafo* grafoCompartilhado) { this->g = grafoCompartilhado; }
    virtual ~ArvoreGeradoraMinima() {}
    virtual void MST() = 0;
};

#endif