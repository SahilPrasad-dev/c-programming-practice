/*  Filter Even Numbers into a Heap Array
    Problem Statement:
    Read n integers into a dynamic array on the heap, 
    extract all even numbers into a separate dynamically allocated array, 
    print them, and free all allocated memory.
    Input Format:
    The first line contains a single integer n (n greater than or equal to 1).
    The second line contains n space-separated integers.
    Output Format:

    Print the even numbers separated by a single space. 
    If there are no even numbers, print NONE.

    Sample Input:
    6
    14 9 23 40 11 6
    Sample Output:
    14 40 6 
*/

# include <stdio.h>
# include <stdlib.h>


int main()
{
    int n ;
    scanf("%d",&n);

    int * p = calloc (n,sizeof(int));
    if(p==NULL)
        return 1;
    for(int i=0;i<n;i++)
        scanf("%d",p+i);
    
    int count =0;

    int * even_p = calloc (n,sizeof(int));
    if(even_p==NULL)
        return 1;
    
    for(int i=0;i<n;i++)
    {
        if(p[i]%2 == 0)
        {
            even_p[count++]=p[i];
        }
    }

    if (count > 0) 
    {
        int *temp = realloc(even_p, (size_t)count * sizeof(*even_p));
        if (temp == NULL) 
        {
            free(p);
            free(even_p);
            return 1;
        }
        even_p = temp;
    }

    if(count!=0)
    {
        for(int i=0;i<count;i++)
            printf("%d ",*(even_p+i));
    }
    else    
        printf("NONE");

    free(p);
    free(even_p);

    return 0;
}