#!/bin/bash
# Aprendizado: gera partidas com a rede atual, treina, compara com a anterior. uso: motor/ciclo.sh
cd "$(dirname "$0")/.."; export TB=motor/finais.bin; L=logs/ciclo.txt
passo() { # n lambda épocas lr anterior(f32) dados...
  n=$1; lam=$2; ep=$3; lr=$4; ant=$5; shift 5
  { echo "== rede n$n lambda $lam épocas $ep lr $lr dados $*"; ./train dados/n$n.f32 $ep $lam $lr --cont $ant --minc 20 --exp redes/n$n.bin 128 "$@"; } >> $L 2>&1; }
comp() { echo -n "n$1 x $2 (8 mil nós, 600 partidas): " >> $L; ./tool match redes/n$1.bin "" $2 "" 300 n8000 4 $RANDOM >> $L 2>&1; }
while [ ! -f dados/g0.ok ]; do sleep 3; done
passo 1 0.4 6 0.0007 dados/pontos.f32 dados/g0.bin; comp 1 motor/rede_pontos.bin
./tool gen 60000 2500 dados/g1.bin redes/n1.bin "" 4 >> $L 2>/dev/null
passo 2 0.6 6 0.0005 dados/n1.f32 dados/g0.bin dados/g1.bin; comp 2 redes/n1.bin
./tool gen 90000 3000 dados/g2.bin redes/n2.bin "" 4 >> $L 2>/dev/null
passo 3 0.7 6 0.0005 dados/n2.f32 dados/g1.bin dados/g2.bin; comp 3 redes/n2.bin
echo FIM >> $L
