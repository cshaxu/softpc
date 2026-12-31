import { productTest } from './coverage.mjs';
import assert from 'node:assert/strict';
import { promisify } from 'node:util';
import { execFile, execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { existsSync, readFileSync, statSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { handoff, inputRoots, mediaInputs } from './handoff.mjs';
import { baseOwner, plan, reconcile, request, selection, layers } from './coverage.mjs';
import { buildTimestamp } from './checks/build_timestamp.mjs';
import { publishTests, loadTests } from './test_package.mjs';
import { prepare, queue, runSuites, verifyStarts } from './test_queue.mjs';

const execute = promisify(execFile);
const { RUN_DIR: run, CONFIGURE: preset } = process.env;
const [entry, ...argv] = process.argv.slice(2);
const { args: [operation = 'full', ...args], owners } = selection(argv);
const delivery = entry === 'delivery';
const destinations = [resolve('assets/binary'), 'O:/assets/softpc-win95'];
const report = { entry, operation, args, owners, node: process.version, seconds: {} };
// entry.cmd creates a fresh evidence directory before tool discovery.
const started = statSync(run).birthtimeMs;
report.seconds.preflight = (Date.now() - started) / 1000;
const read = file => readFileSync(file, 'utf8');
const write = (file, data) => writeFileSync(join(run, file), JSON.stringify(data, null, 2));
const digest = bytes => createHash('sha256').update(bytes).digest('hex');
const hash = file => digest(readFileSync(file));
const ini = dir => existsSync(join(dir, 'nxvm.ini')) ? hash(join(dir, 'nxvm.ini')) : null;
const presets = JSON.parse(read('CMakePresets.json'));
const configure = name => presets.configurePresets.find(p => p.name === name);
const buildPreset = presets.buildPresets.find(p => p.name === 'ninja-ccache-tests-x86');
const release = configure(configure(preset).inherits);
const tree = release.binaryDir.replace('${sourceDir}', process.cwd());
const layout = join(tree, 'product-' + release.cacheVariables.CMAKE_BUILD_TYPE + '.txt');

function command(tool, params) {
    return execFileSync(tool, params, { encoding: 'utf8', maxBuffer: 32 << 20, windowsHide: true });
}

async function stage(name, fn) {
    const start = Date.now();
    console.log('Starting', name);
    try {
        return await fn();
    } finally {
        report.seconds[name] = (Date.now() - start) / 1000;
        console.log(name, report.seconds[name], 's');
    }
}

async function cmake(name, ...params) {
    const { stdout: output } = await execute('cmake.exe', params, { windowsHide: true, maxBuffer: 32 << 20 });
    writeFileSync(join(run, name + '.log'), output);
    console.log(output.trim().split('\n').at(-1));
}

function inputs() {
    const paths = command('git', ['ls-files', '-co', '--exclude-standard', '-z', '--',
        ...inputRoots]).split('\0').filter(Boolean);
    const inputHash = createHash('sha256');
    for (const file of paths.sort()) inputHash.update(file).update(existsSync(file) ? hash(file) : '-');
    return inputHash.digest('hex');
}

function product(proof) {
    const [exe, object, stamp, dll, dllObject, dllStamp] = read(layout).trim().split(/\r?\n/);
    const inspect = (path, source, marker, key) => {
        const image = readFileSync(path);
        const bytes = readFileSync(source);
        if (proof) proof[key] = buildTimestamp(bytes, image, statSync(source).mtimeMs, statSync(marker).mtimeMs);
        return { image: digest(image), object: digest(bytes) };
    };
    const host = inspect(exe, object, stamp, 'host');
    const backend = inspect(dll, dllObject, dllStamp, 'backend');
    return { exe, object, stamp, dll, dllObject, dllStamp, digest: host.image, compiled: host.object,
        backend: backend.image, dllCompiled: backend.object };
}

async function checkInner() {
    process.env.SOFTPC_FROM = owners[0];
    await stage('reuse', () => cmake('reuse', '--build', '--preset', buildPreset.name, '--target', 'dll-softpc-check-inner'));
}

async function build() {
    await stage('configure', () => cmake('configure', '--preset', preset,
        '-DSOFTPC_NODE_EXECUTABLE:FILEPATH=' + process.execPath));
    if (owners.length !== layers.length) await checkInner();
    const targets = ['dll-softpc-tests', ...owners.slice(0, -1).flatMap(k => ['src/' + k + '/all', 'test/' + k + '/all'])];
    report.timestamps = {};
    const compile = (name, selected) => stage(name, async () => {
        await cmake(name, '--build', '--preset', buildPreset.name, '--target', ...selected);
        return product(report.timestamps);
    });
    const first = await compile('build', delivery ? ['exe-nxvm', 'dll-softpc-product'] : targets);
    if (!delivery) return first;
    const second = await compile('rebuild', targets);
    assert.notEqual(first.compiled, second.compiled, 'Unchanged timestamp object');
    assert.notEqual(first.dllCompiled, second.dllCompiled, 'Unchanged DLL timestamp object');
    return second;
}

function verify(dir, before, value) {
    const file = join(dir, 'nxvm32.exe');
    const bytes = readFileSync(file);
    const actual = digest(bytes);
    assert.equal(actual, report.product.digest, file);
    const backend = readFileSync(join(dir, 'softpc32.dll'));
    assert.equal(digest(backend), report.product.backend);
    assert(backend.includes(report.timestamps.backend + '\0'), 'Missing DLL timestamp in ' + dir);
    assert(bytes.includes(value + '\0'), 'Missing build timestamp in ' + file);
    assert.equal(ini(dir), before, 'Configuration changed in ' + dir);
    return { dir, digest: actual, ini: before, timestamp: value };
}

function verifyReleases() {
    const value = report.timestamps.host;
    destinations.forEach((dir, i) => verify(dir, report.releases[i].ini, value));
}

async function publish(dirs = destinations) {
    const value = report.timestamps.host;
    const before = dirs.map(ini);
    const pending = dirs.map(async (dir, i) => {
        const file = join(dir, 'nxvm32.exe');
        const old = existsSync(file) && readFileSync(file);
        const stale = !!old && digest(old) !== report.product.digest;
        if (stale) assert(!old.includes(value + '\0'), 'Old EXE contains current timestamp: ' + file);
        await cmake('release' + i, '-DDEST=' + dir, '-DWORK=' + join(run, 'transaction' + i),
            '-DHOST=' + report.product.exe, '-DBACKEND=' + report.product.dll,
            '-DEXPECTED_HOST=' + report.product.digest, '-DEXPECTED_BACKEND=' + report.product.backend,
            '-P', 'tools/Publish.cmake');
        return stale;
    });
    const results = await Promise.allSettled(pending);
    report.releases = results.map((result, i) => {
        if (result.status === 'rejected') throw result.reason;
        return { ...verify(dirs[i], before[i], value), staleRejected: result.value };
    });
}

function mediaDigests(media) {
    return Object.fromEntries(media.map(file => [file, hash(file)]));
}

async function suite(name, directory, selected, slots = buildPreset.jobs) {
    const path = suffix => join(run, name + suffix);
    writeFileSync(path('.txt'), selected.join('\n') + '\n');
    const args = ['--test-dir', directory, '--tests-from-file', path('.txt'),
        '-j', String(slots), '--output-on-failure', '--no-tests=error', '--output-junit', path('.xml')];
    const options = { windowsHide: true, maxBuffer: 32 << 20 };
    options.env = { ...process.env, LIB_TEST_CONFIGURED_ROOT: name === 'L0' && report.baseOwner === 'configure'
        ? resolve('src/lib').replaceAll('\\', '/') : '' };
    const { stdout: output } = await execute('ctest.exe', args, options).catch(error => {
        writeFileSync(path('.log'), error.stdout || error.message);
        throw error;
    });
    writeFileSync(path('.log'), output);
    console.log(output);
    reconcile(selected, read(path('.xml')));
    return output;
}

async function tests(groups, published, raw) {
    write('plan.json', groups);
    const jobs = queue(published, groups);
    const app = new Set(jobs.map(j => j.name));
    const units = new Set(groups.unit);
    const shared = raw.filter(t => units.has(t.name) && !t.properties.some(p =>
        p.name === 'LABELS' && productTest(p.value))).map(t => t.name);
    const checks = raw.filter(t => groups.checks.includes(t.name)).map(t => ({
        name: t.name, command: [...t.command], props: Object.fromEntries(t.properties.map(p => [p.name, p.value]))
    }));
    report.baseOwner = baseOwner('configure' in report.seconds, shared);
    if (report.baseOwner !== 'checks/standalone_source_boundary') {
        const boundary = checks.find(t => t.name === 'checks/standalone_source_boundary');
        boundary.command.splice(1, 0, '-DLIB_BASE_COVERED=ON');
    }
    assert.equal(shared.length + app.size, groups.unit.length + groups.integration.length, 'Incomplete plan');
    write('queue.json', jobs.map(({ name, level }) => ({ name, level })));
    const local = [...jobs, ...checks];
    await runSuites(
        async () => shared.length && stage('L0', () => suite('L0', tree, shared, 4)),
        async () => {
            await stage('prepare', () => prepare(local, run, report.product));
            const output = await stage('local', () => suite('local', run, [...groups.checks, ...app]));
            verifyStarts(local, output);
        });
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
    report.timestamps = prior.timestamps;
    report.releases = prior.releases;
}

function transfer(action, [id, ...params]) {
    const prior = previousRun(id);
    assert(prior.passed?.unit && prior.passed.checks, 'Incomplete qualification');
    destinations.forEach((dir, i) => {
        assert.equal(hash(join(dir, 'nxvm32.exe')), prior.releases[i].digest);
        assert.equal(hash(join(dir, 'softpc32.dll')), prior.product.backend);
        assert.equal(ini(dir), prior.releases[i].ini, 'User INI changed since publication');
    });
    const media = Object.keys(prior.media);
    assert.deepEqual(mediaDigests(media), prior.media, 'Media changed since qualification');
    return handoff(action, join('build', id), prior.git, params, media);
}

function inventory() {
    return JSON.parse(command('ctest.exe', ['--test-dir', tree, '--show-only=json-v1']));
}

function identity() {
    return [report.inputs, report.product.digest, report.product.backend, process.execPath, process.version].join(':');
}

async function prepareTests(previous) {
    if (previous) {
        const raw = await stage('inventory', inventory);
        write('inventory.json', raw.tests);
        return { raw, published: loadTests(tree, run, report.owners, identity(), raw) };
    }
    if (entry === 'test' && existsSync('assets/test/manifest.json')) {
        try {
            report.product = product();
            const raw = inventory();
            const published = loadTests(tree, run, owners, identity(), raw);
            write('inventory.json', raw.tests);
            return { raw, published };
        } catch (error) {
            console.log('Refreshing test package:', error.message.split('\n')[0]);
        }
    }
    report.product = await build();
    const raw = await stage('inventory', inventory);
    write('inventory.json', raw.tests);
    return { raw };
}

async function main() {
    const { scope, names, previous } = request(entry, operation, args);
    report.git = command('git', ['rev-parse', 'HEAD']).trim();
    if (previous) resume(previous, operation === 'test' ? 'publish' : 'build');
    const { raw, published: reused } = await prepareTests(previous);
    if (reused && !previous && owners.length !== layers.length) await checkInner();
    const buildOnly = scope === 'build' || entry === 'package';
    const groups = plan(raw.tests, buildOnly ? 'full' : scope, names, report.owners);
    const published = reused ?? await stage('package', () => publishTests(tree, raw, run, report.owners, identity()));
    if (scope === 'build') return;
    if (entry === 'package') {
        if (scope === 'all') await stage('publish', () => publish(destinations.slice(0, 1)));
        return;
    }
    console.log('Coverage:', report.owners.join(' -> '));
    if (groups.integration.length && scope !== 'publish')
        await stage('supervisor', () => cmake('supervisor', '-P', 'tools/Headless-Run.cmake'));
    if (delivery && operation !== 'test') await stage('publish', publish);
    if (scope === 'publish') return;
    if (operation === 'test') verifyReleases();
    const media = mediaInputs(groups.integration);
    report.media = mediaDigests(media);
    await stage('tests', () => tests(groups, published.tests, raw.tests));
    assert.deepEqual(mediaDigests(media), report.media, 'Media changed during tests');
    assert.deepEqual(product(), report.product);
    assert.equal(await stage('recheck', inputs), report.inputs, 'Build inputs changed');
    if (delivery) {
        verifyReleases();
        command('git', ['diff', '--check', 'HEAD']);
        report.pending = command('git', ['status', '--short']);
        console.log('Technical checks only. Review before commit and push.\n' + report.pending);
    }
}

try {
    report.inputs = await stage('inputs', inputs);
    if (delivery && operation === 'commit-push') {
        const commit = await stage('commit', () => transfer('commit', args));
        report.inputs = await stage('recheck', inputs);
        await stage('push', () => transfer('push', [args[0], commit]));
    } else if (delivery && ['review', 'commit', 'push'].includes(operation))
        await stage(operation, () => transfer(operation, args));
    else await main();
    report.ok = true;
} catch (error) {
    if (error.stdout) writeFileSync(join(run, 'failure.log'), error.stdout);
    report.failure = error.message;
    console.error(error.message, error.stdout?.toString().slice(-2000) ?? '');
    process.exitCode = error.status || Number(error.code) || 1;
} finally {
    report.wallSeconds = (Date.now() - started) / 1000;
    console.log(operation, 'wall time', report.wallSeconds, 's');
    write('report.json', report);
}
