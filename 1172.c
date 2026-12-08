
/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinicius Pereira de Morais
*Linguagem   : C (C99)
*Problema    : https://judge.beecrowd.com/pt/problems/view/1172
*Data        : 02/12/2026
*Objetivo    : Ler 10 valores inteiros, substituir valores nulos ou negativos (menor ou igual a 0) por 1 e imprimir no formato X[i] = valor usando apenas ponteiros.
*Dificuldade : Acessar e percorrer a regiao de memoria dos 10 inteiros usando apenas aritmetica de ponteiros e desreferenciacao (*), sem utilizar colchetes [].
*Uso de IA   : A IA foi utilizada para suporte e revisao do codigo.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>

// le 10 inteiros usando ponteiro e substitui valores menores ou iguais a zero por 1 
void ler_e_substituir(int *inicio, int quantidade) {
    int *p = inicio;
    int *fim = inicio + quantidade;

    // percorre os 10 enderecos consecutivos na memoria 
    while (p < fim) {
        scanf("%d", p);

        // valores nulos ou negativos viram 1 
        if (*p <= 0) {
            *p = 1;
        }

        p = p + 1;
    }
}

void imprimir_valores(int *inicio, int quantidade) {
    int *p = inicio;
    int indice = 0;

    while (indice < quantidade) {
        printf("X[%d] = %d\n", indice, *p);
        p = p + 1;
        indice = indice + 1;
    }
}

int main(void) {
    int quantidade = 10;
    int *vetor = (int *)malloc((size_t)quantidade * sizeof(int));

    if (vetor == NULL) {
        return 1;
    }

    ler_e_substituir(vetor, quantidade);
    imprimir_valores(vetor, quantidade);

    free(vetor);
    vetor = NULL;

    return 0;
}
