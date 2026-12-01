#!/usr/bin/env bash
# benchmark.sh - roda as duas versões várias vezes e grava a mediana em resultados.csv
# Uso: ./benchmark.sh [repeticoes]
set -e
REP=${1:-5}
TAMANHOS="10000 1000000 10000000 100000000"
THREADS="1 2 4 8 16"
SAIDA=resultados.csv
make -s

mediana() { sort -g | awk '{a[NR]=$1} END{print a[int((NR+1)/2)]}'; }
tempo() { "$@" | sed -E 's/.*tempo=([0-9.]+).*/\1/'; }
checksum() { "$@" | sed -E 's/.*checksum=([0-9]+).*/\1/'; }

echo "n,versao,threads,cutoff,tempo_mediana_s,speedup,eficiencia,resultado_igual" > $SAIDA
for n in $TAMANHOS; do
  ref=$(checksum ./sequencial $n)
  ts=$(for r in $(seq $REP); do tempo ./sequencial $n; done | mediana)
  echo "$n,sequencial,1,-,$ts,1.00,1.00,sim" >> $SAIDA
  echo "n=$n sequencial: $ts s"
  for t in $THREADS; do
    cs=$(checksum ./paralelo $n $t)
    igual=$([ "$cs" = "$ref" ] && echo sim || echo NAO)
    tp=$(for r in $(seq $REP); do tempo ./paralelo $n $t; done | mediana)
    sp=$(awk -v a=$ts -v b=$tp 'BEGIN{printf "%.2f", a/b}')
    ef=$(awk -v a=$ts -v b=$tp -v t=$t 'BEGIN{printf "%.2f", a/b/t}')
    echo "$n,paralela,$t,10000,$tp,$sp,$ef,$igual" >> $SAIDA
    echo "n=$n threads=$t: $tp s  speedup=$sp  igual=$igual"
  done
done

# Experimento do cutoff (granularidade das tasks), N = 10 milhões, 8 threads
n=10000000
ts=$(grep "^$n,sequencial" $SAIDA | cut -d, -f5)
for c in 100 1000 10000 100000 1000000 5000000; do
  tp=$(for r in $(seq $REP); do tempo ./paralelo $n 8 $c; done | mediana)
  sp=$(awk -v a=$ts -v b=$tp 'BEGIN{printf "%.2f", a/b}')
  ef=$(awk -v a=$ts -v b=$tp 'BEGIN{printf "%.2f", a/b/8}')
  echo "$n,paralela-cutoff,8,$c,$tp,$sp,$ef,sim" >> $SAIDA
  echo "cutoff=$c: $tp s speedup=$sp"
done
