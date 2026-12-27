"""Drives headless Chromium for the tests of the web page. Only the standard library is used.

The commands are those of the Chrome DevTools Protocol, sent through a pipe:
https://chromedevtools.github.io/devtools-protocol/
"""
import base64
import json
import os
import shutil
import subprocess
import tempfile
import threading
import time
from pathlib import Path


def find_browser():
    if 'ORS_CHROMIUM' in os.environ:
        return os.environ['ORS_CHROMIUM']
    for name in ('chromium', 'chromium-browser', 'google-chrome', 'google-chrome-stable'):
        if path := shutil.which(name):
            return path
    cache = Path.home() / '.cache' / 'ms-playwright'
    found = [*cache.glob('chromium_headless_shell-*/*/*headless*shell'),
             *cache.glob('chromium-*/*/chrome')]
    return str(max(found, key=lambda path: path.stat().st_mtime)) if found else None


class Browser:
    """One process. Every page has its own storage, unless it is told to share one."""

    def __init__(self, program):
        self._profile = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        commands_out, self._commands = os.pipe()
        self._answers, answers_in = os.pipe()

        def use_pipes():  # Chromium reads from 3 and writes to 4
            os.dup2(os.dup(commands_out), 3)
            os.dup2(os.dup(answers_in), 4)

        self._process = subprocess.Popen(
            [program, '--headless', '--no-sandbox', '--remote-debugging-pipe',
             f'--user-data-dir={self._profile.name}', '--window-size=1200,900',
             '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader',
             '--disable-renderer-backgrounding', '--disable-background-timer-throttling',
             '--disable-backgrounding-occluded-windows', '--mute-audio'],
            preexec_fn=use_pipes, close_fds=False, stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        os.close(commands_out)
        os.close(answers_in)
        self._lock = threading.Condition()
        self._last_id = 0
        self._results = {}
        self._pages = {}
        threading.Thread(target=self._read, daemon=True).start()

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self._process.terminate()
        self._process.wait()
        self._profile.cleanup()

    def _read(self):
        rest = b''
        while part := os.read(self._answers, 1 << 20):
            *messages, rest = (rest + part).split(b'\0')
            for message in map(json.loads, messages):
                with self._lock:
                    if 'id' in message:
                        self._results[message['id']] = message
                    elif page := self._pages.get(message.get('sessionId')):
                        page.handle(message['method'], message['params'])
                    self._lock.notify_all()

    def call(self, method, session=None, **parameters):
        with self._lock:
            self._last_id += 1
            number = self._last_id
            message = {'id': number, 'method': method, 'params': parameters}
            if session:
                message['sessionId'] = session
            data = json.dumps(message).encode() + b'\0'
            while data:
                data = data[os.write(self._commands, data):]
            if not self._lock.wait_for(lambda: number in self._results, timeout=60):
                raise TimeoutError(method)
            result = self._results.pop(number)
        if 'error' in result:
            raise RuntimeError(f"{method}: {result['error']}")
        return result['result']

    def new_page(self, storage=None):
        storage = storage or self.call('Target.createBrowserContext')['browserContextId']
        target = self.call('Target.createTarget', url='about:blank', browserContextId=storage)
        session = self.call('Target.attachToTarget', targetId=target['targetId'], flatten=True)
        page = Page(self, session['sessionId'], storage)
        with self._lock:
            self._pages[page.session] = page
        for domain in ('Runtime', 'Log', 'Page'):
            page.call(f'{domain}.enable')
        return page

    def wait(self, condition, seconds):
        """Waits until the condition holds. It is checked after every message of the browser."""
        with self._lock:
            return self._lock.wait_for(condition, timeout=seconds)


class Page:
    def __init__(self, browser, session, storage):
        self.browser = browser
        self.session = session
        self.storage = storage
        self.messages = []  # (level, text): log, warning, error
        self._choosers = []  # the page waits for files

    def call(self, method, **parameters):
        return self.browser.call(method, self.session, **parameters)

    def handle(self, method, parameters):
        if method == 'Runtime.consoleAPICalled':
            texts = [str(part.get('value', part.get('description', '')))
                     for part in parameters['args']]
            self.messages.append((parameters['type'], ' '.join(texts)))
        elif method == 'Runtime.exceptionThrown':
            details = parameters['exceptionDetails']
            text = details.get('exception', {}).get('description', details['text'])
            self.messages.append(('error', text))
        elif method == 'Log.entryAdded':
            entry = parameters['entry']
            self.messages.append((entry['level'], f"{entry['text']} {entry.get('url', '')}".strip()))
        elif method == 'Page.fileChooserOpened':
            self._choosers.append(parameters['backendNodeId'])

    def set_size(self, width, height, pixels_per_point=1, is_phone=False):
        """How large the page is, in points. A phone also has a touch screen. Call it before
        opening an address."""
        self.call('Emulation.setDeviceMetricsOverride', width=width, height=height,
                  deviceScaleFactor=pixels_per_point, mobile=is_phone)
        if is_phone:
            self.call('Emulation.setTouchEmulationEnabled', enabled=True, maxTouchPoints=5)

    def open(self, url):
        self.messages.clear()
        self.call('Page.navigate', url=url)

    def evaluate(self, script):
        result = self.call('Runtime.evaluate', expression=script, awaitPromise=True,
                           returnByValue=True)
        if 'exceptionDetails' in result:
            raise RuntimeError(result['exceptionDetails'])
        return result['result'].get('value')

    def wait_for_message(self, start, seconds=60):
        """Waits for a line in the console and returns it, or None."""
        def find():
            return next((text for _, text in list(self.messages) if text.startswith(start)), None)
        self.browser.wait(find, seconds)
        return find()

    def wait_for(self, script, seconds=30):
        """Waits until the script gives something true."""
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if value := self.evaluate(script):
                return value
            time.sleep(0.05)
        return None

    def wait_frames(self, count):
        """Lets the page draw so many times."""
        self.evaluate("""new Promise((done) => {
            let left = %d;
            const next = () => left-- > 0 ? requestAnimationFrame(next) : done();
            next();
        })""" % count)

    def screenshot(self, path):
        Path(path).write_bytes(base64.b64decode(self.call('Page.captureScreenshot')['data']))

    def click(self, x, y, button='left'):
        for kind, buttons in (('mouseMoved', 0), ('mousePressed', 1), ('mouseReleased', 0)):
            self.call('Input.dispatchMouseEvent', type=kind, x=x, y=y, button=button,
                      buttons=buttons, clickCount=1)

    def tap(self, x, y):
        self.call('Input.dispatchTouchEvent', type='touchStart', touchPoints=[{'x': x, 'y': y}])
        self.call('Input.dispatchTouchEvent', type='touchEnd', touchPoints=[])

    def watch_choosers(self):
        """The browser does not open its window with files, choose_files() has to answer."""
        self.call('Page.setInterceptFileChooserDialog', enabled=True)

    def choose_files(self, *paths, seconds=10):
        """Answers the page that asks for files. False if it does not ask."""
        if not self.browser.wait(lambda: self._choosers, seconds):
            return False
        self.call('DOM.setFileInputFiles', files=[str(path) for path in paths],
                  backendNodeId=self._choosers.pop(0))
        return True

    def drop_files(self, x, y, *paths):
        data = {'items': [], 'files': [str(path) for path in paths], 'dragOperationsMask': 1}
        for kind in 'dragEnter', 'dragOver', 'drop':
            self.call('Input.dispatchDragEvent', type=kind, x=x, y=y, data=data)

    def press(self, key, code, number):
        for kind in ('keyDown', 'keyUp'):
            self.call('Input.dispatchKeyEvent', type=kind, key=key, code=code,
                      windowsVirtualKeyCode=number)
