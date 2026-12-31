import { queue, runSuites, verifyStarts } from '../test_queue.mjs';
import { buildTimestamp } from './build_timestamp.mjs';
import { publishTests, loadTests } from '../test_package.mjs';
import { createHash } from 'node:crypto';
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, statSync, unlinkSync, writeFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { mediaInputs, staged } from '../handoff.mjs';
import { baseOwner, plan, reconcile, request, selection, layers } from '../coverage.mjs';

const layoutTest = 'lib.types-layout-selftest';
assert.equal(baseOwner(true, [layoutTest]), 'configure');
assert.equal(baseOwner(true, []), 'configure');
assert.equal(baseOwner(false, [layoutTest]), layoutTest);
assert.equal(baseOwner(false, [layoutTest + '-extra']), 'checks/standalone_source_boundary');

assert.throws(() => request('test', 'publish', []));
assert.throws(() => request('delivery', 'medium', []));
assert.throws(() => request('delivery', 'test', ['run-1-2', 'build']));
assert.throws(() => request('delivery', 'medium', ['audio']), /Invalid scope/);
assert.throws(() => request('delivery', 'test', ['run-1-2', 'medium', 'audio']), /Invalid scope/);
assert.throws(() => request('delivery', 'small', ['audio']), /Unexpected suite/);
assert.deepEqual(request('delivery', 'test', ['run-1-2', 'full']),
    { previous: 'run-1-2', scope: 'full', names: [] });
assert.throws(() => request('test', 'commit', []));
assert.throws(() => request('delivery', 'publish', []));
const tests = ['unit', 'unit', 'checks', 'integration', 'integration'].map((kind, i) => ({
    name: ['a_spc386', 'a_spc486', 'gate', 'desktop', 'native_audio'][i],
    command: ['test'],
    properties: [{ name: 'LABELS', value: [kind, 'dll-softpc', i === 3 ? 'desktop' : i === 4 ? 'native_audio' : 'x86'] }]
}));
const select = (scope, ...names) => Object.values(plan(tests, scope, names)).flat();
const small = ['gate', 'a_spc386', 'a_spc486'];
assert.deepEqual(select('small'), small);
assert.deepEqual(select('unit'), small);
assert.throws(() => select('medium', 'desktop'), /Invalid test plan/);
assert.deepEqual(select('publish'), select('full'));
assert.deepEqual(select('full'), [...small, 'desktop', 'native_audio']);
assert.deepEqual(select('integration'), ['desktop', 'native_audio']);
assert.throws(() => select('medium', 'gate'));
assert.throws(() => plan(tests.slice(0, -1), 'full', []));
assert.deepEqual(layers, ['lib', 'kvm', 'emulator', 'x86-debug', 'ibmpc-product', 'exe-nxvm', 'dll-softpc']);
assert.throws(() => selection(['--from', 'app-utils']));
const units = layers.map(owner => ({ ...tests[0], name: owner,
    properties: [{ name: 'LABELS', value: ['unit', owner] }] }));
const inner = { ...units[0], name: 'inner', properties: [{ name: 'LABELS', value: ['lib', 'integration'] }] };
for (const [index, owner] of layers.entries()) {
    const { owners } = selection(['--from', owner]);
    const groups = plan([...tests, ...units], 'full', [], owners);
    assert.deepEqual(groups.unit, [...small.slice(1), ...layers.slice(index).filter(k => k !== 'exe-nxvm' || !['x86-debug', 'ibmpc-product'].includes(owner))]);
    assert.deepEqual(groups.checks, ['gate']);
    assert.deepEqual(groups.integration, ['desktop', 'native_audio']);
}
const loader = { ...inner, name: 'integration/exe-nxvm/loader',
    properties: [{ name: 'LABELS', value: ['exe-nxvm', 'integration'] }] };
