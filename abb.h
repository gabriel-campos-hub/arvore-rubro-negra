// ABB comum, sem balanceamento, so pra comparar nos experimentos

#ifndef ABB_H
#define ABB_H

// no da ABB igual ao das aulas
typedef struct NoBinario {
    int valor;
    struct NoBinario *esquerda;
    struct NoBinario *direita;
} NoBinario;

// como nas aulas, as funcoes recebem a raiz e devolvem a raiz.
// a diferenca e que aqui e tudo com while, sem recursao: com 100.000 chaves
// em ordem a ABB vira uma lista e a recursao estourava a pilha
NoBinario* inserir_abb(NoBinario *raiz, int valor);
NoBinario* busca_abb(NoBinario *raiz, int valor); // NULL se nao achar
NoBinario* remover_abb(NoBinario *raiz, int valor);
int altura_abb(NoBinario *raiz, int quantidade); // quantidade = numero de nos
void liberar_abb(NoBinario *raiz, int quantidade);

#endif
