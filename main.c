
#include "apc.h"

// Check whether DLL contains zero
int is_zero(Dlist *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    char *op1, *op2, *operator;

    int sign1, sign2, resultSign = 0;
    int sign, status = 1;

    if (argc != 4)
    {
        printf("Usage: ./apc operand1 operator operand2\n");
        return 1;
    }

    op1 = argv[1];
    operator = argv[2];
    op2 = argv[3];

    // Validate operands
    if (validate(op1) == 0 || validate(op2) == 0)
    {
        printf("Invalid operand\n");
        return 1;
    }

    // Validate operator
    if (validate_operator(operator) == 0)
    {
        printf("Invalid operator\n");
        return 1;
    }

    // Store signs
    sign1 = (op1[0] == '-');
    sign2 = (op2[0] == '-');

    // Convert operands into DLL
    if (string_to_dll(op1, &head1, &tail1) == 0 ||
        string_to_dll(op2, &head2, &tail2) == 0)
    {
        printf("Memory allocation failed\n");
        status = 0;
        goto cleanup;
    }

    // Ignore negative zero
    if (is_zero(head1))
        sign1 = 0;

    if (is_zero(head2))
        sign2 = 0;

    // Display operands
    printf("First operand: %s\n", op1);
    printf("Operator: %s\n", operator);
    printf("Second operand: %s\n", op2);

    // Addition and subtraction
    if (operator[0] == '+' || operator[0] == '-')
    {
        // For subtraction, reverse second sign
        if (operator[0] == '-')
            sign2 = !sign2;

        // Same signs: addition
        if (sign1 == sign2)
        {
            if (addition(tail1, tail2,
                         &headR, &tailR) == 0)
            {
                status = 0;
                goto memory_error;
            }

            resultSign = sign1;
        }
        // Different signs: subtraction
        else
        {
            if (subtraction(tail1, tail2,
                            &headR, &tailR, &sign) == 0)
            {
                status = 0;
                goto memory_error;
            }

            if (sign == 0)
                resultSign = sign1;
            else
                resultSign = sign2;
        }
    }

    // Multiplication
    else if (operator[0] == '*' || operator[0] == 'x')
    {
        if (multiplication(tail1, tail2,
                           &headR, &tailR) == 0)
        {
            status = 0;
            goto memory_error;
        }

        resultSign = sign1 ^ sign2;
    }

    // Division
    else if (operator[0] == '/')
    {
        if (is_zero(head2))
        {
            printf("Error: Division by zero\n");
            status = 0;
            goto cleanup;
        }

        if (division(tail1, tail2,
                     &headR, &tailR) == 0)
        {
            status = 0;
            goto memory_error;
        }

        resultSign = sign1 ^ sign2;
    }

    // Display result
    printf("Result: ");

    if (resultSign == 1 && !is_zero(headR))
        printf("-");

    print_list(headR);

    goto cleanup;

memory_error:
    printf("Memory allocation failed\n");

cleanup:
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&headR, &tailR);

    return status ? 0 : 1;
}

