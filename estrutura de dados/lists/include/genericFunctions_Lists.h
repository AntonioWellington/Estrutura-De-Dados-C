#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"

typedef struct Node Node;

typedef struct DataStructuresLists {
    int   size;
    Node *beginning;
    Node *end;

    Status (*push_back)(void *list, Date *date);
    Status (*push_front)(void *list, Date *date);
    Status (*insert)(void *list, Date *date, int posicao);
    Status (*clear)(void *list);
    Status (*reverse)(void *list);
    //Status (*sort)(void *list);
    //Status (*extend)(void *list);
    //Status (*copy)(void *list);
    Node  *(*pop_back)(void *list);
    Node  *(*pop_front)(void *list);

    Status (*empty)(void *list);
    Status (*print)(void *list);
    size_t (*length)(void *list);
    Node  *(*front)(void *lsit);
    Node  *(*back)(void *list);
    int    (*count)(void *list, Date *date);

} DataStructuresLists;

#endif