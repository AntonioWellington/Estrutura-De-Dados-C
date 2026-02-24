#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "types.h"

static Node *front(Queue *queue) {
    return queue->beginning;
};

static Node *back(Queue *queue) {
    return queue->end;
};

static Status destroy_node(Node *node) {
    node->date->typeInfo->destroy(node->date);
    free(node);

    return SUCCESS;
};

// gcc doubly_linked_queue_ops.c doubly_linked_queue_utils.c types.c -o fila
static Status empty(Queue *queue) {
    if(!queue->beginning) {
        return EMPTY_QUEUE;
    }
    return NON_EMPTY_QUEUE;
};

Status print_queue_doubly(Queue *queue) {
    if(!queue->beginning) {
        return EMPTY_QUEUE;
    }

    Node *aux = queue->beginning;

    printf("[NULL] ");
    while(aux) {
        printf(" <=> [");
        print(aux);
        printf("] <=> ");
        aux = aux->next;
    }
    printf("[NULL].\n");
    
    return SUCCESS;
};

Status print_queue_singly(Queue *queue) {
    if(queue_empty(queue) == EMPTY_QUEUE) {
        return EMPTY_QUEUE;
    }

    Node *aux = queue->beginning;

    printf("[NULL] ");
    while(aux) {
        printf("[");
        print(aux);
        printf("] <- ");
        aux = aux->next;
    }
    printf("[NULL]\n");
    
    return SUCCESS;
};

static void print(Node *node) {
    if(node) {
        node->date->typeInfo->print(node->date);
    }
};

static int length(Queue *queue) {
    return queue->size;
};