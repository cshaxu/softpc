import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { join, normalize } from 'node:path';

// Each row lists a changed owner followed by all affected consumers.
const scopes = readFileSync(new URL('./layers.txt', import.meta.url), 'utf8').trim()
    .split(/\r?\n/).map(row => row.split(/\s+/));
export const layers = scopes.map(([owner]) => owner);

export function selection(args) {
    const index = args.indexOf('--from');
    if (index < 0) return { args, owners: layers };
    const first = layers.indexOf(args[index + 1]);
    assert(first >= 0, 'Expected --from ' + layers.join(', '));
    return { args: args.slice(0, index).concat(args.slice(index + 2)), owners: scopes[first] };
}

// The repository gates inspect the candidate. These probes inspect the
// tools themselves, so an ordinary product edit need not exercise them.
const toolTests = new Map([
    ['checks/mirror_projection', /^tools\/(?:(?:checks\/)?mirror_projection|Audit-MirrorDiff)\.mjs$/],
    ['checks/cvid_templates', /^(?:src\/app-softpc\/cvidc\/|tools\/(?:cvid_sources\.cmake|mvdm-templates\/|checks\/cvid_)|docs\/etc\/evidence\/softpc\/m9-t101-s15-units\.tsv$)/],
    ['checks/qualification', /^(?:CMakePresets\.json$|tools\/(?:(?:performance|qualify|handoff|test_package|test_queue)\.mjs|[^/]+\.cmd|Publish\.cmake|layers\.txt|checks\/(?:qualification|performance|build_timestamp|test_registration)\.))/],
    ['checks/build_cleanup/selftest', /^tools\/(?:Clean-Build|checks\/build_cleanup_selftest)\./],
    ['checks/documentation_governance/selftest', /^tools\/Verify-DocumentationGovernance\./],
    ['checks/build_ownership_negative', /^(?:tools\/layers\.txt|(?:tools|test\/integration)\/.*\.cmake|src\/lib\/verify_system_links\.)/],
    ['checks/x86_boundary_negative', /^tools\/checks\/(?:x86_boundary[_.]|app_bindings\.txt$)/],
    ['checks/inward_component_boundaries/selftest', /^(?:tools\/(?:layers\.txt$|checks\/inward_component_(?:boundaries[_.]|frontend\.))|src\/lib\/verify_fixed_scalars\.cmake$)/],
    ['checks/lib_types_base_convergence_negative', /^(?:tools\/checks\/(?:lib_types_base_convergence[_.]|standalone_source_boundary\.)|src\/lib\/verify_(?:vocabulary|fixed_scalars)\.cmake$)/],
    ['checks/xp_mirror/selftest', /^tools\/checks\/xp_mirror[_.]/]
]);

export function selectChecks(checks, changes, allTools = false) {
    if (!changes.some(path => /[.]md$/i.test(path)))
        checks = checks.filter(name => name !== 'checks/documentation_links' && name !== 'checks/documentation_governance');
    if (allTools || changes.some(path => /^(?:CMakeLists\.txt$|tools\/coverage\.mjs$|tools\/checks\/fixture_check\.cmake$|src\/lib\/verify_diagnostic\.cmake$)/.test(path)))
        return checks;
    return checks.filter(name => !toolTests.has(name) || changes.some(path => toolTests.get(name).test(path)));
}

const suites = ['small', 'full'];
const testScopes = [...suites, 'unit', 'integration'];

