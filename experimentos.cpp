// experimentos do enunciado: rubro-negra (RN) contra a ABB comum

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rubro_negra.h"
#include "verificacao.h"
#include "arquivo.h"
#include "abb.h"
#include "auxiliar.h"

// relogio em microssegundos.
// o clock() do Windows so conta de 1 em 1 milissegundo e uma operacao leva
// menos de 1 microssegundo, entao usamos o contador de tempo do sistema
#ifdef _WIN32
#include <windows.h>
double agora(void) {
    LARGE_INTEGER frequencia, contador;
    QueryPerformanceFrequency(&frequencia); // quantas contagens por segundo
    QueryPerformanceCounter(&contador);
    return (double) contador.QuadPart * 1000000.0 / (double) frequencia.QuadPart;
}
#else
#include <time.h>
double agora(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000.0 + t.tv_nsec / 1000.0;
}
#endif

// resultado de uma rodada (os tempos sao em microssegundos por operacao)
typedef struct Resultado {
    int n;
    char ordem[32];
    double altura_rn, altura_abb;
    double rotacoes_por_insercao;
    double ins_rn, ins_abb;
    double bus_rn, bus_abb;
    double rem_rn, rem_abb;
    int valida; // 1 se a arvore passou em todas as verificacoes
} Resultado;

const char* sim_nao(int valor) {
    if (valor) return "SIM";
    return "NAO";
}

// as remocoes usam as mesmas chaves, so que embaralhadas,
// pra nenhuma das duas arvores sair ganhando pela ordem
void preparar_remocao(const int *chaves, int *remocao, int n) {
    for (int i = 0; i < n; i++) remocao[i] = chaves[i];
    embaralhar(remocao, n);
}

// roda as mesmas chaves, na mesma ordem, nas duas arvores
Resultado rodar(const int *chaves, const int *remocao, int n, const char *ordem) {
    Resultado r;
    r.n = n;
    strcpy(r.ordem, ordem);
    double t0, t1;
    int achadas = 0; // quantas buscas acharam a chave (tem que ser todas)

    // rubro-negra
    Arvore arvore;
    iniciar_arvore(&arvore);

    t0 = agora();
    for (int i = 0; i < n; i++) inserir(&arvore, chaves[i]);
    t1 = agora();
    r.ins_rn = (t1 - t0) / n;
    r.altura_rn = altura(arvore.raiz);
    r.rotacoes_por_insercao = (double) arvore.rotacoes / n;
    int valida = verificar_arvore(&arvore);

    t0 = agora();
    for (int i = 0; i < n; i++) achadas += (buscar(&arvore, chaves[i]) != NULL);
    t1 = agora();
    r.bus_rn = (t1 - t0) / n;

    // remove metade, confere a arvore (fora do tempo) e depois remove o resto
    t0 = agora();
    for (int i = 0; i < n / 2; i++) remover(&arvore, remocao[i]);
    t1 = agora();
    double tempo_remocao = t1 - t0;
    valida = valida && verificar_arvore(&arvore);
    t0 = agora();
    for (int i = n / 2; i < n; i++) remover(&arvore, remocao[i]);
    t1 = agora();
    tempo_remocao += t1 - t0;
    r.rem_rn = tempo_remocao / n;
    valida = valida && verificar_arvore(&arvore) && arvore.raiz == NULL;
    r.valida = valida;
    liberar_arvore(&arvore);

    // ABB comum
    NoBinario *raiz_abb = NULL;

    t0 = agora();
    for (int i = 0; i < n; i++) raiz_abb = inserir_abb(raiz_abb, chaves[i]);
    t1 = agora();
    r.ins_abb = (t1 - t0) / n;
    r.altura_abb = altura_abb(raiz_abb, n);

    t0 = agora();
    for (int i = 0; i < n; i++) achadas += (busca_abb(raiz_abb, chaves[i]) != NULL);
    t1 = agora();
    r.bus_abb = (t1 - t0) / n;

    t0 = agora();
    for (int i = 0; i < n; i++) raiz_abb = remover_abb(raiz_abb, remocao[i]);
    t1 = agora();
    r.rem_abb = (t1 - t0) / n;
    if (raiz_abb != NULL) r.valida = 0; // a ABB tambem tem que terminar vazia
    liberar_abb(raiz_abb, n);

    if (achadas != 2 * n) r.valida = 0;
    return r;
}

