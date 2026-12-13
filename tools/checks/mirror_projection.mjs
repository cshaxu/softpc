import assert from 'node:assert/strict';
import { selectedBodies } from '../mirror-projection.mjs';

const result = selectedBodies('head\n#ifdef A\nold excluded\n#else\nold live\n#endif\ntail\n',
    'head\r\n#ifdef A\r\n#error unsupported\r\n#else\r\n#line 7\r\nnew live\r\n#endif\r\ntail\r\n');
assert.equal(result.original, 'head\nold live\ntail\n');
assert.equal(result.current, 'head\nnew live\ntail\n');
assert.deepEqual(result.originalLines, [1, 5, 7]);
assert.deepEqual(result.currentLines, [1, 6, 8]);

assert.deepEqual(selectedBodies('#if A\n#if B\nhidden\n#endif\n#else\n live \n#endif\n',
    '#if A\n#error unsupported\n#else\n live \n#endif\n').original, ' live \n');
assert.equal(selectedBodies('#if A\nold\n#elif B\nkeep\n#else\nlast\n#endif\n',
    '#if A\n#error unsupported\n#elif B\nkeep\n#else\nlast\n#endif\n').original, 'keep\nlast\n');
assert.equal(selectedBodies('/* original */\nfoo();\n',
    '/* local */\n foo();\n').current, '/* local */\n foo();\n');

// A new local CPU guard retains its selected body; it is not a free exclusion.
assert.equal(selectedBodies('first\nsecond\n', 'first\n#ifdef SPC486\nsecond\n#endif\n').current,
    'first\nsecond\n');
assert.equal(selectedBodies('#if A && \\\n B\nbody\n#endif\n',
    '#if A && \\\n B\nbody\n#endif\n').current, 'body\n');
assert.throws(() => selectedBodies('#if A\nx\n', 'x\n'), /Unclosed/);
assert.throws(() => selectedBodies('#else\nx\n', 'x\n'), /Unmatched/);
assert.throws(() => selectedBodies('x\n', '#if A\nx\n#endif\n#if B\ny\n#endif\n'), /Ambiguous/);
assert.throws(() => selectedBodies('#if A\nx\n#endif\n', '#if A\nx\n#else\ny\n#endif\n'), /arms/);
console.log('Mirror projection selection, line mapping, preservation and rejection controls passed');
