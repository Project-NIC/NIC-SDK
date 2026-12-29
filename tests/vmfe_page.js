/* VMFE's page in Chromium, by its keys: node vmfe_page.js PAGE DIR, where DIR holds the files of
 * test_vmfe.py with what the engine made of them. The folders lie in the browser's own file
 * system. */
const fs = require('fs'), http = require('http'), path = require('path');
let chromium;
try {
  ({chromium} = require('playwright'));
} catch {
  console.log('  the page itself not tried: that takes Playwright with its Chromium');
  process.exit();
}
const [page, dir] = process.argv.slice(2), read = n => fs.readFileSync(path.join(dir, n));
const check = (c, what) => c || console.log('FAIL', what);

async function open(browser, url, options, tree, before) {
  const p = await (await browser.newContext(options)).newPage();
  p.errors = [];
  p.setDefaultTimeout(8000);
  p.on('pageerror', e => p.errors.push(e.message));
  p.on('request', r => r.url() === url || /^(blob|data):/.test(r.url()) || p.errors.push(r.url()));
  if (before) await p.addInitScript(before);
  await p.goto(url);
  await p.evaluate(async tree => {
    const top = await navigator.storage.getDirectory();
    const put = async (h, t) => {
      for (const [n, v] of Object.entries(t)) {
        if (typeof v !== 'string') await put(await h.getDirectoryHandle(n, {create: true}), v);
        else {
          const w = await (await h.getFileHandle(n, {create: true})).createWritable();
          await w.write(Uint8Array.from(atob(v), c => c.charCodeAt(0)));
          await w.close();
        }
      }
    };
    await put(top, tree);
    window.showDirectoryPicker = () => top.getDirectoryHandle('disk');
  }, {disk: tree});
  p.idle = () => p.waitForFunction(() => !busy);
  p.press = async (...keys) => {
    for (const k of keys) {
      await p.keyboard.press(k);
      await p.idle();
    }
  };
  /* a key that opens a window: what the window says */
  p.ask = async key => {
    await p.keyboard.press(key);
    await p.waitForSelector('#box[open]');
    return p.locator('#box').innerText();
  };
  p.to = async name => {
    const at = await p.evaluate(n => here(P[act]).list.findIndex(e => e.name === n), name);
    check(at >= 0, name + ' is in the panel');
    await p.press('Home', ...Array(at).fill('ArrowDown'));
  };
  p.file = async name => Buffer.from(await p.evaluate(async name => {
    let h = await navigator.storage.getDirectory();
    const a = name.split('/'), n = a.pop();
    for (const d of ['disk', ...a]) h = await h.getDirectoryHandle(d);
    const b = new Uint8Array(await (await (await h.getFileHandle(n)).getFile()).arrayBuffer());
    let s = '';
    for (let i = 0; i < b.length; i += 32768) s += String.fromCharCode(...b.subarray(i, i + 32768));
    return btoa(s);
  }, name).catch(() => ''), 'base64');
  /* the row the cursor stands on, waited for: the rows and the sizes come after the key */
  p.stands = (row, what) => p.waitForFunction(row => {
    const e = document.querySelector('.on .r.s');
    return e && e.innerText.replace(/\s+/g, ' ') === row;
  }, row, {timeout: 3000}).catch(() => check(false, `${what}: not on “${row}”`));
  return p;
}
const tree = () => ({
  card: {'plain.muf': read('plain.muf').toString('base64'),
    'plain.mlf': read('plain.mlf').toString('base64'), 'a.txt': btoa('one\n'),
    'types.muf': read('types.muf').toString('base64'), in: {'b.txt': btoa('two\n')}},
  copy: {},
});
const wide = {viewport: {width: 1000, height: 480}, locale: 'en-US'};

