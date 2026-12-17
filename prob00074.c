// Zero-Initialized Frequency Histogram with calloc
// Problem Statement:
// You are given n integers, where each valid integer lies in the range [0, m - 1].
// Allocate a zero-initialized frequency array of size m on the heap using calloc, 
// count how many times each integer appears (ignoring any out-of-range values), 
// print the frequency of every number from 0 to m - 1, and 
// free the allocated memory cleanly.

// Input Format:

// First line: two space-separated integers n and m 
// (n greater than or equal to 0, m greater than or equal to 1).

// Second line: n space-separated integers.

// Output Format:
// Print m lines, where the i-th line (0 to m - 1) has the format:
// <index>: <frequency>

// Sample Input:
// 8 5
// 1 4 1 2 4 4 0 2
// Sample Output:
// 0: 1
// 1: 2
// 2: 2
// 3: 0
// 4: 3


// O(n*m)

# include <stdio.h>
# include <stdlib.h>

int main()
{
    int n,m;
    scanf("%d %d",&n,&m);

    int a[n];
    for(int i=0;i<n;i++)
        scanf("%d",&a[i]);

    int * freq = calloc(m,sizeof(int));
    if(freq==NULL)
        return 1;

    for(int i=0;i<m;i++)
    {
        int count = 0;
        for(int j=0;j<n;j++)
        {
            if(a[j]==i)
            {
                count++;
            }
        }
        freq[i]=count;
    }

    for(int i=0;i<m;i++)
    {
        printf("%d: %d\n",i,freq[i]);
    }

    free(freq);
    freq=NULL;

    return 0;
}



/*
// O(n+m)

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, m;
    if (scanf("%d %d", &n, &m) != 2 || n < 0 || m <= 0)
    {
        return 1;
    }

    size_t count = (size_t)n;
    size_t range = (size_t)m;

    int *a = NULL;
    if (count > 0)
    {
        a = malloc(count * sizeof(*a));
        if (a == NULL)
        {
            return 1;
        }
    }

    for (size_t i = 0; i < count; i++)
    {
        if (scanf("%d", &a[i]) != 1)
        {
            free(a);
            a = NULL;
            return 1;
        }
    }

    int *freq = calloc(range, sizeof(*freq));
    if (freq == NULL)
    {
        free(a);
        a = NULL;
        return 1;
    }

    for (size_t i = 0; i < count; i++)
    {
        if (a[i] >= 0 && (size_t)a[i] < range)
        {
            freq[a[i]]++;
        }
    }

    for (size_t i = 0; i < range; i++)
    {
        printf("%zu: %d\n", i, freq[i]);
    }

    free(a);
    free(freq);
    a = NULL;
    freq = NULL;

    return 0;
}
*/