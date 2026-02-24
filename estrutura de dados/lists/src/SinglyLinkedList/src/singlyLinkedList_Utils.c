#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "singlyLinkedList.h"

Status singlyLinkedList_empty_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    if(!singlyLinkedList->beginning) {
        return EMPTY_LIST;
    }
    return NON_EMPTY_LISTA;
};

size_t singlyLinkedList_length_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    return singlyLinkedList->size;
};

Node *singlyLinkedList_front_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    if(singlyLinkedList->beginning) {
        return singlyLinkedList->beginning;
    }
    return NULL;
};

Node *singlyLinkedList_back_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    if(singlyLinkedList->end) {
        return singlyLinkedList->end; 
    }
    return NULL;
};

void singlyLinkedList_print_list_impl(void *list) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    Node *aux = singlyLinkedList->beginning;

    printf("[");
    do {
        aux->date->typeInfo->print(aux->date);
        aux = aux->next;
        printf("->");
    }while(aux);
    printf("]");
};

int singlyLinkedList_count_impl(void *list, Date *date) {
    DataStructuresLists *singlyLinkedList = (DataStructuresLists *)list;
    int count = 0;
    Node *aux = singlyLinkedList->beginning;

    while(aux) {
        if(aux->date->typeInfo->compare(date, aux->date) == EQUAL) {
            count += 1;
            aux    = aux->next;
        }
    }
    date->typeInfo->destroy(date);

    return count;
};