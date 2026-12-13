// Research-only projection; never a compiler input or source rewriter.
function conditionalTree(lines) {
    const root = [], stack = [];
    let current = root, continuation = false;
    for (let i = 0; i < lines.length; ++i) {
        const text = lines[i];
        if (continuation) {
            continuation = text.replace(/\n$/, '').endsWith('\\');
            continue;
        }
        const match = /^\s*#\s*(if|ifdef|ifndef|elif|else|endif|error|line)\b(.*)/.exec(text);
        if (!match) { current.push(i); continue; }
        const [, directive, condition] = match;
        continuation = text.replace(/\n$/, '').endsWith('\\');
        if (['if', 'ifdef', 'ifndef'].includes(directive)) {
            const block = { condition: (directive + condition).replace(/\s/g, ''), arms: [[]] };
            current.push(block);
            stack.push({ current, block });
            current = block.arms[0];
        } else if (directive === 'elif' || directive === 'else') {
            if (!stack.length) throw new Error('Unmatched ' + directive);
            current = [];
            stack.at(-1).block.arms.push(current);
        } else if (directive === 'endif') {
            if (!stack.length) throw new Error('Unmatched endif');
            current = stack.pop().current;
        } else if (directive === 'error') current.push(-1);
    }
    if (stack.length) throw new Error('Unclosed conditional');
    return root;
}

export function selectedBodies(original, current) {
    const lines = text => text.replace(/\r\n/g, '\n').match(/[^\n]*\n|[^\n]+$/g) ?? [];
    const a = lines(original), b = lines(current), left = [], right = [];
    const blocks = list => list.filter(item => typeof item !== 'number');
    const identity = block => [block.condition, block.arms.length];
    function align(x, y) {
        if (y.includes(-1)) return;
        const xx = blocks(x), yy = blocks(y);
        if (xx.length !== yy.length) {
            const candidates = yy.filter((_, index) => JSON.stringify(
                yy.filter((_, j) => index !== j).map(identity)) === JSON.stringify(xx.map(identity)));
            if (candidates.length !== 1) throw new Error('Ambiguous conditional alignment');
            const extra = candidates[0], index = y.indexOf(extra);
            return align(x, [...y.slice(0, index),
                ...extra.arms.filter(arm => !arm.includes(-1)).flat(), ...y.slice(index + 1)]);
        }
        let i = 0, j = 0;
        for (let k = 0; k < xx.length; ++k) {
            while (typeof x[i] === 'number') left.push(x[i++]);
            while (typeof y[j] === 'number') right.push(y[j++]);
            ++i; ++j;
            if (xx[k].arms.length !== yy[k].arms.length) throw new Error('Different conditional arms');
            xx[k].arms.forEach((arm, n) => align(arm, yy[k].arms[n]));
        }
        left.push(...x.slice(i)); right.push(...y.slice(j));
    }
    align(conditionalTree(a), conditionalTree(b));
    if ([...left, ...right].some(index => typeof index !== 'number' || index < 0))
        throw new Error('Invalid selected source index');
    return { original: left.map(i => a[i]).join(''), current: right.map(i => b[i]).join(''),
        originalLines: left.map(i => i + 1), currentLines: right.map(i => i + 1) };
}
