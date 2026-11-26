// --------------------------------------------------------------------------
// Disciplina  : Algoritmo e Estrutura de Dados 2026S1
// Nome        : Vinícius Pereira de Morais
// Linguagem   : C (C99)
// Problema    : https://judge.beecrowd.com/en/problems/view/1123
// Data        : 26/11/2026
// Objetivo    : Calcular o menor custo total em pedagios para levar o veiculo da cidade de reparo K ate o destino C - 1, respeitando que ao entrar na rota de servico (0, 1, ..., C - 1) o veiculo deve segui-la em ordem crescente ate o destino.
// Dificuldade : Modelar corretamente a restricao da rota de servico no grafo (impedir desvios apos entrar em 0..C-1 e permitir apenas transicoes i -> i+1 dentro da rota) aplicando o algoritmo de Dijkstra.
// Uso de IA   : A IA foi utilizada para a elaboracao, comentarios e verificacao do codigo.
// --------------------------------------------------------------------------

#include <stdbool.h>
#include <stdio.h>

#define MAXN 255
#define INF 1000000000

/* matriz de adjacencia com o custo de pedagio entre cada par de cidades */
int grafo[MAXN][MAXN];
/* menor custo acumulado da cidade de reparo (K) ate cada cidade */
int dist[MAXN];
bool visitado[MAXN];
void inicializar_grafo(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            grafo[i][j] = INF;
        }
    }
}
int dijkstra(int n, int c, int origem) {
    int destino = c - 1;

    /* reinicia distancias e estados antes de cada caso de teste */
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = false;
    }
    dist[origem] = 0;

    for (int passo = 0; passo < n; passo++) {
        int u = -1;
        int menor_dist = INF;

        /* escolhe a cidade ainda nao visitada com menor custo atual */
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && dist[i] < menor_dist) {
                menor_dist = dist[i];
                u = i;
            }
        }

        /* para se nao houver mais cidades alcancaveis ou se chegou ao destino */
        if (u == -1 || u == destino) {
            break;
        }

        visitado[u] = true;

        if (u < destino) {
            /* na rota de servico: permite apenas seguir para a proxima cidade u + 1 */
            int v = u + 1;
            if (grafo[u][v] < INF && dist[u] + grafo[u][v] < dist[v]) {
                dist[v] = dist[u] + grafo[u][v];
            }
        } else {
            /* fora da rota de servico: testa transicao para qualquer vizinho v */
            for (int v = 0; v < n; v++) {
                if (!visitado[v] && grafo[u][v] < INF) {
                    if (dist[u] + grafo[u][v] < dist[v]) {
                        dist[v] = dist[u] + grafo[u][v];
                    }
                }
            }
        }
    }

    return dist[destino];
}

int main(void) {
    int n, m, c, k;

    /* le cada caso de teste ate a linha com quatro zeros */
    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4) {
        if (n == 0 && m == 0 && c == 0 && k == 0) {
            break;
        }

        inicializar_grafo(n);

        /* le as M estradas de mao dupla e guarda o menor pedagio entre u e v */
        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            if (p < grafo[u][v]) {
                grafo[u][v] = p;
                grafo[v][u] = p;
            }
        }

        int resposta = dijkstra(n, c, k);
        printf("%d\n", resposta);
    }

    return 0;
}