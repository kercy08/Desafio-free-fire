#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITENS 10

// ----------------------------------------------------------
// STRUCT Item: representa um objeto da mochila do jogador
// ----------------------------------------------------------
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// ----------------------------------------------------------
// Protótipos das funções
// ----------------------------------------------------------
void inserirItem(Item mochila[], int *total);
void removerItem(Item mochila[], int *total);
void listarItens(Item mochila[], int total);
void buscarItem(Item mochila[], int total);

// ----------------------------------------------------------
// Função principal
// ----------------------------------------------------------
int main() {
    Item mochila[MAX_ITENS];
    int total = 0;
    int opcao;

    do {
        printf("\n======= SISTEMA DE INVENTÁRIO =======\n");
        printf("1 - Cadastrar item\n");
        printf("2 - Remover item\n");
        printf("3 - Listar itens\n");
        printf("4 - Buscar item\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // limpar buffer

        switch (opcao) {
            case 1:
                inserirItem(mochila, &total);
                break;
            case 2:
                removerItem(mochila, &total);
                break;
            case 3:
                listarItens(mochila, total);
                break;
            case 4:
                buscarItem(mochila, total);
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}

// ----------------------------------------------------------
// INSERIR ITEM
// ----------------------------------------------------------
void inserirItem(Item mochila[], int *total) {
    if (*total >= MAX_ITENS) {
        printf("A mochila está cheia! (10 itens)\n");
        return;
    }

    printf("\n--- Cadastro de Item ---\n");

    printf("Nome do item: ");
    fgets(mochila[*total].nome, 30, stdin);
    mochila[*total].nome[strcspn(mochila[*total].nome, "\n")] = '\0';

    printf("Tipo do item (arma, municao, cura): ");
    fgets(mochila[*total].tipo, 20, stdin);
    mochila[*total].tipo[strcspn(mochila[*total].tipo, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &mochila[*total].quantidade);
    getchar(); // limpar buffer

    (*total)++;

    printf("Item cadastrado com sucesso!\n");
}

// ----------------------------------------------------------
// REMOVER ITEM
// ----------------------------------------------------------
void removerItem(Item mochila[], int *total) {
    char nomeBusca[30];
    int i, j;

    if (*total == 0) {
        printf("A mochila está vazia!\n");
        return;
    }

    printf("\nNome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    // Busca sequencial
    for (i = 0; i < *total; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            // Desloca todos para esquerda
            for (j = i; j < *total - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            (*total)--;
            printf("Item removido com sucesso!\n");
            return;
        }
    }

    printf("Item não encontrado!\n");
}

// ----------------------------------------------------------
// LISTAR ITENS
// ----------------------------------------------------------
void listarItens(Item mochila[], int total) {
    int i;

    printf("\n======= ITENS DA MOCHILA =======\n");
    if (total == 0) {
        printf("Nenhum item cadastrado.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        printf("\nItem %d:\n", i + 1);
        printf("Nome: %s\n", mochila[i].nome);
        printf("Tipo: %s\n", mochila[i].tipo);
        printf("Quantidade: %d\n", mochila[i].quantidade);
    }
}

// ----------------------------------------------------------
// BUSCAR ITEM (BUSCA SEQUENCIAL)
// ----------------------------------------------------------
void buscarItem(Item mochila[], int total) {
    char nomeBusca[30];
    int i;

    printf("\nNome do item a buscar: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    for (i = 0; i < total; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("\nItem encontrado!\n");
            printf("Nome: %s\n", mochila[i].nome);
            printf("Tipo: %s\n", mochila[i].tipo);
            printf("Quantidade: %d\n", mochila[i].quantidade);
            return;
        }
    }

    printf("Item não encontrado!\n");
}
