// Local Markdown links and ATX headings. No network access or generated inputs.
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { posix as path } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = fileURLToPath(new URL('../../', import.meta.url));

// Git owns exact spelling even on a case-insensitive working volume.
function inventory() {
    const files = execFileSync('git', ['ls-files', '-z', '-t', '--cached', '--deleted', '--others', '--exclude-standard'],
        { cwd: root, encoding: 'utf8' });
    const tracked = new Set();
    for (const entry of files.split('\0')) {
        const file = entry.slice(2);
        if (entry.startsWith('R ')) tracked.delete(file);
        else if (file && (entry[0] !== '?' || /[.]md$/i.test(file))) tracked.add(file);
    }
    const paths = new Set(['.']);
    for (const file of tracked) {
        for (let name = file; !paths.has(name); name = path.dirname(name)) paths.add(name);
    }
    return paths;
}

function scan(source, text, links) {
    const anchors = new Set();
    let fence;
    for (const [index, line] of text.split(/\r?\n/).entries()) {
        if (fence) {
            if (fence.test(line)) fence = null;
            continue;
        }
        const marker = /^ {0,3}(`{3,}|~{3,})/.exec(line)?.[1];
        if (marker) {
            fence = new RegExp('^ {0,3}' + marker[0] + '{' + marker.length + ',}\\s*$');
            continue;
        }
        const title = /^ {0,3}#{1,6}\s+(.+)/.exec(line)?.[1];
        if (title) {
            const slug = title.trim().toLowerCase().replace(/\s+#+$/, '')
                .replace(/\[([^\]]*)\]\([^)]+\)/g, '$1')
                .replace(/[^\p{L}\p{M}\p{N}_ -]/gu, '').replaceAll(' ', '-');
            let id = slug;
            for (let n = 1; anchors.has(id); ++n) id = slug + '-' + n;
            anchors.add(id);
        }
        if (!line.includes('[')) continue;
        const prose = line.replace(/(`+).*?\1/g, '');
        const destination = /(?:\[[^\]]*\]\(\s*|^ {0,3}\[[^\]]+\]:\s*)(?:<([^>]+)>|((?:[^()\s]|\([^()]*\))+))/g;
        for (const [, angle, bare] of prose.matchAll(destination)) {
            const url = angle ?? bare;
            if (/^(?:https?:|mailto:|\/\/)/i.test(url)) continue;
            links.push({ source, line: index + 1, url });
        }
    }
    return anchors;
}

function issue(paths, headings, source, url) {
    const [raw, fragment] = url.split('#');
    const name = decodeURIComponent(raw.split('?')[0]);
    const base = name.startsWith('/') ? '.' : path.dirname(source);
    const target = name ? path.join(base, name).replace(/\/$/, '') : source;
    if (!paths.has(target)) return 'missing path';
    const anchors = headings.get(target);
    if (fragment && anchors && !anchors.has(decodeURIComponent(fragment))) return 'missing heading';
}

function check(paths, read) {
    const headings = new Map(), links = [], errors = [];
    for (const file of paths) {
        if (/\.md$/i.test(file)) headings.set(file, scan(file, read(file), links));
    }
    for (const { source, line, url } of links) {
        const error = issue(paths, headings, source, url);
        if (error) errors.push(source + ':' + line + ' ' + error + ' ' + url);
    }
    return { errors, files: headings.size, links: links.length };
}

const examples = new Map([
    ['Guide.md', '# Hello 世界\n# Hello 世界\n~~~\n# hidden\n[x](bad)\n~~~\n`[x](bad)`'],
    ['a/test.md', '[x](../Guide.md#hello-%E4%B8%96%E7%95%8C-1) [x](https://example.org/not-local)\n' +
        '[x](../guide.md) ![y](missing.png)\n[z]: ../Guide.md#hidden']
]);
assert.deepEqual(check(new Set(examples.keys()), f => examples.get(f)).errors, [
    'a/test.md:2 missing path ../guide.md',
    'a/test.md:2 missing path missing.png',
    'a/test.md:3 missing heading ../Guide.md#hidden'
]);

const result = check(inventory(), file => readFileSync(path.join(root, file), 'utf8'));
console.log(result.files + ' Markdown files, ' + result.links + ' local references');
if (result.errors.length) {
    console.error(result.errors.join('\n'));
    process.exitCode = 1;
}
