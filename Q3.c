#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int field[SIZE][SIZE];

int ab(int x)
{
    return x < 0 ? -x : x;
}

int h(int x, int y, int gx, int gy)
{
    return ab(gx - x) + ab(gy - y);
}

void change()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(rand() % 15 == 0)
                field[i][j] = 1;
        }
    }
}

void move(int sx, int sy, int gx, int gy)
{
    int x = sx, y = sy;

    while(x != gx || y != gy)
    {
        change();

        int nx = x, ny = y;
        int best = 9999;

        int dx[4] = {1, -1, 0, 0};
        int dy[4] = {0, 0, 1, -1};

        for(int i = 0; i < 4; i++)
        {
            int tx = x + dx[i];
            int ty = y + dy[i];

            if(tx >= 0 && ty >= 0 && tx < SIZE && ty < SIZE)
            {
                if(field[tx][ty] == 0)
                {
                    int val = h(tx, ty, gx, gy);
                    if(val < best)
                    {
                        best = val;
                        nx = tx;
                        ny = ty;
                    }
                }
            }
        }

        if(nx == x && ny == y)
        {
            printf("Stopped\n");
            return;
        }

        x = nx;
        y = ny;

        printf("Now at %d %d\n", x, y);
    }

    printf("Goal reached\n");
}

int main()
{
    srand(time(0));

    for(int i = 0; i < SIZE; i++)
        for(int j = 0; j < SIZE; j++)
            field[i][j] = 0;

    move(0, 0, 9, 9);

    return 0;
}