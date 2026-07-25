#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};
struct node *head=NULL;
struct node *createnode(int value)
{
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    newnode->data=value;
    newnode->prev=NULL;
    newnode->next=NULL;
    return newnode;
}
void insertion(int value)
{
    struct node *newnode=createnode(value);
    struct node *temp;
    if(head==NULL)
    {
        head=temp=newnode;
    }
    else
    {
        newnode->next=head;
        head->prev=newnode;
        head=newnode;
    }
    printf("%d inserted at begin.\n", value);
}
void deleteatbeg()
{
    struct node *temp;
    if(head==NULL)
    {
        printf("list is empty...");
    }
    else
    {
        temp=head;
        head=head->next;
        head->prev=NULL;
        free(temp);
    }
    printf("%d deleted data from beginning.\n", temp->data);
}
void display()
{
    if(head==NULL)
    {
        printf("list is empty..\n");
    }
    else
    {
        struct node *temp=head;
        while(temp!=NULL)
        {
            printf("%d", temp->data);
            temp=temp->next;
        }
    }
    printf("\n");
}

int main()
{
    int value,choice,position;
    while(1)
    {
        printf("----menu of Doubly circular linked list-----.\n");
        printf("1.insertion at beginning.\n");
        printf("2.deletion at beginning.\n");
        printf("3.displaying the function.\n");
        printf("4.Exit from the loop.\n");
        printf("enter your choice:");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
            printf("enter the value of data:");
            scanf("%d", &value);
            insertion(value);
            break;

            case 2:
            deleteatbeg();
            break;

            case 3:
            display();
            break;

            case 4:
            exit(0);

            default:
            printf("Invalid option!.");

        }
    }


    return 0;
}