assert(plan([...tests, loader], 'full', [], ['dll-softpc']).integration.includes(loader.name));
assert.throws(() => plan([...tests, { ...loader, name: 'exe-nxvm.config' }], 'full', []), /Shared integration/);
assert.throws(() => selection(['--from', 'unknown']));
assert.throws(() => plan([...tests, inner], 'full', [], ['dll-softpc']), /Shared integration/);
for (const label of ['desktop', 'native_audio']) {
    const native = { ...tests[0], name: 'misplaced', properties: [{ name: 'LABELS', value: ['unit', 'dll-softpc', label] }] };
    assert.throws(() => plan([...tests, native], 'small', []), /Native resource outside integration/);
}
assert.throws(() => plan([...tests, { name: 'unknown', properties: [{ name: 'LABELS', value: ['unit'] }] }], 'full', []));
const result = '<testsuite><testcase name="gate" status="run"/></testsuite>';
reconcile(['gate'], result);
assert.throws(() => reconcile(small, result));
assert.throws(() => reconcile(['gate'], result.replace('run', 'notrun')));
assert.throws(() => reconcile(['gate'], result.replace('/>', '><failure/></testcase>')));

// Explicit levels are sets. CLI order cannot move an integration before a unit.
const levelPlan = (...args) => {
    const { scope, names } = request('test', args[0], args.slice(1));
    return plan([...tests, ...units], scope, names);
};
assert.throws(() => plan(tests, 'levels', ['L0']), /Missing L0/);
assert.throws(() => levelPlan('L0', 'l0'));
assert.throws(() => levelPlan('L3'));
for (const retired of ['L0-0', 'L0-1']) assert.throws(() => levelPlan(retired));
assert.deepEqual(plan(units.slice(0, -1), 'levels', ['L0']), levelPlan('L0'));
assert.deepEqual(levelPlan('L0'), { checks: [], unit: layers.slice(0, -1), integration: [] });
assert.deepEqual(levelPlan('L1'), { checks: ['gate'], unit: [...small.slice(1), 'dll-softpc'], integration: [] });
assert.deepEqual(levelPlan('L0', 'L1'), plan([...tests, ...units], 'small', []));
assert.deepEqual(levelPlan('L2'), { checks: [], unit: [], integration: ['desktop', 'native_audio'] });
assert.deepEqual(levelPlan('L2', 'L1', 'L0'), plan([...tests, ...units], 'full', []));
const appTests = tests.filter(t => t.name !== 'gate');
const jobs = queue([...appTests].reverse(), plan(tests, 'full', []));
assert.deepEqual(jobs.map(j => j.level), ['L1', 'L1', 'L2', 'L2']);
assert.throws(() => queue(units, levelPlan('L0')), /lib/);
const starts = jobs.map((j, i) => ' Start ' + (i + 1) + ': ' + j.name);
const local = [...jobs, { name: 'gate' }];
starts.splice(2, 0, ' Start 5: gate');
verifyStarts(local, starts.join('\n'));
assert.throws(() => verifyStarts(local, starts.slice(0, 2).concat(starts.slice(3)).join('\n')), /Incomplete/);
assert.throws(() => verifyStarts(local, starts.slice(1).join('\n')), /Incomplete/);
assert.throws(() => verifyStarts(local, starts.reverse().join('\n')), /Out-of-order/);
for (const test of [...tests, units[0]]) {
    const multi = { ...test, properties: [...test.properties, { name: 'PROCESSORS', value: 2 }] };
    assert.throws(() => plan([multi], 'full', []), /Expected one slot/);
}
const locked = structuredClone(appTests);
locked[0].properties.push({ name: 'RESOURCE_LOCK', value: ['interactive'] });
assert.throws(() => queue(locked, plan(tests, 'full', [])), /a_spc386/);

// A pending L0 must neither block App admission nor outlive a failed run.
const order = [];
await runSuites(async () => {
    order.push('L0');
    await new Promise(resolve => setImmediate(resolve));
    order.push('done');
}, async () => order.push('app'));
assert.deepEqual(order, ['L0', 'app', 'done']);
const fail = async () => { throw new Error('failed gate'); };
const ok = async () => {};
await assert.rejects(runSuites(async () => {
    await new Promise(resolve => setImmediate(resolve));
    order.push('joined');
}, fail), /failed gate/);
assert.equal(order.at(-1), 'joined');
await assert.rejects(runSuites(fail, ok), /failed gate/);
await assert.rejects(runSuites(ok, fail), /failed gate/);
await assert.rejects(runSuites(fail, fail), AggregateError);

const [cmake, candidate, object, stamp, backend] = process.argv.slice(2);

