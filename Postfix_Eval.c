#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

#define MAX 20

int stack[MAX];
int top = -1;

void pushInt(int num) {
    stack[++top] = num;
}

int popInt() {
    return stack[top--];
}

int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

int evaluatePostfix(char* postfix) {
    int i = 0, num;
    char token[20];

    while (postfix[i] != '\0') {
        if (postfix[i] == ' ') { // skip spaces
            i++;
            continue;
        }
        if (isdigit(postfix[i])) {
            int j = 0;
            while (isdigit(postfix[i])) {
                token[j++] = postfix[i++];
            }
            token[j] = '\0';
            num = atoi(token);
            pushInt(num);
        } 
        else if (isOperator(postfix[i])) {
            int b = popInt();
            int a = popInt();
            int result;

            switch (postfix[i]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                case '^': result = pow(a, b); break;
            }
            pushInt(result);
            i++;
        } 
        else {
            i++; // skip any unknown chars
        }
    }
    return stack[top];
}

int main() {
    char postfix[2 * MAX];

    printf("Enter postfix expression (space-separated): ");
    //fgets(postfix, sizeof(postfix), stdin);
     gets(postfix);
    int result = evaluatePostfix(postfix);
    printf("Evaluated result: %d\n", result);

    return 0;
}

