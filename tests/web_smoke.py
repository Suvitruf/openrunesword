#!/usr/bin/env python3
"""Opens the built page in headless Chromium: python3 tests/web_smoke.py <folder with index.html>

Checks that the game draws a frame in both languages without unexpected messages in the console,
that the browser keeps the settings and saved games of the player, that fingers work on a phone
and a gamepad on a computer, that the player can bring a tome, and that the page explains itself
when one of its own files is lost or damaged. The browser is taken from ORS_CHROMIUM, from PATH or
from the cache of Playwright.
"""
import functools
import http.server
import json
import re
import sys
import tempfile
import threading
import time
import zipfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from browser import Browser, find_browser

SKIPPED = 77
EXPECTED_MESSAGES = re.compile(
    'OpenRuneSword |First frame: |The party |Gamepad: '
    # Sound of SDL 3.4.22. The replacement works only in a build with threads.
    '|The ScriptProcessorNode is deprecated.'
    # The picture of a saved game is read from the screen.
    '|.*GPU stall due to ReadPixels')
ROOT = Path(__file__).resolve().parent.parent
TABLES = ROOT / 'assets' / 'l10n'


class Handler(http.server.SimpleHTTPRequestHandler):
    """Serves the folder. Under /lost/<file>/ and /damaged/<file>/ that file has a problem."""

    def do_GET(self):
        match = re.match(r'/(lost|damaged)/([^/]+)(/.*)', self.path)
        if match:
            self.path = match[3]
        if not match or self.path != '/' + match[2]:
            super().do_GET()
        elif match[1] == 'lost':
            self.send_error(404)
        else:
            size = Path(self.translate_path(self.path)).stat().st_size
            self.send_response(200)
            self.send_header('Content-Length', str(size))
            self.end_headers()
            self.wfile.write(b' ' * size)

    def log_message(self, *arguments):
        pass


class Server(http.server.ThreadingHTTPServer):
    """All pages ask for their files at once. The usual queue is for five, the rest would be lost,
    and the browser asks again only after seconds, on a busy computer after a minute."""
    request_queue_size = 128


def overlay(page):
    """The text over the game. None if the player does not see it."""
    return page.evaluate("document.getElementById('overlay').hidden ? null : "
                         "document.getElementById('message').textContent")


def unexpected(page):
    return [f'unexpected message: {level}: {text}' for level, text in page.messages
            if not EXPECTED_MESSAGES.match(text)]


def check_game(browser, address, language):
    page = browser.new_page()
    page.open(f'{address}/index.html?lang={language}')
    first_frame = page.wait_for_message('First frame: ')
    problems = unexpected(page)
    if first_frame is None or not first_frame.endswith(f'language {language}'):
        problems.append(f'the first frame: {first_frame}')
    if not page.wait_for("document.getElementById('overlay').hidden", 10):
        problems.append(f'the page still shows {overlay(page)!r}')
    return f'game in "{language}"', problems


PLAYER_FOLDER = '/libsdl/OpenRuneSword/'
# The file is not there until the player changes something for the first time.
IS_MUSIC_OFF = '''(() => {
    try {
        return !JSON.parse(FS.readFile(%s, {encoding: 'utf8'})).music;
    } catch {
        return false;
    }
})()''' % json.dumps(PLAYER_FOLDER + 'settings.json')


def is_stored(page, name):
    """Waits until the browser has written the file of the player."""
    return page.wait_for('''(async () => {
        const open = indexedDB.open('/libsdl');
        const db = await new Promise((done) => { open.onsuccess = () => done(open.result); });
        const files = db.transaction('FILE_DATA').objectStore('FILE_DATA').getAllKeys();
        const names = await new Promise((done) => { files.onsuccess = () => done(files.result); });
        db.close();
        return names.includes(%s);
    })()''' % json.dumps(PLAYER_FOLDER + name))


def check_storage(browser, address):
    """The language is chosen in the address once, and then the page is opened without it."""
    page = browser.new_page()
    page.open(f'{address}/index.html?lang=ru')
    page.wait_for_message('First frame: ')
    problems = []
    if not is_stored(page, 'settings.json'):
        problems.append('the settings are not in the storage of the browser')
    page.open(f'{address}/index.html')
    first_frame = page.wait_for_message('First frame: ')
    if first_frame is None or not first_frame.endswith('language ru'):
        problems.append(f'after opening the page again: {first_frame}')
    return 'settings are kept', problems + unexpected(page)


