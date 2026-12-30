#!/bin/sh
# compila as ferramentas nativas (auto-jogo, torneios, treino)
cd "$(dirname "$0")"; F="-O3 -march=native -ffast-math -w"
gcc $F -o tool motor/tool.c motor/dama.c motor/tb.c -lpthread -lm && gcc $F -DKB=4 -DOK=4 -DPAT=4 -o train motor/train.c -lpthread -lm && gcc $F -o tbgen motor/tbgen.c motor/dama.c motor/tb.c -lpthread -lm
