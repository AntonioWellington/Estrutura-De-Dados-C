#include <stdio.h>
#include <stdlib.h>
#include "types.h"

TypeInfo typeInfo_char = {
    .compare = compare_char,
    .print   = print_char,
    .destroy = destroy
};

TypeInfo typeInfo_float = {
    .compare = compare_float,
    .print   = print_float,
    .destroy = destroy
};

TypeInfo typeInfo_int = {
    .compare = compare_int,
    .print   = print_int,
    .destroy = destroy
};

Status compare_int(Date *dateA, Date* dateB) {
    if(compare_type(dateA, dateB) != EQUAL) {
        return NOT_EQUAL;
    }

    int a = *(int*)dateA->date;
    int b = *(int*)dateB->date;

    if(a > b) {
        return GREATER;
    }
    else if(a == b) {
        return EQUAL;
    }
    return LESS;
};

Status compare_float(Date *dateA, Date *dateB) {
    if(compare_type(dateA, dateB) != EQUAL) {
        return NOT_EQUAL;
    }

    float a = *(float*)dateA->date;
    float b = *(float*)dateB->date;

    if(a > b) {
        return GREATER;
    }
    else if(a == b) {
        return EQUAL;
    }
    return LESS;
};

Status compare_char(Date *dateA, Date* dateB) {
    if(compare_type(dateA, dateB) != EQUAL) {
        return NOT_EQUAL;
    }

    char a = *(char*)dateA->date;
    char b = *(char*)dateB->date;

    if(a > b) {
        return GREATER;
    }
    else if(a == b) {
        return EQUAL;
    }
    return LESS;
};

Status compare_type(Date *dateA, Date *dateB) {
    if(dateA->typeInfo == dateB->typeInfo) {
        return EQUAL;
    }
    return NOT_EQUAL;
};

Date *int_t(void *d) {
    Date *date = (Date*)malloc(sizeof(Date));
    printf("d");
    if(!date) {
        return NULL;
    }

    int *value = (int*)malloc(sizeof(int));

    if(!value) {
        free(date);
        return NULL;
    }   
    
    *value         = *(int*)d;
    date->date     = value;
    date->typeInfo = &typeInfo_int;

    return date;
};

Date *float_t(void *d) {
    Date *date = (Date*)malloc(sizeof(Date));

    if(!date) {
        return NULL;
    }
    
    float *value = (float*)malloc(sizeof(float));

    if(!value) {
        free(date);
        return NULL;
    }   

    *value          = *(float*)d;
    date->date      = value;
    date->typeInfo = &typeInfo_float;

    return date;
};

Date *char_t(void *d) {
    Date *date = (Date*)malloc(sizeof(Date));

    if(!date) {
        return NULL;
    }
    
    char *value = (char*)malloc(sizeof(char));

    if(!value) {
        free(date);
        return NULL;
    }   

    *value         = *(char*)d;
    date->date     = value;
    date->typeInfo = &typeInfo_char;

    return date;
};

void destroy(Date *date) {
    free(date->date);
    free(date);
};

void print_int(Date *date) {
    printf("%d", *(int*)date->date);
};

void print_float(Date *date) {    
    printf("%f", *(float*)date->date);
};

void print_char(Date *date) {
    printf("%c", *(char*)date->date);
};