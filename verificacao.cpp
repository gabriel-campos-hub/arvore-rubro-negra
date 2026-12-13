// confere as 5 propriedades (usado no menu, nos testes, nos experimentos e ao carregar)

#include <stdio.h>
#include "verificacao.h"

// regra 1: todo no e vermelho ou preto
int cores_validas(NoFLA *no) {
    if (no == NULL) return 1;
    if (no->cor != VERMELHO && no->cor != PRETO) return 0;
    return cores_validas(no->esq) && cores_validas(no->dir);
}

// regra 4: no vermelho nao pode ter filho vermelho
int sem_vermelhos_seguidos(NoFLA *no) {
    if (no == NULL) return 1;
    if (no->cor == VERMELHO &&
        (cor_do_no(no->esq) == VERMELHO || cor_do_no(no->dir) == VERMELHO))
        return 0;
    return sem_vermelhos_seguidos(no->esq) && sem_vermelhos_seguidos(no->dir);
}

// regra 5: devolve quantos pretos tem do no ate a folha,
// ou -1 se algum caminho tiver uma quantidade diferente
int altura_negra(NoFLA *no) {
    if (no == NULL) return 1; // a folha NULL conta como 1 preto
    int esq = altura_negra(no->esq);
    int dir = altura_negra(no->dir);
    if (esq == -1 || dir == -1 || esq != dir) return -1;
    if (no->cor == PRETO) return esq + 1;
    return esq;
}

// ordem de ABB: cada chave tem que ficar entre o menor e o maior permitidos.
// menor e maior sao nos de cima (NULL quando nao tem limite daquele lado)
int ordem_abb(NoFLA *no, NoFLA *menor, NoFLA *maior) {
    if (no == NULL) return 1;
    if (menor != NULL && no->chave <= menor->chave) return 0;
    if (maior != NULL && no->chave >= maior->chave) return 0;
    return ordem_abb(no->esq, menor, no) && ordem_abb(no->dir, no, maior);
}

// cada no tem que apontar pro pai certo
int pais_corretos(NoFLA *no, NoFLA *pai) {
    if (no == NULL) return 1;
    if (no->pai != pai) return 0;
    return pais_corretos(no->esq, no) && pais_corretos(no->dir, no);
}

int verificar_arvore(Arvore *arv) {
    NoFLA *raiz = arv->raiz;
    return cores_validas(raiz) &&
           cor_do_no(raiz) == PRETO &&
           sem_vermelhos_seguidos(raiz) &&
           altura_negra(raiz) != -1 &&
           ordem_abb(raiz, NULL, NULL) &&
           pais_corretos(raiz, NULL);
}

// uma linha do relatorio
void mostrar_resultado(const char *descricao, int ok) {
    if (ok) printf("  %-48s OK\n", descricao);
    else printf("  %-48s FALHOU\n", descricao);
}

int mostrar_verificacao(Arvore *arv) {
    NoFLA *raiz = arv->raiz;
    int p1 = cores_validas(raiz);
    int p2 = (cor_do_no(raiz) == PRETO);
    int p3 = 1; // sempre vale, porque o cor_do_no trata NULL como preto
    int p4 = sem_vermelhos_seguidos(raiz);
    int alt = altura_negra(raiz);
    int p5 = (alt != -1);
    int abb = ordem_abb(raiz, NULL, NULL);
    int pais = pais_corretos(raiz, NULL);

    mostrar_resultado("1. Todo no e vermelho ou preto", p1);
    mostrar_resultado("2. A raiz e preta", p2);
    mostrar_resultado("3. Toda folha (NULL) e preta", p3);
    mostrar_resultado("4. Nao ha dois vermelhos seguidos", p4);
    mostrar_resultado("5. Mesma altura negra em todos os caminhos", p5);
    if (p5) printf("     (altura negra = %d, contando a folha NULL)\n", alt);
    mostrar_resultado("Extra: ordem de ABB", abb);
    mostrar_resultado("Extra: ponteiros para o pai", pais);

    int valida = p1 && p2 && p3 && p4 && p5 && abb && pais;
    if (valida) printf("Resultado: arvore VALIDA\n");
    else printf("Resultado: arvore INVALIDA\n");
    return valida;
}
