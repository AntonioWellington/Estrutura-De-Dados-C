#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"
#include "doubleLinkedList.h"

Status doublyLinkedList_empty_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    if(!doublyLinkedList->beginning) {
        return EMPTY_LIST;
    }
    return NON_EMPTY_LISTA;
};

size_t doublyLinkedList_length_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    return doublyLinkedList->size;
};

Node *doublyLinkedList_front_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    if(doublyLinkedList->beginning) {
        return doublyLinkedList->beginning;
    }
    return NULL;
};

Node *doublyLinkedList_back_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    if(doublyLinkedList->end) {
        return doublyLinkedList->end; 
    }
    return NULL;
};

void doublyLinkedList_print_list_impl(void *list) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    Node *aux = doublyLinkedList->beginning;

    while(aux) {
        printf("[");
        aux->date->typeInfo->print(aux->date);
        printf("|*] ");
        aux = aux->next;
        printf("<-> ");
    }
};

int doublyLinkedList_count_impl(void *list, Date *date) {
    DataStructuresLists *doublyLinkedList = (DataStructuresLists *)list;
    int count = 0;
    Node *aux = doublyLinkedList->beginning;

    while(aux) {
        if(aux->date->typeInfo->compare(date, aux->date) == EQUAL) {
            count += 1;
            aux    = aux->next;
        }
    }
    date->typeInfo->destroy(date);

    return count;
};
