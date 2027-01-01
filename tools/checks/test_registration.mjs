import { readFileSync } from 'node:fs';
import { execFileSync } from 'node:child_process';
import { normalize } from 'node:path';

const [ctest, directory, ...expected] = process.argv.slice(2);
const tests = ctest === '--inventory' ? JSON.parse(readFileSync(directory, 'utf8')) : JSON.parse(execFileSync(ctest,
    ['--test-dir', directory, '--show-only=json-v1'], { encoding: 'utf8' })).tests;
// Layout owns the Lib dependency graph. Corpus owns KVM boundaries.
for (const name of ['checks/standalone_source_boundary', 'kvm.corpus', 'lib.types-layout', 'lib.manifest', 'exe-nxvm.services']) {
    const test = tests.find(t => t.name === name);
    if (!test?.properties.some(p => p.name === 'LABELS' && p.value.includes(name.startsWith('checks/') ? 'checks' : 'unit')))
        throw new Error('Missing mandatory shared check: ' + name);
}
const registered = new Set();
const invocations = new Set();
for (const { name, command, properties } of tests) {
    const owner = /^(integration\/)?(app-softpc|exe-nxvm)\//.exec(name);
    if (!owner) continue;
    const labels = properties.find(p => p.name === 'LABELS').value;
    if (!labels.includes(owner[2]) || !labels.includes(owner[1] ? 'integration' : 'unit'))
        throw new Error('Test ownership mismatch: ' + name);
    if (command[0].endsWith('-tests.exe') && (command.length !== 2 || command[1] !== name))
        throw new Error('Expected a single exact test selector: ' + name);
    const invocation = JSON.stringify(command);
    if (invocations.has(invocation)) throw new Error('Duplicate test invocation: ' + name);
    invocations.add(invocation);
    const desktop = labels.includes('desktop');
    if (desktop !== command[0].endsWith('/integration-app-softpc-test-desktop.exe'))
        throw new Error('Desktop isolation mismatch: ' + name);
    if (desktop) registered.add(normalize(command[0]));
    if (owner[2] === 'exe-nxvm') continue;
    const program = command.find(arg => arg.startsWith('-DPROGRAM='));
    registered.add(normalize(program ? program.slice(10) : command[desktop ? 1 : 0]));
}
for (const path of expected)
    if (!registered.has(normalize(path))) throw new Error('Unregistered test executable: ' + path);
