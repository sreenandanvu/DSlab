
#include <stdio.h>
struct Edge
{
    int u, v, weight;
};
void sort(struct Edge edges[], int e)
{
    struct Edge temp;
    for(int i = 0; i < e-1; i++)
    {
        for(int j = 0; j < e-i-1; j++)
        {
            if(edges[j].weight > edges[j+1].weight)
            {
                temp = edges[j];
                edges[j] = edges[j+1];
                edges[j+1] = temp;
            }
        }
    }
}
int find(int parent[], int i)
{
    while(parent[i] != i)
    {
        i = parent[i];
    }
    return i;
}
void kruskals(int n, struct Edge edges[], int e)
{
    int parent[n];
    int total = 0;
    int count = 0;
    for(int i = 0; i < n; i++)
    {
        parent[i] = i;
    }
    sort(edges, e);
    printf("Minimum Spanning Tree:\n");
    for(int i = 0; i < e && count < n-1; i++)
    {
        int u = find(parent, edges[i].u);
        int v = find(parent, edges[i].v);

        if(u != v)
        {
            printf("%d - %d : %d\n",
                   edges[i].u,
                   edges[i].v,
                   edges[i].weight);

            parent[u] = v;

            total += edges[i].weight;
            count++;
        }
    }
    if(count != n-1)
    {
        printf("Graph is disconnected!\n");
        return;
    }
    printf("Total minimum cost = %d\n", total);
}
int main()
{
    int n, e = 0;
    printf("Enter the number of nodes: ");
    scanf("%d", &n);
    struct Edge edges[n * (n-1) / 2];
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
            edges[e].u = v1;
            edges[e].v = v2;
            edges[e].weight = weight;
            e++;
        }
    }
    kruskals(n, edges, e);
    return 0;
}
