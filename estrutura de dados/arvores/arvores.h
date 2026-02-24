#ifndef ARVORES_H
#define ARVORES_H

typedef struct Node {
    int date;
    struct Node *direita;
    struct Node *esquerda;
} Node;

typedef struct Dados {
    int quantidade_de_nos;
    int altura;
} Dados;

void menu();

int inserir(Node *no, Dados *dados);

Node* destruir_arvore(Node *no, Dados *dados);

int buscar(Node *no, Dados *dados);

void imprimir(Node *no, Dados *dados);

void iniciar_arvore(Node *no, Dados *dados);

#endif