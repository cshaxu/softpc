import { productTest } from './coverage.mjs';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { existsSync, lstatSync, mkdirSync, readFileSync, realpathSync, renameSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';

const digest = bytes => createHash('sha256').update(bytes).digest('hex');

const absolute = path => resolve(path).replaceAll('\\', '/');

// Create one parent at a time. Never follow a junction while publishing.
function directory(path, create) {
    if (create && !existsSync(path)) mkdirSync(path);
    assert(lstatSync(path).isDirectory() && realpathSync.native(path) === resolve(path),
        'Invalid test package directory: ' + path);
}

// The same binary can back several unit and integration cases. Derive
// its destination from the build target path, never the first caller.
function relocate(tree, tests) {
    const prefix = absolute(tree) + '/';
    const sources = new Map();
    const selected = [];
    const raw = [];
    for (const test of tests) {
        const labels = test.properties.find(p => p.name === 'LABELS').value;
        if (!productTest(labels) || labels.includes('checks')) continue;
        raw.push(test);
        const command = test.command.map(arg => {
            const [define = ''] = arg.match(/^-D[^=]+=/) ?? [];
            const source = arg.slice(define.length).replaceAll('\\', '/');
            if (!source.startsWith(prefix) || !/\.(exe|dll)$/i.test(source) || define === '-DHOST=') return arg;
            const path = source.slice(prefix.length);
            const name = labels.includes('exe-nxvm') ? path.replace(/^test\/integration\/exe-nxvm\//, 'exe-nxvm/') :
                (path.startsWith('integration-') ? 'integration/' : 'app-softpc/') + path;
            assert(/^[\w-]+\/[\w.-]+\.(exe|dll)$/i.test(name), 'Invalid test path: ' + path);
            assert(!sources.has(name) || sources.get(name) === source, 'Duplicate test output: ' + name);
            sources.set(name, source);
            return define + absolute(join('assets/test', name));
        });
        selected.push({ ...test, command });
    }
    return { tests: selected, sources, raw };
}

function record(run, bytes, count, copied) {
    writeFileSync(join(run, 'test-package.json'), JSON.stringify({ digest: digest(bytes), count, copied }));
}

// Reuse only a graph that predates the test package for these exact inputs.
// An external configure, different Node binding or absent package needs configure.
export function currentGraph(tree, inputs) {
    const file = 'assets/test/manifest.json';
    const packageTime = lstatSync(file, { throwIfNoEntry: false })?.mtimeMs;
    if (!packageTime || !['CMakeCache.txt', 'build.ninja'].every(name =>
        lstatSync(join(tree, name), { throwIfNoEntry: false })?.mtimeMs < packageTime)) return false;
    try {
        const previous = JSON.parse(readFileSync(file, 'utf8')).inputs;
        return previous.startsWith(inputs + ':') && previous.endsWith(':' + process.execPath + ':' + process.version);
    } catch {
        return false;
    }
}

export function publishTests(tree, inventory, run, owners, inputs) {
    const { tests, sources, raw } = relocate(tree, inventory.tests);
    const files = {};
    let copied = 0;
    directory('assets', true);
    directory('assets/test', true);
    for (const dir of new Set([...sources.keys()].map(dirname))) directory(join('assets/test', dir), true);
    for (const [name, source] of sources) {
        const dest = join('assets/test', name);
        const bytes = readFileSync(source);
        files[name] = digest(bytes);
        if (existsSync(dest) && lstatSync(dest).isFile() && digest(readFileSync(dest)) === files[name]) continue;
        const staged = join(run, 'test-image.exe');
        writeFileSync(staged, bytes);
        assert.equal(digest(readFileSync(staged)), files[name], 'Staging failed: ' + name);
        renameSync(staged, dest);
        ++copied;
    }
    const bytes = JSON.stringify({ inputs, owners, tests: raw, files });
    const staged = join(run, 'manifest.json');
    writeFileSync(staged, bytes);
    renameSync(staged, 'assets/test/manifest.json');
    record(run, bytes, sources.size, copied);
    return { tests, copied };
}

export function loadTests(tree, run, owners, inputs, inventory) {
    directory('assets', false);
    directory('assets/test', false);
    const bytes = readFileSync('assets/test/manifest.json');
    const manifest = JSON.parse(bytes);
    assert.equal(manifest.inputs, inputs, 'Test package inputs changed');
    assert(owners.every(owner => manifest.owners.includes(owner)), 'Test package scope missing');
    const { tests, sources, raw } = relocate(tree, inventory.tests);
    assert.deepEqual(raw, manifest.tests, 'Test inventory changed');
    for (const dir of new Set([...sources.keys()].map(dirname))) directory(join('assets/test', dir), false);
    for (const [name, source] of sources) {
        const expected = manifest.files[name];
        assert(lstatSync(join('assets/test', name)).isFile(), 'Invalid test executable: ' + name);
        assert.equal(digest(readFileSync(source)), expected, 'Rebuilt test executable: ' + name);
        assert.equal(digest(readFileSync(join('assets/test', name))), expected, 'Stale test executable: ' + name);
    }
    record(run, bytes, sources.size, 0);
    return { tests };
}
