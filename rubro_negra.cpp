// arvore rubro-negra: rotacoes, insercao, remocao e as outras operacoes

#include <stdio.h>
#include <stdlib.h>
#include "rubro_negra.h"

// as folhas (NULL) contam como pretas
Cor cor_do_no(NoFLA *no) {
    if (no == NULL) return PRETO;
    return no->cor;
}

void iniciar_arvore(Arvore *arv) {
    arv->raiz = NULL;
    arv->rotacoes = 0;
}

// todo no novo comeca vermelho
NoFLA* criar_no(int chave) {
    NoFLA *novo = (NoFLA*) malloc(sizeof(NoFLA));
    if (novo == NULL) {
        printf("Erro: memoria insuficiente.\n");
        exit(1);
    }
    novo->chave = chave;
    novo->cor = VERMELHO;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->pai = NULL;
    return novo;
}

/* rotacao a esquerda em x (o filho direito y sobe)

       x                y
      / \              / \
     a   y    -->     x   c
        / \          / \
       b   c        a   b
*/
void rotacao_esquerda(Arvore *arv, NoFLA *x) {
    NoFLA *y = x->dir;

    // o b vira filho direito do x
    x->dir = y->esq;
    if (y->esq != NULL) y->esq->pai = x;

    // o y fica no lugar do x
    y->pai = x->pai;
    if (x->pai == NULL)
        arv->raiz = y;
    else if (x == x->pai->esq)
        x->pai->esq = y;
    else
        x->pai->dir = y;

    // e o x desce pra esquerda do y
    y->esq = x;
    x->pai = y;

    arv->rotacoes++;
}

// mesma coisa da de cima, trocando esq por dir
void rotacao_direita(Arvore *arv, NoFLA *x) {
    NoFLA *y = x->esq;

    x->esq = y->dir;
    if (y->dir != NULL) y->dir->pai = x;

    y->pai = x->pai;
    if (x->pai == NULL)
        arv->raiz = y;
    else if (x == x->pai->dir)
        x->pai->dir = y;
    else
        x->pai->esq = y;

    y->dir = x;
    x->pai = y;

    arv->rotacoes++;
}

// o no novo e vermelho, entao se o pai tambem for vermelho quebrou a regra 4.
// vai arrumando e subindo ate o pai ficar preto
void corrigir_insercao(Arvore *arv, NoFLA *no) {
    while (cor_do_no(no->pai) == VERMELHO) {
        NoFLA *pai = no->pai;
        NoFLA *avo = pai->pai; // pai vermelho nunca e a raiz, entao o avo existe

        if (pai == avo->esq) {
            NoFLA *tio = avo->dir;

            if (cor_do_no(tio) == VERMELHO) {
                // caso 1: tio vermelho, so troca as cores e continua pelo avo
                pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                no = avo;
            } else {
                if (no == pai->dir) {
                    // caso 2: triangulo, gira no pai e vira o caso 3
                    no = pai;
                    rotacao_esquerda(arv, no);
                    pai = no->pai;
                }
                // caso 3: linha, troca as cores e gira no avo
                pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_direita(arv, avo);
            }
        } else {
            // igual, mas com o pai do lado direito do avo
            NoFLA *tio = avo->esq;

            if (cor_do_no(tio) == VERMELHO) {
                pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                no = avo;
            } else {
                if (no == pai->esq) {
                    no = pai;
                    rotacao_direita(arv, no);
                    pai = no->pai;
                }
                pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_esquerda(arv, avo);
            }
        }
    }
    arv->raiz->cor = PRETO; // a raiz sempre termina preta
}

int inserir(Arvore *arv, int chave) {
    // desce como numa ABB normal, lembrando quem e o pai
    NoFLA *pai = NULL;
    NoFLA *atual = arv->raiz;
    while (atual != NULL) {
        pai = atual;
        if (chave == atual->chave)
            return 0; // ja existe
        else if (chave < atual->chave)
            atual = atual->esq;
        else
            atual = atual->dir;
    }

    // pendura o no novo no lugar vazio
    NoFLA *novo = criar_no(chave);
    novo->pai = pai;
    if (pai == NULL)
        arv->raiz = novo;
    else if (chave < pai->chave)
        pai->esq = novo;
    else
        pai->dir = novo;

    corrigir_insercao(arv, novo);
    return 1;
}

// coloca o novo no lugar do velho, ligando ele ao pai do velho (o novo pode ser NULL)
void substituir_no(Arvore *arv, NoFLA *velho, NoFLA *novo) {
    if (velho->pai == NULL)
        arv->raiz = novo;
    else if (velho == velho->pai->esq)
        velho->pai->esq = novo;
    else
        velho->pai->dir = novo;
    if (novo != NULL) novo->pai = velho->pai;
}

