import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import fs from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '../..');
const [built, generator] = process.argv.slice(2);
const templates = 'src/dll-softpc/cvidc';
const renderer = 'tools/mvdm-templates/render.cmake';
const read = fs.readFileSync;
const sha = bytes => createHash('sha256').update(bytes).digest('hex');
const rows = read(join(root, 'docs/etc/evidence/softpc/m9-t101-s15-units.tsv'), 'utf8')
    .trimEnd().split('\n').slice(1).map(row => row.split('\t'));
const names = rows.map(row => row[0]);
assert.equal(new Set(names).size, 34);

// NTVDM64 ee92789c2. Keep the original cvidc/ hash namespace. Pin all original paths, bytes and the exact renderer offline.
const original = join(root, templates, 'old');
const tree = createHash('sha256');
for (const path of fs.readdirSync(original, { recursive: true }).sort()) {
    if (fs.statSync(join(original, path)).isFile())
        tree.update('cvidc/' + path.replaceAll('\\', '/') + '\0').update(sha(read(join(original, path))), 'hex');
}
assert.equal(tree.digest('hex'), '39f529a1d6e9ec80e1ee0bbb98789e06d40d0839836caf9e18b30325ffdad557');
assert.equal(sha(read(join(root, renderer))), '76e484679f94a9ee2d644d0570ac06510bcfe9a7f6ffa6a8a22d420b6e9e4b6c');

function cmake(args, failure) {
    const result = spawnSync('cmake', args, { encoding: 'utf8', cwd: root });
    if (result.error) throw result.error;
    const log = result.stdout + result.stderr;
    if (failure) {
        assert.notEqual(result.status, 0, log);
        assert.match(log, failure);
    } else assert.equal(result.status, 0, log);
}

function verify(dir, column) {
    assert.deepEqual(fs.readdirSync(dir).filter(x => x.endsWith('.c')).sort(), names);
    for (const row of rows) {
        const bytes = read(join(dir, row[0]));
        assert(!bytes.includes(13), row[0] + ' must use LF');
        const digest = column === 1 ? createHash('sha1').update('blob ' + bytes.length + '\0')
            .update(bytes).digest('hex') : sha(bytes);
        assert.equal(digest, row[column], row[0]);
    }
}

const fixture = fs.mkdtempSync(join(dirname(built), 'cvid-test-'));
try {
    verify(built, 2);
    const xp = join(fixture, 'original');
    cmake(['-DINPUT=' + original, '-DOUTPUT=' + xp, '-P', renderer]);
    verify(xp, 1);

    const actual = join(fixture, 'actual');
    cmake(['-DINPUT=' + join(root, templates, 'new'), '-DOUTPUT=' + actual, '-P', renderer]);
    verify(actual, 2);

    // Drive the real build rule with disposable inputs for destructive probes.
    const input = join(fixture, templates, 'new');
    const sample = 'sevid016.c';
    const unit = join(input, sample + '.in');
    const fragment = join(input, 'probe.tpl');
    const rule = join(root, 'tools/cvid_sources.cmake').replaceAll('\\', '/');
    fs.mkdirSync(input, { recursive: true });
    const body = '@probe()@\n';
    const value = '/* initial */\n';
    for (const name of names) fs.writeFileSync(join(input, name + '.in'), body);
    fs.writeFileSync(fragment, value);
    fs.writeFileSync(join(fixture, 'CMakeLists.txt'),
        'cmake_minimum_required(VERSION 3.23)\nproject(roundtrip NONE)\ninclude("' + rule + '")\n');
    const build = join(fixture, 'build');
    const output = join(build, 'generated/cvidc');
    const file = join(output, sample);
    const verifyProbes = () => {
        for (const name of names) assert.equal(read(join(output, name), 'utf8'), value);
    };
    const compile = failure => cmake(['--build', build, '--target', 'dll-softpc-cvid-sources'], failure);
    cmake(['-S', fixture, '-B', build, '-G', generator]);
    compile();
    verifyProbes();
    const times = () => names.map(name => fs.statSync(join(output, name)).mtimeMs);
    const before = times();
    compile();
    assert.deepEqual(times(), before);
    fs.unlinkSync(file);
    compile();
    verifyProbes();
    fs.appendFileSync(unit, '/* probe */\n');
    compile();
    assert.match(read(file, 'utf8'), /\/\* probe \*\/\s*$/);
    fs.writeFileSync(unit, body);
    compile();
    verifyProbes();
    fs.appendFileSync(unit, '@unknown()@\n');
    compile(/Unresolved template/);
    fs.writeFileSync(unit, body);
    fs.unlinkSync(fragment);
    compile(/Incomplete template directory/);
    fs.writeFileSync(fragment, value);
    compile();
    verifyProbes();
    fs.unlinkSync(unit);
    compile(/Expected 34 C-VID/);
    console.log('C-VID XP, LF compiler inputs, regeneration, cache and negative controls passed');
} finally {
    fs.rmSync(fixture, { recursive: true, force: true });
}
