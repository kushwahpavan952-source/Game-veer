package com.veerstudio.guardianofindia;

import android.os.Build;
import android.view.DisplayCutout;
import android.view.View;
import android.view.WindowInsets;
import org.libsdl.app.SDLActivity;

public class VeerActivity extends SDLActivity {
    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2", "SDL2_image", "SDL2_mixer", "SDL2_ttf", "main" };
    }

    public int[] getSafeInsetsPx() {
        int[] result = new int[] {0, 0, 0, 0};
        View decor = getWindow() != null ? getWindow().getDecorView() : null;
        if (decor != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            WindowInsets insets = decor.getRootWindowInsets();
            if (insets != null && insets.getDisplayCutout() != null) {
                DisplayCutout c = insets.getDisplayCutout();
                result[0] = c.getSafeInsetLeft();
                result[1] = c.getSafeInsetTop();
                result[2] = c.getSafeInsetRight();
                result[3] = c.getSafeInsetBottom();
            }
        }
        return result;
    }
}
