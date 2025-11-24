#include <stdio.h>
#include <string.h>
#include <locale.h>

//DADOS COMPOSTOS:Definição da Struct
//"molde" de um produto no sistema
struct Produto {
    char nome[50];
    float preco;
    int quantidade;
    int tipo;
};

//Variáveis Globais
struct Produto estoque[100];
int totalProdutos = 0;

//MODULARIZAÇÃO:Protótipos das Funções
void menuPrincipal();
void cadastrarProduto();
void listarProdutos();
void calcularRelatorioFinal();
float calcularDesconto(float valorTotal, int tipo);
void limparBuffer();

//ESTRUTURA SEQUENCIAL:Início do Programa
int main() {
    setlocale(LC_ALL, "Portuguese"); // Para acentuação
    menuPrincipal();
    return 0;
}

//Implementação das Funções

void menuPrincipal() {
    int opcao;
    //ESTRUTURA DE REPETIÇÃO:Menu
    do {
        printf("\n=== SISTEMA DE SUPERMERCADO (VERSAO FINAL) ===\n");
        printf("1. Cadastrar Produto\n");
        printf("2. Listar Produtos\n");
        printf("3. Relatorio Geral (Total e Estoque)\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBuffer();

        // --- [ETAPA 2] ESTRUTURA DE DECISÃO: Switch do Menu ---
        switch(opcao) {
            case 1: cadastrarProduto(); break;
            case 2: listarProdutos(); break;
            case 3: calcularRelatorioFinal(); break;
            case 0: printf("Encerrando sistema...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
}

void cadastrarProduto() {
    if(totalProdutos >= 100) {
        printf("Erro: Memória cheia!\n");
        return;
    }

    printf("\n--- NOVO PRODUTO ---\n");
    printf("Nome: ");
    // [ETAPA 4] Acesso aos dados via array de struct
    fgets(estoque[totalProdutos].nome, 50, stdin);
    estoque[totalProdutos].nome[strcspn(estoque[totalProdutos].nome, "\n")] = 0; // Remove o \n

    printf("Preco: ");
    scanf("%f", &estoque[totalProdutos].preco);

    printf("Quantidade: ");
    scanf("%d", &estoque[totalProdutos].quantidade);

    // Validação do tipo (do-while)
    do {
        printf("Tipo (1-Alimenticio, 2-Eletronico, 3-Vestuario): ");
        scanf("%d", &estoque[totalProdutos].tipo);
    } while(estoque[totalProdutos].tipo < 1 || estoque[totalProdutos].tipo > 3);
    
    limparBuffer();
    totalProdutos++;
    printf("Produto cadastrado com sucesso!\n");
}

// --- [ETAPA 5] Função com Lógica de Negócio Isolada ---
float calcularDesconto(float valorTotal, int tipo) {
    float percDesconto = 0.0;

    // Lógica por Valor (Etapa 2)
    if (valorTotal >= 500) {
        percDesconto += 0.10; // 10%
    } else if (valorTotal >= 200) {
        percDesconto += 0.05; // 5%
    }

    // Lógica por Tipo (Etapa 2)
    switch (tipo) {
        case 1: percDesconto += 0.02; break; // +2%
        case 2: percDesconto += 0.03; break; // +3%
        case 3: percDesconto += 0.05; break; // +5%
    }

    return valorTotal * percDesconto;
}

void listarProdutos() {
    printf("\n--- LISTAGEM DE PRODUTOS ---\n");
    printf("%-20s | %-10s | %-10s | %-10s\n", "NOME", "TOTAL", "DESC.", "FINAL");
    
    for(int i = 0; i < totalProdutos; i++) {
        float totalItem = estoque[i].preco * estoque[i].quantidade;
        float valorDesc = calcularDesconto(totalItem, estoque[i].tipo);
        float totalFinal = totalItem - valorDesc;

        printf("%-20s | R$ %-7.2f | R$ %-7.2f | R$ %-7.2f\n", 
            estoque[i].nome, totalItem, valorDesc, totalFinal);
    }
}

void calcularRelatorioFinal() {
    float somaEstoque = 0.0;
    int qtdItens = 0;

    for(int i = 0; i < totalProdutos; i++) {
        somaEstoque += estoque[i].preco * estoque[i].quantidade;
        qtdItens += estoque[i].quantidade;
    }

    printf("\n--- RELATORIO GERAL ---\n");
    printf("Produtos Cadastrados: %d\n", totalProdutos);
    printf("Total de Itens Fisicos: %d\n", qtdItens);
    printf("Valor Bruto do Estoque: R$ %.2f\n", somaEstoque);
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}