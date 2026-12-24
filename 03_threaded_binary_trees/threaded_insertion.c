 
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
        parent->lthread = 0;
        parent->left = temp;
    } else {
        temp->right = parent->right;
        temp->left = parent;
        parent->rthread = 0;
        parent->right = temp;
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL) return;

    Node* ptr = root;

    while (!ptr->lthread)
        ptr = ptr->left;

    while (ptr != NULL) {
        printf("%d ", ptr->data);

        if (ptr->rthread)
            ptr = ptr->right;
        else {
            ptr = ptr->right;
            while (ptr != NULL && !ptr->lthread)
                ptr = ptr->left;
        }
    }
}

int main() {
    Node* root = NULL;
    int n, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("Inorder Traversal: ");
    inorder(root);

    return 0;
}