def read_file(page, name, seconds):
    """A text file of the player as the game sees it. Waits for it, but not for long."""
    return page.wait_for('''(() => {
        try { return FS.readFile(%s, {encoding: 'utf8'}); } catch { return null; }
    })()''' % json.dumps(PLAYER_FOLDER + name), seconds)


def check_saved_game(browser, address):
    """The game is saved, the page is closed and opened again. The tome goes on, and the game is
    loaded."""
    def press_enter():
        page.press('Enter', 'Enter', 13)
        time.sleep(0.2)

    page = browser.new_page()
    page.open(f'{address}/index.html?lang=en&tome=The%20Hunt&seed=1')
    page.wait_for_message('First frame: ')
    for _ in range(60):  # closes the introduction, opens the window and saves
        press_enter()
        if read_file(page, 'Saves/1/save.json', 0.1):
            break
        page.press('F2', 'F2', 113)
        time.sleep(0.2)
    state = read_file(page, 'Saves/1/state.json', 1)
    if not state or not is_stored(page, 'Saves/1/save.json'):
        return 'saved games are kept', ['the game is not saved'] + unexpected(page)

    problems = unexpected(page)
    page.open(f'{address}/index.html')
    if page.wait_for_message('The party is in ') is None:
        problems.append('the tome does not go on by itself')
    copy = 'World/The Hunt/The Hunt/state.json'
    page.evaluate(f'FS.unlink({json.dumps(PLAYER_FOLDER + copy)})')
    time.sleep(0.2)
    page.press('F3', 'F3', 114)
    time.sleep(0.2)
    press_enter()
    if read_file(page, copy, 10) != state:
        problems.append('the game is not loaded, or it is not the same')
    return 'saved games are kept', problems + unexpected(page)


def check_touch(browser, address):
    """A phone: the windows come closer one by one, and fingers press what is there."""
    width, height = 915, 412

    def tap(x, y, window):
        """A point of the logical screen while this window fills the display."""
        left, top, window_width, window_height = window
        scale = min(width / window_width, height / window_height, 1.5)
        page.wait_frames(60)  # it is on the way
        page.tap(width / 2 + (x - left - window_width / 2) * scale,
                 height / 2 + (y - top - window_height / 2) * scale)

    page = browser.new_page()
    page.set_size(width, height, pixels_per_point=2, is_phone=True)
    page.open(f'{address}/index.html?lang=en')
    page.wait_for_message('First frame: ')
    problems = []
    tap(413, 345, window=(147, 106, 505, 388))  # "Options"
    tap(147, 237, window=(111, 102, 577, 395))  # "Music"
    if not page.wait_for(IS_MUSIC_OFF, 10):
        problems.append('the fingers have not switched the music off')
    return 'touch screen', problems + unexpected(page)


# What the browser tells about a gamepad, see https://w3c.github.io/gamepad/#remapping
GAMEPAD = '''(() => {
    window.pad = {id: 'Gamepad of a test', index: 0, connected: true, mapping: 'standard',
                  timestamp: 1, axes: [0, 0, 0, 0],
                  buttons: Array.from({length: 17}, () => ({pressed: false, value: 0}))};
    navigator.getGamepads = () => [pad, null, null, null];
    const event = new Event('gamepadconnected');
    event.gamepad = pad;
    window.dispatchEvent(event);
})()'''
A, DOWN, LEFT = 0, 13, 14


def check_gamepad(browser, address):
    """Without a mouse and keys the music is switched off in the options."""
    def press(button):
        for pressed in 'true', 'false':
            page.evaluate(f'pad.buttons[{button}] = {{pressed: {pressed}, value: +{pressed}}};'
                          'pad.timestamp += 1')
            page.wait_frames(3)

    page = browser.new_page()
    page.open(f'{address}/index.html?lang=en')
    page.wait_for_message('First frame: ')
    page.evaluate(GAMEPAD)
    problems = []
    if page.wait_for_message('Gamepad: ', 10) is None:
        problems.append('the game does not see the gamepad')
    # The first press shows the pointer. Then it goes to "Options", and there to the check box.
    for button in DOWN, DOWN, DOWN, DOWN, A, DOWN, DOWN, LEFT, A:
        press(button)
    if not page.wait_for(IS_MUSIC_OFF, 10):
        problems.append('the gamepad has not switched the music off')
    return 'gamepad', problems + unexpected(page)


