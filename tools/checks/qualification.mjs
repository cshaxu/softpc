import './performance.mjs';
import { queue, verifyStarts } from '../test_queue.mjs';
import { buildTimestamp } from './build_timestamp.mjs';
import { publishTests, loadTests, currentGraph } from '../test_package.mjs';
import { createHash } from 'node:crypto';
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, statSync, unlinkSync, utimesSync, writeFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { mediaInputs } from '../handoff.mjs';
import { plan, reconcile, request, selection, selectChecks, layers } from '../coverage.mjs';

const gates = ['checks/xp_mirror', 'checks/xp_mirror/selftest', 'checks/qualification'];
assert.deepEqual(selectChecks(gates, ['src/app-softpc/machine/debug.c']), gates.slice(0, 1));
assert.deepEqual(selectChecks(gates, ['tools/checks/xp_mirror.cmake']), gates.slice(0, 2));
assert.deepEqual(selectChecks(gates, ['tools/Publish.cmake']), [gates[0], gates[2]]);
for (const path of ['CMakeLists.txt', 'tools/coverage.mjs', 'tools/checks/fixture_check.cmake', 'src/lib/verify_diagnostic.cmake'])
    assert.deepEqual(selectChecks(gates, [path]), gates);
for (const path of ['CMakePresets.json', 'tools/checks/test_registration.mjs', 'tools/qualify.mjs', 'tools/performance.mjs', 'tools/checks/performance.mjs'])
    assert.deepEqual(selectChecks(gates, [path]), [gates[0], gates[2]]);
assert.deepEqual(selectChecks(gates, ['cmake/VmBackend.cmake']), [gates[0]]);
const boundary = ['checks/x86_boundary_negative'];
assert.deepEqual(selectChecks(boundary, ['tools/checks/app_bindings.txt']), boundary);
assert.deepEqual(selectChecks(gates, [], true), gates);
assert.deepEqual(selectChecks(gates, []), gates.slice(0, 1));
assert.deepEqual(selectChecks(['checks/build_cleanup/selftest', ...gates], ['tools/Clean-Build.mjs']),
    ['checks/build_cleanup/selftest', gates[0]]);

const projection = ['checks/mirror_projection'];
assert.deepEqual(selectChecks(projection, ['src/app-softpc/machine/debug.c']), []);
for (const file of ['tools/mirror_projection.mjs', 'tools/checks/mirror_projection.mjs', 'tools/Audit-MirrorDiff.mjs'])
    assert.deepEqual(selectChecks(projection, [file]), projection);
const inward = ['checks/inward_component_boundaries/selftest'];
assert.deepEqual(selectChecks(inward, ['tools/checks/inward_component_frontend.cmake']), inward);
const convergence = ['checks/lib_types_base_convergence_negative'];
for (const file of ['tools/checks/standalone_source_boundary.cmake', 'src/lib/verify_vocabulary.cmake'])
    assert.deepEqual(selectChecks(convergence, [file]), convergence);
const tokenizer = [...inward, ...convergence];
assert.deepEqual(selectChecks([...tokenizer, ...boundary], ['src/lib/verify_fixed_scalars.cmake']), tokenizer);
assert.deepEqual(selectChecks(tokenizer, ['src/lib/verify_fixed_scalars.cmake.bak']), []);

const docs = ['checks/documentation_links', 'checks/documentation_governance'];
const templates = ['checks/cvid_templates'];
const scoped = [...docs, ...templates];
assert.deepEqual(selectChecks(scoped, []), []);
assert.deepEqual(selectChecks(scoped, ['test/README.MD']), docs);
assert.deepEqual(selectChecks(scoped, [], true), templates);
assert.deepEqual(selectChecks(scoped, ['src/app-softpc/cvidc/new/a.tpl']), templates);
assert.deepEqual(selectChecks(scoped, ['docs/etc/evidence/softpc/m9-t101-s15-units.tsv']), templates);
assert.deepEqual(selectChecks(scoped, ['README.md', 'CMakeLists.txt']), scoped);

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
const desktop = 'integration/app-softpc/desktop', audio = 'integration/app-softpc/native_audio';
const tests = ['unit', 'unit', 'checks', 'integration', 'integration'].map((kind, i) => ({
    name: ['a_spc386', 'a_spc486', 'gate', desktop, audio][i],
    command: ['test'],
    properties: [{ name: 'LABELS', value: [kind, 'app-softpc', i === 3 ? 'desktop' : i === 4 ? 'native_audio' : 'x86'] }]
}));
const loader = { name: 'integration/exe-nxvm/loader', command: ['test'],
    properties: [{ name: 'LABELS', value: ['exe-nxvm', 'integration'] }] };
