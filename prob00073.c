/*  Growable Buffer with realloc
    Problem Statement:
    Read integers from standard input until -1 is encountered
    (do not store -1). 
    Start with an initial capacity of 2 and double the capacity 
    using realloc whenever the buffer becomes full. 
    Use a temporary pointer so existing data is never lost 
    if realloc fails. Finally, shrink the buffer to the exact number of 
    stored elements before printing.
    Input Format:
    Space- or newline-separated integers terminated by -1.
    Output Format:
    First line: Size: <count>
    Second line: <count> space-separated elements (blank line if count == 0).
    Sample Input:
    5 12 8 19 3 -1
    Sample Output:
    Size: 5
    5 12 8 19 3 
*/

#include <stdio.h>
#include <stdlib.h>

int main()
{
    size_t cap = 2;
    int n;
    size_t count = 0;

    int *p = malloc(cap * sizeof(*p));
    if (p == NULL)
    {
        return 1;
    }

    if (scanf("%d", &n) != 1)
    {
        free(p);
        return 1;
    }

    while (n != -1)
    {
        if (count == cap)
        {
            size_t new_cap = cap * 2;
            int *temp = realloc(p, new_cap * sizeof(*temp));
            if (temp == NULL)
            {
                free(p);
                return 1;
            }
            p = temp;
            cap = new_cap;
        }

        p[count++] = n;

        if (scanf("%d", &n) != 1)
        {
            free(p);
            return 1;
        }
    }

    printf("Size = %zu\n", count);

    if (count > 0)
    {
        int *temp = realloc(p, count * sizeof(*temp));
        if (temp == NULL)
        {
            free(p);
            return 1;
        }
        p = temp;
    }

    for (size_t i = 0; i < count; i++)
    {
        printf("%d ", *(p + i));
    }

    printf("\n");

    free(p);
    p = NULL;

    return 0;
}