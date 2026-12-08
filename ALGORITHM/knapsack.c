
#include <stdio.h>
void knapsackwithoutsort(int n, int profit[], int weight[], float capacity)
{
    float ratio[n]={0};
    float fraction[n]={0};
   
   for(int i = 0; i < n; i++)
{
    ratio[i] = (float)profit[i] / weight[i];
}

    // Calculate profit/weight ratio
   
for(int i = 0; i < n - 1; i++)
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
    printf("Profit = %d, Weight = %d, Ratio = %.2f\n",
           profit[i], weight[i], ratio[i]);
}
   
    // Select objects greedily
    printf("Selected Objects:\n");

    for(int i = 0; i < n; i++)
    {
        if(capacity == 0)
            break;

        if(weight[i] <= capacity)
        {
            fraction[i] = 1;
            // Take complete object
            capacity -= weight[i];
            //totalProfit += profit[i];

            printf("Profit = %d, Weight = %d, Fraction = 1\n",
                   profit[i], weight[i]);
        }
        else
        {
            // Take fractional part
            fraction[i] = capacity / weight[i];

           // totalProfit += profit[i] * fraction;

            printf("Profit = %d, Weight = %d, Fraction = %.2f\n",
                   profit[i], weight[i], fraction[i]);

            capacity = 0;
        }
    }
    float totalProfit = 0;
for(int i = 0; i < n; i++)
    {
        
           totalProfit += profit[i] * fraction[i];
        
    }
    printf("\nMaximum Profit = %.2f\n", totalProfit);
    printf("Total Weight = %.2f\n", totalWeight);
    return 0; 
}
int main()
{
    int n = 7;
    int profit[] = {10,5,15,7,6,18,3};
    int weight[] = {2,3,5,7,1,4,1};

    float ratio[7]={0};
    float fraction[7]={0};
    float capacity = 15;
   for(int i = 0; i < n; i++)
{
    ratio[i] = (float)profit[i] / weight[i];
}

    // Calculate profit/weight ratio
   
for(int i = 0; i < n - 1; i++)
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
    printf("Profit = %d, Weight = %d, Ratio = %.2f\n",
           profit[i], weight[i], ratio[i]);
}
   
    // Select objects greedily
    printf("Selected Objects:\n");

    for(int i = 0; i < n; i++)
    {
        if(capacity == 0)
            break;

        if(weight[i] <= capacity)
        {
            fraction[i] = 1;
            // Take complete object
            capacity -= weight[i];
            //totalProfit += profit[i];

            printf("Profit = %d, Weight = %d, Fraction = 1\n",
                   profit[i], weight[i]);
        }
        else
        {
            // Take fractional part
            fraction[i] = capacity / weight[i];

           // totalProfit += profit[i] * fraction;

            printf("Profit = %d, Weight = %d, Fraction = %.2f\n",
                   profit[i], weight[i], fraction[i]);

            capacity = 0;
        }
    }
    float totalProfit = 0;
for(int i = 0; i < n; i++)
    {
        
           totalProfit += profit[i] * fraction[i];
        
    }
    printf("\nMaximum Profit = %.2f\n", totalProfit);

    return 0;
}
