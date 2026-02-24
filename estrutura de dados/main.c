#include <stdlib.h>
#include "lists/include/genericFunctions_Lists.h"
#include "lists/src/DoublyLinkedList/include/doubleLinkedList.h"

int main(){
    DataStructuresLists *l = doublyLinkedList();
    int x= 0;
    l->push_front(&l, int_t(&x));
    l->print(&l);
    return 0;
};