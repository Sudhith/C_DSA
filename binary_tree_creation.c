#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node
{
    char data[3];
    struct node *left;
    struct node *right;
}*root = NULL;

struct node* read()
{
    char value[3];
    struct node *new;
    printf("Enter the data to be inserted (-1 no node) \n");
    scanf("%s",&value);
    if(strcmp(value , "-1") == 0) 
    {
        return NULL;
    }
    else
    {
        new = (struct node*)malloc(sizeof(struct node));
        strcpy(new->data,value);

        printf("Enter the data for left child of %s ",value);
        new->left = read();

        printf("Enter the data for right child of %s ", value);
        new->right = read(); 
        return new;
    }
}
void inorder(struct node *root) 
{
   if (root != NULL) 
   {
      inorder(root->left);
      printf("%s ", root->data);
      inorder(root->right);
   }
}
void preorder(struct node *root) 
{
   if (root != NULL) 
   {
      printf("%s ", root->data);
      preorder(root->left);
      preorder(root->right);
   }
}
void postorder(struct node *root)
{
    if (root != NULL) 
    {
        postorder(root->left);
        postorder(root->right);
        printf("%s ", root->data);
    }
}

int main()
{
    root = read();
    printf("The tree in inorder is : \n");
    inorder(root);

    printf("\nThe tree in preorder is : \n");
    preorder(root);

    printf("\nThe tree in postorder is : \n");
    postorder(root);
    return 0;

}