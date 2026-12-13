// embaralhar vetor e comparar duas arvores

#include <stdlib.h>
#include "auxiliar.h"

// troca cada posicao do vetor com outra sorteada.
// no Windows o rand() so vai ate 32767, entao junta dois sorteios pra chegar em 100.000
void embaralhar(int *v, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = (int) (((long long) rand() * 32768 + rand()) % (i + 1));
        int aux = v[i];
        v[i] = v[j];
        v[j] = aux;
    }
}

// compara no por no (forma, chave e cor)
int arvores_iguais(NoFLA *a, NoFLA *b) {
    if (a == NULL || b == NULL) return a == b;
    return a->chave == b->chave && a->cor == b->cor &&
           arvores_iguais(a->esq, b->esq) && arvores_iguais(a->dir, b->dir);
}
