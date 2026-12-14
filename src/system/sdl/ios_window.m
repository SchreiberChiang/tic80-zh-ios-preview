#import <UIKit/UIKit.h>
#include <math.h>

#include "SDL.h"
#include "SDL_syswm.h"

SDL_Rect iosWindowSafeArea(SDL_Window* window)
{
    SDL_Rect bounds = {0};
    SDL_GetWindowSize(window, &bounds.w, &bounds.h);

    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if(SDL_GetWindowWMInfo(window, &info) && info.subsystem == SDL_SYSWM_UIKIT)
    {
        UIWindow* nativeWindow = info.info.uikit.window;
        if(nativeWindow)
        {
            const UIEdgeInsets insets = nativeWindow.safeAreaInsets;
            const int left = (int)ceil(insets.left);
            const int top = (int)ceil(insets.top);
            const int width = bounds.w - left - (int)ceil(insets.right);
            const int height = bounds.h - top - (int)ceil(insets.bottom);
            if(width > 0 && height > 0)
                bounds = (SDL_Rect){left, top, width, height};
        }
    }

    return bounds;
}
