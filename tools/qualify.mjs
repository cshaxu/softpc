import { recordBuild, recordPerformance } from './performance.mjs';
import assert from 'node:assert/strict';
import { promisify } from 'node:util';
import { execFile, execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { existsSync, readFileSync, realpathSync, statSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { handoff, inputRoots, mediaInputs } from './handoff.mjs';
import { productTest, plan, reconcile, request, selection, selectChecks, layers } from './coverage.mjs';
import { buildTimestamp } from './checks/build_timestamp.mjs';
import { publishTests, loadTests, currentGraph } from './test_package.mjs';
import { prepare, queue, verifyStarts } from './test_queue.mjs';

const phases = { checks: [], L0: [], L1: [], L2: [] };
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
function optionalHash(file) {
    try {
        return hash(file);
    } catch (error) {
        if (error.code !== 'ENOENT') throw error;
        return null;
    }
}
const ini = dir => optionalHash(join(dir, 'nxvm.ini'));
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
    if (name === 'build') recordBuild(report, tree);
    console.log(output.trim().split('\n').at(-1));
}

function inputs() {
    const paths = command('git', ['ls-files', '-co', '--exclude-standard', '-z', '--',
        ...inputRoots]).split('\0').filter(Boolean);
    const inputHash = createHash('sha256');
    for (const file of paths.sort()) inputHash.update(file).update(optionalHash(file) ?? '-');
    return inputHash.digest('hex');
}

function product(proof, start) {
    const [exe, object, stamp, dll, dllObject, dllStamp] = read(layout).trim().split(/\r?\n/);
    const inspect = (path, source, marker, key) => {
        const image = readFileSync(path);
        const bytes = readFileSync(source);
        if (proof) proof[key] = buildTimestamp(bytes, image, statSync(source).mtimeMs, statSync(marker).mtimeMs, start);
        return { image: digest(image), object: digest(bytes) };
    };
    const host = inspect(exe, object, stamp, 'host');
    const backend = inspect(dll, dllObject, dllStamp, 'backend');
    return { exe, object, stamp, dll, dllObject, dllStamp, digest: host.image, compiled: host.object,
        backend: backend.image, dllCompiled: backend.object };
}

async function checkInner() {
    process.env.SOFTPC_FROM = owners[0];
    await stage('reuse', () => cmake('reuse', '--build', '--preset', buildPreset.name, '--target', 'app-softpc-check-inner'));
}

async function build(sharedOnly = false) {
    if (!delivery || !currentGraph(tree, report.inputs)) {
        await stage('configure', () => cmake('configure', '--preset', preset,
            '-DSOFTPC_NODE_EXECUTABLE:FILEPATH=' + process.execPath));
    } else {
        for (const root of ['build', 'build/.ninja', 'build/.ccache', tree])
            assert.equal(realpathSync.native(root), resolve(root), 'Invalid cache root: ' + root);
    }
    if (owners.length !== layers.length) await checkInner();
    const targets = owners.slice(0, -1).flatMap(k => ['src/' + k + '/all', 'test/' + k + '/all']);
    if (!sharedOnly) targets.push('app-softpc-tests');
    report.timestamps = {};
    return stage('build', async () => {
        const start = Date.now();
        await cmake('build', '--build', '--preset', buildPreset.name, '--target', ...targets);
        if (!sharedOnly) return product(report.timestamps, start);
    });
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
    const pending = dirs.map((dir, i) => cmake('release' + i, '-DDEST=' + dir, '-DWORK=' + join(run, 'transaction' + i),
        '-DHOST=' + report.product.exe, '-DBACKEND=' + report.product.dll,
        '-DEXPECTED_HOST=' + report.product.digest, '-DEXPECTED_BACKEND=' + report.product.backend,
        '-P', 'tools/Publish.cmake'));
    const results = await Promise.allSettled(pending);
    report.releases = results.map((result, i) => {
        if (result.status === 'rejected') throw result.reason;
        return verify(dirs[i], before[i], value);
    });
}

function mediaDigests(media) {
    return Object.fromEntries(media.map(file => [file, hash(file)]));
}

async function suite(directory, levels) {
    const path = suffix => join(run, 'suite' + suffix);
    const selected = [...levels.keys()];
    writeFileSync(path('.txt'), selected.join('\n') + '\n');
    const args = ['--test-dir', directory, '--tests-from-file', path('.txt'),
        '-j', String(buildPreset.jobs), '--output-on-failure', '--no-tests=error', '--output-junit', path('.xml')];
    const task = execute('ctest.exe', args, { windowsHide: true, maxBuffer: 32 << 20 });
    const starts = [];
    let rest = '';
    task.child.stdout.on('data', chunk => {
        const lines = (rest + chunk).split('\n');
        rest = lines.pop();
        for (const line of lines) {
            const match = line.match(/^\s*Start\s+\d+:\s+(\S+)\s*$/);
            if (match) starts.push([match[1], Date.now()]);
        }
    });
    const { stdout: output } = await task.catch(error => {
        writeFileSync(path('.log'), error.stdout || error.message);
        throw error;
    });
    writeFileSync(path('.log'), output);
    console.log(output);
    const launch = verifyStarts(levels, starts);
    for (const item of reconcile(selected, read(path('.xml')))) {
        item.start = launch.get(item.name);
        phases[levels.get(item.name)].push(item);
    }
    for (const [level, items] of Object.entries(phases)) {
        if (items.length) report.seconds[level] = (Math.max(...items.map(i => i.start + 1000 * i.time)) -
            Math.min(...items.map(i => i.start))) / 1000;
    }
}

async function tests(groups, published, raw) {
    write('plan.json', groups);
    const jobs = queue(published, groups);
    const units = new Set(groups.unit);
    const shared = raw.filter(t => units.has(t.name) && !t.properties.some(p =>
        p.name === 'LABELS' && productTest(p.value))).map(t => t.name);
    const checks = raw.filter(t => groups.checks.includes(t.name)).map(t => ({
        name: t.name, command: [...t.command], props: Object.fromEntries(t.properties.map(p => [p.name, p.value]))
    }));
    if (checks.length) {
        const boundary = checks.find(t => t.name === 'checks/standalone_source_boundary');
        if ('configure' in report.seconds) boundary.command.splice(1, 0, '-DLIB_BASE_COVERED=ON');
        if (!groups.checks.includes('checks/documentation_links'))
            checks.find(t => t.name === 'checks/inward_component_boundaries').command.splice(1, 0, '-DSKIP_DOCS=ON');
    }
    write('queue.json', jobs.map(({ name, level }) => ({ name, level })));
    const local = [...jobs, ...checks];
    const levels = new Map([...jobs.map(j => [j.name, j.level]),
        ...shared.map(name => [name, 'L0']), ...checks.map(j => [j.name, 'checks'])]);
    assert.equal(levels.size, groups.unit.length + groups.integration.length + checks.length, 'Incomplete plan');
    if (local.length) {
        const dirs = shared.length ? report.owners.slice(0, -1).map(k => join(tree, 'test', k)) : [];
        await stage('prepare', () => prepare(local, run, report.product, dirs));
    }
    await stage('queue', () => suite(local.length ? run : tree, levels));
    report.passed = Object.fromEntries(Object.entries(groups).map(([k, v]) => [k, v.length]));
    report.stages = { checks: checks.length, L0: shared.length, L1: groups.unit.length - shared.length,
        L2: groups.integration.length };
    console.log(report.stages);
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
    destinations.forEach((dir, i) => assert.equal(ini(dir), prior.releases[i].ini, 'User INI changed since publication'));
    const external = destinations[1];
    assert.equal(hash(join(external, 'nxvm32.exe')), prior.product.digest);
    assert.equal(hash(join(external, 'softpc32.dll')), prior.product.backend);
    return handoff(action, join('build', id), prior.git, params, {
        ...prior.media,
        'assets/binary/nxvm32.exe': prior.product.digest,
        'assets/binary/softpc32.dll': prior.product.backend
    });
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
    if (scope === 'publish') return stage('publish', publish);
    if (scope === 'levels' && names.length === 1 && names[0] === 'L0') {
        assert(owners.length > 1, 'No public packages selected');
        await build(true);
        const raw = await stage('inventory', inventory);
        await stage('tests', () => tests(plan(raw.tests, scope, names, owners), [], raw.tests));
        return assert.equal(await stage('recheck', inputs), report.inputs, 'Build inputs changed');
    }
    const { raw, published: reused } = await prepareTests(previous);
    if (reused && !previous && owners.length !== layers.length) await checkInner();
    const buildOnly = scope === 'build' || entry === 'package';
    const groups = plan(raw.tests, buildOnly ? 'full' : scope, names, report.owners);
    if (!buildOnly && groups.checks.length) {
        const changes = command('git', ['status', '--porcelain=v1', '--no-renames', '-z', '-uall', '--',
            ...inputRoots, 'docs', ':(icase)*.md']).split('\0').filter(Boolean).map(record => record.slice(3));
        const selected = selectChecks(groups.checks, changes,
            process.env.CI || process.env.SOFTPC_ALL_SELFTESTS === '1');
        report.omittedChecks = groups.checks.filter(name => !selected.includes(name));
        if (report.omittedChecks.length) console.log('Unchanged checks omitted:', report.omittedChecks);
        groups.checks = selected;
    }
    const published = reused ?? await stage('package', () => publishTests(tree, raw, run, report.owners, identity()));
    report.copied = published.copied ?? 0;
    if (scope === 'build') return;
    if (entry === 'package') {
        if (scope === 'all') await stage('publish', () => publish(destinations.slice(0, 1)));
        return;
    }
    console.log('Coverage:', report.owners.join(' -> '));
    if (delivery && operation !== 'test') await stage('publish', publish);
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
    if (report.stages) {
        report.wallSeconds = (Date.now() - started) / 1000;
        recordPerformance(report, phases, report.copied ?? 0);
        console.log('Performance', JSON.stringify(report.performance));
    }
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
