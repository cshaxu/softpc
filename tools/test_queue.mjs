import { productTest } from './coverage.mjs';
import assert from 'node:assert/strict';
import { copyFileSync, linkSync, mkdirSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';

export function queue(tests, groups) {
    const tier = 300;
    const pending = new Set(groups.integration);
    const jobs = [];
    for (const test of tests) {
        const props = Object.fromEntries(test.properties.map(p => [p.name, p.value]));
        assert(productTest(props.LABELS), test.name);
        const level = props.LABELS.includes('unit') ? 'L1' : 'L2';
        if (level === 'L1') {
            if (!groups.unit.includes(test.name)) continue;
            assert(!props.RESOURCE_LOCK && !props.DEPENDS, test.name);
        } else if (!pending.delete(test.name)) continue;
        const cost = props.COST ?? 0;
        assert(cost >= 0 && cost < tier);
        // Run long units first alone, or last to overlap them with integration.
        const unitCost = groups.integration.length ? 2 * tier - cost : tier + cost;
        props.COST = level === 'L1' ? unitCost : cost;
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
export function prepare(jobs, run, product, sharedDirs) {
    const lines = [];
    for (const [i, { name, command, props }] of jobs.entries()) {
        const work = join(run, 'work', String(i)).replaceAll('\\', '/');
        mkdirSync(work, { recursive: true });
        if (command.some(arg => arg.startsWith('-DSNAPSHOT_WORKING_DIRECTORY=')))
            mkdirSync(join(work, 'fixture'));
        props.WORKING_DIRECTORY = work;
        if (name === 'checks/test_registration')
            command.splice(2, 2, '--inventory', join(run, 'inventory.json'));
        if (name === 'integration/app-softpc/package_smoke') {
            linkSync(product.exe, join(work, 'nxvm32.exe'));
            linkSync(product.dll, join(work, 'softpc32.dll'));
            copyFileSync(join(dirname(product.exe), 'nxvm.ini'), join(work, 'nxvm.ini'));
        }
        const fixture = name === 'integration/exe-nxvm/loader' ? '/host-loader' : '/fixture';
        const args = command.map(arg => arg.replace(/^(-D(?:SNAPSHOT_WORKING_DIRECTORY|SELF_TEST_ROOT|PROBE_ROOT|WORK|TEST_WORK_DIR)=).+$/, '$1' + work + fixture));
        const options = Object.entries(props).flatMap(([key, value]) => [key, quote(value)]);
        lines.push('add_test(' + [name, ...args].map(quote).join(' ') + ')',
            'set_tests_properties(' + quote(name) + ' PROPERTIES ' + options.join(' ') + ')');
    }
    // Enter CTest's original package directories, including their own fixtures.
    for (const dir of sharedDirs) lines.push('subdirs(' + quote(dir.replaceAll('\\', '/')) + ')');
    writeFileSync(join(run, 'CTestTestfile.cmake'), lines.join('\n') + '\n');
}

export function verifyStarts(levels, starts) {
    let integration = false;
    const launch = new Map();
    for (const [name, time] of starts) {
        assert(levels.has(name) && !launch.has(name), 'Unexpected start: ' + name);
        launch.set(name, time);
        const level = levels.get(name);
        if (level === 'L2') integration = true;
        if (level === 'L1') assert(!integration, 'Out-of-order start: ' + name);
    }
    assert.equal(launch.size, levels.size, 'Incomplete start sequence');
    return launch;
}
