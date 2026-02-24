#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "singlyCircularList.h"

static Status scl_push_back_impl(void *list, Date *date);
static Status scl_push_front_impl(void *list, Date *date);
static Status scl_insert_impl(void *list, Date *date, int posicao);
static Status scl_reverse_impl(void *list);
static Status scl_clear_impl(void *list);
static Node  *scl_pop_back_impl(void *list);
static Node  *scl_pop_front_impl(void *list);
static Node  *scl_new_node(Date *date);

typedef struct Node {
    Date *date;
    struct Node *next;
}Node;

const DataStructuresLists *scl_list(void) {
    DataStructuresLists *scl_list = (DataStructuresLists *)malloc(sizeof(DataStructuresLists));

    scl_list->beginning  = NULL;
    scl_list->end        = NULL;
    scl_list->size       = 0;
    
    scl_list->push_back  = scl_push_back_impl;
    scl_list->push_front = scl_push_front_impl;
    scl_list->pop_back   = scl_pop_back_impl;
    scl_list->pop_front  = scl_pop_front_impl;
    scl_list->reverse    = scl_reverse_impl;

    scl_list->empty      = scl_empty_impl;
    scl_list->front      = scl_front_impl;
    scl_list->back       = scl_back_impl;
    scl_list->count      = scl_count_impl;
    scl_list->length     = scl_size_impl;

    return scl_list;
};

static Node *scl_new_node(Date *date) {
    Node *new = (Node*)malloc(sizeof(Node));

    if(!new) {
        return NULL;
    }

    new->date = date;
    new->next = NULL;

    return new;
};

static Status scl_push_front_impl(void *list, Date *date) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    Node *new = scl_new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(scl_list->empty(scl_list) == EMPTY_LIST) {
        scl_list->beginning = new;
        scl_list->end       = new;
        new->next           = new;
    }
    else {
        new->next           = scl_list->beginning;
        scl_list->end->next = new;
        scl_list->beginning = new;
    }
    scl_list->size++;

    return SUCCESS;
};

static Status scl_push_back_impl(void *list, Date *date) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    Node *new = scl_new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(scl_list->empty(scl_list) == EMPTY_LIST) {
        scl_list->beginning = new;
        scl_list->end       = new;
        new->next           = new;
    } 
    else {       
        new->next           = scl_list->beginning;
        scl_list->end->next = new;
        scl_list->end       = new;
    }
    scl_list->size++;

    return SUCCESS;
};

static Node *scl_pop_front_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    Node *aux;

    if(scl_list->beginning == NULL) {
        return NULL;
    }

    if(scl_list->beginning == scl_list->end) {
        aux                 = scl_list->beginning;
        scl_list->beginning = scl_list->end = NULL;
    }
    else {
        aux                 = scl_list->beginning;
        scl_list->beginning = scl_list->beginning->next;
        scl_list->end->next = scl_list->beginning;
    }
    scl_list->size--;

    return aux;

};

static Node *scl_pop_back_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    Node *aux;

    if(scl_list->beginning == NULL) {
        return NULL;
    }

    if(scl_list->beginning == scl_list->end) {
        aux                 = scl_list->beginning;
        scl_list->beginning = scl_list->end = NULL;
    }
    else {
        aux = scl_list->beginning;

        while(aux->next != scl_list->end) {
            aux = aux->next;
        }

        Node *remove  = scl_list->end;
        scl_list->end       = aux;
        scl_list->end->next = scl_list->beginning;
        aux                 = remove;
    } 
    scl_list->size--;

    return aux;
};

static Status scl_reverse_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    singlyLinkedList->end->next = NULL;
    Node *aux  = singlyLinkedList->beginning;
    Node *auxL = NULL;
    Node *temp = NULL;

    while(aux) {
        temp      = aux->next;
        aux->next = auxL;
        auxL      = aux;
        aux       = temp;
    }

    temp                        = singlyLinkedList->beginning;
    singlyLinkedList->beginning = singlyLinkedList->end;
    singlyLinkedList->end       = temp;
    singlyLinkedList->end->next = singlyLinkedList->beginning;

    return SUCCESS;
};

static Status scl_clear_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    while(scl_list->length(scl_list) != 0) {
        scl_list->pop_back(scl_list);
        scl_list->pop_front(scl_list);
    };
    free(scl_list);

    return SUCCESS;
};

/*int contar_digitos(int digito) {
    int d   = 0;
    int num = digito;
    do {
        d ++;
        num /= 10;
    } while(num != 0);

    return d;
};*/

/*void menu() {
    List l = scl_list();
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
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite um valor: ");
                scanf("%d", &date);
                push_back(&scl_list, date, 1);
                break;
            case 2:
                printf("Digite um date: ");
                scanf("%d", &date);
                scl_push_back_impl(&scl_list, date, 2);
                break;
            case 3:
                r = scl_pop_back_impl(&scl_list);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 4:
                r = pop_back(&scl_list);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 5:
                print(&scl_list);
                break;
            case 6:
                tam = size(&scl_list);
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