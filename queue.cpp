#include<stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

void insert(int value)
{
    if(rear == MAX - 1)
    {
        printf("Queue Overflow!\n");
    }
    else {
        if(front == -1) front = 0;
        queue[++rear] = value;
        printf("%d inserted.\n", value);
    }
}

void deletes()
{
    if(front == -1 || front > rear)
    {
        printf("Queue Underflow!\n");
    }
    else {
        printf("%d deleted.\n", queue[front++]);
    }
}

void display()
{
    if(front == -1 || front > rear)
    {
        printf("Queue is empty.\n");
    }
    else {
        printf("Queue: ");
        for(int i = front; i <= rear; i++)
            printf("%d ", queue[i]);
        printf("\n");
    }
}

void isempty()
{
    if(front == -1 || front > rear)
        printf("Queue is empty.\n");
    else
        printf("Queue is not empty.\n");
}

void isfull()
{
    if(rear == MAX - 1)
        printf("Queue is full.\n");
    else
        printf("Queue is not full.\n");
}

int main()
{
    int choice, value;
    while(1)
    {
        printf("\n1.Insert  2.Delete  3.Display  4.isEmpty  5.isFull  6.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                deletes();
                break;

            case 3:
                display();
                break;

            case 4:
                isempty();
                break;

            case 5:
                isfull();
                break;

            default:
                printf("Invalid choice!\n");
        } 
    } 
}
