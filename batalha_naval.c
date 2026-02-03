#include <stdio.h>

int main()
{
    int tabuleiro[10][10];

    for (int i = 0, y = 0; i < 10 && y < 10; i++, y++)
    {
        for (int i = 0, x = 0; i < 9 && x < 9; i++, x++)
        {
            tabuleiro[0][x] = 0;
            printf("%d", tabuleiro[0][x]);
        }
        tabuleiro[y][0] = 0;
        printf("%d \n", tabuleiro[y][0]);
    }
    

    
    return 0;
}

