#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
} *top = NULL, *new, *temp;

void push(int value) {
    new = (struct node*)malloc(sizeof(struct node));
    if (new == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    new->data = value;
    new->next = top;
    top = new;
}

void pop() {
    if (top == NULL) {
        printf("Stack underflow\n");
        return;
    }
    printf("Popped value is %d\n", top->data);
    temp = top;
    top = top->next;
    free(temp);
}

void peek() {
    if (top == NULL) {
        printf("Stack is empty\n");
    } else {
        printf("The topmost element is %d\n", top->data);
    }
}

void display() {
    if (top == NULL) {
        printf("Stack is empty\n");
    } else {
        temp = top;
        printf("Stack elements: ");
        while (temp != NULL) {
            printf("%d ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main() {
    push(20);
    push(30);
    push(40);
    push(50);
    display();
    peek();
    pop();
    display();
    pop();
    display();

    return 0;
}
