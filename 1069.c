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

// le uma linha da entrada usando ponteiros ate achar '\n' ou o fim da entrada
void ler_linha(char *texto, int tamanho_max) {
    char *atual = texto;
    char *ultimo = texto + tamanho_max - 1;
    int letra = 0;

    // ignora possiveis '\n' ou '\r' que sobraram da leitura anterior
    letra = getchar();
    while (letra == '\n' || letra == '\r') {
        letra = getchar();
    }

    // guarda cada caractere na memoria apontada por atual
    while (letra != EOF && letra != '\n' && atual < ultimo) {
        if (letra != '\r') {
            *atual = (char)letra;
            atual = atual + 1;
        }
        letra = getchar();
    }

    *atual = '\0';
}

// conta quantos diamantes "<>" existem percorrendo a string com ponteiro
int contar_diamantes(char *texto) {
    char *atual = texto;
    int abertos = 0;
    int diamantes = 0;

    while (*atual != '\0') {
        if (*atual == '<') {
            // guarda que abriu um lado do diamante
            abertos = abertos + 1;
        } else if (*atual == '>') {
            // se ja havia algum '<' aberto, fecha um diamante
            if (abertos > 0) {
                abertos = abertos - 1;
                diamantes = diamantes + 1;
            }
        }
        // se for '.', nao faz nada e avanca para o proximo caractere
        atual = atual + 1;
    }

    return diamantes;
}

int main(void) {
    int n = 0;
    int caso = 0;
    int tamanho_max = 1005;
    char *texto = NULL;

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    // aloca espaco na memoria para guardar a linha usando ponteiro
    texto = (char *)malloc((size_t)tamanho_max * sizeof(char));
    if (texto == NULL) {
        return 1;
    }

    while (caso < n) {
        int total = 0;
        ler_linha(texto, tamanho_max);
        total = contar_diamantes(texto);
        printf("%d\n", total);
        caso = caso + 1;
    }

    free(texto);
    texto = NULL;

    return 0;
}