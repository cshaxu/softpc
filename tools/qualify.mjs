import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { existsSync, readFileSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { handoff } from './handoff.mjs';
import { plan, reconcile, request, selection, layers } from './coverage.mjs';

const { RUN_DIR: run, CONFIGURE: preset } = process.env;
const [entry, ...argv] = process.argv.slice(2);
const { args: [operation = 'full', ...args], owners } = selection(argv);
const delivery = entry === 'delivery';
const destinations = [resolve('assets/binary'), 'O:/assets/softpc-win95'];
const report = { entry, operation, args, owners, node: process.version, seconds: {} };
const read = file => readFileSync(file, 'utf8');
const write = (file, data) => writeFileSync(join(run, file), JSON.stringify(data, null, 2));
const hash = file => createHash('sha256').update(readFileSync(file)).digest('hex');
const ini = dir => existsSync(join(dir, 'softpc.ini')) ? hash(join(dir, 'softpc.ini')) : null;
const presets = JSON.parse(read('CMakePresets.json'));
const configure = name => presets.configurePresets.find(p => p.name === name);
const buildPreset = presets.buildPresets.find(p => p.name === 'ninja-ccache-tests-x86');
const release = configure(configure(preset).inherits);
const tree = release.binaryDir.replace('${sourceDir}', process.cwd());
const layout = join(tree, 'product-' + release.cacheVariables.CMAKE_BUILD_TYPE + '.txt');

function command(tool, params) {
    return execFileSync(tool, params, { encoding: 'utf8', maxBuffer: 32 << 20, windowsHide: true });
}

function stage(name, fn) {
    const start = Date.now();
    console.log('Starting', name);
    try {
        return fn();
    } finally {
        report.seconds[name] = (Date.now() - start) / 1000;
        console.log(name, report.seconds[name], 's');
    }
}

function cmake(name, ...params) {
    const output = command('cmake.exe', params);
    writeFileSync(join(run, name + '.log'), output);
    console.log(output.trim().split('\n').at(-1));
}

function inputs() {
    const paths = command('git', ['ls-files', '-co', '--exclude-standard', '-z', '--',
        'src', 'test', 'tools', 'CMakeLists.txt', 'CMakePresets.json']).split('\0').filter(Boolean);
    const digest = createHash('sha256');
    for (const file of paths.sort()) digest.update(file).update(existsSync(file) ? hash(file) : '-');
    return digest.digest('hex');
}

function product() {
    const [exe, object, stamp] = read(layout).trim().split(/\r?\n/);
    return { exe, object, stamp, digest: hash(exe), compiled: hash(object) };
}

function build() {
    stage('configure', () => cmake('configure', '--preset', preset,
        '-DSOFTPC_NODE_EXECUTABLE:FILEPATH=' + process.execPath));
    const targets = [];
    if (owners.length !== layers.length) {
        process.env.SOFTPC_FROM = owners[0];
        cmake('reuse', '--build', '--preset', buildPreset.name, '--target', 'softpc-check-inner');
        targets.push('--target', 'softpc-app-tests', ...owners.slice(0, -1).map(k => 'test/' + k + '/all'));
    }
    const compile = name => stage(name, () => {
        cmake(name, '--build', '--preset', buildPreset.name, ...targets);
        return product();
    });
    const first = compile('build');
    if (!delivery) return first;
    const second = compile('rebuild');
    assert.notEqual(first.compiled, second.compiled, 'Unchanged timestamp object');
    return second;
}

function timestamp(file, stale = false) {
    const { object, stamp } = report.product;
    const params = ['-DOBJECT=' + object, '-DSTAMP=' + stamp, '-DEXE=' + file,
        '-P', 'tools/checks/build_timestamp.cmake'];
    if (!stale) return command('cmake.exe', params).trim();
    assert.throws(() => execFileSync('cmake.exe', params, { stdio: 'pipe' }),
        /Published EXE does not contain this build timestamp/);
}

function verify(dir, before) {
    const file = join(dir, 'softpc32.exe');
    const digest = hash(file);
    assert.equal(digest, report.product.digest, file);
    assert.equal(ini(dir), before, 'Configuration changed in ' + dir);
    return { dir, digest, ini: before, timestamp: timestamp(file) };
}

function publish() {
    report.releases = [];
    for (const [i, dir] of destinations.entries()) {
        const before = ini(dir);
        const old = join(dir, 'softpc32.exe');
        const stale = existsSync(old) && hash(old) !== report.product.digest;
        if (stale) timestamp(old, true);
        cmake('release' + i, '-DDEST=' + dir, '-DWORK=' + join(run, 'transaction' + i),
            '-DCANDIDATE32=' + report.product.exe, '-P', 'tools/Publish.cmake');
        report.releases.push({ ...verify(dir, before), staleRejected: stale });
    }
}

function tests(groups) {
    const options = ['--test-dir', tree];
    const selected = Object.values(groups).flat();
    write('plan.json', groups);
    const list = join(run, 'selected.txt');
    const xml = join(run, 'results.xml');
    writeFileSync(list, selected.join('\n') + '\n');
    execFileSync('ctest.exe', [...options, '--tests-from-file', list, '-j', String(buildPreset.jobs),
        '--output-on-failure', '--no-tests=error', '--output-junit', xml], { stdio: 'inherit' });
    reconcile(selected, read(xml));
    report.passed = Object.fromEntries(Object.entries(groups).map(([k, v]) => [k, v.length]));
    console.log(report.passed);
}

function previousRun(id) {
    assert(/^run-\d+-\d+$/.test(id), 'Specify a delivery run');
    const prior = JSON.parse(read(join('build', id, 'report.json')));
    assert(prior.entry === 'delivery' && prior.ok);
    assert.equal(report.inputs, prior.inputs, 'Sources changed since build');
    assert.deepEqual(product(), prior.product, 'Build tree changed');
    return prior;
}

function resume(id, expected) {
    const prior = previousRun(id);
    assert.equal(prior.operation, expected);
    assert.equal(report.git, prior.git);
    assert(!argv.includes('--from') || owners[0] === prior.owners[0], 'Phase scope changed');
    report.owners = prior.owners;
    report.product = prior.product;
    report.releases = prior.releases;
}

function transfer() {
    const [id, ...params] = args;
    const prior = previousRun(id);
    assert(prior.passed?.unit && prior.passed.checks, 'Incomplete qualification');
    destinations.forEach((dir, i) => assert.equal(hash(join(dir, 'softpc32.exe')), prior.releases[i].digest));
    handoff(operation, join('build', id), prior.git, params);
}

function main() {
    const { scope, names, previous } = request(entry, operation, args);
    report.git = command('git', ['rev-parse', 'HEAD']).trim();
    if (!['unit', 'small', 'build', 'publish'].includes(scope))
        cmake('supervisor', '-P', 'tools/Headless-Run.cmake');
    if (previous) resume(previous, operation === 'test' ? 'publish' : 'build');
    else report.product = build();
    if (scope === 'build') return;
    const { tests: inventory } = JSON.parse(command('ctest.exe', ['--test-dir', tree, '--show-only=json-v1']));
    write('inventory.json', inventory);
    const groups = plan(inventory, scope, names, report.owners);
    console.log('Coverage:', report.owners.join(' -> '));
    if (delivery && operation !== 'test') stage('publish', publish);
    if (scope === 'publish') return;
    if (operation === 'test') destinations.forEach((dir, i) => verify(dir, report.releases[i].ini));
    stage('tests', () => tests(groups));
    assert.deepEqual(product(), report.product);
    assert.equal(inputs(), report.inputs, 'Build inputs changed');
    if (delivery) {
        destinations.forEach((dir, i) => verify(dir, report.releases[i].ini));
        command('git', ['diff', '--check', 'HEAD']);
        report.pending = command('git', ['status', '--short']);
        console.log('Technical checks only. Review before commit and push.\n' + report.pending);
    }
}

try {
    report.inputs = inputs();
    if (delivery && ['review', 'commit', 'push'].includes(operation)) stage(operation, transfer);
    else main();
    report.ok = true;
} catch (error) {
    report.failure = error.message;
    console.error(error.message, error.stdout?.toString().slice(-2000) ?? '');
    process.exitCode = error.status || 1;
} finally {
    write('report.json', report);
}
