/*
 SIMPLE AUTOCOMPLETE USING TREES (BST) — TERMINAL VERSION
 ---------------------------------------------------------
 This program builds a binary search tree from a file (words.txt),
 takes a category and a prefix from user input, and prints 
 suggestions that start with that prefix.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 256
#define MAX_RESULTS 10

typedef struct Node {
    char *word;
    struct Node *left, *right;
} Node;

typedef struct Category {
    char *name;
    Node *root;
    struct Category *next;
} Category;

Node* newNode(const char *w) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->word = strdup(w);
    n->left = n->right = NULL;
    return n;
}

Node* insertNode(Node *root, const char *w) {
    if (!root) return newNode(w);
    int cmp = strcmp(w, root->word);
    if (cmp < 0) root->left = insertNode(root->left, w);
    else if (cmp > 0) root->right = insertNode(root->right, w);
    return root;
}

Category* findOrCreateCategory(Category **head, const char *name) {
    Category *cur = *head;
    while (cur) {
        if (strcmp(cur->name, name) == 0) return cur;
        cur = cur->next;
    }
    Category *c = (Category*)malloc(sizeof(Category));
    c->name = strdup(name);
    c->root = NULL;
    c->next = *head;
    *head = c;
    return c;
}

void toLowerInplace(char *s) {
    for (char *p = s; *p; ++p) *p = tolower((unsigned char)*p);
}

int startsWith(const char *word, const char *prefix) {
    return strncmp(word, prefix, strlen(prefix)) == 0;
}

void collectMatches(Node *root, const char *prefix, char **out, int *count) {
    if (!root || *count >= MAX_RESULTS) return;
    collectMatches(root->left, prefix, out, count);
    if (*count >= MAX_RESULTS) return;
    if (startsWith(root->word, prefix)) out[(*count)++] = root->word;
    collectMatches(root->right, prefix, out, count);
}

void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root->word);
    free(root);
}

void freeCategories(Category *head) {
    while (head) {
        Category *n = head->next;
        freeTree(head->root);
        free(head->name);
        free(head);
        head = n;
    }
}

int main() {
    FILE *f = fopen("words.txt", "r");
    if (!f) {
        printf("Error: words.txt not found.\n");
        return 1;
    }

    Category *categories = NULL;
    char line[MAX_LINE];

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!strchr(line, '|')) continue;
        char *cat = strtok(line, "|");
        char *word = strtok(NULL, "|");
        toLowerInplace(cat); toLowerInplace(word);
        Category *c = findOrCreateCategory(&categories, cat);
        c->root = insertNode(c->root, word);
    }
    fclose(f);

    char category[64], prefix[64];
    printf("Enter category (fruits, countries, animals, vehicles): ");
    scanf("%s", category);
    printf("Enter prefix: ");
    scanf("%s", prefix);

    toLowerInplace(category);
    toLowerInplace(prefix);

    Category *cur = categories;
    Node *root = NULL;
    while (cur) {
        if (strcmp(cur->name, category) == 0) { root = cur->root; break; }
        cur = cur->next;
    }

    if (!root) {
        printf("Category not found.\n");
        freeCategories(categories);
        return 0;
    }

    char *results[MAX_RESULTS];
    int count = 0;
    collectMatches(root, prefix, results, &count);

    printf("\nSuggestions:\n");
    if (count == 0) printf("No words found starting with '%s'\n", prefix);
    for (int i = 0; i < count; i++) printf("  %d. %s\n", i + 1, results[i]);

    freeCategories(categories);
    return 0;
}
