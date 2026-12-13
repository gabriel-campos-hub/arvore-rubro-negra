// salvar e carregar em arquivo binario

#include <stdio.h>
#include <stdlib.h>
#include "arquivo.h"
#include "verificacao.h"

#define VAZIO -1 // o que vai pro arquivo no lugar de um filho NULL

// pre-ordem: grava o no, depois a esquerda, depois a direita
void salvar_no(FILE *f, NoFLA *no) {
    if (no == NULL) {
        int vazio = VAZIO;
        fwrite(&vazio, sizeof(int), 1, f);
        return;
    }
    int chave = no->chave;
    int cor;
    if (no->cor == VERMELHO) cor = 0;
    else cor = 1;
    fwrite(&chave, sizeof(int), 1, f);
    fwrite(&cor, sizeof(int), 1, f);
    salvar_no(f, no->esq);
    salvar_no(f, no->dir);
}

int salvar_arvore(Arvore *arv, const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "wb");
    if (f == NULL) return 0;
    salvar_no(f, arv->raiz);
    fclose(f);
    return 1;
}

// le na mesma ordem em que gravou e ja liga cada no ao pai.
// se o arquivo acabar antes da hora ou vier uma cor que nao e 0 nem 1, marca erro
NoFLA* carregar_no(FILE *f, NoFLA *pai, int *erro) {
    if (*erro) return NULL;

    int chave;
    if (fread(&chave, sizeof(int), 1, f) != 1) {
        *erro = 1;
        return NULL;
    }
    if (chave == VAZIO) return NULL;

    int cor;
    if (fread(&cor, sizeof(int), 1, f) != 1 || (cor != 0 && cor != 1)) {
        *erro = 1;
        return NULL;
    }

    NoFLA *no = (NoFLA*) malloc(sizeof(NoFLA));
    if (no == NULL) {
        *erro = 1;
        return NULL;
    }
    no->chave = chave;
    if (cor == 0) no->cor = VERMELHO;
    else no->cor = PRETO;
    no->pai = pai;
    no->esq = carregar_no(f, no, erro);
    no->dir = carregar_no(f, no, erro);
    return no;
}

// le tudo numa arvore separada e so troca no final, se estiver tudo certo:
// arquivo completo, sem nada sobrando e formando uma rubro-negra valida
int carregar_arvore(Arvore *arv, const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "rb");
    if (f == NULL) return 0;

    int erro = 0;
    Arvore nova;
    iniciar_arvore(&nova);
    nova.raiz = carregar_no(f, NULL, &erro);
    if (!erro && fgetc(f) != EOF) erro = 1; // sobrou coisa no fim do arquivo
    fclose(f);

    if (erro || !verificar_arvore(&nova)) {
        liberar_arvore(&nova); // descarta o que leu, a arvore atual nao muda
        return 0;
    }

    liberar_arvore(arv); // agora sim libera a antiga
    arv->raiz = nova.raiz;
    return 1;
}
