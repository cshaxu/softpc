import { spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { lstatSync, readFileSync, readdirSync, realpathSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';

const prefix = 'src/app-softpc/softpc.new/';

function git(args, allowDifference = false) {
    const result = spawnSync('git', args, { encoding: 'utf8', maxBuffer: 32 * 1024 * 1024 });
    if (result.error) throw result.error;
    if (result.status !== 0 && !(allowDifference && result.status === 1))
        throw new Error('Git failed: ' + args.join(' ') + '\n' + result.stderr.trim());
    return result.stdout;
}

function readPeer(file) {
    try {
        return readFileSync(file);
    } catch (error) {
        if (error.code !== 'ENOENT') throw error;
        return null;
    }
}

function hash(bytes) {
    return createHash('sha256').update(bytes).digest('hex').toUpperCase();
}

function compareDiff(original, current, ignoreTrailing) {
    const counts = { added: 0, deleted: 0, hunks: [] };
    const args = ['-c', 'core.autocrlf=false', '-c', 'core.safecrlf=false',
        'diff', '--no-index', '--no-ext-diff', '--no-textconv', '--no-color', '--unified=3'];
    if (ignoreTrailing) args.push('--ignore-space-at-eol');
    for (const line of git([...args, '--', original, current], true).split('\n')) {
        if (line.startsWith('Binary files ')) throw new Error('Binary difference: ' + current);
        if (line.startsWith('@@ ')) counts.hunks.push(line);
        else if (counts.hunks.length) {
            if (line.startsWith('+')) ++counts.added;
            if (line.startsWith('-')) ++counts.deleted;
        }
    }
    return counts;
}

// A research comparison only. It never changes the raw diff or either tree.
function rulePatternsMatch(original, current, relative) {
    const originalText = original.toString('latin1').replace(/\s/g, '');
    let text = current.toString('latin1')
        .replace(/^#include "gdp_rule_access.h"[^\r\n]*[\r\n]+/gm, '')
        .replace(/\/\* DIVERGENCE\(MVDM-HOST-DIV-123\).*?\*\//gs, '')
        .replace(/\s/g, '')
        .replace(/\((I[A-Z0-9]+)\*\)softpc_gdp_rule_slot\(\(void\*\)r1,(\d+)u,sizeof\(\1\)\)/g, '($1*)(r1+$2)')
        .replace(/\((I[A-Z0-9]+)\*\)softpc_gdp_rule_slot\(\(void\*\)r1,\(unsignedint\)\(\*\(\(IHPE\*\)&\((r\d+)\)\)\),sizeof\(\1\)\)/g,
            '($1*)((*((IHPE*)&(r1)))+*((IHPE*)&($2)))')
        .replace(/\((I[A-Z0-9]+)\*\)softpc_gdp_rule_address\(\(void\*\)r1,\(uintptr_t\)\(\*\(\(IHPE\*\)&\((r\d+)\)\)\),sizeof\(\1\)\)/g,
            '($1*)(*((IHPE*)&($2)))')
        .replace(/calloc\((\d+)u,sizeof\(IUH\)\)/g, (_, count) => 'malloc(' + Number(count) * 4 + ')');
    if (/sevid0(19|20)\.c$/.test(relative)) text = text.replaceAll('((IUH)1<<', '(1<<');
    return originalText === text;
}

function* originalFiles(root, relative = '') {
    for (const name of readdirSync(join(root, relative)).sort()) {
        const next = relative ? relative + '/' + name : name;
        if (lstatSync(join(root, next)).isDirectory()) yield* originalFiles(root, next);
        else yield next;
    }
}

function audit(repo, originalRoot) {
    const paths = git(['-C', repo, 'ls-files', '-z', '--', prefix]).split('\0').filter(Boolean);
    const files = paths.map(path => {
        const relative = path.slice(prefix.length);
        const current = join(repo, path);
        const original = join(originalRoot, relative);
        const currentBytes = readFileSync(current);
        const originalBytes = readPeer(original);
        const currentHash = hash(currentBytes);
        const originalHash = originalBytes === null ? null : hash(originalBytes);
        const same = currentHash === originalHash;
        const compare = ignore => originalHash && !same ? compareDiff(original, current, ignore) :
            { added: 0, deleted: 0, hunks: [] };
        return {
            path: relative,
            current_sha256: currentHash,
            original_sha256: originalHash,
            same_bytes: same,
            rule_patterns_match: originalBytes !== null && /^base\/cvidc\/(sevid\d{3}|sinit\d{3})\.c$/.test(relative) ?
                rulePatternsMatch(originalBytes, currentBytes, relative) : null,
            raw: compare(false),
            ignore_trailing_whitespace: compare(true)
        };
    });
    const retained = new Set(files.map(row => row.path));
    return {
        git_version: git(['--version']).trim(),
        repository_revision: git(['-C', repo, 'rev-parse', 'HEAD']).trim(),
        original_revision: git(['-C', originalRoot, 'rev-parse', 'HEAD']).trim(),
        retained_count: files.length,
        same_bytes_count: files.filter(row => row.same_bytes).length,
        no_peer_count: files.filter(row => !row.original_sha256).length,
        not_selected: [...originalFiles(originalRoot)].filter(path => !retained.has(path)),
        files
    };
}

try {
    const { values } = parseArgs({ options: {
        'original-root': { type: 'string' },
        'repository-root': { type: 'string', default: dirname(dirname(fileURLToPath(import.meta.url))) }
    } });
    if (!values['original-root'])
        throw new Error('Usage: node tools/Audit-MirrorDiff.mjs --original-root <directory> [--repository-root <directory>]');
    console.log(JSON.stringify(audit(realpathSync(values['repository-root']),
        realpathSync(values['original-root'])), null, 2));
} catch (error) {
    console.error(error.message);
    process.exitCode = 1;
}
