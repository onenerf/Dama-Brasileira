// Confere partidas simuladas com o motor de regras do app: node tests/confere_partidas.js arquivo.jsonl
const D = require('../engine.js'), fs = require('fs'), e = D.createEngine({ ttBits: 4 });
const T = {}, set = new Set(); let bad = 0, n = 0, amb = 0; const why = {};
for (const l of fs.readFileSync(process.argv[2], 'utf8').trim().split('\n')) {
  const g = JSON.parse(l), L = g.lances.split(' '), stm = g.sai === 'pretas' ? 1 : -1; n++; set.add(g.sai + g.lances);
  const opt = ms => { const o = []; const s = new Set(); for (const m of ms) { const k = m.from + ',' + m.to + ',' + [...m.caps].sort().join(); if (!s.has(k)) { s.add(k); o.push(m); } } return o; };
  let res = null, visits = 0; // capturas com a mesma casa de saída e chegada podem ter mais de um caminho: tenta todos
  const go = (pre) => { if (res || ++visits > 60) return; e.setPosition(D.initialBoard(), stm, 0, null, 0); for (const m of pre) e.playMove(m); const seq = [...pre];
    for (let i = pre.length; i < L.length; i++) { const st = e.status(); if (st.over) return; const [a, b] = L[i].split(/[-x]/), cap = L[i][2] === 'x'; const c = opt(e.legalMoves().filter(m => D.sqName(m.from) === a && D.sqName(m.to) === b && (m.caps.length > 0) === cap)); if (!c.length) return;
      if (c.length > 1) { for (const m of c) go([...seq, m]); return; } e.playMove(c[0]); seq.push(c[0]); }
    const st = e.status(); if (st.over) res = st; };
  go([]); if (visits > 1) amb++;
  const cor = g.motor === 'pretas' ? 1 : -1, r = res && (res.winner ? (Math.sign(res.winner) === cor ? 1 : -1) : 0);
  if (!res || r !== g.resultado) { bad++; if (bad < 4) console.log('DIF', g.jogo, res, g.resultado); } else { T[r] = (T[r] || 0) + 1; why[res.reason] = (why[res.reason] || 0) + 1; }
}
console.log(process.argv[2].split('/').pop(), n, 'partidas,', set.size, 'diferentes, +' + (T[1] || 0), '=' + (T[0] || 0), '-' + (T[-1] || 0), 'não conferem:', bad, JSON.stringify(why));
