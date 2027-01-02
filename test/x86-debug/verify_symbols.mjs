import { checkNames, packageSources } from '../lib/support/verify_symbols.mjs';

checkNames(packageSources('x86-debug'), {
    legacy: /^src\/x86-debug\//,
    allow: (file, name, kind) => kind === 'macro' && (
        (file === 'test/x86-debug/product/linear_smoke.c' && name === 'emulator_machine_debug_acquire') ||
        (file === 'test/x86-debug/product/output_smoke.c' && name === 'emulator_machine_debug_cancel'))
});
