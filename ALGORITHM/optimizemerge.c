
#include <stdio.h>

int main()
{
    int n = 5;

   // int files[] = {20, 30, 10, 5,30};
int files[20] = {30, 50, 10, 40, 20};
    int totalCost = 0;

    while(n > 1)
    {
        int min1 = -1;
        int min2 = -1;

        // Find smallest element
        for(int i = 0; i < n; i++)
        {
            if(min1 == -1 || files[i] < files[min1])
            {
                min2 = min1;
                min1 = i;
            }
            else if(min2 == -1 || files[i] < files[min2])
            {
                min2 = i;
            }
        }

        // Calculate merge cost
        int mergeCost = files[min1] + files[min2];

        printf("Merging %d and %d = %d\n",
               files[min1], files[min2], mergeCost);

        totalCost += mergeCost;

        // Replace first minimum with merged file
        files[min1] = mergeCost;

        // Remove second minimum by shifting elements
        for(int i = min2; i < n - 1; i++)
        {
            files[i] = files[i + 1];
        }

        n--;
    }

    printf("\nMinimum Merge Cost = %d\n", totalCost);

    return 0;
}
