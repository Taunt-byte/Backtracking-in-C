/*
 * backtracking.c - Demonstracao de Backtracking em C
 *
 * Problema: SOMA DE SUBCONJUNTOS (Subset Sum)
 *   Dado um conjunto de numeros inteiros positivos e um valor alvo,
 *   encontrar TODOS os subconjuntos cuja soma seja exatamente o alvo.
 *
 * Ideia do backtracking:
 *   Para cada numero existem duas escolhas: INCLUIR ou NAO INCLUIR.
 *   O algoritmo tenta uma escolha, segue em frente (recursao) e, ao voltar,
 *   DESFAZ a escolha e tenta a outra. Se a soma parcial ja passou do alvo,
 *   o caminho e abandonado (poda), pois so ha numeros positivos.
 *
 * Uso:
 *   backtracking                 -> roda o exemplo padrao {2, 4, 6, 8}, alvo 10
 *   backtracking 15 3 5 7 10     -> alvo 15 com os numeros 3, 5, 7 e 10
 *   backtracking -v ...          -> modo detalhado: mostra a arvore de decisoes
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define MAX_NUMEROS 32

typedef struct {
    const int *numeros;           /* numeros disponiveis                    */
    int tamanho;                  /* quantidade de numeros                  */
    int alvo;                     /* soma que queremos alcancar             */
    int escolhido[MAX_NUMEROS];   /* escolhido[i] = 1 se numeros[i] entrou  */
    int verbose;                  /* 1 = imprime a arvore de decisoes       */
    long chamadas;                /* estatistica: chamadas recursivas       */
    long podas;                   /* estatistica: caminhos abandonados      */
    int solucoes;                 /* estatistica: solucoes encontradas      */
} Contexto;

static void indentar(int nivel) {
    for (int i = 0; i < nivel; i++) printf("|   ");
}

static void imprimir_lista(const int *v, int n, const int *mascara) {
    int primeiro = 1;
    printf("{");
    for (int i = 0; i < n; i++) {
        if (mascara && !mascara[i]) continue;
        printf(primeiro ? "%d" : ", %d", v[i]);
        primeiro = 0;
    }
    printf("}");
}

/*
 * indice: qual numero estamos decidindo agora
 * soma:   soma dos numeros escolhidos ate aqui
 */
static void backtrack(Contexto *c, int indice, int soma) {
    c->chamadas++;

    /* 1) Caso de sucesso: achamos uma combinacao valida. */
    if (soma == c->alvo) {
        c->solucoes++;
        if (c->verbose) indentar(indice);
        printf("%sSolucao %d: ", c->verbose ? "[OK] " : "", c->solucoes);
        imprimir_lista(c->numeros, c->tamanho, c->escolhido);
        printf("\n");
        return;
    }

    /* 2) Poda: passou do alvo -> nenhum caminho daqui pode dar certo. */
    if (soma > c->alvo) {
        c->podas++;
        if (c->verbose) {
            indentar(indice);
            printf("[X] poda: soma %d passou do alvo %d, volta\n", soma, c->alvo);
        }
        return;
    }

    /* 3) Acabaram os numeros sem chegar no alvo. */
    if (indice == c->tamanho) {
        if (c->verbose) {
            indentar(indice);
            printf("[-] sem mais numeros (soma %d), volta\n", soma);
        }
        return;
    }

    int x = c->numeros[indice];

    /* Escolha A: INCLUIR numeros[indice] */
    if (c->verbose) {
        indentar(indice);
        printf("+ inclui %d  (soma %d -> %d)\n", x, soma, soma + x);
    }
    c->escolhido[indice] = 1;            /* faz a escolha   */
    backtrack(c, indice + 1, soma + x);  /* explora         */
    c->escolhido[indice] = 0;            /* DESFAZ a escolha (o "back" do backtracking) */

    /* Escolha B: NAO INCLUIR numeros[indice] */
    if (c->verbose) {
        indentar(indice);
        printf("- pula %d    (soma continua %d)\n", x, soma);
    }
    backtrack(c, indice + 1, soma);
}

static int ler_inteiro(const char *texto, int *saida) {
    char *fim;
    errno = 0;
    long v = strtol(texto, &fim, 10);
    if (errno != 0 || *texto == '\0' || *fim != '\0' || v < INT_MIN || v > INT_MAX)
        return 0;
    *saida = (int)v;
    return 1;
}

static void ajuda(const char *prog) {
    printf("Uso: %s [-v] [alvo n1 n2 ... nN]\n\n", prog);
    printf("  -v, --verbose   mostra a arvore de decisoes do backtracking\n");
    printf("  -h, --help      mostra esta ajuda\n\n");
    printf("Sem argumentos roda o exemplo: alvo 10, numeros {2, 4, 6, 8}.\n");
    printf("Os numeros devem ser inteiros positivos (maximo %d).\n", MAX_NUMEROS);
}

int main(int argc, char *argv[]) {
    int exemplo[] = {2, 4, 6, 8};
    int numeros[MAX_NUMEROS];
    int tamanho = 0, alvo = 10, verbose = 0, tem_alvo = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose = 1;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            ajuda(argv[0]);
            return 0;
        } else {
            int v;
            if (!ler_inteiro(argv[i], &v)) {
                fprintf(stderr, "Erro: '%s' nao e um numero inteiro valido.\n", argv[i]);
                return 1;
            }
            if (!tem_alvo) {
                alvo = v;
                tem_alvo = 1;
            } else {
                if (v <= 0) {
                    fprintf(stderr, "Erro: use apenas numeros positivos (recebido %d).\n", v);
                    return 1;
                }
                if (tamanho == MAX_NUMEROS) {
                    fprintf(stderr, "Erro: no maximo %d numeros.\n", MAX_NUMEROS);
                    return 1;
                }
                numeros[tamanho++] = v;
            }
        }
    }

    if (!tem_alvo) {                      /* nenhum argumento: exemplo padrao */
        tamanho = (int)(sizeof(exemplo) / sizeof(exemplo[0]));
        memcpy(numeros, exemplo, sizeof(exemplo));
    } else if (tamanho == 0) {
        fprintf(stderr, "Erro: informe o alvo e pelo menos um numero.\n\n");
        ajuda(argv[0]);
        return 1;
    }

    Contexto c;
    memset(&c, 0, sizeof(c));             /* zera escolhido[] e os contadores */
    c.numeros = numeros;
    c.tamanho = tamanho;
    c.alvo = alvo;
    c.verbose = verbose;

    printf("=== Backtracking: Soma de Subconjuntos ===\n");
    printf("Numeros: ");
    imprimir_lista(numeros, tamanho, NULL);
    printf("\nAlvo:    %d\n\n", alvo);

    backtrack(&c, 0, 0);

    if (c.solucoes == 0)
        printf("Nenhum subconjunto soma %d.\n", alvo);

    printf("\nResumo: %d solucao(oes), %ld chamadas recursivas, %ld podas.\n",
           c.solucoes, c.chamadas, c.podas);
    return 0;
}
