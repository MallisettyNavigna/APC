
#include "apc.h"

int multiplication(Dlist *tail1, Dlist *tail2,
                   Dlist **headR, Dlist **tailR)
{
    Dlist *temp1, *temp2;

    int count1 = 0, count2 = 0;
    int i, j, carry, product;

    temp1 = tail1;

    while (temp1 != NULL)
    {
        count1++;
        temp1 = temp1->prev;
    }

    temp2 = tail2;

    while (temp2 != NULL)
    {
        count2++;
        temp2 = temp2->prev;
    }

    int *arr = calloc(count1 + count2, sizeof(int));

    if (arr == NULL)
        return 0;

    temp1 = tail1;

    for (i = count1 - 1; i >= 0; i--)
    {
        carry = 0;
        temp2 = tail2;

        for (j = count2 - 1; j >= 0; j--)
        {
            product = temp1->data * temp2->data
                      + arr[i + j + 1] + carry;

            arr[i + j + 1] = product % 10;
            carry = product / 10;

            temp2 = temp2->prev;
        }

        arr[i] += carry;
        temp1 = temp1->prev;
    }

    // Skip all leading zeros
    i = 0;

    while (i < count1 + count2 - 1 && arr[i] == 0)
        i++;

    for (; i < count1 + count2; i++)
    {
        if (insert_at_last(headR, tailR, arr[i]) == 0)
        {
            free(arr);
            return 0;
        }
    }

    free(arr);

    return 1;
}

