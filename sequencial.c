/*
 * sequencial.c - Merge Sort SEQUENCIAL (sem OpenMP).
 *
 * Uso: ./sequencial <N> [semente]
 *   N       quantidade de inteiros a ordenar
 *   semente semente do gerador (padrão 42)
 */
#include "comum.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <N> [semente]\n", argv[0]);
        return 1;
    }
    long n = atol(argv[1]);
    uint64_t semente = (argc > 2) ? strtoull(argv[2], NULL, 10) : 42;

    int32_t *v   = malloc((size_t)n * sizeof(int32_t));
    int32_t *tmp = malloc((size_t)n * sizeof(int32_t));
    if (!v || !tmp) { fprintf(stderr, "Memoria insuficiente\n"); return 1; }

    /* 1) Geração dos dados */
    for (long i = 0; i < n; i++)
        v[i] = valor_aleatorio((uint64_t)i, semente);

    /* 2) Ordenação (trecho cronometrado) */
    double t0 = tempo_agora();
    merge_sort_seq(v, tmp, 0, n);
    double t1 = tempo_agora();

    /* 3) Verificação: vetor ordenado + checksum para comparar com a paralela */
    int ordenado = 1;
    unsigned long long checksum = 0;
    for (long i = 0; i < n; i++) {
        if (i > 0 && v[i - 1] > v[i]) ordenado = 0;
        checksum += (unsigned long long)v[i] * (unsigned long long)(i % 1000 + 1);
    }

    printf("versao=sequencial threads=1 n=%ld tempo=%.6f ordenado=%s checksum=%llu\n",
           n, t1 - t0, ordenado ? "sim" : "NAO", checksum);

    free(v); free(tmp);
    return ordenado ? 0 : 2;
}
