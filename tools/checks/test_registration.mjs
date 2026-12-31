import { readFileSync } from 'node:fs';
import { execFileSync } from 'node:child_process';
import { normalize } from 'node:path';

const [ctest, directory, ...expected] = process.argv.slice(2);
const tests = ctest === '--inventory' ? JSON.parse(readFileSync(directory, 'utf8')) : JSON.parse(execFileSync(ctest,
    ['--test-dir', directory, '--show-only=json-v1'], { encoding: 'utf8' })).tests;
// These mandatory checks also own positive scans in embedded shared suites.
for (const name of ['checks/standalone_source_boundary', 'kvm.naming', 'lib.types-layout', 'lib.component-dag', 'exe-nxvm.services']) {
    const test = tests.find(t => t.name === name);
    if (!test?.properties.some(p => p.name === 'LABELS' && p.value.includes(name.startsWith('checks/') ? 'checks' : 'unit')))
        throw new Error('Missing mandatory shared check: ' + name);
}
const registered = new Set();
const invocations = new Set();
for (const { name, command, properties } of tests) {
    if (!command || !/^(integration\/)?dll-softpc\//.test(name)) continue;
    if (command[0].endsWith('-tests.exe') && (command.length !== 2 || command[1] !== name))
        throw new Error('Expected a single exact test selector: ' + name);
    const invocation = JSON.stringify(command);
    if (invocations.has(invocation)) throw new Error('Duplicate test invocation: ' + name);
    invocations.add(invocation);
    const desktop = properties.some(p => p.name === 'LABELS' && p.value.includes('desktop'));
    if (desktop !== command[0].endsWith('/integration-dll-softpc-test-desktop.exe'))
        throw new Error('Desktop isolation mismatch: ' + name);
    if (desktop) registered.add(normalize(command[0]));
    const program = command.find(arg => arg.startsWith('-DPROGRAM='));
    registered.add(normalize(program ? program.slice(10) : command[desktop ? 1 : 0]));
}
for (const path of expected)
    if (!registered.has(normalize(path))) throw new Error('Unregistered test executable: ' + path);
