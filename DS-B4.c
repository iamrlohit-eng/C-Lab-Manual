#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    struct Node *left, *right;
};

struct Node* insert(struct Node *root, int key) {
    if (!root) {
        root = malloc(sizeof(struct Node));
        root->key = key;
        root->left = root->right = NULL;
        printf("Key %d inserted.\n", key);
    } else if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    else printf("Duplicate key ignored.\n");
    return root;
}

void inorder(struct Node *r) { if (r) { inorder(r->left); printf("%d ", r->key); inorder(r->right); } }
void preorder(struct Node *r) { if (r) { printf("%d ", r->key); preorder(r->left); preorder(r->right); } }
void postorder(struct Node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->key); } }

struct Node* search(struct Node *r, int key) {
    while (r && r->key != key) r = (key < r->key) ? r->left : r->right;
    return r;
}

int main() {
    struct Node *root = NULL;
    int ch, key;
    while (1) {
        printf("\n1.Insert 2.Inorder 3.Preorder 4.Postorder 5.Search 6.Exit: ");
        if (scanf("%d", &ch) != 1 || ch == 6) break;
        switch (ch) {
            case 1: printf("Enter key: "); scanf("%d", &key); root = insert(root, key); break;
            case 2: printf("Inorder: "); inorder(root); printf("\n"); break;
            case 3: printf("Preorder: "); preorder(root); printf("\n"); break;
            case 4: printf("Postorder: "); postorder(root); printf("\n"); break;
            case 5:
                printf("Enter key to search: "); scanf("%d", &key);
                printf(search(root, key) ? "Key %d found.\n" : "Key %d not found.\n", key);
                break;
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
