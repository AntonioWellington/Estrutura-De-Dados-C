#include <stdio.h>
#include <stdlib.h>
#include "arvores.h"

/*int inserir(Node **no, Dados *dados, int valor) {
    Node *novo = (Node*)malloc(sizeof(Node));

    if(novo == NULL) {
        printf("Erro: Memoria não alocada.\n");

        return 1;
    }

    novo -> valor = valor;
    novo -> direita = NULL;
    novo -> esquerda = NULL;

    if(no == NULL) {
        no = novo;
    }
    else {
        Node *aux = no;
        while(aux) {
            if(valor > aux && aux -> direita == NULL) {
                aux -> direita;
            }
            else if()
        }
    }
};*/

Node *criar_no(int valor) {
    Node *novo = (Node*)malloc(sizeof(Node));

    if(novo == NULL) {
        printf("ERRO: Memoria não alocada...");
        return NULL;
    }

    novo -> date = valor;
    novo -> direita = NULL;
    novo -> esquerda = NULL;

    return novo;
};

void inserir(Node **no, int valor) {
    if(*no == NULL) {
        Node *novo = criar_no(valor);
        if(novo != NULL) {
            *no = novo;
        }
        return;
    }
    
    if(valor >= (*no)  -> date) {
        pecorrer(&((*no) -> direita), valor);
    }
    else {
        pecorrer(&((*no) -> esquerda), valor);
    }
};

void pre_ordem(Node *no) {
    if(no == NULL) {
        return;
    }
    else {
        printf("%d", no -> date);
        pre_ordem(no -> esquerda);
        pre_ordem(no -> direita);
    }
};

void in_ordem(Node *no) {
    if(no == NULL) {
        return;
    }
    else {
        pre_ordem(no -> esquerda);
        printf("%d", no -> date);
        pre_ordem(no -> direita);
    }
};

void pos_ordem(Node *no) {
    if(no == NULL) {
        return;
    }
    else {
        pre_ordem(no -> esquerda);
        printf("%d", no -> date);
        pre_ordem(no -> direita);
    }
};

Node *remover(Node **no, int valor) {
    if(valor == (*no) -> date) {
        Node *aux = *no;
        if((*no) -> direita == NULL && (*no) -> esquerda != NULL) {
            *no = (*no) -> esquerda;
        }
        else if((*no) -> direita != NULL && (*no) -> esquerda == NULL) {
            *no = (*no) -> esquerda;
        }
        else if() {
            
        }
    }

    if(valor < *no) {
        remover((*no) -> esquerda, valor);
    }
    else {
        remover((*no) -> direita, valor);
    }
};