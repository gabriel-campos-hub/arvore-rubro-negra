# Árvore Rubro-Negra (Red-Black Tree) em C++

Implementação completa de uma **Árvore Rubro-Negra** em C++, desenvolvida como projeto prático de Estruturas de Dados e Algoritmos na Universidade Federal de Itajubá (UNIFEI). O projeto inclui comparação estrutural com Árvore Binária de Busca (ABB), verificação formal das propriedades de balanceamento, persistência em arquivo binário, suíte de testes e experimentos de desempenho.

## Funcionalidades

- **Operações Principais (`rubro_negra.h` / `rubro_negra.cpp`):** Inserção, busca, remoção e rebalanceamento automático por meio de rotações simples e duplas, garantindo complexidade $O(\log n)$ no pior caso.
- **Comparação com ABB (`abb.h` / `abb.cpp`):** Implementação de Árvore Binária de Busca padrão para análise comparativa de altura e desempenho.
- **Verificação de Invariantes (`verificar.h` / `verificacao.cpp`):** Validação automática das regras da Árvore Rubro-Negra (cor da raiz, ausência de nós vermelhos consecutivos e igualdade de altura negra em todos os caminhos).
- **Persistência em Disco (`arquivo.h` / `arquivo.cpp`):** Serialização e leitura da estrutura em arquivo binário.
- **Testes e Experimentos (`testes.cpp` / `experimentos.cpp`):** Rotinas automatizadas para validação de casos de borda e análise experimental.

## Estrutura do Projeto

```text
├── main.cpp             # Programa principal e interface de execução
├── rubro_negra.h/.cpp   # Implementação da Árvore Rubro-Negra
├── abb.h/.cpp           # Implementação da Árvore Binária de Busca (ABB)
├── verificar.h          # Declarações de validação das propriedades Rubro-Negra
├── verificacao.cpp      # Implementação das rotinas de verificação
├── arquivo.h/.cpp       # Persistência e leitura em arquivo binário
├── auxiliar.h/.cpp      # Funções utilitárias de apoio
├── testes.cpp           # Testes automatizados de inserção, remoção e invariantes
└── experimentos.cpp     # Experimentos de desempenho e análise de altura
```

## Como Compilar e Executar

Utilizando o compilador `g++`:

```bash
# Compilar o programa principal
g++ -std=c++17 main.cpp rubro_negra.cpp abb.cpp arquivo.cpp auxiliar.cpp verificacao.cpp -o arvore_rb

# Executar
./arvore_rb
```

Para executar a suíte de testes:

```bash
g++ -std=c++17 testes.cpp rubro_negra.cpp abb.cpp arquivo.cpp auxiliar.cpp verificacao.cpp -o testes
./testes
```
