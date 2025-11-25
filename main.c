#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "storage.h"
#include "utils.h"

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    Contato *lista = NULL;
    size_t qtd = 0;
    
    carregar_contatos("contacts.bin", &lista, &qtd);

    int opcao = -1;

    while (opcao != 0) {
        printf("\n==================================\n");
        printf("      SISTEMA SIMCON (MENU)       \n");
        printf("==================================\n");
        printf("1. Adicionar Contato\n");
        printf("2. Listar Contatos\n");
        printf("3. Buscar Contato\n");
        printf("4. Remover Contato\n");
        printf("5. Exportar Dados\n");
        printf("0. Sair\n");
        printf("==================================\n");
        printf("Digite sua opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            opcao = -1; 
        } else {
            limpar_buffer();
        }

        switch (opcao) {
            case 1: {
                Contato novo_c;
                iniciar_contato(&novo_c);
                if (ler_contato_stdin(&novo_c) == 0) {
                    adicionar_contato(&lista, &qtd, &novo_c);
                    salvar_contatos("contacts.bin", lista, qtd);
                    printf("\n[Sucesso] Contato salvo! ID: %d\n", novo_c.id);
                }
                break;
            }

            case 2: {
                if (qtd == 0) {
                    printf("\n[Aviso] Lista vazia.\n");
                } else {
                    qsort(lista, qtd, sizeof(Contato), cmp_por_nome);
                    
                    printf("\n%-5s %-30s %-30s %-5s\n", "ID", "NOME", "EMAIL", "IDADE");
                    printf("--------------------------------------------------------------------------\n");
                    for (size_t i = 0; i < qtd; i++) {
                        imprimir_contato(&lista[i]);
                    }
                    printf("Total: %zu contatos.\n", qtd);
                }
                break;
            }

            case 3: {
                char termo[50];
                printf("Digite o nome ou email para buscar: ");
                
                if (fgets(termo, sizeof(termo), stdin)) {
                    termo[strcspn(termo, "\n")] = 0;
                    
                    printf("\n--- Resultados ---\n");
                    int encontrados = 0;
                    for (size_t i = 0; i < qtd; i++) {
                        if (filtrar_por_qualquer(&lista[i], termo)) {
                            imprimir_contato(&lista[i]);
                            encontrados++;
                        }
                    }
                    if (encontrados == 0) printf("Nenhum contato encontrado.\n");
                }
                break;
            }

            case 4: {
                int id_remover;
                printf("Digite o ID do contato para remover: ");
                scanf("%d", &id_remover);
                limpar_buffer();

                if (remover_contato_por_id(&lista, &qtd, (uint32_t)id_remover)) {
                    salvar_contatos("contacts.bin", lista, qtd);
                    printf("\n[Sucesso] Contato removido.\n");
                } else {
                    printf("\n[Erro] ID nao encontrado.\n");
                }
                break;
            }

           case 5: {
                char nome_arq[50];
                char formato[10];
                
                printf("Nome do arquivo (ex: saida.csv): ");
                scanf("%s", nome_arq);
                printf("Formato (csv ou text): ");
                scanf("%s", formato);
                limpar_buffer();

                
                if (exportar_contatos(nome_arq, lista, qtd, formato) == 0) {
                    printf("\n[Sucesso] Arquivo '%s' gerado internamente.\n", nome_arq);
                    
                  
                    printf("\n--- CONTEUDO DO ARQUIVO GERADO ---\n");
                    FILE *f = fopen(nome_arq, "r");
                    if (f) {
                        char linha[256];
                        while (fgets(linha, sizeof(linha), f)) {
                            printf("%s", linha);
                        }
                        fclose(f);
                    }
                    printf("-----------------------------------\n");
                   

                } else {
                    printf("\n[Erro] Falha ao criar arquivo.\n");
                }
                break;
            }

            case 0:
                printf("\nSaindo do sistema... Ate logo!\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
        
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    }

    if (lista != NULL) {
        free(lista);
    }

    return 0;
}