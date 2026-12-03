/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinicius Pereira de Morais
*Linguagem   : C (C99)
*Problema    : https://judge.beecrowd.com/en/problems/view/1557
*Data        : 03/12/2026
*Objetivo    : Ler varios valores inteiros N (0 <= N <= 15) ate 0 e imprimir para cada N uma matriz quadrada de potencias de 2 alinhada a direita em campo de largura T (quantidade de digitos do maior valor).
*Dificuldade : Calcular corretamente a largura T do maior numero da matriz (que fica no canto inferior direito: 2^(2*N-2)), formatar cada elemento com largura T sem espaco extra no fim da linha e imprimir uma linha em branco apos cada matriz usando apenas ponteiros.
*Uso de IA   : A IA foi utilizada para suporte e revisao do codigo.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>

// conta quantos digitos decimais um inteiro positivo possui
int contar_digitos(int numero) {
    int digitos = 0;

    if (numero == 0) {
        return 1;
    }

    while (numero > 0) {
        digitos = digitos + 1;
        numero = numero / 10;
    }

    return digitos;
}

// preenche uma matriz N x N onde cada elemento e 2^(linha + coluna) 
void preencher_matriz(int *matriz, int n) {
    int i = 0;
    int j = 0;
    int valor_linha = 1;

    while (i < n) {
        int valor = valor_linha;
        j = 0;

        while (j < n) {
            *(matriz + (i * n) + j) = valor;
            valor = valor * 2;
            j = j + 1;
        }

        valor_linha = valor_linha * 2;
        i = i + 1;
    }
}

// imprime a matriz N x N alinhada a direita com largura T e linha em branco ao final
void imprimir_matriz(int *matriz, int n) {
    int maior = *(matriz + ((n - 1) * n) + (n - 1));
    int largura = contar_digitos(maior);
    int i = 0;
    int j = 0;

    while (i < n) {
        j = 0;
        while (j < n) {
            int elemento = *(matriz + (i * n) + j);
            if (j == 0) {
                printf("%*d", largura, elemento);
            } else {
                printf(" %*d", largura, elemento);
            }
            j = j + 1;
        }
        printf("\n");
        i = i + 1;
    }

    printf("\n");
}

int main(void) {
    int n = 0;

    // Le N ate encontrar 0
    while (scanf("%d", &n) == 1 && n != 0) {
        int *matriz = (int *)malloc((size_t)n * (size_t)n * sizeof(int));
        if (matriz == NULL) {
            return 1;
        }

        preencher_matriz(matriz, n);
        imprimir_matriz(matriz, n);

        free(matriz);
        matriz = NULL;
    }

    return 0;
}