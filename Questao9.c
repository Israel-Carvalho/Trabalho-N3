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
    int *A = (int*)malloc(n_bits * sizeof(int));     // Primeiro número (bits)
    int *B = (int*)malloc(n_bits * sizeof(int));     // Segundo número (bits)
    int *C = (int*)malloc(n_bits * sizeof(int));     // Resultado (bits)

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

    // ENTRADA DOS NÚMEROS HEXADECIMAIS
    printf("\n=== ENTRADA DOS NÚMEROS HEXADECIMAIS ===\n");

    // Buffer para entrada hexadecimal
    char buffer[256];

    // Entrada do primeiro número
    printf("\nDigite o primeiro número hexadecimal (%d dígitos, complemento de 2):\n", n_hex);
    printf("Exemplo para %d dígitos: ", n_hex);

    // Mostra exemplo do maior número positivo
    for (int i = 0; i < n_hex; i++) {
        if (i == 0) printf("7"); // Começa com 7 para ter bit de sinal 0
        else if (i < n_hex - 1) printf("F");
        else printf("F");
    }
    printf(" (positivo)\n");

    printf("Digite: ");
    scanf("%s", buffer);

    // Converte string hexadecimal para bits
    hex_para_bits(buffer, A, n_hex);

    // Entrada do segundo número
    printf("\nDigite o segundo número hexadecimal (%d dígitos, complemento de 2):\n", n_hex);
    printf("Exemplo para %d dígitos: ", n_hex);

    // Mostra exemplo do menor número negativo
    for (int i = 0; i < n_hex; i++) {
        if (i == 0) printf("8"); // Começa com 8 para ter bit de sinal 1
        else printf("0");
    }
    printf(" (negativo)\n");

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

    printf("A (hexadecimal): %s\n", hex_A);
    printf("B (hexadecimal): %s\n", hex_B);

    printf("\nA (binário, agrupado em nibbles):\n");
    imprimir_bits(A, n_bits, "  ");

    printf("\nB (binário, agrupado em nibbles):\n");
    imprimir_bits(B, n_bits, "  ");

    // CONVERTE PARA DECIMAL
    int decimal_A = complemento2_para_decimal(A, n_bits);
    int decimal_B = complemento2_para_decimal(B, n_bits);

    printf("\nA (decimal): %d\n", decimal_A);
    printf("B (decimal): %d\n", decimal_B);

    // ALGORITMO DE SOMA EM COMPLEMENTO DE 2
    printf("\n=== EXECUTANDO SOMA EM COMPLEMENTO DE 2 ===\n");

    int carry = 0; // Carry inicial
    int overflow = 0; // Flag para overflow

    // Soma bit a bit (da direita para a esquerda)
    for (int i = n_bits - 1; i >= 0; i--) {
        int soma = A[i] + B[i] + carry;
        C[i] = soma % 2;   // Bit resultante
        carry = soma / 2;  // Carry para o próximo bit
    }

    // DETECÇÃO DE OVERFLOW em complemento de 2
    // Overflow ocorre quando o resultado não pode ser representado em n_bits com sinal

    // Calcula carry que entrou no bit mais significativo
    int carry_in_msb = 0;
    if (n_bits >= 2) {
        int soma_anterior = A[1] + B[1]; // A[1] e B[1] são os segundos bits mais significativos
        carry_in_msb = soma_anterior / 2; // carry que vai para o bit mais significativo
    }

    // Verifica se os números são positivos ou negativos
    // Em complemento de 2: bit mais significativo = 0 → positivo, 1 → negativo
    int A_positivo = (A[0] == 0);
    int B_positivo = (B[0] == 0);
    int C_positivo = (C[0] == 0);

    // Detecção de overflow
    // Método 1: Analisando sinais
    if ((A_positivo && B_positivo && !C_positivo) ||  // Dois positivos resultam em negativo
        (!A_positivo && !B_positivo && C_positivo)) { // Dois negativos resultam em positivo
        overflow = 1;
    }

    // Método 2: Comparando carry in e carry out do bit mais significativo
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
        printf("ERRO DE OVERFLOW! A soma não cabe em %d bits (%d dígitos hex).\n",
               n_bits, n_hex);
        printf("Resultado em hexadecimal (com overflow): %s\n", hex_C);
        printf("Resultado em decimal (com overflow): %d\n", decimal_C);

        // Mostra o resultado que seria esperado
        long long resultado_esperado = (long long)decimal_A + (long long)decimal_B;
        printf("Resultado esperado (sem overflow): %lld\n", resultado_esperado);
    } else {
        printf("C (hexadecimal): %s\n", hex_C);
        printf("C (binário, agrupado em nibbles):\n");
        imprimir_bits(C, n_bits, "  ");
        printf("C (decimal): %d\n", decimal_C);
    }

    // VERIFICAÇÃO
    printf("\n=== VERIFICAÇÃO ===\n");

    if (!overflow) {
        printf("%d + %d = %d", decimal_A, decimal_B, decimal_A + decimal_B);

        if (decimal_A + decimal_B == decimal_C) {
            printf(" ✓ CORRETO!\n");
        } else {
            printf(" ✗ INCORRETO!\n");
        }
    } else {
        printf("Overflow detectado! %d + %d não pode ser representado em %d bits.\n",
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
    printf("C[0] = %d -> %s\n", C[0], C_positivo ? "positivo" : "negativo");

    printf("\nCarry:\n");
    printf("Carry que entrou no bit mais significativo: %d\n", carry_in_msb);
    printf("Carry que saiu do bit mais significativo: %d\n", carry);
    printf("Overflow: %s\n", overflow ? "SIM" : "NÃO");

    // PASSO A PASSO DA SOMA
    printf("\n=== PASSO A PASSO DA SOMA (últimos 8 bits) ===\n");

    int bits_para_mostrar = (n_bits < 8) ? n_bits : 8;
    int inicio = n_bits - bits_para_mostrar;

    printf("Bits (do menos para o mais significativo):\n");
    for (int i = n_bits - 1; i >= inicio; i--) {
        int pos = n_bits - 1 - i;
        printf("Bit %2d (pos %2d): A=%d, B=%d, Carry_in=%d, Soma=%d, Resultado=%d, Carry_out=%d\n",
               pos, i, A[i], B[i],
               (i == n_bits - 1) ? 0 : ((A[i+1] + B[i+1]) / 2),
               A[i] + B[i] + ((i == n_bits - 1) ? 0 : ((A[i+1] + B[i+1]) / 2)),
               C[i],
               (A[i] + B[i] + ((i == n_bits - 1) ? 0 : ((A[i+1] + B[i+1]) / 2))) / 2);
    }

    // CONVERSÕES ADICIONAIS
    printf("\n=== CONVERSÕES ADICIONAIS ===\n");

    // Mostra representações alternativas
    printf("Representação alternativa dos números:\n");

    // Para A
    printf("A:\n");
    printf("  Hexadecimal: %s\n", hex_A);
    printf("  Decimal: %d\n", decimal_A);
    printf("  Binário (completo): ");
    for (int i = 0; i < n_bits; i++) printf("%d", A[i]);
    printf("\n");

    // Para B
    printf("B:\n");
    printf("  Hexadecimal: %s\n", hex_B);
    printf("  Decimal: %d\n", decimal_B);
    printf("  Binário (completo): ");
    for (int i = 0; i < n_bits; i++) printf("%d", B[i]);
    printf("\n");

    // Para C (se não houve overflow)
    if (!overflow) {
        printf("C:\n");
        printf("  Hexadecimal: %s\n", hex_C);
        printf("  Decimal: %d\n", decimal_C);
        printf("  Binário (completo): ");
        for (int i = 0; i < n_bits; i++) printf("%d", C[i]);
        printf("\n");
    }

    // EXEMPLOS DE OVERFLOW
    printf("\n=== EXEMPLOS DE OVERFLOW COM %d BITS ===\n", n_bits);

    // Calcula exemplos de overflow
    long long metade_faixa = 1LL << (n_bits - 2); // Aproximadamente 1/4 da faixa positiva

    printf("Exemplos que causariam overflow positivo:\n");
    printf("  %lld + %lld = %lld > %lld (overflow)\n",
           metade_faixa * 3, metade_faixa * 2,
           metade_faixa * 5, maior_valor);

    printf("\nExemplos que causariam overflow negativo:\n");
    printf("  %lld + %lld = %lld < %lld (overflow)\n",
           -metade_faixa * 3, -metade_faixa * 2,
           -metade_faixa * 5, menor_valor);

    // TABELA DE CONVERSÃO HEXADECIMAL
    printf("\n=== TABELA DE CONVERSÃO HEXADECIMAL ===\n");
    printf("Hex | Bin   | Dec | Hex | Bin   | Dec\n");
    printf("----|-------|-----|-----|-------|----\n");
    for (int i = 0; i < 8; i++) {
        printf("  %X | %04d  | %3d |  %X | %04d  | %3d\n",
               i, i, i, i+8, i+8, i+8);
    }

    // CASOS DE TESTE SUGERIDOS
    printf("\n=== CASOS DE TESTE SUGERIDOS ===\n");

    printf("Para %d dígitos hex (%d bits):\n", n_hex, n_bits);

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

    printf("Maior positivo: %s = %lld\n", hex_max, maior_valor);
    printf("Menor negativo: %s = %lld\n", hex_min, menor_valor);

    printf("\nTeste sem overflow:\n");
    printf("  %s + %s (dois números pequenos)\n", hex_max, hex_min);

    printf("\nTeste com overflow positivo:\n");
    printf("  %s + 0001 (maior positivo + 1)\n", hex_max);

    printf("\nTeste com overflow negativo:\n");
    printf("  %s + FFFF (menor negativo + -1)\n", hex_min);

    // Libera memória alocada
    free(A);
    free(B);
    free(C);

    return 0;
}
