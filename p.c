
#include <stdio.h>
void prims(int n, int graph[n][n], int source)
{
    int visited[n];
    int parent[n];
    int total = 0;
    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }
    visited[source] = 1;
    printf("Minimum Spanning Tree:\n");
    for(int count = 0; count < n-1; count++)
    {
        int min = 9999;
        int u = -1, v = -1;
        for(int i = 0; i < n; i++)
        {
            if(visited[i])
            {
                for(int j = 0; j < n; j++)
                {
                    if(!visited[j] && graph[i][j] != 0 && graph[i][j] < min)
                    {
                        min = graph[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }
        if(v == -1)
        {
            printf("Graph is disconnected!\n");
            return;
        }
        printf("%d - %d : %d\n", u, v, min);

        visited[v] = 1;
        total += min;
    }
    printf("Total minimum cost = %d\n", total);
}

int main()
{
    int n;

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    int graph[n][n];

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            graph[i][j] = 0;
        }
    }

    int v1, v2, weight;

    printf("Enter edges (enter -1 to stop):\n");

    while(1)
    {
        printf("Enter the first endpoint: ");
        scanf("%d", &v1);

        if(v1 == -1)
            break;

        printf("Enter the second endpoint: ");
        scanf("%d", &v2);

        printf("Enter the weight: ");
        scanf("%d", &weight);

        if(v1 < 0 || v1 >= n || v2 < 0 || v2 >= n)
        {
            printf("Invalid edge!\n");
        }
        else
        {
            graph[v1][v2] = weight;
            graph[v2][v1] = weight;
        }
    }

    int source;

    printf("Enter the starting node: ");
    scanf("%d", &source);

    if(source < 0 || source >= n)
    {
        printf("Invalid starting node!\n");
        return 1;
    }

    prims(n, graph, source);

    return 0;
}
