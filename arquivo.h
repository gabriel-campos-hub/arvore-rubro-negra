// salvar e carregar a arvore em arquivo binario (opcoes 9 e 10)

#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "rubro_negra.h"

// o arquivo e a arvore em pre-ordem: cada no grava a chave e a cor
// (0 = vermelho, 1 = preto) e cada filho vazio grava so um -1.
// as duas devolvem 1 se deu certo e 0 se deu erro
int salvar_arvore(Arvore *arv, const char *nome_arquivo);
int carregar_arvore(Arvore *arv, const char *nome_arquivo);

#endif