const integrations = [desktop, audio, loader.name];
tests.push(loader);
{
    const wrapper = 'bin/test-launcher.exe';
    const name = 'app-softpc/a_spc386';
    const rows = structuredClone(tests);
    rows[0].name = name;
    rows[0].command = ['unit-tests.exe', name];
    rows[2].name = 'checks/standalone_source_boundary';
    rows.push({ ...rows[2], name: 'checks/inward_component_boundaries' });
    rows[3].command = [wrapper, 'desktop.exe'];
    rows[5].command = ['cmake', '-DLAUNCHER=' + wrapper];
    rows[4].command = ['audio.exe'];
    for (const key of ['kvm.corpus', 'lib.types-layout', 'lib.manifest', 'exe-nxvm.services'])
        rows.push({ ...rows[1], name: key, properties: [{ name: 'LABELS', value: ['unit', key.split('.')[0]] }] });
    const expected = ['unit-tests.exe', 'desktop.exe', 'audio.exe'];
    const verify = (items, files = expected) => plan(items, 'small', [], ['app-softpc'], files);
    verify(rows);
    assert.throws(() => verify(rows.slice(0, -1)), /Missing mandatory shared check/);
    assert.throws(() => verify(rows, [...expected, 'unused.exe']), /Unregistered test executable/);
    assert.throws(() => verify([...rows, { ...rows[4], name: audio + '_copy' }]), /Duplicate test invocation/);
    rows[0].command[1] = 'wrong';
    assert.throws(() => verify(rows), /exact test selector/);
    rows[0].command[1] = name;
    rows[5].command.pop();
    assert.throws(() => verify(rows), /Nested isolation mismatch/);
    rows[5].command.push('-DLAUNCHER=' + wrapper);
    rows[3].command.push('--private-geometry');
    assert.throws(() => verify(rows), /Console geometry mismatch/);
    rows[3].command.shift();
    assert.throws(() => verify(rows), /Desktop isolation mismatch/);
}
const select = (scope, ...names) => Object.values(plan(tests, scope, names, ['app-softpc'])).flat();
const small = ['gate', 'a_spc386', 'a_spc486'];
assert.deepEqual(select('small'), small);
assert.deepEqual(select('unit'), small);
assert.throws(() => select('medium', 'desktop'), /Invalid test plan/);
assert.deepEqual(select('publish'), select('full'));
assert.deepEqual(select('full'), [...small, ...integrations]);
assert.deepEqual(select('integration'), integrations);
assert.throws(() => select('medium', 'gate'));
assert.throws(() => plan(tests.slice(0, -1), 'full', [], ['app-softpc']), /Missing host loader/);
assert.throws(() => plan(tests.filter(t => t.name !== audio), 'full', [], ['app-softpc']), /Missing native_audio/);
assert.deepEqual(layers, ['lib', 'kvm', 'emulator', 'x86-debug', 'ibmpc-product', 'exe-nxvm', 'app-softpc']);
assert.throws(() => selection(['--from', 'unknown']));
const units = layers.map(owner => ({ ...tests[0], name: owner,
    properties: [{ name: 'LABELS', value: ['unit', owner] }] }));
const inner = { ...units[0], name: 'inner', properties: [{ name: 'LABELS', value: ['lib', 'integration'] }] };
for (const [index, owner] of layers.entries()) {
    const { owners } = selection(['--from', owner]);
    const groups = plan([...tests, ...units], 'full', [], owners);
    if (owner !== 'app-softpc')
        assert.throws(() => plan([...tests, ...units.filter(t => t.name !== owner)], 'full', [], owners), /Missing unit owner/);
    assert.deepEqual(groups.unit, [...small.slice(1), ...layers.slice(index).filter(k => k !== 'exe-nxvm' || !['x86-debug', 'ibmpc-product'].includes(owner))]);
    assert.deepEqual(groups.checks, ['gate']);
    assert.deepEqual(groups.integration, integrations);
}
assert.throws(() => plan([...tests, { ...loader, name: 'exe-nxvm.config' }], 'full', []), /Shared integration/);
assert.throws(() => plan([...tests, inner], 'full', [], ['app-softpc']), /Shared integration/);
for (const label of ['desktop', 'native_audio']) {
    const native = { ...tests[0], name: 'misplaced', properties: [{ name: 'LABELS', value: ['unit', 'app-softpc', label] }] };
    assert.throws(() => plan([...tests, native], 'small', []), /Native resource outside integration/);
}
assert.throws(() => plan([...tests, { name: 'unknown', properties: [{ name: 'LABELS', value: ['unit'] }] }], 'full', []));
const result = '<testsuite><testcase name="gate" status="run" time="0.1"/></testsuite>';
const pair = new Map([['gate', { level: 'checks', start: 1000 }], ['other', { level: 'checks', start: 0 }]]);
const unordered = result.replace('</testsuite>', '<testcase name="other" status="run" time="0.5"/></testsuite>');
assert.deepEqual(reconcile(pair, unordered).checks,
    { count: 2, slot: 0.6, first: 0, last: 1100, peak: { name: 'other', time: 0.5 } });
