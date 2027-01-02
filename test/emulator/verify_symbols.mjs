import { checkNames, packageSources } from '../lib/support/verify_symbols.mjs';

checkNames(packageSources('emulator'), { providers: process.argv.slice(2) });
