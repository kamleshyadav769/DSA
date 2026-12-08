
/*
#include <stdio.h>

int main()
{
    int n = 5;

    int job[] = {1, 2, 3, 4, 5};
    int deadline[] = {2,2,1,3,3};
    int profit[] = {20, 15, 10,5, 1};

    int maxDeadline = 0;
    int totalProfit = 0;

    // Step 1: Find maximum deadline
    for(int i = 0; i < n; i++)
    {
        if(deadline[i] > maxDeadline)
        {
            maxDeadline = deadline[i];
        }
    }

    int slot[maxDeadline + 1]; // we increament maxdeadline by 1 because we are using 1 based indexing for slots

    // Initialize slots with -1
    for(int i = 0; i <=maxDeadline; i++)
    {
        slot[i] = -1;
    }

    // Step 2: Sort jobs according to profit
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(profit[i] < profit[j])
            {
                int temp;

                temp = profit[i];
                profit[i] = profit[j];
                profit[j] = temp;

                temp = deadline[i];
                deadline[i] = deadline[j];
                deadline[j] = temp;

                temp = job[i];
                job[i] = job[j];
                job[j] = temp;
            }
        }
    }

    // Step 3: Schedule jobs
    for(int i = 0; i < n; i++)
    {
        for(int j = deadline[i]; j >= 1; j--)
        {
            if(slot[j] == -1)
            {
                slot[j] = job[i];

                totalProfit += profit[i];

                break;
            }
        }
    }

    // Step 4: Display scheduled jobs
    printf("Scheduled Jobs:\n");

    for(int i = 1; i <= maxDeadline; i++)
    {
        if(slot[i] != -1)
        {
            printf("Slot %d : J%d\n", i, slot[i]);
        }
    }

    printf("\nMaximum Profit = %d\n", totalProfit);

    return 0;
}
*/




#include <stdio.h>

int main()
{
    int n = 5;

    int job[] = {1, 2, 3, 4, 5};
    int deadline[] = {2, 1, 2, 1, 3};
    int profit[] = {100, 19, 27, 25, 15};

    int visited[n];
    int maxDeadline = 0;
    int totalProfit = 0;

    // Find maximum deadline
    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;

        if(deadline[i] > maxDeadline)
        {
            maxDeadline = deadline[i];
        }
    }

    // Create and initialize slots
    int slot[maxDeadline + 1];

    for(int i = 0; i <= maxDeadline; i++)
    {
        slot[i] = -1;
    }

    // Select jobs greedily
    for(int count = 0; count < n; count++)
    {
        int maxIndex = -1;
        int maxProfit = -1;

        // Find maximum profit among unvisited jobs
        for(int i = 0; i < n; i++)
        {
            if(visited[i] == 0 && profit[i] > maxProfit)
            {
                maxProfit = profit[i];
                maxIndex = i;
            }
        }

        if(maxIndex == -1)
            break;

        // Mark job as visited
        visited[maxIndex] = 1;

        // Find available slot before deadline
        for(int j = deadline[maxIndex]; j >= 1; j--)
        {
            if(slot[j] == -1)
            {
                slot[j] = job[maxIndex];

                totalProfit += profit[maxIndex];

                break;
            }
        }
    }

    // Display scheduled jobs
    printf("Scheduled Jobs:\n");

    for(int i = 1; i <= maxDeadline; i++)
    {
        if(slot[i] != -1)
        {
            printf("Slot %d : J%d\n", i, slot[i]);
        }
    }

    printf("\nMaximum Profit = %d\n", totalProfit);

    return 0;
}
