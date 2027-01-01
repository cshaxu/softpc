import assert from 'node:assert/strict';
import { layers } from '../coverage.mjs';
import { buildWork, hotFull, recordPerformance } from '../performance.mjs';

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
// Keep one command even if an intervening record separates its outputs.
assert.deepEqual(buildWork(app, [rows[0], rows[2], rows[1], ...rows.slice(3)]), work);
assert.deepEqual(work, { steps: 3, objects: 1, links: 1, archives: 0, slot: 0.027 });
for (const output of ['src/lib/liblib-base.a', 'test/kvm/test.exe', 'src/exe-nxvm/config.c.obj'])
    assert.throws(() => buildWork(app, ['1\t3\t0\t' + output + '\t4', ...rows]), /Unexpected inner rebuild/);

const full = { owners: layers, operation: 'full' };
assert(hotFull(full, true));
assert(!hotFull(full, false));
assert(!hotFull({ ...full, owners: app }, true));
assert(!hotFull({ ...full, operation: 'small' }, true));

const report = {
    performance: { hot: true, copied: 1 }, omittedChecks: [], stages: { checks: 1, L1: 1 },
    buildWork: { ...work, objects: 2, links: 3 },
    seconds: { build: 3, inventory: 0.25, plan: 0.1, prepare: 0.05, media: 0.02 }, wallSeconds: 38
};
const phases = { checks: { count: 1, first: 0, last: 5000, slot: 1 }, L1: { count: 1, first: 0, last: 25000, slot: 25 } };
recordPerformance(report, phases);
const { timings, warnings } = report.performance;
assert.deepEqual(timings.foundation, { slot: 0.42, wall: 0.42 });
assert.equal(timings.checks.slot, 1);
assert.equal(timings.checks.wall, 5);
assert.deepEqual(timings.L1WithChecks, { count: 2, slot: 26, wall: 25 });
assert.equal(warnings.length, 2);
report.buildWork.objects = 5;
report.buildWork.links = 20;
report.performance.copied = 7;
report.omittedChecks = ['gate'];
recordPerformance(report, phases);
assert.deepEqual(report.performance.warnings, ['Unexpected work on a hot build', 'Hot full run exceeds 30 s budget']);
report.seconds.prepare = 0.63;
recordPerformance(report, phases);
assert(report.performance.warnings.includes('Test setup exceeds 1 s budget'));
report.performance.hot = false;
recordPerformance(report, phases);
assert.deepEqual(report.performance.warnings, []);