// A valid path list must describe all tested inputs, not just selected files.
const root = process.cwd();
const pkg = mkdtempSync(resolve('published-'));
try {
    process.chdir(pkg);
    mkdirSync('bin');
    writeFileSync('bin/test.exe', 'sample');
    const raw = { tests: [
        ...units.slice(0, -1),
        { ...tests[0], command: [resolve('bin/test.exe')] },
        { ...tests[1], command: ['cmake', '-DPROGRAM=' + resolve('bin/test.exe'), '-P', 'lifetime.cmake'] }
    ] };
    const publish = () => publishTests(resolve('bin'), raw, pkg, layers, 'stamp');
    const load = (inputs = 'stamp') => loadTests(resolve('bin'), pkg, layers, inputs, raw);
    const installed = publish();
    assert.equal(installed.tests.length, 2);
    assert.deepEqual(load(), installed);
    assert.equal(installed.tests[1].command[1], '-DPROGRAM=' + installed.tests[0].command[0]);
    assert.match(installed.tests[0].command[0], /assets\/test\/dll-softpc\/test\.exe$/);
    publish();
    const { count, copied } = JSON.parse(readFileSync('test-package.json'));
    assert.equal(count, 1);
    assert.equal(copied, 0);
    assert.throws(() => load('changed'), /inputs changed/);
    writeFileSync(installed.tests[0].command[0], 'altered');
    assert.throws(() => load(), /Stale test executable/);
    publish();
    assert.deepEqual(load(), installed);
    raw.tests.pop();
    assert.throws(() => load(), /inventory changed/);
} finally {
    process.chdir(root);
    rmSync(pkg, { recursive: true, force: true });
}
const repo = mkdtempSync(resolve('handoff-'));
const environment = process.env;
try {
    process.env = Object.fromEntries(Object.entries(environment).filter(([k]) => !k.startsWith('GIT_')));
    process.chdir(repo);
    const git = (...args) => execFileSync('git', args, { stdio: 'pipe' });
    git('init', '--quiet');
    mkdirSync('src');
    // Use the actual scope guard and a tiny disposable Ninja graph.
    const guard = fileURLToPath(new URL('layers.cmake', import.meta.url));
    const reuse = (first = 'dll-softpc') => execFileSync(cmake, ['-DROOT=' + repo, '-DNINJA=ninja', '-P', guard],
        { env: { ...process.env, RUN_DIR: repo, SOFTPC_FROM: first }, stdio: 'pipe' });
    const graph = ['exe-nxvm-config', 'exe-nxvm-storage', 'exe-nxvm-product'].map(t => 'build ' + t + ': phony').concat(layers.slice(0, -1).map(owner => 'build src/' + owner + '/all: phony')).join('\n');
    writeFileSync('build.ninja', graph + '\n');
    const paths = layers.map(owner => 'src/' + owner + '/local.c');
    // One interior boundary exercises both the allowed suffix and rejected prefix.
    const split = layers.indexOf('emulator');
    for (const owner of layers) mkdirSync('src/' + owner);
    for (const path of paths.slice(split)) writeFileSync(path, '');
    reuse(layers[split]);
    for (const path of paths.slice(0, split)) writeFileSync(path, '');
    assert.throws(() => reuse(layers[split]), error => {
        assert.match(error.message, /Changes outside selected layers/);
        const blocked = error.stderr.toString().match(/src\/[\w-]+\/local\.c/g);
        assert.deepEqual(blocked.sort(), paths.slice(0, split).sort());
        return true;
    });
    for (const path of paths.slice(0, -1)) unlinkSync(path);
    for (const dir of ['test/exe-nxvm', 'test/integration/exe-nxvm', 'test/integration/dll-softpc',
        'test/exe-nxvm-extra', 'cmake']) {
        mkdirSync(dir, { recursive: true });
        const path = dir + '/probe.cmake';
        writeFileSync(path, '');
        if (dir.startsWith('test/integration/')) reuse();
        else {
            assert.throws(reuse, /Changes outside selected layers/);
            if (dir === 'test/exe-nxvm') {
                reuse('exe-nxvm');
                assert.throws(() => reuse('x86-debug'), /Changes outside selected layers/);
            }
            else assert.throws(() => reuse('exe-nxvm'), /Changes outside selected layers/);
        }
        unlinkSync(path);
    }
    writeFileSync('CMakeLists.txt', '');
    assert.throws(reuse, /Changes outside selected layers/);
    unlinkSync('CMakeLists.txt');
    writeFileSync('build.ninja', 'rule probe\n  command = cmake -E false\nbuild missing: probe\n' +
        graph.replace(': phony', ': phony missing') + '\n');
    assert.throws(reuse, /Prepare inner products/);
    writeFileSync('src/a.c', 'first\n');
    git('add', '--', 'src/a.c');
    assert.throws(reuse, /Changes outside selected layers/);
    unlinkSync('src/dll-softpc/local.c');
    const media = ['assets/media/win31_en_installed.img'];
    for (const name of ['runtime_restart_boot_smoke', 'package_smoke'])
        assert.deepEqual(mediaInputs(['integration/dll-softpc/' + name]), media);
    assert.deepEqual(mediaInputs([]), []);
    assert.deepEqual(mediaInputs(['integration/dll-softpc/package_smoke_other']), []);
    mkdirSync('assets/binary', { recursive: true });
    mkdirSync('assets/media');
    const dll = 'assets/binary/softpc32.dll';
    const config = 'assets/binary/nxvm.ini';
    const files = ['assets/binary/nxvm32.exe', dll, config, ...media];
    writeFileSync('.gitattributes', '*.ini text eol=crlf\n');
    for (const path of files) writeFileSync(path, path.endsWith('.ini') ? 'option=1\r\n' : 'fixture\0');
    git('add', '--', '.gitattributes', ...files);
    const list = ['src/a.c', '.gitattributes', ...files];
    const fixture = createHash('sha256').update('fixture\0').digest('hex');
    const binary = { [files[0]]: fixture, [dll]: fixture, [media[0]]: fixture };
    const stage = () => staged(list, binary);
    // Exercise binary and canonicalized INI drift independently.
    for (const path of [dll, ...media, config]) {
        const previous = readFileSync(path);
        writeFileSync(path, 'changed');
        assert.throws(stage, path === config ? /Index differs/ : /Qualified file changed/);
        writeFileSync(path, previous);
    }
    writeFileSync(dll, 'index only');
    git('add', '--', dll);
    writeFileSync(dll, 'fixture\0');
    assert.throws(stage, /Index differs/);
    git('add', '--', dll);
    writeFileSync('notes.md', 'unrelated');
    const tree = stage();
    const omitted = list.pop();
    git('rm', '--cached', '--', omitted);
    assert.throws(stage, /rev-parse/);
    git('add', '--', omitted);
    list.push(omitted);
    writeFileSync('src/b.c', 'extra\n');
    assert.throws(() => stage(), /Unstaged build inputs.*src\/b.c/);
    git('add', '--', 'src/b.c');
    assert.throws(() => stage(), /Review the exact index/);
    list.push('src/b.c');
    assert.notEqual(stage(), tree);
    writeFileSync('src/b.c', 'modified\n');
    assert.throws(() => stage(), /Unstaged build inputs.*src\/b.c/);
    unlinkSync('src/b.c');
    assert.throws(() => stage(), /Unstaged build inputs.*src\/b.c/);
} finally {
    process.env = environment;
    process.chdir(root);
    rmSync(repo, { recursive: true });
}

