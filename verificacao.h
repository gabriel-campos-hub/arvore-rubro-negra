// verificacao das 5 propriedades da rubro-negra

#ifndef VERIFICACAO_H
#define VERIFICACAO_H

#include "rubro_negra.h"

// devolve 1 se a arvore esta certa e 0 se nao
int verificar_arvore(Arvore *arv);

// faz a mesma conta, mas imprime propriedade por propriedade (opcao 8 do menu)
int mostrar_verificacao(Arvore *arv);

#endif
