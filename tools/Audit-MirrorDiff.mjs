import { spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { lstatSync, readFileSync, readdirSync, realpathSync, writeFileSync } from 'node:fs';
import { dirname, join, relative, isAbsolute } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';
import { selectedBodies } from './mirror_projection.mjs';

const prefix = 'src/dll-softpc/softpc.new/';

function git(args, { allowDifference, ...options } = {}) {
    const result = spawnSync('git', args, { encoding: 'utf8', maxBuffer: 32 * 1024 * 1024, ...options });
    if (result.error) throw result.error;
    if (result.status !== 0 && !(allowDifference && result.status === 1))
        throw new Error('Git failed: ' + args.join(' ') + '\n' + result.stderr.toString().trim());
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

function diffText(original, current, context, ignoreTrailing, encoding) {
    const args = ['-c', 'core.autocrlf=false', '-c', 'core.safecrlf=false',
        'diff', '--no-index', '--no-ext-diff', '--no-textconv', '--no-color', '--no-renames', '--unified=' + context];
    if (ignoreTrailing) args.push('--ignore-space-at-eol');
    return git([...args, '--', original, current], { allowDifference: true, encoding });
}

function compareDiff(original, current, ignoreTrailing, context = 3) {
    const counts = { added: 0, deleted: 0, hunks: [] };
    for (const line of diffText(original, current, context, ignoreTrailing, 'utf8').split('\n')) {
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

function mirrorPaths(repo) {
    return git(['-C', repo, 'ls-files', '-z', '--', prefix]).split('\0').filter(Boolean);
}

function templatePaths(left, right) {
    return [...new Set([...originalFiles(left), ...originalFiles(right)])].sort();
}

function templateAudit(repo, peer) {
    const base = 'src/dll-softpc/cvidc';
    const files = root => [...originalFiles(root)].sort();
    const original = join(repo, base, 'old');
    const current = join(repo, base, 'new');
    let reference = original;
    if (peer) {
        const other = join(peer, 'src/mvdm-templates/original/cvidc');
        const paths = files(original);
        if (JSON.stringify(paths) !== JSON.stringify(files(other)) ||
            paths.some(path => !readFileSync(join(original, path)).equals(readFileSync(join(other, path)))))
            throw new Error('Different original templates');
        const renderer = 'tools/mvdm-templates/render.cmake';
        if (!readFileSync(join(repo, renderer)).equals(readFileSync(join(peer, renderer))))
            throw new Error('Different renderer');
        reference = join(peer, 'src/mvdm-templates/new/cvidc');
    }
    const total = { added: 0, deleted: 0, U0: 0, U3: 0 };
    const paths = templatePaths(reference, current);
    const rows = paths.map(path => {
        const left = join(reference, path), right = join(current, path);
        const a = readPeer(left), b = readPeer(right);
        const row = { path: 'cvidc/' + path, added: 0, deleted: 0, U0: 0, U3: 0 };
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
    const paths = mirrorPaths(repo);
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

function selectedAudit(repo, originalRepo, work) {
    const revision = 'a2f6d7c93aa4f11efc51147566d5961c59a8ef89';
    const root = realpathSync(join(repo, 'build'));
    const scratch = realpathSync(work);
    const inside = relative(root, scratch);
    if (!inside || inside.startsWith('..') || isAbsolute(inside) ||
        ['.ninja', '.ccache'].includes(inside.split(/[\\/]/)[0]))
        throw new Error('Use an existing disposable directory under build');
    const paths = mirrorPaths(repo);
    const identities = paths.map(path => revision + ':Source/XPSP1/NT/base/mvdm/softpc.new/' + path.slice(prefix.length));
    const batch = git(['-C', originalRepo, 'cat-file', '--batch'], {
        input: identities.join('\n') + '\n', encoding: null, maxBuffer: 64 * 1024 * 1024
    });
    let offset = 0;
    const files = [], conditions = [], left = join(scratch, 'mirror-original'), right = join(scratch, 'mirror-current');
    function compare(path, original, current, projection = null, blob = null) {
        for (const change of projection?.conditions ?? []) conditions.push({ path, ...change });
        const a = projection ? Buffer.from(projection.original, 'latin1') : original;
        const b = projection ? Buffer.from(projection.current, 'latin1') : current;
        const row = { path, original_blob: blob, original_sha256: hash(original),
            current_sha256: hash(current), added: 0, deleted: 0, U3: 0, points: [] };
        if (!a.equals(b)) {
            writeFileSync(left, a); writeFileSync(right, b);
            const diff = diffText(left, right, 0, false, 'latin1');
            for (const hunk of diff.split(/(?=^@@ )/m).slice(1)) {
                const match = /^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@[^\n]*\n/.exec(hunk);
                if (!match) throw new Error('Invalid hunk: ' + path);
                const [old, oldCount, next, newCount] = match.slice(1).map(x => x === undefined ? 1 : Number(x));
                const body = hunk.slice(match[0].length).split('\n');
                const deleted = body.filter(x => x.startsWith('-')).map(x => x.slice(1));
                const added = body.filter(x => x.startsWith('+')).map(x => x.slice(1));
                row.points.push({ id: row.points.length + 1, old, old_count: oldCount, new: next,
                    new_count: newCount, anchor: projection && next ? projection.currentLines[next - 1] + Number(!newCount) : next,
                    deleted, added });
                row.added += added.length; row.deleted += deleted.length;
            }
            row.U3 = compareDiff(left, right, false).hunks.length;
            if (!row.points.length) throw new Error('Uncounted byte difference: ' + path);
        }
        files.push(row);
    }
    for (const path of paths) {
        const end = batch.indexOf(10, offset);
        const header = batch.subarray(offset, end).toString().split(' ');
        if (header[1] !== 'blob') throw new Error('Missing pinned blob: ' + path);
        const size = Number(header[2]);
        const original = batch.subarray(end + 1, end + 1 + size);
        offset = end + size + 2;
        const current = readFileSync(join(repo, path));
        compare(path.slice(prefix.length), original, current,
            selectedBodies(original.toString('latin1'), current.toString('latin1')), header[0]);
    }
    const base = join(repo, 'src/dll-softpc/cvidc');
    const units = templatePaths(join(base, 'old'), join(base, 'new'));
    for (const path of units) compare('templates/cvidc/' + path,
        readPeer(join(base, 'old', path)) ?? Buffer.alloc(0), readPeer(join(base, 'new', path)) ?? Buffer.alloc(0));
    const totals = { paths: files.length, different: 0, U0: 0, U3: 0, added: 0, deleted: 0 };
    for (const row of files) {
        totals.different += Number(row.points.length > 0); totals.U0 += row.points.length;
        for (const key of ['U3', 'added', 'deleted']) totals[key] += row[key];
    }
    return { revision, totals, conditions, rows: files };
}

try {
    const { values } = parseArgs({ options: {
        'original-root': { type: 'string' },
        templates: { type: 'boolean' },
        'peer-root': { type: 'string' },
        'selected-original-repository': { type: 'string' },
        work: { type: 'string' },
        'repository-root': { type: 'string', default: dirname(dirname(fileURLToPath(import.meta.url))) }
    } });
    const repo = realpathSync(values['repository-root']);
    if (values['selected-original-repository']) {
        if (!values.work) throw new Error('Selected audit requires --work <disposable build directory>');
        console.log(JSON.stringify(selectedAudit(repo, values['selected-original-repository'], values.work), null, 2));
    } else if (values.templates || values['peer-root'])
        console.log(JSON.stringify(templateAudit(repo, values['peer-root']), null, 2));
    else if (values['original-root'])
        console.log(JSON.stringify(audit(repo, realpathSync(values['original-root'])), null, 2));
    else throw new Error('Supply --templates, --peer-root <repository> or --original-root <directory>');
} catch (error) {
    console.error(error.message);
    process.exitCode = 1;
}
