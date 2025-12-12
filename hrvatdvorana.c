#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ZNANJE 90.0
#define NEZNANJE 30.0

float udaljenost(int r1, int c1, int r2, int c2) {
    return sqrt((r1 - r2) * (r1 - r2) + (c1 - c2) * (c1 - c2));
}

float izracunPostotkaZaLokaciju(
    char** dvorana,
    int brRed, int brStup,
    int mjestoRed, int mjestoStup,
    int profStup, int profStrog
) {
    float postotak = 0.0;

    /* doprinos studenata */
    for (int i = 0; i < brRed; i++) {
        for (int j = 0; j < brStup; j++) {
            if (dvorana[i][j] == 'Z' || dvorana[i][j] == 'N') {
                float d = udaljenost(mjestoRed, mjestoStup, i, j);
                if (d == 0) continue;

                if (dvorana[i][j] == 'Z') postotak += ZNANJE / (d * d);
                else                      postotak -= NEZNANJE / (d * d);
            }
        }
    }

    /* profesor je iznad dvorane (red = -1), stupac je učitani (1..C) pa prebačen na 0-indeks */
    int profRed = -1;
    float dp = udaljenost(mjestoRed, mjestoStup, profRed, profStup);
    if (dp > 0) postotak -= (float)profStrog / (dp * dp);

    if (postotak < 0) postotak = 0;
    if (postotak > 100) postotak = 100;

    return postotak;
}

float** izracunajProlaznosti(
    char** dvorana,
    int brRed, int brStup,
    int profStup, int profStrog
) {
    float** mat = (float**)malloc(brRed * sizeof(float*));
    for (int i = 0; i < brRed; i++)
        mat[i] = (float*)calloc(brStup, sizeof(float));

    for (int i = 0; i < brRed; i++)
        for (int j = 0; j < brStup; j++)
            if (dvorana[i][j] == 'X')
                mat[i][j] = izracunPostotkaZaLokaciju(
                    dvorana, brRed, brStup, i, j, profStup, profStrog
                );

    return mat;
}

float nadjiNajboljeMjesto(
    float** mat,
    int brRed, int brStup,
    int* najboljiRed, int* najboljiStup
) {
    float max = 0.0f;
    *najboljiRed = 0;
    *najboljiStup = 0;

    for (int i = 0; i < brRed; i++) {
        for (int j = 0; j < brStup; j++) {
            if (mat[i][j] > max) {
                max = mat[i][j];
                *najboljiRed = i;
                *najboljiStup = j;
            }
        }
    }
    return max;
}

/* backtracking labirint */
int labirint(
    char** dvorana,
    int** put,
    int brRed, int brStup,
    int r, int c,
    int ciljR, int ciljC
) {
    if (r < 0 || c < 0 || r >= brRed || c >= brStup) return 0;
    if (dvorana[r][c] != 'X' || put[r][c] == 1) return 0;

    put[r][c] = 1;
    if (r == ciljR && c == ciljC) return 1;

    if (labirint(dvorana, put, brRed, brStup, r + 1, c, ciljR, ciljC)) return 1;
    if (labirint(dvorana, put, brRed, brStup, r - 1, c, ciljR, ciljC)) return 1;
    if (labirint(dvorana, put, brRed, brStup, r, c + 1, ciljR, ciljC)) return 1;
    if (labirint(dvorana, put, brRed, brStup, r, c - 1, ciljR, ciljC)) return 1;

    put[r][c] = 0;
    return 0;
}

int main() {
    int R, C;
    scanf("%d %d", &R, &C);

    int profStup, profStrog;
    scanf("%d %d", &profStup, &profStrog);
    profStup--; /* 0-indeks stupca profesora */

    char** dvorana = (char**)malloc(R * sizeof(char*));
    for (int i = 0; i < R; i++) {
        dvorana[i] = (char*)malloc(C * sizeof(char));
        for (int j = 0; j < C; j++) scanf(" %c", &dvorana[i][j]);
    }

    char opcija;
    scanf(" %c", &opcija);

    float** prol = izracunajProlaznosti(dvorana, R, C, profStup, profStrog);

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) printf("%6.2f", prol[i][j]);
        printf("\n");
    }

    int bestR, bestC;
    float best = nadjiNajboljeMjesto(prol, R, C, &bestR, &bestC);

    /* TESTOVI OČEKUJU: X = redak, Y = stupac */
    printf("Najveci postotak je: %.2f%% na koordinatama X=%d, Y=%d\n",
        best, bestR + 1, bestC + 1);

    if (opcija == 'D') {
        int** put = (int**)malloc(R * sizeof(int*));
        for (int i = 0; i < R; i++) put[i] = (int*)calloc(C, sizeof(int));

        int found = 0;

        /* postoji jedan ulaz na rubu; tražimo ga redom */
        for (int i = 0; i < R && !found; i++) {
            if (dvorana[i][0] == 'X')      found = labirint(dvorana, put, R, C, i, 0, bestR, bestC);
            if (!found && dvorana[i][C - 1] == 'X') found = labirint(dvorana, put, R, C, i, C - 1, bestR, bestC);
        }
        for (int j = 0; j < C && !found; j++) {
            if (dvorana[0][j] == 'X')      found = labirint(dvorana, put, R, C, 0, j, bestR, bestC);
            if (!found && dvorana[R - 1][j] == 'X') found = labirint(dvorana, put, R, C, R - 1, j, bestR, bestC);
        }

        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) printf("%d", put[i][j]);
            printf("\n");
        }
    }

    return 0;
}
