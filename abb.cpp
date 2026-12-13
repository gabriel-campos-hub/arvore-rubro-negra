// ABB comum, sem balanceamento (usada so nos experimentos)

#include <stdio.h>
#include <stdlib.h>
#include "abb.h"

// se o malloc falhar nao tem o que fazer, entao fecha o programa
void sem_memoria(void) {
    printf("Erro: memoria insuficiente.\n");
    exit(1);
}

NoBinario* criar_no_abb(int valor) {
    NoBinario *novo = (NoBinario*) malloc(sizeof(NoBinario));
    if (novo == NULL) sem_memoria();
    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

NoBinario* inserir_abb(NoBinario *raiz, int valor) {
    // desce ate o lugar vazio, lembrando o pai
    NoBinario *pai = NULL;
    NoBinario *atual = raiz;
    while (atual != NULL) {
        pai = atual;
        if (valor == atual->valor)
            return raiz; // repetido, nao insere
        else if (valor < atual->valor)
            atual = atual->esquerda;
        else
            atual = atual->direita;
    }

    NoBinario *novo = criar_no_abb(valor);
    if (pai == NULL)
        return novo; // a arvore estava vazia
    if (valor < pai->valor)
        pai->esquerda = novo;
    else
        pai->direita = novo;
    return raiz;
}

NoBinario* busca_abb(NoBinario *raiz, int valor) {
    NoBinario *atual = raiz;
    while (atual != NULL) {
        if (valor == atual->valor)
            return atual;
        else if (valor < atual->valor)
            atual = atual->esquerda;
        else
            atual = atual->direita;
    }
    return NULL;
}

NoBinario* remover_abb(NoBinario *raiz, int valor) {
    // acha o no e o pai dele
    NoBinario *pai = NULL;
    NoBinario *atual = raiz;
    while (atual != NULL && atual->valor != valor) {
        pai = atual;
        if (valor < atual->valor)
            atual = atual->esquerda;
        else
            atual = atual->direita;
    }
    if (atual == NULL) return raiz; // nao achou

    // com dois filhos: copia o sucessor e quem sai e o sucessor
    if (atual->esquerda != NULL && atual->direita != NULL) {
        NoBinario *pai_sucessor = atual;
        NoBinario *sucessor = atual->direita;
        while (sucessor->esquerda != NULL) {
            pai_sucessor = sucessor;
            sucessor = sucessor->esquerda;
        }
        atual->valor = sucessor->valor;
        pai = pai_sucessor;
        atual = sucessor;
    }

    // agora tem no maximo um filho, que sobe pro lugar dele
    NoBinario *filho;
    if (atual->esquerda != NULL)
        filho = atual->esquerda;
    else
        filho = atual->direita;

    if (pai == NULL)
        raiz = filho;
    else if (pai->esquerda == atual)
        pai->esquerda = filho;
    else
        pai->direita = filho;

    free(atual);
    return raiz;
}

// altura sem recursao: anda nivel por nivel usando um vetor como fila
int altura_abb(NoBinario *raiz, int quantidade) {
    if (raiz == NULL) return 0;

    NoBinario **fila = (NoBinario**) malloc(sizeof(NoBinario*) * quantidade);
    if (fila == NULL) sem_memoria();
    int inicio = 0, fim = 0, altura = 0;
    fila[fim++] = raiz;

    while (inicio < fim) {
        int fim_do_nivel = fim; // o nivel atual vai de inicio ate fim_do_nivel
        altura++;
        while (inicio < fim_do_nivel) {
            NoBinario *no = fila[inicio++];
            if (no->esquerda != NULL) fila[fim++] = no->esquerda;
            if (no->direita != NULL) fila[fim++] = no->direita;
        }
    }

    free(fila);
    return altura;
}

// libera tudo sem recursao, com a mesma fila
void liberar_abb(NoBinario *raiz, int quantidade) {
    if (raiz == NULL) return;

    NoBinario **fila = (NoBinario**) malloc(sizeof(NoBinario*) * quantidade);
    if (fila == NULL) sem_memoria();
    int inicio = 0, fim = 0;
    fila[fim++] = raiz;
    while (inicio < fim) {
        NoBinario *no = fila[inicio++];
        if (no->esquerda != NULL) fila[fim++] = no->esquerda;
        if (no->direita != NULL) fila[fim++] = no->direita;
        free(no); // os filhos ja estao na fila
    }
    free(fila);
}
