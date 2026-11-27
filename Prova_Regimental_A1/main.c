
#include <stdio.h>
#include "matrizes.h"

int main() {
    Matriz matrizes[MAX], resultado, auxiliar;
    int quantidade, opcao, i, sucesso;

    printf("====================================\n");
    printf("     CALCULADORA DE MATRIZES\n");
    printf("====================================\n");

    do {
        printf("Quantas matrizes deseja cadastrar? ");
        scanf("%d", &quantidade);
    } while (quantidade < 2 || quantidade > MAX);

    // Cadastro das matrizes
    for (i = 0; i < quantidade; i++) {
        lerMatriz(&matrizes[i], i + 1);
    }

    do {
        menu();
        scanf("%d", &opcao);

        if (opcao == 0) {
            printf("\nPrograma encerrado!\n");
            break;
        }

        if (opcao < 1 || opcao > 4) {
            printf("\nOpcao invalida!\n");
            continue;
        }

        resultado = matrizes[0];
        sucesso = 1;

        // Executa a operacao em sequencia
        for (i = 1; i < quantidade; i++) {

            switch (opcao) {
                case 1:
                    sucesso = somar(resultado, matrizes[i], &auxiliar);
                    break;

                case 2:
                    sucesso = subtrair(resultado, matrizes[i], &auxiliar);
                    break;

                case 3:
                    sucesso = multiplicar(resultado, matrizes[i], &auxiliar);
                    break;

                case 4:
                    sucesso = dividir(resultado, matrizes[i], &auxiliar);
                    break;
            }

            if (!sucesso)
                break;

            resultado = auxiliar;
        }

        if (sucesso) {
            printf("\nRESULTADO DA OPERACAO:\n");
            mostrarMatriz(resultado);
        } else {
            if (opcao == 4)
                printf("\nErro: matriz divisora singular, nao quadrada ou com dimensoes incompatíveis.\n");
            else
                printf("\nErro: dimensoes incompativeis para esta operacao.\n");
        }

    } while (1);

    return 0;
}
