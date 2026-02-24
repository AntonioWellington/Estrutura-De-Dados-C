#include <stdio.h>
#include <stdlib.h>
#include "dynamic_array.h"
#include "types.h"

Vector *array() {
    Vector *v = (Vector*)malloc(sizeof(Vector));

    if(!v) {
        return NULL;
    }
    
    v->vector             = NULL;
    v->size               = 10;
    v->number_of_elements = 0;

    v->reverse            = reverse;
    v->push_back          = push_back;
    v->push_front         = push_front;
    v->insert             = insert;
    v->pop_back           = pop_back;
    v->pop_front          = pop_front;
    v->pop                = pop;
    v->clear              = clear;

    v->print_vector       = print_vector;
    v->empty              = empty;
    v->search             = search;
    v->count              = count;
    v->length             = length;

    initialize_array(v);

    return v;
};

Status initialize_array(Vector *v) {
    Date **vector = (Date**)calloc(10, sizeof(Date*));

    if(!v) {
        return MEMORY_ALLOCATION_ERROR;
    }

    v->vector = vector;

    return SUCCESS;
};

static Date *pop_back(Vector *v) {
    if(empty(v) == EMPTY_VECTOR) {
        return NULL;
    }

    Date *aux = v->vector[v->number_of_elements - 1];

    v->number_of_elements--;

    refactor(v);

    return aux;
};

static Date *pop_front(Vector *v) {
    if(empty(v) == EMPTY_VECTOR) {
        return NULL;
    }
    
    Date *aux = v->vector[0];
    for(int i = 0; i < (v->number_of_elements - 1); i++) {
        v->vector[i]     = v->vector[i + 1];
        v->vector[i + 1] = aux;
    }

    v->number_of_elements--;

    refactor(v);

    return aux;
};

static Date *pop(Vector *v, int index) {
    Date *aux = v->vector[index - 1];

    if(empty(v) == EMPTY_VECTOR) {
        return NULL;
    }

    for(int i = (index - 1); i < (v->number_of_elements - 1); i++) {
        v->vector[i]     = v->vector[i + 1];
        v->vector[i + 1] = aux;
    }

    v->number_of_elements--;

    refactor(v);

    return aux;
};

static Status push_back(Vector *v, Date *date) {
    v->vector[v->number_of_elements] = date;
    refactor(v);

    return SUCCESS;
};

static Status push_front(Vector *v, Date *date) {
    Date *d;

    refactor(v);

    for(int i = 0; i < (v -> number_of_elements - 1); i++) {
        d                = v->vector[i + 1];
        v->vector[i + 1] = v->vector[0];
        v->vector[0]     = d;
    }

    v -> vector[0] = date;

    refactor(v);

    return SUCCESS;
};

static Status insert(Vector *v, Date *date, int index) {
    if(index > (v->number_of_elements - 1) && empty(v) != EMPTY_VECTOR) {
        return INDEX_NO_EXISTS;
    }

    refactor(v);

    for(int i = (v->number_of_elements - 1); i != (index - 1); i--) {
        v->vector[i + 1] = v->vector[i];
    }

    v->vector[index - 1] = date;

    refactor(v);

    return SUCCESS;
};

Status refactor(Vector *v) {
    if(calculation_to_refactor(v) >= 90) {
        if(extend_vector(v) == MEMORY_ALLOCATION_ERROR) {
            return MEMORY_ALLOCATION_ERROR;
        }
    }
    else if(calculation_to_refactor(v) <= 25 && v->size > 10) {
        if(reduce_vector(v) == MEMORY_ALLOCATION_ERROR) {
            return MEMORY_ALLOCATION_ERROR;
        }
    }
    return SUCCESS;
};

Status extend_vector(Vector *v) {
    Date **vectorAux = (Date**)realloc(v->vector, ((v->size) + 10) * sizeof(Date*));

    if(!vectorAux) {
        return MEMORY_ALLOCATION_ERROR;
    }

    v->vector = vectorAux;
    
    return SUCCESS;
};

Status reduce_vector(Vector *v) {
    Date **vectorAux = (Date**)realloc(v->vector, ((v->size) - 10) * sizeof(Date*));

    if(!vectorAux) {
        return MEMORY_ALLOCATION_ERROR;
    }

    v->vector = vectorAux;
    
    return SUCCESS;
};

static Status reverse(Vector *v) {
    int index_final   = (v->number_of_elements - 1);
    int index_inicial = 0;
    Date *aux;
    
    while(v->vector[index_inicial]->typeInfo->compare(v->vector[index_inicial]->date, v->vector[index_final]->date)) {
        aux                          = v->vector[index_inicial];
        v->vector[index_inicial]     = v->vector[index_final];
        v->vector[index_final]       = aux;

        index_inicial++;
        index_final--;
    }

    return SUCCESS;

};

static void clear(Vector *v) {
    for(int i = 0; i < (v->number_of_elements - 1); i++) {
        v->vector[i]->typeInfo->destroy(v->vector[i]);
    }
    free(v->vector);
    v->vector = NULL;
    free(v);
};

// extend(),
// copy()*/

