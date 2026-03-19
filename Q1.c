#include <stdio.h>
#define N 20
#define INF 100000

int findMin(int d[], int used[], int n)
{
    int pos = -1, mn = INF;

    for(int i = 0; i < n; i++)
    {
        if(used[i] == 0 && d[i] < mn)
        {
            mn = d[i];
            pos = i;
        }
    }

    return pos;
}

void shortestPath(int g[N][N], int n, int start)
{
    int d[N], used[N];

    for(int i = 0; i < n; i++)
    {
        d[i] = INF;
        used[i] = 0;
    }

    d[start] = 0;

    for(int i = 0; i < n; i++)
    {
        int u = findMin(d, used, n);
        if(u == -1) break;

        used[u] = 1;

        for(int j = 0; j < n; j++)
        {
            if(g[u][j] > 0 && used[j] == 0)
            {
                int newDist = d[u] + g[u][j];
                if(newDist < d[j])
                    d[j] = newDist;
            }
        }
    }

    for(int i = 0; i < n; i++)
    {
        printf("%d -> %d : %d\n", start, i, d[i]);
    }
}

int main()
{
    int n, mat[N][N];

    scanf("%d", &n);

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            scanf("%d", &mat[i][j]);

    shortestPath(mat, n, 0);

    return 0;
}