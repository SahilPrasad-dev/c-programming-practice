// Dynamic Array of Heap-Allocated Strings (Sort by Length)
// Problem Statement:
// Read n words (each up to 127 characters). 
// Dynamically allocate a char * pointer array of size n on the heap, 
// then allocate each individual word on the heap using 
// its exact required size (strlen + 1). 
// Sort the array of pointers by string length in ascending order 
// (preserving original order on ties), print the sorted words, and 
// free every string along with the pointer array.

// Input Format:
// First line: an integer n (n greater than or equal to 1).
// Next n lines: one word per line (no spaces, maximum 127 characters).

// Output Format:
// Print n lines containing the words sorted by length ascending.

// Sample Input:
// 4
// algorithms
// c
// heap
// pointers

// Sample Output:
// c
// heap
// pointers
// algorithms

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    size_t n;
    // CHANGED: size_t pe n < 0 redundant hai; n == 0 handle kiya
    if (scanf("%zu", &n) != 1 || n == 0)
    {
        printf("n input fail\n");
        return 1;
    }
    // CHANGED: sizeof(words) -> sizeof(*words) (char * ka size)
    char **words = calloc(n, sizeof(*words));
    if (words == NULL)
    {
        printf("Words memory allocation failed\n");
        return 1;
    }

    for (size_t i = 0; i < n; i++)
    {
        // CHANGED: %127s + '\0' ke liye 128 bytes
        char buff[128];
        if (scanf("%127s", buff) != 1)
        {
            for (size_t k = 0; k < i; k++) 
                free(words[k]);
            free(words);
            return 1;
        }

        size_t len = strlen(buff);
        words[i] = malloc(len + 1);
        if (words[i] == NULL)
        {
            printf("Memory allocation of individual word failed\n");
            // CHANGED: pehle ke words free kiye
            for (size_t k = 0; k < i; k++) free(words[k]);
            free(words);
            return 1;
        }
        // CHANGED: words[i] = buff hata kar actual string copy ki
        memcpy(words[i], buff, len + 1); 
    }

    // Simple stable bubble sort by length (sirf pointers swap honge)
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j + 1 < n - i; j++)
        {
            if (strlen(words[j]) > strlen(words[j + 1]))
            {
                char *temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
    printf("\n");

    for (size_t i = 0; i < n; i++)
    {
        printf("%s\n", words[i]);
    }

    for (size_t i = 0; i < n; i++)
    {
        free(words[i]);
    }
    free(words);
    words = NULL;

    return 0;
}