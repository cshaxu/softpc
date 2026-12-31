import { productTest } from './coverage.mjs';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { existsSync, lstatSync, mkdirSync, readFileSync, realpathSync, renameSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';

const digest = bytes => createHash('sha256').update(bytes).digest('hex');

// Use the same bytes for the compiler literal proof and the build digests.
export function buildTimestamp(object, image, compiled, stamp) {
    assert(compiled >= stamp, 'Build timestamp object was not refreshed');
    const date = new Date(compiled);
    const month = date.toDateString().split(' ')[1];
    const prefix = month + ' ' + String(date.getDate()).padStart(2) + ' ' + date.getFullYear();
    const values = object.toString('latin1').match(/[ -~]+/g)?.filter(s =>
        s.startsWith(prefix) && /^ [0-9]{2}:[0-9]{2}:[0-9]{2}$/.test(s.slice(prefix.length)));
    assert.equal(values?.length, 1, 'Missing or stale compiler timestamp');
    assert(image.includes(values[0] + '\0'), 'Missing build timestamp in image');
    return values[0];
}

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
    for (const test of tests) {
        const labels = test.properties.find(p => p.name === 'LABELS').value;
        if (!productTest(labels) || labels.includes('checks')) continue;
        const command = test.command.map(arg => {
            const [define = ''] = arg.match(/^-D[^=]+=/) ?? [];
            const source = arg.slice(define.length).replaceAll('\\', '/');
            if (!source.startsWith(prefix) || !/\.(exe|dll)$/i.test(source) || define === '-DHOST=') return arg;
            const path = source.slice(prefix.length);
            const name = labels.includes('host') ? path.replace(/^test\/exe-nxvm\//, 'exe-nxvm/') :
                (path.startsWith('integration-') ? 'integration/' : 'dll-softpc/') + path;
            assert(/^[\w-]+\/[\w.-]+\.(exe|dll)$/i.test(name), 'Invalid test path: ' + path);
            assert(!sources.has(name) || sources.get(name) === source, 'Duplicate test output: ' + name);
            sources.set(name, source);
            return define + absolute(join('assets/test', name));
        });
        selected.push({ ...test, command });
    }
    return { tests: selected, sources };
}

function record(run, bytes, count, copied) {
    writeFileSync(join(run, 'test-package.json'), JSON.stringify({ digest: digest(bytes), count, copied }));
}

export function publishTests(tree, inventory, run, owners, inputs) {
    const { tests, sources } = relocate(tree, inventory.tests);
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
    const names = new Set(tests.map(t => t.name));
    const raw = inventory.tests.filter(t => names.has(t.name));
    const bytes = JSON.stringify({ inputs, owners, tests: raw, files });
    const staged = join(run, 'manifest.json');
    writeFileSync(staged, bytes);
    renameSync(staged, 'assets/test/manifest.json');
    record(run, bytes, sources.size, copied);
    return { tests };
}

export function loadTests(tree, run, owners, inputs, inventory) {
    directory('assets', false);
    directory('assets/test', false);
    const bytes = readFileSync('assets/test/manifest.json');
    const manifest = JSON.parse(bytes);
    assert.equal(manifest.inputs, inputs, 'Test package inputs changed');
    assert(owners.every(owner => manifest.owners.includes(owner)), 'Test package scope missing');
    const { tests, sources } = relocate(tree, inventory.tests);
    assert.deepEqual(tests, relocate(tree, manifest.tests).tests, 'Test inventory changed');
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