// quando sai um no preto, o caminho dele fica com um preto a menos.
// "no" e quem ficou no lugar (pode ser NULL), por isso o pai vem separado:
// se o no for NULL nao da pra fazer no->pai
void corrigir_remocao(Arvore *arv, NoFLA *no, NoFLA *pai) {
    while (no != arv->raiz && cor_do_no(no) == PRETO) {
        if (no == pai->esq) {
            NoFLA *irmao = pai->dir;

            if (cor_do_no(irmao) == VERMELHO) {
                // caso 1: irmao vermelho
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacao_esquerda(arv, pai);
                irmao = pai->dir;
            }

            if (cor_do_no(irmao->esq) == PRETO && cor_do_no(irmao->dir) == PRETO) {
                // caso 2: irmao preto com os dois filhos pretos
                irmao->cor = VERMELHO;
                no = pai;
                pai = no->pai;
            } else {
                if (cor_do_no(irmao->dir) == PRETO) {
                    // caso 3: so o sobrinho de perto e vermelho
                    irmao->esq->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacao_direita(arv, irmao);
                    irmao = pai->dir;
                }
                // caso 4: sobrinho de longe vermelho, resolve e termina
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                irmao->dir->cor = PRETO;
                rotacao_esquerda(arv, pai);
                no = arv->raiz; // so pra sair do while
                pai = NULL;
            }
        } else {
            // o mesmo do outro lado (o no e filho direito)
            NoFLA *irmao = pai->esq;

            if (cor_do_no(irmao) == VERMELHO) {
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacao_direita(arv, pai);
                irmao = pai->esq;
            }

            if (cor_do_no(irmao->esq) == PRETO && cor_do_no(irmao->dir) == PRETO) {
                irmao->cor = VERMELHO;
                no = pai;
                pai = no->pai;
            } else {
                if (cor_do_no(irmao->esq) == PRETO) {
                    irmao->dir->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacao_esquerda(arv, irmao);
                    irmao = pai->esq;
                }
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                irmao->esq->cor = PRETO;
                rotacao_direita(arv, pai);
                no = arv->raiz;
                pai = NULL;
            }
        }
    }
    if (no != NULL) no->cor = PRETO;
}

int remover(Arvore *arv, int chave) {
    NoFLA *no = buscar(arv, chave);
    if (no == NULL) return 0; // nao achou

    // com dois filhos: copia a chave do sucessor e quem sai e o sucessor (igual na ABB)
    if (no->esq != NULL && no->dir != NULL) {
        NoFLA *sucessor = minimo(no->dir);
        no->chave = sucessor->chave;
        no = sucessor;
    }

    // aqui o no tem no maximo um filho, e esse filho sobe pro lugar dele
    NoFLA *filho;
    if (no->esq != NULL)
        filho = no->esq;
    else
        filho = no->dir;
    NoFLA *pai = no->pai;
    substituir_no(arv, no, filho);

    // so precisa arrumar se o no que saiu era preto
    if (no->cor == PRETO)
        corrigir_remocao(arv, filho, pai);

    free(no);
    return 1;
}

NoFLA* buscar(Arvore *arv, int chave) {
    NoFLA *atual = arv->raiz;
    while (atual != NULL) {
        if (chave == atual->chave)
            return atual;
        else if (chave < atual->chave)
            atual = atual->esq;
        else
            atual = atual->dir;
    }
    return NULL;
}

// o menor fica no fim do caminho pra esquerda
NoFLA* minimo(NoFLA *no) {
    if (no == NULL) return NULL;
    while (no->esq != NULL) {
        no = no->esq;
    }
    return no;
}

// e o maior no fim do caminho pra direita
NoFLA* maximo(NoFLA *no) {
    if (no == NULL) return NULL;
    while (no->dir != NULL) {
        no = no->dir;
    }
    return no;
}

void imprimir_em_ordem(NoFLA *no) {
    if (no == NULL) return;
    imprimir_em_ordem(no->esq);
    printf("%d ", no->chave);
    imprimir_em_ordem(no->dir);
}

int altura(NoFLA *no) {
    if (no == NULL) return 0;
    int alt_esq = altura(no->esq);
    int alt_dir = altura(no->dir);
    if (alt_esq > alt_dir) return 1 + alt_esq;
    else return 1 + alt_dir;
}

int contar_nos(NoFLA *no) {
    if (no == NULL) return 0;
    return 1 + contar_nos(no->esq) + contar_nos(no->dir);
}

// libera os filhos antes do pai (pos-ordem)
void liberar_nos(NoFLA *no) {
    if (no == NULL) return;
    liberar_nos(no->esq);
    liberar_nos(no->dir);
    free(no);
}

void liberar_arvore(Arvore *arv) {
    liberar_nos(arv->raiz);
    arv->raiz = NULL;
    arv->rotacoes = 0;
}

// cd Arvore_Rubro_Negra
// ls
// g++ -Wall -o arvore main.cpp rubro_negra.cpp verificacao.cpp arquivo.cpp
// g++ -Wall -o testes testes.cpp rubro_negra.cpp verificacao.cpp arquivo.cpp auxiliar.cpp
// ./testes
// ./arvore    