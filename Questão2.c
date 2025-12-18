#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    printf("Digite o numero de bits(n): ");
    scanf("%d", &n);

    int *A = (int*)malloc(n * sizeof(int));
    int *B = (int*)malloc(n * sizeof(int));
    int *C = (int*)malloc(n * sizeof(int));

    printf("\nDigite os %d bits do primeiro numero (A-Minuendo): \n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("A[%d] (0 ou 1): ", i);
            scanf("%d", &A[i]);
            if (A[i] != 0 && A[i] != 1) {
                printf("Erro! Digite apenas 0 ou 1.\n");
            }
        } while (A[i] != 0 && A[i] != 1);
    }

    printf("\nDigite os %d bits do segundo numero (B-Subtraendo): \n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("B[%d] (0 ou 1): ", i);
            scanf("%d", &B[i]);
            if (B[i] != 0 && B[i] != 1) {
                printf("Erro! Digite apenas 0 ou 1.\n");
            }
        } while (B[i] != 0 && B[i] != 1);
    }

    int borrow = 0;
    int possivel = 1;

    for (int i = n - 1; i >= 0; i--) {
        int diferenca = A[i] - B[i] - borrow;
        if (diferenca >= 0) {
            C[i] = diferenca;
            borrow = 0;
        } else {
            C[i] = diferenca + 2;
            borrow = 1;
        }
    }

    if (borrow == 1) {
        printf("\nERRO: Subtracao nao e possivel! A < B (resultado seria negativo).\n");
        possivel = 0;
    }

    printf("\n--- RESULTADO ---\n");
    printf("A:   ");
    for (int i = 0; i < n; i++) {
        printf("%d", A[i]);
    }
    printf(" (minuendo)\n");

    printf("B:   ");
    for (int i = 0; i < n; i++) {
        printf("%d", B[i]);
    }
    printf(" (subtraendo)\n");

    if (possivel) {
        printf("C:   ");
        int comecou = 0;
        for (int i = 0; i < n; i++) {
            if (C[i] == 1 || comecou || i == n - 1) {
                comecou = 1;
                printf("%d", C[i]);
            }
        }
        printf(" (diferenca em binario)\n");
    }

     // Cálculo dos valores decimais para verificação
    int decimal_A = 0;
    int decimal_B = 0;
    int decimal_C = 0;

    for (int i = 0; i < n; i++) {
        decimal_A = decimal_A * 2 + A[i];
    }

    for (int i = 0; i < n; i++) {
        decimal_B = decimal_B * 2 + B[i];
    }

    if (possivel) {
        for (int i = 0; i < n; i++) {
            decimal_C = decimal_C * 2 + C[i];
        }

        printf("\n--- EM DECIMAL ---\n");
        printf("A: %d\n", decimal_A);
        printf("B: %d\n", decimal_B);
        printf("Diferenca (C): %d\n", decimal_C);
        printf("Verificacao: %d - %d = %d\n", decimal_A, decimal_B, decimal_A - decimal_B);
    } else {
        printf("\n--- EM DECIMAL ---\n");
        printf("A: %d\n", decimal_A);
        printf("B: %d\n", decimal_B);
        printf("A - B = %d (negativo, nao representavel em binario sem sinal)\n", decimal_A - decimal_B);
    }

    free(A);
    free(B);
    free(C);

    return 0;
}
