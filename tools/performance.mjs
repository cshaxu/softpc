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

// Each output of one Ninja edge shares start, end and command hash.
// Read in reverse so the primary output supersedes any import library.
export function buildWork(owners, reversed) {
    const commands = new Map();
    let boundary = false;
    for (const line of reversed) {
        if (!line) continue;
        const [start, end, , file, hash] = line.split('\t');
        commands.set(start + '/' + end + '/' + hash, { file, ms: end - start });
        boundary = file.endsWith('/cmake.verify_globs');
        if (boundary) break;
    }
    assert(boundary, 'Missing Ninja build boundary');
    const work = { steps: commands.size, objects: 0, links: 0, archives: 0, slot: 0 };
    let ms = 0;
    for (const { file, ms: duration } of commands.values()) {
        ms += duration;
        if (file.endsWith('.obj')) ++work.objects;
        else if (/\.(exe|dll)$/.test(file)) ++work.links;
        else if (file.endsWith('.a')) ++work.archives;
        else continue;
        const owner = file.match(/^(?:src|test)\/([^/]+)\//)?.[1];
        if (layers.includes(owner) && !owners.includes(owner))
            assert.equal(file, 'src/exe-nxvm/CMakeFiles/exe-nxvm.dir/main.c.obj', 'Unexpected inner rebuild: ' + file);
    }
    work.slot = ms / 1000;
    return work;
}

export function recordBuild(report, tree) {
    report.buildWork = buildWork(report.owners, tail(join(tree, '.ninja_log')));
}

const seconds = n => Number(n.toFixed(3));

// Fixed S52 reference. Never replace this with the latest observed run.
// Phase walls overlap in the common queue. Compare cumulative work by class.
const baseline = { build: 4.096, checks: 16.808, L0: 15.338, L1: 16.861, L2: 40.285, total: 36.352 };

export function recordPerformance(report, phases, copied) {
    const { buildWork: work, seconds: s, wallSeconds: total } = report;
    const hot = report.entry === 'delivery' && report.operation === 'full' &&
        report.owners.length === layers.length && !report.omittedChecks.length &&
        work?.objects === 2 && work.links === 3 && !work.archives && copied <= 1;
    const timings = {};
    const configure = s.configure ?? 0;
    const setup = (s.inventory ?? 0) + (s.prepare ?? 0);
    if (work) timings.build = { ...work, slot: seconds(work.slot + configure), wall: seconds(configure + s.build) };
    for (const [stage, cases] of Object.entries(phases)) {
        if (!cases.length) continue;
        const extra = stage === 'checks' ? setup : 0;
        const slot = cases.reduce((sum, item) => sum + item.time, extra);
        const peak = cases.reduce((a, b) => a.time > b.time ? a : b);
        timings[stage] = { count: cases.length, slot: seconds(slot), wall: seconds(s[stage] + extra), peak: { name: peak.name, time: peak.time } };
    }
    const warnings = [];
    if (work?.links > 3 && work.archives)
        warnings.push('Check archive fan-out (' + work.links + ' executable or DLL links)');
    if (hot) {
        if (total >= 30) warnings.push('Hot full run exceeds 30 s budget');
        const observed = { build: timings.build.wall, total };
        for (const stage of Object.keys(phases)) observed[stage] = timings[stage].slot;
        for (const [stage, value] of Object.entries(observed))
            if (value > 1.2 * baseline[stage]) warnings.push(stage + ' exceeds S52 reference by over 20%');
    }
    report.performance = { hot, copied, timings, warnings };
}
