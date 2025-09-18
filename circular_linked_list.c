#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *next;
};

// Global head pointer
struct node *head = NULL;
static int count = 0;

void display()
{
    struct node *temp = head;
    if (head == NULL)
    {
        printf("List is empty.\n");
        return;
    }
    printf("\nCircular Linked List: ");
    do
    {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

int countNodes()
{
    if (head == NULL)
    {
        return 0;
    }
    int count = 0;
    struct node *temp = head;
    do
    {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

void insertAtBeginning()
{
    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    if (new_node == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("Enter data: ");
    scanf("%d", &new_node->data);
    
    if (head == NULL)
    {
        head = new_node;
        new_node->next = head;
    }
    else
    {
        struct node *temp = head;
        while (temp->next != head)
        {
            temp = temp->next;
        }
        temp->next = new_node;
        new_node->next = head;
        head = new_node;
    }
    printf("Node inserted at the beginning.\n");
    display();
}

void insertAtEnding()
{
    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    if (new_node == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("Enter the data: ");
    scanf("%d", &new_node->data);
    
    if (head == NULL)
    {
        head = new_node;
        new_node->next = head;
    }
    else
    {
        struct node *temp = head;
        while (temp->next != head)
        {
            temp = temp->next;
        }
        temp->next = new_node;
        new_node->next = head;
    }
    printf("Node inserted at the end.\n");
    display();
}

void insertAtPosition()
{
    int pos, i;
    int nodeCount = countNodes();
    printf("Enter the position to insert (1 to %d): ", nodeCount + 1);
    scanf("%d", &pos);

    if (pos < 1 || pos > nodeCount + 1)
    {
        printf("Invalid position.\n");
        return;
    }
    
    if (pos == 1)
    {
        insertAtBeginning();
        return;
    }
    
    if (pos == nodeCount + 1)
    {
        insertAtEnding();
        return;
    }

    struct node *new_node = (struct node*)malloc(sizeof(struct node));
    if (new_node == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("Enter the data: ");
    scanf("%d", &new_node->data);
    
    struct node *temp = head;
    for (i = 1; i < pos - 1; i++)
    {
        temp = temp->next;
    }
    new_node->next = temp->next;
    temp->next = new_node;
    
    printf("Node inserted at position %d.\n", pos);
    display();
}

int main()
{
    char ch = 'y';
    struct node *temp = NULL;

    while (ch == 'y' || ch == 'Y')
    {
        struct node *new_node = (struct node*)malloc(sizeof(struct node));
        if (new_node == NULL)
        {
            printf("Memory allocation Failed\n");
            return 1;
        }
        printf("Enter the data: ");
        scanf("%d", &new_node->data);
        new_node->next = NULL;

        if (head == NULL)
        {
            head = new_node;
            new_node->next = head;
            temp = head;
        }
        else
        {
            temp->next = new_node;
            new_node->next = head;
            temp = new_node;
        }
        
        printf("Add more nodes? (y/n): ");
        scanf(" %c", &ch);
    }
    
    display();

    int ch_m, ch_opt;
    while (1)
    {
        printf("\n\nMAIN MENU:\n");
        printf("1. Insertion \n");
        printf("2. Exit \n");
        printf("ENTER YOUR CHOICE: ");
        scanf("%d", &ch_m);

        if (ch_m == 1)
        {
            printf("\nINSERTION MENU:\n");
            printf("1. Insert at beginning\n");
            printf("2. Insert at a position\n");
            printf("3. Insert at ending\n");
            printf("ENTER YOUR CHOICE: ");
            scanf("%d", &ch_opt);
            
            if (ch_opt == 1)
            {
                insertAtBeginning();
            }
            else if (ch_opt == 2)
            {
                insertAtPosition();
            }
            else if (ch_opt == 3)
            {
                insertAtEnding();
            }
            else
            {
                printf("Invalid choice.\n");
            }
        }
        else if (ch_m == 2)
        {
            exit(0);
        }
        else
        {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}