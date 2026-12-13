// testes automaticos: mostra OK ou FALHOU em cada teste e o total no fim

#include <stdio.h>
#include <stdlib.h>
#include "rubro_negra.h"
#include "verificacao.h"
#include "arquivo.h"
#include "auxiliar.h"

int total_testes = 0;
int testes_ok = 0;

void checar(const char *descricao, int condicao) {
    total_testes++;
    if (condicao) {
        testes_ok++;
        printf("[OK] %s\n", descricao);
    } else {
        printf("[FALHOU] %s\n", descricao);
    }
}

// monta um no na mao, pra fazer arvores erradas de proposito
NoFLA* no_manual(int chave, Cor cor, NoFLA *esq, NoFLA *dir) {
    NoFLA *no = (NoFLA*) malloc(sizeof(NoFLA));
    no->chave = chave;
    no->cor = cor;
    no->esq = esq;
    no->dir = dir;
    no->pai = NULL;
    if (esq != NULL) esq->pai = no;
    if (dir != NULL) dir->pai = no;
    return no;
}

// grava os numeros direto no arquivo, pra testar arquivos feitos a mao
void gravar_inteiros(const char *nome, const int *valores, int qtd) {
    FILE *f = fopen(nome, "wb");
    if (f == NULL) return;
    fwrite(valores, sizeof(int), qtd, f);
    fclose(f);
}

