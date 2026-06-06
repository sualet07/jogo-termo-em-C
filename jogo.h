#ifndef JOGO_H
#define JOGO_H

#define MAX_LETRAS 5
#define MAX_TENTATIVAS 10
#define ARQUIVO_PALAVRAS "palavras.txt"

int sortear_palavra(char *palavra_secreta);

int validar_palavra(const char *palavra);

int palavra_existe_no_arquivo(const char *palavra);

int avaliar_tentativa(const char *tentativa, const char *palavra_secreta);

#endif