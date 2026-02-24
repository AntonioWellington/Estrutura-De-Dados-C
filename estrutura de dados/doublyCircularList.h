#ifndef LIST_H
#define LIST_H
#include "types.h"
#include "genericFunctions_Lists.h"

typedef struct Node Node;
typedef Node Node;

DataStructuresLists *dcl_list();
static Node *dcl_new_node_impl(Date *date);
static Status dcl_push_back_impl(void *list, Date *date);
static Status dcl_push_front_impl(void *list, Date *date);
//static Status dcl_insert_impl(void *list, Date *date, int posicao);
static Status dcl_reverse_impl(void *list); // Inverte os ponteiros o inicio = fim e o fim = inicio...
static Status dcl_clear_impl(void *list);
static Node  *dcl_pop_back_impl(void *list);
static Node  *dcl_pop_front_impl(void *list);

void menu();

#endif