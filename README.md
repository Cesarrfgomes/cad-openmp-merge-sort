# Merge Sort Paralelo com OpenMP

Trabalho da disciplina **Computação de Alto Desempenho** — Sistemas de Informação, 8º semestre (UNEX).

Ordenação de grandes conjuntos de dados com Merge Sort, em duas versões:

- `sequencial.c` — versão sequencial, sem OpenMP.
- `paralelo.c` — versão paralela com OpenMP (`parallel`, `single`, `task`, `taskwait`, `parallel for`, `reduction`).
- `comum.h` — gerador de dados, merge e verificação compartilhados pelas duas versões.
- `benchmark.sh` — executa os testes com 1, 2, 4, 8 e 16 threads e grava `resultados.csv`.

## Compilar e executar

```bash
make
./sequencial 10000000          # N = 10 milhões
./paralelo 10000000 4          # N = 10 milhões, 4 threads
./paralelo 10000000 8 1000     # 8 threads, cutoff de 1000 elementos
./benchmark.sh 5               # todos os testes (mediana de 5 execuções)
```

Cada execução imprime o tempo, se o vetor ficou ordenado e um checksum; checksums iguais indicam que as duas versões produziram o mesmo resultado.

## Resultados (AMD Ryzen 7 5700G, 8 núcleos / 16 threads)

| N | Sequencial | Paralelo (16 threads) | Speedup |
| --- | --- | --- | --- |
| 100 milhões | 7,93 s | 1,66 s | 4,76× |
| 10 milhões | 0,68 s | 0,17 s | 3,95× |
| 10 mil | 0,42 ms | 0,45 ms | 0,95× |

Tabela completa em `resultados.csv`.
