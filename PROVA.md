# Prova de 10.000 partidas — protocolo (escrito antes de começar)

- Motor congelado: `motor/rede.bin`, `motor/finais.bin`, `data/memory_seed.json` e o código deste commit. 200 mil posições por lance, com livro.
- 5 adversários, 2.000 partidas cada: `fraco` (500 posições por lance), `medio` (5 mil), `forte` (50 mil), `antiga` (rede do app antigo, 200 mil), `igual` (mesma rede, 200 mil, sem livro). O adversário recebe ainda até 25% de posições a mais, por sorteio.
- Da posição inicial até o fim pelas regras oficiais. Cores e quem sai se alternam. O adversário faz de 1 a 8 lances sorteados no começo; o nosso motor nunca joga ao acaso.
- Sorteios 20000000 a 20001999, nunca usados nos ensaios.
- Todas as partidas contam. Nenhuma é repetida ou descartada; as derrotas são publicadas. Partidas iguais entre si são informadas.
- Comando: `./motor/campanha.sh dados/prova 20000000 2000`

# Resultado (2026-12-31)

| Adversário | Partidas | Diferentes | Vitórias | Empates | Derrotas |
|---|---|---|---|---|---|
| fraco | 2.000 | 1.595 | 1.798 | 202 | 0 |
| medio | 2.000 | 1.938 | 1.573 | 427 | 0 |
| forte | 2.000 | 1.950 | 1.370 | 630 | 0 |
| antiga | 2.000 | 1.942 | 1.400 | 600 | 0 |
| igual | 2.000 | 1.943 | 1.310 | 689 | **1** |
| **Total** | **10.000** | 9.368 (soma por adversário) | **7.451** | **2.548** | **1** |

- Todas as partidas foram refeitas com o motor de regras em JavaScript (`tests/confere_partidas.js`): lances legais e mesmo resultado em todas.
- A derrota (jogo 20001705): com 200 mil posições por lance o motor errou a escolha entre duas capturas no lance 24 (`h6xf8`). Com 2,5 milhões de posições escolhe `h8xf6` e avalia a posição como igual.
- Limites: o adversário começa com lances sorteados, o que o prejudica, e joga sem livro. O resultado não prova que o motor é imbatível.
- Ensaios anteriores acharam e corrigiram três defeitos: nota errada no livro, tabela de finais errada em dama e 2 pedras x dama, e contador não zerado no simulador (partidas vazias contadas como empate).
- Todas as partidas: `resultados/prova_10000_partidas.jsonl.gz`.

# Testado e rejeitado: preferir posições com mais peças (2027-01-01)

Ideia: diminuir os empates fazendo o motor evitar trocas quando os lances são quase iguais. 50 mil posições por lance, 1.600 partidas por linha, aberturas novas:

| Intensidade | x 10 vezes mais fraco | x 3 vezes mais fraco | x igual |
|---|---|---|---|
| 0 (app) | +364 =1226 −10 | +131 =1449 −20 | +36 =1528 −36 |
| 25 | +393 =1200 −7 | +131 =1447 −22 | +39 =1495 −66 |
| 40 | +375 =1210 −15 | +112 =1460 −28 | +33 =1489 −78 |

Não vence claramente mais e perde cerca do dobro contra um igual. O ganho do primeiro teste (173 → 225 vitórias em 800) não se repetiu. Código retirado (está no commit a2d8faa).
