import { checkNames, packageSources } from '../lib/support/verify_symbols.mjs';

checkNames(packageSources('ibmpc-product'), {
    allow: (file, name, kind) => kind === 'macro' && file === 'test/ibmpc-product/debug_result_smoke.c' &&
        name === 'x86_debug_observe_machine'
});
