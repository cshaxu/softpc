import { checkNames, packageSources } from './support/verify_symbols.mjs';

checkNames(packageSources('lib'), { legacy: /^src\/lib\/types\// });
