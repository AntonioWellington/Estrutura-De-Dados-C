#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "types.h"

const Queue   queue();
static Status push(Queue *queue, Date *date);
static Status clear(Queue *queue);
static Node  *node(Date *date);
static Node  *pop(Queue *queue);

static Status print_queue_singly(Queue *queue);
static Status print_queue_doubly(Queue *queue);
static Status empty(Queue *queue);
static Status destroy_node(Node *node);
static Node  *front(Queue *queue);
static Node  *back(Queue *queue);
static void   print(Node *date);
static int    length(Queue *queue);

const Queue queue() {
    Queue queue;

    queue.beginning = NULL;
    queue.end       = NULL;
    queue.size      = 0;

    queue.push      = push;
    queue.pop       = pop;
    queue.clear     = clear;
    queue.empty     = empty;
    queue.front     = front;
    queue.back      = back;
    queue.length    = length;
    queue.print     = print_queue_doubly;

    return queue;
};

static Node *new_node(Date *date) {
    Node *new = (Node*) malloc(sizeof(Node));

    if(!new) {
        return NULL;
    }

    new->date = date;
    new->next = new->previous = NULL;

    return new;
};

static Status push(Queue *queue, Date *date) {
    Node *new = new_node(date);

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    if(!queue->beginning) {
        queue->beginning = queue->end = new;
    }
    else {
        new->previous    = queue->end;
        queue->end->next = new;
        queue->end       = new;
    }
    queue->tam++;

    return SUCCESS;
};

static Node *pop(Queue *queue) {
    if(queue->empty(queue) == EMPTY_QUEUE) {
        return NULL;
    }
    
    Node *aux = queue->beginning;

    if(queue->beginning == queue->end) {
        aux              = queue->beginning;
        queue->beginning = queue->end = NULL;
    }

    queue->beginning           = queue->beginning->next;
    queue->beginning->previous = NULL;
    queue->tam--;

    return aux;
};

static Status clear(Queue *queue) {
    Node *aux = queue->beginning;

    if(queue->empty(queue) == EMPTY_QUEUE) {
        return EMPTY_QUEUE;
    }

    while(!aux) {
        aux = queue->pop(queue);
        destroy_node(aux);
    }

    return SUCCESS;
};

/*void structs() {

};

void types_dates_menu() {
};*/

/*void menu() {

    int opcao, tam;
    int date;
    Node *removido, *end, *beginning;
    Queue fila = queue();

    do {
        printf("\n--- MENU FILA ---\n");
        printf("1 - Enfileirar\n");
        printf("2 - Exibir\n");
        printf("3 - Desenfileirar\n");
        printf("4 - Tamanho\n");
        printf("5 - Inicio\n");
        printf("6 - Final\n");
        printf("7 - Destruir fila\n");
        printf("0 - Sair\n");
        printf("Opçao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                printf("Digite um valor: ");
                scanf("%d", &date);
                Date *d = int_t(&date);
                fila.queue_push(&fila, d);
                break;
            case 2:
                fila.print(&fila);
                break; 
            case 3:
                removido = fila.queue_pop(&fila);
                if(removido != NULL) {
                    removido -> date -> typeInfo -> print(removido -> date -> date);
                    removido -> date -> typeInfo -> destroy(removido -> date);
                    free(removido);
                }
                break; 
            case 4:
                tam = fila.queue_size(&fila);
                if(tam == -1) {
                    printf("Fila vazia.\n");
                }
                else {
                    printf("Fila: %d\n", tam);
                }
                break; 
            case 5:
                beginning = fila.queue_front(&fila);
                if(beginning != NULL) {
                    printf("Fila inicio: ");
                    beginning -> date -> typeInfo -> print(beginning -> date -> date);
                }
                break;
            case 6:
                end = fila.back(&fila);
                if(end != NULL) {
                    printf("Fila final: ");
                    end -> date -> typeInfo -> print(end -> date -> date);
                    printf("\n ");
                }
                break;
            case 7:
                fila.queue_clear(&fila);
                break;
            case 0:
                break;
            default:
                printf("Opção inválida.\n");
                break;
        }
    } while(opcao != 0);
    
};

int main() {
    menu();   

    return 0;
}*/
