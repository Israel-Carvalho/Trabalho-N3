#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int n_hex; // Número de dígitos hexadecimais

    printf("Digite o número de dígitos hexadecimais (n): ");
    scanf("%d", &n_hex);

    // Cada dígito hexadecimal é representado por 4 bits
    int n_bits = 4 * n_hex; // Número total de bits

    // Verifica se n_hex é válido
    if (n_hex <= 0) {
        printf("Erro: n deve ser maior que 0.\n");
        return 1;
    }

    // Alocação dos vetores
    int *A = (int*)malloc(n_bits * sizeof(int));     // Minuendo (bits)
    int *B = (int*)malloc(n_bits * sizeof(int));     // Subtraendo (bits)
    int *C = (int*)malloc(n_bits * sizeof(int));     // Resultado (bits)
    int *B_complemento = (int*)malloc(n_bits * sizeof(int)); // Complemento de 2 de B

    // FUNÇÕES AUXILIARES

    // Função para converter caractere hexadecimal para valor decimal
    int hex_char_para_valor(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        return -1; // Caractere inválido
    }

    // Função para converter valor decimal para caractere hexadecimal
    char valor_para_hex_char(int valor) {
        if (valor >= 0 && valor <= 9) return '0' + valor;
        if (valor >= 10 && valor <= 15) return 'A' + (valor - 10);
        return '?'; // Valor inválido
    }

    // Função para converter string hexadecimal para vetor de bits
    void hex_para_bits(const char *hex_str, int *bits, int num_digitos) {
        int comprimento = strlen(hex_str);

        // Preenche com zeros à esquerda se necessário
        for (int i = 0; i < num_digitos; i++) {
            int valor;
            if (i < comprimento) {
                valor = hex_char_para_valor(hex_str[i]);
            } else {
                valor = 0; // Preenche com zero
            }

            // Converte valor para 4 bits
            int inicio = i * 4;
            for (int bit = 3; bit >= 0; bit--) {
                bits[inicio + bit] = valor % 2;
                valor /= 2;
            }
        }
    }

    // Função para converter vetor de bits para string hexadecimal
    void bits_para_hex(int *bits, int num_digitos, char *hex_str) {
        for (int i = 0; i < num_digitos; i++) {
            int inicio = i * 4;
            int valor = 0;

            // Converte 4 bits para valor decimal
            for (int bit = 0; bit < 4; bit++) {
                valor = valor * 2 + bits[inicio + bit];
            }

            hex_str[i] = valor_para_hex_char(valor);
        }
        hex_str[num_digitos] = '\0'; // Terminador de string
    }

    // Função para imprimir vetor de bits
    void imprimir_bits(int *bits, int num_bits, const char *nome) {
        printf("%s: ", nome);
        for (int i = 0; i < num_bits; i++) {
            printf("%d", bits[i]);
            if ((i + 1) % 4 == 0 && i != num_bits - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Função para converter complemento de 2 para decimal
    int complemento2_para_decimal(int *bits, int num_bits) {
        int decimal = 0;

        // Se for negativo (bit mais significativo = 1)
        if (bits[0] == 1) {
            // Inverte todos os bits
            int *temp = (int*)malloc(num_bits * sizeof(int));
            for (int i = 0; i < num_bits; i++) {
                temp[i] = 1 - bits[i];
            }

            // Soma 1
            int carry = 1;
            for (int i = num_bits - 1; i >= 0; i--) {
                int soma = temp[i] + carry;
                temp[i] = soma % 2;
                carry = soma / 2;
            }

            // Converte para decimal e torna negativo
            decimal = 0;
            for (int i = 0; i < num_bits; i++) {
                decimal = decimal * 2 + temp[i];
            }
            decimal = -decimal;

            free(temp);
        } else {
            // Se for positivo, converte normalmente
            for (int i = 0; i < num_bits; i++) {
                decimal = decimal * 2 + bits[i];
            }
        }

        return decimal;
    }

    // Função para calcular o complemento de 2
    void calcular_complemento2(int *entrada, int *saida, int num_bits) {
        // Complemento de 1: inverte todos os bits
        for (int i = 0; i < num_bits; i++) {
            saida[i] = 1 - entrada[i];
        }

        // Soma 1 para obter complemento de 2
        int carry = 1;
        for (int i = num_bits - 1; i >= 0; i--) {
            int soma = saida[i] + carry;
            saida[i] = soma % 2;
            carry = soma / 2;
        }
    }

    // Função para somar dois números binários
    void somar_binarios(int *a, int *b, int *resultado, int num_bits) {
        int carry = 0;
        for (int i = num_bits - 1; i >= 0; i--) {
            int soma = a[i] + b[i] + carry;
            resultado[i] = soma % 2;
            carry = soma / 2;
        }
    }

    // ENTRADA DOS NÚMEROS HEXADECIMAIS
    printf("\n=== ENTRADA DOS NÚMEROS HEXADECIMAIS ===\n");

    // Buffer para entrada hexadecimal
    char buffer[256];

    // Entrada do minuendo
    printf("\nDigite o minuendo (A) em hexadecimal (%d dígitos, complemento de 2):\n", n_hex);
    printf("Digite: ");
    scanf("%s", buffer);

    // Converte string hexadecimal para bits
    hex_para_bits(buffer, A, n_hex);

    // Entrada do subtraendo
    printf("\nDigite o subtraendo (B) em hexadecimal (%d dígitos, complemento de 2):\n", n_hex);
    printf("Digite: ");
    scanf("%s", buffer);

    // Converte string hexadecimal para bits
    hex_para_bits(buffer, B, n_hex);

    // IMPRIME OS NÚMEROS DE ENTRADA
    printf("\n=== NÚMEROS DE ENTRADA ===\n");

    char hex_A[n_hex + 1];
    char hex_B[n_hex + 1];

    bits_para_hex(A, n_hex, hex_A);
    bits_para_hex(B, n_hex, hex_B);

    printf("A (minuendo, hexadecimal): %s\n", hex_A);
    printf("B (subtraendo, hexadecimal): %s\n", hex_B);

    printf("\nA (binário, agrupado em nibbles):\n");
    imprimir_bits(A, n_bits, "  ");

    printf("\nB (binário, agrupado em nibbles):\n");
    imprimir_bits(B, n_bits, "  ");

    // CONVERTE PARA DECIMAL
    int decimal_A = complemento2_para_decimal(A, n_bits);
    int decimal_B = complemento2_para_decimal(B, n_bits);

    printf("\nA (decimal): %d\n", decimal_A);
    printf("B (decimal): %d\n", decimal_B);

    // ALGORITMO DE SUBTRAÇÃO EM COMPLEMENTO DE 2
    // A - B = A + (-B) = A + (complemento de 2 de B)
    printf("\n=== EXECUTANDO SUBTRAÇÃO EM COMPLEMENTO DE 2 ===\n");
    printf("A - B = A + (complemento de 2 de B)\n");

    // Passo 1: Calcular complemento de 2 de B (-B)
    printf("\nPasso 1: Calculando complemento de 2 de B (-B):\n");

    calcular_complemento2(B, B_complemento, n_bits);

    char hex_B_compl[n_hex + 1];
    bits_para_hex(B_complemento, n_hex, hex_B_compl);

    printf("Complemento de 2 de B (hexadecimal): %s\n", hex_B_compl);

    int decimal_B_compl = complemento2_para_decimal(B_complemento, n_bits);
    printf("Complemento de 2 de B (decimal): %d (verificação: %d = -%d)\n",
           decimal_B_compl, decimal_B_compl, decimal_B);

    printf("\nB (complemento de 2, binário):\n");
    imprimir_bits(B_complemento, n_bits, "  ");

    // Passo 2: Somar A + (-B)
    printf("\nPasso 2: Somando A + (-B):\n");

    int carry = 0; // Carry inicial
    int overflow = 0; // Flag para overflow

    // Soma bit a bit (da direita para a esquerda)
    for (int i = n_bits - 1; i >= 0; i--) {
        int soma = A[i] + B_complemento[i] + carry;
        C[i] = soma % 2;   // Bit resultante
        carry = soma / 2;  // Carry para o próximo bit
    }

    // DETECÇÃO DE OVERFLOW na subtração A - B = A + (-B)
    // Overflow ocorre quando o resultado não pode ser representado em n_bits com sinal

    // Calcula carry que entrou no bit mais significativo
    int carry_in_msb = 0;
    if (n_bits >= 2) {
        int soma_anterior = A[1] + B_complemento[1];
        carry_in_msb = soma_anterior / 2;
    }

    // Verifica sinais
    int A_positivo = (A[0] == 0);
    int B_positivo = (B[0] == 0);
    int B_compl_positivo = (B_complemento[0] == 0); // Sinal de -B
    int C_positivo = (C[0] == 0);

    // Detecção de overflow na soma A + (-B)
    // Overflow ocorre quando:
    // 1. A positivo e (-B) positivo, mas resultado negativo
    // 2. A negativo e (-B) negativo, mas resultado positivo
    if ((A_positivo && B_compl_positivo && !C_positivo) ||  // Dois positivos resultam em negativo
        (!A_positivo && !B_compl_positivo && C_positivo)) { // Dois negativos resultam em positivo
        overflow = 1;
    }

    // Método alternativo: comparando carry in e carry out
    if (carry_in_msb != carry) {
        overflow = 1;
    }

    // IMPRIME RESULTADO
    printf("\n=== RESULTADO ===\n");

    // Converte C para hexadecimal
    char hex_C[n_hex + 1];
    bits_para_hex(C, n_hex, hex_C);

    // Converte C para decimal
    int decimal_C = complemento2_para_decimal(C, n_bits);

    if (overflow) {
        printf("ERRO DE OVERFLOW! A subtração não cabe em %d bits (%d dígitos hex).\n",
               n_bits, n_hex);
        printf("Resultado em hexadecimal (com overflow): %s\n", hex_C);
        printf("Resultado em decimal (com overflow): %d\n", decimal_C);

        // Mostra o resultado que seria esperado
        long long resultado_esperado = (long long)decimal_A - (long long)decimal_B;
        printf("Resultado esperado (sem overflow): %lld\n", resultado_esperado);
    } else {
        printf("C = A - B (hexadecimal): %s\n", hex_C);
        printf("C (binário, agrupado em nibbles):\n");
        imprimir_bits(C, n_bits, "  ");
        printf("C (decimal): %d\n", decimal_C);
    }

    // VERIFICAÇÃO
    printf("\n=== VERIFICAÇÃO ===\n");

    if (!overflow) {
        printf("%d - %d = %d", decimal_A, decimal_B, decimal_A - decimal_B);

        if (decimal_A - decimal_B == decimal_C) {
            printf(" ✓ CORRETO!\n");
        } else {
            printf(" ✗ INCORRETO!\n");
        }
    } else {
        printf("Overflow detectado! %d - %d não pode ser representado em %d bits.\n",
               decimal_A, decimal_B, n_bits);
    }

    // INFORMAÇÕES DETALHADAS
    printf("\n=== INFORMAÇÕES DETALHADAS ===\n");

    printf("Número de bits: %d\n", n_bits);
    printf("Número de dígitos hexadecimais: %d\n", n_hex);

    // Faixa de valores para complemento de 2 com n_bits bits
    long long menor_valor = -(1LL << (n_bits - 1));
    long long maior_valor = (1LL << (n_bits - 1)) - 1;

    printf("Faixa de valores: %lld a %lld\n", menor_valor, maior_valor);

    printf("\nBits de sinal:\n");
    printf("A[0] = %d -> %s\n", A[0], A_positivo ? "positivo" : "negativo");
    printf("B[0] = %d -> %s\n", B[0], B_positivo ? "positivo" : "negativo");
    printf("-B[0] = %d -> %s (complemento de 2 de B)\n",
           B_complemento[0], B_compl_positivo ? "positivo" : "negativo");
    printf("C[0] = %d -> %s\n", C[0], C_positivo ? "positivo" : "negativo");

    printf("\nCarry na soma A + (-B):\n");
    printf("Carry que entrou no bit mais significativo: %d\n", carry_in_msb);
    printf("Carry que saiu do bit mais significativo: %d\n", carry);
    printf("Overflow: %s\n", overflow ? "SIM" : "NÃO");

    // EXEMPLOS DE CÁLCULOS INTERMEDIÁRIOS
    printf("\n=== CÁLCULOS INTERMEDIÁRIOS ===\n");

    // Mostra alguns bits do cálculo
    int bits_para_mostrar = (n_bits < 12) ? n_bits : 12;
    int inicio = n_bits - bits_para_mostrar;

    printf("\nÚltimos %d bits do cálculo A + (-B):\n", bits_para_mostrar);
    printf("Pos |  A  |  -B |  C  | Carry_in | Soma | Carry_out\n");
    printf("----|-----|-----|-----|----------|------|----------\n");

    for (int i = n_bits - 1; i >= inicio; i--) {
        int pos = n_bits - 1 - i;

        // Calcula carry_in para esta posição
        int carry_in;
        if (i == n_bits - 1) {
            carry_in = 0; // Carry inicial
        } else {
            // Carry_in é o carry_out da posição anterior
            int soma_anterior = A[i+1] + B_complemento[i+1] +
                              ((i+1 == n_bits - 1) ? 0 : ((A[i+2] + B_complemento[i+2]) / 2));
            carry_in = soma_anterior / 2;
        }

        int soma = A[i] + B_complemento[i] + carry_in;
        int bit_resultado = soma % 2;
        int carry_out = soma / 2;

        printf("%3d |  %d  |  %d  |  %d  |    %d     |  %d   |    %d\n",
               pos, A[i], B_complemento[i], bit_resultado,
               carry_in, soma, carry_out);
    }

    // CONVERSÕES ADICIONAIS
    printf("\n=== CONVERSÕES ADICIONAIS ===\n");

    // Mostra representações alternativas
    printf("Representação completa dos números:\n");

    // Para A
    printf("A (minuendo):\n");
    printf("  Hexadecimal: %s\n", hex_A);
    printf("  Decimal: %d\n", decimal_A);
    printf("  Binário: ");
    for (int i = 0; i < n_bits; i++) printf("%d", A[i]);
    printf("\n");

    // Para B
    printf("B (subtraendo):\n");
    printf("  Hexadecimal: %s\n", hex_B);
    printf("  Decimal: %d\n", decimal_B);
    printf("  Binário: ");
    for (int i = 0; i < n_bits; i++) printf("%d", B[i]);
    printf("\n");

    // Para -B
    printf("-B (complemento de 2 de B):\n");
    printf("  Hexadecimal: %s\n", hex_B_compl);
    printf("  Decimal: %d\n", decimal_B_compl);
    printf("  Binário: ");
    for (int i = 0; i < n_bits; i++) printf("%d", B_complemento[i]);
    printf("\n");

    // Para C (se não houve overflow)
    if (!overflow) {
        printf("C = A - B:\n");
        printf("  Hexadecimal: %s\n", hex_C);
        printf("  Decimal: %d\n", decimal_C);
        printf("  Binário: ");
        for (int i = 0; i < n_bits; i++) printf("%d", C[i]);
        printf("\n");
    }

    // EXEMPLOS DE OVERFLOW EM SUBTRAÇÃO
    printf("\n=== EXEMPLOS DE OVERFLOW EM SUBTRAÇÃO ===\n");

    // Calcula exemplos de overflow
    long long quarto_faixa = 1LL << (n_bits - 2); // Aproximadamente 1/4 da faixa

    printf("Para %d bits (%d dígitos hex):\n", n_bits, n_hex);
    printf("\nExemplos que causariam overflow positivo:\n");
    printf("  %lld - (%lld) = %lld > %lld (overflow)\n",
           maior_valor, -quarto_faixa,
           maior_valor + quarto_faixa, maior_valor);

    printf("\nExemplos que causariam overflow negativo:\n");
    printf("  %lld - %lld = %lld < %lld (overflow)\n",
           menor_valor, quarto_faixa,
           menor_valor - quarto_faixa, menor_valor);

    // CASOS DE TESTE ESPECIAIS
    printf("\n=== CASOS DE TESTE ESPECIAIS ===\n");

    // Caso 1: A = B
    int A_igual_B = 1;
    for (int i = 0; i < n_bits; i++) {
        if (A[i] != B[i]) {
            A_igual_B = 0;
            break;
        }
    }

    if (A_igual_B) {
        printf("Caso especial: A = B\n");
        printf("A - B = 0\n");
        printf("Resultado esperado: todos bits 0\n");

        int C_zero = 1;
        for (int i = 0; i < n_bits; i++) {
            if (C[i] != 0) {
                C_zero = 0;
                break;
            }
        }

        if (C_zero) {
            printf("✓ Resultado correto: C = 0\n");
        } else {
            printf("✗ Resultado incorreto: C ≠ 0\n");
        }
    }

    // Caso 2: B = 0
    int B_zero = 1;
    for (int i = 0; i < n_bits; i++) {
        if (B[i] != 0) {
            B_zero = 0;
            break;
        }
    }

    if (B_zero) {
        printf("Caso especial: B = 0\n");
        printf("A - 0 = A\n");

        int C_igual_A = 1;
        for (int i = 0; i < n_bits; i++) {
            if (C[i] != A[i]) {
                C_igual_A = 0;
                break;
            }
        }

        if (C_igual_A) {
            printf("✓ Resultado correto: C = A\n");
        } else {
            printf("✗ Resultado incorreto: C ≠ A\n");
        }
    }

    // Caso 3: A = 0
    int A_zero = 1;
    for (int i = 0; i < n_bits; i++) {
        if (A[i] != 0) {
            A_zero = 0;
            break;
        }
    }

    if (A_zero) {
        printf("Caso especial: A = 0\n");
        printf("0 - B = -B\n");

        int C_igual_menosB = 1;
        for (int i = 0; i < n_bits; i++) {
            if (C[i] != B_complemento[i]) {
                C_igual_menosB = 0;
                break;
            }
        }

        if (C_igual_menosB) {
            printf("✓ Resultado correto: C = -B\n");
        } else {
            printf("✗ Resultado incorreto: C ≠ -B\n");
        }
    }

    // CASOS DE TESTE SUGERIDOS
    printf("\n=== CASOS DE TESTE SUGERIDOS ===\n");

    // Calcula valores limites
    char hex_max[n_hex + 1];
    char hex_min[n_hex + 1];

    // Maior positivo: 0x7FFF... para 16 bits, 0x7F... para outros
    for (int i = 0; i < n_hex; i++) {
        if (i == 0) hex_max[i] = '7'; // Bit de sinal 0
        else hex_max[i] = 'F';
    }
    hex_max[n_hex] = '\0';

    // Menor negativo: 0x8000...
    for (int i = 0; i < n_hex; i++) {
        if (i == 0) hex_min[i] = '8'; // Bit de sinal 1
        else hex_min[i] = '0';
    }
    hex_min[n_hex] = '\0';

    printf("Para %d dígitos hex (%d bits):\n", n_hex, n_bits);
    printf("Maior positivo: %s = %lld\n", hex_max, maior_valor);
    printf("Menor negativo: %s = %lld\n", hex_min, menor_valor);

    printf("\nTeste sem overflow:\n");
    printf("  %s - %s (positivo - positivo pequeno)\n", hex_max, "0001");

    printf("\nTeste com overflow positivo:\n");
    printf("  %s - %s (maior positivo - negativo grande)\n", hex_max, hex_min);

    printf("\nTeste com overflow negativo:\n");
    printf("  %s - %s (menor negativo - positivo grande)\n", hex_min, hex_max);

    // TABELA DE OPERAÇÕES
    printf("\n=== TABELA DE OPERAÇÕES COM SINAIS ===\n");
    printf("Operação | Sinal A | Sinal B | Overflow possível?\n");
    printf("---------|---------|---------|-------------------\n");
    printf("A + B    |   +     |   +     | SIM (se resultado > max)\n");
    printf("A + B    |   +     |   -     | NÃO (sinais diferentes)\n");
    printf("A + B    |   -     |   +     | NÃO (sinais diferentes)\n");
    printf("A + B    |   -     |   -     | SIM (se resultado < min)\n");
    printf("A - B    |   +     |   +     | NÃO (equivale a A + (-B), sinais diferentes)\n");
    printf("A - B    |   +     |   -     | SIM (equivale a A + (-B), ambos positivos)\n");
    printf("A - B    |   -     |   +     | SIM (equivale a A + (-B), ambos negativos)\n");
    printf("A - B    |   -     |   -     | NÃO (equivale a A + (-B), sinais diferentes)\n");

    // Libera memória alocada
    free(A);
    free(B);
    free(C);
    free(B_complemento);

    return 0;
}
