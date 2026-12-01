/*
 * comum.h - funções compartilhadas pelas versões sequencial e paralela.
 * Trabalho de Computação de Alto Desempenho - Merge Sort com OpenMP.
 */
#ifndef COMUM_H
#define COMUM_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Gerador determinístico baseado no índice (SplitMix64).
 * Como o valor de cada posição depende só do índice e da semente,
 * o vetor gerado é idêntico na versão sequencial e na paralela,
 * mesmo que a geração seja feita por várias threads. */
static inline int32_t valor_aleatorio(uint64_t i, uint64_t semente) {
    uint64_t z = i + semente * 0x9E3779B97F4A7C15ULL;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    z = z ^ (z >> 31);
    return (int32_t)(z & 0x7FFFFFFF);
}

/* Tempo de parede em segundos (independe do OpenMP). */
static inline double tempo_agora(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

/* Intercala v[ini..meio) e v[meio..fim) usando o vetor auxiliar tmp. */
static inline void intercalar(int32_t *v, int32_t *tmp, long ini, long meio, long fim) {
    long i = ini, j = meio, k = ini;
    while (i < meio && j < fim)
        tmp[k++] = (v[i] <= v[j]) ? v[i++] : v[j++];
    while (i < meio) tmp[k++] = v[i++];
    while (j < fim)  tmp[k++] = v[j++];
    memcpy(v + ini, tmp + ini, (size_t)(fim - ini) * sizeof(int32_t));
}

/* Insertion sort para trechos pequenos (mais rápido que recursão). */
static inline void insercao(int32_t *v, long ini, long fim) {
    for (long i = ini + 1; i < fim; i++) {
        int32_t x = v[i];
        long j = i - 1;
        while (j >= ini && v[j] > x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
}

#define LIMITE_INSERCAO 32

/* Merge sort sequencial (usado pela versão sequencial e como
 * caso base da versão paralela abaixo do cutoff). */
static void merge_sort_seq(int32_t *v, int32_t *tmp, long ini, long fim) {
    if (fim - ini <= LIMITE_INSERCAO) { insercao(v, ini, fim); return; }
    long meio = ini + (fim - ini) / 2;
    merge_sort_seq(v, tmp, ini, meio);
    merge_sort_seq(v, tmp, meio, fim);
    intercalar(v, tmp, ini, meio, fim);
}

#endif
