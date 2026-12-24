// Resolve direct imports in each consumer's actual compilation context.
import { readFileSync, readdirSync, realpathSync } from 'node:fs';
import { dirname, relative, resolve } from 'node:path';
import { pathToFileURL } from 'node:url';

const app = 'src/app-softpc/';
const mirror = app + 'softpc.new/';
const compat = app + 'compat/';
const defaults = [app, 'src', compat, compat + 'ccpu', mirror + 'host/inc', mirror + 'base/inc'];
// The key includes the original delimiter. Only these XP lines may bind an overlay.
const overlays = new Map([
    ['base/bios/reset.c "host_def.h"', 'bios/host_def.h'],
    ['base/system/illegalp.c "error.h"', 'system/error.h'],
    ['base/ccpu386/fpu.c "cfpu_def.h"', 'ccpu/cfpu_def.h'],
    ['base/ccpu386/zfrsrvd.c <cfpu_def.h>', 'ccpu/cfpu_def.h']
]);
for (const mode of ['cga', 'ega', 'graph', 'munge', 'vga']) {
    const source = 'host/src/nt_' + mode + '.c ';
    overlays.set(source + '"nt_graph.h"', 'nt_graph.h');
    overlays.set(source + (mode === 'munge' ? '<conapi.h>' : '"conapi.h"'), 'conapi.h');
}

