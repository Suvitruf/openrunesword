// The window of the browser where the player chooses files, see src/engine/file_dialog.cpp.
// A page never sees the disk of the player, so the game gets copies. The last ones stay.
Module['chooseFiles'] = (callback, question, endings, many) => {
    const folder = '/tmp/chosen';
    const answer = (paths, error) => {
        const text = stringToNewUTF8(error ?? paths.join('\n')); // the game frees it
        _ors_files_chosen(callback, question, text, error !== undefined);
    };
    // Otherwise nothing opens, and nobody tells. A gamepad does not count.
    if (navigator.userActivation && !navigator.userActivation.isActive) {
        answer([], 'the browser wants a click, a touch or a key first');
        return;
    }

    const copy = async (files) => {
        FS.mkdirTree(folder);
        for (const name of FS.readdir(folder).filter((name) => !['.', '..'].includes(name))) {
            FS.unlink(`${folder}/${name}`);
        }
        const paths = [];
        for (const file of files) {
            const path = `${folder}/${file.name}`;
            FS.writeFile(path, new Uint8Array(await file.arrayBuffer()));
            paths.push(path);
        }
        return paths;
    };
    const input = document.createElement('input');
    input.type = 'file';
    input.hidden = true;
    input.multiple = many;
    input.accept = endings.split(';').map((ending) => `.${ending}`).join();

    // The question may be answered only once.
    const closed = new AbortController();
    const close = () => {
        closed.abort();
        input.remove();
    };
    const cancel = () => {
        close();
        answer([]);
    };
    const options = {capture: true, signal: closed.signal};
    input.addEventListener('cancel', cancel, options);
    input.addEventListener('change', () => {
        close();
        copy(input.files).then((paths) => answer(paths), (error) => answer([], String(error)));
    }, options);
    // Browsers before 2023 do not tell that the player has changed their mind. But while their
    // window is open, the page gets no clicks, except for the second half of a double click.
    const opened = performance.now();
    window.addEventListener('pointerdown', () => {
        if (performance.now() - opened > 1000) cancel();
    }, options);
    document.body.append(input);
    input.click();
};
