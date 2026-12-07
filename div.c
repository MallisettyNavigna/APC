
#include "apc.h"

// Compare two numbers
static int compare(Dlist *head1, Dlist *head2)
{
    int count1 = 0, count2 = 0;
    Dlist *temp;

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
static void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL && (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    *tail = *head;

    while (*tail != NULL && (*tail)->next != NULL)
        *tail = (*tail)->next;
}

// Subtract divisor from remainder
static void subtract_value(Dlist **headR, Dlist **tailR,
                           Dlist *tail2)
{
    int borrow = 0;
    int sub;

    Dlist *temp = *tailR;

    while (temp != NULL)
    {
        sub = temp->data - borrow;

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

        temp->data = sub;
        temp = temp->prev;
    }

    remove_zeros(headR, tailR);
}

// Division
int division(Dlist *tail1, Dlist *tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *head1 = tail1;
    Dlist *head2 = tail2;

    Dlist *remH = NULL;
    Dlist *remT = NULL;

    int quotient;

    // Find heads
    while (head1->prev != NULL)
        head1 = head1->prev;

    while (head2->prev != NULL)
        head2 = head2->prev;

    // Long division
    while (head1 != NULL)
    {
        // Bring down next digit
        if (insert_at_last(&remH, &remT, head1->data) == 0)
        {
            free_list(&remH, &remT);
            return 0;
        }

        remove_zeros(&remH, &remT);

        quotient = 0;

        // Repeated subtraction
        while (compare(remH, head2) >= 0)
        {
            subtract_value(&remH, &remT, tail2);
            quotient++;
        }

        // Store quotient digit
        if (insert_at_last(headR, tailR, quotient) == 0)
        {
            free_list(&remH, &remT);
            free_list(headR, tailR);
            return 0;
        }

        head1 = head1->next;
    }

    remove_zeros(headR, tailR);

    free_list(&remH, &remT);

    return 1;
}

