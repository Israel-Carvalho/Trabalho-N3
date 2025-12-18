#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    printf("Digite o número de dígitos decimais (n): ");
    scanf("%d", &n);

    // Cada dígito decimal é representado por 4 bits em BCD
    int total_bits = 4 * n;

    // Alocação dos vetores
    int *A = (int*)malloc(total_bits * sizeof(int));     // Primeiro número BCD
    int *B = (int*)malloc(total_bits * sizeof(int));     // Segundo número BCD
    int *C = (int*)malloc((total_bits + 4) * sizeof(int)); // Resultado BCD (+1 dígito extra)

    // Entrada do primeiro número BCD
    printf("\nDigite os %d dígitos decimais do primeiro número (A) em BCD (4 bits por dígito):\n", n);

    for (int digito = 0; digito < n; digito++) {
        printf("\nDígito decimal %d (posição %d):\n", n - digito - 1, digito);

        // Cada dígito decimal é armazenado como 4 bits
        // Digito mais significativo primeiro (índice 0)
        for (int bit = 0; bit < 4; bit++) {
            int indice = digito * 4 + bit;
            do {
                printf("  A[%d] (bit %d do dígito, 0 ou 1): ", indice, 3 - bit);
                scanf("%d", &A[indice]);
                if (A[indice] != 0 && A[indice] != 1) {
                    printf("Erro: Digite apenas 0 ou 1.\n");
                }
            } while (A[indice] != 0 && A[indice] != 1);
        }
    }

    // Entrada do segundo número BCD
    printf("\nDigite os %d dígitos decimais do segundo número (B) em BCD (4 bits por dígito):\n", n);

    for (int digito = 0; digito < n; digito++) {
        printf("\nDígito decimal %d (posição %d):\n", n - digito - 1, digito);

        for (int bit = 0; bit < 4; bit++) {
            int indice = digito * 4 + bit;
            do {
                printf("  B[%d] (bit %d do dígito, 0 ou 1): ", indice, 3 - bit);
                scanf("%d", &B[indice]);
                if (B[indice] != 0 && B[indice] != 1) {
                    printf("Erro: Digite apenas 0 ou 1.\n");
                }
            } while (B[indice] != 0 && B[indice] != 1);
        }
    }

    // ALGORITMO DE SOMA BCD

    printf("\n=== EXECUTANDO SOMA BCD ===\n");

    // Inicializa o vetor C com zeros
    for (int i = 0; i < total_bits + 4; i++) {
        C[i] = 0;
    }

    int carry = 0; // Vai-um inicial

    // Soma dígito por dígito, do menos significativo para o mais significativo
    // Cada dígito tem 4 bits
    for (int digito = n - 1; digito >= 0; digito--) {
        printf("\n--- Soma do dígito decimal %d ---\n", n - digito - 1);

        int inicio_digito = digito * 4;

        // Passo 1: Soma binária dos 4 bits do dígito atual
        printf("Passo 1: Soma binária dos 4 bits:\n");
        printf("  Dígito A: ");
        for (int i = 0; i < 4; i++) printf("%d", A[inicio_digito + i]);
        printf("\n");
        printf("  Dígito B: ");
        for (int i = 0; i < 4; i++) printf("%d", B[inicio_digito + i]);
        printf("\n");
        printf("  Carry anterior: %d\n", carry);

        // Soma os 4 bits mais o carry
        int soma_digito[4];
        for (int bit = 3; bit >= 0; bit--) {
            int indice = inicio_digito + bit;
            int soma = A[indice] + B[indice] + carry;
            soma_digito[bit] = soma % 2;
            carry = soma / 2;
        }

        printf("  Resultado binário: ");
        for (int i = 0; i < 4; i++) printf("%d", soma_digito[i]);
        printf(", Carry: %d\n", carry);

        // Passo 2: Verificar se o resultado é maior que 9 (1001)
        // Se for maior que 9 ou se houve carry, precisamos ajustar (+6 = 0110)

        // Converter os 4 bits para valor decimal
        int valor_decimal = 0;
        for (int i = 0; i < 4; i++) {
            valor_decimal = valor_decimal * 2 + soma_digito[i];
        }

        printf("Passo 2: Verificação e ajuste BCD:\n");
        printf("  Valor decimal do resultado: %d\n", valor_decimal);

        int precisa_ajustar = 0;

        if (carry == 1) {
            printf("  Houve carry, precisa ajustar (+6)\n");
            precisa_ajustar = 1;
        } else if (valor_decimal > 9) {
            printf("  Resultado > 9, precisa ajustar (+6)\n");
            precisa_ajustar = 1;
        } else {
            printf("  Resultado válido em BCD (0-9), sem ajuste necessário\n");
        }

        // Passo 3: Aplicar ajuste se necessário (+6 em binário = 0110)
        if (precisa_ajustar) {
            printf("Passo 3: Aplicando ajuste BCD (+6 = 0110):\n");

            // Soma 6 (0110) ao resultado
            int ajuste[4] = {0, 1, 1, 0}; // 6 em binário = 0110

            // Reseta o carry para a soma do ajuste
            int carry_ajuste = 0;

            for (int bit = 3; bit >= 0; bit--) {
                int soma = soma_digito[bit] + ajuste[bit] + carry_ajuste;
                soma_digito[bit] = soma % 2;
                carry_ajuste = soma / 2;
            }

            printf("  Resultado após ajuste: ");
            for (int i = 0; i < 4; i++) printf("%d", soma_digito[i]);
            printf("\n");

            // O carry do ajuste se torna o carry para o próximo dígito
            carry = carry_ajuste;
            printf("  Novo carry para próximo dígito: %d\n", carry);
        } else {
            // Se não precisar ajustar, mantém o carry atual
            printf("Passo 3: Sem ajuste necessário.\n");
        }

        // Armazena o dígito resultante em C
        // O resultado em C começa no índice 4 (para deixar espaço para um possível dígito extra)
        int inicio_digito_C = (digito + 1) * 4;
        for (int bit = 0; bit < 4; bit++) {
            C[inicio_digito_C + bit] = soma_digito[bit];
        }

        // Atualiza valor decimal após ajuste (se houver)
        valor_decimal = 0;
        for (int i = 0; i < 4; i++) {
            valor_decimal = valor_decimal * 2 + soma_digito[i];
        }
        printf("  Dígito BCD final: ");
        for (int i = 0; i < 4; i++) printf("%d", soma_digito[i]);
        printf(" = %d\n", valor_decimal);
    }

    // Se ainda houver carry após o último dígito, armazena como dígito extra
    if (carry == 1) {
        printf("\nCarry final: 1 -> adiciona dígito extra '1' (0001)\n");
        C[0] = 0;
        C[1] = 0;
        C[2] = 0;
        C[3] = 1; // 0001 = 1 em BCD
    } else {
        // Preenche o dígito extra com 0
        C[0] = 0;
        C[1] = 0;
        C[2] = 0;
        C[3] = 0;
    }

    // IMPRESSÃO DOS RESULTADOS
    printf("\n=== RESULTADOS ===\n");

    // Função para imprimir número BCD formatado
    void imprimir_bcd(int *vetor, int total_digitos, int bits_por_digito, const char *nome) {
        printf("%s: ", nome);

        // Encontra o primeiro dígito não-zero (ignorando zeros à esquerda)
        int primeiro_digito = 0;
        int todos_zeros = 1;

        for (int digito = 0; digito < total_digitos; digito++) {
            int inicio = digito * bits_por_digito;
            int digito_zero = 1;

            for (int bit = 0; bit < bits_por_digito; bit++) {
                if (vetor[inicio + bit] == 1) {
                    digito_zero = 0;
                    todos_zeros = 0;
                    break;
                }
            }

            if (!digito_zero) {
                primeiro_digito = digito;
                break;
            }
        }

        // Se todos os dígitos forem zero, imprime apenas o último dígito
        if (todos_zeros) {
            primeiro_digito = total_digitos - 1;
        }

        // Imprime cada dígito
        for (int digito = primeiro_digito; digito < total_digitos; digito++) {
            int inicio = digito * bits_por_digito;

            printf("[");
            for (int bit = 0; bit < bits_por_digito; bit++) {
                printf("%d", vetor[inicio + bit]);
            }
            printf("]");

            if (digito < total_digitos - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Imprime A e B agrupados em dígitos de 4 bits
    printf("\nNúmeros de entrada (cada [xxxx] é um dígito BCD de 4 bits):\n");
    imprimir_bcd(A, n, 4, "A");
    imprimir_bcd(B, n, 4, "B");

    // Imprime C (tem n+1 dígitos)
    printf("\nResultado da soma (C tem %d dígitos BCD):\n", n + 1);
    imprimir_bcd(C, n + 1, 4, "C");

    // CONVERSÃO PARA DECIMAL PARA VERIFICAÇÃO

    printf("\n=== EM DECIMAL ===\n");

    // Função para converter BCD para decimal
    int bcd_para_decimal(int *vetor, int total_digitos, int bits_por_digito) {
        int decimal = 0;

        for (int digito = 0; digito < total_digitos; digito++) {
            int inicio = digito * bits_por_digito;
            int valor_digito = 0;

            // Converte 4 bits para valor decimal
            for (int bit = 0; bit < bits_por_digito; bit++) {
                valor_digito = valor_digito * 2 + vetor[inicio + bit];
            }

            // Se o valor for maior que 9, não é BCD válido
            if (valor_digito > 9) {
                printf("AVISO: Dígito BCD inválido (>9) na posição %d\n", digito);
            }

            decimal = decimal * 10 + valor_digito;
        }

        return decimal;
    }

    // Converte A, B e C para decimal
    int decimal_A = bcd_para_decimal(A, n, 4);
    int decimal_B = bcd_para_decimal(B, n, 4);
    int decimal_C = bcd_para_decimal(C, n + 1, 4);

    printf("A (decimal): %d\n", decimal_A);
    printf("B (decimal): %d\n", decimal_B);
    printf("C (decimal): %d\n", decimal_C);

    printf("\n=== VERIFICAÇÃO ===\n");
    printf("%d + %d = %d", decimal_A, decimal_B, decimal_A + decimal_B);

    if (decimal_A + decimal_B == decimal_C) {
        printf(" ✓ CORRETO!\n");
    } else {
        printf(" ✗ INCORRETO! Esperado: %d\n", decimal_A + decimal_B);
    }

    // IMPRIME DETALHES DO CÁLCULO

    printf("\n=== DETALHES DA SOMA BCD ===\n");

    // Mostra cada dígito com seu valor decimal
    printf("\nValor de cada dígito:\n");

    printf("A: ");
    for (int digito = 0; digito < n; digito++) {
        int inicio = digito * 4;
        int valor = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor = valor * 2 + A[inicio + bit];
        }
        printf("%d ", valor);
    }
    printf("\n");

    printf("B: ");
    for (int digito = 0; digito < n; digito++) {
        int inicio = digito * 4;
        int valor = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor = valor * 2 + B[inicio + bit];
        }
        printf("%d ", valor);
    }
    printf("\n");

    printf("C: ");
    for (int digito = 0; digito < n + 1; digito++) {
        int inicio = digito * 4;
        int valor = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor = valor * 2 + C[inicio + bit];
        }
        printf("%d ", valor);
    }
    printf("\n");

    // EXPLICAÇÃO DO AJUSTE BCD
    printf("\n=== EXPLICAÇÃO DO AJUSTE BCD ===\n");
    printf("Em BCD, cada dígito decimal é representado por 4 bits (0-9 = 0000-1001).\n");
    printf("Quando somamos dois dígitos BCD:\n");
    printf("1. Primeiro somamos como binário normal\n");
    printf("2. Se o resultado for > 9 OU se houver carry:\n");
    printf("   - Somamos 6 (0110) ao resultado\n");
    printf("   - Isso 'corrige' o resultado para ficar no intervalo 0-9\n");
    printf("   - O carry resultante vai para o próximo dígito\n");
    printf("\nExemplo: 8 + 5 = 13\n");
    printf("  8 em BCD: 1000\n");
    printf("  5 em BCD: 0101\n");
    printf("  Soma binária: 1000 + 0101 = 1101 (13 em binário, mas inválido em BCD)\n");
    printf("  Como 1101 > 9, soma 6: 1101 + 0110 = 10011\n");
    printf("  Resultado: dígito menos significativo: 0011 (3), carry: 1\n");
    printf("  Resultado final: 0001 0011 = 13 em BCD\n");

    // TESTES DE CASOS ESPECIAIS
    printf("\n=== TESTANDO CASOS ESPECIAIS ===\n");

    // Teste: A = 0
    int A_zero = 1;
    for (int i = 0; i < total_bits; i++) {
        if (A[i] == 1) {
            A_zero = 0;
            break;
        }
    }

    if (A_zero) {
        printf("A é zero. 0 + B = B\n");
        printf("Resultado esperado: igual a B\n");
    }

    // Teste: B = 0
    int B_zero = 1;
    for (int i = 0; i < total_bits; i++) {
        if (B[i] == 1) {
            B_zero = 0;
            break;
        }
    }

    if (B_zero) {
        printf("B é zero. A + 0 = A\n");
        printf("Resultado esperado: igual a A\n");
    }

    // Teste: Soma com carry no dígito mais significativo
    if (carry == 1) {
        printf("Houve carry no dígito mais significativo.\n");
        printf("Resultado tem %d dígitos em vez de %d.\n", n + 1, n);
    }

    // EXEMPLOS DE SOMA BCD
    printf("\n=== EXEMPLOS DE SOMA BCD ===\n");

    printf("Exemplo 1: 19 + 27 = 46\n");
    printf("  19 em BCD: [0001] [1001]\n");
    printf("  27 em BCD: [0010] [0111]\n");
    printf("  Resultado: [0100] [0110] = 46\n\n");

    printf("Exemplo 2: 48 + 57 = 105\n");
    printf("  48 em BCD: [0100] [1000]\n");
    printf("  57 em BCD: [0101] [0111]\n");
    printf("  Resultado: [0001] [0000] [0101] = 105 (3 dígitos)\n");

    // Libera memória alocada
    free(A);
    free(B);
    free(C);

    return 0;
}
