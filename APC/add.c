#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    //Start from last digit of operand1
    node *temp1 = tail1;
    //Start from last digit of operand2
    node *temp2 = tail2;

    //Initialize carry and digit variables
    int carry = 0, digit;

    //Loop until both numbers are fully processed
    while(temp1 || temp2)
    {
        //Start sum with previous carry
        int sum = carry;
        
        //Check if operand1 still has digits
        if(temp1)
        {
            //Add operand1 digit to sum
            sum += temp1->data;
            //Move operand1 pointer backward
            temp1 = temp1->prev;
        }
        
        //Check if operand2 still has digits
        if(temp2)
        {
            //Add operand2 digit to sum
            sum += temp2->data;
            //Move operand2 pointer backward
            temp2 = temp2->prev;
        }
        
        //Calculate carry from sum
        carry = sum / 10;
        //Extract last digit of sum
        digit =  sum % 10;

        //Insert result digit at front of result list
        insert_first(headR, tailR, digit);
    
    }

    //Check if carry remains after loop then Insert remaining carry into result
    if(carry)
        insert_first(headR, tailR, carry);

}
