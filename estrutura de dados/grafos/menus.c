#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "../types/types.h"

void menu() {

    int opcao, valor, tam;
    Node *removido;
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
            case 1: {
                printf("Digite um valor: ");
                scanf("%d", &valor);
                fila.queue_push(fila, int_t(&valor));
                break;
            }
            case 2: {
                print_queue(&queue);
                break; 
            }
            case 3: {
                removido = fila.pop(queue);
                if(removido != NULL) {
                    removido -> date -> typeInfo -> print(removido -> date -> date);
                    removido -> date -> typeInfo -> destroy(removido -> date);
                    free(removido);
                }
                break; 
            } 
            case 4: {
                tam = fila.size(queue);
                if(tam == -1) {
                    printf("Fila vazia.\n");
                }
                else {
                    printf("Fila: %d\n", tam);
                }
                break; 
            }
            case 5: {
                Node *beginning = fila.front(queue);
                if(beginning != NULL) {
                    printf("Fila inicio: ");
                    beginning -> date -> typeInfo -> print(beginning -> date -> date);
                }
                break;
            }
            case 6: {
                Node *end = fila.back(queue);
                if(end != NULL) {
                    printf("Fila beginning: ");
                    end -> date -> typeInfo -> print(end -> date -> date);
                    printf("\n ");
                }
                break;
            }
            case 7: {
                fila.clear(queue);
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
    
};
