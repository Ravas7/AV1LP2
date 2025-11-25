#ifndef UTILS_H
#define UTILS_H

#include "contact.h"

int cmp_por_nome(const void *a, const void *b);
int cmp_por_email(const void *a, const void *b);
int cmp_por_id(const void *a, const void *b);

int filtrar_por_qualquer(const Contato *c, const char *termo);

int ler_contato_stdin(Contato *c);
void imprimir_contato(const Contato *c);

#endif