#ifndef LIST_H
#define LIST_H

#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"

typedef struct Node Node;

const DataStructuresLists *scl_list(void);
Status scl_empty_impl(void *list);
size_t scl_size_impl(void *list);
Node  *scl_front_impl(void *list);
Node  *scl_back_impl(void *list);
int    scl_count_impl(void *list, Date *date);

void menu();

#endif