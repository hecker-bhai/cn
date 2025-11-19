#include <stdio.h>

#define INF 999

void dijkstra(int n, int cost[10][10], int source, int dest, int d[], int parent[])
{
    int visited[10] = {0};
    int i, j, u, min;

    for(i = 0; i < n; i++) {
        d[i] = cost[source][i];
        parent[i] = source;
    }

    visited[source] = 1;

    for(i = 1; i < n; i++)
    {
        min = INF;
        u = -1;

        for(j = 0; j < n; j++)
            if(!visited[j] && d[j] < min)
                min = d[j], u = j;

        if(u == -1) return;     
        visited[u] = 1;

        if(u == dest) return;  

        for(j = 0; j < n; j++)
            if(!visited[j] && d[u] + cost[u][j] < d[j]) {
                d[j] = d[u] + cost[u][j];
                parent[j] = u;
            }
    }
}

void print_path(int source, int dest, int d[], int parent[])
{
    int node = dest;

    while(node != source) {
        printf("%d<-", node);
        node = parent[node];
    }

    printf("%d=%d\n", source, d[dest]);
}

int main()
{
    int cost[10][10], d[10], parent[10];
    int n, source, i, j;

    printf("Enter the number of nodes in the network\n");
    scanf("%d", &n);

    printf("Enter the cost between every pair of nodes\n");
    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    printf("Enter the source node\n");
    scanf("%d", &source);

    for(i = 0; i < n; i++)
    {
        dijkstra(n, cost, source, i, d, parent);

        if(d[i] == INF)
            printf("%d is not reachable from %d\n", i, source);
        else if(i != source)
            print_path(source, i, d, parent);
    }

    return 0;
}
