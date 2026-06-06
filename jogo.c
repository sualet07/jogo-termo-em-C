#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "jogo.h"

// Remove quebras de linha e muda as palavras para maiúsculas
void limpar_e_maiuscula(char *str)
{
    str[strcspn(str, "\r\n")] = 0;
    for (int i = 0; str[i]; i++)
    {
        str[i] = toupper((unsigned char)str[i]);
    }
}

int sortear_palavra(char *palavra_secreta)
{
    FILE *file = fopen(ARQUIVO_PALAVRAS, "r");
    if (!file)
        return 0;

    char linha[100];
    int linhas = 0;

    // Conta quantas palavras existem

    while (fgets(linha, sizeof(linha), file))
    {
        linhas++;
    }

    if (linhas == 0)
    {
        fclose(file);
        return 0;
    }

    

    srand(time(NULL));
    int linha_sorteada = rand() % linhas;

    

    fseek(file, 0, SEEK_SET);
    int atual = 0;
    while (fgets(linha, sizeof(linha), file))
    {
        if (atual == linha_sorteada)
        {
            limpar_e_maiuscula(linha);
            strncpy(palavra_secreta, linha, MAX_LETRAS);
            palavra_secreta[MAX_LETRAS] = '\0';
            break;
        }
        atual++;
    }

    fclose(file);
    return 1;
}

int validar_palavra(const char *palavra)
{
    if (strlen(palavra) != MAX_LETRAS)
    {
        return 0;
    }
    for (int i = 0; i < MAX_LETRAS; i++)
    {
        if (!isalpha((unsigned char)palavra[i]))
        {
            return 0;
        }
    }
    return 1;
}

int palavra_existe_no_arquivo(const char *palavra)
{
    FILE *file = fopen(ARQUIVO_PALAVRAS, "r");
    if (!file)
        return 0;

    char linha[100];
    int encontrada = 0;

    while (fgets(linha, sizeof(linha), file))
    {
        limpar_e_maiuscula(linha);
        if (strcmp(linha, palavra) == 0)
        {
            encontrada = 1;
            break;
        }
    }

    fclose(file);
    return encontrada;
}

int avaliar_tentativa(const char *tentativa, const char *palavra_secreta)
{
    int acertos = 0;
    // Vetor para controlar quais letras da palavra secreta já foram "usadas" no feedback amarelo
    int usada_na_secreta[MAX_LETRAS] = {0};
    int status_letras[MAX_LETRAS] = {0}; // 2 = Verde, 1 = Amarelo, 0 = Cinza

    // verifica letras verdes lugar certo!!
    for (int i = 0; i < MAX_LETRAS; i++)
    {
        if (tentativa[i] == palavra_secreta[i])
        {
            status_letras[i] = 2;
            usada_na_secreta[i] = 1;
            acertos++;
        }
    }

    // Passo 2: Verificar Letras Amarelas Lugar errado!!
    for (int i = 0; i < MAX_LETRAS; i++)
    {
        if (status_letras[i] == 2)
            continue; 

        for (int j = 0; j < MAX_LETRAS; j++)
        {
            if (!usada_na_secreta[j] && tentativa[i] == palavra_secreta[j])
            {
                status_letras[i] = 1;
                usada_na_secreta[j] = 1;
                break;
            }
        }
    }

    //resultado colorido no terminal
    for (int i = 0; i < MAX_LETRAS; i++)
    {
        if (status_letras[i] == 2)
        {
            printf("\033[42;30m %c \033[0m", tentativa[i]); // Fundo Verde, Letra Preta
        }
        else if (status_letras[i] == 1)
        {
            printf("\033[43;30m %c \033[0m", tentativa[i]); // Fundo Amarelo, Letra Preta
        }
        else
        {
            printf("\033[40;37m %c \033[0m", tentativa[i]); // Fundo Cinza/Preto, Letra Branca
        }
    }
    printf("\n\n");

    return (acertos == MAX_LETRAS);
}