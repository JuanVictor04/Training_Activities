#include <stdio.h>

void LampadaSala(void)
{
    printf("Sala acesa.\n");
    
}

void LampadaQuarto(void)
{
    printf("Quarto aceso.\n");

}

void interruptor(void)
{
    printf("Escolha um dos interruptores\n\n");
    printf("1 interruptor da sala\n");
    printf("2 interruptor da cozinha\n");
    printf("3 sair?\n");

}

int main(void)
{
    int opcao;

    do
    {
        interruptor();
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1: LampadaSala(); break;
            case 2: LampadaQuarto(); break;
            case 3: printf("\nPoxa tchau tchau amiguinho!\n"); break;
        }
    } while (opcao != 3);

    return 0;
}