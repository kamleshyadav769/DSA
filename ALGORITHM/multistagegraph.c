
#include <stdio.h>

#define MAX 100
#define INF 999999

int main()
{
    int stages;
    int nodes[MAX];
    int graph[MAX][MAX];
    int stageNode[MAX][MAX];

    int cost[MAX];
    int d[MAX];

    int totalNodes = 0;

    printf("Enter number of stages: ");
    scanf("%d", &stages);

    if (stages < 2 || stages > MAX)
        return 0;

    // Initialize graph
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
            graph[i][j] = -1;
    }

    // First stage
    nodes[0] = 1;
    stageNode[0][0] = totalNodes++;

    // Intermediate stages
    for (int i = 1; i < stages - 1; i++)
    {
        printf("Enter nodes in Stage %d: ", i + 1);
        scanf("%d", &nodes[i]);

        if (nodes[i] < 1 || totalNodes + nodes[i] > MAX)
            return 0;

        for (int j = 0; j < nodes[i]; j++)
            stageNode[i][j] = totalNodes++;
    }

    // Last stage
    nodes[stages - 1] = 1;
    stageNode[stages - 1][0] = totalNodes++;

    // Generate graph
    for (int i = 1; i < stages; i++)
    {
        printf("\nStage %d to Stage %d\n", i, i + 1);

        for (int j = 0; j < nodes[i - 1]; j++)
        {
            for (int k = 0; k < nodes[i]; k++)
            {
                int u = stageNode[i - 1][j];
                int v = stageNode[i][k];

                printf("Weight %d -> %d: ", u, v);
                scanf("%d", &graph[u][v]);
            }
        }
    }

    // Initialize DP arrays
    for (int i = 0; i < totalNodes; i++)
    {
        cost[i] = -INF; //for minimum cost, use INF; for maximum cost, use -INF
        d[i] = -1;
    }

    // Destination cost
    int destination = stageNode[stages - 1][0];
    cost[destination] = 0;

for (int i = stages - 2; i >= 0; i--)
{
    for (int j = 0; j < nodes[i]; j++)
    {
        int u = stageNode[i][j];

        for (int k = 0; k < nodes[i + 1]; k++)
        {
            int v = stageNode[i + 1][k];

            if (graph[u][v] != -1 &&
                cost[v] != -INF &&
                graph[u][v] + cost[v] > cost[u])
            {
                cost[u] = graph[u][v] + cost[v];
                d[u] = v;
            }
        }
    }
}

/*
    // Backward dynamic programming
    for (int i = stages - 2; i >= 0; i--)
    {
        for (int j = 0; j < nodes[i]; j++)
        {
            int u = stageNode[i][j];

            for (int k = 0; k < nodes[i + 1]; k++)
            {
                int v = stageNode[i + 1][k];

                if (graph[u][v] != -1 &&
                    cost[v] != INF &&
                    graph[u][v] + cost[v] < cost[u])
                {
                    cost[u] = graph[u][v] + cost[v];
                    d[u] = v;
                }
            }
        }
    }
*/
    // Print minimum cost
    int source = stageNode[0][0];

    printf("\nMinimum Cost = %d\n", cost[source]);

    // Print optimal path
    printf("Optimal Path: ");

    int current = source;

    while (current != -1)
    {
        printf("%d", current);

        if (current == destination)
            break;

        printf(" -> ");
        current = d[current];
    }

    printf("\n");

    return 0;
}

/*Enter number of stages: 5
Enter nodes in Stage 2: 4
Enter nodes in Stage 3: 3
Enter nodes in Stage 4: 3

Stage 1 to Stage 2
Weight 0 -> 1: 9
Weight 0 -> 2: 7
Weight 0 -> 3: 3
Weight 0 -> 4: 2

Stage 2 to Stage 3
Weight 1 -> 5: 4
Weight 1 -> 6: 2
Weight 1 -> 7: 1
Weight 2 -> 5: 2
Weight 2 -> 6: 7
Weight 2 -> 7: -1
Weight 3 -> 5: -1
Weight 3 -> 6: -1
Weight 3 -> 7: 11
Weight 4 -> 5: -1
Weight 4 -> 6: 11
Weight 4 -> 7: 8

Stage 3 to Stage 4
Weight 5 -> 8: 6
Weight 5 -> 9: 5
Weight 5 -> 10: -1
Weight 6 -> 8: 4
Weight 6 -> 9: 3
Weight 6 -> 10: -1
Weight 7 -> 8: -1
Weight 7 -> 9: 5
Weight 7 -> 10: 6

Stage 4 to Stage 5
Weight 8 -> 11: 4
Weight 9 -> 11: 2
Weight 10 -> 11: 5

Minimum Cost = 5
Optimal Path: 0 -> 4 -> 5 -> 10 -> 11
PS S:\DSusingC\ALGORITHM> cd "s:\DSusingC\ALGORITHM\" ; if ($?) { gcc multistagegraph.c -o multistagegraph } ; if ($?) { .\multistagegraph }
Enter number of stages: 5
Enter nodes in Stage 2: 4
Enter nodes in Stage 3: 3
Enter nodes in Stage 4: 3

Stage 1 to Stage 2
Weight 0 -> 1: 9
Weight 0 -> 2: 7
Weight 0 -> 3: 3
Weight 0 -> 4: 2

Stage 2 to Stage 3
Weight 1 -> 5: 4
Weight 1 -> 6: 2
Weight 1 -> 7: 1
Weight 2 -> 5: 2
Weight 2 -> 6: 7
Weight 2 -> 7: -1
Weight 3 -> 5: -1
Weight 3 -> 6: -1
Weight 3 -> 7: 11
Weight 4 -> 5: -1
Weight 4 -> 6: 11
Weight 4 -> 7: 8

Stage 3 to Stage 4
Weight 5 -> 8: 6
Weight 5 -> 9: 5
Weight 5 -> 10: -1
Weight 6 -> 8: 4
Weight 6 -> 9: 3
Weight 6 -> 10: -1
Weight 7 -> 8: -1
Weight 7 -> 9: 5
Weight 7 -> 10: 6

Stage 4 to Stage 5
Weight 8 -> 11: 4
Weight 9 -> 11: 2
Weight 10 -> 11: 5

Minimum Cost = 16
Optimal Path: 0 -> 1 -> 6 -> 9 -> 11*/