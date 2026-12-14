#pragma once

#include "api.h"

enum
{
    StudioMenuGlyphHeight = 7,
    StudioMenuBarHeight = StudioMenuGlyphHeight + 2,
};

const char* studioMenuTranslate(const char* label);
s32 studioMenuTextWidth(const char* text);
void studioDrawUnicodeGlyph(tic_mem* tic, u32 codepoint, s32 x, s32 y, u8 color);
void studioMenuDrawText(tic_mem* tic, const char* text, s32 x, s32 y, u8 color, s32 width);

#if defined(_WIN32)
bool studioMenuLoadPreviewFont(void);
void studioMenuUnloadPreviewFont(void);
const char* studioMenuFontTitle(void);
#endif
