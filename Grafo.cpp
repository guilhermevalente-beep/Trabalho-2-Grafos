#include "Grafo.h"
#include <iostream>


Grafo::Grafo(int vertices, bool ehPonderado) {
    this->numVertices = vertices; // número de vértices 
    this->ponderado = ehPonderado; // diz se o grafo é ponderado ou não
    this->numArestas = 0; // número de arestas (inicializa com 0 arestas)
}

void Grafo::info() {
    double grauMedio = (numVertices > 0) ? (2.0 * numArestas) / numVertices : 0.0; //cálculo do grau médio (2m/n)

    std::cout << "n = " << numVertices << std::endl; //exibe o numero de vertices
    std::cout << "m = " << numArestas << std::endl; //exibe o número de arestas
    std::cout << "d_medio = " << grauMedio << std::endl; //exibe o grau médio do grafo
}