// escreve o numero com virgula no lugar do ponto, pro Excel em portugues entender
void escrever_numero(FILE *f, double valor) {
    char texto[64];
    snprintf(texto, sizeof(texto), "%.3f", valor);
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '.') texto[i] = ',';
    }
    fprintf(f, "%s", texto);
}

void imprimir_linha(Resultado r) {
    printf("%7d  %-20s %6.1f %8.1f %8.3f | %8.3f %10.3f | %8.3f %10.3f | %8.3f %10.3f | %s\n",
           r.n, r.ordem, r.altura_rn, r.altura_abb, r.rotacoes_por_insercao,
           r.ins_rn, r.ins_abb, r.bus_rn, r.bus_abb, r.rem_rn, r.rem_abb,
           sim_nao(r.valida));
    fflush(stdout); // pra linha aparecer na hora, sem esperar o resto
}

void salvar_linha_csv(FILE *f, Resultado r) {
    fprintf(f, "%d;%s;", r.n, r.ordem);
    escrever_numero(f, r.altura_rn); fprintf(f, ";");
    escrever_numero(f, r.altura_abb); fprintf(f, ";");
    escrever_numero(f, r.rotacoes_por_insercao); fprintf(f, ";");
    escrever_numero(f, r.ins_rn); fprintf(f, ";");
    escrever_numero(f, r.ins_abb); fprintf(f, ";");
    escrever_numero(f, r.bus_rn); fprintf(f, ";");
    escrever_numero(f, r.bus_abb); fprintf(f, ";");
    escrever_numero(f, r.rem_rn); fprintf(f, ";");
    escrever_numero(f, r.rem_abb); fprintf(f, ";");
    fprintf(f, "%s\n", sim_nao(r.valida));
}

// copia as chaves em ordem pra dentro do vetor (qtd conta quantas ja foram)
void copiar_em_ordem(NoFLA *no, int *v, int *qtd) {
    if (no == NULL) return;
    copiar_em_ordem(no->esq, v, qtd);
    v[*qtd] = no->chave;
    (*qtd)++;
    copiar_em_ordem(no->dir, v, qtd);
}

// experimento 5: salva uma arvore de 10.000 nos, carrega de volta e compara
void experimento_persistencia(void) {
    int n = 10000;
    int *chaves = (int*) malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) chaves[i] = i + 1;
    embaralhar(chaves, n);

    Arvore original, carregada;
    iniciar_arvore(&original);
    iniciar_arvore(&carregada);
    for (int i = 0; i < n; i++) inserir(&original, chaves[i]);

    int salvou = salvar_arvore(&original, "arvore_10000.bin");
    int carregou = carregar_arvore(&carregada, "arvore_10000.bin");

    int *a = (int*) malloc(sizeof(int) * n);
    int *b = (int*) malloc(sizeof(int) * n);
    int qa = 0, qb = 0;
    copiar_em_ordem(original.raiz, a, &qa);
    copiar_em_ordem(carregada.raiz, b, &qb);
    int mesma_em_ordem = (qa == qb);
    for (int i = 0; i < qa && mesma_em_ordem; i++) {
        if (a[i] != b[i]) mesma_em_ordem = 0;
    }
    int altura_a = altura(original.raiz);
    int altura_b = altura(carregada.raiz);

    printf("\n=== Experimento 5: persistencia com %d nos ===\n", n);
    printf("Salvou em arvore_10000.bin:    %s\n", sim_nao(salvou));
    printf("Carregou de volta:             %s\n", sim_nao(carregou));
    printf("Mesma em-ordem:                %s\n", sim_nao(mesma_em_ordem));
    printf("Mesma altura:                  %s (%d e %d)\n", sim_nao(altura_a == altura_b),
           altura_a, altura_b);
    printf("Mesmas cores e mesma forma:    %s\n",
           sim_nao(arvores_iguais(original.raiz, carregada.raiz)));
    printf("Arvore carregada e valida:     %s\n", sim_nao(verificar_arvore(&carregada)));

    liberar_arvore(&original);
    liberar_arvore(&carregada);
    free(chaves);
    free(a);
    free(b);
}

