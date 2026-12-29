const {chromium} = require('playwright');
const {existsSync} = require('node:fs');
const {pathToFileURL} = require('node:url');
const assert = require('node:assert/strict');
const pageURL = pathToFileURL(process.argv[2] || 'index.html').href;
const executablePath = [process.env.CHROMIUM_PATH, chromium.executablePath(),
    '/usr/bin/chromium', '/usr/bin/google-chrome'].find(p => p && existsSync(p));

async function test(browser, width, height) {
    const page = await browser.newPage({viewport: {width, height}, reducedMotion: 'reduce'});
    const errors = [];
    page.on('pageerror', error => errors.push(error.message));
    const click = id => page.locator('#' + id).click();
    const check = async expected => {
        const state = await page.evaluate(() => {
            const list = k => Array.from({length: readState(k)}, (_, i) => readState(k + 1, i));
            return {pos: readState(0), route: list(1), queue: list(3), history: list(5),
                bst: list(8), target: readState(10), next: readState(11), last: readState(12)};
        });
        for (const key in expected) assert.deepEqual(state[key], expected[key], key + ' at ' + width);
        assert.equal(await page.evaluate(() => document.documentElement.scrollWidth > innerWidth), false);
    };
    await page.goto(pageURL);
    assert.equal(await page.locator('[id^="cell-"]').count(), 25);
    await check({pos: 1, route: [1, 3, 13, 15, 25], target: 3,
        queue: [75, 35, 12], history: [1], bst: [7, 9, 17, 21]});

    if (width === 390 || width === 1440) {
        await click('step');
        await check({pos: 2, queue: [35, 12], last: 75});
        assert.match(await page.innerText('#status'), /75 cm.*Moved to cell 2/i);
        await click('step');
        await check({pos: 3, target: 13, queue: [12], last: 35});
        assert.match(await page.innerText('#status'), /35 cm.*Moved to cell 3/i);
        await click('step');
        await check({pos: 3, history: [1, 2, 3], queue: [], bst: [7, 8, 9, 17, 21]});
        assert.match(await page.innerText('#status'), /stopped.*8/i);
        await click('back');
        await check({pos: 2, target: 3, queue: []});
        await click('clear');
        await check({pos: 1, route: [1], queue: [], history: [1], bst: []});
        await click('waypoint');
        await click('cell-25');
        await click('obstacle');
        await click('cell-2');
        await check({next: 6, bst: [2]});
        await click('cell-6');
        await check({next: 0, bst: [2, 6]});
        await click('cell-2');
        for (const cm of [20, 21]) {
            await page.fill('#cm', String(cm));
            await click('queueAdd');
        }
        await click('step');
        await check({queue: [21], pos: 1, bst: [2, 6], last: 20});
        await click('cell-6');
        await click('step');
        await check({pos: 6, last: 21, queue: []});
        await click('waypoint');
        await click('cell-25');
        await check({pos: 1, route: [1]});

        await click('demo');
        const idle = await page.locator('#run').innerText();
        await click('run');
        await click('run');
        await page.waitForTimeout(800);
        await check({pos: 2, queue: [35, 12]});
        assert.match(await page.innerText('#status'), /paused/i);
        await click('demo');
        await click('run');
        await page.waitForFunction(label => readState(12) === 12 &&
            document.querySelector('#run').innerText === label, idle, {timeout: 8000});
        await check({pos: 3, next: 4, queue: []});
        await click('run');
        await page.waitForFunction(() => !readState(10), null, {timeout: 15000});
        await check({pos: 25, history: [1, 2, 3, 4, 5, 10, 15, 14, 13, 14, 15, 20, 25]});
        assert.match(await page.innerText('#status'), /complete.*25/i);
    }
    assert.deepEqual(errors, []);
    await page.close();
    console.log('Browser checks passed at ' + width + ' × ' + height);
}

(async () => {
    const browser = await chromium.launch({executablePath});
    try {
        for (const [w, h] of [[320, 670], [390, 844], [768, 980], [920, 680],
                             [1024, 768], [1366, 768], [1440, 900]]) await test(browser, w, h);
    } finally {
        await browser.close();
    }
})().catch(error => { console.error(error); process.exitCode = 1; });
