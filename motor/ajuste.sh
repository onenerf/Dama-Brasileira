#!/bin/bash
# Espera o treino, ajusta os parâmetros da busca (SPSA) com a melhor rede e confere em torneio.
cd "$(dirname "$0")/.."; export TB=motor/finais.bin; L=logs/ciclo.txt
while ! grep -q '^FIM2$' $L; do sleep 3; done
B=$(grep '^melhor' $L | tail -1 | cut -d' ' -f2); cp redes/$B.bin redes/melhor.bin; cp dados/$B.f32 dados/melhor.f32
./tool spsa redes/melhor.bin 12000 12000 4 77 "LMR_A:41:8:0:120,LMR_B:247:20:150:400,HISTR:19:4:0:60,LMR_PV:497:120:0:1500,RFP_M:28:5:8:80,FUT_M:40:7:10:120,RAZ:55:10:15:150,ASP:11:3:4:50,LMRT:433:120:0:1500,LCUT:457:120:0:1500,LIMP:390:120:0:1500,LKIL:1057:200:0:3000,SE_M:10:3:1:40,HB:17:4:2:60" > logs/spsa.txt 2>&1
O=$(grep '^final' logs/spsa.txt | awk '{print $2}'); echo "ajuste: $O" >> $L
echo "ajustado x padrão (40 mil nós, 1200 partidas): $(./tool match redes/melhor.bin "$O" redes/melhor.bin "" 600 n40000 4 991)" >> $L
echo FIM3 >> $L
