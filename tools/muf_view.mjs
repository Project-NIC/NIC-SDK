// NIC-SDK — muf_view.wasm run by Node, the page's calls made as a page makes them: the file's
// blocks handed over on the module's request. `node muf_view.mjs WASM FILE` lists the groups;
// `node muf_view.mjs WASM FILE OUT g k from to cols` draws a window, as tests/view_host.c does.
import fs from "node:fs";

const [wasm, file, out, ...arg] = process.argv.slice(2);
const data = fs.readFileSync(file);
let memory;
const read = (index, at) => {
  const from = index * 512;
  if (from + 512 > data.length) return 1;
  new Uint8Array(memory.buffer, at, 512).set(data.subarray(from, from + 512));
  return 0;
};
const { instance } = await WebAssembly.instantiate(fs.readFileSync(wasm), { env: { view_read: read } });
const x = instance.exports;
memory = x.memory;
const text = (p) => {
  const b = new Uint8Array(memory.buffer, p);
  return new TextDecoder().decode(b.subarray(0, b.indexOf(0)));
};
const n = x.view_open(data.length / 512);
if (n < 0) process.exit(1);
if (!out) {
  const lines = [`heads ${x.view_heads()} start ${x.view_start_s().toFixed(6)}`];
  for (let g = 0; g < n; g++) {
    const kind = x.view_kind(g).toString(16).padStart(2, "0");
    lines.push(`${g} ${text(x.view_name(g))} ${text(x.view_unit(g))} ${x.view_count(g)} 0x${kind} ` +
               `${x.view_rate_hz(g).toFixed(3)} ${x.view_steps(g) >>> 0}`);
  }
  console.log(lines.join("\n"));
} else {
  const [g, k, from, to, cols] = arg.map(Number);
  const drawn = x.view_envelope(g, k, from, to, cols);
  if (drawn < 0) process.exit(1);
  const lo = new Uint8Array(memory.buffer, x.view_lo(), 4 * cols);
  const hi = new Uint8Array(memory.buffer, x.view_hi(), 4 * cols);
  fs.writeFileSync(out, Buffer.concat([lo, hi]));
  console.log(`drawn ${drawn} read ${x.view_blocks_read()}`);
}
