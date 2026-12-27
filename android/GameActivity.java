package org.openrunesword;

import android.content.pm.ApplicationInfo;

import org.libsdl.app.SDLActivity;

/** The window of the game. All the rest is in libmain.so, see src/app/main.cpp. */
public class GameActivity extends SDLActivity {
    @Override
    protected String[] getLibraries() {
        return new String[] {"main"}; // SDL is a part of it
    }

    /**
     * What stands behind the name of the program on a computer, see src/app/options.h:
     * adb shell "am start -n org.openrunesword/.GameActivity --esa arguments '--tome,The Hunt'"
     */
    @Override
    protected String[] getArguments() {
        // Other programs can do it too, so only a package for tests listens.
        boolean isForTests = (getApplicationInfo().flags & ApplicationInfo.FLAG_DEBUGGABLE) != 0;
        String[] arguments = isForTests ? getIntent().getStringArrayExtra("arguments") : null;
        return arguments != null ? arguments : super.getArguments();
    }
}
