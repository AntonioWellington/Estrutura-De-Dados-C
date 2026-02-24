#ifndef LIST_H
#define LIST_H
#include <stddef.h>
#include "types.h"
#include "genericFunctions_Lists.h"

const DataStructuresLists *dcl_list(void);
Status dcl_empty_impl(void *list);
size_t dcl_length_impl(void *list);
Node  *dcl_front_impl(void *list);
Node  *dcl_back_impl(void *list);
void   dcl_print_list_impl(void *list);
int    dcl_count_impl(void *list, Date *date);

void menu();

#endif