int main() {
    srand(2026); // semente fixa, pra sortear sempre a mesma coisa
    Arvore arvore;

    printf("=== Insercao ===\n");
    iniciar_arvore(&arvore);
    inserir(&arvore, 10);
    inserir(&arvore, 20);
    inserir(&arvore, 30);
    checar("10, 20, 30: raiz 20 preta, filhos 10 e 30 vermelhos",
           arvore.raiz->chave == 20 && arvore.raiz->cor == PRETO &&
           arvore.raiz->esq->chave == 10 && arvore.raiz->esq->cor == VERMELHO &&
           arvore.raiz->dir->chave == 30 && arvore.raiz->dir->cor == VERMELHO);
    checar("Chave repetida devolve 0", inserir(&arvore, 20) == 0);
    liberar_arvore(&arvore);

    iniciar_arvore(&arvore);
    for (int i = 1; i <= 1000; i++) inserir(&arvore, i);
    checar("1 a 1000 em ordem crescente: arvore valida", verificar_arvore(&arvore));
    checar("1 a 1000 em ordem crescente: 1000 nos", contar_nos(arvore.raiz) == 1000);
    checar("1 a 1000 em ordem crescente: altura <= 19", altura(arvore.raiz) <= 19);
    checar("Minimo 1 e maximo 1000",
           minimo(arvore.raiz)->chave == 1 && maximo(arvore.raiz)->chave == 1000);
    checar("Busca acha 500 e nao acha 1001",
           buscar(&arvore, 500) != NULL && buscar(&arvore, 1001) == NULL);
    liberar_arvore(&arvore);

    iniciar_arvore(&arvore);
    for (int i = 1000; i >= 1; i--) inserir(&arvore, i);
    checar("1000 a 1 em ordem decrescente: arvore valida", verificar_arvore(&arvore));
    checar("1000 a 1 em ordem decrescente: altura <= 19", altura(arvore.raiz) <= 19);
    liberar_arvore(&arvore);

    printf("\n=== Remocao ===\n");
    int n = 1000;
    int *v = (int*) malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) v[i] = i + 1;
    embaralhar(v, n);

    iniciar_arvore(&arvore);
    for (int i = 0; i < n; i++) inserir(&arvore, v[i]);
    for (int k = 2; k <= n; k += 2) remover(&arvore, k);
    checar("Remover todas as pares: arvore valida", verificar_arvore(&arvore));
    checar("Remover todas as pares: sobram 500 nos", contar_nos(arvore.raiz) == 500);
    int pares_sumiram = 1, impares_ficaram = 1;
    for (int k = 1; k <= n; k++) {
        if (k % 2 == 0 && buscar(&arvore, k) != NULL) pares_sumiram = 0;
        if (k % 2 == 1 && buscar(&arvore, k) == NULL) impares_ficaram = 0;
    }
    checar("Nenhuma par e encontrada, todas as impares sim", pares_sumiram && impares_ficaram);
    checar("Remover chave que nao existe devolve 0", remover(&arvore, 2) == 0);
    for (int k = 1; k <= n; k += 2) remover(&arvore, k);
    checar("Remover tudo: raiz fica NULL", arvore.raiz == NULL);
    checar("Arvore vazia e valida", verificar_arvore(&arvore));
    liberar_arvore(&arvore);

    // um monte de insercoes e remocoes sorteadas, conferindo de vez em quando
    iniciar_arvore(&arvore);
    int sempre_valida = 1;
    for (int passo = 1; passo <= 20000; passo++) {
        int chave = rand() % 2000;
        if (rand() % 2 == 0) inserir(&arvore, chave);
        else remover(&arvore, chave);
        if (passo % 500 == 0 && !verificar_arvore(&arvore)) sempre_valida = 0;
    }
    checar("20.000 insercoes e remocoes aleatorias: sempre valida", sempre_valida);
    liberar_arvore(&arvore);

    printf("\n=== Verificacao detecta arvores erradas ===\n");
    // cada arvore daqui quebra uma propriedade so
    arvore.rotacoes = 0;
    arvore.raiz = no_manual(20, VERMELHO, no_manual(10, PRETO, NULL, NULL), no_manual(30, PRETO, NULL, NULL));
    checar("Raiz vermelha e detectada", !verificar_arvore(&arvore));
    liberar_arvore(&arvore);

    arvore.raiz = no_manual(20, PRETO, no_manual(10, VERMELHO, no_manual(5, VERMELHO, NULL, NULL), NULL),
                         no_manual(30, VERMELHO, NULL, NULL));
    checar("Dois vermelhos seguidos sao detectados", !verificar_arvore(&arvore));
    liberar_arvore(&arvore);

    arvore.raiz = no_manual(20, PRETO, no_manual(10, PRETO, NULL, NULL), NULL);
    checar("Caminhos com quantidades diferentes de pretos sao detectados", !verificar_arvore(&arvore));
    liberar_arvore(&arvore);

    printf("\n=== Arquivo binario ===\n");
    Arvore original, carregada;
    iniciar_arvore(&original);
    iniciar_arvore(&carregada);
    for (int i = 0; i < n; i++) inserir(&original, v[i]);
    checar("Salvar em teste_arvore.bin", salvar_arvore(&original, "teste_arvore.bin"));
    checar("Carregar de teste_arvore.bin", carregar_arvore(&carregada, "teste_arvore.bin"));
    checar("Arvore carregada e identica (forma, chaves e cores)",
           arvores_iguais(original.raiz, carregada.raiz));
    checar("Arvore carregada e valida (inclusive os ponteiros pai)", verificar_arvore(&carregada));
    checar("Arquivo inexistente devolve erro", !carregar_arvore(&carregada, "nao_existe.bin"));
    liberar_arvore(&original);
    liberar_arvore(&carregada);
    remove("teste_arvore.bin");

    // arquivos montados a mao, numero por numero
    Arvore manual;
    iniciar_arvore(&manual);
    int um_no[4] = {10, 1, -1, -1}; // no 10 preto sem filhos
    int raiz_vermelha[4] = {10, 0, -1, -1}; // raiz vermelha (quebra a propriedade 2)
    int cortado[2] = {20, 1}; // falta o resto
    int sobrando[5] = {10, 1, -1, -1, 7}; // tem um numero a mais no fim
    gravar_inteiros("teste_um_no.bin", um_no, 4);
    gravar_inteiros("teste_raiz_vermelha.bin", raiz_vermelha, 4);
    gravar_inteiros("teste_cortado.bin", cortado, 2);
    gravar_inteiros("teste_sobrando.bin", sobrando, 5);
    checar("Arquivo feito a mao com um no preto carrega",
           carregar_arvore(&manual, "teste_um_no.bin") && contar_nos(manual.raiz) == 1);
    checar("Arquivo com a raiz vermelha e recusado",
           !carregar_arvore(&manual, "teste_raiz_vermelha.bin"));
    checar("Arquivo cortado no meio e recusado", !carregar_arvore(&manual, "teste_cortado.bin"));
    checar("Arquivo com dados sobrando e recusado", !carregar_arvore(&manual, "teste_sobrando.bin"));
    checar("Depois dos arquivos recusados, a arvore atual continua a mesma",
           manual.raiz != NULL && manual.raiz->chave == 10 && contar_nos(manual.raiz) == 1);
    liberar_arvore(&manual);
    remove("teste_um_no.bin");
    remove("teste_raiz_vermelha.bin");
    remove("teste_cortado.bin");
    remove("teste_sobrando.bin");
    free(v);

    printf("\nResultado: %d de %d testes OK\n", testes_ok, total_testes);
    if (testes_ok == total_testes) return 0;
    return 1;
}
