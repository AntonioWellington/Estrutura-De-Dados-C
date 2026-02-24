#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "types.h"

Status destroy_node(Node *node) {
    node->date->typeInfo->destroy(node->date);
    free(node);

    return SUCCESS;
};

Status stack_empty(Stack *stack) {
    if(!stack->top) {
        return EMPTY_STACK;
    }
    return NON_EMPTY_STACK;
};

Status print_stack(Stack *stack) {
    if(stack->empty(stack) == EMPTY_STACK) {
        return EMPTY_STACK;
    }
    
    Node *aux = stack->top;
    printf("\n");
    while(aux) {
        print(aux);
        printf(" ^\n");
        printf(" |\n");
        aux = aux->next;
    }
    printf("[NULL]\n");

    return SUCCESS;
};

Node *stack_top(Stack *stack) {
    return stack->Top;
};

Status print(Node *node) {
    if(node) {
        node->date->typeInfo->print(node->date);
    }

    return SUCCESS;
};

int stack_size(Stack *stack) {
    return stack->size;
};