def check_package(browser, address):
    """A tome comes from the disk of the player: from the window of the browser, and then with the
    mouse."""
    def click(x, y):
        """A point of the logical screen, 800 x 600."""
        page.wait_frames(10)
        width, height = page.evaluate('[innerWidth, innerHeight]')
        scale = min(width / 800, height / 600)
        page.click(width / 2 + (x - 400) * scale, height / 2 + (y - 300) * scale)

    def write_package(name):
        path = Path(folder) / f'{name}.zip'
        with zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED) as package:
            for file in (ROOT / 'original/RS2v2116/Tomes/The Ninth Mirror').iterdir():
                package.write(file, f'Tomes/{name}/{file.name}')
        return path

    def has(name):
        return is_stored(page, f'Tomes/{name}/The Ninth Mirror.tom')

    def asks(answer):
        return page.wait_for(f"!!document.querySelector('input') === {answer}", 10)

    def cancel():
        page.evaluate("document.querySelector('input').dispatchEvent(new Event('cancel'))")

    def cancel_in_old_browser():  # it says nothing, but the page gets clicks again
        time.sleep(1.1)
        click(362, 200)

    page = browser.new_page()
    page.watch_choosers()
    page.open(f'{address}/index.html?lang=en')
    page.wait_for_message('First frame: ')
    problems = []
    with tempfile.TemporaryDirectory() as folder:
        click(413, 228)  # "New Tome"
        click(362, 475)  # "Import"
        if not page.choose_files(write_package('Beach')) or not has('Beach'):
            problems.append('the tome has not come from the window with files')
        for change_mind in cancel, cancel_in_old_browser:
            click(362, 475)
            if not asks('true'):
                problems.append('the window with files does not open again')
                break
            change_mind()
            if not asks('false'):
                problems.append('the list waits for a file for ever')
        page.wait_frames(10)
        page.drop_files(600, 450, write_package('Shore'))
        if not has('Shore'):
            problems.append('the tome has not come with the mouse')
    return 'packages with tomes', problems + unexpected(page)


def check_failure(browser, address, problem, name, language):
    page = browser.new_page()
    page.open(f'{address}/{problem}/{name}/index.html?lang={language}')
    expected = json.loads((TABLES / f'{language}.json').read_text(encoding='utf-8'))['web.failed']
    script = f"document.getElementById('message')?.textContent === {json.dumps(expected)}"
    problems = []
    if not page.wait_for(script) or overlay(page) != expected:
        problems.append(f'the page has {overlay(page)!r}, expected {expected!r}')
    return f'{problem} {name}', problems


def repeated(check, *arguments):
    """When the network of the computer changes, the browser drops all requests, even local ones."""
    for _ in range(5):
        title, problems = check(*arguments)
        if not any('ERR_NETWORK_CHANGED' in problem for problem in problems):
            break
    return title, problems


def main():
    program = find_browser()
    if program is None:
        print('Chromium is not found, set ORS_CHROMIUM')
        return SKIPPED

    server = Server(('127.0.0.1', 0), functools.partial(Handler, directory=sys.argv[1]))
    threading.Thread(target=server.serve_forever, daemon=True).start()
    address = f'http://127.0.0.1:{server.server_port}'

    failed = False
    with Browser(program) as browser, ThreadPoolExecutor() as pool:
        checks = [(check_game, 'en'),
                  (check_game, 'ru'),
                  (check_storage,),
                  (check_saved_game,),
                  (check_touch,),
                  (check_gamepad,),
                  (check_package,),
                  (check_failure, 'lost', 'index.js', 'en'),
                  (check_failure, 'lost', 'index.wasm', 'ru'),
                  (check_failure, 'lost', 'index.data', 'en'),
                  (check_failure, 'damaged', 'index.data', 'ru')]
        results = [pool.submit(repeated, check, browser, address, *arguments)
                   for check, *arguments in checks]
        for result in results:
            title, problems = result.result()
            print(f"{title}: {'ok' if not problems else 'FAILED'}")
            for problem in problems:
                failed = True
                print(f'  {problem}')
    server.shutdown()
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
