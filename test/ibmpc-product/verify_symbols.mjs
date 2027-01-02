import { checkNames, packageSources } from '../lib/support/verify_symbols.mjs';

checkNames(packageSources('ibmpc-product'), { providers: process.argv.slice(2) });
