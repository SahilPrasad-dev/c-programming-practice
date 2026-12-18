// Matrix Transpose on the Heap
// Problem Statement:
// Dynamically allocate an r x c matrix and its c x r transpose in 
// contiguous heap memory (using a single 1D pointer block per matrix), 
// read the elements of the original matrix, compute the transpose, 
// print the transposed matrix, and free both allocations cleanly.

// Input Format:
// First line: two space-separated integers r and c 
// (r and c both greater than or equal to 1).
// Next r lines: c space-separated integers per line.

// Output Format:
// Print c lines, each containing r space-separated integers representing 
// the transposed matrix.

// Sample Input:
// 2 3
// 10 20 30
// 40 50 60

// Sample Output:
// 10 40
// 20 50
// 30 60

# include <stdio.h>
# include <stdlib.h>

int main()
{
    int r,c;
    scanf("%d %d",&r,&c);

    int * p = malloc(r*c*sizeof(int));
    if(p==NULL)
        return 1;

    for(int i=0;i<r*c;i++)
    {
        scanf("%d",p+i);
    }
    int * p_trans = malloc(c*r*sizeof(int));
    if(p_trans==NULL)
    {
        free(p);
        p=NULL;
        return 1;
    }

    for(int i=0;i<r;i++)
    {
        for(int j=0;j<c;j++)
        {
            p_trans[j*r+i]=p[i*c+j];
        }
    }

    // CHANGED: p_trans has c rows and r cols in 1D row-major order, 
    // so use a nested loop instead of hardcoded %d %d and p_trans[i+1]
    for(int i=0;i<c;i++)
    {
        for(int j=0;j<r;j++)
        {
            printf("%d ",p_trans[i*r+j]);
        }
        printf("\n");
    }

    free(p_trans);
    p_trans=NULL;
    free(p);
    p=NULL;

    return 0;
}