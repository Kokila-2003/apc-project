#include "apc.h"

// Function definitions

//// Inserts a new node at the beginning of the doubly linked list
// Updates head and tail if the list is initially empty
// Adjusts previous and next pointers to maintain list structure
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    
    if(new == NULL)
        return FAILURE;
    
    new->data = data;
    new->next = *head;
    new->prev = NULL;
    
    if(*head == NULL )
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;

}





// Inserts a new node at the end of the doubly linked list
// Updates tail and links with previous last node
// Used to build numbers digit-by-digit in APC operations
int insert_last(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));
    
    if(newnode == NULL)
        return FAILURE;
         
    newnode->data = data;
    newnode->next = NULL;
    
    
    if(*head == NULL)
    {
        newnode->prev = NULL;
        *head = newnode;
        *tail = newnode;
        
        return SUCCESS;
    }
    
    newnode->prev = *tail;
    (*tail)->next = newnode;
    (*tail) = newnode;
    
    return SUCCESS;

}





//// Deletes all nodes in the list and frees allocated memory
// Traverses from head and removes each node one by one
// Sets head and tail to NULL after deletion
int delete_list(node **head, node **tail)
{
    if(*head == NULL)
        return SUCCESS;

    node *temp;

    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
    return SUCCESS;

}





//// Prints all digits stored in the linked list
// Traverses from head to tail and displays each node data
// Represents the complete number in correct order
void print_list(node *head)
{
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
	    while (head)		
	    {
		    printf("%d", head->data);
		    head = head->next;
	    }
    	printf("\n");
    }
}





//// Validates command line arguments for correct input format
// Ensures operands contain only digits (handles optional '-')
// Returns failure if invalid arguments are detected
int cla_validation(int argc, char *argv[])
{
	if(argc != 4)
	{
		printf("ERROR: Invalid number of arguments\n");
		return FAILURE;
	}	


	int i = 0;

    if(argv[1][0] == '-' && argv[1][1] == '\0')
    {
        printf("ERROR: operand1 is not valid\n");
        return FAILURE;
    }

    if(argv[3][0] == '-' && argv[3][1] == '\0')
    {
        printf("ERROR: operand2 is not valid\n");
        return FAILURE;
    }

    if(argv[1][i] == '-')
	   i = 1;

	while(argv[1][i])
	{
		if(argv[1][i] < '0' || argv[1][i] > '9')
		{
			printf("ERROR: operand1 is not a valid number\n");
			return FAILURE;
		}
		i++;
	}


	i = 0;

	if(argv[3][0] == '-')
        i = 1;

		
	while(argv[3][i])
	{
		if(argv[3][i] < '0' || argv[3][i] > '9')
		{
			printf("ERROR: operand2 is not a valid number\n");
			return FAILURE;
		}
		i++;
	}
	
	return SUCCESS;
}	





//// Converts input string into a doubly linked list of digits
// Inserts each digit at the end using insert_last()
// Used to represent large numbers for APC operations
int create_list(char *opr, node **head, node **tail)
{
	if(opr == NULL || opr[0] == '\0')
	    return FAILURE;

	int i = 0;

	while(opr[i])
	{
		int digit = opr[i] - '0';

		if(insert_last(head, tail, digit) == FAILURE)
		{
			printf("ERROR: Node creation failure\n");
			return FAILURE;
		}
		i++;
	}

	return SUCCESS;
}