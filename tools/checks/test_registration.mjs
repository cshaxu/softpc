import { execFileSync } from 'node:child_process';
import { expectedTests, layers, plan } from '../coverage.mjs';

// Explicit standalone inspection of a configured and built tree.
const [ctest, tree] = process.argv.slice(2);
const { tests } = JSON.parse(execFileSync(ctest,
    ['--test-dir', tree, '--show-only=json-v1'], { encoding: 'utf8' }));
plan(tests, 'full', [], layers, expectedTests(tree));
