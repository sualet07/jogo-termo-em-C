#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "jogo.h"

int main()
{
    char palavra_secreta[MAX_LETRAS + 1];
    char tentativa[100]; 
    int chances = MAX_TENTATIVAS;
    int ganhou = 0;

    printf("=== BEM-VINDO AO TERMO EM C ===\n");

    if (!sortear_palavra(palavra_secreta))
    {
        printf("Erro: Nao foi possivel carregar ou ler o arquivo '%s'.\n", ARQUIVO_PALAVRAS);
        return 1;
    }

    printf("Uma palavra de %d letras foi sorteada. Voce tem %d chances!\n\n", MAX_LETRAS, MAX_TENTATIVAS);

    while (chances > 0 && !ganhou)
    {
        printf("Tentativa [%d/%d] -> Digite uma palavra: ", (MAX_TENTATIVAS - chances + 1), MAX_TENTATIVAS);
        if (fgets(tentativa, sizeof(tentativa), stdin) == NULL)
            break;

    
        tentativa[strcspn(tentativa, "\r\n")] = 0;
        for (int i = 0; tentativa[i]; i++)
            tentativa[i] = toupper((unsigned char)tentativa[i]);

        // validação de 5 letras
        if (!validar_palavra(tentativa))
        {
            printf("\033[31mErro: A palavra deve conter exatamente %d letras (sem acentos ou numeros).\033[0m\n\n", MAX_LETRAS);
            continue;
        }

        
        if (!palavra_existe_no_arquivo(tentativa))
        {
            printf("\nessa palavra nao existe no banco de dados: %s\n", ARQUIVO_PALAVRAS);
            continue;
        }


        ganhou = avaliar_tentativa(tentativa, palavra_secreta);
        chances--;
    }

    if (ganhou)
    {
        printf("\033[32mParabens! Voce acertou a palavra secreta!\033[0m\n");
    }
    else
    {
        printf("\033[31mFim de jogo! Voce esgotou suas chances. A palavra era: %s\033[0m\n", palavra_secreta);
    }

    return 0;
}