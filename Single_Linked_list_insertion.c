#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};


struct node *head = NULL, *new = NULL, *temp = NULL, *prev = NULL;

int main()
{
    char ch = 'y';
    printf("--- Initial List Creation ---\n");
    while (ch == 'y' || ch == 'Y')
    {
        new = (struct node *)malloc(sizeof(struct node));
        if (new == NULL)
        {
            printf("Memory allocation failed. Exiting.\n");
            return 1;
        }

        printf("Enter data: ");
        scanf("%d", &new->data);
        new->next = NULL;
        count++;

        if (head == NULL)
        {
            head = new;
            temp = new;
        }
        else
        {
            temp->next = new;
            temp = new;
        }

        printf("Do you want to add one more node (y/n)? ");
        scanf(" %c", &ch);
    }

    int choice_main;
    int choice_op, position;

    while (1)
    {
        printf("\n--- Choose an operation ---\n");
        printf("1. Insertion\n");
        printf("2. Deletion\n");
        printf("3. Exit\n"); // Changed from 4 to 3 for Exit
        printf("Enter your choice: ");
        scanf("%d", &choice_main);

        if (choice_main == 1)
        {
            printf("\n--- Insertion Menu ---\n");
            printf("1. Insert at beginning\n");
            printf("2. Insert at a specific position\n");
            printf("3. Insert at end\n");
            printf("Enter your insertion choice: ");
            scanf("%d", &choice_op);

            new = (struct node *)malloc(sizeof(struct node));
            if (new == NULL)
            {
                printf("Memory allocation failed. Cannot insert.\n");
            }
            else
            {
                printf("Enter data for new node: ");
                scanf("%d", &new->data);
                new->next = NULL;

                if (choice_op == 1)
                {
                    new->next = head;
                    head = new;
                    printf("Node inserted successfully.\n");
                }
                else if (choice_op == 2)
                {
                    printf("Enter the position to insert at (1-based index): ");
                    scanf("%d", &position);

                    if (position < 1)
                    {
                        printf("Invalid position! Position must be at least 1.\n");
                        free(new);
                    }
                    else if (position == 1)
                    {
                        new->next = head;
                        head = new;
                        printf("Node inserted successfully.\n");
                    }
                    else
                    {
                        temp = head;
                        for (int i = 1; i < position - 1 && temp != NULL; i++)
                        {
                            temp = temp->next;
                        }

                        if (temp == NULL)
                        {
                            printf("Could not reach specified position. Position might be out of bounds.\n");
                            free(new);
                        }
                        else
                        {
                            new->next = temp->next;
                            temp->next = new;
                            printf("Node inserted successfully.\n");
                        }
                    }
                }
                else if (choice_op == 3)
                {
                    if (head == NULL)
                    {
                        head = new;
                    }
                    else
                    {
                        temp = head;
                        while (temp->next != NULL)
                        {
                            temp = temp->next;
                        }
                        temp->next = new;
                    }
                    printf("Node inserted successfully.\n");
                }
                else
                {
                    printf("Invalid insertion choice.\n");
                    free(new);
                }
            }
        }
        else if (choice_main == 2)
        {
            printf("\n--- Deletion Menu ---\n");
            printf("1. Delete from beginning\n");
            printf("2. Delete from a specific position\n");
            printf("3. Delete from end\n");
            printf("Enter your deletion choice: ");
            scanf("%d", &choice_op);

            if (head == NULL)
            {
                printf("List is empty. Nothing to delete.\n");
            }
            else
            {
                if (choice_op == 1)
                {
                    temp = head;
                    head = head->next;
                    free(temp);
                    printf("Node deleted successfully.\n");
                }
                else if (choice_op == 2)
                {
                    printf("Enter the position to delete (1-based index): ");
                    scanf("%d", &position);

                    if (position < 1)
                    {
                        printf("Invalid position! Position must be at least 1.\n");
                    }
                    else if (position == 1)
                    {
                        temp = head;
                        head = head->next;
                        free(temp);
                        printf("Node deleted successfully.\n");
                    }
                    else
                    {
                        temp = head;
                        prev = NULL;
                        for (int i = 1; i < position && temp != NULL; i++)
                        {
                            prev = temp;
                            temp = temp->next;
                        }

                        if (temp == NULL || prev == NULL)
                        {
                            printf("Could not reach specified position. Position might be out of bounds.\n");
                        }
                        else
                        {
                            prev->next = temp->next;
                            free(temp);
                            printf("Node deleted successfully.\n");
                        }
                    }
                }
                else if (choice_op == 3)
                {
                    if (head->next == NULL)
                    {
                        free(head);
                        head = NULL;
                    }
                    else
                    {
                        temp = head;
                        prev = NULL;
                        while (temp->next != NULL)
                        {
                            prev = temp;
                            temp = temp->next;
                        }
                        prev->next = NULL;
                        free(temp);
                    }
                    printf("Node deleted successfully.\n");
                }
                else
                {
                    printf("Invalid deletion choice.\n");
                }
            }
        }
        else if (choice_main == 3) // Changed from 4 to 3 for Exit
        {
            printf("Exiting program.\n");
            break;
        }
        else
        {
            printf("Invalid main choice. Please try again.\n");
        }
    }

    printf("\n--- Final Linked List ---\n");
    if (head == NULL)
    {
        printf("List is empty.\n");
    }
    else
    {
        printf("Linked List: ");
        temp = head;
        while (temp != NULL)
        {
            printf("%d ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }

    return 0;
}