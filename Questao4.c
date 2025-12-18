#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    printf("Digite o numero de bits (n): ");
    scanf("%d", &n);

    // Verifica se n é válido
    if (n <= 1) {
        printf("Erro: N deve ser maior que 1 para representacao com sinal.\n");
        return 1;
    }

    int *A = (int*)malloc(n * sizeof(int));
    int *B = (int*)malloc(n * sizeof(int));
    int *C = (int*)malloc(n * sizeof(int));
    int *B_complemento = (int*)malloc(n * sizeof(int)); // Para armazenar -B

    printf("\nDigite os %d bits do primeiro numero (A) em complemento de 2:\n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("A[%d] (0 ou 1): ", i);
            scanf("%d", &A[i]);
            if (A[i] != 0 && A[i] != 1) {
                printf("Erro: Digite apenas 0 ou 1.\n");
            }
        } while (A[i] != 0 && A[i] != 1);
    }

    printf("\nDigite os %d bits do segundo numero (B) em complemento de 2:\n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("B[%d] (0 ou 1): ", i);
            scanf("%d", &B[i]);
            if (B[i] != 0 && B[i] != 1) {
                printf("Erro: Digite apenas 0 ou 1.\n");
            }
        } while (B[i] != 0 && B[i] != 1);
    }

    // SUBTRAÇÃO EM COMPLEMENTO DE 2: A - B = A + (-B)
    // Primeiro, calculamos o complemento de 2 de B (que é -B)

    // Passo 1: Calcula o complemento de 1 de B (inverte todos os bits)
    for (int i = 0; i < n; i++) {
        B_complemento[i] = 1 - B[i]; // Inverte o bit
    }

    // Passo 2: Soma 1 para obter o complemento de 2 (que representa -B)
    int carry = 1; // Começa com 1 para somar
    for (int i = n - 1; i >= 0; i--) {
        int soma = B_complemento[i] + carry;
        B_complemento[i] = soma % 2;   // Bit resultante
        carry = soma / 2;              // Carry para o próximo bit
    }

    // Agora somamos A + (-B) para obter A - B
    carry = 0; // Resetamos o carry para a nova soma
    int overflow = 0; // Flag para overflow

    // Soma A + (-B) bit a bit (da direita para a esquerda)
    for (int i = n - 1; i >= 0; i--) {
        int soma = A[i] + B_complemento[i] + carry;
        C[i] = soma % 2;   // Bit resultante
        carry = soma / 2;  // Carry para o próximo bit
    }

    // VERIFICAÇÃO DE OVERFLOW em complemento de 2
    // Para a subtração A - B, precisamos verificar overflow na soma A + (-B)

    // Calcula carry que entrou no bit mais significativo
    int carry_in_msb = 0;
    if (n >= 2) {
        int soma_anterior = A[n-2] + B_complemento[n-2];
        carry_in_msb = soma_anterior / 2; // carry que vai para o bit n-1
    }

    // Verifica se os números são positivos ou negativos
    int A_positivo = (A[n-1] == 0);
    int B_positivo = (B[n-1] == 0);
    int B_compl_positivo = (B_complemento[n-1] == 0); // Sinal de -B
    int C_positivo = (C[n-1] == 0);

    // Detecção de overflow na soma A + (-B)
    if ((A_positivo && B_compl_positivo && !C_positivo) ||  // Dois positivos resultam em negativo
        (!A_positivo && !B_compl_positivo && C_positivo)) { // Dois negativos resultam em positivo
        overflow = 1;
    }

    // Outra forma de detectar overflow: carry_in ≠ carry_out no bit mais significativo
    if (carry_in_msb != carry) {
        overflow = 1;
    }

    printf("\n--- RESULTADO ---\n");

    printf("A:   ");
    for (int i = 0; i < n; i++) {
        printf("%d", A[i]);
    }
    if (A_positivo) {
        printf(" (positivo em C2)\n");
    } else {
        printf(" (negativo em C2)\n");
    }

    printf("B:   ");
    for (int i = 0; i < n; i++) {
        printf("%d", B[i]);
    }
    if (B_positivo) {
        printf(" (positivo em C2)\n");
    } else {
        printf(" (negativo em C2)\n");
    }

    printf("-B:  ");
    for (int i = 0; i < n; i++) {
        printf("%d", B_complemento[i]);
    }
    if (B_compl_positivo) {
        printf(" (complemento de 2 de B = -B)\n");
    } else {
        printf(" (complemento de 2 de B = -B)\n");
    }

    if (overflow) {
        printf("C: ERRO DE OVERFLOW! A subtracao nao cabe em %d bits.\n", n);
    } else {
        printf("C:   ");
        for (int i = 0; i < n; i++) {
            printf("%d", C[i]);
        }
        if (C_positivo) {
            printf(" (A - B em C2)\n");
        } else {
            printf(" (A - B em C2)\n");
        }
    }

    // FUNÇÃO PARA CONVERTER DE COMPLEMENTO DE 2 PARA DECIMAL
    int converter_c2_para_decimal(int *vetor, int bits) {
        int decimal = 0;

        // Se for negativo (bit mais significativo = 1)
        if (vetor[bits-1] == 1) {
            // Inverte todos os bits
            int *temp = (int*)malloc(bits * sizeof(int));
            for (int i = 0; i < bits; i++) {
                temp[i] = 1 - vetor[i]; // Inverte o bit
            }

            // Soma 1
            int carry = 1;
            for (int i = bits - 1; i >= 0; i--) {
                int soma = temp[i] + carry;
                temp[i] = soma % 2;
                carry = soma / 2;
            }

            // Converte para decimal e torna negativo
            decimal = 0;
            for (int i = 0; i < bits; i++) {
                decimal = decimal * 2 + temp[i];
            }
            decimal = -decimal;

            free(temp);
        } else {
            // Se for positivo, converte normalmente
            for (int i = 0; i < bits; i++) {
                decimal = decimal * 2 + vetor[i];
            }
        }

        return decimal;
    }

    // CÁLCULO DOS VALORES DECIMAIS
    int decimal_A = converter_c2_para_decimal(A, n);
    int decimal_B = converter_c2_para_decimal(B, n);
    int decimal_B_compl = converter_c2_para_decimal(B_complemento, n);

    printf("\n--- EM DECIMAL ---\n");
    printf("A: %d\n", decimal_A);
    printf("B: %d\n", decimal_B);
    printf("-B: %d (verificacao: %d = -%d)\n", decimal_B_compl, decimal_B_compl, decimal_B);

    if (!overflow) {
        int decimal_C = converter_c2_para_decimal(C, n);
        printf("A - B (C): %d\n", decimal_C);
        printf("Verificacao: %d - %d = %d\n", decimal_A, decimal_B, decimal_A - decimal_B);
    } else {
        int diferenca_decimal = decimal_A - decimal_B;
        printf("A - B em decimal: %d\n", diferenca_decimal);
        printf("ERRO: A subtracao %d nao pode ser representada em %d bits com sinal.\n",
               diferenca_decimal, n);
        printf("Faixa permitida: %d a %d\n", -(1 << (n-1)), (1 << (n-1)) - 1);
    }

    free(A);
    free(B);
    free(C);
    free(B_complemento);

    return 0;
}
