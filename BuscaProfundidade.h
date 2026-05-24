#ifndef BUSCAPROFUNDIDADE_H
#define BUSCAPROFUNDIDADE_H

#include "Busca.h"
#include <vector>

class BuscaProfundidade : public Busca {
private:
    std::vector<int> pais;
    std::vector<int> niveis;
    std::vector<bool> visitados;

    void dfs(int u, int paiAtual, int nivelAtual);

public:
    BuscaProfundidade(Grafo* grafo);
    void executar(int raiz) override;
};

#endif