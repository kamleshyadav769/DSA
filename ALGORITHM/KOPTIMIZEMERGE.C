
#include <stdio.h>

int main()
{
    int n = 5;
    int k = 2;

    int files[20] = {30, 50, 10, 40, 20};

    int totalCost = 0;

    // // Step 1: Add dummy files if required
    // int dummy = (k - 1 - (n - 1) % (k - 1)) % (k - 1);

    // for(int i = 0; i < dummy; i++)
    // {
    //     files[n++] = 0;
    // }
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

    // Step 2: Merge K smallest files
    while(n > 1)
    {
        int mergeCost = 0;

        // Select K minimum files
        for(int count = 0; count < k; count++)
        {
            int minIndex = -1;

            for(int i = 0; i < n; i++)
            {
                if(minIndex == -1 || files[i] < files[minIndex])
                {
                    minIndex = i;
                }
            }

            // Add minimum file to merge cost
            mergeCost += files[minIndex];

            // Remove selected file
            for(int i = minIndex; i < n - 1; i++)
            {
                files[i] = files[i + 1];
            }

            n--;
        }

        printf("Merged cost = %d\n", mergeCost);

        totalCost += mergeCost;

        // Insert merged file
        files[n++] = mergeCost;
    }

    printf("\nMinimum Total Merge Cost = %d\n", totalCost);

    return 0;
}
