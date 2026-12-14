#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;

/* list.c */
int insert_first(Dlist **head, Dlist **tail, int data);
int insert_last(Dlist **head, Dlist **tail, int data);
int digit_to_list(char *s, Dlist **head, Dlist **tail);
void copy_list(Dlist *src, Dlist **head, Dlist **tail);
void strip_zeros(Dlist **head, Dlist **tail);
int compare(Dlist *h1, Dlist *h2);
int is_zero(Dlist *head);
void print_list(Dlist *head);
void free_list(Dlist **head, Dlist **tail);

/* calculation.c */
int addition(Dlist *t1, Dlist *t2, Dlist **hr, Dlist **tr);
int subtraction(Dlist *t1, Dlist *t2, Dlist **hr, Dlist **tr);
int multiplication(Dlist *h1, Dlist *h2, Dlist *t2, Dlist **hr, Dlist **tr);
int division(Dlist *h1, Dlist *h2, Dlist *t2, Dlist **hq, Dlist **tq, Dlist **hrem, Dlist **trem);

#endif