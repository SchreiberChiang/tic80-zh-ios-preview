#pragma once

typedef struct
{
    SDL_Rect screen;
    SDL_Rect keyboard;
} IosLayout;

static IosLayout iosLayout(SDL_Rect safe, bool showKeyboard, bool alignTop, bool integerScale)
{
    enum { Margin = 8, Gap = 12 };
    const SDL_Rect area = safe.w > 2 * Margin && safe.h > 2 * Margin
        ? (SDL_Rect){safe.x + Margin, safe.y + Margin, safe.w - 2 * Margin, safe.h - 2 * Margin}
        : safe;
    IosLayout layout = {0};
    if(area.w <= 0 || area.h <= 0)
        return layout;

    int width = area.w;
    if(showKeyboard && area.h > Gap)
    {
        // Fit both original aspect ratios into the available height.
        const int maxWidth = (area.h - Gap) * TIC80_FULLWIDTH * KBD_COLS
            / (TIC80_FULLHEIGHT * KBD_COLS + KBD_ROWS * TIC80_FULLWIDTH);
        width = SDL_min(width, maxWidth);
        if(width >= KBD_COLS)
            layout.keyboard = (SDL_Rect){area.x + (area.w - width) / 2, 0, width, width * KBD_ROWS / KBD_COLS};
    }

    if(!layout.keyboard.h)
        width = SDL_min(area.w, area.h * TIC80_FULLWIDTH / TIC80_FULLHEIGHT);
    if(integerScale && width >= TIC80_FULLWIDTH)
        width -= width % TIC80_FULLWIDTH;

    const int height = width * TIC80_FULLHEIGHT / TIC80_FULLWIDTH;
    const int total = height + (layout.keyboard.h ? Gap + layout.keyboard.h : 0);
    const int y = area.y + (alignTop ? 0 : (area.h - total) / 2);
    layout.screen = (SDL_Rect){area.x + (area.w - width) / 2, y, width, height};
    if(layout.keyboard.h)
        layout.keyboard.y = y + height + Gap;

    return layout;
}
