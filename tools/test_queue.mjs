import assert from 'node:assert/strict';
import { copyFileSync, mkdirSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';

function tier({ name, command }, props) {
    if (props.LABELS.includes('checks')) return 'checks';
    if (props.LABELS.includes('integration')) return 'L2';
    if (props.LABELS.includes('app-softpc')) return 'L1';
    if (!command.includes('-P') || command.at(-1).endsWith('/lifetime.cmake')) return 'L0';
    assert(command.at(-1).endsWith('.cmake'), 'Unknown shared script driver: ' + name);
    return 'verification';
}

export function queue(tests, groups) {
    const selected = new Set(Object.values(groups).flat());
    const jobs = [];
    for (const test of tests) {
        if (!selected.delete(test.name)) continue;
        const props = Object.fromEntries(test.properties.map(p => [p.name, p.value]));
        const level = tier(test, props);
        jobs.push({ name: test.name, command: [...test.command], props, level });
    }
    assert.equal(selected.size, 0, 'Missing selected test');
    return jobs;
}

function quote(value) {
    const text = Array.isArray(value) ? value.join(';') : String(value);
    assert(!text.includes(']==]'));
    return '[==[' + text + ']==]';
}

// Preserve the registered command and properties in a fresh CTest directory.
// Per-run cost history must not let a previous failure jump ahead of L1.
export function prepare(jobs, run, product) {
    const lines = [];
    for (const [i, { name, command, props }] of jobs.entries()) {
        const work = join(run, 'work', String(i)).replaceAll('\\', '/');
        mkdirSync(work, { recursive: true });
        if (command.some(arg => arg.startsWith('-DSNAPSHOT_WORKING_DIRECTORY=')))
            mkdirSync(join(work, 'fixture'));
        props.WORKING_DIRECTORY = work;
        if (name.startsWith('integration/app-softpc/package_smoke')) {
            copyFileSync(product.exe, join(work, 'softpc32.exe'));
            copyFileSync(join(dirname(product.exe), 'softpc.ini'), join(work, 'softpc.ini'));
        }
        const args = command.map(arg => arg.replace(/^(-D(?:SNAPSHOT_WORKING_DIRECTORY|SELF_TEST_ROOT|PROBE_ROOT|TEST_WORK_DIR)=).+$/, '$1' + work + '/fixture'));
        const options = Object.entries(props).flatMap(([key, value]) => [key, quote(value)]);
        lines.push('add_test(' + [name, ...args].map(quote).join(' ') + ')',
            'set_tests_properties(' + quote(name) + ' PROPERTIES ' + options.join(' ') + ')');
    }
    writeFileSync(join(run, 'CTestTestfile.cmake'), lines.join('\n') + '\n');
}
