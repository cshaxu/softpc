import assert from 'node:assert/strict';

// Use the same bytes for the compiler literal proof and the build digests.
export function buildTimestamp(object, image, compiled, stamp, start) {
    assert(compiled >= stamp && stamp >= start, 'Build timestamp object was not refreshed');
    const values = object.toString('latin1').match(/[ -~]+/g)?.filter(s =>
        /^[A-Z][a-z]{2} [ 0-9]\d \d{4} \d\d:\d\d:\d\d$/.test(s));
    assert.equal(values?.length, 1, 'Missing or stale compiler timestamp');
    // The compiler emits local wall time. Use the object's offset during a repeated hour.
    const date = new Date(compiled);
    const literal = Date.parse(values[0] + ' GMT') + date.getTimezoneOffset() * 60000;
    assert.equal(new Date(literal).toDateString(), date.toDateString(), 'Missing or stale compiler date');
    assert(literal >= Math.floor(stamp / 1000) * 1000 && literal <= compiled, 'Missing or stale compiler time');
    assert(image.includes(values[0] + '\0'), 'Missing build timestamp in image');
    return values[0];
}