/* the panels, the copies, the exports, the values and the graph, all by keys */
async function keys(browser, url) {
  const p = await open(browser, url, wide, tree()), made = n => read('plain.muf.out/' + n);
  await p.press('Enter');
  await p.to('copy');
  await p.press('Enter', 'Tab');
  await p.to('card');
  await p.press('Enter');
  await p.to('plain.muf');
  await p.ask('F5');
  await p.press('Enter');
  check((await p.file('copy/plain.muf')).equals(read('plain.muf')), 'F5: the copy the same bytes');
  check(/No damage found/.test(await p.ask('F2')), 'F2: no damage');
  await p.press('Enter');
  check(/1000 Hz, ACC ACC_HG GYR MAG PRESS/.test(await p.ask('F1')), 'F1: the streams');
  await p.press('Enter', 'Enter');
  await p.ask('F6');
  await p.press('Enter');
  for (const k of ['05', '06', '10', '11', '13']) {
    check((await p.file(`copy/plain_stream_${k}.csv`)).equals(made(`physical_${k}.csv`)),
      `F6: stream ${k} as the engine writes it`);
  }
  await p.locator('#bar button').nth(1).click();
  await p.locator('#drop button', {hasText: 'Export to SQL'}).click();
  await p.waitForSelector('#box[open]');
  await p.press('Enter');
  check((await p.file('copy/plain.db')).length === made('physical.db').length, 'the SQLite file');
  await p.to('TEMP');
  await p.ask('F5');
  await p.press('Enter');
  const own = String(await p.file('copy/plain_TEMP.csv')).split('\r\n');
  check(own.length === 502 && own[501] === '' && own[1] === '0.0,20.00', 'F5 on a value: its own CSV');
  await p.press('F4', 'End');
  await p.stands('59.9 s 14.01', 'F4, the last value');
  /* the graph: the line on both sides of the pause, none in it */
  await p.keyboard.press('F3');
  await p.waitForSelector('canvas');
  await p.waitForTimeout(400);
  const lit = await p.evaluate(() => {
    const c = document.querySelector('canvas'), x = c.getContext('2d');
    const {data} = x.getImageData(0, 0, c.width, c.height), parts = [0, 0, 0];
    for (let i = 0; i < data.length; i += 4) {
      const at = i / 4 % c.width / c.width;
      if (data[i] > 200 && data[i + 2] < 160) parts[at < .36 ? 0 : at < .5 ? 1 : 2]++;
    }
    return parts;
  });
  check(lit[0] > 200 && lit[1] === 0 && lit[2] > 300, 'F3: the graph with its pause ' + lit);
  await p.keyboard.press('Home');
  await p.keyboard.press('ArrowLeft');
  await p.keyboard.press('Escape');
  await p.idle();
  await p.stands('59.8 s 14.02', 'the values, at the step pointed at');
  /* out again; a value of five parts, three of them drawn and then the other two */
  await p.press('Home', 'Enter', 'Home', 'Enter');
  await p.stands('plain.muf 1 825 280', 'back out of the file');
  await p.to('types.muf');
  await p.press('Enter');
  await p.to('FIVE');
  await p.keyboard.press('F3');
  await p.waitForSelector('canvas');
  const drawn = async () => (await p.locator('#read').innerText()).match(/FIVE_\d/g).join(' ');
  const three = await drawn();
  await p.locator('#view header button', {hasText: '↓'}).click();
  check(three + ' ' + await drawn() === 'FIVE_0 FIVE_1 FIVE_2 FIVE_3 FIVE_4', 'F3: the five parts');
  await p.keyboard.press('Escape');
  await p.press('Backspace');
  /* the work with files */
  await p.to('plain.mlf');
  await p.press('Enter');
  check(await p.evaluate(() => here(P[act]).list.length) ===
    1 + JSON.parse(read('plain.mlf.out/parts.json')).length, 'the MLF file\'s parts');
  await p.press('ArrowDown');
  await p.ask('F5');
  await p.press('Enter', 'Backspace');
  check((await p.file('copy/plain_000000.bin')).equals(read('plain.mlf.out/part_0.bin')), 'a part');
  await p.ask('F7');
  await p.keyboard.type('new');
  await p.press('Enter');
  await p.stands('new folder', 'F7');
  await p.to('a.txt');
  await p.ask('F6');
  await p.keyboard.type('A');
  await p.press('Enter');
  await p.stands('A.txt 4', 'F6, renamed');
  check(String(await p.file('card/A.txt')) === 'one\n' && !(await p.file('card/a.txt')).length,
    'F6: renamed, the letter\'s size only');
  await p.ask('F6');
  await p.press('Enter');
  check(String(await p.file('copy/A.txt')) === 'one\n' && !(await p.file('card/A.txt')).length,
    'F6: moved');
  await p.to('in');
  await p.ask('F6');
  await p.press('Enter');
  check(String(await p.file('copy/in/b.txt')) === 'two\n' && !(await p.file('card/in/b.txt')).length,
    'F6: a folder moved');
  await p.to('new');
  await p.ask('F8');
  await p.press('Enter');
  check(!await p.evaluate(() => here(P[act]).list.some(e => e.name === 'new')), 'F8: deleted');
  check(!p.errors.length, 'no error and nothing asked of the net: ' + p.errors);
}

