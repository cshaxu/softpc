import assert from 'node:assert/strict';
import { mkdirSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { checkBoundary, readBoundary } from './x86_boundary.mjs';

const root = mkdtempSync(join(process.cwd(), 'x86-boundary-')).replaceAll('\\', '/');
const databasePath = join(root, 'compile_commands.json');
let fixture;
const check = (release = false) => checkBoundary(fixture ?? readBoundary(root, databasePath), release);

function write(name, body) {
    const path = join(root, name);
    if (fixture) {
        if (name === 'compile_commands.json') fixture.commands = JSON.parse(body);
        else fixture.files.set(fixture.key(path), body);
        return;
    }
    mkdirSync(dirname(path), { recursive: true });
    writeFileSync(path, body);
}

function remove(name) {
    const path = join(root, name);
    if (fixture) fixture.files.delete(fixture.key(path));
    else rmSync(path);
}

function reject(name, body, reason = /x86 boundary/) {
    write(name, body);
    assert.throws(check, reason, name + ' ' + body);
    remove(name);
}

try {
    write('tools/helper.c', '/* CreateDesktopW */');
    write('src/app-softpc/machine/vm_interface.h', '#include <emulator/machine/machine_interface.h>\n');
    write('src/app-softpc/product/composed_machine.c', '#include <app-softpc/machine/vm_interface.h>\n');
    write('src/app-softpc/product/config_interface.h', '#include <lib/storage/mode_interface.h>\n');
    write('src/app-softpc/product/main.c', '#include <ibmpc-product/entry_interface.h>\n');
    write('src/app-softpc/product/legal.c', '#include <lib/storage/file_interface.h>\n');
    write('src/emulator/legal.c', '#include <lib/base/sync_interface.h>\n');
    write('src/app-softpc/compat/frame.c', '#include <kvm/types/frame_interface.h>');
    write('src/app-softpc/machine/input.c', '#include <kvm/types/event_interface.h>');
    write('test/app-softpc/machine/frame.c', '#include <kvm/base/window_frame_interface.h>');
    write('test/integration/app-softpc/display.c', '#include <kvm/base/publisher_interface.h>');
    write('test/lib/window/desktop_interface.h', '');
    write('test/lib/console-broker/display_interface.h', '');
    write('test/integration/app-softpc/lib_console_broker_display_smoke.c',
        '#include "../../lib/console-broker/display_interface.h"\n#include "tools/test-launcher/private_console_interface.h"');
    write('test/integration/app-softpc/kvm_frontend_smoke.c',
        '#include "../../lib/window/desktop_interface.h"\n#include "kvm/session/session_interface.h"');
    write('src/app-softpc/compat/device.h', '/* private */\n');
    write('test/app-softpc/compat/legal.c', '#include "compat/device.h"\n');
    write('test/integration/app-softpc/legal.c', '#include "compat/platform_interface.h"\n');
    write('src/app-softpc/compat/legal.c', '#include <lib/storage/medium_interface.h>\n');
    write('src/app-softpc/softpc.new/legal.c', '#include <app-softpc/compat/ccpu/lifecycle_interface.h>\n');
    write('src/app-softpc/softpc.new/original.c', '#include <compat/devices/snapshot_interface.h>\n');
    write('src/app-softpc/product/values.c', '#include <app-softpc/sb_config_interface.h>\n');
    write('src/app-softpc/compat/values.c', '#include <app-softpc/sb_config_interface.h>\n');
    write('src/app-softpc/machine/device.h', '/* local */\n');
    write('src/app-softpc/machine/shadow.c', '#include "device.h"\n');
    write('src/app-softpc/softpc.new/base/ccpu386/fpu.c', '#include "cfpu_def.h"\n');
    write('src/app-softpc/compat/ccpu/cfpu_def.h', '/* XP */\n');
    write('test/app-softpc/machine/platform_failure_smoke.c', '#include "machine/machine_interface.h"\n#include "../compat/platform_probe_interface.h"\n');
    write('test/app-softpc/compat/platform_probe_interface.h', 'void app_softpc_compat_test_probe_host(void);');
    write('test/app-softpc/fixture_execution_interface.h', '#include "machine/debug_interface.h"');
    write('test/app-softpc/machine/processor_fixture.h', '#include "../fixture_execution_interface.h"');
    write('test/integration/app-softpc/partition_image_smoke.c', '#include "../../app-softpc/fixture_execution_interface.h"');
    const probes = [
        ['system/event_queue', 'event_queue_driver'],
        ['system/irq_probe', 'irq_smoke'],
        ['keymouse/keyboard', 'keyboard_driver'],
        ['ccpu386/instruction', 'instruction_driver']
    ];
    for (const [probe, driver] of probes) {
        write('test/app-softpc/softpc.new/base/' + probe + '_interface.h', '');
        write('test/app-softpc/machine/' + driver + '.c', '#include "../softpc.new/base/' + probe + '_interface.h"');
    }
    write('test/app-softpc/compat/media_fixture.h', '');
    write('test/app-softpc/compat/media.c', '#include "media_fixture.h"');
    write('test/app-softpc/compat/dib_probe_interface.h', '');
    write('test/app-softpc/softpc.new/video_probe_interface.h', '');
    write('test/app-softpc/softpc.new/video_probe.c', '#include "compat/dib_surface_interface.h"');
    write('test/kvm/base/window_frame_interface.h', '');
    write('test/app-softpc/machine/vga_frame_smoke.c', '#include "../compat/dib_probe_interface.h"');
    write('test/app-softpc/compat/win32/dib_probe.c', [
        '#include "../dib_probe_interface.h"', '#include "compat/dib_surface_interface.h"',
        '#include "compat/console_interface.h"', '#include "softpc.new/host/inc/nt_graph.h"',
        '#include "../../softpc.new/video_probe_interface.h"', 'static BITMAPINFO app_softpc_compat_win32_test_bitmap;'
    ].join('\n'));
    write('src/app-softpc/softpc.new/host/src/nt_sound.c', '/* mirror */\n');
    write('test/app-softpc/softpc.new/host/src/sound_state_smoke.c', '#include "softpc.new/host/src/nt_sound.c"\n');
    write('compile_commands.json', JSON.stringify([{
        directory: root,
        file: 'src/app-softpc/machine/shadow.c',
        command: 'cc ' + ['compat', 'softpc.new/base/inc', ''].map(dir => `-I"${root}/src/app-softpc/${dir}"`).join(' ')
    }]));
    write('src/app-softpc/machine/legal.c', String.raw`#include <app-softpc/compat/platform_interface.h>
const char *app_softpc_machine_s = "\"/* // #include <compat/device.h>";
/*
#include "compat/device.h"
*/
// continued comment \
#include "compat/device.h"
#include /* device */ "compat/platform_interface.h"

`);
    write('src/app-softpc/product/abi.c', '#include "exe-nxvm/nxvm_backend_interface.h"');
    write('test/integration/exe-nxvm/backend.c', '#include "exe-nxvm/nxvm_storage_interface.h"');
    reject('test/integration/exe-nxvm/probe.c', '#include "exe-nxvm/config_interface.h"', /config_interface/);
    reject('src/app-softpc/machine/probe.c', '#include "exe-nxvm/nxvm_backend_interface.h"', /nxvm_backend_interface/);
    // Exercise disk discovery above, then mutate inputs in memory and run every check.
    fixture = readBoundary(root, databasePath);
    const suffix = '#ifdef _WIN32\n#define EXE_NXVM_TEST_SUFFIX ".dll"\n#endif\n';
    write('src/app-softpc/product/probe.c',
        'const char *app_softpc_product_msg = "fopen( lib_console_broker_destroy( vm_driver_destroy(";');
    check();
    reject('test/app-softpc/compat/audio_failure_smoke.c', '#define lib_base_sync_wait_any fake', /Symbol ownership/);
    reject('test/app-softpc/machine/device_contract_smoke.c', 'int lib_audio_pcm_stream_create(void) { return 0; }', /Symbol ownership/);
    reject('test/integration/app-softpc/win32/presentation_shutdown_smoke.c',
        'void __wrap_emulator_session_presentation_destroy(void) {}', /Symbol ownership/);
    reject('test/app-softpc/product/config_smoke.c', '#include <lib/ini/ini_interface.h>', /ini_interface/);
    reject('src/app-softpc/product/probe.c', '#include <emulator/session/unlisted_interface.h>');
    reject('src/app-softpc/product/probe.c', '#include <lib/storage/win32/file_interface.h>');
    reject('src/app-softpc/compat/probe.c', 'fopen /* direct */ ("a", "r");', /bypasses Storage/);
    reject('src/app-softpc/product/probe.c', 'lib_console_broker_destroy\n(b);', /teardown bypasses/);
    reject('test/exe-nxvm/config.c', suffix + 'Sleep(1);', /native operation Sleep/);
    reject('test/exe-nxvm/probe.c', suffix, /native operation _WIN32/);
    write('test/exe-nxvm/config.c', suffix);
    reject('src/app-softpc/product/probe.c', '#include "exe-nxvm/config_interface.h"', /config_interface/);
    reject('test/integration/app-softpc/probe.c', '#include "exe-nxvm/product_interface.h"', /product_interface/);
    reject('src/exe-nxvm/probe.c', '#include "app-softpc/machine/vm_interface.h"', /vm_interface/);
    reject('test/exe-nxvm/probe.c', '#include "x86-debug/product/debug_interface.h"', /debug_interface/);
    reject('test/exe-nxvm/probe.c', '#include "ibmpc-product/entry_interface.h"', /entry_interface/);
    write('src/lib/base/sync.h', 'void lib_base_signal(void);');
    reject('test/integration/app-softpc/kvm_window_modal_smoke.c',
        '#include "tools/test-launcher/private_console_interface.h"', /private_console_interface/);
    reject('tools/helper.c', 'CreateDesktopW();', /shared test launcher/);
    reject('test/integration/app-softpc/win32/driver.c', 'CreateProcessW();', /shared test launcher/);
    reject('test/integration/app-softpc/win32/kvm_console_broker_display_smoke.c',
        '#include "../../../lib/console-broker/display_interface.h"', /display_interface/);
    reject('test/integration/app-softpc/kvm_window_retirement_smoke.c',
        '#include "../../lib/window/desktop_interface.h"', /desktop_interface/);
    reject('test/integration/app-softpc/kvm_frontend_extra_smoke.c',
        '#include "kvm/session/session_interface.h"', /session_interface/);
    write('test/lib/base/win32/legal.c', [
        'static int lib_base_win32_test_hits, lib_base_win32_test_ok;',
        'void lib_base_signal(void) { int local = 0; }',
        'int main(void) { return 0; }'
    ].join('\n'));
    write('src/lib/types/scalar_interface.h', 'typedef int native_word;');
    write('src/x86-debug/product/debug.h', 'void legacy_debug(void);');
    write('src/x86-debug/product/debug.c', 'static int old_counter;');
    write('src/ibmpc-product/hotkey.c', 'static int ibmpc_product_count;');
    write('test/lib/types/linux/probe.c', '#define _DEFAULT_SOURCE\nstatic int lib_types_linux_test_page;');
    write('test/x86-debug/product/probe.c', 'void legacy_debug(void) {}\nstatic int x86_debug_product_test_hits;');
    write('test/ibmpc-product/probe.c', '#define IBMPC_PRODUCT_TEST_CHECK(x) (x)');
    write('test/emulator/product/probe.h', [
        '#define lib_base_signal emulator_product_test_signal',
        'typedef void (*emulator_product_test_callback)(int arg);',
        'struct emulator_product_test_data { int field; };',
        'enum { EMULATOR_PRODUCT_TEST_A, EMULATOR_PRODUCT_TEST_B };'
    ].join('\n'));
    write('src/lib/ini/ini_interface.h', '#include <lib/types/scalar_interface.h>');
    write('src/lib/ini/private.h', '#include <lib/types/text_interface.h>');
    write('test/lib/ini/probe.c', '#include "lib/ini/private.h"');
    write('src/emulator/snapshot/snapshot_interface.h', '#include <emulator/machine/machine_interface.h>');
    write('src/emulator/snapshot/snapshot.c', '#include <lib/storage/file_interface.h>');
    write('test/emulator/snapshot/probe.c', '#include "emulator/snapshot/snapshot.c"');
    write('src/exe-nxvm/config.c', '#include <lib/ini/ini_interface.h>');
    write('src/app-softpc/product/extensions.c', '#include <emulator/snapshot/snapshot_interface.h>');
    write('src/app-softpc/compat/good.c', 'static int app_softpc_compat_state;');
    write('test/integration/app-softpc/legal.c', 'void integration_app_softpc_test_run(void) {}');
    check();
    for (const [probe] of probes)
        reject('test/app-softpc/machine/bad.c', '#include "../softpc.new/base/' + probe + '_interface.h"', /-> test\/app-softpc\/softpc\.new\/base/);
    reject('test/app-softpc/softpc.new/base/keymouse/bad.c', '#include "machine/debug_interface.h"', /-> src\/app-softpc\/machine/);
    reject('test/app-softpc/machine/event_queue_driver.c', '#include <softpc.new/host/inc/insignia.h>', /XP dependency/);
    reject('test/app-softpc/compat/quick_time_extra_smoke.c', '#include <softpc.new/host/inc/insignia.h>', /XP dependency/);
    write('test/app-softpc/machine/keyboard_driver.c', '#include "compat/bridge_interface.h"');
    reject('src/app-softpc/compat/bridge_interface.h', '#include <windows.h>', /native dependency/);
    reject('test/app-softpc/compat/bad.c', '#include "../fixture_execution_interface.h"', /-> test\/app-softpc\/fixture_execution_interface/);
    reject('test/app-softpc/product/bad.c', '#include "../compat/platform_probe_interface.h"', /-> test\/app-softpc\/compat\/platform_probe/);
    reject('test/app-softpc/compat/win32/bad.c', '#include "../media_fixture.h"', /-> test\/app-softpc\/compat\/media_fixture/);
    reject('test/app-softpc/compat/win32/bad.c', '#include "../dib_probe_interface.h"', /-> test\/app-softpc\/compat\/dib_probe/);
    reject('test/app-softpc/machine/bad.c', '#include "../compat/dib_probe_interface.h"', /-> test\/app-softpc\/compat\/dib_probe/);
    reject('test/app-softpc/machine/bad.c', '#include "../softpc.new/video_probe_interface.h"', /-> test\/app-softpc\/softpc\.new\/video_probe/);
    for (const token of ['PBITMAPINFO', 'BITMAPINFOHEADER', 'SMALL_RECT', 'RGBQUAD', 'HANDLE', 'PALETTEENTRY'])
        reject('test/app-softpc/machine/bad.c', token + ' app_softpc_machine_test_data;', /native operation/);
    for (const header of ['dib_surface', 'console'])
        reject('test/app-softpc/machine/bad.c', '#include "compat/' + header + '_interface.h"', /-> src\/app-softpc\/compat\//);
    reject('test/app-softpc/compat/bad.c', '#include "compat/dib_surface_interface.h"', /-> src\/app-softpc\/compat\/dib_surface/);
    reject('test/integration/app-softpc/bad.c', '#include "compat/console_interface.h"', /-> src\/app-softpc\/compat\/console_interface/);
    reject('test/app-softpc/machine/bad.c', '#include "../../kvm/base/window_frame_interface.h"', /-> test\/kvm\/base\/window_frame/);
    reject('test/lib/base/bad.c', '#include "../../app-softpc/fixture_execution_interface.h"', /-> test\/app-softpc\/fixture_execution_interface/);
    reject('test/lib/base/bad.c', '#include "compat/console_interface.h"', /-> src\/app-softpc\/compat\/console_interface/);
    reject('src/app-softpc/compat/bad.c', 'static int app_softpc_machine_state;', /requires owner app_softpc_compat/);
    reject('src/app-softpc/product/bad.h', '#define CONFIG_FILE 1', /requires owner app_softpc_product/);
    reject('test/app-softpc/compat/bad.c', 'static void probe(void) {}', /requires owner app_softpc_compat_test/);
    reject('test/integration/app-softpc/bad.c', 'int app_softpc_test_state;', /requires owner integration_app_softpc_test/);
    write('src/app-softpc/compat/audio.c', 'void GetPerfCounter(void);');
    check();
    reject('src/app-softpc/compat/audio.c', 'void GetPerfCounter2(void);', /requires owner app_softpc_compat/);
    reject('src/app-softpc/compat/audio.c', 'static void GetPerfCounter(void);', /requires owner app_softpc_compat/);
    for (const header of ['ibmpc-product/entry_interface.h', 'emulator/session/session_interface.h']) {
        write('src/' + header, '/* interface */');
        reject('src/app-softpc/machine/illegal.c', '#include <' + header + '>', /illegal\.c/);
    }
    const database = fixture.commands;
    write('compile_commands.json', JSON.stringify([{
        directory: root, file: 'test/ibmpc-product/peer.c', command: 'cc -I"' + root + '/src/lib/ini"'
    }]));
    write('test/ibmpc-product/peer.h', '#include <ini_interface.h>');
    reject('test/ibmpc-product/peer.c', '#include "peer.h"', /-> src\/lib\/ini\/ini_interface[.]h/);
    remove('test/ibmpc-product/peer.h');
    write('compile_commands.json', JSON.stringify([{
        directory: root, file: 'test/lib/ini/ini.c', command: 'cc', output: 'src/ibmpc-product/helper.obj'
    }]));
    assert.throws(check, /Build ownership:/);
    for (const owner of ['lib', 'kvm', 'emulator', 'x86-debug', 'ibmpc-product']) {
        const unit = { directory: root, file: 'src/' + owner + '/probe.c', command: 'cc' };
        for (const output of ['CMakeFiles/helper.dir/probe.obj', 'src/app-softpc/CMakeFiles/test.dir/probe.obj']) {
            write('compile_commands.json', JSON.stringify([{ ...unit, output }]));
            assert.throws(check, /Build ownership:/);
        }
        write('compile_commands.json', JSON.stringify([{ ...unit, output: 'src/' + owner + '/CMakeFiles/probe.dir/probe.obj' }]));
        check();
    }
    const driver = 'test/integration/app-softpc/command_provider_smoke.c';
    const compile = (file, flags) => write('compile_commands.json',
        JSON.stringify([{ directory: root, file, command: 'cc -O3 -UNDEBUG ' + flags }]));
    write(driver, '#include "fixture.h"');
    compile(driver, '-O1');
    write('test/integration/app-softpc/fixture.h', '#include "lib/base/sync_interface.h"');
    check(true);
    write('test/integration/app-softpc/fixture.h', '#include "embedded.c"');
    assert.throws(() => check(true), /embedded implementation/);
    remove('test/integration/app-softpc/fixture.h');
    for (const flags of ['-O1 -DNDEBUG', '-O1 -O0', '-O1 -include embedded.c', '']) {
        compile(driver, flags);
        assert.throws(() => check(true), /Driver options:/);
    }
    for (const file of ['src/app-softpc/machine/driver.c', 'test/app-softpc/machine/test.c',
        'build/generated.c', 'src/app-softpc/softpc.new/core.c']) {
        compile(file, '-O1');
        assert.throws(() => check(true), /Driver options:/);
    }
    for (const file of ['src/app-softpc/machine/driver.c', 'test/app-softpc/machine/pit_smoke.c',
        'test/app-softpc/compat/quick_time_smoke.c', 'test/app-softpc/machine/keyboard_driver.c']) {
        for (const flag of ['-include', '-imacros']) {
            compile(file, flag + ' windows.h');
            assert.throws(() => check(true), /Forced application include/);
        }
    }
    fixture.commands = database;
    write('test/integration/app-softpc/win32/process.c', '#include <windows.h>');
    write('test/lib/base/win32/probe.c', '#include "lib/base/win32/sync.c"');
    check();
    for (const header of ['windows.h', 'WinUser.h', 'unistd.h', 'sys/time.h',
        'lib\\types\\OS_SYNC_interface.h', 'lib/base/win32/sync.c', 'lib/base/linux/input.h'])
        reject('test/app-softpc/fixture.h', '#include /* native */ "' + header + '"', /native dependency/);
    for (const token of ['#if defined(_WIN32)', 'Sleep(5);', '_wremove(p);', 'lib_win32_get_tick_count();'])
        reject('test/integration/app-softpc/fixture.h', token, /native operation/);
    reject('test/lib/base/win32/foreign.c', '#include "lib/base/linux/sync.c"', /native dependency/);
    reject('test/lib/base/win32/foreign.c', '#include "lib/base/sync.c"', /foreign implementation/);
    reject('test/lib/base/win32/foreign.c', '#include "lib/window/win32/input.c"', /native dependency/);
    reject('test/app-softpc/compat/win32/foreign.c', '#include "compat/audio.c"', /foreign implementation/);
    reject('test/app-softpc/machine/foreign.c', '#include "emulator/session/session_interface.h"', /session_interface/);
    for (const [leaf, host] of [['linux', 'win32'], ['win32', 'linux']]) {
        const file = 'test/lib/base/' + leaf + '/binding.c';
        write(file, '/* controlled native test */');
        compile(file, '-Ibuild/include/' + host);
        assert.throws(check, /Foreign native binding/);
        compile(file, '-Ibuild/include/' + leaf + ' -Ibuild/include/' + host);
        check();
    }
    const unavailable = { directory: root, file: 'src/lib/window/linux/component.c', command: 'cc',
        output: 'test/kvm/CMakeFiles/kvm-test-window-component.dir/component.obj' };
    for (const change of [{}, { file: 'src/lib/window/win32/component.c' }, { output: 'test/kvm/helper.obj' }]) {
        write('compile_commands.json', JSON.stringify([{ ...unavailable, ...change }]));
        assert.throws(check, /Build ownership:/);
    }
    fixture.commands = database;
    for (const bad of [
        'static int kvm_base_test_count, extra;',
        'static void kvm_base_testify(void) {}',
        'static void lib_base_signal(void) {}',
        'void lib_base_signal_extra(void) {}',
        'typedef int (*callback)(int);',
        'typedef unsigned long value;',
        'struct probe { int field; };',
        'enum { KVM_BASE_TEST_FIRST, SECOND };',
        '#define CHECK(x) (x)'
    ]) reject('test/kvm/base/bad.c', bad, /requires owner kvm_base_test/);
    reject('test/lib/types/bad.h', 'typedef int native_word;', /native_word requires owner lib_types_test/);
    reject('test/lib/types/bad.c', 'static int lib_types_test_Bad;', /requires owner lib_types_test/);
    reject('test/lib/types/bad.c', '#define CHECK(x) (x)', /CHECK requires owner lib_types_test/);
    reject('test/lib/types/bad.h', 'void lib_test_guard(void);', /lib_test_guard requires owner lib_types_test/);
    reject('test/lib/types/linux/bad.c', '#define _DEFAULT_SOURCE_OTHER', /requires owner lib_types_test/);
    reject('test/x86-debug/product/bad.c', 'int old_counter;', /requires owner x86_debug_product_test/);
    reject('test/x86-debug/product/bad.c', 'static int old_counter;', /old_counter requires owner x86_debug_product_test/);
    reject('test/x86-debug/product/bad.c', 'void legacy_debugger(void) {}', /requires owner x86_debug_product_test/);
    reject('test/x86-debug/xasm32/bad.c', 'void x86_debug_test_run(void) {}', /requires owner x86_debug_xasm32_test/);
    reject('test/ibmpc-product/bad.c', 'int ibmpc_product_hits;', /requires owner ibmpc_product_test/);
    reject('src/ibmpc-product/bad.c', 'static int chord;', /chord requires owner ibmpc_product/);
    reject('src/lib/types-extra/bad.h', 'typedef int raw;', /raw requires owner lib_types_extra/);
    reject('src/lib/bad.h', '#define lib_lowercase 1', /requires owner lib/);
    write('src/lib/base/linux/module.c', '#define _GNU_SOURCE');
    reject('src/lib/base/linux/bad.c', '#define _GNU_SOURCE_EXTRA', /requires owner/);
    reject('src/lib/base/bad.c', '#define _GNU_SOURCE', /requires owner/);
    reject('test/lib/base/linux/bad.c', 'static int lib_base_test_hits;', /requires owner lib_base_linux_test/);
    reject('src/emulator/product/bad.c', 'static int emulator_product_id, stale;', /stale requires owner emulator_product/);
    reject('src/kvm/base/bad.h', 'enum { BAD };', /BAD requires owner kvm_base/);
    write('src/lib/audio/pcm/win32/legal.c', 'void lib_audio_pcm_open(void);\nstatic void lib_audio_pcm_win32_run(void);');
    reject('src/lib/audio/pcm/win32/bad.c', 'static void lib_audio_pcm_run(void);', /requires owner lib_audio_pcm_win32/);
    reject('src/kvm/base/bad.h', 'typedef struct kvm_baseball_tag value;', /requires owner kvm_base/);
    reject('src/emulator/session/bad.c', 'void emulator_presentation_create(void);', /requires owner emulator_session/);
    write('src/lib/base/win32/tags.c', 'struct external;\nstruct external *lib_base_external;\nstruct lib_base_win32_task { int id; };');
    for (const kind of ['struct', 'union', 'enum'])
        reject('src/lib/base/win32/bad.c', kind + ' base_sync_win32_task\n' +
            (kind === 'enum' ? '{ value };' : '{ int value; };'), /requires owner lib_base/);
    check();
    write('src/emulator/session/legal.h',
        'struct emulator_session_legal { kvm_session_options kvm; }; /* lib_bool full_screen; */');
    check();
    for (const field of ['lib_bool full_screen', 'lib_bool keep_mouse_capture_on_unfocus',
        'kvm_types_session_selection display', 'kvm_types_window_content_policy content_policy'])
        reject('src/ibmpc-product/probe.h', 'struct ibmpc_product_ui { ' + field + '; };', /embed kvm_session_options/);
    reject('src/emulator/session/probe.c', 'emulator_session_bind_presentation(s, ui);', /Session must construct/);
    reject('src/app-softpc/product/probe.c', 'void *p = &lib_console_write_text_frame;', /uncontrolled frame writer/);
    reject('test/integration/probe.c', 'kvm_base_frame_exchange_publish(e);', /uncontrolled frame writer/);

    for (const name of ['compat/platform_failure', 'compat/text_console_compat', 'softpc.new/base/ccpu386/probe']) {
        const path = 'test/app-softpc/' + name + '_smoke.c';
        reject(path, '#include <machine/machine_interface.h>\n');
        reject(path, 'void bad(void) { softpc_machine_reset(NULL); }', /raw machine call/);
    }
    const probe = 'src/app-softpc/machine/probe.c';
    write('src/app-softpc/compat/native_interface.h', '#include <Windows.h>');
    write('src/app-softpc/compat/raw.c', '#include "native_interface.h"');
    check();
    reject(probe, '#include "compat/native_interface.h"', /native dependency/);
    reject(probe, '#include "softpc.new/host/inc/nt_graph.h"', /XP dependency/);
    reject(probe, '#include /* SDK */ <WinUser.h>', /native dependency/);
    reject('src/app-softpc/product/probe.c', '#if defined(_WIN32)', /native operation/);
    reject(probe, '#include /* device */ "compat/device.h"', /compat\/device[.]h/);
    for (const ending of ['\n', '\r\n'])
        reject(probe, '#include \\' + ending + ' "compat/device.h"' + ending, /compat\/device[.]h/);
    for (const header of ['device.h', '../../../compat/device.h'])
        reject('src/app-softpc/machine/shadow.c', '#include <' + header + '>');
    reject('src/app-softpc/softpc.new/base/ccpu386/fpu.c', '#include <cfpu_def.h>');
    write('src/app-softpc/compat/sb_resources.h', '#include <app-softpc/sb_config_interface.h>');
    reject('test/app-softpc/product/config_smoke.c', '#include <compat/sb_resources.h>');
    write('src/lib/types/win32/clock_interface.h', '');
    write('src/lib/base/linux/probe_interface.h', '');
    write('src/lib/base/win32/legal.c', '#include "lib/types/os_clock_interface.h"\n');
    for (const [file, header] of [
        ['emulator/snapshot/probe.c', '../../ibmpc-product/entry_interface.h'],
        ['emulator/snapshot/probe_interface.h', 'x86-debug/product/debug_interface.h'],
        ['emulator/snapshot/probe.c', 'lib/storage/file.h'],
        ['emulator/snapshot/probe.c', 'kvm/session/session_interface.h'],
        ['emulator/snapshot/probe.c', 'lib/base/win32/clock_interface.h'],
        ['emulator/snapshot/probe.c', 'app-softpc/product/config_interface.h'],
        ['../test/emulator/snapshot/bad.c', 'ibmpc-product/entry_interface.h'],
        ['lib/ini/probe.c', 'lib/storage/file_interface.h'],
        ['emulator/snapshot/probe.c', 'lib/types/scalar_interface.h'],
        ['../test/emulator/snapshot/bad.c', 'lib/types/text_interface.h'],
        ['ibmpc-product/probe.c', 'Lib\\Ini\\ini_interface.h'],
        ['x86-debug/probe.c', '../lib/ini/ini_interface.h'],
        ['../test/emulator/bad.c', 'lib/ini/ini_interface.h'],
        ['lib/probe.c', 'lib/ini/ini_interface.h'],
        ['kvm/probe.c', 'lib/ini/ini_interface.h'],
        ['app-softpc/machine/probe.c', 'lib/ini/ini_interface.h'],
        ['app-softpc/product/probe.c', 'lib/ini/ini_interface.h'],
        ['app-softpc/product/probe.c', 'emulator/snapshot/snapshot_interface.h'],
        ['app-softpc/product/config.c', 'lib/ini/private.h'],
        ['app-softpc/product/config.c', 'lib/ini/ini_interface.h'],
        ['app-softpc/product/extensions.c', 'emulator/snapshot/snapshot.c'],
        ['app-softpc/product/extensions.c', 'lib/ini/ini_interface.h'],
        ['app-softpc/product/config.c', 'emulator/snapshot/snapshot_interface.h'],
        ['emulator/machine/probe.c', 'emulator/snapshot/snapshot_interface.h'],
        ['lib/base/win32/probe.c', 'lib/types/win32/clock_interface.h'],
        ['lib/storage/linux/probe_interface.h', 'lib/base/linux/probe_interface.h'],
        ['app-softpc/machine/probe.c', '../../lib/types/win32/clock_interface.h'],
        ['../test/integration/app-softpc/probe.c', 'Lib\\Base\\Linux\\probe_interface.h'],
        ['../test/app-softpc/machine/probe.c', 'lib/types/win32/clock_interface.h'],
        ['../test/app-softpc/compat/probe.c', 'machine/machine_interface.h'],
        ['app-softpc/softpc.new/base/ccpu386/other.c', 'cfpu_def.h'],
        ['app-softpc/softpc.new/base/system/example.c', 'compat/device.h'],
        ['app-softpc/machine/probe_interface.h', 'compat/device.h'],
        ['app-softpc/machine/probe.c', '../compat/device.h'],
        ['app-softpc/machine/probe.c', 'App-SoftPC\\Compat\\device.h'],
        ['app-softpc/machine/probe.c', 'compat/backend.c'],
        ['app-softpc/machine/probe.c', 'softpc.new/host/src/nt_sound.c'],
        ['app-softpc/machine/probe.c', 'lib/types/test_interface.h'],
        ['app-softpc/compat/probe.c', 'machine/machine_interface.h'],
        ['app-softpc/product/probe.c', 'compat/platform_interface.h'],
        ['../test/app-softpc/machine/probe.c', 'compat/device.h'],
        ['../test/integration/app-softpc/probe.c', 'compat/backend.c'],
        ['../test/integration/app-softpc/probe.c', 'machine/machine.h'],
        ['../test/integration/app-softpc/probe.c', 'lib/audio/pcm/stream.c'],
        ['../test/app-softpc/machine/probe.c', 'kvm/base/worker_interface.h'],
        ['app-softpc/machine/probe.c', 'KVM\\Base\\Frame_Exchange_interface.h'],
        ['app-softpc/machine/probe.c', '../../kvm/base/component_interface.h'],
        ['app-softpc/machine/probe.c', 'kvm/window/window_interface.h'],
        ['app-softpc/compat/probe.c', 'kvm/types/event_interface.h'],
        ['app-softpc/product/probe.c', 'kvm/session/session_interface.h'],
        ['../test/integration/app-softpc/probe.c', 'kvm/base/mailbox_interface.h'],
        ['app-softpc/product/config.c', 'ibmpc-product/hotkey_interface.h'],
        ['app-softpc/product/config.h', 'emulator/product/machine_interface.h'],
        ['app-softpc/product/config.c', 'app-softpc/product/composed_machine_interface.h'],
        ['app-softpc/product/extensions_interface.h', 'ibmpc-product/entry_interface.h'],
        ['app-softpc/product/config.c', 'compat/sb_resources.h'],
        ['app-softpc/product/config.c', 'sb_resources.h'],
        ['app-softpc/product/config.c', './App-SoftPC/Compat/sb_resources.h'],
        ['app-softpc/product/config.c', 'machine/vm_interface.h'],
        ['app-softpc/product/config.c', 'softpc.new/base/inc/cpu4.h'],
        ['app-softpc/sb_config_interface.h', 'compat/sb_resources.h'],
        ['app-softpc/product/config.c', '../machine/vm_interface.h'],
        ['app-softpc/product/main.c', 'app-softpc/machine/vm_interface.h'],
        ['app-softpc/product/composed_machine.h', 'app-softpc/machine/vm_interface.h'],
        ['app-softpc/product/main.c', 'app-softpc/compat/platform.h'],
        ['app-softpc/product/extensions.h', '../compat/platform.h'],
        ['app-softpc/machine/vm_interface.h', 'app-softpc/compat/platform.h'],
        ['app-softpc/machine/driver.c', 'app-softpc/product/config.h'],
        ['app-softpc/compat/platform.c', 'emulator/machine/machine_interface.h'],
        ['app-softpc/product/composed_machine.c', 'app-softpc/machine/driver.h'],
        ['app-softpc/compat/platform.c', '../machine/driver.h'],
        ['emulator/control.c', '../app-softpc/machine/vm_interface.h'],
        ['emulator/control.c', '../app-softpc/compat/platform.h'],
        ['emulator/control.c', 'app-softpc/softpc.new/base/inc/cpu4.h'],
        ['emulator/control.c', 'app-softpc/x86/config.h'],
        ['lib/boundary.c', '../kvm/types/event_interface.h'],
        ['kvm/control.c', '../emulator/machine/machine_interface.h'],
        ['lib/boundary.c', '../emulator/machine/machine_interface.h'],
        ['lib/boundary.c', '../app-softpc/machine/driver.h'],
        ['lib/boundary.c', 'app-softpc/compat/platform.h'],
        ['lib/boundary.c', 'app-softpc/softpc.new/base/inc/cpu4.h'],
        ['app-softpc/softpc.new/core.c', 'app-softpc/machine/driver.h'],
        ['app-softpc/softpc.new/core.c', 'emulator/machine/machine_interface.h'],
        ['emulator/control.c', '../x86-debug/product/protocol_interface.h'],
        ['lib/boundary.c', 'x86-debug/product/protocol_interface.h'],
        ['app-softpc/compat/platform.c', 'x86-debug/product/protocol_interface.h'],
        ['app-softpc/softpc.new/core.c', 'x86-debug/product/protocol_interface.h'],
    ]) reject('src/' + file, '#include "' + header + '"');
    reject('src/app-softpc/product/composed_machine.c', 'void f(void) { vm_driver_create(0, 0); }');
    reject('src/emulator/absolute.c', '#include "' + root + '/src/app-softpc/machine/driver.h"');
} finally {
    rmSync(root, { recursive: true });
}
