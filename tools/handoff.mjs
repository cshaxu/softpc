import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';

const git = (...args) => execFileSync('git', ['--literal-pathspecs', ...args],
    { encoding: 'utf8', maxBuffer: 32 << 20 }).trimEnd();

export const inputRoots = ['src', 'test', 'tools', 'CMakeLists.txt', 'CMakePresets.json'];

export function staged(paths) {
    assert(paths.length, 'List the task files explicitly');
    const files = git('diff', '--cached', '--name-only', '--no-renames', '-z').split('\0').filter(Boolean);
    assert.deepEqual(files.sort(), [...paths].sort(), 'Review the exact index, including deletions');
    const omitted = git('ls-files', '-mo', '--exclude-standard', '-z', '--', ...inputRoots);
    assert(!omitted, 'Unstaged build inputs: ' + omitted.split('\0').filter(Boolean).join(', '));
    git('diff', '--exit-code', '--quiet', '--', ...paths);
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

export function handoff(operation, directory, base, args) {
    const file = join(directory, 'review.json');
    if (operation === 'review') {
        assert.equal(git('rev-parse', 'HEAD'), base);
        const tree = staged(args);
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
    assert.equal(staged(paths), tree, 'Index changed since review');
    console.log(git('commit', '-m', args[1]));
    assert.equal(git('rev-parse', 'HEAD^{tree}'), tree);
    const commit = git('rev-parse', 'HEAD');
    console.log('Local commit', commit);
    return commit;
}
