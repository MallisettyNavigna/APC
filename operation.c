
#include "apc.h"

// Validate operand
int validate(char *str)
{
    int i = 0;

    if (str[0] == '-' || str[0] == '+')
        i++;

    if (str[i] == '\0')
        return 0;

    while (str[i])
    {
        if (!isdigit((unsigned char)str[i]))
            return 0;

        i++;
    }

    return 1;
}

// Validate operator
int validate_operator(char *op)
{
    if (op[1] != '\0')
        return 0;

    if (op[0] == '+' || op[0] == '-' ||
        op[0] == '*' || op[0] == '/' ||
        op[0] == 'x')
        return 1;

    return 0;
}

// Insert at beginning
int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return 0;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return 1;
}

// Insert at last
int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return 0;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return 1;
}

// Convert string into DLL
int string_to_dll(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;

    if (str[i] == '-' || str[i] == '+')
        i++;

    // Skip leading zeros
    while (str[i] == '0' && str[i + 1] != '\0')
        i++;

    while (str[i])
    {
        if (insert_at_last(head, tail, str[i] - '0') == 0)
            return 0;

        i++;
    }

    return 1;
}

// Print DLL
void print_list(Dlist *head)
{
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

// Free DLL
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *del;

    while (*head != NULL)
    {
        del = *head;
        *head = (*head)->next;
        free(del);
    }

    *tail = NULL;
}

