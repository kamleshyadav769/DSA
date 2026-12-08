
#include <stdio.h>

// Function 1: Fractional Knapsack using Sorting
void knapsacksort(int n, int profit[], int weight[], float capacity)
{
    float ratio[n];
    float fraction[n];

    float totalProfit = 0;
    float totalWeight = 0;

    // Calculate ratios
    for(int i = 0; i < n; i++)
    {
        ratio[i] = (float)profit[i] / weight[i];
        fraction[i] = 0;
    }

    // Sort ratios in descending order
    for(int i = 0; i < n ; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(ratio[i] < ratio[j])
            {
                float temp = ratio[i];
                ratio[i] = ratio[j];
                ratio[j] = temp;

                int tempP = profit[i];
                profit[i] = profit[j];
                profit[j] = tempP;

                int tempW = weight[i];
                weight[i] = weight[j];
                weight[j] = tempW;
            }
        }
    }

    printf("\n--- Knapsack Using Sorting ---\n");

    // Select objects
    for(int i = 0; i < n; i++)
    {
        if(capacity <= 0)
            break;

        if(weight[i] <= capacity)
        {
            fraction[i] = 1;
            capacity -= weight[i];
        }
        else
        {
            fraction[i] = capacity / weight[i];
            capacity = 0;
        }

        totalProfit += profit[i] * fraction[i];
        totalWeight += weight[i] * fraction[i];
        printf("Profit = %d, Weight = %d, Ratio = %.2f, Fraction = %.2f\n",
               profit[i], weight[i], ratio[i], fraction[i]);
    }

    printf("Maximum Profit = %.2f\n", totalProfit);
    printf("Total Weight = %.2f\n", totalWeight);
}


// Function 2: Fractional Knapsack Without Sorting
void knapsackwithoutsort(int n, int profit[], int weight[], float capacity)
{
    float ratio[n];
    float fraction[n];

    int visited[n];
    float totalProfit = 0;
float totalWeight = 0;
    // Calculate ratios
    for(int i = 0; i < n; i++)
    {
        ratio[i] = (float)profit[i] / weight[i];
        visited[i] = 0;
        fraction[i] = 0;
    }

    printf("\n--- Knapsack Without Sorting ---\n");

    while(capacity > 0)
    {
        int maxIndex = -1;
        float maxRatio = -1;

        // Find maximum ratio
        for(int i = 0; i < n; i++)
        {
            if(visited[i] == 0 && ratio[i] > maxRatio)
            {
                maxRatio = ratio[i];
                maxIndex = i;
            }
        }

        if(maxIndex == -1)
            break;

        visited[maxIndex] = 1;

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
        printf("Object = %d, Profit = %d, Weight = %d, Ratio = %.2f, Fraction = %.2f\n",
               maxIndex + 1,
               profit[maxIndex],
               weight[maxIndex],
               ratio[maxIndex],
               fraction[maxIndex]);
    }

    printf("Maximum Profit = %.2f\n", totalProfit);
    printf("Total Weight = %.2f\n", totalWeight);
}


int main()
{
    int n = 7;

    int profit[] = {10,5,15,7,6,18,3};
    int weight[] = {2,3,5,7,1,4,1};

    float capacity = 15;

    // Call both functions
    knapsacksort(n, profit, weight, capacity);

    knapsackwithoutsort(n, profit, weight, capacity);

    return 0;
}
