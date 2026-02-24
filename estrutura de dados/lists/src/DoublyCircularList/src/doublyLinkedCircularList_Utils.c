#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "doublyCircularList.h"

Status dcl_empty_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    if(!dcl_list->beginning) {
        return EMPTY_LIST;
    }
    return NON_EMPTY_LISTA;
};

size_t dcl_length_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    return dcl_list->size;
};

Node *dcl_front_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    if(dcl_list->beginning) {
        return dcl_list->beginning;
    }
    return NULL;
};

Node *dcl_back_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    if(dcl_list->end) {
        return dcl_list->end; 
    }
    return NULL;
};

void dcl_print_list_impl(void *list) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    Node *aux = dcl_list->beginning;

    while(aux) {
        printf("[");
        aux->date->typeInfo->print(aux->date);
        printf("|*] ");
        aux = aux->next;
        printf("<-> ");
    }
};

int dcl_count_impl(void *list, Date *date) {
    DataStructuresLists *dcl_list = (DataStructuresLists *)list;
    int count = 0;
    Node *aux = dcl_list->beginning;

    while(aux) {
        if(aux->date->typeInfo->compare(date, aux->date) == EQUAL) {
            count += 1;
            aux    = aux->next;
        }
    }
    date->typeInfo->destroy(date);

    return count;
};