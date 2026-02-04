#include <stdio.h>

#define TAM_TAB 10
#define TAM_NAVIO 3
#define TAM_HAB 5

#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5

// Função para imprimir o tabuleiro
void imprimirTabuleiro(int tabuleiro[TAM_TAB][TAM_TAB]) {

    // Cabeçalho das colunas
    printf("    ");
    for (char j = 'A'; j < 'K'; j++) {
        printf("%c ", j);
    }
    printf("\n");

    printf("   ");
    for (int j = 0; j < TAM_TAB; j++) {
        printf("--");
    }
    printf("\n");

    // Tabuleiro
    for (int i = 0; i < TAM_TAB; i++) {
        printf("%d | ", i);
        for (int j = 0; j < TAM_TAB; j++) {
            // Representação visual:
            // ~ = água, N = navio, * = área da habilidade
            if (tabuleiro[i][j] == AGUA) printf("0 ");
            else if (tabuleiro[i][j] == NAVIO) printf("3 ");
            else if (tabuleiro[i][j] == HABILIDADE) printf("5 ");
            else printf("? ");
        }
        printf("\n");
    }
}

// Função para sobrepor uma habilidade no tabuleiro
void aplicarHabilidade(int tabuleiro[TAM_TAB][TAM_TAB],
                       int habilidade[TAM_HAB][TAM_HAB],
                       int origemLinha, int origemColuna) {

    int centro = TAM_HAB / 2;

    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {

            // Se a posição da matriz de habilidade for 1, ela afeta
            if (habilidade[i][j] == 1) {
                // Converter coordenada local (i,j) para coordenada do tabuleiro
                int linhaTab = origemLinha + (i - centro);
                int colTab   = origemColuna + (j - centro);

                // Validar limites do tabuleiro
                if (linhaTab >= 0 && linhaTab < TAM_TAB &&
                    colTab >= 0 && colTab < TAM_TAB) {

                    // Não sobrescreve navio (3)
                    if (tabuleiro[linhaTab][colTab] == AGUA) {
                        tabuleiro[linhaTab][colTab] = HABILIDADE;
                    }
                }
            }
        }
    }
}

int main() {
    //TABULEIRO
    int tabuleiro[TAM_TAB][TAM_TAB];

    for (int i = 0; i < TAM_TAB; i++) {
        for (int j = 0; j < TAM_TAB; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }

    //POSICIONAR NAVIOS

    // Navio 1: Horizontal
    int linhaH = 1, colunaH = 2;
    for (int k = 0; k < TAM_NAVIO; k++) {
        tabuleiro[linhaH][colunaH + k] = NAVIO;
    }

    // Navio 2: Vertical
    int linhaV = 4, colunaV = 7;
    for (int k = 0; k < TAM_NAVIO; k++) {
        tabuleiro[linhaV + k][colunaV] = NAVIO;
    }

    // Navio 3: Diagonal ↘
    int linhaD1 = 6, colunaD1 = 0;
    for (int k = 0; k < TAM_NAVIO; k++) {
        tabuleiro[linhaD1 + k][colunaD1 + k] = NAVIO;
    }

    // Navio 4: Diagonal ↙
    int linhaD2 = 0, colunaD2 = 9;
    for (int k = 0; k < TAM_NAVIO; k++) {
        tabuleiro[linhaD2 + k][colunaD2 - k] = NAVIO;
    }

    //MATRIZES DAS HABILIDADES
    int cone[TAM_HAB][TAM_HAB];
    int cruz[TAM_HAB][TAM_HAB];
    int octaedro[TAM_HAB][TAM_HAB];

    //HABILIDADES COM LOOPS + CONDICIONAIS
    int centro = TAM_HAB / 2;

    for (int i = 0; i < TAM_HAB; i++) {
        for (int j = 0; j < TAM_HAB; j++) {

            // Inicializa tudo com 0
            cone[i][j] = 0;
            cruz[i][j] = 0;
            octaedro[i][j] = 0;

            // HABILIDADE 1: CONE (apontando para baixo)
            if (i <= centro) {
                if (j >= centro - i && j <= centro + i) {
                    cone[i][j] = 1;
                }
            }

            // HABILIDADE 2: CRUZ
            if (i == centro || j == centro) {
                cruz[i][j] = 1;
            }

            // HABILIDADE 3: OCTAEDRO
            int dist = (i > centro ? i - centro : centro - i) +
                       (j > centro ? j - centro : centro - j);

            if (dist <= centro) {
                octaedro[i][j] = 1;
            }
        }
    }

    //DEFINIR ORIGENS DAS HABILIDADES NO TABULEIRO
    int origemConeLinha = 3, origemConeCol = 3;
    int origemCruzLinha = 7, origemCruzCol = 6;
    int origemOctLinha  = 5, origemOctCol  = 2;

    //APLICAR HABILIDADES NO TABULEIRO
    aplicarHabilidade(tabuleiro, cone, origemConeLinha, origemConeCol);
    aplicarHabilidade(tabuleiro, cruz, origemCruzLinha, origemCruzCol);
    aplicarHabilidade(tabuleiro, octaedro, origemOctLinha, origemOctCol);

    //EXIBIR TABULEIRO FINAL
    imprimirTabuleiro(tabuleiro);

    return 0;
}
