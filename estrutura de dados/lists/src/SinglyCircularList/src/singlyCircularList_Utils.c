#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "singlyCircularList.h"

Status scl_empty_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    if(!scl_list->beginning) {
        return EMPTY_LIST;
    }
    return NON_EMPTY_LISTA;
};

size_t scl_size_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    return scl_list->size;
};

Node *scl_front_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    if(scl_list->beginning) {
        return scl_list->beginning;
    }
    return NULL;
};

Node *scl_back_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    if(scl_list->end) {
        return scl_list->end; 
    }
    return NULL;
};

void scl_print_list_impl(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    Node *aux = scl_list->beginning;

    while(aux) {
        printf("[");
        aux->date->typeInfo->print(aux->date);
        printf("|*] ");
        aux = aux->next;
        printf("->");
    }
};

void reverser_print(void *list) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    Node *aux = scl_list->beginning;
    if(!aux->next) {
        printf("[");
        aux->date->typeInfo->print(aux->date);
        printf("|*] ");
        printf("<-");

        return;
    }
    else {
        reverser_print(aux->next);
    }
};

int scl_count_impl(void *list, Date *date) {
    DataStructuresLists *scl_list = (DataStructuresLists *)list;
    int count = 0;
    Node *aux = scl_list->beginning;

    while(aux) {
        if(aux->date->typeInfo->compare(date, aux->date) == EQUAL) {
            count += 1;
            aux    = aux->next;
        }
    }
    date->typeInfo->destroy(date);

    return count;
};
