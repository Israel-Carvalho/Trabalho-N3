#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    printf("Digite o número de bits (n): ");
    scanf("%d", &n);

    // Verifica se n é válido
    if (n <= 0) {
        printf("Erro: n deve ser maior que 0.\n");
        return 1;
    }

    // Alocação dos vetores
    int *A = (int*)malloc(n * sizeof(int));     // Dividendo (n bits)
    int *B = (int*)malloc(n * sizeof(int));     // Divisor (n bits)
    int *C = (int*)malloc(n * sizeof(int));     // Quociente (n bits)
    int *R = (int*)malloc(n * sizeof(int));     // Resto (n bits)
    int *M = (int*)malloc(n * sizeof(int));     // Divisor para operações

    // Entrada do dividendo
    printf("\nDigite os %d bits do dividendo (A):\n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("A[%d] (0 ou 1): ", i);
            scanf("%d", &A[i]);
            if (A[i] != 0 && A[i] != 1) {
                printf("Erro: Digite apenas 0 ou 1.\n");
            }
        } while (A[i] != 0 && A[i] != 1);
    }

    // Entrada do divisor
    printf("\nDigite os %d bits do divisor (B):\n", n);
    for (int i = 0; i < n; i++) {
        do {
            printf("B[%d] (0 ou 1): ", i);
            scanf("%d", &B[i]);
            if (B[i] != 0 && B[i] != 1) {
                printf("Erro: Digite apenas 0 ou 1.\n");
            }
        } while (B[i] != 0 && B[i] != 1);
    }

    // Verifica se o divisor é zero
    int divisor_zero = 1;
    for (int i = 0; i < n; i++) {
        if (B[i] == 1) {
            divisor_zero = 0;
            break;
        }
    }

    if (divisor_zero) {
        printf("\nERRO: Divisão por zero não é permitida!\n");

        // Libera memória alocada
        free(A);
        free(B);
        free(C);
        free(R);
        free(M);

        return 1;
    }

    // ALGORITMO DE DIVISÃO RESTAURADORA

    printf("\n=== EXECUTANDO ALGORITMO DE DIVISÃO RESTAURADORA ===\n");

    // Inicialização
    for (int i = 0; i < n; i++) {
        R[i] = 0;           // Resto inicializado com 0
        C[i] = 0;           // Quociente inicializado com 0
        M[i] = B[i];        // Copia o divisor para M
    }

    // Função para subtrair binários (sem sinal)
    void subtrair_binarios(int *a, int *b, int *resultado, int bits) {
        int borrow = 0;
        for (int i = bits - 1; i >= 0; i--) {
            int diferenca = a[i] - b[i] - borrow;
            if (diferenca >= 0) {
                resultado[i] = diferenca;
                borrow = 0;
            } else {
                resultado[i] = diferenca + 2; // +2 porque estamos em binário
                borrow = 1;
            }
        }
    }

    // Função para somar binários
    void somar_binarios(int *a, int *b, int *resultado, int bits) {
        int carry = 0;
        for (int i = bits - 1; i >= 0; i--) {
            int soma = a[i] + b[i] + carry;
            resultado[i] = soma % 2;
            carry = soma / 2;
        }
    }

    // Função para deslocar à esquerda
    void deslocar_esquerda(int *vetor, int bits) {
        for (int i = 0; i < bits - 1; i++) {
            vetor[i] = vetor[i + 1];
        }
        vetor[bits - 1] = 0; // Preenche com 0 à direita
    }

    // Função para comparar dois números binários
    // Retorna: 1 se a >= b, 0 se a < b
    int maior_ou_igual(int *a, int *b, int bits) {
        for (int i = 0; i < bits; i++) {
            if (a[i] > b[i]) return 1;
            if (a[i] < b[i]) return 0;
        }
        return 1; // São iguais
    }

    // Função para imprimir estado atual
    void imprimir_estado(int passo, int *R, int *C, int *M, int bits) {
        printf("Passo %d:\n", passo);
        printf("  Resto (R):    ");
        for (int i = 0; i < bits; i++) printf("%d", R[i]);
        printf("\n");
        printf("  Quociente (C):");
        for (int i = 0; i < bits; i++) printf("%d", C[i]);
        printf("\n");
        printf("  Divisor (M):  ");
        for (int i = 0; i < bits; i++) printf("%d", M[i]);
        printf("\n");
    }

    // Executa o algoritmo de divisão
    printf("\n=== INICIALIZAÇÃO ===\n");
    imprimir_estado(0, R, C, M, n);

    // Para cada bit do dividendo
    for (int i = 0; i < n; i++) {
        printf("\n=== ITERAÇÃO %d ===\n", i + 1);

        // Passo 1: Desloca R e C para a esquerda
        printf("1. Deslocando R e C para a esquerda...\n");

        // Desloca R
        deslocar_esquerda(R, n);

        // Pega o próximo bit do dividendo e coloca no bit menos significativo de R
        R[n - 1] = A[i];

        // Desloca C
        deslocar_esquerda(C, n);

        printf("   Após deslocamento:\n");
        printf("   R: ");
        for (int j = 0; j < n; j++) printf("%d", R[j]);
        printf("\n");
        printf("   C: ");
        for (int j = 0; j < n; j++) printf("%d", C[j]);
        printf("\n");

        // Passo 2: Subtrai M de R
        printf("2. Subtraindo M de R (R = R - M)...\n");
        int *R_temp = (int*)malloc(n * sizeof(int));
        subtrair_binarios(R, M, R_temp, n);

        printf("   R - M = ");
        for (int j = 0; j < n; j++) printf("%d", R_temp[j]);
        printf("\n");

        // Passo 3: Verifica se o resultado é negativo
        // Se R_temp < 0 (significaria borrow no bit mais significativo), mas
        // nossa função de subtração não retorna sinal, então verificamos se R < M antes
        // Se R >= M antes da subtração, então R_temp >= 0

        if (maior_ou_igual(R, M, n)) {
            // R >= M, então a subtração é válida
            printf("3. R >= M, então a subtração é válida.\n");
            printf("   Atualizando R com o resultado da subtração.\n");

            // Copia R_temp para R
            for (int j = 0; j < n; j++) {
                R[j] = R_temp[j];
            }

            // Define o bit menos significativo do quociente como 1
            C[n - 1] = 1;
            printf("   Definindo bit do quociente C[%d] = 1\n", n - 1);
        } else {
            // R < M, então a subtração não é válida (resultado seria negativo)
            printf("3. R < M, então a subtração não é válida.\n");
            printf("   Mantendo R original.\n");
            printf("   Definindo bit do quociente C[%d] = 0\n", n - 1);
            C[n - 1] = 0;

            // Não precisamos restaurar R porque não modificamos
            // Na divisão restauradora tradicional, faríamos R = R + M aqui
            // Mas como não modificamos R, não precisamos restaurar
        }

        free(R_temp);

        printf("   Estado após iteração %d:\n", i + 1);
        printf("   R: ");
        for (int j = 0; j < n; j++) printf("%d", R[j]);
        printf("\n");
        printf("   C: ");
        for (int j = 0; j < n; j++) printf("%d", C[j]);
        printf("\n");
    }

    // Após todas as iterações, R contém o resto final
    // Não precisamos restaurar porque nunca deixamos R negativo

    // IMPRESSÃO DOS RESULTADOS
    printf("\n=== RESULTADOS FINAIS ===\n");

    printf("Dividendo A: ");
    for (int i = 0; i < n; i++) printf("%d", A[i]);
    printf("\n");

    printf("Divisor B:   ");
    for (int i = 0; i < n; i++) printf("%d", B[i]);
    printf("\n");

    printf("Quociente C: ");

    // Ignora zeros à esquerda no quociente
    int comecou = 0;
    for (int i = 0; i < n; i++) {
        if (C[i] == 1 || comecou || i == n - 1) {
            comecou = 1;
            printf("%d", C[i]);
        }
    }
    printf("\n");

    printf("Resto R:     ");

    // Ignora zeros à esquerda no resto
    comecou = 0;
    for (int i = 0; i < n; i++) {
        if (R[i] == 1 || comecou || i == n - 1) {
            comecou = 1;
            printf("%d", R[i]);
        }
    }
    printf("\n");

    // CÁLCULO DOS VALORES DECIMAIS PARA VERIFICAÇÃO
    printf("\n=== EM DECIMAL ===\n");

    // Converte A para decimal
    int decimal_A = 0;
    for (int i = 0; i < n; i++) {
        decimal_A = decimal_A * 2 + A[i];
    }

    // Converte B para decimal
    int decimal_B = 0;
    for (int i = 0; i < n; i++) {
        decimal_B = decimal_B * 2 + B[i];
    }

    // Converte C para decimal
    int decimal_C = 0;
    for (int i = 0; i < n; i++) {
        decimal_C = decimal_C * 2 + C[i];
    }

    // Converte R para decimal
    int decimal_R = 0;
    for (int i = 0; i < n; i++) {
        decimal_R = decimal_R * 2 + R[i];
    }

    printf("Dividendo A: %d\n", decimal_A);
    printf("Divisor B:   %d\n", decimal_B);
    printf("Quociente C: %d\n", decimal_C);
    printf("Resto R:     %d\n", decimal_R);

    // Verificação
    printf("\n=== VERIFICAÇÃO ===\n");
    printf("%d ÷ %d = %d com resto %d\n", decimal_A, decimal_B, decimal_C, decimal_R);
    printf("Verificação: %d × %d + %d = %d", decimal_B, decimal_C, decimal_R,
           decimal_B * decimal_C + decimal_R);

    if (decimal_B * decimal_C + decimal_R == decimal_A) {
        printf(" ✓ CORRETO!\n");
    } else {
        printf(" ✗ INCORRETO!\n");
    }

    // ANÁLISE DO RESULTADO
    printf("\n=== ANÁLISE DO RESULTADO ===\n");

    if (decimal_R < decimal_B) {
        printf("O resto (%d) é menor que o divisor (%d), como esperado.\n", decimal_R, decimal_B);
    } else {
        printf("ATENÇÃO: O resto (%d) não é menor que o divisor (%d)!\n", decimal_R, decimal_B);
    }

    // TESTES DE CASOS ESPECIAIS
    printf("\n=== TESTANDO CASOS ESPECIAIS ===\n");

    // Teste: Divisão por 1
    int B_um = 1;
    for (int i = 0; i < n - 1; i++) {
        if (B[i] != 0) {
            B_um = 0;
            break;
        }
    }
    if (B[n-1] != 1) B_um = 0;

    if (B_um) {
        printf("Divisor é 1. Quociente = Dividendo, Resto = 0\n");
        printf("Quociente esperado: %d\n", decimal_A);
        printf("Resto esperado: 0\n");
    }

    // Teste: Dividendo < Divisor
    if (decimal_A < decimal_B) {
        printf("Dividendo (%d) < Divisor (%d)\n", decimal_A, decimal_B);
        printf("Quociente esperado: 0\n");
        printf("Resto esperado: %d (o próprio dividendo)\n", decimal_A);
    }

    // Teste: Dividendo = Divisor
    if (decimal_A == decimal_B) {
        printf("Dividendo = Divisor = %d\n", decimal_A);
        printf("Quociente esperado: 1\n");
        printf("Resto esperado: 0\n");
    }

    // Teste: Dividendo = 0
    int A_zero = 1;
    for (int i = 0; i < n; i++) {
        if (A[i] != 0) {
            A_zero = 0;
            break;
        }
    }

    if (A_zero) {
        printf("Dividendo é 0.\n");
        printf("Quociente esperado: 0\n");
        printf("Resto esperado: 0\n");
    }

    // EXEMPLOS DE DIVISÃO
    printf("\n=== EXEMPLOS DE DIVISÃO BINÁRIA ===\n");

    printf("Exemplo 1: 1010 (10) ÷ 0010 (2) = 0101 (5) resto 0\n");
    printf("Exemplo 2: 1101 (13) ÷ 0011 (3) = 0100 (4) resto 1\n");
    printf("Exemplo 3: 1001 (9) ÷ 0100 (4) = 0010 (2) resto 1\n");

    // Algoritmo passo a passo simplificado
    printf("\n=== ALGORITMO DE DIVISÃO RESTAURADORA (passo a passo) ===\n");
    printf("Para cada bit do dividendo (da esquerda para a direita):\n");
    printf("1. Desloca resto e quociente para a esquerda\n");
    printf("2. Coloca próximo bit do dividendo no bit menos significativo do resto\n");
    printf("3. Subtrai divisor do resto\n");
    printf("4. Se resultado >= 0:\n");
    printf("   - Atualiza resto com resultado\n");
    printf("   - Define bit do quociente como 1\n");
    printf("5. Se resultado < 0:\n");
    printf("   - Mantém resto original (ou soma divisor de volta)\n");
    printf("   - Define bit do quociente como 0\n");

    // Libera memória alocada
    free(A);
    free(B);
    free(C);
    free(R);
    free(M);

    return 0;
}
