/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinícius Pereira de Morais
*Linguagem   : C
*Problema    : https://judge.beecrowd.com/pt/problems/view/1076
*Data        : 25/11/2026
*Objetivo    : Calcular o total de movimentos de caneta necessários para desenhar um labirinto (grafo não direcionado) sem levantar a caneta do papel e retornando ao vértice inicial, utilizando Busca em Profundidade (DFS) para contar as arestas únicas percorridas.
*Dificuldade : Modelar o labirinto como um grafo não direcionado via matriz de adjacência, evitar a contagem duplicada de arestas repetidas na entrada e compreender que cada aresta única da árvore geradora exige exatamente dois movimentos (ida e volta).
*Uso de IA   : A IA foi utilizada para suporte e revisão do código.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>

// tamanho máximo suportado (um pouco a mais para precaução)
#define MAX 55

int grafo[MAX][MAX];
int visitado[MAX];
int movimentos; // contador de arestas percorridas na ida e na volta

// DFS - explora todos os caminhos a partir do vértice 'u'
void dfs(int grafo[MAX][MAX], int u, int V){
    visitado[u] = 1; // vértice atual visitado

    for(int i = 0; i < V; i++){
        if(grafo[u][i] && !visitado[i]){ // se há aresta e o vértice não foi visitado
            movimentos++; // conta a ida
            dfs(grafo, i, V); // explora o próximo vértice
            movimentos++; // conta a volta
        }
    }
}
int main() {
    int T; // casos de teste
    scanf("%d", &T);

    while (T > 0) {
        int inicio; // nó inicial e final do desenho
        int V, E;   // vertices e arestas

        scanf("%d", &inicio);
        scanf("%d %d", &V, &E);

        // zera a matriz de adjacência e o vetor de visitados para o novo caso
        for (int i = 0; i < MAX; i++) {
            visitado[i] = 0;
            for (int j = 0; j < MAX; j++) {
                grafo[i][j] = 0;
            }
        }

        // lê as E arestas informadas na entrada
        for (int i = 0; i < E; i++) {
            int u, v;
            scanf("%d %d", &u, &v);

            grafo[u][v] = 1;
            grafo[v][u] = 1;
        }

        movimentos = 0;
        dfs(grafo, inicio, V);

        printf("%d\n", movimentos);

        T--; // proximo caso
    }

    return 0;
}