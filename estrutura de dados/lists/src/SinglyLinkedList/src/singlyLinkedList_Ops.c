#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "singlyLinkedList.h"

static Status singlyLinkedList_push_back_impl(void *list, Date *date);
static Status singlyLinkedList_push_front_impl(void *list, Date *date);
static Status singlyLinkedList_insert_impl(void *list, Date *date, int posicao);
static Status singlyLinkedList_reverse_impl(void *list); // Inverte os ponteiros o inicio = fim e o fim = inicio...
static Status singlyLinkedList_clear_impl(void *list);
static Node  *singlyLinkedList_pop_back_impl(void *list);
static Node  *singlyLinkedList_pop_front_impl(void *list);
static Node  *new_node(Date *date);

typedef struct Node {
    Date *date;
    Node *next;
} Node;
typedef Node Node;

const DataStructuresLists *singlyLinkedList(void) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)malloc(sizeof(DataStructuresLists));

    singlyLinkedList->beginning  = NULL;
    singlyLinkedList->end        = NULL;
    singlyLinkedList->size       = 0;
    
    singlyLinkedList->push_back  = singlyLinkedList_push_back_impl;
    singlyLinkedList->push_front = singlyLinkedList_push_front_impl;
    singlyLinkedList->pop_back   = singlyLinkedList_pop_back_impl;
    singlyLinkedList->pop_front  = singlyLinkedList_pop_front_impl;
    singlyLinkedList->reverse    = singlyLinkedList_reverse_impl;
    singlyLinkedList->clear      = singlyLinkedList_clear_impl;

    singlyLinkedList->empty      = singlyLinkedList_empty_impl;
    singlyLinkedList->print      = singlyLinkedList_print_list_impl;
    singlyLinkedList->length     = singlyLinkedList_length_impl;
    singlyLinkedList->front      = singlyLinkedList_count_impl;
    singlyLinkedList->back       = singlyLinkedList_back_impl;
    singlyLinkedList->count      = singlyLinkedList_count_impl;

    return singlyLinkedList;
};

static Node *new_node(Date *date) {
    Node *new = (Node*)malloc(sizeof(Node));

    if(!new) {
        return NULL;
    }

    new->date = date;
    new->next = NULL;

    return new;
};

static Status singlyLinkedList_push_front_impl(void *list, Date *date) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *new = new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(singlyLinkedList->empty(singlyLinkedList) == EMPTY_LIST) {
        singlyLinkedList->beginning = new;
        singlyLinkedList->end       = new;
        new->next                   = NULL;
    }
    else {
        new->next                   = singlyLinkedList->beginning;
        singlyLinkedList->beginning = new;
    }
    singlyLinkedList->size++;

    return SUCCESS;
};

static Status singlyLinkedList_push_back_impl(void *list, Date *date) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *new = new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(singlyLinkedList->empty(singlyLinkedList) == EMPTY_LIST) {
        singlyLinkedList->beginning = new;
        singlyLinkedList->end       = new;
        new->next                   = NULL;
    } 
    else {       
        singlyLinkedList->end->next = new;
        singlyLinkedList->end       = new;
    }
    singlyLinkedList->size++;

    return SUCCESS;
};

static Node *singlyLinkedList_pop_front_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *aux;

    if(singlyLinkedList->beginning == NULL) {
        return NULL;
    }

    if(singlyLinkedList->beginning == singlyLinkedList->end) {
        aux                         = singlyLinkedList->beginning;
        singlyLinkedList->beginning = singlyLinkedList->end = NULL;
    }
    else {
        aux                         = singlyLinkedList->beginning;
        singlyLinkedList->beginning = singlyLinkedList->beginning->next;
    }
    singlyLinkedList->size--;

    return aux;

};

static Node *singlyLinkedList_pop_back_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *aux;

    if(singlyLinkedList->beginning == NULL) {
        return NULL;
    }

    if(singlyLinkedList->beginning == singlyLinkedList->end) {
        aux                         = singlyLinkedList->beginning;
        singlyLinkedList->beginning = singlyLinkedList->end = NULL;
    }
    else {
        aux = singlyLinkedList->beginning;

        while(aux->next) {
            aux = aux->next;
        }

        Node *remove    = singlyLinkedList->end;
        singlyLinkedList->end = aux;
        aux                   = remove;
    } 
    singlyLinkedList->size--;

    return aux;
};

static Status singlyLinkedList_reverse_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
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

    return SUCCESS;
};

static Status singlyLinkedList_clear_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *aux = singlyLinkedList->beginning;
    Node *remove = NULL;

    while(aux) {
        remove = singlyLinkedList->pop_front(singlyLinkedList);
        remove->date->typeInfo->destroy(remove);
        free(remove);
    }
    free(singlyLinkedList);

    return SUCCESS;
};

/*static void singlyLinkedList_print_list_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *aux = singlyLinkedList->beginning;

    printf("[");
    do {
        aux->date->typeInfo->print(aux->date);
        aux = aux->next;
        printf("->");
    }while(aux);
    printf("]");
};*/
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
    List l = singlyLinkedList();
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
                push_back(&singlyLinkedList, date, 1);
                break;
            case 2:
                printf("Digite um date: ");
                scanf("%d", &date);
                scl_push_back_impl(&singlyLinkedList, date, 2);
                break;
            case 3:
                r = scl_pop_back_impl(&singlyLinkedList);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 4:
                r = pop_back(&singlyLinkedList);
                if(r != NULL) {
                    printf("Removeu: [%d]\n", r -> date);
                    free(r);
                }
                break;
            case 5:
                print(&singlyLinkedList);
                break;
            case 6:
                tam = size(&singlyLinkedList);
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