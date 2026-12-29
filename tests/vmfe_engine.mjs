/* VMFE's engine taken out of its page and run by Node: node vmfe_engine.mjs PAGE FILE OUT
 * Into OUT: look.json, what the file is and what is in it; check.json; of a MUF raw_XX.csv and
 * physical_XX.csv, a stream each, raw.db and physical.db, wave.json, the first group's values in
 * 800 columns at once and one by one, rows.json, ten steps of every group; of an MLF parts.json
 * and part_N.bin. With no FILE the page's words come out: node vmfe_engine.mjs PAGE */
import fs from 'node:fs';
import path from 'node:path';

const [page, name, out] = process.argv.slice(2);
const html = fs.readFileSync(page, 'utf8');
const script = html.match(/<script id="engine">\n([\s\S]*?)<\/script>/)[1];
const wasm = Buffer.from(html.match(/<script id="wasm"[^>]*>\n(.*)\n/)[1], 'base64');
if (!name) {
  const own = html.slice(html.lastIndexOf('<script>') + 8, html.lastIndexOf('</script>'));
  const table = n => own.match(new RegExp('const ' + n + ' = \\{[\\s\\S]*?\\n\\};'))[0];
  const {WORDS, KEYS} = new Function(table('WORDS') + table('KEYS') + 'return {WORDS, KEYS}')();
  const code = own.replace(table('WORDS'), '');
  fs.writeFileSync(1, JSON.stringify({words: WORDS, keys: KEYS, code}));
  process.exit();
}

const fd = fs.openSync(name, 'r'), file = {size: fs.fstatSync(fd).size};
const io = {
  read(_, at, n) {
    const b = Buffer.alloc(Math.max(0, Math.min(n, file.size - at)));
    fs.readSync(fd, b, 0, b.length, at);
    return new Uint8Array(b.buffer, b.byteOffset, b.length);
  },
};
const {engine, fit} = new Function(script + 'return {engine, fit}')();
const run = await engine(io, wasm);
const save = (n, v) => fs.writeFileSync(path.join(out, n), typeof v === 'string' ||
  ArrayBuffer.isView(v) ? v : JSON.stringify(v));
/* a long work done to its end, its pieces written where they belong */
const work = (what, options, names) => {
  const files = {}, ends = {};
  run('begin', 1, file, what, options);
  for (;;) {
    const r = run('go');
    for (const o of r.out || []) {
      const b = Buffer.from(o.data), n = names(o.to);
      if (!(n in files)) [files[n], ends[n]] = [fs.openSync(path.join(out, n), 'w'), 0];
      fs.writeSync(files[n], b, 0, b.length, o.at === undefined ? ends[n] : o.at);
      if (o.at === undefined) ends[n] += b.length;
    }
    if (r.done) return r;
  }
};

fs.mkdirSync(out, {recursive: true});
const d = run('look', 1, file);
save('look.json', d);
if (d) save('check.json', work('check', {}));
if (d && d.kind === 'muf') {
  const hex = k => k.toString(16).toUpperCase().padStart(2, '0');
  for (const raw of [true, false]) {
    const word = raw ? 'raw' : 'physical';
    work('csv', {raw}, k => `${word}_${hex(k)}.csv`);
    work('sql', {raw, name: 'sample.muf'}, () => word + '.db');
  }
  const g = d.groups[0], steps = d.streams.find(s => s.kind === g.kind).steps;
  const ks = [...Array(Math.min(g.count, 3)).keys()], list = a => a.map(p => p.map(c => [...c]));
  save('wave.json', {together: list(run('wave', 1, file, 0, ks, 0, steps, 800)),
    single: ks.flatMap(k => list(run('wave', 1, file, 0, [k], 0, steps, 800)))});
  save('rows.json', d.groups.map(q => run('rows', 1, file, q.i, 0, 10).map(c =>
    [...c].map(v => fit(q, v)))));
} else if (d) {
  save('parts.json', run('parts', 1, file, d.list.map(e => e.i)));
  d.list.forEach(e => {
    const b = run('bytes', 1, file, e.i);
    if (b) save(`part_${e.i}.bin`, b);
  });
}
