import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { plan, reconcile, request, selection, layers } from '../coverage.mjs';

assert.throws(() => request('test', 'publish', []));
assert.throws(() => request('delivery', 'medium', []));
assert.throws(() => request('delivery', 'test', ['run-1-2', 'build']));
assert.deepEqual(request('delivery', 'test', ['run-1-2', 'medium', 'audio']),
    { previous: 'run-1-2', scope: 'medium', names: ['audio'] });
assert.throws(() => request('test', 'commit', []));
assert.throws(() => request('delivery', 'publish', []));
const tests = ['unit', 'unit', 'checks', 'integration', 'integration'].map((kind, i) => ({
    name: ['a_spc386', 'a_spc486', 'gate', 'desktop', 'native_audio'][i],
    command: ['test'],
    properties: [{ name: 'LABELS', value: [kind, 'app-softpc', i === 3 ? 'desktop' : i === 4 ? 'native_audio' : 'x86'] }]
}));
const select = (scope, ...names) => Object.values(plan(tests, scope, names)).flat();
const small = ['gate', 'a_spc386', 'a_spc486'];
assert.deepEqual(select('small'), small);
assert.deepEqual(select('unit'), small);
assert.deepEqual(select('medium', 'desktop'), [...small, 'desktop']);
assert.deepEqual(select('full'), [...small, 'desktop', 'native_audio']);
assert.deepEqual(select('integration'), ['gate', 'desktop', 'native_audio']);
assert.throws(() => select('medium', 'gate'));
assert.throws(() => plan(tests.slice(0, -1), 'full', []));
const units = layers.map(owner => ({ ...tests[0], name: owner,
    properties: [{ name: 'LABELS', value: ['unit', owner] }] }));
const inner = { ...units[0], name: 'inner', properties: [{ name: 'LABELS', value: ['lib', 'integration'] }] };
for (const [index, owner] of layers.entries()) {
    const { owners } = selection(['--from', owner]);
    const groups = plan([...tests, ...units, inner], 'full', [], owners);
    assert.deepEqual(groups.unit, [...small.slice(1), ...layers.slice(index)]);
    assert.deepEqual(groups.checks, ['gate']);
    assert.equal(groups.integration.includes('inner'), index === 0);
}
assert.throws(() => selection(['--from', 'unknown']));
assert.throws(() => plan([...tests, inner], 'medium', ['inner'], ['app-softpc']));
assert.throws(() => plan([...tests, { name: 'unknown', properties: [{ name: 'LABELS', value: ['unit'] }] }], 'full', []));
const result = '<testsuite><testcase name="gate" status="run"/></testsuite>';
reconcile(['gate'], result);
assert.throws(() => reconcile(small, result));
assert.throws(() => reconcile(['gate'], result.replace('run', 'notrun')));
assert.throws(() => reconcile(['gate'], result.replace('/>', '><failure/></testcase>')));

const [cmake, candidate, object, stamp] = process.argv.slice(2);
const publish = fileURLToPath(new URL('../Publish.cmake', import.meta.url));
const dest = resolve('fixture');
mkdirSync(dest, { recursive: true });
const old = resolve(dest, 'softpc32.exe');
const deploy = path => execFileSync(cmake, ['-DDEST=' + dest, '-DWORK=' + resolve('work'),
    '-DCANDIDATE32=' + path, '-P', publish], { stdio: 'pipe' });
writeFileSync(old, 'previous');
assert.throws(() => deploy(old), /Expected a PE i386 candidate/);
assert.equal(readFileSync(old, 'utf8'), 'previous');
deploy(candidate);
assert.deepEqual(readFileSync(old), readFileSync(candidate));

// Bind the delivery proof to the actual object and its terminated PE string.
const checker = fileURLToPath(new URL('build_timestamp.cmake', import.meta.url));
const proof = resolve('timestamp');
const check = () => execFileSync(cmake, ['-DOBJECT=' + object, '-DSTAMP=' + stamp,
    '-DEXE=' + old, '-DPROOF=' + proof, '-P', checker], { stdio: 'pipe' });
check();
const literal = readFileSync(proof, 'utf8') + '\0';
const copy = readFileSync(old, 'latin1');
assert(copy.includes(literal));
writeFileSync(old, copy.replaceAll(literal, literal.slice(0, -1) + 'X'), 'latin1');
assert.throws(check, /Published EXE does not contain this build timestamp/);
