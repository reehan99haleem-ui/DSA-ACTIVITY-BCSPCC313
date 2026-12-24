 
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
} Node;

Node* insert(Node* root, int key) {
    Node *ptr = root, *parent = NULL;

    while (ptr != NULL) {
        if (key == ptr->data) return root;
        parent = ptr;

        if (key < ptr->data) {
            if (!ptr->lthread) ptr = ptr->left;
            else break;
        } else {
            if (!ptr->rthread) ptr = ptr->right;
            else break;
        }
    }

    Node* temp = malloc(sizeof(Node));
    temp->data = key;
    temp->lthread = temp->rthread = 1;

    if (parent == NULL) {
        temp->left = temp->right = NULL;
        return temp;
    }

    if (key < parent->data) {
        temp->left = parent->left;
        temp->right = parent;
        parent->left = temp;
        parent->lthread = 0;
    } else {
        temp->right = parent->right;
        temp->left = parent;
        parent->right = temp;
        parent->rthread = 0;
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL) return;

    Node* current = root;

    while (!current->lthread)
        current = current->left;

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->rthread)
            current = current->right;
        else {
            current = current->right;
            while (current != NULL && !current->lthread)
                current = current->left;
        }
    }
}

int main() {
    Node* root = NULL;
    int n, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter tree elements:\n");

    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("Inorder Traversal of Threaded Binary Tree: ");
    inorder(root);

    return 0;
}
