import assert from 'node:assert/strict';
import { existsSync, mkdirSync, mkdtempSync, rmSync, symlinkSync, unlinkSync, writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { join } from 'node:path';
import { cleanBuild } from '../Clean-Build.mjs';

const buildRoot = fileURLToPath(new URL('../../build/', import.meta.url));
mkdirSync(buildRoot, { recursive: true });
const root = mkdtempSync(join(buildRoot, 'softpc-cleanup-'));
const build = join(root, 'build');
const scratch = join(build, 'scratch with spaces');
const sentinel = join(build, 'first', 'sentinel');
const outside = join(root, 'outside');
const nested = join(build, 'second', "嵌套 [x] &' %TEMP% !^(a)");
const link = join(nested, 'link');
const protectedIni = join(build, 'output', 'softpc.ini');
const run = (...args) => cleanBuild(root, args, () => {});
const apply = ['--apply', '--quiescent'];

try {
    for (const directory of [scratch, outside, join(build, 'first'), nested,
        join(build, 'output'), join(build, '.ccache'), join(build, '.ninja')]) {
        mkdirSync(directory, { recursive: true });
    }
    for (const file of [sentinel, protectedIni, join(outside, 'keep')]) writeFileSync(file, 'keep');

    for (const unsafe of ['.ninja', '.CCACHE', '../assets', '.', '...', 'stale.',
        '.ninja/child', 'scratch with spaces']) assert.throws(() => run(...apply, unsafe), /exact/);
    for (const args of [['--apply', 'first'], ['--quiescent', 'first'], apply,
        ['--check', 'first'], ['--check', ...apply, 'first']])
        assert.throws(() => run(...args), /quiescent/);
    assert.ok(existsSync(sentinel));
    assert.throws(() => run('--check'), /residue|remain/);
    run('first');
    assert.ok(existsSync(sentinel));
    assert.throws(() => run(...apply, 'first', 'output'), /User configuration/);
    assert.ok(existsSync(protectedIni));

    assert.ok(existsSync(sentinel));
    const embeddedGit = join(nested, '.GiT');
    writeFileSync(embeddedGit, 'gitdir: elsewhere');
    assert.throws(() => run(...apply, 'first', 'second'), /Embedded Git/);
    assert.ok(existsSync(sentinel));
    unlinkSync(embeddedGit);

    const linkType = process.platform === 'win32' ? 'junction' : 'dir';
    for (let i = 0; i < 65; ++i) {
        const sibling = join(build, 'second', 'dir' + i);
        mkdirSync(sibling);
        writeFileSync(join(sibling, 'link'), 'ordinary');
    }
    writeFileSync(join(nested, 'ordinary'), 'keep');
    symlinkSync(outside, link, linkType);
    assert.throws(() => run('second'), /Reparse point/);
    assert.throws(() => run(...apply, 'first', 'second'), /Reparse point/);
    assert.ok(existsSync(sentinel));
    assert.ok(existsSync(join(outside, 'keep')));
    const top = join(build, 'third');
    symlinkSync(outside, top, linkType);
    assert.throws(() => run(...apply, 'first', 'third'), /Reparse point/);
    assert.ok(existsSync(sentinel));
    unlinkSync(link);
    run(...apply, 'first', 'second');
    assert.ok(!existsSync(join(build, 'first')) && !existsSync(join(build, 'second')));

    assert.ok(existsSync(join(outside, 'keep')));
    unlinkSync(top);

    rmSync(protectedIni);
    rmSync(scratch, { recursive: true });
    run(...apply, 'output');
    run('--check');

    rmSync(join(build, '.ccache'), { recursive: true });
    symlinkSync(outside, join(build, '.ccache'), linkType);
    assert.throws(() => run('--check'), /Reparse point/);
    unlinkSync(join(build, '.ccache'));
    rmSync(join(build, '.ninja'), { recursive: true });
    rmSync(build, { recursive: true });
    symlinkSync(outside, build, linkType);
    assert.throws(() => run(...apply, 'keep'), /Reparse point/);
    assert.ok(existsSync(join(outside, 'keep')));
    unlinkSync(build);
    console.log('Build cleanup safety: OK');
} finally {
    rmSync(root, { recursive: true });
}
