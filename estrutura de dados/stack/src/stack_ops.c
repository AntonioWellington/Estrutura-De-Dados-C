#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "types.h"

Stack stack() {
    Stack stack;

    stack.Top    = NULL;
    stack.size   = 0;

    stack.push   = stack_push;
    stack.pop    = stack_pop;
    stack.empty  = stack_empty;
    stack.lenght = stack_size;
    stack.top    = stack_top;
    stack.print  = print_stack;
    
    return stack;
};

Status stack_push(Stack *stack, Date *date) {
    Node *new = (Node*) malloc(sizeof(Node));

    if(!new) {
        return MEMORY_ALLOCATION_ERROR;
    }

    new->date = date;
    new->next = NULL;

    if(stack->top == NULL) {
        stack->Top = new;
    }
    else {
        new->next  = stack->Top;
        stack->Top = new;
    }

    stack->size++;

    return SUCCESS;
};

Node *stack_pop(Stack *stack) {
    if(stack->empty(stack) == EMPTY_STACK) {
        return NULL;
    }
    
    Node *aux  = stack->Top;
    
    stack->Top = stack->Top->next;
    stack->size--;

    return aux;
};

Status stack_clear(Stack *stack) {
    while(stack->top != NULL) {
        free(stack->pop(stack));
    }
    return SUCCESS;
};

Status swap(Stack *stackA, Stack *stackB) {
    Node *aux = stackA->Top;

    if(stackA->empty(stackA) == EMPTY_STACK || stackB->empty(stackB) == EMPTY_STACK) {
        return EMPTY_QUEUE;
    }

    stackA->Top = stackB->Top;
    stackB->Top = aux;

    return SUCCESS;
};

/*void menu() {
    Stack s = stack();
    Node *remover;
    int date, opcao, tam; 


    do {
        printf("\n--- MENU PILHA ---\n");
        printf("1 - Empilhar\n");
        printf("2 - Exibir stack\n");
        printf("3 - Desempilhar\n");
        printf("4 - Tamanho\n");
        printf("5 - Clear\n");
        printf("0 - Sair\n");
        printf("Opçao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                printf("Digite um valor: ");
                scanf("%d", &date);
                stack_push(&stack, date);
                break;
            }
            case 2: {
                print(&stack);
                break;
            }
            case 3: {
                remover = pop(&stack);
                if(remover != NULL) {
                    printf("Removeu: %d\n", remover -> date);
                    free(remover);
                }
                break;
            }
            case 4: {
                tam = size(&stack);
                if(tam != -1) {
                    printf("Pilha: %d\n", tam);
                }
                else {
                    printf("Vazia.\n");
                }
                break;
            }
            case 5: {
                stack_clear(&stack);
                break;
            }
            case 0:
                break;        
            default: {
                printf("Opção inválida.\n");
                break;
            }

        }

    } while(opcao != 0);
}

int main() {
    menu();
    
    return 0;
};
*/