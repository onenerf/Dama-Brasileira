// Gera posições ao acaso com os resultados do motor JS, para conferir o motor em C: node motor/check.js | tool check
const D = require('../engine.js'); const e = D.createEngine({ ttBits: 8 });
let seed = 7; const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return (seed >> 8) % n; };
const CH = { 0: '.', 1: 'b', 2: 'B', '-1': 'r', '-2': 'R' }; const out = [];
function put(b, side, kcAll) { // resultado de cada posição e soma dos contadores depois de cada lance
  e.setPosition(b, side, kcAll, null, 0); const ms = e.legalMoves(), p1 = ms.length, p3 = p1 ? e.perft(3) : 0, ev = e.evaluate(), h = e.learnKey(), st = e.status(); let sum = 0;
  if (!st.over) for (const m of ms) { e.setPosition(b, side, kcAll, null, 0); e.playMove(m); sum += e.kcAll * 3 + (e.status().over ? 1 : 0); }
  out.push(D.DARK.map(q => CH[b[q]]).join('') + ` ${side} ${kcAll} ${p1} ${p3} ${ev} ${h[0]} ${h[1]} ${sum} ${st.over ? st.winner : 9}`);
}
for (let t = 0; t < 8000; t++) {
  const b = new Int8Array(64), free = D.DARK.slice(), np = 2 + rnd(t & 1 ? 3 : 16);
  for (let i = 0; i < np; i++) { const q = free.splice(rnd(free.length), 1)[0], r = q >> 3; let v = [1, -1, 1, -1, 2, -2][rnd(6)]; if ((v === 1 && r === 7) || (v === -1 && r === 0)) v *= 2; b[q] = v; }
  put(b, rnd(2) ? 1 : -1, rnd(4) ? rnd(41) : 0);
}
for (let g = 0; g < 60; g++) { const G = D.createGame(e, { board: D.initialBoard(), side: g & 1 ? 1 : -1 });
  for (;;) { const s = G.snapshot(); e.setPosition(s.board, s.side, s.kc, s.hist, s.ply); if (e.status().over) break; put(Int8Array.from(s.board), s.side, s.kc); e.setPosition(s.board, s.side, s.kc, s.hist, s.ply); const m = e.legalMoves(); G.play(m[rnd(m.length)]); } }
process.stdout.write(out.join('\n') + '\n');
