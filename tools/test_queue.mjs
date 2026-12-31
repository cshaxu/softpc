import { productTest } from './coverage.mjs';
import assert from 'node:assert/strict';
import { copyFileSync, mkdirSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';

// Never return a failed run while the other CTest tree is still in use.
export async function runSuites(shared, local) {
    const results = await Promise.allSettled([shared(), local()]);
    const failures = results.filter(r => r.status === 'rejected').map(r => r.reason);
    if (failures.length === 1) throw failures[0];
    if (failures.length) throw new AggregateError(failures, failures.map(e => e.message).join('\n'));
}

export function queue(tests, groups) {
    const pending = new Set(groups.integration);
    const jobs = [];
    for (const test of tests) {
        const props = Object.fromEntries(test.properties.map(p => [p.name, p.value]));
        assert(productTest(props.LABELS), test.name);
        const level = props.LABELS.includes('unit') ? 'L1' : 'L2';
        if (level === 'L1') {
            if (!groups.unit.includes(test.name)) continue;
            assert(!props.RESOURCE_LOCK && !props.DEPENDS && (props.PROCESSORS ?? 1) === 1, test.name);
        } else if (!pending.delete(test.name)) continue;
        const cost = props.COST ?? 0;
        assert(cost >= 0 && cost < 300);
        props.COST = level === 'L1' ? 300 + cost : cost;
        jobs.push({ name: test.name, command: [...test.command], props, level });
    }
    assert.equal(pending.size, 0, 'Missing integration');
    return jobs.sort((a, b) => b.props.COST - a.props.COST);
}

function quote(value) {
    const text = Array.isArray(value) ? value.join(';') : String(value);
    assert(!text.includes(']==]'));
    return '[==[' + text + ']==]';
}

// Preserve the registered command and properties in a fresh CTest directory.
// Per-run cost history must not let a previous failure jump ahead of L1.
export function prepare(jobs, run, product, integrations) {
    const lines = [];
    for (const [i, { name, command, props }] of jobs.entries()) {
        // CTest backfills free slots ahead of a waiting two-slot guest.
        // Pair low-priority background work, leaving native locks intact.
        if (integrations && (props.COST ?? 0) <= 1 && !props.RESOURCE_LOCK) props.PROCESSORS ??= 2;
        const work = join(run, 'work', String(i)).replaceAll('\\', '/');
        mkdirSync(work, { recursive: true });
        if (command.some(arg => arg.startsWith('-DSNAPSHOT_WORKING_DIRECTORY=')))
            mkdirSync(join(work, 'fixture'));
        props.WORKING_DIRECTORY = work;
        if (name === 'checks/test_registration')
            command.splice(2, 2, '--inventory', join(run, 'inventory.json'));
        if (name === 'integration/dll-softpc/package_smoke') {
            copyFileSync(product.exe, join(work, 'nxvm32.exe'));
            copyFileSync(product.dll, join(work, 'softpc32.dll'));
            copyFileSync(join(dirname(product.exe), 'nxvm.ini'), join(work, 'nxvm.ini'));
        }
        const fixture = name === 'host.integration/loader' ? '/host-loader' : '/fixture';
        const args = command.map(arg => arg.replace(/^(-D(?:SNAPSHOT_WORKING_DIRECTORY|SELF_TEST_ROOT|PROBE_ROOT|WORK|TEST_WORK_DIR)=).+$/, '$1' + work + fixture));
        const options = Object.entries(props).flatMap(([key, value]) => [key, quote(value)]);
        lines.push('add_test(' + [name, ...args].map(quote).join(' ') + ')',
            'set_tests_properties(' + quote(name) + ' PROPERTIES ' + options.join(' ') + ')');
    }
    writeFileSync(join(run, 'CTestTestfile.cmake'), lines.join('\n') + '\n');
}

export function verifyStarts(jobs, output) {
    const pending = new Map(jobs.map(j => [j.name, j.level]));
    let last = 'L1';
    for (const [, name] of output.matchAll(/^\s*Start\s+\d+:\s+(\S+)\s*$/gm)) {
        const level = pending.get(name);
        assert(pending.delete(name), 'Unexpected start: ' + name);
        if (!level) continue; // Repository checks may start in either tier.
        assert(level >= last, 'Out-of-order start: ' + name);
        last = level;
    }
    assert.equal(pending.size, 0, 'Incomplete start sequence');
}
