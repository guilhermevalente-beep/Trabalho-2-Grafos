#include "GrafoMatrizDeAdjacencia.h"
#include <iostream>
#include <cmath> // Necessário para usar o INFINITY

GrafoMatrizDeAdjacencia::GrafoMatrizDeAdjacencia(int vertices, bool ehPonderado) 
    : Grafo(vertices, ehPonderado) {
    // Inicializa toda a matriz com INFINITY (significa que não há aresta inicial)
    matriz.resize(vertices, std::vector<double>(vertices, INFINITY));
    
    // A distância de um vértice para ele mesmo é 0.0
    for (int i = 0; i < vertices; i++) {
        matriz[i][i] = 0.0;
    }
}

//Adiciona uma aresta entre dois vértices
void GrafoMatrizDeAdjacencia::adicionarAresta(int u, int v, double peso) {
    int idxU = u - 1;
    int idxV = v - 1;
    matriz[idxU][idxV] = peso; //registra a ida 
    matriz[idxV][idxU] = peso; //registra a volta (como os grafos não são orientados, é necessário registrar ida e volta)
    numArestas++; // incrementa o contador de arestas pra cada aresta adicionada
}

//print() -> imprime o grafo. mostra o vertice atual e ao lado dele, seus vizinhos
void GrafoMatrizDeAdjacencia::print() {
    for (int i = 0; i < numVertices; i++) {
        std::cout << (i + 1) << " :";//exibe o vértice atual do loop
        for (int j = 0; j < numVertices; j++) {
            // Se i == j, ignoramos a auto-conexão na listagem de vizinhos
            //também garante imprimir apenas arestas existentes (diferente de INFINITY)
            if (i != j && matriz[i][j] != INFINITY) {
                if (ponderado) {
                    std::cout << " " << (j + 1) << "(" << matriz[i][j] << ")"; //para grafo ponderado, imprime o peso na frente do vértice vizinho 
                } else {
                    std::cout << " " << (j + 1); // para não ponderado, imprime apenas o vizinho 
                }
            }
        }
        std::cout << std::endl;
    }
}

//varre a linha do vertice na matriz para descobrir quem são seus vizinhos 
std::vector<int> GrafoMatrizDeAdjacencia::obterVizinhos(int u) {
    std::vector<int> vizinhos;
    int idxU = u - 1;
    for (int j = 0; j < numVertices; j++) {
        // Se j for diferente de idxU e o valor não for INFINITY, existe uma aresta real ali
        if (j != idxU && matriz[idxU][j] != INFINITY) {
            vizinhos.push_back(j + 1); //guarda o vizinho
        }
    }
    return vizinhos;
}

//retorna o peso assossiado à aresta entre u e v 
double GrafoMatrizDeAdjacencia::getPesoAresta(int u, int v) {
    return matriz[u - 1][v - 1];
}