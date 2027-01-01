// Resolve direct imports in each consumer's actual compilation context.
import { readFileSync, readdirSync, realpathSync } from 'node:fs';
import { dirname, relative, resolve, sep } from 'node:path';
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

const adapter = /^(?:src|test)\/(lib\/ini|emulator\/snapshot)\//;

// Root fixtures shared by Machine and integration tests do not grant lower
// layers access to Machine. A probe is private to its provider and driver.
const appTest = /^test\/(integration\/)?app-softpc\//;
const hostDrivers = new Map([
    ['test/lib/console-broker/display_interface.h', /^(lib|kvm)_console_broker_display$/],
    ['test/lib/window/desktop_interface.h', /^kvm_(frontend|window_modal)$/],
    ['test/kvm/fixtures/window_frame_interface.h', /^kvm_window_(modal|retirement)$/],
    ['test/kvm/window/retirement_interface.h', /^kvm_window_retirement$/],
    ['src/kvm/session/session_interface.h', /^kvm_frontend$/],
    ['src/kvm/console/console_interface.h', /^kvm_console_broker_display$/],
    ['src/kvm/window/window_interface.h', /^kvm_window_modal$/]
]);
const fixtureUsers = new Map([
    ['fixture_execution_interface.h', /^(machine\/[^/]+|integration\/partition_image_smoke\.c)$/],
    ['fixture_cleanup_interface.h', /^(machine\/[^/]+|integration\/(partition_image|runtime_input_continuation|runtime)_smoke\.c)$/],
    ['fixture_floppy_interface.h', /^(machine\/[^/]+|integration\/(command_provider|presentation_shutdown|runtime|snapshot_transaction)_smoke\.c)$/],
    ['fixture_time_interface.h', /^(fixture_cleanup_interface\.h|compat\/quick_time_smoke\.c|machine\/sound_smoke\.c|integration\/(machine_fixture\.h|win32\/package_smoke\.c))$/],
    ['compat/platform_probe_interface.h', /^(compat\/win32|machine)\/platform_failure_smoke\.c$/],
    ['compat/text_console_probe_interface.h', /^(compat\/win32|machine)\/text_console_compat_smoke\.c$/],
    ['compat/dib_probe_interface.h', /^(compat\/win32\/dib_probe|machine\/vga_frame_smoke)\.c$/],
    ['compat/ccpu/observer_probe_interface.h', /^(compat\/ccpu\/observer_probe|machine\/lifecycle_smoke)\.c$/],
    ['softpc.new/base/ccpu386/instruction_interface.h', /^(machine\/instruction_driver|softpc\.new\/base\/ccpu386\/(x87_span|x87_page|bit_index)_smoke)\.c$/],
    ['softpc.new/base/system/event_queue_interface.h', /^(machine\/event_queue_driver|softpc\.new\/base\/system\/event_queue_smoke)\.c$/],
    ['softpc.new/base/system/irq_probe_interface.h', /^(machine\/irq_smoke|softpc\.new\/base\/system\/irq_probe)\.c$/],
    ['softpc.new/base/keymouse/keyboard_interface.h', /^(machine\/(keyboard_driver|irq_smoke)|softpc\.new\/base\/keymouse\/keyboard_smoke)\.c$/],
    ['softpc.new/processor_interface.h', /^(machine\/mirror_driver|softpc\.new\/base\/(ccpu386\/bios_access|cvidc\/chain2_rule)_smoke)\.c$/],
    ['softpc.new/video_probe_interface.h', /^(machine\/vga_frame_smoke|compat\/win32\/dib_probe|softpc\.new\/video_probe)\.c$/],
    ['integration/process_interface.h', /^integration\/(runtime_restart_boot_smoke|win32\/process)\.c$/]
]);

const productContracts = new Set([
    'emulator/machine/machine_interface.h', 'emulator/session/session_interface.h',
    'emulator/session/presentation_interface.h', 'emulator/product/machine_interface.h',
    'x86-debug/product/debug_interface.h', 'x86-debug/product/linear_interface.h',
    'x86-debug/product/protocol_interface.h', 'x86-debug/xasm32/xasm32_interface.h',
    'ibmpc-product/entry_interface.h', 'ibmpc-product/extensions_interface.h',
    'ibmpc-product/floppy_interface.h'
]);