const publish = fileURLToPath(new URL('../Publish.cmake', import.meta.url));
const dest = resolve('fixture');
mkdirSync(dest, { recursive: true });
const old = resolve(dest, 'nxvm32.exe');
const deploy = (path, target = dest, work = resolve('work'), ...expected) => execFileSync(cmake, [
    '-DDEST=' + target, '-DWORK=' + work,
    '-DHOST=' + path, '-DBACKEND=' + backend, ...expected, '-P', publish], { stdio: 'pipe' });
writeFileSync(old, 'previous');
assert.throws(() => deploy(old), /Expected a PE i386 candidate/);
assert.throws(() => deploy(candidate, dest, resolve('work'), '-DEXPECTED_BACKEND=' + '0'.repeat(64)),
    /Cannot stage candidate/);
assert.equal(readFileSync(old, 'utf8'), 'previous');
// One blocked transaction cannot overwrite the other destination or its INI.
const second = resolve('second');
const transaction = resolve('second-work');
const blocked = resolve(transaction, 'journal');
const ini = resolve(second, 'nxvm.ini');
const other = resolve(second, 'nxvm32.exe');
mkdirSync(second, { recursive: true });
mkdirSync(transaction, { recursive: true });
writeFileSync(other, 'previous');
writeFileSync(ini, 'keep');
writeFileSync(blocked, 'fixture');
assert.throws(() => deploy(backend), /Unexpected PE role/);
const sameSecond = readFileSync(candidate);
sameSecond[28] ^= 1; // Different old contents with the same timestamp literal.
writeFileSync(old, sameSecond);
deploy(candidate);
assert.deepEqual(readFileSync(resolve(dest, 'softpc32.dll')), readFileSync(backend));
assert.throws(() => deploy(candidate, second, transaction), /Interrupted publication requires/);
const installed = readFileSync(old);
sameSecond[28] ^= 1;
assert.deepEqual(installed, sameSecond);
assert.equal(readFileSync(other, 'utf8'), 'previous');
unlinkSync(blocked);
deploy(candidate, second, transaction);
assert.deepEqual(readFileSync(other), readFileSync(candidate));
assert.equal(readFileSync(ini, 'utf8'), 'keep');

