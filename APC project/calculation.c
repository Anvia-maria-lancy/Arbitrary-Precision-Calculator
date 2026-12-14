#include "apc.h"


int addition(Dlist *t1, Dlist *t2, Dlist **hr, Dlist **tr)
{
    int carry = 0, sum;

    while (t1 || t2 || carry)
    {
        sum = carry;

        if (t1)
        {
            sum += t1->data;
            t1 = t1->prev;
        }
        if (t2)
        {
            sum += t2->data;
            t2 = t2->prev;
        }

        insert_first(hr, tr, sum % 10);
        carry = sum / 10;
    }

    if (!*hr)
        insert_first(hr, tr, 0);
    return SUCCESS;
}


int subtraction(Dlist *t1, Dlist *t2, Dlist **hr, Dlist **tr)
{
    int borrow = 0, diff;

    while (t1)
    {
        diff = t1->data - borrow;
        borrow = 0;

        if (t2)
        {
            diff -= t2->data;
            t2 = t2->prev;
        }
        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }

        insert_first(hr, tr, diff);
        t1 = t1->prev;
    }

    strip_zeros(hr, tr);
    return SUCCESS;
}

/* multiplication: repeated addition (calls addition) */
int multiplication(Dlist *h1, Dlist *h2, Dlist *t2, Dlist **hr, Dlist **tr)
{
    Dlist *rh = NULL, *rt = NULL;
    int pos = 0;

    insert_first(&rh, &rt, 0);

    /* take op2 digits from the last one */
    for (Dlist *p = t2; p; p = p->prev, pos++)
    {
        Dlist *th = NULL, *tt = NULL;

        /* op1 followed by 'pos' zeros */
        copy_list(h1, &th, &tt);
        for (int i = 0; i < pos; i++)
            insert_last(&th, &tt, 0);

        /* add it as many times as the digit */
        for (int i = 0; i < p->data; i++)
        {
            Dlist *nh = NULL, *nt = NULL;

            addition(rt, tt, &nh, &nt);
            free_list(&rh, &rt);
            rh = nh;
            rt = nt;
        }
        free_list(&th, &tt);
    }

    strip_zeros(&rh, &rt);
    *hr = rh;
    *tr = rt;
    return SUCCESS;
}

/* division: repeated subtraction, gives quotient and remainder */
int division(Dlist *h1, Dlist *h2, Dlist *t2, Dlist **hq, Dlist **tq, Dlist **hrem, Dlist **trem)
{
    Dlist *rh = NULL, *rt = NULL, *oh = NULL, *ot = NULL;

    if (is_zero(h2))
        return FAILURE;

    copy_list(h1, &rh, &rt);          
    insert_first(hq, tq, 0);         
    insert_first(&oh, &ot, 1);        

    while (compare(rh, h2) >= 0)
    {
        Dlist *nh = NULL, *nt = NULL, *qh = NULL, *qt = NULL;

        subtraction(rt, t2, &nh, &nt);   
        free_list(&rh, &rt);
        rh = nh;
        rt = nt;

        addition(*tq, ot, &qh, &qt);      
        free_list(hq, tq);
        *hq = qh;
        *tq = qt;
    }

    free_list(&oh, &ot);
    *hrem = rh;
    *trem = rt;
    return SUCCESS;
}