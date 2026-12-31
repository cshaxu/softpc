import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';

const git = (...args) => execFileSync('git', ['--literal-pathspecs', ...args],
    { encoding: 'utf8', maxBuffer: 32 << 20 }).trimEnd();

export const inputRoots = ['src', 'test', 'tools', 'cmake', 'CMakeLists.txt', 'CMakePresets.json'];

// Both restart and package variants use the fixed image from the App test build.
export function mediaInputs(integration) {
    return integration.some(name =>
        /^integration\/dll-softpc\/(runtime_restart_boot_smoke|package_smoke)(\/|$)/.test(name))
        ? ['assets/media/win31_en_installed.img'] : [];
}

export function staged(paths, media) {
    assert(paths.length, 'List the task files explicitly');
    const files = git('diff', '--cached', '--name-only', '--no-renames', '-z').split('\0').filter(Boolean);
    assert.deepEqual(files.sort(), [...paths].sort(), 'Review the exact index, including deletions');
    const omitted = git('ls-files', '-mo', '--exclude-standard', '-z', '--', ...inputRoots);
    assert(!omitted, 'Unstaged build inputs: ' + omitted.split('\0').filter(Boolean).join(', '));
    // Package and fixture bytes must match the verified working files. Only the
    // user INI has checkout conversion, so compare its canonical Git spelling.
    const binary = ['assets/binary/nxvm32.exe', 'assets/binary/softpc32.dll', ...media];
    const ini = 'assets/binary/nxvm.ini';
    assert.equal(git('rev-parse', ...binary.map(path => ':' + path), ':' + ini),
        git('hash-object', '--no-filters', '--', ...binary) + '\n' + git('hash-object', '--', ini),
        'Index differs from the qualified package, media or user INI');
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

export function handoff(operation, directory, base, args, media) {
    const file = join(directory, 'review.json');
    if (operation === 'review') {
        // Long renames exceed the Windows command line limit. Read the same explicit path list.
        if (args.length === 2 && args[0] === '--paths') args = JSON.parse(readFileSync(args[1], 'utf8'));
        assert.equal(git('rev-parse', 'HEAD'), base);
        const tree = staged(args, media);
        console.log(git('diff', '--cached', '--no-ext-diff', '--no-textconv'));
        writeFileSync(file, JSON.stringify({ tree, paths: args }));
        console.log('Review before committing tree', tree);
        return;
    }
    const { tree, paths } = JSON.parse(readFileSync(file));
    if (operation === 'push') {
        assert.equal(args.length, 1);
        return push(args[0], base, tree);
    }
    assert.equal(git('rev-parse', 'HEAD'), base);
    assert(args.length === 2 && args[1].trim() && args[0] === tree, 'Supply reviewed tree and message');
    assert.equal(staged(paths, media), tree, 'Index changed since review');
    console.log(git('commit', '-m', args[1]));
    assert.equal(git('rev-parse', 'HEAD^{tree}'), tree);
    const commit = git('rev-parse', 'HEAD');
    console.log('Local commit', commit);
    return commit;
}
