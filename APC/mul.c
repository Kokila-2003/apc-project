#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    //Start from last digit of operand2
    node *temp2 = tail2;

    //Initialize final result list (R2)
    node *headR2 = NULL, *tailR2 = NULL; 
    
    //Position count for adding zeros (shift)
    int pos = 0;
     
    //Loop through each digit of operand2
    while(temp2)
    {
        //Start from last digit of operand1
        node *temp1 = tail1;

        //Initialize partial result list (R1)
        node *headR1 = NULL, *tailR1 = NULL; 
        
        //Initialize carry for multiplication
        int carry = 0;

        //Loop through each digit of operand1
        while(temp1)
        {
            //Multiply digits and add carry
            int prod = temp1->data * temp2->data + carry;

            //Extract last digit of product
            int digit = prod % 10;

            //Store remaining carry
            carry = prod / 10;

            //Insert digit at front of partial result
            insert_first(&headR1, &tailR1, digit);

            //Move to previous digit in operand1
            temp1 = temp1->prev;
        }


        //Check if carry remains then Insert remaining carry in result
        if(carry)
            insert_first(&headR1, &tailR1, carry);

        //Loop to add shifting zeros then Add zero at end (shift left)
        for(int i = 0; i < pos; i++)
        {
            insert_last(&headR1, &tailR1, 0);
        }

        //Check if first iteration
        if(headR2 == NULL)
        {
            //Assign first partial result as final result
            headR2 = headR1;
            tailR2 = tailR1;
        }
        else
        {
            //Create list for addition result
            node *headAR = NULL, *tailAR = NULL;

            //Add partial result (R1) with final result (R2)
            addition(tailR1, tailR2, &headAR, &tailAR);

            //Free memory of partial result
            delete_list(&headR1, &tailR1);
            //Free memory of previous final result
            delete_list(&headR2, &tailR2);

            //Update final result with new addition result
            headR2 = headAR;
            tailR2 = tailAR;
        }

        //Increase shift count
        pos++;
        //Move to next digit of operand2
        temp2 = temp2->prev;
    }

    //Assign final result head
    *headR = headR2;
    //Assign final result tail
    *tailR = tailR2;


}
