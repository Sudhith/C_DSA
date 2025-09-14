#include<stdio.h>
#include<string.h>
#define MAX 20

int top = -1;
int stack[MAX];

void push(char c)
{
    if(top == MAX -1)
    {
        printf("Stack overflow");
    }
    else
    {
        stack[++top] = c;
    }
}

void pop()
{
    if(top == -1)
    {
        printf("Stack underflow");
    }
    else
    {
        printf("Popped element is %c ",stack[top--]);
    }
}

int main()
{
    int i;
    char st[20];
    printf("Enter the string");
    gets(st);
    while(st[i] != '\0')
    {
		push(st[i]);
		i++;
	}
	
	while(top != -1)
    {
		pop();
	}
}
