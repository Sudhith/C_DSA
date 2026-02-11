#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define structure
struct node {
    int exponent;
    int coef;   // coefficient as integer
    struct node* next;
} *head = NULL, *temp = NULL, *new = NULL;

// Function to create polynomial with n terms
void createPolynomial(int n) {
    for (int i = 0; i < n; i++) {
        new = (struct node*)malloc(sizeof(struct node));
        printf("Enter coefficient for term %d: ", i + 1);
        scanf("%d", &new->coef);
        new->exponent = n - i - 1;   // highest power first
        new->next = NULL;

        if (head == NULL) {
            head = new;
        } else {
            temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = new;
        }
    }
}

// Function to display polynomial
void displayPolynomial() {
    temp = head;
    while (temp != NULL) {
        if (temp->exponent != 0)
            printf("%dx^%d", temp->coef, temp->exponent);
        else
            printf("%d", temp->coef);

        temp = temp->next;
        if (temp != NULL) printf(" + ");
    }
    printf("\n");
}

// Function to evaluate polynomial at x
int evaluatePolynomial(int x) {
    int result = 0;
    temp = head;
    while (temp != NULL) {
        result += temp->coef * (int)pow(x, temp->exponent);
        temp = temp->next;
    }
    return result;
}

// Function to free memory
void freePolynomial() {
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    head = NULL;
}

int main() {
    int n, x, value;

    printf("How many terms does the polynomial have? ");
    scanf("%d", &n);

    createPolynomial(n);

    printf("Polynomial: ");
    displayPolynomial();

    printf("Enter value of x: ");
    scanf("%d", &x);

    value = evaluatePolynomial(x);
    printf("f(%d) = %d\n", x, value);

    freePolynomial();

    return 0;
}
