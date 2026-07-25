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
//insert at beginning..
void insertatbeg(int value)
{
    struct node *newnode=createnode(value);
    struct node *temp;
    if(head==NULL)
    {
        temp=head=newnode;
    }
    else
    {
        newnode->next=head;
        head->prev=newnode;
        head=newnode;
    }
    printf("%d inserted at begin.\n", value);
}
//insert at end..
void insertatend(int value)
{
    struct node *newnode=createnode(value);
    struct node *temp;
    if(head==NULL)
    {
        head=newnode;
    }
    else
    {
        while(temp->next!=NULL)
        {
            temp=head;
            temp=temp->next;
            temp->next=newnode;
            newnode->prev=temp;
            temp=newnode;
        }
    }
    printf("%d inserted at ending.\n", value);
}
//insert at specific position
void insertatposition(int value, int position)
{
    if(position==1)
    {
        insertatbeg(value);
        return;
    }
    struct node *newnode=createnode(value);
    struct node *temp=head;

    for(int i=0; i<position-1 && temp!=0; i++)
       temp=temp->next;

    if(temp==NULL)
    {
        printf("position out of range..\n");
    }
    else
    {
        newnode->next=temp->next;
        newnode->prev=temp;
        temp->next=newnode;
        newnode->next->prev=newnode;
    }
    printf("%d value insert in position %d.\n", value, position);
}
//delete at beginning..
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
//delete at ending
void deleteatend()
{
    if(head==NULL)
    {
        printf("list is empty..");
    }
    else
    {
        struct node *temp=head;
        if(temp->next==NULL)
        {
            printf("%d deleted from end.\n", temp->data);
            free(temp);
            head=NULL;
        }
        else
        {
            while(temp->next!=NULL)
            {
                temp=temp->next;
                printf("%d deleted from end.\n", temp->data);
                temp->prev->next=NULL;
                free(temp);
            }
        }
    }
}
//delete at specific position
void deleteatposition(int position)
{
    int i=1;
    struct node *temp=head;
    while(i<position)
    {
        temp=temp->next;
        i++;
    }
    temp->next->prev=temp->next;
    temp->prev->next=temp->prev;
    printf("%d deleted at position.\n", position);
}
//display
void display()
{
    if(head==NULL)
    {
        printf("list is empty..\n");
    }
    else
    {
        struct node *temp=head;
        printf("Doubly linked list:");
        while(temp!=NULL)
        {
            printf("%d", temp->data);
            temp=temp->next;
        }
    }
    printf("\n");
}

int main() {
    int choice, value, pos;
    while (1) {
        printf("\n--- Doubly Linked List Menu ---\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete from Beginning\n");
        printf("5. Delete from End\n");
        printf("6. Delete from Position\n");
        printf("7. Display\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertatbeg(value);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insertatend(value);
                break;
            case 3:
                printf("Enter value and position: ");
                scanf("%d %d", &value, &pos);
                insertatposition(value, pos);
                break;
            case 4:
                deleteatbeg();
                break;
            case 5:
                deleteatend();
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteatposition(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
