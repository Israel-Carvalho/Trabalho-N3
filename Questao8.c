#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    printf("Digite o número de dígitos decimais (n): ");
    scanf("%d", &n);

    // Cada dígito decimal é representado por 4 bits em BCD
    int total_bits = 4 * n;

    // Alocação dos vetores
    int *A = (int*)malloc(total_bits * sizeof(int));     // Minuendo BCD
    int *B = (int*)malloc(total_bits * sizeof(int));     // Subtraendo BCD
    int *C = (int*)malloc(total_bits * sizeof(int));     // Resultado BCD
    int *B_complemento = (int*)malloc(total_bits * sizeof(int)); // Complemento de 9 + 1 de B

    // Entrada do minuendo BCD
    printf("\nDigite os %d dígitos decimais do minuendo (A) em BCD (4 bits por dígito):\n", n);

    for (int digito = 0; digito < n; digito++) {
        printf("\nDígito decimal %d (posição %d):\n", n - digito - 1, digito);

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

    // Entrada do subtraendo BCD
    printf("\nDigite os %d dígitos decimais do subtraendo (B) em BCD (4 bits por dígito):\n", n);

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

    // ALGORITMO DE SUBTRAÇÃO BCD

    printf("\n=== EXECUTANDO SUBTRAÇÃO BCD ===\n");

    // Inicializa o vetor C com zeros
    for (int i = 0; i < total_bits; i++) {
        C[i] = 0;
    }

    // Primeiro, verificar se A >= B (para números sem sinal)
    printf("\n=== VERIFICAÇÃO INICIAL (A >= B?) ===\n");

    // Converte A e B para decimal para comparação
    int bcd_para_decimal(int *vetor, int total_digitos) {
        int decimal = 0;
        for (int digito = 0; digito < total_digitos; digito++) {
            int inicio = digito * 4;
            int valor_digito = 0;
            for (int bit = 0; bit < 4; bit++) {
                valor_digito = valor_digito * 2 + vetor[inicio + bit];
            }
            decimal = decimal * 10 + valor_digito;
        }
        return decimal;
    }

    int decimal_A = bcd_para_decimal(A, n);
    int decimal_B = bcd_para_decimal(B, n);

    printf("A (decimal): %d\n", decimal_A);
    printf("B (decimal): %d\n", decimal_B);

    if (decimal_A < decimal_B) {
        printf("\nERRO: Subtração não é possível! A < B (resultado seria negativo).\n");

        free(A);
        free(B);
        free(C);
        free(B_complemento);
        return 1;
    }

    printf("OK: A >= B, subtração pode prosseguir.\n");

    // Método: Subtração usando complemento de 9 + 1 (equivalente ao complemento de 10)
    printf("\n=== MÉTODO: COMPLEMENTO DE 9 + 1 ===\n");
    printf("A - B = A + (Complemento de 9 de B) + 1\n");
    printf("Ignora o carry final se houver\n");

    // Passo 1: Calcular complemento de 9 de cada dígito de B
    printf("\nPasso 1: Calculando complemento de 9 de B:\n");

    for (int digito = 0; digito < n; digito++) {
        int inicio = digito * 4;

        // Converte dígito BCD para decimal
        int valor_B = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor_B = valor_B * 2 + B[inicio + bit];
        }

        // Complemento de 9: 9 - valor_B
        int complemento_9 = 9 - valor_B;

        // Converte complemento de 9 para BCD
        int temp = complemento_9;
        for (int bit = 3; bit >= 0; bit--) {
            B_complemento[inicio + bit] = temp % 2;
            temp = temp / 2;
        }

        printf("  Dígito %d: B = %d, Complemento de 9 = %d = ",
               n - digito - 1, valor_B, complemento_9);
        for (int bit = 0; bit < 4; bit++) {
            printf("%d", B_complemento[inicio + bit]);
        }
        printf("\n");
    }

    // Passo 2: Somar A + complemento_de_9_de_B + 1
    printf("\nPasso 2: Somar A + complemento_de_9_de_B + 1:\n");

    int carry = 1; // Começa com 1 (o "+1" do complemento de 9 + 1)

    for (int digito = n - 1; digito >= 0; digito--) {
        printf("\n--- Dígito decimal %d ---\n", n - digito - 1);

        int inicio = digito * 4;

        // Soma bit a bit (4 bits do dígito)
        int soma_digito[4];
        for (int bit = 3; bit >= 0; bit--) {
            int indice = inicio + bit;
            int soma = A[indice] + B_complemento[indice] + carry;
            soma_digito[bit] = soma % 2;
            carry = soma / 2;
        }

        printf("  A: ");
        for (int bit = 0; bit < 4; bit++) printf("%d", A[inicio + bit]);
        printf("\n");

        printf("  Complemento de 9 de B: ");
        for (int bit = 0; bit < 4; bit++) printf("%d", B_complemento[inicio + bit]);
        printf("\n");

        printf("  Soma binária: ");
        for (int bit = 0; bit < 4; bit++) printf("%d", soma_digito[bit]);
        printf(", Carry para próximo dígito: %d\n", carry);

        // Passo 3: Verificar necessidade de ajuste BCD
        // Converter para decimal
        int valor_soma = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor_soma = valor_soma * 2 + soma_digito[bit];
        }

        printf("  Valor decimal da soma: %d\n", valor_soma);

        // Se houver carry da soma OU se o valor for inválido em BCD (>9)
        int precisa_ajustar = 0;
        int carry_original = carry;

        if (carry == 1) {
            printf("  Carry = 1, precisa ajustar BCD (+6)\n");
            precisa_ajustar = 1;
        } else if (valor_soma > 9) {
            printf("  Soma > 9, precisa ajustar BCD (+6)\n");
            precisa_ajustar = 1;
        } else {
            printf("  Sem ajuste necessário\n");
        }

        // Passo 4: Aplicar ajuste BCD se necessário
        if (precisa_ajustar) {
            // Soma 6 (0110) - ajuste BCD
            int ajuste[4] = {0, 1, 1, 0}; // 6 em binário

            int carry_ajuste = 0;
            for (int bit = 3; bit >= 0; bit--) {
                int soma = soma_digito[bit] + ajuste[bit] + carry_ajuste;
                soma_digito[bit] = soma % 2;
                carry_ajuste = soma / 2;
            }

            printf("  Após ajuste BCD (+6): ");
            for (int bit = 0; bit < 4; bit++) printf("%d", soma_digito[bit]);
            printf("\n");

            // O carry do ajuste substitui o carry original
            carry = carry_ajuste;
            printf("  Novo carry: %d\n", carry);
        }

        // Armazena resultado em C
        for (int bit = 0; bit < 4; bit++) {
            C[inicio + bit] = soma_digito[bit];
        }

        // Atualiza valor decimal do dígito resultado
        valor_soma = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor_soma = valor_soma * 2 + soma_digito[bit];
        }
        printf("  Dígito resultado final: %d\n", valor_soma);
    }

    // Passo 5: Se não houve carry final, precisamos tomar o complemento de 9 do resultado
    // No método complemento de 9 + 1:
    // - Se há carry final: resultado é positivo, ignora o carry
    // - Se não há carry final: resultado é negativo, toma complemento de 9
    // Como já verificamos que A >= B, sempre deve haver carry final

    printf("\nPasso 5: Verificação do carry final: %d\n", carry);

    if (carry == 0) {
        printf("ATENÇÃO: Sem carry final! Isso não deveria acontecer pois A >= B.\n");
        printf("Tomando complemento de 9 do resultado...\n");

        // Complemento de 9 do resultado
        for (int digito = 0; digito < n; digito++) {
            int inicio = digito * 4;

            // Converte dígito para decimal
            int valor_digito = 0;
            for (int bit = 0; bit < 4; bit++) {
                valor_digito = valor_digito * 2 + C[inicio + bit];
            }

            // Complemento de 9
            int complemento = 9 - valor_digito;

            // Converte para BCD
            int temp = complemento;
            for (int bit = 3; bit >= 0; bit--) {
                C[inicio + bit] = temp % 2;
                temp = temp / 2;
            }
        }
    } else {
        printf("OK: Carry final presente. Resultado é positivo.\n");
        // Ignora o carry final (já foi usado nos ajustes BCD)
    }

    // IMPRESSÃO DOS RESULTADOS
    printf("\n=== RESULTADOS ===\n");

    // Função para imprimir número BCD formatado
    void imprimir_bcd(int *vetor, int total_digitos, const char *nome) {
        printf("%s: ", nome);

        // Encontra o primeiro dígito não-zero
        int primeiro_digito = 0;
        int todos_zeros = 1;

        for (int digito = 0; digito < total_digitos; digito++) {
            int inicio = digito * 4;
            int digito_zero = 1;

            for (int bit = 0; bit < 4; bit++) {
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

        if (todos_zeros) {
            primeiro_digito = total_digitos - 1;
        }

        // Imprime cada dígito
        for (int digito = primeiro_digito; digito < total_digitos; digito++) {
            int inicio = digito * 4;

            printf("[");
            for (int bit = 0; bit < 4; bit++) {
                printf("%d", vetor[inicio + bit]);
            }
            printf("]");

            if (digito < total_digitos - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("\nNúmeros de entrada:\n");
    imprimir_bcd(A, n, "A (minuendo)");
    imprimir_bcd(B, n, "B (subtraendo)");
    imprimir_bcd(C, n, "C (resultado)");

    // CONVERSÃO PARA DECIMAL
    printf("\n=== EM DECIMAL ===\n");

    int decimal_C = bcd_para_decimal(C, n);

    printf("A: %d\n", decimal_A);
    printf("B: %d\n", decimal_B);
    printf("A - B (C): %d\n", decimal_C);

    printf("\n=== VERIFICAÇÃO ===\n");
    printf("%d - %d = %d", decimal_A, decimal_B, decimal_A - decimal_B);

    if (decimal_A - decimal_B == decimal_C) {
        printf(" ✓ CORRETO!\n");
    } else {
        printf(" ✗ INCORRETO! Esperado: %d\n", decimal_A - decimal_B);
    }

    // EXPLICAÇÃO DETALHADA DO MÉTODO
    printf("\n=== EXPLICAÇÃO DO MÉTODO COMPLEMENTO DE 9 + 1 ===\n");

    printf("Para subtração BCD A - B:\n");
    printf("1. Verificar se A >= B (para números sem sinal)\n");
    printf("2. Calcular complemento de 9 de B (9 - cada dígito de B)\n");
    printf("3. Somar A + complemento_de_9_de_B + 1\n");
    printf("4. Aplicar ajustes BCD (+6) quando necessário\n");
    printf("5. Se há carry final: resultado é positivo, ignora carry\n");
    printf("6. Se não há carry final: resultado é complemento de 9 do valor\n");
    printf("\nExemplo: 42 - 17 = 25\n");
    printf("  Complemento de 9 de 17: 82 (9-1=8, 9-7=2)\n");
    printf("  42 + 82 + 1 = 125\n");
    printf("  Ignora o 1 mais significativo: resultado = 25\n");

    // ALTERNATIVA: MÉTODO DIRETO DE SUBTRAÇÃO BCD
    printf("\n=== MÉTODO ALTERNATIVO: SUBTRAÇÃO DIRETA BCD ===\n");

    printf("Também poderíamos fazer subtração direta:\n");
    printf("Para cada dígito (da direita para a esquerda):\n");
    printf("1. Subtrair dígitos (com borrow se necessário)\n");
    printf("2. Se resultado < 0: adicionar 10 e setar borrow\n");
    printf("3. Verificar se resultado é BCD válido (0-9)\n");
    printf("4. Se não for: subtrair 6 (ajuste BCD reverso)\n");

    // TESTES DE CASOS ESPECIAIS
    printf("\n=== TESTANDO CASOS ESPECIAIS ===\n");

    // Teste: B = 0
    int B_zero = 1;
    for (int i = 0; i < total_bits; i++) {
        if (B[i] == 1) {
            B_zero = 0;
            break;
        }
    }

    if (B_zero) {
        printf("B é zero. A - 0 = A\n");
        printf("Resultado esperado: igual a A\n");

        // Verifica se C é igual a A
        int iguais = 1;
        for (int i = 0; i < total_bits; i++) {
            if (C[i] != A[i]) {
                iguais = 0;
                break;
            }
        }
        if (iguais) {
            printf("✓ Resultado correto: C = A\n");
        } else {
            printf("✗ Resultado incorreto: C ≠ A\n");
        }
    }

    // Teste: A = B
    if (decimal_A == decimal_B) {
        printf("A = B = %d\n", decimal_A);
        printf("A - B = 0\n");
        printf("Resultado esperado: todos dígitos zero\n");

        // Verifica se C é zero
        int C_zero = 1;
        for (int i = 0; i < total_bits; i++) {
            if (C[i] == 1) {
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

    // Teste: Subtração com borrow entre dígitos
    printf("\n=== EXEMPLOS DE SUBTRAÇÃO COM BORROW ===\n");

    printf("Exemplo 1: 42 - 17 = 25\n");
    printf("  Dígito unidades: 2 - 7 (borrow) → 12 - 7 = 5\n");
    printf("  Dígito dezenas: 4 - 1 - 1(borrow) = 2\n");
    printf("  Resultado: 25\n\n");

    printf("Exemplo 2: 100 - 1 = 99\n");
    printf("  Propagação de borrow através de zeros\n");

    // IMPLEMENTAÇÃO ALTERNATIVA PARA COMPARAÇÃO
    printf("\n=== IMPLEMENTANDO SUBTRAÇÃO DIRETA PARA VERIFICAÇÃO ===\n");

    int *C_direto = (int*)malloc(total_bits * sizeof(int));
    for (int i = 0; i < total_bits; i++) C_direto[i] = 0;

    int borrow = 0;
    int subtracao_possivel = 1;

    for (int digito = n - 1; digito >= 0; digito--) {
        int inicio = digito * 4;

        // Converte dígitos para decimal
        int valor_A = 0, valor_B = 0;
        for (int bit = 0; bit < 4; bit++) {
            valor_A = valor_A * 2 + A[inicio + bit];
            valor_B = valor_B * 2 + B[inicio + bit];
        }

        // Subtrai com borrow
        int resultado = valor_A - valor_B - borrow;

        if (resultado < 0) {
            resultado += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        // Converte resultado para BCD
        int temp = resultado;
        for (int bit = 3; bit >= 0; bit--) {
            C_direto[inicio + bit] = temp % 2;
            temp = temp / 2;
        }
    }

    if (borrow == 1) {
        printf("Subtração direta: borrow final indica A < B\n");
        printf("Mas já verificamos que A >= B, então não deveria acontecer.\n");
    } else {
        printf("Subtração direta concluída sem borrow final.\n");

        // Compara resultados
        int resultados_iguais = 1;
        for (int i = 0; i < total_bits; i++) {
            if (C[i] != C_direto[i]) {
                resultados_iguais = 0;
                break;
            }
        }

        if (resultados_iguais) {
            printf("✓ Ambos métodos produzem o mesmo resultado.\n");
        } else {
            printf("✗ Resultados diferentes entre os métodos.\n");
        }
    }

    free(C_direto);

    // Libera memória alocada
    free(A);
    free(B);
    free(C);
    free(B_complemento);

    return 0;
}
