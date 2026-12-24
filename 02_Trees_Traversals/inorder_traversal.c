
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* createTree() {
    int value;

    scanf("%d", &value);

    if (value == -1)
        return NULL;

    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->data = value;

    newNode->left = createTree();
    newNode->right = createTree();

    return newNode;
}

void inorder(struct Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    struct Node* root;

    printf("Enter tree nodes in preorder (-1 for NULL):\n");
    root = createTree();

    printf("Inorder Traversal: ");
    inorder(root);

    printf("\n");
    return 0;
}
