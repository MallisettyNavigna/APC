
#include "apc.h"

int addition(Dlist *tail1, Dlist *tail2,
             Dlist **headR, Dlist **tailR)
{
    int sum, carry = 0, digit;

    while (tail1 != NULL || tail2 != NULL || carry != 0)
    {
        sum = carry;

        if (tail1 != NULL)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }

        if (tail2 != NULL)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }

        digit = sum % 10;
        carry = sum / 10;

        if (insert_at_first(headR, tailR, digit) == 0)
            return 0;
    }

    return 1;
}

