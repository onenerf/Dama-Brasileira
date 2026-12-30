#!/bin/bash
# Rodadas maiores: a rede nova só vira a "melhor" se vencer a melhor até então.
cd "$(dirname "$0")/.."; export TB=motor/finais.bin; L=logs/ciclo.txt; B=${B:-3}
while ! grep -q '^FIM$' $L; do sleep 3; done
rodada() { # n jogos nós lambda dados-extras...
  n=$1; j=$2; k=$3; lam=$4; shift 4
  ./tool gen $j $k dados/g$n.bin redes/n$B.bin "" 4 >> $L 2>/dev/null
  { echo "== rede n$n (a partir de n$B) lambda $lam"; ./train dados/n$n.f32 6 $lam 0.0005 --cont dados/n$B.f32 --minc 20 --exp redes/n$n.bin 128 "$@" dados/g$n.bin; } >> $L 2>&1
  R=$(./tool match redes/n$n.bin "" redes/n$B.bin "" 1000 n8000 4 $RANDOM); echo "n$n x n$B (8 mil nós, 2000 partidas): $R" >> $L
  E=$(echo "$R" | sed 's/.*Elo \([+-][0-9]*\).*/\1/'); if [ "$E" -gt 0 ]; then B=$n; fi; echo "melhor: n$B" >> $L; }
rodada 4 130000 4000 0.75 dados/g1.bin dados/g2.bin
rodada 5 130000 5000 0.75 dados/g1.bin dados/g2.bin dados/g4.bin
echo FIM2 >> $L
