#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "types.h"

Queue queue() {
    Queue queue;

    queue.beginning = NULL;
    queue.end       = NULL;
    queue.tam       = 0;

    queue.push      = queue_push;
    queue.pop       = queue_pop;
    queue.clear     = queue_clear;
    queue.empty     = queue_empty;
    queue.front     = queue_front;
    queue.back      = queue_back;
    queue.size      = queue_size;
    queue.print     = print_queue_doubly;

    return queue;
};

Node *new_node(Date *date) {
    Node *new = (Node*) malloc(sizeof(Node));

    if(!new) {
        return NULL;
    }

    new->date = date;
    new->next = new->previous = NULL;

    return new;
};

Status queue_push(Queue *queue, Date *date) {
    Node *new = new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(!queue->beginning) {
        queue->beginning = queue->end = new;
    }
    else {
        queue->end->next = new;
        queue->end       = new;
    }
    queue->tam++;

    return SUCCESS;
};

Node *queue_pop(Queue *queue) {
    if(queue->empty(queue) == EMPTY_QUEUE) {
        return NULL;
    }
    
    Node *aux = queue->beginning;

    if(queue->beginning == queue->end) {
        aux              = queue->beginning;
        queue->beginning = queue->end = NULL;
    }

    queue->beginning = queue->beginning->next;
    queue->tam--;

    return aux;
};

Status queue_clear(Queue *queue) {
    Node *aux = queue->beginning;

    if(queue->empty(queue) == EMPTY_QUEUE) {
        return EMPTY_QUEUE;
    }

    while(aux) {
        aux = queue->pop(queue);
        destroy_node(aux);
    }

    return SUCCESS;
};