const pending = () => new Map([['gate', { level: 'checks', start: 0 }]]);
assert.deepEqual(reconcile(pending(), result).checks,
    { count: 1, slot: 0.1, first: 0, last: 100, peak: { name: 'gate', time: 0.1 } });
for (const bad of [result.replace('0.1', 'unknown'), result.replace('run', 'notrun'),
    result.replace('/>', '><failure/></testcase>'), result.replace('gate', 'unknown'),
    result + result, '<testsuite></testsuite>'])
    assert.throws(() => reconcile(pending(), bad));

// Explicit levels are sets. CLI order cannot move an integration before a unit.
const levelPlan = (...args) => {
    const { scope, names } = request('test', args[0], args.slice(1));
    return plan([...tests, ...units], scope, names);
};
assert.throws(() => plan(tests, 'levels', ['L0']), /Missing unit owner/);
assert.throws(() => levelPlan('L0', 'l0'));
assert.throws(() => levelPlan('L3'));
assert.deepEqual(plan(units.slice(0, -1), 'levels', ['L0']), levelPlan('L0'));
assert.deepEqual(levelPlan('L0'), { checks: [], unit: layers.slice(0, -1), integration: [] });
assert.deepEqual(levelPlan('L1'), { checks: ['gate'], unit: [...small.slice(1), 'app-softpc'], integration: [] });
assert.deepEqual(levelPlan('L0', 'L1'), plan([...tests, ...units], 'small', []));
assert.deepEqual(levelPlan('L2'), { checks: [], unit: [], integration: integrations });
assert.deepEqual(levelPlan('L2', 'L1', 'L0'), plan([...tests, ...units], 'full', []));
const appTests = tests.filter(t => t.name !== 'gate');
const jobs = queue([...appTests].reverse(), plan(tests, 'full', [], ['app-softpc']));
assert.deepEqual(jobs.map(j => j.level), ['L1', 'L1', 'L2', 'L2', 'L2']);
assert.throws(() => queue(units, levelPlan('L0')), /lib/);
const launchPlan = () => new Map([...jobs.map(j => [j.name, { level: j.level }]), ['public', { level: 'L0' }]]);
const starts = [...launchPlan().keys()].map(name => [name, 0]);
verifyStarts(launchPlan(), starts);
assert.throws(() => verifyStarts(launchPlan(), starts.slice(1)), /Incomplete/);
assert.throws(() => verifyStarts(launchPlan(), [...starts, ['foreign', 0]]), /Unexpected/);
assert.throws(() => verifyStarts(launchPlan(), [...starts, starts[0]]), /Unexpected/);
assert.throws(() => verifyStarts(launchPlan(), starts.reverse()), /Out-of-order/);
for (const test of [...tests, units[0]]) {
    const multi = { ...test, properties: [...test.properties, { name: 'PROCESSORS', value: 2 }] };
    assert.throws(() => plan([multi], 'full', []), /Expected one slot/);
}
const weighted = structuredClone(appTests);
weighted[0].properties.push({ name: 'COST', value: 8 });
weighted[2].properties.push({ name: 'COST', value: 100 });
assert.deepEqual(queue([...weighted].reverse(), plan(tests, 'small', [], ['app-softpc'])).map(j => j.name), small.slice(1));
assert.deepEqual(queue(weighted, plan(tests, 'full', [], ['app-softpc'])).map(j => j.name),
    ['a_spc486', 'a_spc386', ...integrations]);
const locked = structuredClone(appTests);
locked[0].properties.push({ name: 'RESOURCE_LOCK', value: ['interactive'] });
assert.throws(() => queue(locked, plan(tests, 'full', [], ['app-softpc'])), /a_spc386/);

