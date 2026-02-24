#ifndef QUEUE_H
#define QUEUE_H
#include "types.h"

typedef struct Node {
    Date  *date;
    struct Node *next;
    struct Node *previous;   
} Node;

typedef struct Queue { 
    Node *beginning;
    Node *end;
    int   size;

    Status (*push)(struct Queue*, Date*);
    Status (*clear)(struct Queue*);
    Node  *(*pop)(struct Queue*);

    Status (*empty)(struct Queue*);
    Status (*print)(struct Queue*);
    Node  *(*front)(struct Queue*);
    Node  *(*back)(struct Queue*);
    int    (*length)(struct Queue*);
} Queue;

/* ===== OPS ===== */
Queue  queue();
static Status push(Queue *queue, Date *date);
static Status clear(Queue *queue);
static Node  *node(Date *date);
static Node  *pop(Queue *queue);

/* ===== Utils ===== */
static Status print_queue_singly(Queue *queue);
static Status print_queue_doubly(Queue *queue);
static Status empty(Queue *queue);
static Status destroy_node(Node *node);
static Node  *front(Queue *queue);
static Node  *back(Queue *queue);
static void   print(Node *date);
static int    length(Queue *queue);

void menu();

#endif