/* Russian: no word left in Latin letters but names and numbers */
async function translated(browser, url) {
  const p = await open(browser, url, {...wide, locale: 'ru-RU'}, tree());
  const same = /F\d|Tab|OK|SQL|CSV|MUF|English|Čeština|Français|Español/g;
  const left = s => s.replace(same, '').match(/[A-Za-zÀ-ž]{2,}/g);
  const words = async what => {
    const all = await p.locator('#bar, #drop:not([hidden]), #keys, .head').allInnerTexts();
    const got = left(all.join(' '));
    check(!got, what + ' in Russian: ' + got);
  };
  await words('the start');
  await p.press('Enter');
  for (let i = 0; i < 5; i++) {
    await p.keyboard.press(i ? 'ArrowRight' : 'F9');
    await words('menu ' + i);
  }
  await p.press('Escape');
  await p.to('card');
  await p.press('Enter');
  await p.to('plain.muf');
  const said = (await p.ask('F2')).replace('plain.muf', '');
  check(!left(said), 'F2 in Russian: ' + left(said));
  await p.press('Enter', 'Enter', 'ArrowDown');
  await words('a record');
  check(!p.errors.length, 'no error: ' + p.errors);
}

/* a phone 360 px wide: the menus and the keys whole in every language; without a worker too */
async function phone(browser, url, locale) {
  const options = {viewport: {width: 360, height: 640}, isMobile: true, hasTouch: true, locale};
  const p = await open(browser, url, options, tree(),
    locale === 'fr-FR' ? () => delete window.Worker : undefined);
  const row = n => p.locator('.on .r').nth(n);
  await p.locator('.on .start button').first().tap();
  await p.idle();
  await row(0).tap();
  await p.idle();
  await row(3).tap();
  await row(3).tap();
  await p.idle();
  check(await p.locator('.on .r').count() > 10, locale + ': a record opened by two taps');
  const cut = await p.evaluate(() => [...document.querySelectorAll('#bar button, #keys b')]
    .filter(e => e.scrollWidth > e.clientWidth || e.getBoundingClientRect().right > innerWidth)
    .map(e => e.textContent));
  check(!cut.length && await p.evaluate(() => document.documentElement.scrollWidth === innerWidth),
    locale + ': cut on a phone: ' + cut);
  check(!p.errors.length, locale + ': no error: ' + p.errors);
}

(async () => {
  const served = http.createServer((_, r) => {
    r.setHeader('content-type', 'text/html; charset=utf-8');
    r.end(fs.readFileSync(page));
  }).listen(0, '127.0.0.1');
  await new Promise(done => served.on('listening', done));
  const url = `http://127.0.0.1:${served.address().port}/`, browser = await chromium.launch();
  const all = [['the keys', keys(browser, url)], ['Russian', translated(browser, url)],
    ...['en-US', 'cs-CZ', 'fr-FR', 'es-ES', 'ru-RU'].map(l => [l, phone(browser, url, l)])];
  for (const [what, done] of all) {
    await done.catch(e => console.log('FAIL', what + ':', e.message.split('\n')[0]));
  }
  await browser.close();
  served.close();
  console.log('  the page in Chromium: its keys, its words, a phone 360 px wide');
})();
