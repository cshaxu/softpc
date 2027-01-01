import assert from 'node:assert/strict';
import { layers } from '../coverage.mjs';
import { buildWork, recordPerformance } from '../performance.mjs';

const rows = [
    '21\t28\t0\tsrc/exe-nxvm/libnxvm32.dll.a\t3',
    '21\t28\t0\tpackage/nxvm32.exe\t3',
    '6\t21\t0\tsrc/exe-nxvm/CMakeFiles/exe-nxvm.dir/main.c.obj\t2',
    '0\t5\t0\tO:/build/CMakeFiles/cmake.verify_globs\t1',
    '6\t36\t0\tsrc/lib/liblib-base.a\t0'
];
const app = ['app-softpc'];
assert.throws(() => buildWork(app, rows.slice(0, 2)), /Missing Ninja/);
const work = buildWork(app, rows);
assert.deepEqual(work, { steps: 3, objects: 1, links: 1, archives: 0, slot: 0.027 });
for (const output of ['src/lib/liblib-base.a', 'test/kvm/test.exe', 'src/exe-nxvm/config.c.obj'])
    assert.throws(() => buildWork(app, ['1\t3\t0\t' + output + '\t4', ...rows]), /Unexpected inner rebuild/);

const report = {
    entry: 'delivery', operation: 'full', owners: layers, omittedChecks: [],
    buildWork: { ...work, objects: 2, links: 3 },
    seconds: { build: 3, checks: 5, inventory: 0.25, L0: 4, local: 24, L1: 6, L2: 21 },
    wallSeconds: 38
};
const phases = { checks: [{ name: 'gate', time: 1 }], L0: [{ name: 'unit', time: 2 }], L1: [{ name: 'app', time: 25 }], L2: [{ name: 'guest', time: 16 }] };
recordPerformance(report, phases, 1);
assert.equal(report.performance.timings.checks.slot, 1.25);
assert.equal(report.performance.timings.checks.wall, 5.25);
assert.equal(report.performance.warnings.length, 2);
for (const partial of [{ owners: app }, { omittedChecks: ['gate'] }, { operation: 'small' }, { buildWork: work }]) {
    const sample = { ...report, ...partial };
    recordPerformance(sample, phases, 1);
    assert.equal(sample.performance.hot, false);
    assert.deepEqual(sample.performance.warnings, []);
}
