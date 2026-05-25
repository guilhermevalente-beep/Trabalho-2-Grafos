#include "AGMKruskal.h"
#include <iostream>
#include <algorithm>

AGMKruskal::AGMKruskal(Grafo* grafo) : ArvoreGeradoraMinima(grafo) {}

//UNION-FIND

/*Função 'encontrar' (Find) do Union-Find.
Descobre qual é a "raiz" (o líder principal) do conjunto ao qual o vértice 'i' pertence.
Usa COMPRESSÃO DE CAMINHO: faz os nós apontarem diretamente para a raiz,
acelerando as próximas buscas.*/
int AGMKruskal::encontrar(std::vector<Subconjunto>& subconjuntos, int i) {
    // Se o pai de 'i' não é ele mesmo, significa que 'i' não é a raiz
    if (subconjuntos[i].pai != i)
        // Caminha até a raiz e atualiza o pai de 'i' diretamente para ela
        subconjuntos[i].pai = encontrar(subconjuntos, subconjuntos[i].pai);
    return subconjuntos[i].pai;
}



 /*Função 'unificar' (Union) do Union-Find.
Junta dois subconjuntos distintos em um único grupo.
Usa UNIÃO POR RANK: a árvore menor sempre é pendurada sob a árvore maior
para manter a estrutura equilibrada e evitar que fique muito profunda.*/
void AGMKruskal::unificar(std::vector<Subconjunto>& subconjuntos, int x, int y) {
    int raizX = encontrar(subconjuntos, x);
    int raizY = encontrar(subconjuntos, y);

    // Se a árvore de X for menor (menor rank), pendura X na raiz de Y
    if (subconjuntos[raizX].rank < subconjuntos[raizY].rank)
        subconjuntos[raizX].pai = raizY;
    // Se a árvore de Y for menor, pendura Y na raiz de X 
    else if (subconjuntos[raizX].rank > subconjuntos[raizY].rank)
        subconjuntos[raizY].pai = raizX;
    // Se os ranks forem iguais, escolhe uma para ser a raiz e aumenta o rank dela em 1
    else {
        subconjuntos[raizY].pai = raizX;
        subconjuntos[raizX].rank++;
    }
}

//Método principal: Executa o Algoritmo de kruskal para construir a MST (Minimum Spanning Tree ou Arvore Geradora Minima)
void AGMKruskal::MST() {
    int V = g->getNumVertices(); //total de vértices do grafo
    std::vector<Aresta> todasArestas; //lista para armazenar todas as arestas do grafo
    //Passo 1: Coletar todas as arestas do grafo
    for (int i = 1; i <= V; i++) {
        std::vector<int> vizinhos = g->obterVizinhos(i);
        for (int j : vizinhos) {
            // Condição (i < j) garante que, em grafos não-direcionados, 
            // a aresta entre i e j seja computada apenas uma vez (evita duplicar i-j e j-i)
            if (i < j) { 
                double pesoReal = 1.0; // Padrão se o grafo não for ponderado
                if (g->ehPonderado()) {
                    pesoReal = g->getPesoAresta(i, j); // Pega o peso real se existir
                }
                todasArestas.push_back({i, j, pesoReal}); 
            }
        }
    }

    //Passo 2: Ordenar as arestas
    //Kruskal é "ganancioso" (greedy): ele precisa processar as 
    //arestas mais baratas/leves primeiro. O std::sort usa o operador '<' da struct Aresta.
    std::sort(todasArestas.begin(), todasArestas.end());

    //Passo 3: Inicializar a estrutura Union-Find
    //Cria V subconjuntos. No início, cada vértice é pai de si mesmo e tem rank 0.
    std::vector<Subconjunto> subconjuntos(V);
    for (int v = 0; v < V; ++v) {
        subconjuntos[v].pai = v;
        subconjuntos[v].rank = 0;
    }

    std::vector<Aresta> resultadoMST; //Armazenará as arestas que farão parte da MST
    double pesoTotal = 0.0; //Somatório dos pesos da MST

    //Passo 4: Construir a árvore sem gerar ciclos
    //Passa por cada aresta, da mais barata para a mais cara
    for (const auto& aresta : todasArestas) {
        // Encontra os líderes/raízes dos conjuntos dos vértices 'u' e 'v'.
        int x = encontrar(subconjuntos, aresta.u - 1);
        int y = encontrar(subconjuntos, aresta.v - 1);

        // Se as raízes forem diferentes (x != y), significa que eles estão em 
        // componentes separados. Incluir essa aresta NÃO criará um ciclo!
        if (x != y) {
            resultadoMST.push_back(aresta); // Adiciona a aresta na árvore
            pesoTotal += aresta.peso; // Acumula o peso
            unificar(subconjuntos, x, y); // Une os dois grupos em um só
        }
    }

    // Passo 5: Exibir os resultados na tela
    std::cout << "MST()" << std::endl;
    std::cout << "Peso total : " << pesoTotal << std::endl;
    for (const auto& e : resultadoMST) {
        std::cout << "Aresta " << e.u << "-" << e.v;

        // Se o grafo original tinha pesos, exibe o peso de cada aresta da MST
        if (g->ehPonderado()) {
            std::cout << "; peso " << e.peso;
        }
        std::cout << std::endl;
    }
}
