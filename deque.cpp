#include <stdio.h>
#include <stdlib.h>
#define N 5

int deque[N];
int front = -1, rear = -1;

void EnqueFront(int x)
{
    if ((front == 0 && rear == N - 1) || (front == rear + 1))
        printf("Queue is full\n");
    else if (front == -1 && rear == -1)
    {
        front = rear = 0;
        deque[front] = x;
    }
    else if (front == 0)
    {
        front = N - 1;
        deque[front] = x;
    }
    else
    {
        front--;
        deque[front] = x;
    }
}

void EnqueRear(int x)
{
    if ((front == 0 && rear == N - 1) || (front == rear + 1))
        printf("Queue is full\n");
    else if (front == -1 && rear == -1)
    {
        front = rear = 0;
        deque[rear] = x;
    }
    else if (rear == N - 1)
    {
        rear = 0;
        deque[rear] = x;
    }
    else
    {
        rear++;
        deque[rear] = x;
    }
}

void dequeFront()
{
    if (front == -1 && rear == -1)
        printf("Queue is empty\n");
    else if (front == rear)
    {
        printf("Deleted from front: %d\n", deque[front]);
        front = rear = -1;
    }
    else if (front == N - 1)
    {
        printf("Deleted from front: %d\n", deque[front]);
        front = 0;
    }
    else
    {
        printf("Deleted from front: %d\n", deque[front]);
        front++;
    }
}

void dequeRear()
{
    if (front == -1 && rear == -1)
        printf("Queue is empty\n");
    else if (front == rear)
    {
        printf("Deleted from rear: %d\n", deque[rear]);
        front = rear = -1;
    }
    else if (rear == 0)
    {
        printf("Deleted from rear: %d\n", deque[rear]);
        rear = N - 1;
    }
    else
    {
        printf("Deleted from rear: %d\n", deque[rear]);
        rear--;
    }
}

void display()
{
    if (front == -1 && rear == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    int i = front;
    printf("Deque elements: ");
    while (i != rear)
    {
        printf("%d ", deque[i]);
        i = (i + 1) % N;
    }
    printf("%d\n", deque[rear]);
}

void getfront()
{
    if (front == -1 && rear == -1)
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", deque[front]);
}

void getrear()
{
    if (front == -1 && rear == -1)
        printf("Queue is empty\n");
    else
        printf("Rear element: %d\n", deque[rear]);
}

int main()
{
    int choice, value;

    while (1)
    {
        printf("\n--- Double Ended Queue (DEQUE) Menu ---\n");
        printf("1. Enqueue Front\n");
        printf("2. Enqueue Rear\n");
        printf("3. Dequeue Front\n");
        printf("4. Dequeue Rear\n");
        printf("5. Display\n");
        printf("6. Get Front Element\n");
        printf("7. Get Rear Element\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value to insert at front: ");
            scanf("%d", &value);
            EnqueFront(value);
            break;
        case 2:
            printf("Enter value to insert at rear: ");
            scanf("%d", &value);
            EnqueRear(value);
            break;
        case 3:
            dequeFront();
            break;
        case 4:
            dequeRear();
            break;
        case 5:
            display();
            break;
        case 6:
            getfront();
            break;
        case 7:
            getrear();
            break;
        case 8:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