int main() {
    srand(2026); // semente fixa pra dar sempre o mesmo resultado
    int tamanhos[3] = {1000, 10000, 100000};
    int repeticoes_aleatorias = 5;

    FILE *csv = fopen("resultados.csv", "w");
    if (csv != NULL) {
        fprintf(csv, "N;Ordem;Altura RN;Altura ABB;Rotacoes por insercao;"
                     "Inserir RN (us);Inserir ABB (us);Buscar RN (us);Buscar ABB (us);"
                     "Remover RN (us);Remover ABB (us);5 propriedades OK\n");
    }

    printf("=== Experimentos 1 a 4: altura, tempo, rotacoes e verificacao ===\n");
    printf("Leva alguns minutos: a ABB comum com 100.000 chaves em ordem e lenta.\n");
    printf("Tempos em microssegundos por operacao. RN = rubro-negra.\n\n");
    printf("%7s  %-20s %6s %8s %8s | %8s %10s | %8s %10s | %8s %10s | %s\n",
           "N", "Ordem", "AltRN", "AltABB", "Rot/ins",
           "InsRN", "InsABB", "BusRN", "BusABB", "RemRN", "RemABB", "Valida");

    int total_instancias = 0, instancias_validas = 0;

    for (int t = 0; t < 3; t++) {
        int n = tamanhos[t];
        int *chaves = (int*) malloc(sizeof(int) * n);
        int *remocao = (int*) malloc(sizeof(int) * n);

        // ordem crescente
        for (int i = 0; i < n; i++) chaves[i] = i + 1;
        preparar_remocao(chaves, remocao, n);
        Resultado r = rodar(chaves, remocao, n, "crescente");
        imprimir_linha(r);
        if (csv != NULL) salvar_linha_csv(csv, r);
        total_instancias++;
        instancias_validas += r.valida;

        // ordem decrescente
        for (int i = 0; i < n; i++) chaves[i] = n - i;
        preparar_remocao(chaves, remocao, n);
        r = rodar(chaves, remocao, n, "decrescente");
        imprimir_linha(r);
        if (csv != NULL) salvar_linha_csv(csv, r);
        total_instancias++;
        instancias_validas += r.valida;

        // extra: ordem aleatoria, media de 5 rodadas
        Resultado media;
        memset(&media, 0, sizeof(media));
        media.valida = 1;
        for (int k = 0; k < repeticoes_aleatorias; k++) {
            for (int i = 0; i < n; i++) chaves[i] = i + 1;
            embaralhar(chaves, n);
            preparar_remocao(chaves, remocao, n);
            Resultado x = rodar(chaves, remocao, n, "aleatoria");
            media.altura_rn += x.altura_rn / repeticoes_aleatorias;
            media.altura_abb += x.altura_abb / repeticoes_aleatorias;
            media.rotacoes_por_insercao += x.rotacoes_por_insercao / repeticoes_aleatorias;
            media.ins_rn += x.ins_rn / repeticoes_aleatorias;
            media.ins_abb += x.ins_abb / repeticoes_aleatorias;
            media.bus_rn += x.bus_rn / repeticoes_aleatorias;
            media.bus_abb += x.bus_abb / repeticoes_aleatorias;
            media.rem_rn += x.rem_rn / repeticoes_aleatorias;
            media.rem_abb += x.rem_abb / repeticoes_aleatorias;
            media.valida = media.valida && x.valida;
            total_instancias++;
            instancias_validas += x.valida;
        }
        media.n = n;
        strcpy(media.ordem, "aleatoria (media 5)");
        imprimir_linha(media);
        if (csv != NULL) salvar_linha_csv(csv, media);

        free(chaves);
        free(remocao);
    }

    if (csv != NULL) fclose(csv);

    printf("\nTaxa de sucesso da verificacao: %d de %d instancias (%.0f%%)\n",
           instancias_validas, total_instancias,
           100.0 * instancias_validas / total_instancias);
    printf("Tabela salva em resultados.csv (separador ; e virgula decimal).\n");

    experimento_persistencia();
    return 0;
}
