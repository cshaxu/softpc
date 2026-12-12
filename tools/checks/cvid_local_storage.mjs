import assert from 'node:assert/strict';
import { readFileSync, readdirSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '../..');
const directory = resolve(root, 'src/app-softpc/softpc.new/base/cvidc');

function verify(source) {
    const body = source.slice(source.indexOf('LOCAL   IUH     crules  IFN5'));
    assert(!/softpc_gdp_|gdp_rule_access/.test(source), 'indirect GDP storage');
    assert(!/\(IS32\)\((1378|1379|1382|1383|1407)\)/.test(body), 'high-lane GDP offset');
    const frame = body.match(/^IUH LocalStorage\[(\d+)\];/m);
    assert(frame, 'missing invocation-owned frame');
    const capacity = Number(frame[1]);
    assert(capacity > 0 && capacity <= 12, 'unbounded frame');
    assert(!/static\s+IUH\s+LocalStorage/.test(body), 'shared frame');
    assert(/SAVED\s+IUH\s*\*LocalIUH/.test(body), 'continuation pointer changed');
    assert(!/LocalIUH\s*=\s*\(IUH\s*\*\)\s*(?:malloc|calloc)/.test(body), 'heap allocation');
    assert(!/free\s*\(\s*LocalIUH\s*\)/.test(body), 'heap release');
    const entries = (body.match(/ENTER_SECTION/g) || []).length;
    const binds = (body.match(/LocalIUH\s*=\s*LocalStorage\s*;/g) || []).length;
    const zeroes = [...body.matchAll(/LocalIUH\s*=\s*\(IUH\s*\*\)memset\(LocalStorage,\s*0,\s*(\d+)u\s*\*\s*sizeof\(IUH\)\)/g)];
    assert.equal(binds + zeroes.length, entries, 'entry binding or zeroing missing');
    assert.equal((body.match(/CopyLocalIUH\s*=\s*LocalIUH/g) || []).length, entries, 'save missing');
    assert.equal((body.match(/LocalIUH\s*=\s*CopyLocalIUH/g) || []).length, entries, 'restore missing');
    for (const [, count] of zeroes) assert(Number(count) <= capacity, 'zeroing exceeds frame');
    for (const [, index] of body.matchAll(/LocalIUH\s*\+\s*(\d+)/g))
        assert(Number(index) < capacity, 'local index exceeds frame');
    return { capacity, entries, zeroes: zeroes.length };
}

const files = readdirSync(directory).filter(name => /^(?:sevid\d{3}|sinit01[123])\.c$/.test(name)).sort();
assert.equal(files.length, 34);
let entries = 0, zeroes = 0;
for (const file of files) {
    const source = readFileSync(resolve(directory, file), 'utf8');
    const count = verify(source);
    entries += count.entries;
    zeroes += count.zeroes;
    assert.throws(() => verify(source.replace('switch ( id )', '(IS32)(1407); switch ( id )')));
    // Negative controls mutate only memory, never repository files.
    assert.throws(() => verify(source.replace(/IUH LocalStorage\[\d+\]/, `IUH LocalStorage[${count.capacity - 1}]`)));
    assert.throws(() => verify(source.replace('IUH LocalStorage[', 'static IUH LocalStorage[')));
    assert.throws(() => verify(source.replace('LocalIUH=CopyLocalIUH', 'LocalIUH=0')));
    if (count.zeroes) assert.throws(() => verify(source.replace('memset(LocalStorage, 0,', 'memset(LocalStorage, 1,')));
}
assert.equal(entries, 1062);
console.log(`C-VID local storage: 34 bounded frames, 1062 entries, ${zeroes} zeroing sites; negative controls passed`);
