import { checkNames, packageSources } from '../lib/support/verify_symbols.mjs';

checkNames(packageSources('x86-debug'), { providers: process.argv.slice(2).filter(Boolean), legacy: /^src\/x86-debug\// });
