/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinícius Pereira de Morais
*Linguagem   : C
*Problema    : https://judge.beecrowd.com/pt/problems/view/1191
*Data        : 25/11/2026
*Objetivo    : Reconstruir o percurso pós-ordem (Post-order) de uma árvore binária a partir dos percursos pré-ordem (Pre-order) e em-ordem (In-order) lidos até o fim de arquivo (EOF).
*Dificuldade : Tratar a leitura contínua de casos de teste até o EOF sem um contador inicial de casos, utilizando recursão e divisão de índices para localizar a raiz de cada subárvore no percurso em-ordem.
*Uso de IA   : A IA foi utilizada para suporte e revisão do código e para verificação de a quantidade de casos.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>

// variável global que acompanha o índice atual no percurso pré-ordem
int idx_pre;
void pos_ordem(char pre[], char in[], int ini_in, int fim_in) {
    if (ini_in > fim_in) {
        return;
    }

    char raiz = pre[idx_pre++];

    // localiza a posição da raiz atual dentro do trecho do percurso em-ordem
    int pos_raiz = ini_in;
    while (pos_raiz <= fim_in && in[pos_raiz] != raiz) {
        pos_raiz++;
    }

    // subárvore esquerda (elementos à esquerda de pos_raiz)
    pos_ordem(pre, in, ini_in, pos_raiz - 1);
    // subárvore direita (elementos à direita de pos_raiz)
    pos_ordem(pre, in, pos_raiz + 1, fim_in);
    // imprime a raiz somente após visitar as duas subárvores
    printf("%c", raiz);
}

int main() {
    char pre[30], in[30];

    while (scanf("%s %s", pre, in) != EOF) {
        int tamanho = strlen(pre); // descobre a quantidade de nós da árvore pelo tamanho da string
        idx_pre = 0; // reinicia o índice do pré-ordem para cada caso

        pos_ordem(pre, in, 0, tamanho - 1);
        printf("\n");
    }

    return 0;
}