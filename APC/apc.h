// Header guard to prevent multiple inclusion of this file
#ifndef APC_H
#define APC_H

// Includes standard libraries for input/output, string handling, and memory allocation
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Macro definitions for success and failure status codes
#define SUCCESS		1
#define FAILURE		0

// Macros used for comparing two operands (equal, operand1 greater, operand2 greater)
#define SAME		0
#define OPERAND1	1
#define OPERAND2	2

// Structure definition for doubly linked list node storing a single digit
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}node;

// Function prototypes for arithmetic operations on large numbers using linked list
void addition(node *tail1, node *tail2, node **headR, node **tailR);
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);
void division(node *head1, node *head2, node *tail2, node **headR, node **tailR);

// Function prototypes for command line validation and list creation from input
int cla_validation(int argc, char *argv[]);
int create_list(char *opr, node **head, node **tail);

// Function prototypes for inserting nodes at beginning and end of the list
// Function prototypes for deleting and printing the linked list
int insert_first(node **head, node **tail, int data);
int insert_last(node **head, node **tail, int data);
int delete_list(node **head, node **tail);
void print_list(node *head);

// Function prototypes for comparing lists, finding length, and removing leading zeros
int compare_list(node *head1, node *head2);
int list_len(node *head);
void remove_pre_zeros(node **head);



#endif
