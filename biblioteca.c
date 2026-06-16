#include <stdio.h>
#include <string.h>
 
#define MAX_LIVROS 100
 

typedef struct
{
    int id;
    char titulo[100];
    char autor[100];
    int ano;
} Livro;
 
Livro biblioteca[MAX_LIVROS];
int totalLivros = 0;
 
void limparBuffer(void)
{
    while (getchar() != '\n');
}
 
void cadastrarLivro(void)
{
    if (totalLivros >= MAX_LIVROS)
    {
        printf("Biblioteca cheia!\n");
        return;
    }
 
    Livro novoLivro;
    novoLivro.id = totalLivros + 1;
 
    limparBuffer();
 
    printf("\n--- CADASTRAR LIVRO ---\n");
    printf("Titulo: ");
    fgets(novoLivro.titulo, 100, stdin);
    novoLivro.titulo[strcspn(novoLivro.titulo, "\n")] = 0;
 
    printf("Autor: ");
    fgets(novoLivro.autor, 100, stdin);
    novoLivro.autor[strcspn(novoLivro.autor, "\n")] = 0;
 
    printf("Ano de publicacao: ");
    scanf("%d", &novoLivro.ano);
 
    biblioteca[totalLivros] = novoLivro;
    totalLivros++;
 
    printf("\nLivro cadastrado com sucesso! ID: %d\n", novoLivro.id);
}
 
void listarLivros(void)
{
    if (totalLivros == 0)
    {
        printf("\nNenhum livro cadastrado ainda.\n");
        return;
    }
 
    printf("\n======= LISTA DE LIVROS (%d no total) =======\n", totalLivros);
 
    // Laco que percorre e exibe todos os livros do vetor
    for (int i = 0; i < totalLivros; i++)
    {
        printf("\nID    : %d\n", biblioteca[i].id);
        printf("Titulo: %s\n", biblioteca[i].titulo);
        printf("Autor : %s\n", biblioteca[i].autor);
        printf("Ano   : %d\n", biblioteca[i].ano);
        printf("---------------------------------------------\n");
    }
}
 
void buscarLivro(void)
{
    char busca[100];
    limparBuffer();
 
    printf("\n--- BUSCAR LIVRO ---\n");
    printf("Digite o titulo (ou parte dele): ");
    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = 0;
 
    int encontrado = 0;
 
    printf("\n===== RESULTADO DA BUSCA =====\n");
 
    for (int i = 0; i < totalLivros; i++)
    {
        // strstr() verifica se o texto buscado existe dentro do titulo
        if (strstr(biblioteca[i].titulo, busca) != NULL)
        {
            printf("\nID    : %d\n", biblioteca[i].id);
            printf("Titulo: %s\n", biblioteca[i].titulo);
            printf("Autor : %s\n", biblioteca[i].autor);
            printf("Ano   : %d\n", biblioteca[i].ano);
            printf("---------------------------------------------\n");
            encontrado = 1;
        }
    }
 
    if (!encontrado)
    {
        printf("Nenhum livro encontrado com esse titulo.\n");
    }
}
 
void removerLivro(void)
{
    if (totalLivros == 0)
    {
        printf("\nNenhum livro cadastrado para remover.\n");
        return;
    }
 
    int id;
    printf("\n--- REMOVER LIVRO ---\n");
    printf("Digite o ID do livro a remover: ");
    scanf("%d", &id);
 
    int indice = -1;
 
    for (int i = 0; i < totalLivros; i++)
    {
        if (biblioteca[i].id == id)
        {
            indice = i;
            break;
        }
    }
 
    if (indice == -1)
    {
        printf("Livro com ID %d nao encontrado.\n", id);
        return;
    }
 
    printf("Removendo: \"%s\"...\n", biblioteca[indice].titulo);
 
    // Desloca os elementos para preencher o espaco do livro removido
    for (int i = indice; i < totalLivros - 1; i++)
    {
        biblioteca[i] = biblioteca[i + 1];
    }
 
    totalLivros--;
 
    for (int i = 0; i < totalLivros; i++)
    {
        biblioteca[i].id = i + 1;
    }
 
    printf("Livro removido com sucesso!\n");
}
 
void exibirMenu(void)
{
    printf("\n================================\n");
    printf("      SISTEMA DE BIBLIOTECA     \n");
    printf("================================\n");
    printf("1. Cadastrar livro\n");
    printf("2. Listar livros\n");
    printf("3. Buscar livro pelo nome\n");
    printf("4. Remover livro\n");
    printf("5. Sair do sistema\n");
    printf("================================\n");
    printf("Escolha uma opcao: ");
}
 
int main(void)
{
    int opcao;
 
    do
    {
        exibirMenu();
        scanf("%d", &opcao);
 
        switch (opcao)
        {
            case 1: cadastrarLivro(); break;
            case 2: listarLivros();   break;
            case 3: buscarLivro();    break;
            case 4: removerLivro();   break;
            case 5: printf("\nSaindo do sistema. Ate logo!\n"); break;
            default: printf("\nOpcao invalida! Digite um numero entre 1 e 5.\n");
        }
 
    } while (opcao != 5);
 
    return 0;
}