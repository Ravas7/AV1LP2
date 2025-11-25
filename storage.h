#ifndef STORAGE_H
#define STORAGE_H

#include "contact.h"
#include <stddef.h>

int carregar_contatos(const char *nome_arquivo, Contato **lista, size_t *qtd);
int salvar_contatos(const char *nome_arquivo, const Contato *lista, size_t qtd);
int exportar_contatos(const char *nome_arquivo, const Contato *lista, size_t qtd, const char *formato);

#endif