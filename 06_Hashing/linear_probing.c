#include <stdio.h>

#define SIZE 10

int main()
{
    int hashTable[SIZE];
    int n, key, index, i;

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

        while (hashTable[index] != -1)
        {
            index = (index + 1) % SIZE;
        }

        hashTable[index] = key;
    }

    printf("\nHash Table using Linear Probing:\n");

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