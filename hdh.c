#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* top = NULL; 

void push(struct Node** topRef, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->data = value;
    newNode->next = *topRef;
    *topRef = newNode;
    printf("%d pushed to stack\n", value);
}

void pop(struct Node** topRef) {
    if (*topRef == NULL) {
        printf("Stack is empty\n");
        return;
    }
    struct Node* temp = *topRef;
    int popval = temp->data;
    *topRef = temp->next;
    free(temp);
    printf("Popped value is: %d\n", popval);
}

void peek(struct Node* topRef) {
    if (topRef == NULL) {
        printf("Stack is empty\n");
    } else {
        printf("Top element is: %d\n", topRef->data);
    }
}

void display(struct Node* topRef) {
    if (topRef == NULL) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements: ");
    struct Node* temp = topRef;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int ch, value;

    while (1) {
        printf("\n----- STACK MENU (Linked List) -----\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter the value you want to push: ");
                scanf("%d", &value);
                push(&top, value);
                break;
            case 2:
                pop(&top);
                break;
            case 3:
                peek(top);
                break;
            case 4:
                display(top);
                break;
            case 5:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
