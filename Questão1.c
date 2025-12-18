#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    printf("Digite o numero de bits(n): ");
    scanf("%d", &n);

    int *A = (int*)malloc(n * sizeof(int));
    int *B = (int*)malloc(n * sizeof(int));
    int *C = (int*)malloc((n + 1) * sizeof(int));

    printf("\nDigite os %d bits do primeiro numero(A) - do mais significativo para o menos significativo:\n", n);
    for(int i = 0; i < n; i++){
        do{
            printf("A[%d] (0 ou 1): ", i);
            scanf("%d", &A[i]);
            if(A[i] != 0 && A[i] != 1){
                printf("Erro! Digite apenas 0 ou 1.\n");
            }
        }while(A[i] != 0 && A[i] != 1);
    }

    printf("\nDigite os %d bits do segundo numero(B) - do mais significativo para o menos significativo:\n", n);
    for(int i = 0; i < n; i++){
        do{
            printf("B[%d] (0 ou 1): ", i);
            scanf("%d", &B[i]);
            if(B[i] != 0 && B[i] != 1){
                printf("Erro! Digite apenas 0 ou 1.\n");
            }
        }while(B[i] != 0 && B[i] != 1);
    }

    int carry = 0;

    for(int i = n - 1; i >= 0; i--){
        int soma = A[i] + B[i] + carry;
        C[i + 1] = soma % 2;
        carry = soma / 2;
    }

    C[0] = carry;

    printf("\n--- RESULTADO ---\n");
    printf("A:   ");
    for(int i = 0; i < n; i++){
        printf("%d", A[i]);
    }
    printf(" (binario)\n");

    printf("B:   ");
    for(int i = 0; i < n; i++){
        printf("%d", B[i]);
    }
    printf(" (binario)\n");

    printf("C:  ");
    int comecou = 0;
    for(int i = 0; i < n + 1; i++){
        if(C[i] == 1 || comecou || i == n){
            comecou = 1;
            printf("%d", C[i]);
        }
    }
    printf(" (soma em binario)\n");

    // CÁLCULO DOS VALORES DECIMAIS PARA VERIFICAÇÃO
    int decimal_A = 0;
    int decimal_B = 0;
    int decimal_C = 0;

    for(int i = 0; i < n; i++){
        decimal_A = decimal_A * 2 + A[i];
    }

    for(int i = 0; i < n; i++){
        decimal_B = decimal_B * 2 + B[i];
    }

    for(int i = 0; i < n + 1; i++){
        decimal_C = decimal_C * 2 + C[i];
    }

    printf("\n--- EM DECIMAL ---\n");
    printf("A: %d\n", decimal_A);
    printf("B: %d\n", decimal_B);
    printf("Soma(C): %d\n", decimal_C);
    printf("Verificacao: %d + %d = %d\n", decimal_A, decimal_B, decimal_A + decimal_B);

    free(A);
    free(B);
    free(C);

    return 0;
}
