#include <stdio.h>

#define SIZE 10

int main()
{
    int hashTable[SIZE];
    int n, key, index, i, j;

    for (i = 0; i < SIZE; i++)
        hashTable[i] = -1;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 0 || n > SIZE)
    {
        printf("Invalid number of elements!\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter element: ");
        scanf("%d", &key);

        index = key % SIZE;

        for (j = 0; j < SIZE; j++)
        {
            int newIndex = (index + j * j) % SIZE;

            if (hashTable[newIndex] == -1)
            {
                hashTable[newIndex] = key;
                break;
            }
        }

        if (j == SIZE)
            printf("Cannot insert %d\n", key);
    }

    printf("\nHash Table using Quadratic Probing:\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("Index %d : ", i);

        if (hashTable[i] == -1)
            printf("Empty\n");
        else
            printf("%d\n", hashTable[i]);
    }

    return 0;
}