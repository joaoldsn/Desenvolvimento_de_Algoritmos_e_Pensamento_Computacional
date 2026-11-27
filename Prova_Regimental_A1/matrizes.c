
#include <stdio.h>
#include "matrizes.h"

void lerMatriz(Matriz *m, int numero) {
    int i, j;

    printf("\nMATRIZ %d\n", numero);

    do {
        printf("Quantidade de linhas (1 a %d): ", MAX);
        scanf("%d", &m->linhas);
    } while (m->linhas < 1 || m->linhas > MAX);

    do {
        printf("Quantidade de colunas (1 a %d): ", MAX);
        scanf("%d", &m->colunas);
    } while (m->colunas < 1 || m->colunas > MAX);

    for (i = 0; i < m->linhas; i++) {
        for (j = 0; j < m->colunas; j++) {
            printf("Elemento [%d][%d]: ", i + 1, j + 1);

            while (scanf("%lf", &m->valor[i][j]) != 1) {
                printf("Valor invalido. Digite novamente: ");
                while (getchar() != '\n');
            }
        }
    }
}

void mostrarMatriz(Matriz m) {
    int i, j;

    for (i = 0; i < m.linhas; i++) {
        for (j = 0; j < m.colunas; j++) {
            printf("%10.2lf ", m.valor[i][j]);
        }
        printf("\n");
    }
}

int somar(Matriz a, Matriz b, Matriz *r) {
    int i, j;

    if (a.linhas != b.linhas || a.colunas != b.colunas)
        return 0;

    r->linhas = a.linhas;
    r->colunas = a.colunas;

    for (i = 0; i < a.linhas; i++) {
        for (j = 0; j < a.colunas; j++) {
            r->valor[i][j] = a.valor[i][j] + b.valor[i][j];
        }
    }

    return 1;
}

int subtrair(Matriz a, Matriz b, Matriz *r) {
    int i, j;

    if (a.linhas != b.linhas || a.colunas != b.colunas)
        return 0;

    r->linhas = a.linhas;
    r->colunas = a.colunas;

    for (i = 0; i < a.linhas; i++) {
        for (j = 0; j < a.colunas; j++) {
            r->valor[i][j] = a.valor[i][j] - b.valor[i][j];
        }
    }

    return 1;
}

int multiplicar(Matriz a, Matriz b, Matriz *r) {
    int i, j, k;

    if (a.colunas != b.linhas)
        return 0;

    r->linhas = a.linhas;
    r->colunas = b.colunas;

    for (i = 0; i < r->linhas; i++) {
        for (j = 0; j < r->colunas; j++) {
            r->valor[i][j] = 0;

            for (k = 0; k < a.colunas; k++) {
                r->valor[i][j] +=
                    a.valor[i][k] * b.valor[k][j];
            }
        }
    }

    return 1;
}

int inversa(Matriz a, Matriz *r) {
    double temp, pivo;
    double auxiliar[MAX][MAX * 2];
    int i, j, k, n;

    if (a.linhas != a.colunas)
        return 0;

    n = a.linhas;

    // Monta a matriz aumentada [A | I]
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            auxiliar[i][j] = a.valor[i][j];
            auxiliar[i][j + n] = (i == j) ? 1 : 0;
        }
    }

    // Metodo de Gauss-Jordan
    for (i = 0; i < n; i++) {

        // Procura um pivo diferente de zero
        if (auxiliar[i][i] > -0.000000001 &&
            auxiliar[i][i] < 0.000000001) {

            for (k = i + 1; k < n; k++) {
                if (auxiliar[k][i] < -0.000000001 ||
                    auxiliar[k][i] > 0.000000001) {

                    for (j = 0; j < 2 * n; j++) {
                        temp = auxiliar[i][j];
                        auxiliar[i][j] = auxiliar[k][j];
                        auxiliar[k][j] = temp;
                    }

                    break;
                }
            }
        }

        pivo = auxiliar[i][i];

        if (pivo > -0.000000001 &&
            pivo < 0.000000001)
            return 0;

        // Divide a linha pelo pivo
        for (j = 0; j < 2 * n; j++) {
            auxiliar[i][j] /= pivo;
        }

        // Zera os outros elementos da coluna
        for (k = 0; k < n; k++) {
            if (k != i) {
                temp = auxiliar[k][i];

                for (j = 0; j < 2 * n; j++) {
                    auxiliar[k][j] -= temp * auxiliar[i][j];
                }
            }
        }
    }

    r->linhas = n;
    r->colunas = n;

    // Copia a inversa para o resultado
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            r->valor[i][j] = auxiliar[i][j + n];
        }
    }

    return 1;
}

int dividir(Matriz a, Matriz b, Matriz *r) {
    Matriz inv;

    if (!inversa(b, &inv))
        return 0;

    if (!multiplicar(a, inv, r))
        return 0;

    return 1;
}

void menu() {
    printf("\n========== CALCULADORA DE MATRIZES ==========\n");
    printf("1 - Adicao\n");
    printf("2 - Subtracao\n");
    printf("3 - Multiplicacao\n");
    printf("4 - Divisao\n");
    printf("0 - Encerrar\n");
    printf("Escolha uma opcao: ");
}
