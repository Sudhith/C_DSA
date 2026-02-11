#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
int stack[MAX];
int top = -1;

// Push function
void push(int val) {
    stack[++top] = val;
}

// Pop function
int pop() {
    return stack[top--];
}

// Function to evaluate postfix expression with multi-digit numbers
int evaluatePostfix(char* postfix) {
    char* postfixPart = strtok(postfix, " ");  // split by space

    while (postfixPart != NULL) {
        // If operand (number), push to stack
        if (isdigit(postfixPart[0])) {
            push(atoi(postfixPart));   // convert string to int
        }
        // If operator, pop two operands and apply
        else {
            int val2 = pop();
            int val1 = pop();

            switch (postfixPart[0]) {
                case '+': push(val1 + val2); break;
                case '-': push(val1 - val2); break;
                case '*': push(val1 * val2); break;
                case '/': push(val1 / val2); break;
                case '^': {
                    int result = 1;
                    for (int j = 0; j < val2; j++) result *= val1;
                    push(result);
                    break;
                }
                default:
                    printf("Invalid operator: %s\n", postfixPart);
                    exit(1);
            }
        }

        postfixPart = strtok(NULL, " ");  // move to next part
    }

    return pop(); // final result
}

int main() {
    char postfix[MAX];

    printf("Enter a postfix expression (with spaces between tokens): ");
    gets(postfix);

    // remove newline if present
    postfix[strcspn(postfix, "\n")] = '\0';

    int result = evaluatePostfix(postfix);
    printf("Result = %d\n", result);

    return 0;
}