function owner(file) {
    return file.replace(/^(src|test)\//, '').match(/^(app-softpc\/(compat|machine|product|softpc\.new)|integration\/[^/]+|[^/]+)/)[0];
}

function allowed(file, token, target) {
    const platform = target.match(/^src\/lib\/(types|base)\/(win32|linux)\//);
    if (platform && !file.replace(/^(src|test)\//, '').startsWith('lib/' + platform[1] + '/')) return false;
    const from = owner(file), to = owner(target);
    if (from !== to && target.endsWith('.c')) return false;
    const test = file.startsWith('test/');
    const dependency = target.slice(4);
    if (target.startsWith('test/lib/'))
        return target === 'test/lib/audio/pcm/probe_interface.h' &&
            (file === 'test/app-softpc/compat/audio_first_delivery_smoke.c' || file === 'test/app-softpc/machine/sound_smoke.c');
    if (!test && (target.startsWith('test/') || dependency === 'lib/types/test_interface.h')) return false;
    if (file.startsWith(mirror))
        return target.startsWith(mirror) || (target.startsWith(compat) &&
            (target.endsWith('_interface.h') || overlays.get(file.slice(mirror.length) + ' ' + token) === target.slice(compat.length)));
    if (test || file.startsWith(app)) {
        if (from !== to && !target.startsWith(mirror) && !target.endsWith('_interface.h')) return false;
        if (to === 'kvm') {
            if (from === 'app-softpc/compat') return dependency === 'kvm/types/frame_interface.h';
            if (from === 'app-softpc/machine')
                return /^kvm\/(types\/event|base\/(window|console)_frame)_interface\.h$/.test(dependency);
            return from === 'integration/app-softpc' && dependency === 'kvm/base/publisher_interface.h';
        }
        if (/^lib\/(base\/input_adapter|console\/binding)_interface\.h$/.test(dependency)) return false;
    }
    switch (from) {
    case 'app-softpc/product':
        return !dependency.startsWith('host/') &&
            (!/^app-softpc\/(machine|compat|softpc\.new)\//.test(dependency) ||
             (file === app + 'product/composed_machine.c' && target === app + 'machine/vm_interface.h'));
    case 'app-softpc/machine':
        return to !== 'app-softpc/product' && !(file === app + 'machine/vm_interface.h' && target.startsWith(app));
    case 'app-softpc/softpc.new':
    case 'app-softpc/compat':
        return !/^(app-softpc\/(machine|product)|emulator|x86-debug|ibmpc-product)$/.test(to);
    case 'lib':
        return to === 'lib';
    case 'kvm':
        return !/^(emulator|x86-debug|ibmpc-product)$/.test(to) && !target.startsWith(app);
    case 'emulator':
        return !/^(x86-debug|ibmpc-product)$/.test(to) && !target.startsWith(app);
    default:
        return test || !target.startsWith(app);
    }
}

// C splices physical lines before replacing comments with whitespace.
// Preserve quoted tokens, including escaped quotes and comment-like text.
function logicalSource(text) {
    return text.replace(/\\\r?\n/g, '').replace(
        /"(?:\\.|[^"\\\r\n])*"|'(?:\\.|[^'\\\r\n])*'|\/\/[^\r\n]*|\/\*[\s\S]*?\*\//g,
        token => token.startsWith('/') ? ' ' : token);
}

// Platform providers implement their parent's ABI. Only private helpers
// belong to the platform directory itself.
function checkNames(file, text, fail) {
    if (!/^src\/(lib\/(?!types\/)|kvm\/|emulator\/)[^/]+\//.test(file)) return;
    const path = dirname(file).slice(4).replace(/[-/]/g, '_');
    const abi = path.replace(/_(linux|win32)$/, '');
    function requireOwner(name, prefix) {
        const lower = name.toLowerCase();
        if (lower !== prefix && !lower.startsWith(prefix + '_'))
            fail(name + ' requires owner ' + prefix);
    }
    for (const [, name] of text.matchAll(/^\s*(?:struct|enum|union)\s+(\w+)\s*\{/gm))
        requireOwner(name, abi);
    const declarations = /^(?!typedef\b)(static\s+)?(?:inline\s+)?(?:const\s+)?\w+[\t *]+(?:LIB_WIN32_(?:WINAPI|CALLBACK)\s+)?(\w+)\s*\(/gm;
    for (const [, local, name] of text.matchAll(declarations))
        requireOwner(name, local ? path : abi);
    for (const [, name] of text.matchAll(/^(?:typedef\s+\w+\s*\(\s*\*\s*|typedef\s+(?:struct|enum|union)\s+|}[ \t]+(?=\w+;)|#define[ \t]+)([a-zA-Z]\w*)/gm))
        requireOwner(name, abi);
}

export function checkBoundary(root, database) {
    const key = path => relative(root, path).replaceAll('\\', '/').toLowerCase();
    const files = new Map();
    for (const tree of ['src', 'test']) {
        for (const name of readdirSync(resolve(root, tree), { recursive: true })) {
            const path = resolve(root, tree, name);
            if (/\.(?:c|h|rc)$/i.test(name)) files.set(key(path), path);
        }
    }
    const scanned = new Set();
    const contents = new Map();

    function locate(file, header, quoted, search) {
        const roots = quoted ? [dirname(file), ...search.quote, ...search.include] : search.include;
        for (const directory of roots) {
            const target = key(resolve(root, directory, header));
            if (files.has(target)) return target;
        }
        // Classify absent project targets in negative fixtures and inactive branches.
        if (/^(compat|product|machine|softpc\.new)\//.test(header)) return app + header;
        return key(resolve(root, header.startsWith('../') ? dirname(file) : 'src', header));
    }

    function inspect(file, search) {
        if (search.seen.has(file) || !files.has(file)) return;
        search.seen.add(file);
        scanned.add(file);
        const fail = detail => { throw Error('x86 boundary: ' + file + ' -> ' + detail); };
        let text = contents.get(file);
        if (text === undefined) {
            text = logicalSource(readFileSync(files.get(file), 'latin1'));
            checkNames(file, text, fail);
            if (/^src\/(emulator|ibmpc-product)\//.test(file)) {
                const code = text.replace(/"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'/g, ' ');
                if (/\b(?:lib_bool\s+(?:keep_mouse_capture_on_unfocus|full_screen)|kvm_types_window_content_policy\s+content_policy|kvm_types_session_selection\s+display)\s*;/.test(code))
                    fail('embed kvm_session_options instead of copying its fields');
                if (/\bemulator_session_bind_presentation\b/.test(code))
                    fail('Session must construct Presentation');
            }
            contents.set(file, text);
        }
        if (/^(src|test)\/(app-softpc|integration)\//.test(file) &&
            /\b(lib_console_write_text_frame|kvm_base_frame_exchange_publish)\b/.test(
                text.replace(/"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'/g, ' '))) fail('uncontrolled frame writer');
        if (['app-softpc/product', 'app-softpc/compat', 'app-softpc/softpc.new'].includes(owner(file)) && /\bsoftpc_machine_\w+\s*\(/.test(text)) fail('raw machine call');
        if (file.startsWith('src/') && owner(file) !== 'app-softpc/machine' && /\bvm_driver_(create|destroy)\s*\(/.test(text)) fail('non-owning VM wrapper');
        for (const [, token] of text.matchAll(/^[ \t]*#[ \t]*include\b[ \t]*("[^"\n]+"|<[^>\n]+>|\w+)/gm)) {
            if (file.startsWith(app) && owner(file) === 'app-softpc') fail('nonempty value dependencies');
            if (!/^["<]/.test(token)) {
                if (!file.startsWith(mirror) && !(file === compat + 'device_bop.c' && /^(CpuH|TypesH)$/.test(token))) fail(token);
                continue;
            }
            const header = token.slice(1, -1).replaceAll('\\', '/').toLowerCase().replace(/^(\.\/)+/, '');
            const target = locate(file, header, token.startsWith('"'), search);
            if (!/^(src\/(app-softpc|lib|kvm|emulator|x86-debug|ibmpc-product|host)\/|test\/)/.test(target)) continue;
            if (!allowed(file, token, target)) fail(token + ' -> ' + target);
            if (target.startsWith(app) || target.startsWith('test/app-softpc/')) inspect(target, search);
        }
    }

    const contexts = new Map();
    for (const { file, directory, command } of JSON.parse(readFileSync(database, 'utf8'))) {
        const source = key(resolve(directory, file));
        if (!files.has(source) || !/^(src|test\/(app-softpc|integration))\//.test(source)) continue;
        const quote = [], include = [];
        for (const [, option, quoted, bare] of command.matchAll(/(?:^|\s)-(iquote|I)\s*(?:"([^"]+)"|(\S+))/g))
            (option === 'I' ? include : quote).push(key(resolve(directory, quoted ?? bare)));
        const id = JSON.stringify([quote, include]);
        if (!contexts.has(id)) contexts.set(id, { quote, include, seen: new Set() });
        inspect(source, contexts.get(id));
    }
    const inactive = { quote: [], include: defaults, seen: scanned };
    for (const file of files.keys())
        if (/^(src|test\/(app-softpc|integration))\//.test(file)) inspect(file, inactive);
}

if (import.meta.url === pathToFileURL(realpathSync(process.argv[1])).href)
    checkBoundary(process.argv[2], process.argv[3]);
