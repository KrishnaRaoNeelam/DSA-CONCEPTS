#include<stdio.h>
#include<stdlib.h>
#define N 5

int queue[N];
int front=-1, rear=-1;

void enque(int x)
{
    if(front==-1 && rear==-1)
    {
        front=rear=0;
        queue[rear]=x;
    }
    else if((rear+1)%N==front)
    {
        printf("Queue if full");
    }
    else
    {
        rear=(rear+1)%N;
        queue[rear]=x;
    }
}

void deque()
{
    if(front==-1 && rear==-1)
    {
        printf("queue is empty..");
    }
    else if(front==rear)
    {
        printf("deleted from front %d", queue[front]);
        front=rear=-1;
    }
    else
    {
        printf("deleted from front %d", queue[front]);
        front=(front+1)%N;
    }
}

void display()
{
    int i=front;
    printf("deque elements...\n");
    if(front==-1 && rear==-1)
    {
        printf("queue is empty..");
    }
    else{

    while(i!=rear)
    {
        printf("%d", queue[i]);
        i=(i+1)%N;
    }
    printf("%d", queue[rear]);
}
}

void peek()
{
    if(front==-1 && rear==-1)
    {
        printf("queue is empty..\n");
    }
    else
    {
        printf("peek element in this queue %d\n", queue[front]);
    }
}

int main()
{
    int choice, value;
    while(1)
    {
        printf("1.enque..\n");
        printf("2.deque..\n");
        printf("3.display..\n");
        printf("4.peek..\n");
        printf("5.exit..\n");
        printf("enter the choice you want!:");
        scanf("%d", &choice);
    
    switch(choice)
    {
        case 1:
        printf("enter the value:");
        scanf("%d", &value);
        enque(value);
        break;

        case 2:
        deque();
        break;
        
        case 3:
        display();
        break;

        case 4:
        peek();
        break;

        case 5:
        printf("exiting...");
        exit(0);

        default:
        printf("Invalid choice! ");

    }
}


    return 0;
}