const presets = JSON.parse(readFileSync(new URL('../../CMakePresets.json', import.meta.url)));
for (const preset of presets.buildPresets) assert.equal(preset.jobs, 4);
for (const preset of presets.testPresets) assert(preset.execution.jobs <= 4);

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
        { ...tests[0], command: [resolve('bin/test-launcher.exe'), resolve('bin/test.exe')] },
        { ...tests[1], command: ['cmake', '-DPROGRAM=' + resolve('bin/test.exe'), '-P', 'lifetime.cmake'] }
    ] };
    const stamp = ['inputs', 'host', 'dll', process.execPath, process.version].join(':');
    const publish = () => publishTests(resolve('bin'), raw, pkg, layers, stamp);
    const load = (inputs = stamp) => loadTests(resolve('bin'), pkg, layers, inputs, raw);
    assert(!currentGraph('bin', 'inputs'));
    for (const file of ['bin/CMakeCache.txt', 'bin/build.ninja']) {
        writeFileSync(file, '');
        utimesSync(file, 1, 1);
    }
    const installed = publish();
    assert(currentGraph('bin', 'inputs'));
    assert(!currentGraph('bin', 'different'));
    const reused = load();
    assert.equal(reused.copied, 0);
    assert.deepEqual(reused.tests, installed.tests);
    writeFileSync('assets/test/manifest.json', '{');
    assert.throws(() => currentGraph('bin', 'inputs'), SyntaxError);
    utimesSync('bin/build.ninja', 1, Date.now() / 1000 + 60);
    assert(!currentGraph('bin', 'inputs'));
    unlinkSync('bin/build.ninja');
    assert(!currentGraph('bin', 'inputs'));
    assert.equal(installed.copied, 1);
    assert.equal(installed.tests.length, 2);
    assert.equal(installed.tests[0].command[0], resolve('bin/test-launcher.exe'));
    assert.equal(installed.tests[1].command[1], '-DPROGRAM=' + installed.tests[0].command[1]);
    assert.match(installed.tests[0].command[1], /assets\/test\/app-softpc\/test\.exe$/);
    publish();
    const { count, copied } = JSON.parse(readFileSync('test-package.json'));
    assert.equal(count, 1);
    assert.equal(copied, 0);
    assert.throws(() => load('changed'), /inputs changed/);
    writeFileSync(installed.tests[0].command[1], 'altered');
    assert.throws(() => load(), /Stale test executable/);
    publish();
    assert.deepEqual(load(), reused);
    raw.tests.pop();
    assert.throws(() => load(), /inventory changed/);
} finally {
    process.chdir(root);
    rmSync(pkg, { recursive: true, force: true });
}
const media = ['assets/media/win31_en_installed.img'];
for (const name of ['runtime_restart_boot_smoke', 'package_smoke'])
    assert.deepEqual(mediaInputs(['integration/app-softpc/' + name]), media);
assert.deepEqual(mediaInputs([]), []);
assert.deepEqual(mediaInputs(['integration/app-softpc/package_smoke_other']), []);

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
const moduleBytes = readFileSync(backend);
assert.deepEqual(readFileSync(resolve(dest, 'softpc32.dll')), moduleBytes);
assert.throws(() => deploy(candidate, second, transaction), /Interrupted publication requires/);
const installed = readFileSync(old);
sameSecond[28] ^= 1;
assert.deepEqual(installed, sameSecond);
assert.equal(readFileSync(other, 'utf8'), 'previous');
unlinkSync(blocked);
deploy(candidate, second, transaction);
assert.deepEqual(readFileSync(other), installed);
assert.equal(readFileSync(ini, 'utf8'), 'keep');

// Reconstruct an interruption after the DLL move and before the EXE backup.
const recovery = mkdtempSync(resolve('recovery-'));
const hash = bytes => createHash('sha256').update(bytes).digest('hex');
const library = resolve(second, 'softpc32.dll');
const before = Buffer.from('previous module');
writeFileSync(resolve(recovery, 'softpc32.dll.old'), before);
writeFileSync(resolve(recovery, 'nxvm32.exe.new'), installed);
const hostDigest = hash(installed);
writeFileSync(resolve(recovery, 'journal'), [
    hash(second.replaceAll('\\', '/').toLowerCase()), hostDigest,
    hostDigest, hash(before), hash(moduleBytes), ''
].join('\n'));
execFileSync(cmake, ['-DDEST=' + second, '-DWORK=' + recovery, '-DRECOVER=ON', '-P', publish]);
assert.deepEqual(readFileSync(library), before);
assert.deepEqual(readFileSync(other), installed);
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
