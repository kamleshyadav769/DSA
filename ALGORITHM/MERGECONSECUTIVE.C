
#include <stdio.h>

int main()
{
    int n = 5;
    int k = 3;

    int files[] = {3, 5, 1, 2, 6};

    int totalCost = 0;

    if(k < 2 || k > n)
    {
        printf("Invalid value of k\n");
        return 0;
    }

    if((n - 1) % (k - 1) != 0)
    {
        printf("Cannot merge all files in groups of %d\n", k);
        return 0;
    }

    while(n >= k)
    {
        int min = 0;
        int minIndex = 0;

        // Find minimum sum of K consecutive elements
        for(int i = 0; i <= n - k; i++)
        {
            int temp = 0;

            for(int j = i; j < i + k; j++)
            {
                temp += files[j];
            }

            if(i == 0 || temp < min)
            {
                min = temp;
                minIndex = i;
            }
        }

        printf("Merging: ");

        for(int j = minIndex; j < minIndex + k; j++)
        {
            printf("%d ", files[j]);
        }

        printf(" = %d\n", min);

        totalCost += min;

        // Replace first element with merged result
        files[minIndex] = min;

        // Shift remaining elements to remove K-1 elements
        for(int j = minIndex + 1; j < n - k + 1; j++)
        {
            files[j] = files[j + k - 1];
        }

        // Reduce array size
        n = n - k + 1;

        printf("Updated array: ");

        for(int j = 0; j < n; j++)
        {
            printf("%d ", files[j]);
        }

        printf("\n\n");
    }

    printf("Minimum Merge Cost = %d\n", totalCost);

    return 0;
}
