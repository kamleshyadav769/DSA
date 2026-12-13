
#include <stdio.h>

#define MAX 100
#define INF 999999

int main()
{
    int stages;
    int nodes[MAX];
    int graph[MAX][MAX];

    int stageNode[MAX][MAX];
    int totalNodes = 0;

    printf("Enter number of stages: ");
    scanf("%d", &stages);

    if (stages < 2 || stages > MAX)
    {
        printf("Invalid number of stages");
        return 0;
    }

    // Initialize graph
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            graph[i][j] = INF;
        }
    }

    // First stage always contains one node
    nodes[0] = 1;
    stageNode[0][0] = totalNodes++;

    // Take intermediate stage node counts
    for (int i = 1; i < stages - 1; i++)
    {
        printf("Enter number of nodes in Stage %d: ", i + 1);
        scanf("%d", &nodes[i]);

        if (nodes[i] < 1 || totalNodes + nodes[i] > MAX)
        {
            printf("Invalid number of nodes");
            return 0;
        }

        for (int j = 0; j < nodes[i]; j++)
        {
            stageNode[i][j] = totalNodes++;
        }
    }

    // Last stage always contains one node
    nodes[stages - 1] = 1;
    stageNode[stages - 1][0] = totalNodes++;

    // Take weights between consecutive stages
    for (int i = 1; i < stages; i++)
    {
        printf("\nConnections: Stage %d -> Stage %d\n",
               i, i + 1);

        for (int j = 0; j < nodes[i - 1]; j++)
        {
            for (int k = 0; k < nodes[i]; k++)
            {
                int u = stageNode[i - 1][j];
                int v = stageNode[i][k];

                printf("Weight from Node %d to Node %d: ",
                       u, v);

                scanf("%d", &graph[u][v]);
            }
        }
    }

    // Display adjacency matrix
    printf("\nAdjacency Matrix:\n");

    for (int i = 0; i < totalNodes; i++)
    {
        for (int j = 0; j < totalNodes; j++)
        {
            if (graph[i][j] == INF)
                printf("INF\t");
            else
                printf("%d\t", graph[i][j]);
        }
        printf("\n");
    }

    return 0;
}
