#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char nome[50];
    int quantidade;
    float preco;
} Produto;

Produto produtos[MAX];
int total = 0;

void salvar() {
    FILE *arquivo = fopen("estoque.txt", "w");

    if (arquivo == NULL) {
        printf("Erro ao salvar arquivo.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        fprintf(arquivo, "%d %s %d %.2f\n",
                produtos[i].id,
                produtos[i].nome,
                produtos[i].quantidade,
                produtos[i].preco);
    }

    fclose(arquivo);
}

void carregar() {
    FILE *arquivo = fopen("estoque.txt", "r");

    if (arquivo == NULL)
        return;

    while (fscanf(arquivo, "%d %s %d %f",
                  &produtos[total].id,
                  produtos[total].nome,
                  &produtos[total].quantidade,
                  &produtos[total].preco) != EOF) {
        total++;
    }

    fclose(arquivo);
}

void cadastrar() {
    if (total >= MAX) {
        printf("Limite de produtos atingido.\n");
        return;
    }

    Produto p;

    printf("ID: ");
    scanf("%d", &p.id);

    printf("Nome: ");
    scanf("%s", p.nome);

    printf("Quantidade: ");
    scanf("%d", &p.quantidade);

    printf("Preco: ");
    scanf("%f", &p.preco);

    produtos[total] = p;
    total++;

    salvar();

    printf("Produto cadastrado com sucesso.\n");
}

void listar() {
    if (total == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("\nID: %d\n", produtos[i].id);
        printf("Nome: %s\n", produtos[i].nome);
        printf("Quantidade: %d\n", produtos[i].quantidade);
        printf("Preco: %.2f\n", produtos[i].preco);

        if (produtos[i].quantidade < 5) {
            printf("⚠ Estoque baixo!\n");
        }
    }
}

void vender() {
    int id, quantidade;

    printf("ID do produto: ");
    scanf("%d", &id);

    printf("Quantidade a vender: ");
    scanf("%d", &quantidade);

    for (int i = 0; i < total; i++) {
        if (produtos[i].id == id) {

            if (produtos[i].quantidade < quantidade) {
                printf("Estoque insuficiente.\n");
                return;
            }

            produtos[i].quantidade -= quantidade;
            salvar();

            printf("Venda realizada com sucesso.\n");
            return;
        }
    }

    printf("Produto nao encontrado.\n");
}

int main() {
    int opcao;

    carregar();

    do {
        printf("\n=== Sistema de Controle de Estoque ===\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Vender produto\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrar();
                break;
            case 2:
                listar();
                break;
            case 3:
                vender();
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}