export function request(entry, operation, args) {
    const delivery = entry === 'delivery';
    let previous = null;
    let scope = operation;
    let names = args;
    if (delivery && ['publish', 'test'].includes(operation)) {
        [previous, ...names] = args;
        assert(previous, 'Specify the preceding run directory name');
        if (operation === 'test') [scope = 'full', ...names] = names;
    }
    if (entry === 'package') {
        assert(['test', 'all'].includes(scope) && !names.length);
        return { scope, names, previous };
    }
    if (!delivery && /^L/i.test(scope)) {
        const levels = [scope, ...names].map(arg => arg.toUpperCase());
        assert(levels.every(level => /^L[012]$/.test(level)) && new Set(levels).size === levels.length,
            'Specify distinct levels L0, L1, L2');
        return { scope: 'levels', names: levels, previous };
    }
    const phases = delivery && ['build', 'publish'].includes(operation);
    const allowed = delivery ? suites : testScopes;
    assert(phases || allowed.includes(scope), 'Invalid scope: ' + scope);
    assert.equal(names.length, 0, 'Unexpected suite arguments');
    return { scope, names, previous };
}

// Only product tests are relocated out of the shared build tree.
export const productTest = labels => labels.includes('app-softpc') || labels.includes('integration');

export function expectedTests(tree) {
    return readFileSync(join(tree, 'expected-tests.txt'), 'utf8').trim().split(/\r?\n/);
}

function registerProduct(name, command, labels, owner, invocations, pending) {
    if (command[0].endsWith('-tests.exe'))
        assert(command.length === 2 && command[1] === name, 'Expected a single exact test selector: ' + name);
    const invocation = JSON.stringify(command);
    assert(!invocations.has(invocation), 'Duplicate test invocation: ' + name);
    invocations.add(invocation);
    const desktop = labels.includes('desktop');
    const launch = command[0].endsWith('/test-launcher.exe');
    const nested = command.some(arg => /^-DLAUNCHER=.+\/test-launcher\.exe$/.test(arg));
    const packageTest = name === 'integration/app-softpc/package_smoke';
    assert.equal(launch, desktop && !packageTest, 'Desktop isolation mismatch: ' + name);
    assert.equal(nested, packageTest || name === 'integration/exe-nxvm/loader' ||
        name.endsWith('_cross_process'), 'Nested isolation mismatch: ' + name);
    assert.equal(command.includes('--private-geometry'), /\/(lib|kvm)_console_broker_display_smoke$/.test(name),
        'Console geometry mismatch: ' + name);
    if (owner === 'exe-nxvm') return;
    const program = command.find(arg => arg.startsWith('-DPROGRAM='));
    pending.delete(normalize(program ? program.slice(10) : command[launch ? 1 : 0]));
}

