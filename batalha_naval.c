#include <stdio.h>

int main() {
    //CRIAR TABULEIRO 10x10
    int tabuleiro[10][10];

    // Inicializa todas as posições com 0 (água)
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    //DECLARAR NAVIOS
    int navioHorizontal[3] = {3, 3, 3};
    int navioVertical[3]   = {3, 3, 3};

    //COORDENADAS FIXAS
    int linhaH = 2;
    int colunaH = 4;

    int linhaV = 5;
    int colunaV = 1;

    //VALIDAÇÃO DE LIMITES
    if (colunaH + 3 > 10) {
        printf("Erro: Navio horizontal fora do tabuleiro!\n");
    }

    if (linhaV + 3 > 10) {
        printf("Erro: Navio vertical fora do tabuleiro!\n");
    }

    //VALIDAR SOBREPOSIÇÃO
    for (int k = 0; k < 3; k++) {
        if (tabuleiro[linhaH][colunaH + k] != 0) {
            printf("Erro: Sobreposicao detectada no navio horizontal!\n");
        }
    }

    for (int k = 0; k < 3; k++) {
        if (tabuleiro[linhaV + k][colunaV] != 0) {
            printf("Erro: Sobreposicao detectada no navio vertical!\n");
        }
    }

    //POSICIONAR NAVIOS
    for (int k = 0; k < 3; k++) {
        tabuleiro[linhaH][colunaH + k] = navioHorizontal[k];
    }

    for (int k = 0; k < 3; k++) {
        tabuleiro[linhaV + k][colunaV] = navioVertical[k];
    }

    //EXIBIR TABULEIRO
    printf("    ");
    for (char j = 'A'; j < 'K'; j++) {
        printf("%c ", j);
    }
    printf("\n");

    printf("   ");
    for (int j = 0; j < 10; j++) {
        printf("--");
    }
    printf("\n");

    // Imprime o tabuleiro com números
    for (int i = 0; i < 10; i++) {
        printf("%d | ", i);
        for (int j = 0; j < 10; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    return 0;
}
