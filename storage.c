#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int carregar_contatos(const char *nome_arquivo, Contato **lista, size_t *qtd) {
    FILE *arquivo = fopen(nome_arquivo, "rb");
    if (arquivo == NULL) {
        *lista = NULL;
        *qtd = 0;
        return 0; 
    }

    if (fseek(arquivo, 0, SEEK_END) != 0) {
        fclose(arquivo); return -1;
    }
    long tamanho_arquivo = ftell(arquivo);
    if (tamanho_arquivo < 0) {
        fclose(arquivo); return -1;
    }
    
    *qtd = tamanho_arquivo / sizeof(Contato);

    *lista = (Contato *)malloc(*qtd * sizeof(Contato));
    if (*lista == NULL) {
        fclose(arquivo);
        return -1;
    }

    if (fseek(arquivo, 0, SEEK_SET) != 0) {
        free(*lista); *lista = NULL; *qtd = 0; fclose(arquivo); return -1;
    }
    
    size_t lidos = fread(*lista, sizeof(Contato), *qtd, arquivo);
    if (lidos != *qtd) {
        free(*lista); *lista = NULL; *qtd = 0; fclose(arquivo); return -1; 
    }

    fclose(arquivo);
    return 0;
}

int salvar_contatos(const char *nome_arquivo, const Contato *lista, size_t qtd) {
    FILE *arquivo = fopen(nome_arquivo, "wb");
    if (arquivo == NULL) {
        return -1;
    }

    size_t escritos = fwrite(lista, sizeof(Contato), qtd, arquivo);
    
    if (escritos != qtd) {
        fclose(arquivo);
        return -1; 
    }

    fclose(arquivo);
    return 0;
}

int exportar_contatos(const char *nome_arquivo, const Contato *lista, size_t qtd, const char *formato) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        return -1;
    }

    if (strcmp(formato, "csv") == 0) {
        fprintf(arquivo, "id,nome,email,idade\n");
    }

    for (size_t i = 0; i < qtd; i++) {
        if (strcmp(formato, "csv") == 0) {
            fprintf(arquivo, "%d,%s,%s,%d\n", 
                    lista[i].id, lista[i].nome, lista[i].email, lista[i].idade);
        } else {
            fprintf(arquivo, "--------------------------------\n");
            fprintf(arquivo, "ID:    %d\n", lista[i].id);
            fprintf(arquivo, "Nome:  %s\n", lista[i].nome);
            fprintf(arquivo, "Email: %s\n", lista[i].email);
            fprintf(arquivo, "Idade: %d\n", lista[i].idade);
        }
    }

    fclose(arquivo);
    return 0;
}