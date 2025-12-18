#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n;

    printf("Digite o número de bits (n): ");
    scanf("%d", &n);

    // Verifica se n é válido
    if (n <= 1) {
        printf("Erro: n deve ser maior que 1 para representação com sinal.\n");
        return 1;
    }

    // Alocação dos vetores
    int *A = (int*)malloc(n * sizeof(int));     // Multiplicando (n bits)
    int *B = (int*)malloc(n * sizeof(int));     // Multiplicador (n bits)
    int *C = (int*)malloc(2 * n * sizeof(int)); // Produto (2n bits)

    // Entrada do primeiro número em complemento de 2
    printf("\nDigite os %d bits do primeiro número (A - multiplicando) em complemento de 2:\n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("A[%d] (0 ou 1): ", i);
            scanf("%d", &A[i]);
            if (A[i] != 0 && A[i] != 1) {
                printf("Erro: Digite apenas 0 ou 1.\n");
            }
        } while (A[i] != 0 && A[i] != 1);
    }

    // Entrada do segundo número em complemento de 2
    printf("\nDigite os %d bits do segundo número (B - multiplicador) em complemento de 2:\n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("B[%d] (0 ou 1): ", i);
            scanf("%d", &B[i]);
            if (B[i] != 0 && B[i] != 1) {
                printf("Erro: Digite apenas 0 ou 1.\n");
            }
        } while (B[i] != 0 && B[i] != 1);
    }

    // FUNÇÕES AUXILIARES

    // Função para converter complemento de 2 para decimal
    int converter_c2_para_decimal(int *vetor, int bits) {
        int decimal = 0;

        // Se for negativo (bit mais significativo = 1)
        if (vetor[bits-1] == 1) {
            // Inverte todos os bits
            int *temp = (int*)malloc(bits * sizeof(int));
            for (int i = 0; i < bits; i++) {
                temp[i] = 1 - vetor[i];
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

    // Função para obter o complemento de 2 de um número
    void complemento_de_2(int *entrada, int *saida, int bits) {
        // Complemento de 1 (inverte todos os bits)
        for (int i = 0; i < bits; i++) {
            saida[i] = 1 - entrada[i];
        }

        // Soma 1 para obter complemento de 2
        int carry = 1;
        for (int i = bits - 1; i >= 0; i--) {
            int soma = saida[i] + carry;
            saida[i] = soma % 2;
            carry = soma / 2;
        }
    }

    // Função para deslocar à direita (arítmético - preserva o sinal)
    void deslocar_direita_aritmetico(int *vetor, int bits) {
        // Guarda o bit de sinal
        int sinal = vetor[0];

        // Desloca todos os bits para a direita
        for (int i = 0; i < bits - 1; i++) {
            vetor[i] = vetor[i + 1];
        }

        // Mantém o bit de sinal na posição mais significativa
        vetor[bits - 1] = sinal;
    }

    // Função para somar dois números binários
    void somar_binarios(int *a, int *b, int *resultado, int bits) {
        int carry = 0;
        for (int i = bits - 1; i >= 0; i--) {
            int soma = a[i] + b[i] + carry;
            resultado[i] = soma % 2;
            carry = soma / 2;
        }
    }

    // ALGORITMO DE BOOTH PARA MULTIPLICAÇÃO COM SINAL

    printf("\n=== EXECUTANDO ALGORITMO DE BOOTH ===\n");

    // Inicializa variáveis para o algoritmo de Booth
    int Q = n;                   // Tamanho do multiplicador
    int M_size = n;              // Tamanho do multiplicando
    int AC_size = n;             // Tamanho do acumulador

    // Aloca memória para as variáveis do algoritmo
    int *M = (int*)malloc(M_size * sizeof(int));     // Multiplicando
    int *M_neg = (int*)malloc(M_size * sizeof(int)); // -Multiplicando
    int *AC = (int*)malloc(AC_size * sizeof(int));   // Acumulador
    int *Q_reg = (int*)malloc(Q * sizeof(int));      // Multiplicador
    int Q_1 = 0;                                    // Bit Q₋₁

    // Copia os valores de entrada
    for (int i = 0; i < n; i++) {
        M[i] = A[i];
        Q_reg[i] = B[i];
        AC[i] = 0;  // Inicializa acumulador com 0
    }

    // Calcula -M (complemento de 2 de M)
    complemento_de_2(M, M_neg, M_size);

    // Imprime valores iniciais
    printf("\nValores iniciais:\n");
    printf("M (multiplicando):  ");
    for (int i = 0; i < M_size; i++) printf("%d", M[i]);
    printf("\n-M:                  ");
    for (int i = 0; i < M_size; i++) printf("%d", M_neg[i]);
    printf("\nQ (multiplicador):  ");
    for (int i = 0; i < Q; i++) printf("%d", Q_reg[i]);
    printf("\nAC (acumulador):    ");
    for (int i = 0; i < AC_size; i++) printf("%d", AC[i]);
    printf("\nQ₋₁:                %d\n", Q_1);

    // Executa o algoritmo de Booth por n passos
    printf("\n=== PASSOS DO ALGORITMO ===\n");

    for (int passo = 1; passo <= n; passo++) {
        printf("\n--- Passo %d ---\n", passo);

        // Verifica os dois bits menos significativos: Q₀ e Q₋₁
        int Q0 = Q_reg[Q - 1];  // Último bit de Q (Q₀)

        printf("Q₀ = %d, Q₋₁ = %d -> ", Q0, Q_1);

        if (Q0 == 0 && Q_1 == 1) {
            printf("AC = AC + M\n");
            // AC = AC + M
            int *temp = (int*)malloc(AC_size * sizeof(int));
            somar_binarios(AC, M, temp, AC_size);
            for (int i = 0; i < AC_size; i++) AC[i] = temp[i];
            free(temp);
        } else if (Q0 == 1 && Q_1 == 0) {
            printf("AC = AC - M = AC + (-M)\n");
            // AC = AC - M = AC + (-M)
            int *temp = (int*)malloc(AC_size * sizeof(int));
            somar_binarios(AC, M_neg, temp, AC_size);
            for (int i = 0; i < AC_size; i++) AC[i] = temp[i];
            free(temp);
        } else {
            printf("Nenhuma operação\n");
        }

        printf("AC após operação: ");
        for (int i = 0; i < AC_size; i++) printf("%d", AC[i]);
        printf("\n");

        // Deslocamento aritmético à direita de AC, Q, Q₋₁
        printf("Deslocamento aritmético à direita...\n");

        // Guarda o bit menos significativo de Q antes do deslocamento
        int Q0_antigo = Q_reg[Q - 1];

        // Desloca Q para a direita
        for (int i = Q - 1; i > 0; i--) {
            Q_reg[i] = Q_reg[i - 1];
        }
        // O bit mais significativo de Q recebe o bit menos significativo de AC
        Q_reg[0] = AC[AC_size - 1];

        // Desloca AC aritmeticamente para a direita
        deslocar_direita_aritmetico(AC, AC_size);

        // Atualiza Q₋₁ com o antigo Q₀
        Q_1 = Q0_antigo;

        printf("AC após deslocamento: ");
        for (int i = 0; i < AC_size; i++) printf("%d", AC[i]);
        printf("\n");
        printf("Q após deslocamento:  ");
        for (int i = 0; i < Q; i++) printf("%d", Q_reg[i]);
        printf("\n");
        printf("Novo Q₋₁: %d\n", Q_1);
    }

    // Construir resultado final C (2n bits)
    // C[0..n-1] = AC
    // C[n..2n-1] = Q
    for (int i = 0; i < n; i++) {
        C[i] = AC[i];
    }
    for (int i = 0; i < n; i++) {
        C[n + i] = Q_reg[i];
    }

    // IMPRESSÃO DOS RESULTADOS
    printf("\n=== RESULTADOS FINAIS ===\n");

    // Verifica se os números são positivos ou negativos
    int A_positivo = (A[n-1] == 0);
    int B_positivo = (B[n-1] == 0);
    int C_positivo = (C[0] == 0); // Bit mais significativo do resultado (2n bits)

    printf("A (multiplicando): ");
    for (int i = 0; i < n; i++) printf("%d", A[i]);
    printf(" (%s em C2)\n", A_positivo ? "positivo" : "negativo");

    printf("B (multiplicador): ");
    for (int i = 0; i < n; i++) printf("%d", B[i]);
    printf(" (%s em C2)\n", B_positivo ? "positivo" : "negativo");

    printf("C (produto 2n bits): ");
    for (int i = 0; i < 2 * n; i++) printf("%d", C[i]);
    printf(" (%s em C2)\n", C_positivo ? "positivo" : "negativo");

    // CÁLCULO DOS VALORES DECIMAIS
    int decimal_A = converter_c2_para_decimal(A, n);
    int decimal_B = converter_c2_para_decimal(B, n);
    int decimal_C = converter_c2_para_decimal(C, 2 * n);

    printf("\n=== EM DECIMAL ===\n");
    printf("A: %d\n", decimal_A);
    printf("B: %d\n", decimal_B);
    printf("Produto C: %d\n", decimal_C);
    printf("Verificação: %d × %d = %d\n", decimal_A, decimal_B, decimal_A * decimal_B);

    // Verifica se houve overflow no produto
    // Para números em complemento de 2 de n bits, o produto pode precisar de até 2n bits
    // Mas se ambos os números estão na faixa [-2^(n-1), 2^(n-1)-1], o resultado pode
    // precisar de até 2n-1 bits para representação exata

    printf("\n=== ANÁLISE DO RESULTADO ===\n");

    // Calcula a faixa de valores possíveis
    int menor_A = -(1 << (n-1));
    int maior_A = (1 << (n-1)) - 1;
    int menor_B = -(1 << (n-1));
    int maior_B = (1 << (n-1)) - 1;

    int menor_produto = menor_A * menor_B;
    int maior_produto = maior_A * maior_B;

    printf("Faixa de A: %d a %d\n", menor_A, maior_A);
    printf("Faixa de B: %d a %d\n", menor_B, maior_B);
    printf("Faixa possível do produto: %d a %d\n", menor_produto, maior_produto);

    // Verifica se o resultado cabe em 2n bits
    int minimo_2n = -(1 << (2*n-1));
    int maximo_2n = (1 << (2*n-1)) - 1;

    if (decimal_C >= minimo_2n && decimal_C <= maximo_2n) {
        printf("O produto cabe em %d bits com sinal.\n", 2*n);
    } else {
        printf("ATENÇÃO: O produto pode não estar correto em %d bits!\n", 2*n);
    }

    // IMPRIME DETALHES DO ALGORITMO
    printf("\n=== EXPLICAÇÃO DO ALGORITMO DE BOOTH ===\n");
    printf("O algoritmo de Booth multiplica números com sinal em complemento de 2:\n");
    printf("1. Inicializa AC com 0, Q com o multiplicador, Q₋₁ com 0\n");
    printf("2. Para cada bit (n passos):\n");
    printf("   - Se Q₀Q₋₁ = 01: AC = AC + M\n");
    printf("   - Se Q₀Q₋₁ = 10: AC = AC - M\n");
    printf("   - Se Q₀Q₋₁ = 00 ou 11: Não faz nada\n");
    printf("   - Desloca aritmeticamente AC, Q, Q₋₁ à direita\n");
    printf("3. Resultado está em AC concatenado com Q (2n bits)\n");

    // DEMONSTRAÇÃO DE EXEMPLOS
    printf("\n=== EXEMPLOS DE MULTIPLICAÇÃO ===\n");

    // Exemplo 1: 3 × 2 = 6 (n=4)
    printf("Exemplo 1 (3 × 2 = 6):\n");
    printf("  A = 0011 (+3), B = 0010 (+2)\n");
    printf("  Resultado esperado: 00000110 (+6 em 8 bits)\n\n");

    // Exemplo 2: -3 × 2 = -6 (n=4)
    printf("Exemplo 2 (-3 × 2 = -6):\n");
    printf("  A = 1101 (-3), B = 0010 (+2)\n");
    printf("  Resultado esperado: 11111010 (-6 em 8 bits)\n\n");

    // Exemplo 3: -3 × -2 = 6 (n=4)
    printf("Exemplo 3 (-3 × -2 = 6):\n");
    printf("  A = 1101 (-3), B = 1110 (-2)\n");
    printf("  Resultado esperado: 00000110 (+6 em 8 bits)\n");

    // TESTE DE CASOS ESPECIAIS
    printf("\n=== TESTANDO CASOS ESPECIAIS ===\n");

    // Teste: Multiplicação por 0
    int B_zero = 1;
    for (int i = 0; i < n; i++) {
        if (B[i] != 0) {
            B_zero = 0;
            break;
        }
    }

    if (B_zero) {
        printf("B é zero. A × 0 = 0\n");
        printf("Resultado em binário (2n bits): ");
        for (int i = 0; i < 2 * n; i++) printf("0");
        printf("\n");
    }

    // Teste: Multiplicação por 1
    int B_um = 1;
    // 1 em complemento de 2: 000...001
    for (int i = 0; i < n - 1; i++) {
        if (B[i] != 0) {
            B_um = 0;
            break;
        }
    }
    if (B[n-1] != 1) B_um = 0;

    if (B_um) {
        printf("B é 1. A × 1 = A\n");
        printf("Resultado esperado: A estendido para 2n bits\n");
    }

    // Teste: Multiplicação por -1
    int B_menos_um = 1;
    // -1 em complemento de 2: 111...111
    for (int i = 0; i < n; i++) {
        if (B[i] != 1) {
            B_menos_um = 0;
            break;
        }
    }

    if (B_menos_um) {
        printf("B é -1. A × (-1) = -A\n");
        printf("Resultado esperado: complemento de 2 de A estendido para 2n bits\n");
    }

    // Libera memória alocada
    free(A);
    free(B);
    free(C);
    free(M);
    free(M_neg);
    free(AC);
    free(Q_reg);

    return 0;
}
