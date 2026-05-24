#include <iostream>
#include <fstream>
#include <string>
#include "GrafoMatrizDeAdjacencia.h"
#include "BuscaProfundidade.h"
#include "AGMKruskal.h"

/*ler um arquivo de texto e construir o grafo na memória.
 O formato esperado do arquivo é:Primeira linha: [número de vértices] [0 para não-ponderado ou 1 para ponderado] 
 Próximas linhas: [vértice_origem] [vértice_destino] [peso (opcional, se ponderado)] */
Grafo* carregarGrafoDeArquivo(const std::string& nomeArquivo) {
    std::ifstream arquivo(nomeArquivo); // Abre o fluxo de leitura para o arquivo
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir o arquivo: " << nomeArquivo << std::endl;
        return nullptr;
    }

    int vertices, ehPonderadoInt;
    // Lê a primeira linha do arquivo. Se falhar, interrompe o processo.
    if (!(arquivo >> vertices >> ehPonderadoInt)) return nullptr;

    // Converte o indicador inteiro (1 ou 0) para um booleano puro
    bool ponderado = (ehPonderadoInt == 1);

    // Cria dinamicamente a estrutura do grafo usando alocação dinâmica (new)
    Grafo* grafo = new GrafoMatrizDeAdjacencia(vertices, ponderado);

    int u, v;
    double peso = 1.0; // Peso padrão para grafos não-ponderados

    // Loop de leitura: enquanto houver pares de vértices (u, v) para ler...
    while (arquivo >> u >> v) {
        // Se o grafo foi marcado como ponderado, extrai também o terceiro valor da linha (o peso)
        if (ponderado) {
            arquivo >> peso;
        }
        // Adiciona a conexão lida dentro da nossa matriz de adjacência
        grafo->adicionarAresta(u, v, peso);
    }
    arquivo.close(); // Fecha o arquivo para liberar o recurso do sistema operacional
    return grafo; // Retorna o ponteiro do grafo pronto
}

int main() {
    std::string nomeArquivo;
    std::cout << "Digite o nome do arquivo do grafo: ";
    std::cin >> nomeArquivo;

    Grafo* meuGrafo = carregarGrafoDeArquivo(nomeArquivo); // Carrega o grafo. Se o ponteiro voltar nulo, fecha o programa com erro (return 1).
    if (!meuGrafo) return 1;

    // Instancia as classes filhas nas variáveis das classes mães/abstratas (Busca e ArvoreGeradoraMinima).
    // Permite trocar o algoritmo facilmente no futuro sem quebrar o resto do código.
    Busca* algoritmoBusca = new BuscaProfundidade(meuGrafo);
    ArvoreGeradoraMinima* algoritmoMST = new AGMKruskal(meuGrafo);

    int opcao = 0;
    while (opcao != 5) {
        std::cout << "\n |==============| MENU |==============|" << std::endl;
        std::cout <<"1. Info(Dados do grafo: numero de vertices(n), numero de arestas(m) e grau medio(d_medio))\n2. Print(mostra os vertices, seus respectivos viznhos e os valores de suas arestas)\n3. Busca(Imprime a Arvore de profundidade a partir do vertice digitado)\n4. MST(Imprime a Arvore Geradora Minima do Grafo)\n5. Sair\nEscolha: ";
        std::cin >> opcao;
        switch (opcao) {
            case 1: meuGrafo->info(); break;
            case 2: meuGrafo->print(); break;
            case 3: {
                int raiz;
                std::cout << "Raiz: "; std::cin >> raiz;
                algoritmoBusca->executar(raiz);
                break;
            }
            case 4: algoritmoMST->MST(); break;
        }
    }

    // Como usamos o operador 'new' para alocar espaço na memória Heap, 
    // precisamos obrigatoriamente usar o 'delete' para evitar vazamento de memória (Memory Leak).
    delete algoritmoBusca;
    delete algoritmoMST;
    delete meuGrafo;
    return 0;
}