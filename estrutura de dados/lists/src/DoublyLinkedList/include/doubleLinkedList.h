#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"

DataStructuresLists *doublyLinkedList(void);
Status doublyLinkedList_empty_impl(void *list);
size_t doublyLinkedList_length_impl(void *list);
Node  *doublyLinkedList_front_impl(void *list);
Node  *doublyLinkedList_back_impl(void *list);
void   doublyLinkedList_print_list_impl(void *list);
int    doublyLinkedList_count_impl(void *list, Date *date);

void menu();

#endif