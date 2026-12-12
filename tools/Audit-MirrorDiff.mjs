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

function compareDiff(original, current, ignoreTrailing, context = 3) {
    const counts = { added: 0, deleted: 0, hunks: [] };
    const args = ['-c', 'core.autocrlf=false', '-c', 'core.safecrlf=false',
        'diff', '--no-index', '--no-ext-diff', '--no-textconv', '--no-color', '--no-renames', '--unified=' + context];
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

function* originalFiles(root, relative = '') {
    for (const name of readdirSync(join(root, relative)).sort()) {
        const next = relative ? relative + '/' + name : name;
        if (lstatSync(join(root, next)).isDirectory()) yield* originalFiles(root, next);
        else yield next;
    }
}

function templateAudit(repo, peer) {
    const base = 'src/mvdm-templates';
    const files = root => [...originalFiles(root)].sort();
    const original = join(repo, base, 'original');
    const current = join(repo, base, 'new');
    let reference = original;
    if (peer) {
        const other = join(peer, base, 'original');
        const paths = files(original);
        if (JSON.stringify(paths) !== JSON.stringify(files(other)) ||
            paths.some(path => !readFileSync(join(original, path)).equals(readFileSync(join(other, path)))))
            throw new Error('Different original templates');
        const renderer = 'tools/mvdm-templates/render.cmake';
        if (!readFileSync(join(repo, renderer)).equals(readFileSync(join(peer, renderer))))
            throw new Error('Different renderer');
        reference = join(peer, base, 'new');
    }
    const total = { added: 0, deleted: 0, U0: 0, U3: 0 };
    const paths = [...new Set([...files(reference), ...files(current)])].sort();
    const rows = paths.map(path => {
        const left = join(reference, path), right = join(current, path);
        const a = readPeer(left), b = readPeer(right);
        const row = { path, added: 0, deleted: 0, U0: 0, U3: 0 };
        if (!a || !b) {
            const bytes = a ?? b;
            const lines = bytes.toString('latin1').split('\n').length - Number(!bytes.length || bytes.at(-1) === 10);
            row[a ? 'deleted' : 'added'] = lines;
            row.U0 = row.U3 = Number(lines > 0);
            row.change = a ? 'deleted' : 'added';
        } else if (!a.equals(b)) {
            const delta = compareDiff(left, right, false, 0);
            row.added = delta.added;
            row.deleted = delta.deleted;
            row.U0 = delta.hunks.length;
            row.U3 = compareDiff(left, right, false).hunks.length;
            if (!row.U0) throw new Error('Byte difference lost: ' + path);
            row.change = 'modified';
        }
        for (const key of Object.keys(total)) total[key] += row[key];
        return row;
    });
    return { baseline: peer ? 'peer/new' : 'original', total, rows };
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
            raw: compare(false),
            ignore_trailing_whitespace: compare(true)
        };
    });
    const retained = new Set(files.map(row => row.path));
    const templates = templateAudit(repo);
    for (const row of templates.rows)
        if (row.path.endsWith('.c.in')) retained.add('base/' + row.path.slice(0, -3));
    return {
        git_version: git(['--version']).trim(),
        repository_revision: git(['-C', repo, 'rev-parse', 'HEAD']).trim(),
        original_revision: git(['-C', originalRoot, 'rev-parse', 'HEAD']).trim(),
        templates,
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
        templates: { type: 'boolean' },
        'peer-root': { type: 'string' },
        'repository-root': { type: 'string', default: dirname(dirname(fileURLToPath(import.meta.url))) }
    } });
    const repo = realpathSync(values['repository-root']);
    if (values.templates || values['peer-root'])
        console.log(JSON.stringify(templateAudit(repo, values['peer-root']), null, 2));
    else if (values['original-root'])
        console.log(JSON.stringify(audit(repo, realpathSync(values['original-root'])), null, 2));
    else throw new Error('Supply --templates, --peer-root <repository> or --original-root <directory>');
} catch (error) {
    console.error(error.message);
    process.exitCode = 1;
}
