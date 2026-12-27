// Runs before the game. The folder of the player is kept in IndexedDB of the browser:
// it is read here, and after that Emscripten writes every change back by itself.
Module['preRun'] = [].concat(Module['preRun'] ?? [], () => {
    const folder = '/libsdl'; // SDL_GetPrefPath gives a folder inside this one
    FS.mkdirTree(folder);
    FS.mount(IDBFS, {autoPersist: true}, folder);
    addRunDependency('player folder');
    FS.syncfs(true, (error) => {
        // Without the storage, for example in a private window, the game still works.
        if (error) err(`Saved games are not available: ${error}`);
        removeRunDependency('player folder');
    });
});
