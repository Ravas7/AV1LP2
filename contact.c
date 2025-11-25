#include "contact.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void adicionar_contato(Contato **lista, size_t *qtd, const Contato *novo_c) {
    size_t nova_qtd = (*qtd) + 1;
    
    Contato *temp = (Contato *)realloc(*lista, nova_qtd * sizeof(Contato));
    
    if (temp == NULL) {
        return;
    }

    *lista = temp;
    (*qtd) = nova_qtd;
    
    Contato copia = *novo_c;
    copia.id = (nova_qtd > 1) ? (*lista)[nova_qtd - 2].id + 1 : 1;
    
    memcpy(&(*lista)[nova_qtd - 1], &copia, sizeof(Contato));
}

int remover_contato_por_id(Contato **lista, size_t *qtd, uint32_t id) {
    if (*lista == NULL || *qtd == 0) return 0;

    size_t indice = (size_t)-1;
    for (size_t i = 0; i < *qtd; i++) {
        if ((*lista)[i].id == id) {
            indice = i;
            break;
        }
    }

    if (indice == (size_t)-1) {
        return 0;
    }

    size_t elementos_para_mover = (*qtd) - 1 - indice;
    if (elementos_para_mover > 0) {
        memmove(&(*lista)[indice], &(*lista)[indice + 1], elementos_para_mover * sizeof(Contato));
    }

    (*qtd)--;

    if (*qtd > 0) {
        Contato *temp = (Contato *)realloc(*lista, *qtd * sizeof(Contato));
        if (temp != NULL) {
            *lista = temp;
        }
    } else {
        free(*lista);
        *lista = NULL;
    }

    return 1;
}

void iniciar_contato(Contato *c) {
    if (c != NULL) {
        memset(c, 0, sizeof(Contato)); 
    }
}