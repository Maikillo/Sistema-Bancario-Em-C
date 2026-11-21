#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#include <ctype.h>

/* Exercício de Marcos e Thierry. Contas demonstrativas, sem dados reais. */
static int linha(const char *mensagem, char *buffer, size_t tamanho) {
    printf("%s", mensagem);
    if (!fgets(buffer, (int)tamanho, stdin)) return 0;
    if (!strchr(buffer, '\n') && !feof(stdin)) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        buffer[0] = '\0'; return 1;
    }
    buffer[strcspn(buffer, "\r\n")] = '\0'; return 1;
}

static int numero(const char *mensagem, double *valor) {
    char buffer[128], *fim;
    while (linha(mensagem, buffer, sizeof buffer)) {
        errno = 0; *valor = strtod(buffer, &fim);
        while (isspace((unsigned char)*fim)) fim++;
        if (fim != buffer && *fim == '\0' && errno != ERANGE && isfinite(*valor)) return 1;
        puts("Informe um número válido, usando ponto para decimais.");
    }
    return 0;
}

int main(void) {
    const char *contas[] = {"demo-001", "demo-002"};
    const char *senhas[] = {"demo123", "demo456"};
    double saldos[] = {100.0, 100.0};
    char conta[64], senha[64]; int usuario = -1;
    puts("SIMULADOR BANCÁRIO DIDÁTICO — dados somente em memória");
    puts("Acessos fictícios: demo-001 / demo123 e demo-002 / demo456");
    while (usuario < 0) {
        if (!linha("Conta: ", conta, sizeof conta) || !linha("Senha: ", senha, sizeof senha)) return 0;
        for (int i = 0; i < 2; i++) if (!strcmp(conta, contas[i]) && !strcmp(senha, senhas[i])) usuario = i;
        if (usuario < 0) puts("Conta ou senha inválidos.");
    }
    for (;;) {
        double opcao, valor;
        puts("1 Saldo | 2 Saque | 3 Depósito | 4 Transferência | 5 Relatório | 6 Sair");
        if (!numero("Opção: ", &opcao) || opcao == 6) return 0;
        if (opcao == 1 || opcao == 5) {
            printf("Saldo da conta %s: R$ %.2f\n", contas[usuario], saldos[usuario]); continue;
        }
        if (opcao != 2 && opcao != 3 && opcao != 4) { puts("Opção inválida."); continue; }
        int destino = 1 - usuario;
        if (opcao == 4) {
            if (!linha("Conta de destino: ", conta, sizeof conta)) return 0;
            if (strcmp(conta, contas[destino])) { puts("Destino inválido ou igual à própria conta."); continue; }
        }
        if (!numero("Valor: ", &valor)) return 0;
        if (valor <= 0 || valor > 1000000000.0) { puts("Valor deve ser positivo e até 1 bilhão."); continue; }
        if (opcao == 3) {
            if (saldos[usuario] > 1000000000.0 - valor) { puts("Limite de saldo excedido."); continue; }
            saldos[usuario] += valor;
        } else {
            if (valor > saldos[usuario]) { puts("Saldo insuficiente."); continue; }
            if (opcao == 4 && saldos[destino] > 1000000000.0 - valor) { puts("Limite de destino excedido."); continue; }
            saldos[usuario] -= valor;
            if (opcao == 4) saldos[destino] += valor;
        }
        printf("Operação concluída. Saldo: R$ %.2f\n", saldos[usuario]);
    }
}
