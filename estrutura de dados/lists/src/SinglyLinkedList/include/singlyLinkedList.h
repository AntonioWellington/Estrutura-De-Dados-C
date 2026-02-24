#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"

typedef struct Node Node;

const DataStructuresLists *singlyLinkedList(void);
Status singlyLinkedList_empty_impl(void *list);
size_t singlyLinkedList_length_impl(void *list);
Node  *singlyLinkedList_front_impl(void *list);
Node  *singlyLinkedList_back_impl(void *list);
void   singlyLinkedList_print_list_impl(void *list);
int    singlyLinkedList_count_impl(void *list, Date *date);

#endif