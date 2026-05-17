#include "apc.h"
int compare_list(node *head1, node *head2)
{
    //Find length of first number
    int len1 = list_len(head1);
    //Find length of second number
    int len2 = list_len(head2);

    //If operand1 has more digits → it is bigger
    if(len1 > len2)
        return OPERAND1;

    //If operand2 has more digits → it is bigger    
    if(len1 < len2)
        return OPERAND2;    
    
    //Start pointer for operand1 from head    
    node *temp1 = head1;
    //Start pointer for operand2 from head
    node *temp2 = head2;


    //Compare both numbers digit by digit
    while(temp1 && temp2)
    {
        //If digit of operand1 is bigger → operand1 is bigger
        if(temp1->data > temp2->data)
            return OPERAND1;

        //If digit of operand2 is bigger → operand2 is bigger    
        if(temp1->data < temp2->data)
            return OPERAND2;  
        
        //Move to next digit of operand1
        temp1 = temp1->next;
        //Move to next digit of operand2
        temp2 = temp2->next;    
    }
    
    //Both numbers are equal
    return SAME;
}





int list_len(node *head)
{
    //Initialize counter
    int count = 0;

    //Traverse entire list
    while(head)
    {
        //Increase count for each node
        count++;
        //Move to next node
        head = head->next;
    }

    //Return total number of digits
    return count;
}




void remove_pre_zeros(node **head)
{
    //Temporary pointer for deletion
    node *temp;

    //f list empty → nothing to do
    if(*head == NULL)
        return;

    //Loop while leading zeros exist
    while((*head)->data == 0 && (*head)->next != NULL)
    {
        //Store current node
        temp = *head;
        //Move head forward
        *head = (*head)->next;
        //Set new head previous to NULL
        (*head)->prev = NULL;
        //Delete old node
        free(temp);
    }   
}


