import assert from 'node:assert/strict';
import { readFileSync, readdirSync } from 'node:fs';
import { resolve } from 'node:path';

const directory = resolve(process.argv[2]);

const chain4Masks = new Map([
    ['ByteRead', [1379, 1383]],
    ['WordRead', [1378, 1382]],
    ['StringReadFwd', [1379, 1383, 1379, 1383]],
    ['StringReadBwd', [1379, 1383, 1379, 1383]]
]);

function verify(source) {
    const body = source.slice(source.indexOf('LOCAL   IUH     crules  IFN5'));
    assert(!/softpc_gdp_|gdp_rule_access/.test(source), 'indirect GDP storage');
    // CHAIN4 mode 1 replicates both masks across the full GDP word.
    for (const rule of body.split(/(?=^\s*case\s+S_\d+_)/m)) {
        if (/case\s+S_2100_RdMode1Chain2WordRead_id/.test(rule)) {
            const lanes = [1, 3, 0, 2, 0, 2, 1, 3];
            const masks = [...rule.matchAll(/\(IS32\)\((137[6-9]|138[0-3]|1407)\)/g)].map(m => Number(m[1]));
            assert.deepEqual(masks, lanes.flatMap(lane => [1376 + lane, 1380 + lane]));
            continue;
        }
        const offsets = [...rule.matchAll(/\(IS32\)\((1378|1379|1382|1383|1407)\)/g)].map(m => Number(m[1]));
        const name = rule.match(/^\s*case\s+S_\d+_RdMode1Chain4(\w+)_id/m)?.[1];
        assert.deepEqual(offsets, chain4Masks.get(name) ?? [], 'high-lane GDP offset');
    }
    const frame = body.match(/^IUH LocalStorage\[(\d+)\];/m);
    assert(frame, 'missing invocation-owned frame');
    const capacity = Number(frame[1]);
    assert(capacity > 0 && capacity <= 12, 'unbounded frame');
    assert(!/static\s+IUH\s+LocalStorage/.test(body), 'shared frame');
    assert(!/LocalIUH\s*=\s*\(IUH\s*\*\)\s*(?:malloc|calloc)/.test(body), 'heap allocation');
    assert(!/free\s*\(\s*LocalIUH\s*\)/.test(body), 'heap release');
    const sections = body.split('ENTER_SECTION').slice(1);
    const entries = sections.length;
    assert.equal((body.match(/LocalIUH\s*=\s*LocalStorage\s*;/g) || []).length, entries, 'binding count');
    let required = 0;
    for (const section of sections) {
        const bind = section.match(/if\(\s*(\d+)\s*>\s*0\s*\)\s*LocalIUH\s*=\s*LocalStorage\s*;/);
        assert(bind, 'entry binding missing');
        const slots = Number(bind[1]) / 4;
        assert(Number.isInteger(slots) && slots > 0 && slots <= capacity, 'invalid XP entry size');
        required = Math.max(required, slots);
        for (const [, index] of section.matchAll(/LocalIUH\s*\+\s*(\d+)/g))
            assert(Number(index) < slots, 'local index exceeds entry');
    }
    assert.equal(capacity, required, 'frame size differs from largest entry');
    assert.equal((body.match(/CopyLocalIUH\s*=\s*LocalIUH/g) || []).length, entries, 'save missing');
    assert.equal((body.match(/LocalIUH\s*=\s*CopyLocalIUH/g) || []).length, entries, 'restore missing');
    assert(!/memset\(LocalStorage/.test(body), 'unexpected frame clear');
    return { capacity, entries };
}

const files = readdirSync(directory).filter(name => /^(?:sevid\d{3}|sinit01[123])\.c$/.test(name)).sort();
assert.equal(files.length, 34);
let entries = 0;
for (const file of files) {
    const source = readFileSync(resolve(directory, file), 'utf8');
    const count = verify(source);
    const local = /^sevid01[78]\.c$/.test(file);
    assert.equal(/^SAVED IUH\s+\*LocalIUH/m.test(source), !local, file);
    entries += count.entries;
    assert.throws(() => verify(source.replace('switch ( id )', '(IS32)(1407); switch ( id )')));
    if (source.includes('(IS32)(1379)'))
        assert.throws(() => verify(source.replace('(IS32)(1379)', '(IS32)(1378)')));
    // Negative controls mutate only memory, never repository files.
    assert.throws(() => verify(source.replace(/IUH LocalStorage\[\d+\]/, `IUH LocalStorage[${count.capacity - 1}]`)));
    assert.throws(() => verify(source.replace('IUH LocalStorage[', 'static IUH LocalStorage[')));
    assert.throws(() => verify(source.replace('LocalIUH=CopyLocalIUH', 'LocalIUH=0')));
    if (file === 'sevid000.c') {
        assert.throws(() => verify(source.replace('LocalIUH+0', 'LocalIUH+3')), /exceeds entry/);
        // The first byte or word must define the entire accumulator before a DWORD read.
        for (const [rule, slot] of [[2089,2], [2093,1], [2097,2], [2101,2], [2105,1], [2109,3], [2117,1]]) {
            const code = source.split('case\tS_' + rule + '_')[1].split('J_LEAVE_SECTION')[0];
            const first = code.split('\n').find(line => line.includes('(LocalIUH+' + slot + ')'));
            assert.match(first, /^\s*\*\(\(IU32\s*\*\)\(LocalIUH\+\d+\)\s*\+\s*REGLONG\)\s*=/);
        }
    }
}
assert.equal(entries, 1062);
console.log('C-VID local storage: 34 bounded frames, 1062 direct entries, seven full-width accumulators; negative controls passed');
