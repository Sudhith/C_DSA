#include <stdio.h>
#define MAX 25

int top = -1;

void push(int stack[], int value) {
    if (top == MAX - 1) {
        printf("Stack is full\n");
    } else {
        stack[++top] = value;
        printf("%d pushed to stack\n", value);
    }
}

void pop(int stack[]) {
    if (top == -1) {
        printf("Stack is empty\n");
    } else {
        int popval = stack[top--];
        printf("Popped value is: %d\n", popval);
    }
}

void peek(int stack[]) {
    if (top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Top element is: %d\n", stack[top]);
    }
}

void display(int stack[]) {
    if (top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Stack elements: ");
        for (int i = 0; i <= top; i++) {
            printf("%d ", stack[i]);
        }
        printf("\n");
    }
}

int main() {
    int stack[MAX];
    int ch, value;

    while (1) {
        printf("\n----- STACK MENU -----\n");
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
                push(stack, value);
                break;
            case 2:
                pop(stack);
                break;
            case 3:
                peek(stack);
                break;
            case 4:
                display(stack);
                break;
            case 5:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

