#ifndef VECTOR_H
#define VECTOR_H
#include "types.h"

typedef struct Vector {//                                       
    Date **vector; // Vetor de ponteiros para tipo Date
    int    size; // Tamanho alocado ex.: [1, 2, 3, , ] -> tam = 5
    int    number_of_elements; // Tamanho lógico ex.: [1, 2, 3, , ] -> tam_lógico = 3

    Status (*initialize_array)(Vector*);
    Status (*reverse)(Vector*);
    Status (*push_back)(Vector*, Date*);
    Status (*push_front)(Vector*, Date*);
    Status (*insert)(Vector*, Date*, int);
    Date  *(*pop_back)(Vector*v);
    Date  *(*pop_front)(Vector*v);
    Date  *(*pop)(Vector*, int); 
    void   (*clear)(Vector*);

    Status (*print_vector)(Vector*);
    Status (*empty)(Vector*);
    Date  *(*search)(Vector*, Date*);
    int    (*count)(Vector*, Date*);
    int    (*length)(Vector*);
} Vector;

/*============ OPS ==============*/ 
Status initialize_array(Vector *v);
Status refactor(Vector *v);          //Chama a função extend e reduce para decidir se cresce ou diminui o vetor
static Status reverse(Vector *v); //                     ^     ^
static Status push_back(Vector *v, Date *date);  //      |     |
static Status push_front(Vector *v, Date *date); //      |     |
static Status insert(Vector *v, Date *date, int index);//|     |
Status extend_vector(Vector *v); // < -------------------|     |
Status reduce_vector(Vector *v); // < -------------------------|
static Date  *pop_back(Vector *v);
static Date  *pop_front(Vector *v);
static Date  *pop(Vector *v, int index); // Remover com base em seu indice
static void   clear(Vector *v);

/*============ UTILS ==============*/ 
Vector *array(); // Inicia o vetor
Status  print_vector(Vector *v);
static Status empty(Vector *v);
static void   print(Date *date);
static Date  *search(Vector *v, Date *date);
static int    count(Vector *v, Date *Date);
static int    length(Vector *v);
int calculation_to_refactor(Vector *v); //Calculo usado para saber a porcetagem de 
//                                        elementos no vetor e se é preciso refatorar
#endif