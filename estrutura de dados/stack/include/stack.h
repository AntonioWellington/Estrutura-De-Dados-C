#ifndef PILHAS_H
#define PILHAS_H
#include "types.h"

typedef struct Stack Stack;

typedef struct Node {
    Date  *date;
    struct Node *next;
    struct Node *previous;
} Node;

typedef struct Stack {
    Node *Top;
    int   size;

    Status (*push)(Stack *stack, Date *date);
    Node  *(*pop)(Stack *stack);

    Status (*print)(Stack *stack);
    Status (*empty)(Stack *stack);
    Status (*clear)(Stack *stack);
    Node  *(*top)(Stack *stack);
    int    (*lenght)(Stack *stack);

}Stack;

void menu();

/*============ OPS ==============*/ 
Stack  stack();
Status stack_push(Stack *stack, Date *date);
Status swap(Stack *stackA, Stack *stackB);
Node  *stack_pop(Stack *stack);

/*============ UTILS ==============*/ 
Status print_stack(Stack *stack);
Status print(Node *node);
Status stack_empty(Stack *stack);
Status stack_clear(Stack *stack);
Status destroy_node(Node *node);
Node  *stack_top(Stack *stack);
int    stack_size(Stack *stack);

#endif