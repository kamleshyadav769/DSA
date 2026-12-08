
#include <stdio.h>

int main()
{
    int n = 7;

    int profit[] = {10,5,15,7,6,18,3};
    int weight[] = {2,3,5,7,1,4,1};

    float ratio[7] = {0};
    float fraction[7] = {0};

    int visited[7] = {0};

    float capacity = 15;
    float totalProfit = 0;
    float totalWeight = 0;

    // Step 1: Calculate ratios
    for(int i = 0; i < n; i++)
    {
        ratio[i] = (float)profit[i] / weight[i];
    }

    // Step 2: Select objects greedily
    printf("Selected Objects:\n");

    while(capacity > 0)
    {
        int maxIndex = -1;
        float maxRatio = -1;

        // Find maximum ratio among unvisited objects
        for(int i = 0; i < n; i++)
        {
            if(visited[i] == 0 && ratio[i] > maxRatio)
            {
                maxRatio = ratio[i];
                maxIndex = i;
            }
        }

        // All objects have been visited
        if(maxIndex == -1)
            break;

        // Mark object as visited
        visited[maxIndex] = 1;

        // Take complete or fractional object
        if(weight[maxIndex] <= capacity)
        {
            fraction[maxIndex] = 1;
            capacity -= weight[maxIndex];
        }
        else
        {
            fraction[maxIndex] = capacity / weight[maxIndex];
            capacity = 0;
        }

        totalProfit += profit[maxIndex] * fraction[maxIndex];
        totalWeight += weight[maxIndex] * fraction[maxIndex];

        printf("Object %d, Profit = %d, Weight = %d, Fraction = %.2f\n",
               maxIndex + 1,
               profit[maxIndex],
               weight[maxIndex],
               fraction[maxIndex]);
    }

    printf("\nMaximum Profit = %.2f\n", totalProfit);
    printf("Total Weight = %.2f\n", totalWeight);

    return 0;
}
