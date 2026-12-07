
#include "apc.h"

// Compare two numbers
static int compare_numbers(Dlist *tail1, Dlist *tail2)
{
    Dlist *head1 = tail1;
    Dlist *head2 = tail2;
    Dlist *temp;

    int count1 = 0, count2 = 0;

    while (head1->prev != NULL)
        head1 = head1->prev;

    while (head2->prev != NULL)
        head2 = head2->prev;

    while (head1->data == 0 && head1->next != NULL)
        head1 = head1->next;

    while (head2->data == 0 && head2->next != NULL)
        head2 = head2->next;

    temp = head1;

    while (temp != NULL)
    {
        count1++;
        temp = temp->next;
    }

    temp = head2;

    while (temp != NULL)
    {
        count2++;
        temp = temp->next;
    }

    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

// Remove leading zeros
static void remove_leading_zeros(Dlist **headR, Dlist **tailR)
{
    while (*headR != NULL &&
           (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    *tailR = *headR;

    while (*tailR != NULL && (*tailR)->next != NULL)
        *tailR = (*tailR)->next;
}

// Subtraction
int subtraction(Dlist *tail1, Dlist *tail2,
                Dlist **headR, Dlist **tailR, int *sign)
{
    int borrow = 0;
    int sub, result;

    *sign = 0;

    result = compare_numbers(tail1, tail2);

    if (result < 0)
    {
        Dlist *temp = tail1;
        tail1 = tail2;
        tail2 = temp;

        *sign = 1;
    }

    while (tail1 != NULL)
    {
        sub = tail1->data - borrow;

        if (tail2 != NULL)
        {
            sub -= tail2->data;
            tail2 = tail2->prev;
        }

        if (sub < 0)
        {
            sub += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (insert_at_first(headR, tailR, sub) == 0)
            return 0;

        tail1 = tail1->prev;
    }

    remove_leading_zeros(headR, tailR);

    return 1;
}

