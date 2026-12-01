/*
 * paralelo.c - Merge Sort PARALELO com OpenMP.
 *
 * Uso: ./paralelo <N> <threads> [cutoff] [semente]
 *   N        quantidade de inteiros a ordenar
 *   threads  número de threads (1, 2, 4, 8, ...)
 *   cutoff   tamanho mínimo de subvetor para criar nova task (padrão 10000)
 *   semente  semente do gerador (padrão 42)
 *
 * Recursos do OpenMP utilizados:
 *   - #pragma omp parallel / single   : cria a equipe de threads e uma única
 *                                       thread inicia a recursão
 *   - #pragma omp task                : cada metade do vetor vira uma tarefa
 *   - #pragma omp taskwait            : sincroniza (espera as duas metades
 *                                       antes de intercalar)
 *   - #pragma omp parallel for        : geração dos dados em paralelo
 *   - reduction(&&:...) / reduction(+:...) : verificação e checksum em paralelo
 *   - omp_set_num_threads / omp_get_wtime
 */
#include <omp.h>
#include "comum.h"

static long CUTOFF = 10000;

static void merge_sort_par(int32_t *v, int32_t *tmp, long ini, long fim) {
    /* Abaixo do cutoff, criar tarefas custa mais do que ganha:
     * resolve sequencialmente. */
    if (fim - ini <= CUTOFF) {
        merge_sort_seq(v, tmp, ini, fim);
        return;
    }
    long meio = ini + (fim - ini) / 2;

    /* As duas metades são independentes (escrevem em regiões disjuntas
     * de v e tmp), então podem rodar como tarefas em paralelo. */
    #pragma omp task shared(v, tmp) firstprivate(ini, meio)
    merge_sort_par(v, tmp, ini, meio);

    #pragma omp task shared(v, tmp) firstprivate(meio, fim)
    merge_sort_par(v, tmp, meio, fim);

    /* Sincronização: só pode intercalar depois que as duas metades
     * estiverem ordenadas. */
    #pragma omp taskwait
    intercalar(v, tmp, ini, meio, fim);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <N> <threads> [cutoff] [semente]\n", argv[0]);
        return 1;
    }
    long n = atol(argv[1]);
    int threads = atoi(argv[2]);
    if (argc > 3) CUTOFF = atol(argv[3]);
    uint64_t semente = (argc > 4) ? strtoull(argv[4], NULL, 10) : 42;

    omp_set_num_threads(threads);

    int32_t *v   = malloc((size_t)n * sizeof(int32_t));
    int32_t *tmp = malloc((size_t)n * sizeof(int32_t));
    if (!v || !tmp) { fprintf(stderr, "Memoria insuficiente\n"); return 1; }

    /* 1) Geração dos dados em paralelo (laço paralelizado).
     *    Cada posição depende apenas do índice -> mesmo vetor da sequencial. */
    #pragma omp parallel for schedule(static)
    for (long i = 0; i < n; i++)
        v[i] = valor_aleatorio((uint64_t)i, semente);

    /* 2) Ordenação com tasks (trecho cronometrado) */
    double t0 = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single
        merge_sort_par(v, tmp, 0, n);
    }   /* barreira implícita: todas as tarefas terminaram aqui */
    double t1 = omp_get_wtime();

    /* 3) Verificação em paralelo com reduções */
    int ordenado = 1;
    unsigned long long checksum = 0;
    #pragma omp parallel for reduction(&&:ordenado) reduction(+:checksum) schedule(static)
    for (long i = 0; i < n; i++) {
        if (i > 0 && v[i - 1] > v[i]) ordenado = 0;
        checksum += (unsigned long long)v[i] * (unsigned long long)(i % 1000 + 1);
    }

    printf("versao=paralela threads=%d n=%ld tempo=%.6f ordenado=%s checksum=%llu\n",
           threads, n, t1 - t0, ordenado ? "sim" : "NAO", checksum);

    free(v); free(tmp);
    return ordenado ? 0 : 2;
}
