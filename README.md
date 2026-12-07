# Arbitrary Precision Calculator (APC)

## Project Overview
Arbitrary Precision Calculator (APC) is a C programming project that performs arithmetic operations on large numbers beyond the normal range of built-in integer data types.

The project uses a **Doubly Linked List** to store and process individual digits of large numbers.

## Features
- Addition of large numbers
- Subtraction of large numbers
- Multiplication of large numbers
- Division of large numbers
- Handling of large integer operands
- Division-by-zero validation

## Technologies Used
- C Programming
- Data Structures
- Doubly Linked Lists
- Pointers
- Dynamic Memory Allocation
- File Handling

## Data Structure Used

A Doubly Linked List is used to store the digits of large numbers. Each node contains:
- Digit data
- Pointer to the previous node
- Pointer to the next node

This allows arithmetic operations on numbers without depending on the limited range of standard integer data types.

## Compilation

Compile the project using GCC:

```bash
gcc -Wall -Wextra -std=c11 main.c addition.c subtraction.c mul.c div.c operation.c -o apc
```

## Execution

```bash
./apc 123456789 + 987654321
```

Example output:

```text
Result: 1111111110
```

## Learning Outcomes
- Practical implementation of doubly linked lists
- Dynamic memory allocation and pointer handling
- Performing arithmetic operations on large numbers
- Modular programming using multiple C files

## Author
Navigna Mallisetty
