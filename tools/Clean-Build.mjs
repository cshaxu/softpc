import { spawnSync } from 'node:child_process';
import { lstatSync, readdirSync, rmSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';

const caches = new Set(['.ccache', '.ninja']);
const windows = process.platform === 'win32';

// Expand paths as data after cmd parsing. Only numeric indices enter the command.
// A colon cannot be a Windows file name. Require one completed listing per directory.
function windowsListings(directories) {
    const env = { ...process.env, DIRCMD: '' };
    directories.forEach((path, i) => { env['SOFTPC_DIR_' + i] = path; });
    const command = 'for /l %i in (0,1,' + (directories.length - 1) +
        ') do @if defined SOFTPC_DIR_%i (dir /a:-l /b "!SOFTPC_DIR_%i!\\*" && echo :)';
    const result = spawnSync(process.env.ComSpec || 'cmd.exe', ['/d', '/u', '/e:on', '/v:on', '/c', command],
        { env, encoding: 'utf16le', windowsHide: true, windowsVerbatimArguments: true,
            maxBuffer: directories.length * 1024 * 1024 });
    if (result.error) throw result.error;
    const listings = result.stdout.split(/^:\r?\n/m);
    if (result.status !== 0 || listings.pop() !== '' || listings.length !== directories.length)
        throw new Error('Reparse point or unverifiable listing: ' + directories.join(', '));
    return listings.map(list => new Set(list.split(/\r?\n/)));
}

function directoryEntries(...directories) {
    const groups = directories.map(path => ({ path, names: readdirSync(path) }))
        .filter(group => group.names.length);
    const plain = windows && groups.length ? windowsListings(groups.map(group => group.path)) : [];
    return groups.flatMap(({ path, names }, i) => names.map(name => ({
        path: join(path, name), name,
        reparse: windows ? !plain[i].has(name) : lstatSync(join(path, name)).isSymbolicLink()
    })));
}

function requirePlain(entry) {
    if (entry.reparse) throw new Error('Reparse point or unverifiable entry: ' + entry.path);
}

function preflight(entries) {
    const children = [];
    for (const entry of entries) {
        requirePlain(entry);
        if (entry.name.toLowerCase() === '.git') throw new Error('Embedded Git data: ' + entry.path);
        if (lstatSync(entry.path).isDirectory()) children.push(entry.path);
    }
    const batch = 64;
    for (let i = 0; i < children.length; i += batch)
        preflight(directoryEntries(...children.slice(i, i + batch)));
}

function parseOptions(args) {
    const flags = new Set();
    const names = [];
    for (const arg of args) {
        if (['--apply', '--quiescent', '--check'].includes(arg)) flags.add(arg);
        else {
            if (!/^[a-zA-Z0-9_.-]+$/.test(arg) || arg.endsWith('.') || caches.has(arg.toLowerCase()))
                throw new Error('Only exact disposable build-child names are allowed: ' + arg);
            names.push(arg);
        }
    }
    const apply = flags.has('--apply');
    const check = flags.has('--check');
    if (apply !== flags.has('--quiescent') || (apply && !names.length) ||
        (check && (names.length || apply)))
        throw new Error('Use --check, exact child names for preview, or --apply --quiescent with exact names');
    return { names, apply, check };
}

function selectTargets(disposable, names) {
    const key = windows ? name => name.toLowerCase() : name => name;
    const targets = [];
    for (const name of new Set(names.map(key))) {
        const matches = disposable.filter(entry => key(entry.name) === name);
        if (matches.length > 1) throw new Error('Ambiguous build child: ' + name);
        if (matches.length) targets.push(matches[0]);
    }
    return targets;
}

export function cleanBuild(repository, args, report = console.log) {
    const { names, apply, check } = parseOptions(args);
    const rootEntries = directoryEntries(repository);
    const buildEntry = rootEntries.find(entry => entry.name === 'build') ??
        (windows ? rootEntries.find(entry => entry.name.toLowerCase() === 'build') : undefined);
    if (!buildEntry) return;
    const build = buildEntry.path;
    requirePlain(buildEntry);
    const entries = directoryEntries(build);
    const disposable = entries.filter(entry => !caches.has(entry.name.toLowerCase()));
    if (check) {
        if (disposable.length) throw new Error('Disposable build entries remain: ' +
            disposable.map(entry => entry.name).join(', '));
        for (const entry of entries) requirePlain(entry);
        report('Build closure residue: OK');
        return;
    }
    if (!names.length) {
        for (const entry of disposable) report(entry.name);
        return;
    }
    const targets = selectTargets(disposable, names);
    preflight(targets);
    for (const { name, path: location } of targets) {
        if (name.toLowerCase() === 'output' && lstatSync(location).isDirectory() &&
            readdirSync(location).some(name => name.toLowerCase() === 'softpc.ini'))
            throw new Error('User configuration must be relocated by its owner: ' + location);
    }
    for (const { path: location } of targets) {
        if (apply) rmSync(location, { recursive: true });
        report((apply ? 'Removed disposable generated work: ' : 'Would remove: ') + location);
    }
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
    try {
        cleanBuild(dirname(dirname(fileURLToPath(import.meta.url))), process.argv.slice(2));
    } catch (error) {
        console.error(error.message);
        process.exitCode = 1;
    }
}