// Reconstruct an interruption after the DLL move and before the EXE backup.
const recovery = mkdtempSync(resolve('recovery-'));
const hash = bytes => createHash('sha256').update(bytes).digest('hex');
const library = resolve(second, 'softpc32.dll');
const before = Buffer.from('previous module');
writeFileSync(resolve(recovery, 'softpc32.dll.old'), before);
writeFileSync(resolve(recovery, 'nxvm32.exe.new'), readFileSync(candidate));
writeFileSync(resolve(recovery, 'journal'), [
    hash(second.replaceAll('\\', '/').toLowerCase()), hash(readFileSync(other)),
    hash(readFileSync(candidate)), hash(before), hash(readFileSync(backend)), ''
].join('\n'));
execFileSync(cmake, ['-DDEST=' + second, '-DWORK=' + recovery, '-DRECOVER=ON', '-P', publish]);
assert.deepEqual(readFileSync(library), before);
assert.deepEqual(readFileSync(other), readFileSync(candidate));
assert.equal(readFileSync(ini, 'utf8'), 'keep');

// The Node delivery path checks the exact object date and terminated image literal.
const compiled = new Date(2026, 0, 2, 3, 4, 5, 500).getTime();
const sample = Buffer.from('Jan  2 2026 03:04:05');
const image = Buffer.concat([sample, Buffer.of(0)]);
// An old marker and object can agree, even on the same calendar day.
assert.throws(() => buildTimestamp(sample, image, compiled, compiled, compiled + 1), /not refreshed/);
assert.throws(() => buildTimestamp(sample, image, compiled + 1000, compiled + 1000, compiled), /stale compiler time/);
assert.equal(buildTimestamp(sample, image, compiled, compiled, compiled), sample.toString());
assert.throws(() => buildTimestamp(sample, image, compiled, compiled + 1, compiled), /not refreshed/);
assert.throws(() => buildTimestamp(sample, image, compiled + 86400000, compiled, compiled), /stale compiler/);
assert.throws(() => buildTimestamp(Buffer.concat([image, sample]), image, compiled, compiled, compiled), /stale compiler/);
assert.throws(() => buildTimestamp(sample, sample, compiled, compiled, compiled), /Missing build timestamp/);
assert.throws(() => buildTimestamp(sample, Buffer.of(0), compiled, compiled, compiled), /Missing build timestamp/);

// Bind the delivery proof to the actual object and its terminated PE string.
const checker = fileURLToPath(new URL('build_timestamp.cmake', import.meta.url));
const check = () => execFileSync(cmake, ['-DOBJECT=' + object, '-DSTAMP=' + stamp,
    '-DEXE=' + old, '-P', checker], { encoding: 'utf8', stdio: 'pipe' });
const literal = check().trim().split('timestamp: ')[1];
const field = Buffer.from(literal);
const built = statSync(object).mtimeMs;
const marker = statSync(stamp).mtimeMs;
const verify = bytes => buildTimestamp(field, bytes, built, marker, marker);
assert.equal(verify(installed), literal);
const damaged = Buffer.from(installed.toString('latin1').replaceAll(literal + '\0', literal + 'X'), 'latin1');
assert.throws(() => verify(damaged), /Missing build timestamp/);
writeFileSync(old, damaged);
assert.throws(check, /Published EXE does not contain this build timestamp/);
