import assert from 'node:assert/strict';
import { closeSync, fstatSync, openSync, readSync } from 'node:fs';
import { join } from 'node:path';
import { layers } from './coverage.mjs';

// Ninja may compact the log on startup. Read back to this build's always-run
// glob check rather than assuming the previous file length is still valid.
function* tail(path) {
    const fd = openSync(path, 'r');
    try {
        const buffer = Buffer.alloc(4096);
        let rest = '';
        for (let end = fstatSync(fd).size; end;) {
            const size = Math.min(buffer.length, end);
            end -= size;
            readSync(fd, buffer, 0, size, end);
            const lines = (buffer.toString('latin1', 0, size) + rest).split('\n');
            rest = lines.shift();
            yield* lines.reverse();
        }
    } finally {
        closeSync(fd);
    }
}

// Reverse order keeps the primary output and charges each Ninja edge once.
function latestBuild(reversed) {
    const commands = new Map();
    for (const line of reversed) {
        if (!line) continue;
        const [start, end, , file, hash] = line.split('\t');
        commands.set(start + '/' + end + '/' + hash, { file, ms: end - start });
        if (file.endsWith('/cmake.verify_globs')) return commands;
    }
    assert.fail('Missing Ninja build boundary');
}

export function buildWork(owners, reversed) {
    const commands = latestBuild(reversed);
    const work = { steps: commands.size, objects: 0, links: 0, archives: 0, slot: 0 };
    for (const { file, ms } of commands.values()) {
        work.slot += ms;
        if (file.endsWith('.obj')) ++work.objects;
        else if (/\.(exe|dll)$/.test(file)) ++work.links;
        else if (file.endsWith('.a')) ++work.archives;
        else continue;
        const owner = file.match(/^(?:src|test)\/([^/]+)\//)?.[1];
        if (layers.includes(owner) && !owners.includes(owner))
            assert.equal(file, 'src/exe-nxvm/CMakeFiles/exe-nxvm.dir/main.c.obj', 'Unexpected inner rebuild: ' + file);
    }
    work.slot /= 1000;
    return work;
}

export function recordBuild(report, tree) {
    report.buildWork = buildWork(report.owners, tail(join(tree, '.ninja_log')));
}

// Classify the invocation before Ninja runs. Excess work is evidence, not an exclusion.
export function hotFull(report, reuse) {
    return reuse && report.operation === 'full' && report.owners.length === layers.length;
}

const seconds = n => Number(n.toFixed(3));

// Fixed S52 reference. Never replace this with the latest observed run.
// Phase walls overlap in the common queue. Compare cumulative work by class.
const baseline = { build: 4.096, checks: 16.808, L0: 15.338, L1: 16.861, L2: 40.285, total: 36.352 };

function warningsFor(report, timings) {
    const { buildWork: work, wallSeconds: total, performance: { hot, copied } } = report;
    const warnings = [];
    if (work?.links > 3 && work.archives)
        warnings.push('Check archive fan-out (' + work.links + ' executable or DLL links)');
    if (!hot) return warnings;
    if (work.objects > 2 || work.links > 3 || work.archives || copied > 1)
        warnings.push('Unexpected work on a hot build');
    if (timings.foundation.wall >= 1) warnings.push('Test setup exceeds 1 s budget');
    if (total >= 30) warnings.push('Hot full run exceeds 30 s budget');
    if (!report.omittedChecks.length) {
        const observed = { build: timings.build.wall, total };
        for (const stage of Object.keys(report.stages)) observed[stage] = timings[stage].slot;
        for (const [stage, value] of Object.entries(observed))
            if (value > 1.2 * baseline[stage]) warnings.push(stage + ' exceeds S52 reference by over 20%');
    }
    return warnings;
}

export function recordPerformance(report, phases) {
    const { buildWork: work, seconds: s } = report;
    const timings = {};
    const configure = s.configure ?? 0;
    if (work) timings.build = { ...work, slot: seconds(work.slot + configure), wall: seconds(configure + s.build) };
    const setup = seconds(s.inventory + (s.plan ?? 0) + (s.media ?? 0) + s.prepare);
    timings.foundation = { slot: setup, wall: setup };
    for (const [stage, { count, first, last, slot, peak }] of Object.entries(phases)) {
        s[stage] = (last - first) / 1000;
        timings[stage] = { count, slot: seconds(slot), wall: seconds(s[stage]), peak };
    }
    // Repository gates accompany L1 but retain their own S52 comparison.
    if (phases.checks && phases.L1) {
        const { checks, L1 } = phases;
        timings.L1WithChecks = {
            count: checks.count + L1.count, slot: seconds(checks.slot + L1.slot),
            wall: seconds((Math.max(checks.last, L1.last) - Math.min(checks.first, L1.first)) / 1000)
        };
    }
    report.performance.timings = timings;
    report.performance.warnings = warningsFor(report, timings);
}
