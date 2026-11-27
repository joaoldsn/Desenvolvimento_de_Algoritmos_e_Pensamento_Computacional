#ifndef MATRIZES_H
#define MATRIZES_H

#define MAX 10

typedef struct {
    int linhas;
    int colunas;
    double valor[MAX][MAX];
} Matriz;

void lerMatriz(Matriz *m, int numero);
void mostrarMatriz(Matriz m);

int somar(Matriz a, Matriz b, Matriz *r);
int subtrair(Matriz a, Matriz b, Matriz *r);
int multiplicar(Matriz a, Matriz b, Matriz *r);
int inversa(Matriz a, Matriz *r);
int dividir(Matriz a, Matriz b, Matriz *r);

void menu();

#endif
