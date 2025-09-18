#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
    struct node *prev;
};

struct node *head = NULL, *new = NULL, *temp = NULL;

int main()
{
    char ch = 'y';
    
    printf("--- Initial List Creation (Doubly Linked List) ---\n");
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
        new->prev = NULL;

        if (head == NULL)
        {
            head = new;
            temp = new;
        }
        else
        {
            temp->next = new;
            new->prev = temp;
            temp = new;
        }

        printf("Do you want to add one more node (y/n)? ");
        scanf(" %c", &ch);
    }

    int choice_main;
    int choice_op;
    int position;

    while (1)
    {
        printf("\n--- Choose an operation ---\n");
        printf("1. Insertion\n");
        printf("2. Deletion\n");
        printf("3. Exit\n");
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
                new->prev = NULL;

                if (choice_op == 1)
                {
                    if (head != NULL)
                    {
                        head->prev = new;
                    } else {
                        temp = new; 
                    }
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
                        if (head != NULL) {
                            head->prev = new;
                        } else {
                            temp = new;
                        }
                        new->next = head;
                        head = new;
                        printf("Node inserted successfully.\n");
                    }
                    else
                    {
                        struct node *current_traverse = head;
                        for (int i = 1; i < position - 1 && current_traverse != NULL; i++)
                        {
                            current_traverse = current_traverse->next;
                        }

                        if (current_traverse == NULL)
                        {
                            printf("Could not reach specified position. Position might be out of bounds.\n");
                            free(new);
                        }
                        else
                        {
                            new->next = current_traverse->next;
                            new->prev = current_traverse;

                            if (current_traverse->next != NULL)
                            {
                                current_traverse->next->prev = new;
                            } else {
                                temp = new;
                            }
                            current_traverse->next = new;
                            printf("Node inserted successfully.\n");
                        }
                    }
                }
                else if (choice_op == 3)
                {
                    if (head == NULL)
                    {
                        head = new;
                        temp = new;
                    }
                    else
                    {
                        temp->next = new;
                        new->prev = temp;
                        temp = new;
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
                    struct node *node_to_delete = head;
                    head = head->next;
                    if (head != NULL)
                    {
                        head->prev = NULL;
                    } else {
                        temp = NULL; 
                    }
                    free(node_to_delete);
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
                        struct node *node_to_delete = head;
                        head = head->next;
                        if (head != NULL) {
                            head->prev = NULL;
                        } else {
                            temp = NULL;
                        }
                        free(node_to_delete);
                        printf("Node deleted successfully.\n");
                    }
                    else
                    {
                        struct node *node_to_delete = head;
                        for (int i = 1; i < position && node_to_delete != NULL; i++)
                        {
                            node_to_delete = node_to_delete->next;
                        }

                        if (node_to_delete == NULL)
                        {
                            printf("Could not reach specified position. Position might be out of bounds.\n");
                        }
                        else
                        {
                            node_to_delete->prev->next = node_to_delete->next;

                            if (node_to_delete->next != NULL)
                            {
                                node_to_delete->next->prev = node_to_delete->prev;
                            } else {
                                temp = node_to_delete->prev;
                            }
                            free(node_to_delete);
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
                        temp = NULL;
                    }
                    else
                    {
                        struct node *node_to_delete = temp;
                        temp = temp->prev;
                        temp->next = NULL;
                        free(node_to_delete);
                    }
                    printf("Node deleted successfully.\n");
                }
                else
                {
                    printf("Invalid deletion choice.\n");
                }
            }
        }
        else if (choice_main == 3)
        {
            printf("Exiting program.\n");
            break;
        }
        else
        {
            printf("Invalid main choice. Please try again.\n");
        }
    }

    printf("\n--- Final Linked List (Doubly Linked List) ---\n");
    if (head == NULL)
    {
        printf("List is empty.\n");
    }
    else
    {
        printf("Linked List (forward traversal): ");
        struct node *current_print = head;
        while (current_print != NULL)
        {
            printf("%d ", current_print->data);
            current_print = current_print->next;
        }
        printf("\n");

        if (temp != NULL)
        {
            printf("Linked List (reverse traversal): ");
            current_print = temp;
            while (current_print != NULL)
            {
                printf("%d ", current_print->data);
                current_print = current_print->prev;
            }
            printf("\n");
        }
    }

    return 0;
}