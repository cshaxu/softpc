import { spawnSync } from 'node:child_process';
import { lstatSync, readdirSync, rmSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';

const caches = new Set(['.ccache', '.ninja']);
const windows = process.platform === 'win32';

function directoryEntries(directory) {
    const names = readdirSync(directory);
    if (!windows || names.length === 0) {
        return names.map(name => ({ name, reparse: lstatSync(join(directory, name)).isSymbolicLink() }));
    }
    // Select entries without the Windows reparse attribute. An omitted entry
    // is unsafe even if Node's lstat would classify it as an ordinary file.
    const result = spawnSync(process.env.ComSpec || 'cmd.exe', ['/d', '/u', '/c', 'dir /a:-l /b'],
        { cwd: directory, encoding: 'utf16le', windowsHide: true });
    if (result.error) throw result.error;
    if (result.status !== 0 && result.status !== 1)
        throw new Error('Cannot check Windows reparse attributes: ' + directory);
    const plain = new Set(result.status === 0 ? result.stdout.split(/\r?\n/) : []);
    return names.map(name => ({ name, reparse: !plain.has(name) }));
}

function requirePlain(entry, location) {
    if (entry.reparse) throw new Error('Reparse point or unverifiable entry: ' + location);
}

function preflight(location, entry) {
    requirePlain(entry, location);
    if (entry.name.toLowerCase() === '.git') throw new Error('Embedded Git data: ' + location);
    if (!lstatSync(location).isDirectory()) return;
    for (const child of directoryEntries(location)) preflight(join(location, child.name), child);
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
    const build = join(repository, buildEntry.name);
    requirePlain(buildEntry, build);
    const entries = directoryEntries(build);
    const disposable = entries.filter(entry => !caches.has(entry.name.toLowerCase()));
    if (check) {
        if (disposable.length) throw new Error('Disposable build entries remain: ' +
            disposable.map(entry => entry.name).join(', '));
        for (const entry of entries) requirePlain(entry, join(build, entry.name));
        report('Build closure residue: OK');
        return;
    }
    if (!names.length) {
        for (const entry of disposable) report(entry.name);
        return;
    }
    const targets = selectTargets(disposable, names);
    const locations = targets.map(entry => {
        const location = join(build, entry.name);
        preflight(location, entry);
        if (entry.name.toLowerCase() === 'output' && lstatSync(location).isDirectory() &&
            readdirSync(location).some(name => name.toLowerCase() === 'softpc.ini'))
            throw new Error('User configuration must be relocated by its owner: ' + location);
        return location;
    });
    for (const location of locations) {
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
