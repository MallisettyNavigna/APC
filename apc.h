
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;

// Validation
int validate(char *str);
int validate_operator(char *op);

// DLL functions
int insert_at_last(Dlist **head, Dlist **tail, int data);
int insert_at_first(Dlist **head, Dlist **tail, int data);
int string_to_dll(char *str, Dlist **head, Dlist **tail);
void print_list(Dlist *head);
void free_list(Dlist **head, Dlist **tail);

// Arithmetic
int addition(Dlist *tail1, Dlist *tail2,
             Dlist **headR, Dlist **tailR);

int subtraction(Dlist *tail1, Dlist *tail2,
                Dlist **headR, Dlist **tailR, int *sign);

int multiplication(Dlist *tail1, Dlist *tail2,
                   Dlist **headR, Dlist **tailR);

int division(Dlist *tail1, Dlist *tail2,
             Dlist **headR, Dlist **tailR);

#endif

