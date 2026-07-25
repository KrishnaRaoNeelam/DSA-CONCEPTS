#include<stdio.h>
#define MAX 100

void display(int arr[], int n)
{
    int i;
    if(n==0)
    {
        printf("array is empty.\n");
        return;
    }
    printf("Array elements:");
    for(i=0; i<n; i++)
    {
        printf("%d", arr[i]);
    }
    printf("\n");
}

int insert(int arr[], int n)
{
    int position,value,i;
    printf("enter position to insert (1 to %d):", n+1);
    scanf("%d",&position);

    if(position<1 || position>n+1)
    {
        printf("Invalid position!\n");
        return n;
    }
    printf("enter value to insert:");
    scanf("%d", &value);

    //shifts elements to the right
    for(i=n; i>position; i--)
    {
        arr[i]=arr[i-1];
    }
    arr[position-1]=value;
    n++;

    printf("Element inserted successfully.\n");
    return n;
}

int deleteing(int arr[], int n)
{
    int position,i;

    if(n==0)
    {
        printf("Array is empty.nothing to delete.\n");
        return n;
    }
    printf("Enter position to delete(1 to %d):",n);
    scanf("%d", &position);

    if(position<1 || position>n)
    {
        printf("Invalid position\n");
        return n;
    }
    //shifts elements to the left..
    for(i=position-1; i<n; i++)
    {
        arr[i]=arr[i+1];
    }
    n--;
    printf("element deleted successfully.\n");
    return n;
}

int main()
{
    int arr[MAX];
    int n, choice;

    printf("Enter initial array size:");
    scanf("%d", &n);

    printf("Enter %d elements.\n", n);
    for(int i=0; i<n; i++)
    {
        scanf("%d", &arr[i]);
    }

    while(1)
    {
        printf("\n----menu----\n");
        printf("1.Insert\n");
        printf("2.Delete\n");
        printf("3.display\n");
        printf("4.exit\n");
        printf("Enter your choice:");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
            n=insert(arr,n);
            break;

            case 2:
            n=deleteing(arr,n);
            break;

            case 3:
            display(arr,n);
            break;

            case 4:
            printf("Exiting...\n");
            break;

            default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}