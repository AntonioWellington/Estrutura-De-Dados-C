#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "doublyCircularList.h"

static Status dcl_push_back_impl(void *list, Date *date);
static Status dcl_push_front_impl(void *list, Date *date);
//static Status dcl_insert_impl(void *list, Date *date, int posicao);
static Status dcl_reverse_impl(void *list); // Inverte os ponteiros o inicio = fim e o fim = inicio...
static Status dcl_clear_impl(void *list);
static Node  *dcl_pop_back_impl(void *list);
static Node  *dcl_pop_front_impl(void *list);
static Node  *dcl_new_node_impl(Date *date);

typedef struct Node {
    Date  *date;
    struct Node *next;
    struct Node *previous;
} Node;

const DataStructuresLists *dcl_list(void) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)malloc(sizeof(DataStructuresLists));

    dcl_list->beginning  = NULL;
    dcl_list->end        = NULL;
    dcl_list->size       = 0;

    dcl_list->push_front = dcl_push_front_impl;
    dcl_list->pop_front  = dcl_pop_front_impl;
    dcl_list->push_back  = dcl_push_back_impl;
    dcl_list->pop_back   = dcl_pop_back_impl;
    dcl_list->reverse    = dcl_reverse_impl;

    dcl_list->length     = dcl_length_impl;
    dcl_list->empty      = dcl_empty_impl;
    dcl_list->print      = dcl_print_list_impl;
    dcl_list->count      = dcl_count_impl;
    dcl_list->front      = dcl_front_impl;
    dcl_list->back       = dcl_back_impl;

    return dcl_list;
};

static Node *dcl_new_node_impl(Date *date) {
    Node *new = (Node*)malloc(sizeof(Node));

    if(!new) {
        return NULL;
    }

    new->date = date;
    new->next = new->previous = NULL;

    return new;
};

static Status dcl_push_front_impl(void *list, Date *date) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    Node *new = dcl_new_node_impl(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(dcl_list->empty(dcl_list) == EMPTY_LIST) {
        dcl_list->beginning = new;
        dcl_list->end       = new;
        new->next           = new;
        new->previous       = new;
    }
    else {
        new->next           = dcl_list->beginning;
        new->previous       = dcl_list->end;
        dcl_list->end->next = new;
        dcl_list->beginning = new;
    }
    dcl_list->size++;

    return SUCCESS;
};

static Status dcl_push_back_impl(void *list, Date *date) {
    DataStructuresLists *dcl_list = (DataStructuresLists*)list;
    Node *new = dcl_new_node_impl(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(dcl_list->empty(dcl_list) == EMPTY_LIST) {
        dcl_list->beginning = new;
        dcl_list->end       = new;
        new->next           = new;
        new->previous       = new;
    } 
    else {       
        new->next                     = dcl_list->beginning;
        new->previous                 = dcl_list->end;
        dcl_list->beginning->previous = new;
        dcl_list->end->next           = new;
        dcl_list->end                 = new;
    }
    dcl_list->size++;

    return SUCCESS;
};

//static Status dcl_insert_impl(void *list, Date *date, int posicao){};

static Node *dcl_pop_front_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists*)list;
    Node *aux;

    if(dcl_list->beginning == NULL) {
        return NULL;
    }

    if(dcl_list->beginning == dcl_list->end) {
        aux                 = dcl_list->beginning;
        dcl_list->beginning = dcl_list->end = NULL;
    }
    else {
        aux                           = dcl_list->beginning;
        dcl_list->beginning           = dcl_list->beginning->next;
        dcl_list->beginning->previous = dcl_list->end;
        dcl_list->end->next           = dcl_list->beginning;
    }
    dcl_list->size--;

    return aux;

};

static Node *dcl_pop_back_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists*)list;
    Node *aux;

    if(dcl_list->beginning == NULL) {
        return NULL;
    }

    if(dcl_list->beginning == dcl_list->end) {
        aux                 = dcl_list->beginning;
        dcl_list->beginning = dcl_list->end = NULL;
    }
    else {
        aux                 = dcl_list->end;
        dcl_list->end       = aux->previous;
        dcl_list->end->next = dcl_list->beginning;
    } 
    dcl_list->size--;

    return aux;
};

static Status dcl_reverse_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    dcl_list->beginning->previous = NULL;
    dcl_list->end->next           = NULL;
    Node *temp                    = NULL;
    Node *aux                     = dcl_list->beginning;

    while(aux) {
        temp          = aux->next;
        aux->next     = aux->previous;
        aux->previous = temp;
        aux           = temp;
    }

    temp                          = dcl_list->beginning;
    dcl_list->beginning           = dcl_list->end;
    dcl_list->end                 = temp;
    dcl_list->beginning->previous = dcl_list->end;
    dcl_list->end->next           = dcl_list->beginning;
    return SUCCESS;
};

static Status dcl_clear_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    while(dcl_list->length(dcl_list) != 0) {
        dcl_list->pop_back(dcl_list);
        dcl_list->pop_front(dcl_list);
    };
    free(dcl_list);

    return SUCCESS;
};
/*int contar_digitos(int digito) {
    int d = 0;
    int num = digito;
    do {
        d ++;
        num /= 10;
    } while(num != 0);

    return d;
};
*/
void menu() {
    DataStructuresLists *l = dcl_list();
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
                if(l->push_back(&l, int_t(&date)) == MEMORY_ALLOCATION_ERROR) {
                    printf("legal");
                }
                break;
            case 2:
                printf("Digite um date: ");
                scanf("%d", &date);
                l->push_back(&l, int_t(&date));
                break;
            case 3:
                r = l->pop_back(&l);
                if(r != NULL) {
                    r->date->typeInfo->print(r->date);
                    r->date->typeInfo->destroy(r->date);
                    free(r);
                }
                break;
            case 4:
                r = l->pop_back(&l);
                if(r != NULL) {
                    r->date->typeInfo->print(r->date);
                    r->date->typeInfo->destroy(r->date);
                    free(r);
                }
                dcl_clear_impl(&l);
                break;
            case 5:
                l->print(&l);
                break;
            case 6:
                tam = l->length(&l);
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