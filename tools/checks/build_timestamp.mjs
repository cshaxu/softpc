import assert from 'node:assert/strict';

// Use the same bytes for the compiler literal proof and the build digests.
export function buildTimestamp(object, image, compiled, stamp) {
    assert(compiled >= stamp, 'Build timestamp object was not refreshed');
    const date = new Date(compiled);
    const month = date.toDateString().split(' ')[1];
    const prefix = month + ' ' + String(date.getDate()).padStart(2) + ' ' + date.getFullYear();
    const values = object.toString('latin1').match(/[ -~]+/g)?.filter(s =>
        s.startsWith(prefix) && /^ [0-9]{2}:[0-9]{2}:[0-9]{2}$/.test(s.slice(prefix.length)));
    assert.equal(values?.length, 1, 'Missing or stale compiler timestamp');
    assert(image.includes(values[0] + '\0'), 'Missing build timestamp in image');
    return values[0];
}
