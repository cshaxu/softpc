import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { execFileSync } from 'node:child_process';
import { readFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';

const git = (...args) => execFileSync('git', ['--literal-pathspecs', ...args],
    { encoding: 'utf8', maxBuffer: 32 << 20 }).trimEnd();

export const inputRoots = ['src', 'test', 'tools', 'cmake', 'CMakeLists.txt', 'CMakePresets.json'];

// Both restart and package variants use the fixed image from the App test build.
export function mediaInputs(integration) {
    return integration.some(name =>
        /^integration\/app-softpc\/(runtime_restart_boot_smoke|package_smoke)$/.test(name))
        ? ['assets/media/win31_en_installed.img'] : [];
}

// Binary files use raw Git blob bytes. Check both identities from one read.
function verifyBinaries(binary, index) {
    for (const [path, digest] of Object.entries(binary)) {
        const bytes = readFileSync(path);
        assert.equal(createHash('sha256').update(bytes).digest('hex'), digest, 'Qualified file changed: ' + path);
        if (index) {
            const oid = index.shift();
            const hash = createHash(oid.length === 40 ? 'sha1' : 'sha256');
            assert.equal(hash.update('blob ' + bytes.length + '\0').update(bytes).digest('hex'), oid, 'Index differs: ' + path);
        }
    }
}

export function staged(paths, binary) {
    assert(paths.length, 'List the task files explicitly');
    const files = git('diff', '--cached', '--name-only', '--no-renames', '-z').split('\0').filter(Boolean);
    assert.deepEqual(files.sort(), [...paths].sort(), 'Review the exact index, including deletions');
    const omitted = git('ls-files', '-mo', '--exclude-standard', '-z', '--', ...inputRoots);
    assert(!omitted, 'Unstaged build inputs: ' + omitted.split('\0').filter(Boolean).join(', '));
    const ini = 'assets/binary/nxvm.ini';
    const [iniId, ...index] = git('rev-parse', ':' + ini, ...Object.keys(binary).map(path => ':' + path)).split('\n');
    verifyBinaries(binary, index);
    // Only the INI requires Git checkout conversion.
    assert.equal(git('hash-object', '--', ini), iniId, 'Index differs: ' + ini);
    const unstaged = new Set(git('diff', '--name-only', '--no-renames', '-z').split('\0'));
    for (const path of paths) assert(!unstaged.has(path), 'Unstaged change in ' + path);
    git('diff', '--cached', '--check');
    return git('write-tree');
}

function push(commit, base, tree) {
    assert.equal(git('log', '-1', '--no-show-signature', '--format=%H %P %T', 'HEAD'),
        [commit, base, tree].join(' '), 'Unexpected commit, parent or tree');
    const ref = git('symbolic-ref', 'HEAD');
    const remote = () => git('ls-remote', '--exit-code', 'origin', ref).split('\t')[0];
    assert.equal(remote(), base, 'Remote moved');
    git('push', 'origin', commit + ':' + ref);
    assert.equal(remote(), commit);
    console.log('Verified remote', ref, commit);
}

export function handoff(operation, directory, base, args, binary) {
    const file = join(directory, 'review.json');
    if (operation === 'review') {
        // Long renames exceed the Windows command line limit. Read the same explicit path list.
        if (args.length === 2 && args[0] === '--paths') args = JSON.parse(readFileSync(args[1], 'utf8'));
        assert.equal(git('rev-parse', 'HEAD'), base);
        const tree = staged(args, binary);
        console.log(git('diff', '--cached', '--no-ext-diff', '--no-textconv'));
        writeFileSync(file, JSON.stringify({ tree, paths: args }));
        console.log('Review before committing tree', tree);
        return;
    }
    const { tree, paths } = JSON.parse(readFileSync(file));
    if (operation === 'push') {
        assert.equal(args.length, 1);
        verifyBinaries(binary);
        return push(args[0], base, tree);
    }
    assert.equal(git('rev-parse', 'HEAD'), base);
    assert(args.length === 2 && args[1].trim() && args[0] === tree, 'Supply reviewed tree and message');
    assert.equal(staged(paths, binary), tree, 'Index changed since review');
    console.log(git('commit', '-m', args[1]));
    assert.equal(git('rev-parse', 'HEAD^{tree}'), tree);
    const commit = git('rev-parse', 'HEAD');
    console.log('Local commit', commit);
    return commit;
}