function classify(tests, owners, sharedOnly, expected) {
    const pending = new Set(expected?.map(normalize));
    const invocations = new Set();
    const registered = new Map();
    const groups = { checks: [], unit: [], integration: [] };
    const labels = new Set();
    const missing = new Set(owners);
    if (sharedOnly) missing.delete('app-softpc');
    for (const { name, properties, command } of tests) {
        const { LABELS, DISABLED, PROCESSORS = 1 } = Object.fromEntries(properties.map(p => [p.name, p.value]));
        registered.set(name, LABELS);
        if (sharedOnly && (LABELS.includes('checks') || productTest(LABELS))) continue;
        assert.equal(PROCESSORS, 1, 'Expected one slot: ' + name);
        const kinds = Object.keys(groups).filter(k => LABELS.includes(k));
        assert.equal(kinds.length, 1, 'Invalid registration: ' + name);
        const owner = /^(integration\/)?(app-softpc|exe-nxvm)\//.exec(name);
        if (kinds[0] === 'integration') assert(owner?.[1], 'Shared integration: ' + name);
        if (owner) {
            assert(LABELS.includes(owner[2]) && kinds[0] === (owner[1] ? 'integration' : 'unit'),
                'Test ownership mismatch: ' + name);
            if (expected) registerProduct(name, command, LABELS, owner[2], invocations, pending);
        }
        if (LABELS.includes('desktop') || LABELS.includes('native_audio'))
            assert.equal(kinds[0], 'integration', 'Native resource outside integration: ' + name);
        if (kinds[0] !== 'checks') {
            const matches = layers.filter(k => LABELS.includes(k));
            assert.equal(matches.length, 1, 'Invalid owner: ' + name);
            if (kinds[0] === 'unit') {
                if (!owners.includes(matches[0])) continue;
                missing.delete(matches[0]);
            }
        }
        assert(command?.length && !DISABLED, 'Unavailable test: ' + name);
        groups[kinds[0]].push(name);
        if (kinds[0] === 'integration') LABELS.forEach(label => labels.add(label));
    }
    assert.equal(registered.size, tests.length, 'Duplicate test name');
    if (expected) {
        assert(!pending.size, 'Unregistered test executable: ' + [...pending].join(', '));
        for (const name of ['checks/standalone_source_boundary', 'checks/inward_component_boundaries', 'kvm.corpus', 'lib.types-layout', 'lib.manifest', 'exe-nxvm.services'])
            assert(registered.get(name)?.includes(name.startsWith('checks/') ? 'checks' : 'unit'),
                'Missing mandatory shared check: ' + name);
    }
    assert(!missing.size, 'Missing unit owner: ' + [...missing].join(', '));
    if (sharedOnly) {
        assert(groups.unit.length, 'Missing L0');
        return groups;
    }
    for (const group of Object.values(groups)) assert(group.length, 'Missing execution class');
    assert(groups.integration.includes('integration/exe-nxvm/loader'), 'Missing host loader');
    for (const label of ['desktop', 'native_audio']) assert(labels.has(label), 'Missing ' + label);
    for (const cpu of ['spc386', 'spc486'])
        assert(groups.unit.some(n => n.endsWith('_' + cpu)), 'Missing ' + cpu);
    return groups;
}

export function plan(tests, scope, names, owners = layers, expected) {
    assert([...testScopes, 'levels', 'publish'].includes(scope), 'Invalid test plan');
    if (scope === 'levels' && names.length === 1 && names[0] === 'L0')
        return classify(tests, owners, true);
    const groups = classify(tests, owners, false, expected);
    if (scope === 'levels') {
        const app = new Set(tests.filter(t => t.properties.some(p =>
            p.name === 'LABELS' && productTest(p.value))).map(t => t.name));
        const level = name => app.has(name) ? 'L1' : 'L0';
        for (const tier of names)
            if (tier !== 'L2') assert(groups.unit.some(name => level(name) === tier), 'Missing ' + tier);
        groups.unit = groups.unit.filter(name => names.includes(level(name)));
        if (!names.includes('L1')) groups.checks = [];
        if (!names.includes('L2')) groups.integration = [];
    }
    if (scope === 'small' || scope === 'unit') groups.integration = [];
    if (scope === 'integration') return { ...groups, checks: [], unit: [] };
    return groups;
}

// Consume each started case exactly once. JUnit order can differ from launch order.
export function reconcile(pending, xml) {
    assert(!/<(?:skipped|failure|error)\b/.test(xml) && xml.includes('</testsuite>'), 'Invalid test report');
    const phases = {};
    for (const [tag] of xml.matchAll(/<testcase\b[^>]*>/g)) {
        assert(/\sstatus="run"/.test(tag), tag);
        const name = tag.match(/\sname="([^"]+)"/)[1];
        const time = Number(tag.match(/\stime="([^"]+)"/)?.[1]);
        assert(Number.isFinite(time) && time >= 0, tag);
        const item = pending.get(name);
        assert(pending.delete(name), 'Unexpected result: ' + name);
        const { level, start } = item;
        const phase = phases[level] ??= { count: 0, slot: 0, first: start, last: start };
        ++phase.count;
        phase.slot += time;
        phase.first = Math.min(phase.first, start);
        phase.last = Math.max(phase.last, start + 1000 * time);
        if (!phase.peak || time > phase.peak.time) phase.peak = { name, time };
    }
    assert.equal(pending.size, 0, 'Incomplete test report');
    return phases;
}
