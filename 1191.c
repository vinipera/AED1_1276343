/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinícius Pereira de Morais
*Linguagem   : C
*Problema    : https://judge.beecrowd.com/pt/problems/view/1191
*Data        : 25/11/2026
*Objetivo    : Reconstruir o percurso pós-ordem (Post-order) de uma árvore binária a partir dos percursos pré-ordem (Pre-order) e em-ordem (In-order) lidos até o fim de arquivo (EOF).
*Dificuldade : Tratar a leitura contínua de casos de teste até o EOF sem um contador inicial de casos, utilizando recursão e divisão de índices para localizar a raiz de cada subárvore no percurso em-ordem.
*Uso de IA   : A IA foi utilizada para suporte e revisão do código e para
*              verificação da quantidade de casos.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>

// recebe também o índice atual do pré-ordem como parâmetro
// devolve o próximo índice do pré-ordem depois de consumir esta subárvore.
int pos_ordem(char pre[], char in[], int ini_in, int fim_in, int idx_pre) {
    if (ini_in > fim_in) {
        return idx_pre;
    }

    char raiz = pre[idx_pre];  
    idx_pre++;     

    // localiza a raiz dentro do trecho em-ordem
    int pos_raiz = ini_in;
    while (pos_raiz <= fim_in && in[pos_raiz] != raiz) {
        pos_raiz++;
    }

    // subárvore esquerda
    idx_pre = pos_ordem(pre, in, ini_in, pos_raiz - 1, idx_pre);
    // subárvore direita
    idx_pre = pos_ordem(pre, in, pos_raiz + 1, fim_in, idx_pre);

    printf("%c", raiz); 
    return idx_pre;
}

int main() {
    char pre[30], in[30];

    while (scanf("%s %s", pre, in) == 2) {
        int tamanho = strlen(pre);

        pos_ordem(pre, in, 0, tamanho - 1, 0);
        printf("\n");
    }

    return 0;
}