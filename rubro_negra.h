// tipos e funcoes da arvore rubro-negra

#ifndef RUBRO_NEGRA_H
#define RUBRO_NEGRA_H

// a cor e o no sao os do enunciado
// (VERMELHO vale 0 e PRETO vale 1, os mesmos numeros que vao pro arquivo)
typedef enum Cor { VERMELHO, PRETO } Cor;

typedef struct NoFLA {
    int chave;
    Cor cor;
    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
} NoFLA;

// a raiz fica dentro de uma struct porque ela muda quando tem rotacao
typedef struct Arvore {
    NoFLA *raiz;
    int rotacoes; // contador pro experimento 3
} Arvore;

void iniciar_arvore(Arvore *arv);
Cor cor_do_no(NoFLA *no); // NULL conta como preto

// inserir e remover devolvem 1 se deu certo e 0 se nao
// (chave repetida na insercao, chave que nao existe na remocao)
int inserir(Arvore *arv, int chave);
int remover(Arvore *arv, int chave);
NoFLA* buscar(Arvore *arv, int chave); // NULL se nao achar

void imprimir_em_ordem(NoFLA *no);
NoFLA* minimo(NoFLA *no);
NoFLA* maximo(NoFLA *no);
int altura(NoFLA *no);
int contar_nos(NoFLA *no);
void liberar_arvore(Arvore *arv);

#endif
