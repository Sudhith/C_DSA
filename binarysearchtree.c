#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left;
    struct node *right;
};
 struct node* root = NULL;

struct node* createNode(int value) {
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct node* insert(struct node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    }
    
    return root;
}

struct node* search(struct node* root, int value) 
{
    if (root == NULL || root->data == value) {
        return root;
    }
    if (value > root->data) {
        return search(root->right, value);
    }

    else 
    {
        return search(root->left, value);
    }
}

    
// In-order traversal
void inorder(struct node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}


int main() {
   

    // --- Insertion ---
    while(1) {
        int choice, value;
        printf("1. Insert\n2. Stop Insertion\nEnter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter value to insert: ");
            scanf("%d", &value);
            root = insert(root, value);
        } else {
            break;
        }
    }
   
    printf("In-order traversal of the BST: ");
    inorder(root);
    printf("\n\n");

    // --- Search ---
    int search_val;
    printf("Enter value to search: ");
    scanf("%d", &search_val);
    struct node* found_node = search(root, search_val);
    if (found_node) {
        printf("Value %d found in the tree.\n", search_val);
    } else {
        printf("Value %d not found in the tree.\n", search_val);
    }

    return 0;
}
