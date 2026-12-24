#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    int npl;
    struct node *left, *right;
};

typedef struct node NODE;

int getNPL(NODE *root)
{
    if (root == NULL)
        return -1;

    return root->npl;
}

NODE *merge(NODE *h1, NODE *h2)
{
    NODE *temp;

    if (h1 == NULL)
        return h2;

    if (h2 == NULL)
        return h1;

    if (h1->data > h2->data)
    {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (getNPL(h1->left) < getNPL(h1->right))
    {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;

    return h1;
}

NODE *insert(NODE *root, int value)
{
    NODE *newNode = (NODE *)malloc(sizeof(NODE));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return root;
    }

    newNode->data = value;
    newNode->npl = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return merge(root, newNode);
}

NODE *deleteMin(NODE *root)
{
    NODE *newRoot;

    if (root == NULL)
    {
        printf("Heap is empty!\n");
        return NULL;
    }

    printf("\nDeleted minimum element: %d\n", root->data);

    newRoot = merge(root->left, root->right);

    free(root);

    return newRoot;
}

void preorder(NODE *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

int main()
{
    NODE *root = NULL;
    int n, value, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 0)
    {
        printf("Invalid number of elements!\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter element: ");
        scanf("%d", &value);

        root = insert(root, value);
    }

    printf("\nBefore deletion (Preorder): ");
    preorder(root);

    root = deleteMin(root);

    printf("\nAfter deletion (Preorder): ");
    preorder(root);

    printf("\n");

    return 0;
}