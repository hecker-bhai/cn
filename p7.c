/* distance_vector_clean.c
   Compute shortest paths for an n-node network and print routing tables.
   Uses Floyd-Warshall for simplicity and a next-hop table to print "via".
*/

#include <stdio.h>
#include <limits.h>

#define MAXN 26
#define INF 999999

int main(void) {
    int n, i, j, k;
    int g[MAXN][MAXN];
    int nextHop[MAXN][MAXN];

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 26) {
        printf("Invalid n\n");
        return 1;
    }

    printf("Enter the adjacency/cost matrix (use %d for INF):\n", INF);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (scanf("%d", &g[i][j]) != 1) return 1;
            if (g[i][j] >= INF) g[i][j] = INF;
            /* initialize nextHop:
               - if i == j, nextHop is i (self)
               - if there is a direct edge i->j (cost < INF), nextHop[i][j] = j
               - otherwise -1 */
            if (i == j) nextHop[i][j] = i;
            else if (g[i][j] < INF) nextHop[i][j] = j;
            else nextHop[i][j] = -1;
        }
    }

    /* Floyd-Warshall: all-pairs shortest paths and next-hop reconstruction */
    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            if (g[i][k] == INF) continue; /* small optimization */
            for (j = 0; j < n; j++) {
                if (g[k][j] == INF) continue;
                if (g[i][k] + g[k][j] < g[i][j]) {
                    g[i][j] = g[i][k] + g[k][j];
                    /* if best path i->j uses k next, then nextHop[i][j] = nextHop[i][k] */
                    nextHop[i][j] = nextHop[i][k];
                }
            }
        }
    }

    /* Print routing tables */
    for (i = 0; i < n; i++) {
        printf("Table for router %c:\n", 'a' + i);
        for (j = 0; j < n; j++) {
            if (g[i][j] >= INF) {
                printf("%c :: INF via -\n", 'a' + j);
            } else {
                char via = (nextHop[i][j] == -1) ? '-' : ('a' + nextHop[i][j]);
                printf("%c :: %d via %c\n", 'a' + j, g[i][j], via);
            }
        }
        printf("\n");
    }

    return 0;
}
