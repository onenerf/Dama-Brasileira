# Prova de 10.000 partidas — protocolo (escrito antes de começar)

- Motor congelado: `motor/rede.bin`, `motor/finais.bin`, `data/memory_seed.json` e o código deste commit. 200 mil posições por lance, com livro.
- 5 adversários, 2.000 partidas cada: `fraco` (500 posições por lance), `medio` (5 mil), `forte` (50 mil), `antiga` (rede do app antigo, 200 mil), `igual` (mesma rede, 200 mil, sem livro). O adversário recebe ainda até 25% de posições a mais, por sorteio.
- Da posição inicial até o fim pelas regras oficiais. Cores e quem sai se alternam. O adversário faz de 1 a 8 lances sorteados no começo; o nosso motor nunca joga ao acaso.
- Sorteios 20000000 a 20001999, nunca usados nos ensaios.
- Todas as partidas contam. Nenhuma é repetida ou descartada; as derrotas são publicadas. Partidas iguais entre si são informadas.
- Comando: `./motor/campanha.sh dados/prova 20000000 2000`
