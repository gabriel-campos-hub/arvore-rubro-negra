// programa principal: o menu da arvore rubro-negra

#include <stdio.h>
#include <stdlib.h>
#include "rubro_negra.h"
#include "verificacao.h"
#include "arquivo.h"

void mostrar_menu(void) {
    printf("\n===== ARVORE RUBRO-NEGRA =====\n");
    printf("1. Inserir chave\n");
    printf("2. Buscar chave\n");
    printf("3. Remover chave\n");
    printf("4. Exibir em-ordem\n");
    printf("5. Exibir arvore (indentada)\n");
    printf("6. Minimo e Maximo\n");
    printf("7. Altura e numero de nos\n");
    printf("8. Verificar propriedades\n");
    printf("9. Salvar em arquivo binario\n");
    printf("10. Carregar de arquivo binario\n");
    printf("0. Sair\n");
    printf("==============================\n");
    printf("Escolha uma opcao: ");
}

// le um inteiro. se a pessoa digitar letra, joga fora o resto da linha e devolve 0
int ler_inteiro(int *valor) {
    if (scanf("%d", valor) == 1) return 1;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
    return 0;
}

// le o nome do arquivo ate o Enter, entao pode ter espaco.
// o espaco antes do % pula o Enter que sobrou de quando leu a opcao
int ler_nome(char *nome) {
    return scanf(" %255[^\n]", nome) == 1;
}

// opcao 5: um no por linha, com 4 espacos a mais a cada nivel
// (E: e o filho esquerdo e D: o direito)
void imprimir_indentado(NoFLA *no, int nivel, const char *lado) {
    if (no == NULL) return;
    for (int i = 0; i < nivel; i++) {
        printf("    ");
    }
    char letra = 'V';
    if (no->cor == PRETO) letra = 'P';
    printf("%s%d[%c]\n", lado, no->chave, letra);
    imprimir_indentado(no->esq, nivel + 1, "E: ");
    imprimir_indentado(no->dir, nivel + 1, "D: ");
}

int main() {
    Arvore arvore;
    iniciar_arvore(&arvore);

    int opcao, chave;
    char nome_arquivo[256];

    do {
        mostrar_menu();
        if (!ler_inteiro(&opcao)) {
            if (feof(stdin)) opcao = 0; // acabou a entrada, entao sai
            else opcao = -1; // nao digitou numero, cai no default
        }

        switch (opcao) {
        case 1:
            printf("Chave a inserir: ");
            if (!ler_inteiro(&chave)) {
                printf("Chave invalida.\n");
            } else if (chave == -1) {
                // o -1 marca no vazio no arquivo, entao nao pode ser chave
                printf("A chave -1 nao e permitida (e o marcador de no vazio no arquivo).\n");
            } else if (inserir(&arvore, chave)) {
                printf("Chave %d inserida.\n", chave);
            } else {
                printf("Chave %d ja existe na arvore.\n", chave);
            }
            break;

        case 2:
            printf("Chave a buscar: ");
            if (!ler_inteiro(&chave)) {
                printf("Chave invalida.\n");
            } else {
                NoFLA *no = buscar(&arvore, chave);
                if (no == NULL)
                    printf("Chave %d nao encontrada.\n", chave);
                else if (no->cor == PRETO)
                    printf("Chave %d encontrada (cor: preta).\n", chave);
                else
                    printf("Chave %d encontrada (cor: vermelha).\n", chave);
            }
            break;

        case 3:
            printf("Chave a remover: ");
            if (!ler_inteiro(&chave)) {
                printf("Chave invalida.\n");
            } else if (remover(&arvore, chave)) {
                printf("Chave %d removida.\n", chave);
            } else {
                printf("Chave %d nao existe na arvore.\n", chave);
            }
            break;

        case 4:
            if (arvore.raiz == NULL) {
                printf("Arvore vazia.\n");
            } else {
                printf("Em-ordem: ");
                imprimir_em_ordem(arvore.raiz);
                printf("\n");
            }
            break;

        case 5:
            if (arvore.raiz == NULL) printf("Arvore vazia.\n");
            else imprimir_indentado(arvore.raiz, 0, "");
            break;

        case 6:
            if (arvore.raiz == NULL) {
                printf("Arvore vazia.\n");
            } else {
                printf("Minimo: %d\n", minimo(arvore.raiz)->chave);
                printf("Maximo: %d\n", maximo(arvore.raiz)->chave);
            }
            break;

        case 7:
            printf("Altura: %d\n", altura(arvore.raiz));
            printf("Numero de nos: %d\n", contar_nos(arvore.raiz));
            break;

        case 8:
            mostrar_verificacao(&arvore);
            break;

        case 9:
            printf("Nome do arquivo: ");
            if (!ler_nome(nome_arquivo)) break;
            if (salvar_arvore(&arvore, nome_arquivo))
                printf("Arvore salva em %s.\n", nome_arquivo);
            else
                printf("Erro ao salvar em %s.\n", nome_arquivo);
            break;

        case 10:
            printf("Nome do arquivo: ");
            if (!ler_nome(nome_arquivo)) break;
            if (carregar_arvore(&arvore, nome_arquivo))
                printf("Arvore carregada de %s (%d nos).\n", nome_arquivo,
                       contar_nos(arvore.raiz));
            else
                printf("Erro: arquivo %s nao encontrado ou invalido.\n", nome_arquivo);
            break;

        case 0:
            liberar_arvore(&arvore);
            printf("Memoria liberada. Ate mais!\n");
            break;

        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
