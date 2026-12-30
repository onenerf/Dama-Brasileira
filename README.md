# Damas Brasileiras — motor sugere as pretas

App de damas brasileiras (regras oficiais, 64 casas) para celular. Você joga com as duas cores e o motor sugere o melhor lance das pretas.

- Lei da maioria, dama voadora, pedra captura para trás e só vira dama se a jogada terminar na última fileira.
- Empates: 20 lances só de dama, mesma posição 3 vezes e finais de 5 lances. Quem fica sem lance perde.
- App instalável (PWA): pasta `docs/` · Arquivo único: `index.html`
- Motor: `motor/` (C → WebAssembly + rede neural) · Regras: `engine.js` · Testes: `tests/`

Gerar: `motor/build.sh` e `node build.js`
