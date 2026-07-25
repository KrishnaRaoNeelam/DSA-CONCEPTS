#include<stdio.h>
#define SIZE 5 // maximum size of the queue

int queue[SIZE];
int front = -1, rear = -1;

// check if the queue is full
int isfull()
{
    return ((front == 0 && rear == SIZE - 1) || (front == rear + 1));
}

// check if the queue is empty
int isempty()
{
    return (front == -1);
}

// insert element in the queue
void insert(int value)
{
    if (isfull())
    {
        printf("Queue is full.. can't insert a value.\n");
    }
    else
    {
        if (front == -1)  // inserting first element
            front = 0;

        rear = (rear + 1) % SIZE;
        queue[rear] = value;
        printf("%d inserted into the queue..\n", value);
    }
}

// delete element from the queue
void deletes()
{
    if (isempty())
    {
        printf("Queue is empty! can't delete..\n");
    }
    else
    {
        printf("%d deleted from queue\n", queue[front]);

        if (front == rear) // only one element left
            front = rear = -1;
        else
            front = (front + 1) % SIZE;
    }
}

// display elements in queue
void display()
{
    if (isempty())
    {
        printf("Queue is empty..\n");
    }
    else
    {
        int i = front;
        printf("Queue elements: ");
        while (1)
        {
            printf("%d ", queue[i]);
            if (i == rear)
                break;
            i = (i + 1) % SIZE;
        }
        printf("\n");
    }
}

// main function
int main()
{
    int choice, value;

    do
    {
        printf("\n--- Circular Queue Menu ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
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
            printf("Exiting program..\n");
            break;
        default:
            printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
