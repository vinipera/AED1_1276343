/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinicius Pereira de Morais
*Linguagem   : C (C99)
*Problema    : https://judge.beecrowd.com/pt/problems/view/1069
*Data        : 03/12/2026
*Objetivo    : Ler N casos de teste com strings de ate 1000 caracteres contendo '<', '>' e '.' e imprimir quantos pares de diamantes "<>" podem ser formados apos ignorar a areia '.'.
*Dificuldade : Ler cada string com seguranca usando ponteiros e contar os pares '<' e '>' na ordem certa (inclusive quando novos diamantes se formam apos tirar um par) sem usar colchetes [].
*Uso de IA   : A IA foi utilizada para suporte e revisao do codigo.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>

// conta os pares de diamantes formados ao percorrer a string da esquerda para a direita.
int contar_diamantes(char *texto) {
    char *atual = texto;
    // guarda quantos sinais '<' ainda podem ser combinados com um '>' posterior.
    int abertos = 0;
    int diamantes = 0;

    // os pontos representam areia e sao ignorados pela contagem.
    while (*atual != '\0') {
        if (*atual == '<') {
            abertos = abertos + 1;
        } else if (*atual == '>') {
            // so forma um par se houver um '<' anterior ainda sem combinacao.
            if (abertos > 0) {
                abertos = abertos - 1;
                diamantes = diamantes + 1;
            }
        }
        atual = atual + 1;
    }

    return diamantes;
}

int main(void) {
    // le a quantidade de casos de teste e define o tamanho
    int n = 0;
    int caso = 0;
    int tamanho_max = 1005;
    char *texto = NULL;

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    // reserva memoria suficiente para uma string de ate 1000 caracteres e o terminador.
    texto = (char *)malloc((size_t)tamanho_max * sizeof(char));
    if (texto == NULL) {
        return 1;
    }

    // le cada string, calcula os pares e exibe o resultado.
    while (caso < n) {
        int total = 0;
        if (scanf("%1004s", texto) == 1) {
            total = contar_diamantes(texto);
            printf("%d\n", total);
        }
        caso = caso + 1;
    }

    // libera o buffer antes de encerrar o programa.
    free(texto);
    texto = NULL;

    return 0;
}