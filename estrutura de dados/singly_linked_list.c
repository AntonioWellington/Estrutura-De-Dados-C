#include <stdio.h>
#include <stdlib.h>
#include "list.h"

typedef struct Node {
    int date;
    struct Node *next;
} Node;

typedef struct List {
    int tamanho;
    Node *beginning;
    Node *end;
} List;

void list(List *lista) {
    lista -> beginning = NULL;
    lista -> end = NULL;
    lista -> tamanho = 0;
};

Node *new_node(int date) {
    Node *novo = (Node*)malloc(sizeof(Node));

    if(!novo) {
        printf("ERRO: Memoria não alocada.\n");
        return NULL;
    }

    novo -> date = date;
    novo -> next = NULL;

    return novo;
};

int push_back(List *lista, int date) {
    Node *novo = new_node(date);

    if(!novo) {
        printf("ERRO: Memoria não alocada.\n");
        return 1;
    }

    if(!lista -> beginning) {
        lista -> beginning = novo;
        lista -> end = novo;
    }
    else {
        lista -> end -> next = novo;
        lista -> end = novo;
    }

    lista -> tamanho ++;

    return 0;
};

int push_front(List *lista, int date) {
    Node *novo = new_node(date);

    if(!novo) {
        printf("ERRO: Memoria não alocada.\n");
        return 1;
    }

    if(!lista -> beginning) {
        lista -> beginning = novo;
        lista -> end = novo;
    }
    else {
        novo -> next = lista -> beginning;
        lista -> beginning = novo;
    }

    lista -> tamanho ++;

    return 0;
};

Node *pop_back(List *lista) {
    Node *aux;
    
    if(empty(lista) == 1) {
        printf("Lista vazia.\n");
        return NULL;
    }
    else {
        if(lista -> beginning == lista -> end) {
            aux = lista -> beginning;
            lista -> beginning = NULL;
            lista -> end = NULL;
        }
        else {
            aux = lista -> beginning;

            while(aux -> next != lista -> end) {
                aux = aux -> next;
            }

            Node *removido = lista -> end;
            lista -> end = aux;
            lista -> end -> next = NULL;
            aux = removido;
        }
    } 


    lista -> tamanho --;

    return aux;
};

Node *pop_front(List *lista) {
    Node *aux;

    if(empty(lista) == 1) {
        printf("Lista vazia.\n");
        return NULL;
    }

    if(lista -> beginning == lista -> end) {
        aux = lista -> beginning;
        lista -> beginning = NULL;
        lista -> end = NULL;
    }
    else {
        aux = lista -> beginning;
        lista -> beginning = lista -> beginning -> next;
    }

    lista -> tamanho --;

    return aux;
};

void reverse(List *lista) {
    Node *aux = lista -> beginning;
    Node *auxL = NULL;
    Node *temp = NULL;

    while(aux) {
        temp = aux -> next;
        aux -> next = auxL;
        auxL = aux;
        aux = temp;
    }

    temp = lista -> beginning;
    lista -> beginning = lista -> end;
    lista -> end = temp;
};

void clear(List *lista) {
    while(size(lista) != 0) {
        pop_back(lista);
        pop_front(lista);
    }
};

int size(List *lista) {
    if(empty(lista) == 0) {
        printf("Lista vazia.\n");
        return -1;
    }
    return lista -> tamanho;
};

int empty(List *lista) {
    if(lista -> beginning != NULL) {
        return 0;
    }
    return 1;
}

void print(List *lista) {
    Node *aux;

    if(empty(lista) == 1) {
        printf("Lista vazia.\n");
    }
    else {
        aux = lista -> beginning;
        while(aux) {
            printf("[%d] -> ", aux -> date);
            aux = aux -> next;
        }
        printf("[NULL]\n");
    }
};

void menu() {
    List lista;
    Node *r;
    list(&lista);
    int date, opcao, tam; 

    do {
        printf("\n--- MENU LISTA ---\n");
        printf("1 - Inserir no inicio\n");
        printf("2 - Inserir no final\n");
        printf("3 - Remover no inicio\n");
        printf("4 - Remover no final\n");
        printf("5 - Exibir\n");
        printf("6 - Tamanho\n");
        printf("7 - Destruir lista\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite um valor: ");
                scanf("%d", &date);
                push_front(&lista, date);
                break;
            case 2:
                printf("Digite um valor: ");
                scanf("%d", &date);
                push_back(&lista, date);
                break;
            case 3:
                r = pop_front(&lista);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 4:
                r = pop_back(&lista);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 5:
                printf("Lista antiga: \n");
                print(&lista);
                reverse(&lista);
                printf("Lista nova: \n");
                print(&lista);
                break;
            case 6:
                tam = size(&lista);
                if(tam != -1) {
                    printf("Tamanho: %d\n", tam);
                }
                break;
            case 0:
                break;
            default:
                printf("Valor invalido\n");
                break;
        }
    } while(opcao != 0);
};

int main() {
    menu();

    return 0;
};