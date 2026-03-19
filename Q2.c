#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

int area[SIZE][SIZE];

int mod(int x)
{
    return x < 0 ? -x : x;
}

int calc(int x, int y, int tx, int ty)
{
    return mod(tx - x) + mod(ty - y);
}

void run(int sx, int sy, int tx, int ty)
{
    int cx = sx, cy = sy;

    while(cx != tx || cy != ty)
    {
        int bx = cx, by = cy;
        int best = 9999;

        int mx[4] = {0, 0, 1, -1};
        int my[4] = {1, -1, 0, 0};

        for(int k = 0; k < 4; k++)
        {
            int nx = cx + mx[k];
            int ny = cy + my[k];

            if(nx >= 0 && ny >= 0 && nx < SIZE && ny < SIZE)
            {
                if(area[nx][ny] == 0)
                {
                    int val = calc(nx, ny, tx, ty);
                    if(val < best)
                    {
                        best = val;
                        bx = nx;
                        by = ny;
                    }
                }
            }
        }

        if(bx == cx && by == cy)
        {
            printf("No move\n");
            return;
        }

        cx = bx;
        cy = by;

        printf("%d %d\n", cx, cy);
    }

    printf("Done\n");
}

int main()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(rand() % 5 == 0)
                area[i][j] = 1;
            else
                area[i][j] = 0;
        }
    }

    run(0, 0, 9, 9);
    return 0;
}