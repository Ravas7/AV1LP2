#ifndef CONTACT_H
#define CONTACT_H

#include <stdint.h>
#include <stddef.h>

#define NOME_MAX 64
#define EMAIL_MAX 64

typedef struct {
    uint32_t id;
    char nome[NOME_MAX];
    char email[EMAIL_MAX];
    uint8_t idade;
} Contato;

typedef int (*ComparadorContato)(const void *a, const void *b);
typedef int (*FiltroContato)(const Contato *c, const char *termo);

void iniciar_contato(Contato *c);
void adicionar_contato(Contato **lista, size_t *qtd, const Contato *novo_c);
int remover_contato_por_id(Contato **lista, size_t *qtd, uint32_t id);

#endif