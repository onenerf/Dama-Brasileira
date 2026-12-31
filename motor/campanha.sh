#!/bin/bash
# campanha.sh PASTA PRIMEIRA JOGOS_POR_ADVERSÁRIO [adversários...] — motor do app (200 mil nós por lance, com livro) da posição inicial, regras oficiais
cd "$(dirname "$0")/.."; export TB=motor/finais.bin BITS=${BITS:-17}; D=$1; F=$2; G=$3; shift 3; mkdir -p $D
N=motor/rede.bin; V=data/memory_seed.json; E=${NOS:-200000}
for a in ${@:-fraco medio forte antiga igual}; do
  case $a in fraco) o="$N 500";; medio) o="$N 5000";; forte) o="$N $((E/4))";; antiga) o="motor/rede_pontos.bin $E";; igual) o="$N $E";; esac
  set -- $o; ./tool sim $a $G $F $N $E $V $1 $2 "" 6 $D/$a.jsonl | tee -a $D/resumo.txt
done
echo FIM >> $D/resumo.txt
