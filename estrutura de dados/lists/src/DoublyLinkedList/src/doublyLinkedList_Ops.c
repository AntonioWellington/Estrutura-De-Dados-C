#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "doubleLinkedList.h"

static Status doublyLinkedList_push_back_impl(void *list, Date *date);
static Status doublyLinkedList_push_front_impl(void *list, Date *date);
static Status doublyLinkedList_insert_impl(void *list, Date *date, int posicao);
static Status doublyLinkedList_reverse_impl(void *list); // Inverte os ponteiros o inicio = fim e o fim = inicio...
static Status doublyLinkedList_clear_impl(void *list);
static Node  *doublyLinkedList_pop_back_impl(void *list);
static Node  *doublyLinkedList_pop_front_impl(void *list);
static Node  *doublyLinkedList_new_node_impl(Date *date);

typedef struct Node {
    Date  *date;
    struct Node *next;
    struct Node *previous;
} Node;

DataStructuresLists *doublyLinkedList(void) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists*) malloc(sizeof(DataStructuresLists));

    if(!doublyLinkedList){
        return NULL;
    }    
    
    doublyLinkedList->beginning  = NULL;
    doublyLinkedList->end        = NULL;
    doublyLinkedList->size       = 0;
    
    doublyLinkedList->push_back  = doublyLinkedList_push_back_impl;
    doublyLinkedList->push_front = doublyLinkedList_push_front_impl;
    doublyLinkedList->pop_back   = doublyLinkedList_pop_back_impl;
    doublyLinkedList->pop_front  = doublyLinkedList_pop_front_impl;
    doublyLinkedList->clear      = doublyLinkedList_clear_impl;
    doublyLinkedList->reverse    = doublyLinkedList_reverse_impl;

    doublyLinkedList->empty      = doublyLinkedList_empty_impl;
    doublyLinkedList->print      = doublyLinkedList_print_list_impl;
    doublyLinkedList->length     = doublyLinkedList_length_impl;
    doublyLinkedList->front      = doublyLinkedList_front_impl;
    doublyLinkedList->back       = doublyLinkedList_back_impl;

    return doublyLinkedList;
};

static Node *doublyLinkedList_new_node_impl(Date *date) {
    Node *new = (Node*)malloc(sizeof(Node));

    if(!new) {
        return NULL;
    }

    new->date     = date;
    new->next     = NULL;
    new->previous = NULL;

    return new;
};

static Status doublyLinkedList_push_back_impl(void *list, Date *date) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    Node *new = new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(!doublyLinkedList->beginning) {
        doublyLinkedList->beginning = doublyLinkedList->end = new;
    }
    else {
        doublyLinkedList->end->next = new;
        new->previous               = doublyLinkedList->end;
        doublyLinkedList->end       = new;
    }

    doublyLinkedList->size ++;

    return SUCCESS;
};

static Status doublyLinkedList_push_front_impl(void *list, Date *date) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    Node *new = new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(!doublyLinkedList->beginning) {
        doublyLinkedList->beginning = doublyLinkedList->end = new;
    }
    else {
        new->next                             = doublyLinkedList->beginning;
        new->previous                         = NULL;
        doublyLinkedList->beginning->previous = new;
        doublyLinkedList->beginning           = new;
    }

    doublyLinkedList->size ++;

    return SUCCESS;
};

static Node *doublyLinkedList_pop_back_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    Node *aux;

    if(doublyLinkedList->empty(doublyLinkedList) == EMPTY_LIST) {
        return NULL;
    }
    else {
        if(doublyLinkedList->beginning == doublyLinkedList->end) {
            aux                         = doublyLinkedList->beginning;
            doublyLinkedList->beginning = NULL;
            doublyLinkedList->end       = NULL;
        }
        else {
            aux                         = doublyLinkedList->end;
            doublyLinkedList->end       = doublyLinkedList->end->previous;
            doublyLinkedList->end->next = NULL;
        }
    } 


    doublyLinkedList->size--;

    return aux;
};

static Node *doublyLinkedList_pop_front_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    Node *aux;

    if(doublyLinkedList->empty(doublyLinkedList) == EMPTY_LIST) {
        return NULL;
    }

    if(doublyLinkedList->beginning == doublyLinkedList->end) {
        aux                         = doublyLinkedList->beginning;
        doublyLinkedList->beginning = NULL;
        doublyLinkedList->end       = NULL;
    }
    else {
        aux                                   = doublyLinkedList->beginning;
        doublyLinkedList->beginning           = doublyLinkedList->beginning->next;
        doublyLinkedList->beginning->previous = NULL;
    }

    doublyLinkedList->size--;

    return aux;
};

static Status doublyLinkedList_reverse_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    Node *aux  = doublyLinkedList->beginning;
    Node *temp = NULL;

    while(aux) {
        temp          = aux->next;
        aux->next     = aux->previous;
        aux->previous = temp;
        aux           = temp;
    }

    temp                        = doublyLinkedList->beginning;
    doublyLinkedList->beginning = doublyLinkedList->end;
    doublyLinkedList->end       = temp;
};

static Status doublyLinkedList_clear_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    while(list_size(doublyLinkedList) != 0) {
        doublyLinkedList->pop_back(doublyLinkedList);
        doublyLinkedList->pop_front(doublyLinkedList);
    }
};

/*void menu() {
    DataStructuresLists *d = doublyLinkedList();
    Node *r;
    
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
                d->push_front(&doublyLinkedList, date);
                break;
            case 2:
                printf("Digite um valor: ");
                scanf("%d", &date);
                d->push_back(&doublyLinkedList, date);
                break;
            case 3:
                r = list_pop_front(&doublyLinkedList);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 4:
                r = d->pop_back(&doublyLinkedList);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 5:
                printf("Lista antiga: \n");
                print(&doublyLinkedList);
                d->reverse(&doublyLinkedList);
                printf("Lista nova: \n");
                print(&doublyLinkedList);
                break;
            case 6:
                tam = d->length(&doublyLinkedList);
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
};*/