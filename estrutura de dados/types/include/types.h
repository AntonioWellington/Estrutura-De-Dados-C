#ifndef TYPES_H
#define TYPES_H


typedef enum Status{ // Usado para retorno de erros ou de sucesso...
    SUCCESS = 0,
    MEMORY_ALLOCATION_ERROR,
    EMPTY_QUEUE,
    NON_EMPTY_QUEUE,
    EMPTY_VECTOR,
    INDEX_NO_EXISTS,
    NON_EMPTY_VECTOR,
    EMPTY_LIST,
    NON_EMPTY_LISTA,
    GREATER,
    LESS,
    EQUAL,
    EMPTY,
    NOT_EQUAL,
    EMPTY_STACK,
    NON_EMPTY_STACK
} Status;

typedef struct TypeInfo TypeInfo;

typedef struct Date {
    void     *date;
    TypeInfo *typeInfo;
} Date;

typedef struct TypeInfo{
    Status (*compare)(Date*, Date*);
    void   (*print)(Date*);
    void   (*destroy)(Date*);
} TypeInfo;

Status compare_int(Date *dateA, Date* dateB);
Status compare_float(Date *dateA, Date* dateB);
Status compare_char(Date *dateA, Date* dateB);
Status compare_type(Date *dateA, Date* dateB);
Date  *int_t(void *d);
Date  *float_t(void *d);
Date  *char_t(void *d);
void   print_int(Date *date);
void   print_float(Date *date);
void   print_char(Date *date);
void   destroy(Date *date);

#endif