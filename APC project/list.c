#include "apc.h"

/* add a digit at the front of the list */
int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
    return SUCCESS;
}

/* add a digit at the end of the list */
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;
    return SUCCESS;
}

/* convert a string of digits into a list, one digit per node */
int digit_to_list(char *s, Dlist **head, Dlist **tail)
{
    if (!*s)
        return FAILURE;

    for (int i = 0; s[i]; i++)
    {
        if (!isdigit((unsigned char)s[i]))
            return FAILURE;
        insert_last(head, tail, s[i] - '0');
    }
    return SUCCESS;
}

/* make a copy of a list */
void copy_list(Dlist *src, Dlist **head, Dlist **tail)
{
    for (; src; src = src->next)
        insert_last(head, tail, src->data);
}

/* remove leading zeros (keeps a single 0 if the number is zero) */
void strip_zeros(Dlist **head, Dlist **tail)
{
    while (*head && *head != *tail && (*head)->data == 0)
    {
        Dlist *temp = *head;
        *head = temp->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

int is_zero(Dlist *head)
{
    return head && !head->next && head->data == 0;
}

/* compare magnitudes: 1 if h1 > h2, -1 if h1 < h2, 0 if equal */
int compare(Dlist *h1, Dlist *h2)
{
    int len1 = 0, len2 = 0;

    for (Dlist *p = h1; p; p = p->next)
        len1++;
    for (Dlist *p = h2; p; p = p->next)
        len2++;

    if (len1 != len2)
        return len1 > len2 ? 1 : -1;

    for (; h1; h1 = h1->next, h2 = h2->next)
    {
        if (h1->data != h2->data)
            return h1->data > h2->data ? 1 : -1;
    }
    return 0;
}

void print_list(Dlist *head)
{
    for (; head; head = head->next)
        printf("%d", head->data);
}

void free_list(Dlist **head, Dlist **tail)
{
    while (*head)
    {
        Dlist *temp = *head;
        *head = temp->next;
        free(temp);
    }
    *tail = NULL;
}