#include <stdio.h>
#include <stdlib.h>
#include "list.h"
#include "types.h"


typedef struct Node {
    Date  *date;
    Node *next;
    Node *previous;
} Node;

typedef struct Node {
    Date  *date;
    Node *next;
} NodeSinply;

/*========================= SinglyCircularList =============================*/
static DataStructuresLists *singlyCircularList = (DataStructuresLists *)list;

int singlyCircularList_count(void *list, Date *date) {
    DataStructuresLists *singlyCircularList = (DataStructuresLists *)list;
    int count = 0;
    Node *aux = singlyCircularList->beginning;

    while(aux) {
        if(aux->date->typeInfo->compare(date, aux->date) == EQUAL) {
            count += 1;
            aux    = aux->next;
        }
    }
    date->typeInfo->destroy(date);

    return count;
};

size_t scl_size(void *list) {
    return singlyCircularList->size;
};

Node *singlyCircularList_front(void *list) {
    if(singlyCircularList->begninnig) {
        return singlyCircularList->begninnig;
    }
    return NULL;
};

Node *singlyCircularList_back(void *list) {
    if(singlyCircularList->end) {
        return singlyCircularList->end; 
    }
    return NULL;
};

Status print(Node *node) {
    if(node) {
        node->date->typeInfo->print(node->date);
        return SUCCESS;
    }
    return EMPTY_LIST;
}

Status singlyCircularList_empty(void *list) {
    if(!singlyCircularList->beginning) {
        return EMPTY_LIST;
    }
    return NON_EMPTY_LISTA;
};

Status print_singly(List *list) {
    Node *aux;

    if(list_empty(list) == EMPTY_LIST) {
        return EMPTY_LIST;
    }

    aux = list->beginning;
    while(aux) {
        printf("[");
        print(aux);
        printf("] -> ");
        aux = aux->next;
    }
    printf("[NULL]\n");

    return SUCCESS;
};

Status print_doubly(List *list) {
    Node *aux;

    if(list_empty(list) == EMPTY_LIST) {
        return EMPTY_LIST;
    }

    aux = list->beginning;
    printf("[NULL]");
    while(aux) {
        printf("[");
        print(aux);
        printf("] <=> ");
        aux = aux->next;
    }
    printf("[NULL]\n");

    return SUCCESS;
};

Status print_doubly_circular(List *list) {
    Node *aux;
    int quant = 0;

    if(list_empty(list) == EMPTY_LIST) {
        return EMPTY_LIST;
    }

    aux = list->beginning;
    printf("\n <=> ");
    do {
        printf("[");
        print(aux);
        printf("] <=> ");
        aux = aux->next;
    } while (aux != list->beginning);

    aux = list->beginning;
    printf("\n");
    printf("|");
    do {
        quant += 8;
        for(int i = 0; i < quant; i++) {
            printf("_");
        }
        aux = aux->next;
        quant = 0;
    } while (aux != list->beginning);
    
    printf("|\n");

    return SUCCESS;
};

Status print_singly_circular(List *list) {
    Node *aux;
    int   quant = 0;

    if(list_empty(list) == EMPTY_LIST) {
        return EMPTY_LIST;
    }

    aux = list->beginning;
    printf("\n -> ");
    do {
        printf("[");
        print(aux);
        printf("] -> ");
        aux = aux->next;
    } while (aux != list->beginning);

    aux = list->beginning;
    printf("\n");
    printf("|");
    do {

        quant += 7;
        for(int i = 0; i < quant; i++) {
            printf("_");
        }
        aux = aux->next;
        quant = 0;
    } while (aux != list->beginning);
    
    printf("|\n");

    return SUCCESS;
};


int list_size(List *list) {
    return list->size;
};

Node *front(List *list) {
    return list->beginning;
};

Node *back(List *list) {
    return list->end;
};

Status print(Node *node) {
    if(node) {
        node->date->typeInfo->print(node->date);
        return SUCCESS;
    }
    return EMPTY_LIST;
}

Status list_empty(List *list) {
    if(!list->beginning) {
        return EMPTY_LIST;
    }
    return NON_EMPTY_LISTA;
};

Status destroy_node(Node *node) {
    if(node) {
        node->date->typeInfo->destroy(node->date);
        free(node);

        return SUCCESS;
    }
    return SUCCESS;
};