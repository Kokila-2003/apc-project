/* Name        : KOKILA A
   Date        : __/__/2026
   Description : This project implements an Arbitrary Precision Calculator (APC) in C to perform 
                 arithmetic operations on very large integers that exceed the limits of standard 
                 data types. The calculator supports operations like addition, subtraction, 
                 multiplication, and division using a dynamic memory-based approach.
   Key Advantages :
                  -> No limitation on number size (unlike int/long)
                  -> Efficient memory usage using dynamic allocation
                  -> Accurate arithmetic for very large numbers
                  -> Mimics real-world manual calculation logic
                  -> Modular design with separate functions for each operation

   Applications :
                  -> Cryptography and security algorithms
                  -> Scientific and mathematical computations
                  -> Financial calculations requiring high precision
                  -> Big integer libraries and systems

*/
#include "apc.h"

int main(int argc, char *argv[])
{
    // Initialize head and tail pointers for operand1, operand2, and result lists
    node *head1 = NULL, *tail1 = NULL; 
	node *head2 = NULL, *tail2 = NULL; 
	node *headR = NULL, *tailR = NULL;

    // Initialize sign variables to handle negative numbers
	int sign1 = 1, sign2 = 1;
    int result_sign = 1;

    // Validate command line arguments (check count and numeric format)
    // If invalid, print usage and exit
    if(cla_validation(argc,argv) == FAILURE)
	{
		printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
		printf("Example: ./a.out 1234567 + 1234567\n");
		return FAILURE;
	}
	
	

    // Check and handle negative sign for operand1 by updating sign1
    // Move pointer to skip '-' character
    if(argv[1][0] == '-')
    {
        sign1 = -1;
        argv[1]++;
    }

    // Check and handle negative sign for operand2 by updating sign2
    // Move pointer to skip '-' character
    if(argv[3][0] == '-')
    {
        sign2 = -1;
        argv[3]++;
    }
		

    // Convert operand1 string into linked list representation
    // Each digit is stored as a node
	if(create_list(argv[1], &head1, &tail1) == FAILURE)
	{
		printf("ERROR: Unable to create list for operand1\n");
        return FAILURE;
	}
	



    // Convert operand2 string into linked list representation
    // Used for performing arithmetic operations
	if(create_list(argv[3], &head2, &tail2) == FAILURE)
	{
		printf("ERROR: Unable to create list for operand2\n");
        return FAILURE;
	}
	


    // Validate operator to ensure it is a single character (+, -, x, /)
	if(strlen(argv[2]) != 1)
	{
		printf("ERROR: Invalid operator\n");
		return FAILURE;
	}

	// Store operator from command line for further processing
    char oper = argv[2][0];

    // Perform operation based on operator using switch-case
    switch(oper)
    {
        // If both operands have same sign → perform addition
        // If signs differ → convert to subtraction based on magnitude
        // Remove leading zeros from result
		case '+':
		{
            if(sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                result_sign = sign1;

            }
            else
            {
                int ret = compare_list(head1, head2);

                if(ret == SAME)
                {
                    insert_first(&headR, &tailR, 0);
                    result_sign = 1;
                }

                else if(ret == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    result_sign = sign1;
                }
                else
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    result_sign = sign2;
                }
            }

            remove_pre_zeros(&headR);
            break;
        }


		case '-':
		{
            // Convert subtraction into addition by flipping sign of operand2
            // Apply same logic as addition for handling signs
            // Remove leading zeros from result
            sign2 = -sign2;

            if(sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                result_sign = sign1;
            }
            else
            {
                int ret = compare_list(head1, head2);

                if(ret == SAME)
                {
                    insert_first(&headR, &tailR, 0);
                    result_sign = 1;
                }
                else if(ret == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    result_sign = sign1;
                }
                else
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    result_sign = sign2;
                }
            }

            remove_pre_zeros(&headR);
            break;
        }



		case 'x':
		case 'X':
		{
            // If any operand is zero → result is zero
            // Else perform multiplication using linked list
            // Result sign is product of operand signs
            if((head1 && head1->data == 0 && head1->next == NULL) || 
            (head2 && head2->data == 0 && head2->next == NULL))
            {
                insert_first(&headR, &tailR, 0);
            }
            else
            {
                multiplication(tail1, tail2, &headR, &tailR);
            }

            result_sign = sign1 * sign2;
            break;
        }


		case '/':
		{
            // Check division by zero and handle error
            // If operand1 < operand2 → result is zero
            // Else perform division using repeated subtraction logic
    
            if(head2 && head2->data == 0 && head2->next == NULL)
            {
                printf("ERROR: OPERAND2 IS ZERO\n");
                return FAILURE;
            }

            if(compare_list(head1, head2) == OPERAND2)
            {
                insert_first(&headR, &tailR, 0);
            }
            else
            {
                division(head1, head2, tail2, &headR, &tailR);
            }

            result_sign = sign1 * sign2;
            break;
        }
			
	
		default:
			printf("Invalid operator\n");
			return FAILURE;
    }

    // Remove leading zeros from final result
    remove_pre_zeros(&headR);


    // Print negative sign if result is not zero and sign is negative
    if(!(headR && headR->data == 0 && headR->next == NULL))
    {
        if(result_sign == -1)
            printf("-");
    }


    // Print the result stored in linked list
	print_list(headR);

    // Free all allocated memory for operand and result lists
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

	return SUCCESS;
}
