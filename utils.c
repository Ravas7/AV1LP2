#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "contact.h"
#include "utils.h"

int cmp_por_nome(const void *a, const void *b) {
    const Contato *ca = (const Contato *)a;
    const Contato *cb = (const Contato *)b;
    return strcasecmp(ca->nome, cb->nome);
}

int cmp_por_email(const void *a, const void *b) {
    const Contato *ca = (const Contato *)a;
    const Contato *cb = (const Contato *)b;
    return strcasecmp(ca->email, cb->email);
}

int cmp_por_id(const void *a, const void *b) {
    const Contato *ca = (const Contato *)a;
    const Contato *cb = (const Contato *)b;
    return (ca->id - cb->id);
}

int filtrar_por_qualquer(const Contato *c, const char *termo) {
    if (strstr(c->nome, termo) != NULL || strstr(c->email, termo) != NULL) {
        return 1;
    }
    return 0;
}

void ler_string(char *buffer, int tamanho) {
    if (fgets(buffer, tamanho, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';
        }
    }
}

int ler_contato_stdin(Contato *c) {
    printf("Nome: ");
    ler_string(c->nome, NOME_MAX);
    if (strlen(c->nome) == 0) return -1;

    printf("Email: ");
    ler_string(c->email, EMAIL_MAX);

    printf("Idade: ");
    char buffer_idade[10];
    ler_string(buffer_idade, 10);
    c->idade = (uint8_t)atoi(buffer_idade);

    return 0;
}

void imprimir_contato(const Contato *c) {
    printf("%-5d %-30s %-30s %-5d\n", c->id, c->nome, c->email, c->idade);
}