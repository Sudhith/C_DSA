//Derivative/differentiate of polynomials
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
// Define the node structure
struct node {
    float coef;            // Coefficient
    unsigned int expo;            // Exponent
    struct node* next;
}*head, *newnode, *temp;

static int ct=0;

// Function to create a new node
void createNewNode(float coef, unsigned int expo) {
    newnode = (struct node*)malloc(sizeof(struct node));
    newnode->coef = coef;
    newnode->expo = expo;
    newnode->next = NULL;
    if (newnode->expo!=0)
       ct++;
	if (head == NULL) {
        head = temp = newnode;
    } 
	else {
		  temp->next = newnode;
          temp = newnode;
    }
}

// Display polynomial
void displayPoly(int n) {
	temp = head;
	int i=0;
    while (temp != NULL && i<n) {
        printf("%.2f*x^%lu + ", temp->coef, temp->expo);
        temp = temp->next;
        i++;
    }
    printf("NULL\n");
}

void differentiate() {
    temp =head;
    while (temp!= NULL){
    	if(temp->expo != 0) {
            temp->coef = temp->coef * temp->expo;
            temp->expo = temp->expo - 1;
        }
        temp = temp->next;
    } 
}

int evaluate(int x) {
    int result = 0;
    temp=head;
    int i=0;
    while (temp != NULL && i<ct) {
        result += temp->coef * pow(x, temp->expo);
        temp = temp->next;
        i++;
    }
    return result;
}

int main() {
    struct node* diffPoly = NULL;
    int i, n;
    float coef;
    unsigned int expo;
    printf("\nEnter the number of terms in polynomial:\n");
    scanf("%d", &n);
    for (i = 0 ; i<n ; i++){
      printf("Term %d - Coefficient and Exponent:  ", i + 1);
        scanf("%f %lu", &coef, &expo);
      createNewNode(coef, expo);  
	}
	
    printf("Original Polynomial:\n");
    displayPoly(n);
    printf("\nThe constant with no x value becomes zero\n");
    
    printf("\nPolynomial considered for differentiation is: \n");
    displayPoly(ct);
    
    differentiate();

    printf("\nAfter Differentiation:\n");
    displayPoly(ct);

    int x = 2; //assume
    int value = evaluate(x);
    printf("\nValue of derivative at x = %d: %d\n", x, value);

    return 0;
}

