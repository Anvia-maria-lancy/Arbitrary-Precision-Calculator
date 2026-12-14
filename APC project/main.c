#include "apc.h"



void add_sub(int s1, int s2, Dlist *h1, Dlist *t1, Dlist *h2, Dlist *t2,
             Dlist **hr, Dlist **tr, int *sign)
{
    if (s1 == s2)                          /* same signs: add */
    {
        addition(t1, t2, hr, tr);
        *sign = s1;
    }
    else if (compare(h1, h2) >= 0)         /* op1 bigger: op1 - op2 */
    {
        subtraction(t1, t2, hr, tr);
        *sign = s1;
    }
    else                                   /* op2 bigger: op2 - op1 */
    {
        subtraction(t2, t1, hr, tr);
        *sign = s2;
    }
}


void show(char *msg, Dlist *head, int sign)
{
    printf("%s", msg);
    if (sign && !is_zero(head))
        printf("-");
    print_list(head);
    printf("\n");
}

int main(int argc, char *argv[])
{
    Dlist *h1 = NULL, *t1 = NULL, *h2 = NULL, *t2 = NULL;
    Dlist *hr = NULL, *tr = NULL, *hm = NULL, *tm = NULL;
    int s1 = 0, s2 = 0, sign = 0;
    char *a, *b, op;

    if (argc != 4)
    {
        printf("Usage  : %s <num1> <operator> <num2>\n", argv[0]);
        printf("Example: %s 123 + -45   (use x or \"*\" for multiply)\n", argv[0]);
        return FAILURE;
    }

    a = argv[1];
    op = argv[2][0];
    b = argv[3];

    
    if (*a == '-')
    {
        s1 = 1;
        a++;
    }
    if (*b == '-')
    {
        s2 = 1;
        b++;
    }

    if (digit_to_list(a, &h1, &t1) == FAILURE || digit_to_list(b, &h2, &t2) == FAILURE)
    {
        printf("Invalid number\n");
        return FAILURE;
    }
    strip_zeros(&h1, &t1);
    strip_zeros(&h2, &t2);

    switch (op)
    {
        case '+':
            add_sub(s1, s2, h1, t1, h2, t2, &hr, &tr, &sign);
            show("Result : ", hr, sign);
            break;

        case '-':
            s2 = !s2;                      /* op2 negative and operator '-' becomes addition */
            add_sub(s1, s2, h1, t1, h2, t2, &hr, &tr, &sign);
            show("Result : ", hr, sign);
            break;

        case 'x':
        case 'X':
        case '*':
            multiplication(h1, h2, t2, &hr, &tr);
            show("Result : ", hr, s1 ^ s2);
            break;

        case '/':
            if (division(h1, h2, t2, &hr, &tr, &hm, &tm) == FAILURE)
            {
                printf("Cannot divide by zero\n");
                return FAILURE;
            }
            show("Quotient  : ", hr, s1 ^ s2);
            show("Remainder : ", hm, s1);
            break;

        default:
            printf("Invalid operator\n");
            return FAILURE;
    }

    free_list(&h1, &t1);
    free_list(&h2, &t2);
    free_list(&hr, &tr);
    free_list(&hm, &tm);
    return SUCCESS;
}