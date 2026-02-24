#include <stdio.h>
#include <stdlib.h>
#include "dynamic_array.h"
#include "types.h"

static Status empty(Vector *v) {
    if(v->number_of_elements == 0) {
        return EMPTY_VECTOR;
    }
    return NON_EMPTY_VECTOR;
};

Status print_vector(Vector *v) {
    if(empty(v) == EMPTY_VECTOR) {
        return EMPTY_VECTOR;
    }

    printf("[");
    for(int i = 0; i < (v->number_of_elements - 1); i++) {
        print(v->vector[i]);
        
        if(i != (v->number_of_elements - 1)) {
            printf(", ");
        }
    }
    printf("]");

    return SUCCESS;
};

static Date *search(Vector *v, Date *date) {
    if(empty(v) == EMPTY_VECTOR) {
        return NULL;
    }

    for(int i = 0; i < (v->number_of_elements - 1); i++) {
        if(v -> vector[i]->typeInfo->compare(date, v->vector[i]) == EQUAL) {
            date->typeInfo->destroy(date);
            return v->vector[i];
        }
    }

    return NULL;
};

static int count(Vector *v, Date *date) {
    int number = 0;

    if(empty(v) == EMPTY_VECTOR) {
        return number;
    }

    for(int i = 0; i < (v -> number_of_elements - 1); i++) {
        if(v->vector[i]->typeInfo->compare(date, v->vector[i]) == EQUAL) {
            number++;
        }
    }
    date->typeInfo->destroy(date);

    return number;
};

static int length(Vector *v) {
    return v->number_of_elements;
};

int calculation_to_refactor(Vector *v) {
    return ((v->number_of_elements / v->size) * 100);
};

static void print(Date *date) {
    if(date) {
        date->typeInfo->print(date->date);
    }
};