function allowed(file, token, target) {
    const platform = target.match(/^src\/lib\/([^/]+)\/(win32|linux)\//);
    if (platform && !file.replace(/^(src|test)\//, '').startsWith('lib/' + platform[1] + '/')) return false;
    const from = owner(file), to = owner(target);
    if (from !== to && target.endsWith('.c')) return false;
    const test = file.startsWith('test/');
    const dependency = target.replace(/^(src|test)\//, '');
    if (!test && (target.startsWith('test/') || dependency === 'lib/types/test_interface.h')) return false;
    if (appTest.test(target)) {
        if (!target.endsWith('_interface.h')) return dirname(file) === dirname(target);
        return fixtureUsers.get(target.replace(appTest, '$1'))?.test(file.replace(appTest, '$1'));
    }
    const driver = /^test\/integration\/app-softpc\/(\w+)_smoke\.c$/.exec(file);
    if (driver && hostDrivers.get(target)?.test(driver[1])) return true;
    const service = adapter.exec(target)?.[1];
    if (service) return adapter.exec(file)?.[1] === service ||
        (file === 'src/exe-nxvm/config.c' && dependency === 'lib/ini/ini_interface.h') ||
        (file === app + 'product/extensions.c' && dependency === 'emulator/snapshot/snapshot_interface.h');
    if (!test && file.startsWith(app) && /^(emulator|ibmpc-product|x86-debug)$/.test(to) &&
        !productContracts.has(dependency)) return false;
    if (adapter.test(file)) {
        if (from === 'lib') return /^src\/lib\/types\/[^/]+_interface\.h$/.test(target);
        return /^src\/(lib\/storage|emulator\/machine)\/[^/]+_interface\.h$/.test(target) ||
            (test && /^src\/lib\/types\/(file|test)_interface\.h$/.test(target));
    }
    if (target === 'test/lib/storage/file_probe_interface.h')
        return /^test\/app-softpc\/(product\/extensions|machine\/(printer|serial))_smoke\.c$/.test(file);
    if (target.startsWith('test/'))
        return target === 'test/lib/audio/pcm/probe_interface.h' &&
            (file === 'test/app-softpc/compat/audio_first_delivery_smoke.c' || file === 'test/app-softpc/machine/sound_smoke.c');
    if (test && (target === compat + 'dib_surface_interface.h' || target === compat + 'console_interface.h'))
        return /^test\/app-softpc\/compat\/win32\/(dib_probe|text_console_compat_smoke)\.c$/.test(file) ||
            (file === 'test/app-softpc/softpc.new/video_probe.c' && target === compat + 'dib_surface_interface.h');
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
        if (/^src\/app-softpc\/product\/config(_interface)?[.][ch]$/.test(file))
            return (to === 'lib' && target.startsWith('src/lib/')) || target === app + 'sb_config_interface.h' ||
                target === app + 'product/config_interface.h';
        if (target === 'src/ibmpc-product/entry_interface.h') return file === app + 'product/main.c';
        return !dependency.startsWith('host/') &&
            (!/^app-softpc\/(machine|compat|softpc\.new)\//.test(dependency) ||
             (file === app + 'product/composed_machine.c' && target === app + 'machine/vm_interface.h'));
    case 'app-softpc/machine':
        if (/^(emulator|x86-debug|ibmpc-product)$/.test(to))
            return /^((emulator\/machine\/machine)|(x86-debug\/product\/(protocol|linear)))_interface\.h$/.test(dependency);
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

// Read file-scope declarations only. Skip bodies, fields and initializers,
// including commas inside calls, arrays and compound literals.
function symbols(text, visit) {
    const code = text.replace(/^[ \t]*#(.*)$/gm, (_, line) => {
        const name = line.match(/^\s*define\s+([a-zA-Z_]\w*)/);
        if (name) visit(name[1], 'macro');
        return '';
    });
    let head = '', depth = 0, parens = 0, members;
    for (const token of code.match(/\w+|[^\s]/g) ?? []) {
        if (depth) {
            if (token === '{') depth++;
            if (token === '}' && !--depth) {
                if (members) for (const item of members.split(',')) visit(item.trim().split(' ')[0], 'enum');
                if (head.endsWith(') ') && !head.includes('=')) {
                    declaration(head, visit, true);
                    head = '';
                }
            } else if (members !== undefined && depth === 1) members += token + ' ';
        } else if (token === '{') {
            depth++;
            members = /\benum( \w+)? $/.test(head) ? '' : undefined;
            const tag = head.match(/\b(?:struct|enum|union) (\w+) $/);
            if (tag) visit(tag[1], 'tag');
        } else if (token === ';') {
            declaration(head, visit);
            head = '';
        } else {
            if (token === '(' || token === '[') parens++;
            if (token === ')' || token === ']') parens--;
            if (token !== ',' || !parens) head += token + ' ';
        }
    }
}

function declaration(head, visit, definition = false) {
    const local = head.startsWith('static ');
    const alias = head.startsWith('typedef ');
    const tag = head.match(/^typedef (?:struct|union|enum) (\w+) \w+ $/);
    if (tag) visit(tag[1], 'tag');
    for (const item of head.split(',')) {
        const decl = item.split('=')[0].trim();
        const callback = decl.match(/^[^(]*\( \* (\w+)(?: \[ [^\]]*\])? \)/);
        const name = callback?.[1] ?? decl.split(/[([]/)[0].trim().match(/\w+$/)?.[0];
        if (!name || name === '_Static_assert' || /^(?:struct|enum|union)(?: \w+)?$/.test(decl)) continue;
        const fn = !callback && decl.includes('(');
        visit(name, alias ? 'type' : fn ? 'function' : 'object', local, definition);
    }
}

function replacesBinding(bindings, name, kind, local, linux) {
    // A POSIX substitute may implement a platform macro as a function or object.
    if (linux && name.startsWith('lib_linux_')) {
        if (kind === 'type') return bindings.get(kind)?.has(name);
        if (kind === 'function' || kind === 'object') return bindings.get('macro')?.has(name);
    }
    if (local) return false;
    return (kind === 'function' && name === 'main') ||
        (['tag', 'function', 'macro'].includes(kind) && bindings.get(kind)?.has(name)) ||
        (kind === 'macro' && bindings.get('function')?.has(name));
}

// XP bindings, system callbacks and test doubles have fixed external spellings.
const appBindings = new Map(readFileSync(new URL('./app_bindings.txt', import.meta.url), 'utf8')
    .trim().split(/\r?\n/).map(line => {
        const [file, kind, ...names] = line.split(' ');
        return [file + ' ' + kind, new Set(names)];
    }));

function checkNames(files) {
    const bindings = new Map();
    const fixtures = new Set();
    const imports = new Map();
    for (const tree of ['src', 'test']) {
        const test = tree === 'test';
        for (const [file, { code: source }] of files) {
            const product = /^(src|test)\/(integration\/)?app-softpc\/(?!softpc\.new\/).+\.[ch]$/.test(file);
            if (!file.startsWith(tree + '/') || !product && !/^(src|test)\/(lib|kvm|emulator|x86-debug|ibmpc-product)\/.+\.[ch]$/.test(file)) continue;
            const exempt = /^src\/(lib\/types|x86-debug)\//.test(file);
            const dir = dirname(file).slice(tree.length + 1).replace(/[-/]/g, '_');
            const linux = file.includes('/linux/');
            const abi = dir.replace(/_(linux|win32)$/, '');
            symbols(product ? source.replace(/__attribute__\s*\(\([^)]*\)\)/g, '').replace(/\bIFN\d+\s*\(/g, '(') : source, (name, kind, local, definition) => {
                if (!name) return;
                if (product && !local && ((name === 'main' && kind === 'function') ||
                    appBindings.get(file + ' ' + kind)?.has(name))) return;
                if (!product && !test && file.endsWith('.h')) {
                    if (!bindings.has(kind)) bindings.set(kind, new Set());
                    bindings.get(kind).add(name);
                }
                if (exempt) return;
                if (kind === 'macro' && linux &&
                    (name === '_POSIX_C_SOURCE' || name === '_DEFAULT_SOURCE' || name === '_GNU_SOURCE')) return;
                if (!product && test && replacesBinding(bindings, name, kind, local, linux)) return;
                if (!product && test && definition && !local) fixtures.add(name);
                const prefix = (local ? dir : abi) + (test ? '_test' : '');
                const lower = name.toLowerCase();
                const constant = kind === 'macro' || kind === 'enum' ||
                    (product && kind === 'function' && !definition && name === name.toUpperCase());
                if (name === (constant ? name.toUpperCase() : lower)) {
                    if (lower === prefix || lower.startsWith(prefix + '_')) return;
                    if (test && !local && lower.startsWith(dir + '_test_')) return;
                }
                const message = 'x86 boundary: ' + file + ' -> ' + name + ' requires owner ' + prefix;
                // A shared fixture may also declare another owner's linked function.
                if (!product && test && !local && kind === 'function' && !definition) imports.set(name, message);
                else throw Error(message);
            });
        }
    }
    for (const [name, message] of imports) if (!fixtures.has(name)) throw Error(message);
}

// A portable driver can call an OS-backed contract, but only its platform
// provider can name the native bindings. XP declarations remain owned by XP.
// These two frozen host providers predate platform subdirectories.
const hostImplementations = new Map([
    ['test/app-softpc/compat/win32/platform_failure_smoke.c', compat + 'platform.c'],
    ['test/app-softpc/softpc.new/host/src/win32/sound_state_smoke.c', mirror + 'host/src/nt_sound.c']
]);
const nativeHeader = /(?:^|\/)(windows|winnt|winuser|winbase|wincon|wingdi|winmm|mmsystem|winsock2?|processthreadsapi|synchapi|io|direct|process|conio|pthread|unistd|sys\/[^/]+|os_\w+_interface)\.h$/;
const nativeUse = /\b(?:_?WIN(?:32|64)|__linux__|__unix__|lib_(?:win32|linux)_\w+|_w(?:remove|fopen)|GetTickCount(?:64)?|GetProcessTimes|GetCurrentProcess|Sleep|WaitFor(?:Single|Multiple)Objects?|SetEvent|ResetEvent|CloseHandle|Create(?:Thread|Event|Process)[AW]?|Interlocked\w+|pthread_\w+)\b/;
const nativeDisplay = /\b(?:(?:LP|P)?(?:BITMAP(?:INFO(?:HEADER)?)?|RGBQUAD|SMALL_RECT|PALETTEENTRY|CONSOLE_GRAPHICS_BUFFER_INFO)|HANDLE|InvalidateConsoleDIBits)\b/;
// Follow Compat contracts in the consuming translation unit. The same header
// can also be visited from a native provider with different include roots.
// XP's insignia.h requires the Windows ABI. These joint tests still set up
// guest state or use the original painter. Never inherit that permission
// from a shared executable, test fixture or a production adapter.
const guestProbes = /^test\/app-softpc\/machine\/(checkpoint|dual_media|pit|fdc|printer|serial|mouse|bop|sound|vga_frame|cpu_profile|tss_debug|device_contract)_smoke\.c$/;
const compatProbes = /^test\/app-softpc\/compat\/(ccpu\/host_environment|audio_failure|audio_first_delivery|audio_first_tone|gfi_image_failure|hdd_media_failure|mirror_types|parallel_failure|quick_time)_smoke\.c$/;
function portableApp(file) {
    if (file.startsWith('src/')) return /^src\/app-softpc\/(machine|product)\/.*\.[ch]$/.test(file);
    return appTest.test(file) && !/\/(softpc\.new|win32|linux)\//.test(file) &&
        !guestProbes.test(file) && !compatProbes.test(file);
}
const drivers = /^test\/integration\/app-softpc\/(command_provider|snapshot_transaction)_smoke\.c$/;

function checkDriver(source, command, release) {
    const flags = command.split(/\s+/);
    const opt = flags.filter(flag => /^-O\w*$/.test(flag));
    if (!source.endsWith('.c') || !release) return false;
    const driver = drivers.test(source);
    if (opt.join(' ') !== (driver ? '-O3 -O1' : '-O3') ||
        (driver && (flags.findLast(flag => /^-[DU]NDEBUG\b/.test(flag)) !== '-UNDEBUG' ||
            flags.some(flag => /^-(include|imacros)/.test(flag)))))
        throw Error('Driver options: ' + source);
    return driver;
}

export function readBoundary(root, database) {
    const prefix = resolve(root) + sep;
    const key = path => (path.startsWith(prefix) ? path.slice(prefix.length) : relative(root, path))
        .replaceAll('\\', '/').toLowerCase();
    const files = new Map();
    for (const tree of ['src', 'test', 'tools']) {
        for (const name of readdirSync(resolve(root, tree), { recursive: true })) {
            const path = resolve(root, tree, name);
            if (tree === 'tools' && /^test-launcher[\\/]/.test(name)) continue;
            if (/\.(?:c|h|rc)$/i.test(name)) files.set(key(path), readFileSync(path, 'latin1'));
        }
    }
    return { root, key, files, commands: JSON.parse(readFileSync(database, 'utf8')) };
}

export function checkBoundary({ root, key, files, commands }, release = true) {
    const scanned = new Set(), portableScanned = new Set();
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
        (search.portable ? portableScanned : scanned).add(file);
        const fail = detail => { throw Error('x86 boundary: ' + file + ' -> ' + detail); };
        let parsed = contents.get(file);
        if (!parsed) {
            const text = logicalSource(files.get(file));
            const code = text.replace(/"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'/g, ' ');
            if (/^(test|tools)\//.test(file) &&
                /\b(?:CreateDesktop(?:Ex)?[AW]?|SetThreadDesktop|SwitchDesktop|CreateProcess(?:AsUser)?[AW]?|CREATE_NEW_CONSOLE|CREATE_NO_WINDOW|STARTF_USESHOWWINDOW|AllocConsole|AttachConsole|CreateJobObject[AW]?|AssignProcessToJobObject)\b/.test(code))
                fail('use the shared test launcher');
            parsed = { text, code };
            if (/^src\/app-softpc\/(?:(?:product|machine|compat)\/.*\.[ch]|sb_config_interface\.h)$/.test(file)) {
                if (/\b(?:fopen|freopen|_wfopen|CreateFile[AW]|lib_c_fopen|lib_win32_wfopen|lib_win32_create_file_[aw])\s*\(/.test(code))
                    fail('file access bypasses Storage');
                if (/\/(product|compat)\/[^/]+\.c$/.test(file) &&
                    /\b(?:kvm_(?:window|console)_destroy|lib_console_broker_destroy)\s*\(/.test(code))
                    fail('teardown bypasses Emulator presentation');
            }
            if (/^src\/(emulator|ibmpc-product)\//.test(file)) {
                if (/\b(?:lib_bool\s+(?:keep_mouse_capture_on_unfocus|full_screen)|kvm_types_window_content_policy\s+content_policy|kvm_types_session_selection\s+display)\s*;/.test(code))
                    fail('embed kvm_session_options instead of copying its fields');
                if (/\bemulator_session_bind_presentation\b/.test(code))
                    fail('Session must construct Presentation');
            }
            contents.set(file, parsed);
        }
        const { text, code } = parsed;
        if (search.portable || (file.startsWith('test/') && !/\/(win32|linux)\//.test(file))) {
            // Host module suffix fixtures and ABI export annotations select a file format.
            const portable = file === 'test/exe-nxvm/config.c' || file === 'src/exe-nxvm/nxvm_backend_interface.h'
                ? code.replace(/^#ifdef _WIN32\s*(?=#define (?:EXE_NXVM_TEST_SUFFIX|NXVM_BACKEND_EXPORT)\b)/m, '') : code;
            const native = portable.match(nativeUse) || code.match(nativeDisplay);
            if (native) fail('native operation ' + native[0]);
        }
        if (/^(src|test)\/(app-softpc|integration)\//.test(file) &&
            /\b(lib_console_write_text_frame|kvm_base_frame_exchange_publish)\b/.test(
                text.replace(/"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'/g, ' '))) fail('uncontrolled frame writer');
        if (['app-softpc/product', 'app-softpc/compat', 'app-softpc/softpc.new'].includes(owner(file)) && /\b(?:app_)?softpc_machine_(?!vm_(?:create|destroy|driver_describe)\b)\w+\s*\(/.test(code)) fail('raw machine call');
        if (file.startsWith('src/') && owner(file) !== 'app-softpc/machine' && /\b(?:app_softpc_machine_)?vm_driver_(create|destroy)\s*\(/.test(code)) fail('non-owning VM wrapper');
        // Other public test imports are checked by each standalone package.
        const peerTest = !adapter.test(file) && /^test\/(lib|kvm|emulator|x86-debug|ibmpc-product)\//.test(file);
        for (const [, token] of text.matchAll(/^[ \t]*#[ \t]*include\b[ \t]*("[^"\n]+"|<[^>\n]+>|\w+)/gm)) {
            if (file.startsWith(app) && owner(file) === 'app-softpc') fail('nonempty value dependencies');
            if (!/^["<]/.test(token)) {
                if (!file.startsWith(mirror) && !(file === compat + 'device_bop.c' && /^(CpuH|TypesH)$/.test(token))) fail(token);
                continue;
            }
            const header = token.slice(1, -1).replaceAll('\\', '/').toLowerCase().replace(/^(\.\/)+/, '');
            if (/(^|\/)test-launcher\//.test(header)) {
                if (header !== 'tools/test-launcher/private_console_interface.h' ||
                    !/^test\/integration\/app-softpc\/((lib_console_broker_display|kvm_console_broker_display|kvm_frontend)_smoke|win32\/package_smoke)\.c$/.test(file))
                    fail(token);
                continue;
            }
            const target = locate(file, header, token.startsWith('"'), search);
            if (search.driver && target.endsWith('.c')) fail('embedded implementation ' + target);
            if (search.portable && target.startsWith(mirror)) fail('XP dependency ' + token);
            if (search.portable || file.startsWith('test/')) {
                const platform = file.match(/\/(win32|linux)\//)?.[1];
                const provider = target.match(/\/(win32|linux)\//)?.[1];
                if ((provider && (provider !== platform || dirname(file).slice(5) !== dirname(target).replace(/^(src|test)\//, ''))) ||
                    (!platform && (nativeHeader.test(header) || nativeHeader.test(target))))
                    fail('native dependency ' + token);
                if (target.endsWith('.c') && dirname(file).slice(5) !== dirname(target).replace(/^(src|test)\//, '') &&
                    hostImplementations.get(file) !== target)
                    fail('foreign implementation ' + target);
            }
            const host = /^(src|test)\/exe-nxvm\//.test(file);
            if (!host && target.startsWith('src/exe-nxvm/')) {
                const abi = /^src\/exe-nxvm\/nxvm_(backend|storage)_interface\.h$/.test(target);
                const bridge = file === 'test/integration/app-softpc/presentation_shutdown_smoke.c' &&
                    target === 'src/exe-nxvm/product_interface.h';
                if (!bridge && !(abi && ['app-softpc/product', 'integration/exe-nxvm'].includes(owner(file)))) fail(token);
                continue;
            }
            if (host && /^(src|test)\/(ibmpc-product|x86-debug|app-softpc|integration)\//.test(target)) fail(token);
            if (peerTest && !appTest.test(target) && !adapter.test(target)) {
                if (target.startsWith(app)) fail(token + ' -> ' + target);
                if (owner(target) === owner(file)) inspect(target, search);
                continue;
            }
            if (!/^(src\/(app-softpc|lib|kvm|emulator|x86-debug|ibmpc-product|exe-nxvm)\/|test\/)/.test(target)) continue;
            if (!allowed(file, token, target)) fail(token + ' -> ' + target);
            if (search.driver || adapter.test(target) || /^(src|test)\/app-softpc\//.test(target)) inspect(target, search);
        }
    }

    const contexts = new Map();
    for (const { file, directory, command, output } of commands) {
        const source = key(resolve(directory, file));
        const shared = /^src\/(lib|kvm|emulator|x86-debug|ibmpc-product|exe-nxvm)\//.exec(source);
        if (shared || adapter.test(source)) {
            const object = relative(directory, resolve(directory, output)).replaceAll('\\', '/').toLowerCase();
            if (!object.startsWith((shared ? 'src/' : 'test/') + owner(source) + '/'))
                throw Error('Build ownership: ' + object + ' compiles ' + source);
        }
        const driver = checkDriver(source, command, release);
        const portable = portableApp(source);
        if ((portable || appTest.test(source)) && /(?:^|\s)-(include|imacros)/.test(command))
            throw Error('Forced application include: ' + source);
        if (!files.has(source)) continue;
        const quote = [], include = [];
        for (const [, option, quoted, bare] of command.matchAll(/(?:^|\s)-(iquote|I)\s*(?:"([^"]+)"|(\S+))/g))
            (option === 'I' ? include : quote).push(key(resolve(directory, quoted ?? bare)));
        const leaf = source.match(/^test\/lib\/.+\/(linux|win32)\//)?.[1];
        const binding = include.find(path => /\/include\/(linux|win32)$/.test(path));
        if (leaf && binding && !binding.endsWith('/' + leaf))
            throw Error('Foreign native binding: ' + source + ' -> ' + binding);
        const id = JSON.stringify([quote, include, driver, portable]);
        if (!contexts.has(id)) contexts.set(id, { quote, include, driver, portable, seen: new Set() });
        inspect(source, contexts.get(id));
    }
    const inactive = { quote: [], include: defaults, seen: scanned };
    const portable = { ...inactive, portable: true, seen: portableScanned };
    for (const file of files.keys()) inspect(file, portableApp(file) ? portable : inactive);
    checkNames(contents);
}

if (import.meta.url === pathToFileURL(realpathSync(process.argv[1])).href)
    checkBoundary(readBoundary(process.argv[2], process.argv[3]), !process.argv[4] || process.argv[4] === 'Release');
