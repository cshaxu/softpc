import assert from 'node:assert/strict';
import { readFileSync, readdirSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { resolve } from 'node:path';

const directory = resolve(process.argv[2]);

const chain4Masks = new Map([
    ['ByteRead', [1379, 1383]],
    ['WordRead', [1378, 1382]]
]);

function verify(source) {
    const body = source.slice(source.indexOf('LOCAL   IUH     crules  IFN5'));
    assert(!/\bsoftpc_gdp_|\bgdp_rule_access\b/.test(source), 'indirect GDP storage');
    assert(!body.includes('(IS32)(1407)'));
    // CHAIN4 mode 1 replicates both masks across the full GDP word.
    for (const rule of body.split(/(?=^\s*case\s+S_\d+_)/m)) {
        if (/\bcase\s+S_2100_RdMode1Chain2WordRead_id\s*:/.test(rule)) {
            const lanes = [1, 3, 0, 2, 0, 2, 1, 3];
            const masks = [...rule.matchAll(/\(IS32\)\((137[6-9]|138[0-3]|1407)\)/g)].map(m => Number(m[1]));
            assert.deepEqual(masks, lanes.flatMap(lane => [1376 + lane, 1380 + lane]));
            continue;
        }
        if (!/\bcase\s+S_\d+_\w*(?:ByteRead|WordRead)_id\s*:/.test(rule)) continue;
        const offsets = [...rule.matchAll(/\(IS32\)\((1378|1379|1382|1383|1407)\)/g)].map(m => Number(m[1]));
        const name = rule.match(/^\s*case\s+S_\d+_RdMode1Chain4(\w+)_id\s*:/m)?.[1];
        assert.deepEqual(offsets, chain4Masks.get(name) ?? [], 'high-lane GDP offset');
    }
    const frame = body.match(/^IUH LocalStorage\[(\d+)\];/m);
    assert(frame, 'missing invocation-owned frame');
    const capacity = Number(frame[1]);
    assert(capacity > 0 && capacity <= 12, 'unbounded frame');
    assert(!/\bstatic\s+IUH\s+LocalStorage\b/.test(body), 'shared frame');
    assert(!/\bLocalIUH\s*=\s*\(IUH\s*\*\)\s*(?:malloc|calloc)\b/.test(body), 'heap allocation');
    assert(!/\bfree\s*\(\s*LocalIUH\s*\)/.test(body), 'heap release');
    const sections = body.split(/\bENTER_SECTION\b/).slice(1);
    const entries = sections.length;
    assert.equal((body.match(/\bLocalIUH\s*=\s*LocalStorage\s*;/g) || []).length, entries, 'binding count');
    let required = 0;
    for (const section of sections) {
        const bind = section.match(/\bif\s*\(\s*(\d+)\s*>\s*0\s*\)\s*LocalIUH\s*=\s*LocalStorage\s*;/);
        assert(bind, 'entry binding missing');
        const slots = Number(bind[1]) / 4;
        assert(Number.isInteger(slots) && slots > 0 && slots <= capacity, 'invalid XP entry size');
        required = Math.max(required, slots);
        for (const [, index] of section.matchAll(/\bLocalIUH\s*\+\s*(\d+)/g))
            assert(Number(index) < slots, 'local index exceeds entry');
    }
    assert.equal(capacity, required, 'frame size differs from largest entry');
    assert.equal((body.match(/\bCopyLocalIUH\s*=\s*LocalIUH\b/g) || []).length, entries, 'save missing');
    assert.equal((body.match(/\bLocalIUH\s*=\s*CopyLocalIUH\b/g) || []).length, entries, 'restore missing');
    assert(!/\bmemset\s*\(\s*LocalStorage\b/.test(body), 'unexpected frame clear');
    return { capacity, entries };
}

const ledger = new URL('../../docs/etc/evidence/softpc/m9-t101-s15-units.tsv', import.meta.url);
const rows = readFileSync(ledger, 'utf8').trimEnd().split('\n').slice(1).map(row => row.split('\t'));
assert.equal(rows.length, 34);
assert.deepEqual(readdirSync(directory).filter(name => name.endsWith('.c')).sort(), rows.map(row => row[0]));
let entries = 0, markers = 0;
for (const [file, , expected] of rows) {
    const bytes = readFileSync(resolve(directory, file));
    assert(!bytes.includes(13), file + ' must use LF');
    assert.equal(createHash('sha256').update(bytes).digest('hex'), expected, file);
    const source = bytes.toString();
    if (/^sevid0(1[6-9]|20)[.]c$/.test(file))
        markers += (source.match(/r1 [+] (1356|1360)[)]/g) || []).length;
    const count = verify(source);
    const local = /^sevid01[78]\.c$/.test(file);
    assert.equal(/^SAVED IUH\s+\*LocalIUH\b/m.test(source), !local, file);
    entries += count.entries;
    assert.throws(() => verify(source.replace('switch ( id )', '(IS32)(1407); switch ( id )')));
    if (file === 'sevid000.c')
        assert.throws(() => verify(source.replace('(IS32)(1379)', '(IS32)(1378)')));
    // Negative controls mutate only memory, never repository files.
    assert.throws(() => verify(source.replace(/IUH LocalStorage\[\d+\]/, `IUH LocalStorage[${count.capacity - 1}]`)));
    assert.throws(() => verify(source.replace('IUH LocalStorage[', 'static IUH LocalStorage[')));
    assert.throws(() => verify(source.replace('LocalIUH=CopyLocalIUH', 'LocalIUH=0')));
    if (file === 'sevid000.c') {
        verify(source + '\nmyfree(LocalIUH); memset(LocalStorage2,0,1); ENTER_SECTION_END;');
        for (const wrong of ['LocalIUH=CopyLocalIUH2', 'myLocalIUH=CopyLocalIUH'])
            assert.throws(() => verify(source.replace('LocalIUH=CopyLocalIUH', wrong)), /restore missing/);
        assert.throws(() => verify(source.replace('LocalIUH+0', 'LocalIUH+3')), /exceeds entry/);
    }
}
assert.equal(markers, 6, 'CHAIN2 scalar markers');
assert.equal(entries, 1062);
console.log('C-VID local storage: 34 bounded frames, 1062 direct entries, negative controls passed');
