#include "BuscaProfundidade.h"
#include <iostream>

BuscaProfundidade::BuscaProfundidade(Grafo* grafo) : Busca(grafo) {}

//metodo principal da DFS (Depth-First Search ou busca em profundidade)
void BuscaProfundidade::dfs(int u, int paiAtual, int nivelAtual) {
    int idx = u - 1;
    //Passo 1: Marca e registra o nó atual 
    visitados[idx] = true; //Marca o nó para que o algoritmo não entre em um loop infinito
    pais[idx] = paiAtual; //define quem é o 'pai' deste nó na arvore gerada pela busca 
    niveis[idx] = nivelAtual; //registra o nivel em que o nó foi encontrado

    //Passo 2: Explora os vizinhos 
    std::vector<int> vizinhos = g->obterVizinhos(u); // Coleta a lista de adjacência de 'u'
    for (int v : vizinhos) {
        int idxV = v - 1;
        //verifica se o vizinho foi visitado, se não, visita
        if (!visitados[idxV]) {
            //Chamada recursiva: 'v' vira o nó atual, 'u' vira o pai e o nivel aumenta em 1 
            dfs(v, u, nivelAtual + 1);
        }
    }
}

//ponto de entrada que inicializa as estruturas de dados e faz a busca
void BuscaProfundidade::executar(int raiz) {
    int n = g->getNumVertices(); // descobre o total de vértices do grafo
    pais.assign(n, -1); // Define todos os pais inicialmente como -1 (nenhum pai)
    niveis.assign(n, 0); // Zera o nível de todo mundo
    visitados.assign(n, false); // Marca todos os nós como "não visitados"

    // Dispara a primeira chamada do método recursivo
    // A raiz começa com pai valendo -1 (pois não veio de ninguém) e no nível 0
    dfs(raiz, -1, 0);

    //Passo 3: Impressão dos resultados obtidos
    std::cout << "BuscaEmProfundidade(" << raiz << ")" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << "No " << (i + 1) << "; ";
        if (pais[i] == -1) {
            std::cout << "Pai x; ";
        } else {
            std::cout << "Pai " << pais[i] << "; ";
        }
        std::cout << "Level " << niveis[i] << ";" << std::endl;
    }
}