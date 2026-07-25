#include <stdio.h>
#include <stdlib.h>

// Define structure for node
struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

// Function to create a new node
struct Node* createNode(int value) {
    struct Node *newnode = (struct Node*)malloc(sizeof(struct Node));
    newnode->data = value;
    newnode->next = NULL;
    return newnode;
}

// Insert at beginningg
void insertAtBeginning(int value) {
    struct Node *newnode = createNode(value);
    newnode->next = head;
    head = newnode;
    printf("%d inserted at beginning.\n", value);
}

// Insert at end
void insertAtEnd(int value) {
    struct Node *newnode = createNode(value);
    if (head == NULL)
        head = newnode;
    else {
        struct Node *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newnode;
    }
    printf("%d inserted at end.\n", value);
}

// Insert at specific position
void insertAtPosition(int value, int pos) {
    struct Node *newnode = createNode(value);
    if (pos == 1) {
        newnode->next = head;
        head = newnode;
        printf("%d inserted at position %d.\n", value, pos);
        return;
    }
    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL)
        printf("Invalid position.\n");
    else {
        newnode->next = temp->next;
        temp->next = newnode;
        printf("%d inserted at position %d.\n", value, pos);
    }
}

// Delete from beginning
void deleteAtBeginning() {
    if (head == NULL)
        printf("List is empty.\n");
    else {
        struct Node *temp = head;
        head = head->next;
        printf("%d deleted from beginning.\n", temp->data);
        free(temp);
    }
}

// Delete from end
void deleteAtEnd() {
    if (head == NULL)
        printf("List is empty.\n");
    else if (head->next == NULL) {
        printf("%d deleted from end.\n", head->data);
        free(head);
        head = NULL;
    } else {
        struct Node *temp = head, *prev = NULL;
        while (temp->next != NULL) {
            prev = temp;
            temp = temp->next;
        }
        printf("%d deleted from end.\n", temp->data);
        prev->next = NULL;
        free(temp);
    }
}

// Delete at specific position
void deleteAtPosition(int pos) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node *temp = head, *prev = NULL;
    if (pos == 1) {
        head = head->next;
        printf("%d deleted from position %d.\n", temp->data, pos);
        free(temp);
        return;
    }
    for (int i = 1; i < pos && temp != NULL; i++) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
        printf("Invalid position.\n");
    else {
        prev->next = temp->next;
        printf("%d deleted from position %d.\n", temp->data, pos);
        free(temp);
    }
}

// Display linked list
void display() {
    struct Node *temp = head;
    if (head == NULL)
        printf("List is empty.\n");
    else {
        printf("Linked List: ");
        while (temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

// Main function
int main() {
    int choice, value, pos;

    while (1) {
        printf("\n--- Singly Linked List Menu ---\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Delete at Beginning\n");
        printf("5. Delete at End\n");
        printf("6. Delete at Position\n");
        printf("7. Display\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            insertAtBeginning(value);
            break;
        case 2:
            printf("Enter value: ");
            scanf("%d", &value);
            insertAtEnd(value);
            break;
        case 3:
            printf("Enter value and position: ");
            scanf("%d %d", &value, &pos);
            insertAtPosition(value, pos);
            break;
        case 4:
            deleteAtBeginning();
            break;
        case 5:
            deleteAtEnd();
            break;
        case 6:
            printf("Enter position: ");
            scanf("%d", &pos);
            deleteAtPosition(pos);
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
