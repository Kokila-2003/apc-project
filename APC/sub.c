#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    //Initialize borrow and variables
    int borrow = 0, digit1, digit2, sub;

    //Start from last digit of operand1
    node *temp1 = tail1;
    //Start from last digit of operand2
    node *temp2 = tail2;

    //Loop through all digits of bigger number
    while(temp1)
    {
        //Get current digit of operand1
        digit1 = temp1->data;

        //Apply previous borrow if exists
        if(borrow)
           digit1 -= 1;

        //Check if operand2 still has digits 
        if(temp2)
        {
            //Get digit of operand2
            digit2 = temp2->data;
            //Move operand2 backward
            temp2 = temp2->prev;
        } 
        //If no digit → treat as 0
        else
            digit2= 0;   


        //Check if borrow is needed
        if(digit1 < digit2) 
        {
            //Borrow 10 from next digit
            digit1 += 10;
            //Set borrow flag
            borrow = 1;
        }
        //No borrow needed
        else 
            borrow = 0;
    
        //Perform subtraction    
        sub = digit1 - digit2;

        //Store result digit at front
        insert_first(headR, tailR, sub);
        
        //Move operand1 backward
        temp1 = temp1->prev;
    }
    

}



