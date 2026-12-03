/*--------------------------------------------------------------------------*
*Disciplina  : Algoritmo e Estrutura de Dados 2026S1
*Nome        : Vinícius Pereira de Morais
*Linguagem   : C (C99)
*Problema    : https://judge.beecrowd.com/pt/problems/view/1201
*Data        : 02/12/2026
*Objetivo    : Implementar uma Árvore Binária de Busca (BST) com inteiros suportando inserção (I), busca (P), remoção (R) e impressões dos percursos PREFIXA, INFIXA e POSFIXA.
*Dificuldade : Ler os comandos até o fim do arquivo (EOF), tratar corretamente a remoção de nó com 2 filhos usando o antecessor (maior da subárvore esquerda) e evitar espaço extra no final das linhas de percurso.
*Uso de IA   : A IA foi utilizada para suporte e revisão do código.
*--------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *criar_no(int valor) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        exit(1);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No *inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        return criar_no(valor);
    }

    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

int buscar(No *raiz, int valor) {
    No *atual = raiz;

    while (atual != NULL) {
        if (valor == atual->valor) {
            return 1; // Encontrou 
        } else if (valor < atual->valor) {
            atual = atual->esq; // desce para a esquerda 
        } else {
            atual = atual->dir; // desce para a direita 
        }
    }

    return 0;
}

// encontra o no com maior valor de uma subarvore (vai para o máx da direita)
No *maior_no(No *no) {
    while (no != NULL && no->dir != NULL) {
        no = no->dir;
    }
    return no;
}

// remove um valor da BST, se ele existir 
No *remover(No *raiz, int valor) {

    if (raiz == NULL) {
        return NULL;
    }

    // procura o no a ser removido 
    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        // sem filho esquerdo (pode nao ter filhos ou ter so filho a direita) 
        if (raiz->esq == NULL) {
            No *temp = raiz->dir;
            free(raiz);
            return temp;
        }

        // sem filho direito (tem apenas filho a esquerda) 
        if (raiz->dir == NULL) {
            No *temp = raiz->esq;
            free(raiz);
            return temp;
        }

        // tem dois filhos -> pega o antecessor (maior da subarvore esquerda) 
        No *antecessor = maior_no(raiz->esq);
        raiz->valor = antecessor->valor;
        raiz->esq = remover(raiz->esq, antecessor->valor);
    }

    return raiz;
}

// PREFIXO
void prefixa(No *no, int *primeiro) {
    if (no == NULL) {
        return;
    }

    if (*primeiro == 1) {
        printf("%d", no->valor);
        *primeiro = 0;
    } else {
        printf(" %d", no->valor);
    }

    prefixa(no->esq, primeiro);
    prefixa(no->dir, primeiro);
}

// INFIXO
void infixa(No *no, int *primeiro) {
    if (no == NULL) {
        return;
    }

    infixa(no->esq, primeiro);

    if (*primeiro == 1) {
        printf("%d", no->valor);
        *primeiro = 0;
    } else {
        printf(" %d", no->valor);
    }

    infixa(no->dir, primeiro);
}

// POSFIXA
void posfixa(No *no, int *primeiro) {
    if (no == NULL) {
        return;
    }

    posfixa(no->esq, primeiro);
    posfixa(no->dir, primeiro);

    if (*primeiro == 1) {
        printf("%d", no->valor);
        *primeiro = 0;
    } else {
        printf(" %d", no->valor);
    }
}

void liberar_arvore(No *raiz) {
    if (raiz == NULL) {
        return;
    }
    liberar_arvore(raiz->esq);
    liberar_arvore(raiz->dir);
    free(raiz);
}

int main(void) {
    No *raiz = NULL;
    char comando[20];
    int x;

    // continua lendo comandos ate o fim da entrada
    while (scanf("%19s", comando) == 1) {

        if (strcmp(comando, "I") == 0) {
            scanf("%d", &x);
            raiz = inserir(raiz, x);

        } else if (strcmp(comando, "P") == 0) {
            scanf("%d", &x);

            if (buscar(raiz, x) == 1) {
                printf("%d existe\n", x);

            } else {
                printf("%d nao existe\n", x);
            }

        } else if (strcmp(comando, "R") == 0) {
            scanf("%d", &x);
            raiz = remover(raiz, x);

        } else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixa(raiz, &primeiro);
            printf("\n");

        } else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixa(raiz, &primeiro);
            printf("\n");

        } else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    liberar_arvore(raiz);
    return 0;
}