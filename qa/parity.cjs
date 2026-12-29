const assert = require('node:assert/strict');
const {execFileSync} = require('node:child_process');
const {readFileSync} = require('node:fs');
const wasm = new WebAssembly.Module(readFileSync('engine.wasm'));
const {command, readState} = new WebAssembly.Instance(wasm).exports;
const rows = execFileSync('./qa/reference', {encoding: 'utf8', maxBuffer: 8 * 1024 * 1024});

// Read the same keys as reference.cpp, in engine.h order.
for (const [i, row] of rows.trim().split('\n').entries()) {
    const [op, arg, ...expected] = row.split(' ').map(Number);
    const actual = [command(op, arg)];
    for (let key = 0; key <= 15; key++) {
        let count = key === 7 ? 26 : 1;
        if ([2, 4, 6, 9, 15].includes(key)) count = readState(key - 1);
        for (let j = 0; j < count; j++) actual.push(readState(key, j));
    }
    assert.deepEqual(actual, expected, 'C++ / WebAssembly mismatch on action ' + i);
}
console.log('10,000 C++ / WebAssembly state comparisons passed.');
