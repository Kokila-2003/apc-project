#include "apc.h"

void division(node *head1, node *head2, node *tail2, node **headR, node **tailR)
{
    //Stores how many times subtraction happens (this becomes one quotient digit).
    int sub_count = 0;

    //Temporary list to hold partial dividend (current working number).
    node *headopr1 = NULL, *tailopr1 = NULL;

    //Pointer to traverse the first number (dividend).
    node *l1_temp = head1;

    //Temporary list to store subtraction result.
    node *head_sb = NULL, *tail_sb = NULL;

    //Insert first digit of dividend into temporary list.
    insert_last(&headopr1, &tailopr1, l1_temp->data);



    //Keep adding digits until partial number ≥ divisor.
    while(l1_temp && compare_list(headopr1, head2) == OPERAND2)
    {
        //Move to next digit of dividend.
        l1_temp = l1_temp->next;

        //Check if more digits are available, Add next digit to partial dividend.
        if(l1_temp != NULL)
            insert_last(&headopr1, &tailopr1, l1_temp->data);
    } 

    //Process all remaining digits of dividend.
    while(l1_temp != NULL)
    {
        //Repeat subtraction while partial dividend ≥ divisor.
        while(compare_list(headopr1, head2) == OPERAND1 || compare_list(headopr1, head2) == SAME)
        {
            //Reset subtraction result list.
            head_sb = NULL, tail_sb = NULL;

            //Subtract divisor from partial dividend.
            subtraction(tailopr1, tail2, &head_sb, &tail_sb);

            //Delete old partial dividend.
            delete_list(&headopr1, &tailopr1);

            //Update partial dividend with subtraction result.
            headopr1 = head_sb, tailopr1 = tail_sb;

            //Remove leading zeros from result.
            remove_pre_zeros(&headopr1);

            //Increment quotient digit count.
            sub_count++;
        }

        //Store quotient digit in result list.
        insert_last(headR, tailR, sub_count);

        //Reset count for next digit.
        sub_count = 0; 

        //Move to next digit of dividend.
        l1_temp = l1_temp->next;

        //Check if more digits exist.
        if(l1_temp != NULL)
        {
            //Bring down next digit (like long division).
            insert_last(&headopr1, &tailopr1, l1_temp->data);

            //Remove leading zeros again.
            remove_pre_zeros(&headopr1);  
        }

    }

    //Clean final result (remove leading zeros in quotient).
    remove_pre_zeros(headR);


}
