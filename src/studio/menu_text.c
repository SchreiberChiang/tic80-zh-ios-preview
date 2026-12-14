#include "menu_text.h"
#include "studio.h"

enum
{
    MenuChineseAdvance = 8,
};

#if defined(_WIN32)
#include <windows.h>
#include <wchar.h>

static struct
{
    wchar_t path[MAX_PATH];
    HDC dc;
    HFONT font;
    HBITMAP bitmap;
    u32* pixels;
    bool registered;
} Dinkie;

void studioMenuUnloadPreviewFont(void)
{
    if(Dinkie.dc)
        DeleteDC(Dinkie.dc);
    if(Dinkie.bitmap)
        DeleteObject(Dinkie.bitmap);
    if(Dinkie.font)
        DeleteObject(Dinkie.font);
    if(Dinkie.registered)
        RemoveFontResourceExW(Dinkie.path, FR_PRIVATE, NULL);
    memset(&Dinkie, 0, sizeof Dinkie);
}

bool studioMenuLoadPreviewFont(void)
{
    const wchar_t Filename[] = L"DinkieBitmap-7pxDemo.ttf";
    DWORD length = GetModuleFileNameW(NULL, Dinkie.path, COUNT_OF(Dinkie.path));
    if(!length || length >= COUNT_OF(Dinkie.path))
        return true;

    wchar_t* name = wcsrchr(Dinkie.path, L'\\');
    if(!name || COUNT_OF(Dinkie.path) - (name + 1 - Dinkie.path) < COUNT_OF(Filename))
        return true;

    memcpy(name + 1, Filename, sizeof Filename);
    if(GetFileAttributesW(Dinkie.path) == INVALID_FILE_ATTRIBUTES)
        return true;

    if(!AddFontResourceExW(Dinkie.path, FR_PRIVATE, NULL))
        return false;

    Dinkie.registered = true;
    Dinkie.dc = CreateCompatibleDC(NULL);
    Dinkie.font = CreateFontW(-MenuChineseAdvance, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_TT_ONLY_PRECIS, CLIP_DEFAULT_PRECIS,
                              NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"DinkieBitmap 7px Demo");

    wchar_t selected[LF_FACESIZE];
    void* pixels = NULL;
    BITMAPINFO info = {.bmiHeader = {
                          .biSize = sizeof(BITMAPINFOHEADER),
                          .biWidth = MenuChineseAdvance,
                          .biHeight = -MenuChineseAdvance,
                          .biPlanes = 1,
                          .biBitCount = 32,
                          .biCompression = BI_RGB}};
    if(Dinkie.dc && Dinkie.font && SelectObject(Dinkie.dc, Dinkie.font) &&
       GetTextFaceW(Dinkie.dc, COUNT_OF(selected), selected) &&
       wcscmp(selected, L"DinkieBitmap 7px Demo") == 0)
    {
        Dinkie.bitmap = CreateDIBSection(Dinkie.dc, &info, DIB_RGB_COLORS, &pixels, NULL, 0);
        if(Dinkie.bitmap && pixels && SelectObject(Dinkie.dc, Dinkie.bitmap))
        {
            Dinkie.pixels = pixels;
            SetBkMode(Dinkie.dc, TRANSPARENT);
            SetTextColor(Dinkie.dc, RGB(255, 255, 255));
            SetTextAlign(Dinkie.dc, TA_LEFT | TA_BASELINE);
            return true;
        }
    }

    studioMenuUnloadPreviewFont();
    return false;
}

const char* studioMenuFontTitle(void)
{
    return Dinkie.pixels ? "TIC-80 | 丁卯点阵体 7×7（试用）" : "TIC-80 | 寒蝉点阵体 7×7";
}

static bool drawDinkieMenuGlyph(tic_mem* tic, u32 codepoint, s32 x, s32 y, u8 color)
{
    if(!Dinkie.pixels || codepoint > 0xffff)
        return false;

    wchar_t character = (wchar_t)codepoint;
    WORD glyph;
    if(GetGlyphIndicesW(Dinkie.dc, &character, 1, &glyph, GGI_MARK_NONEXISTING_GLYPHS) != 1 ||
       glyph == 0xffff)
        return false;

    // Draw directly into a scratch cell using the original trial font. The
    // next glyph reuses this surface, with no saved glyph table for this font.
    memset(Dinkie.pixels, 0, MenuChineseAdvance * MenuChineseAdvance * sizeof(u32));
    if(!TextOutW(Dinkie.dc, 0, 6, &character, 1) || !GdiFlush())
        return false;

    for(s32 row = 0; row < StudioMenuGlyphHeight; row++)
        for(s32 col = 0; col < MenuChineseAdvance; col++)
            if(Dinkie.pixels[row * MenuChineseAdvance + col] & 0x00ffffff)
                tic_api_pix(tic, x + col, y + row, color, false);

    return true;
}
#endif

static const struct
{
    const char* english;
    const char* chinese;
} MenuLabels[] =
{
    {"1BPP", "1 位色"},
    {"2BPP", "2 位色"},
    {"4BPP", "4 位色"},
    {"ALONE", "仅播放器"},
    {"API", "接口"},
    {"AUTOHIDE MENU", "自动隐藏菜单"},
    {"BANK", "存储区"},
    {"BOOKMARKS", "书签"},
    {"BRUSH", "画笔"},
    {"BUTTONS", "手柄按钮"},
    {"C64", "C64 配色"},
    {"CANVAS", "画布"},
    {"CAPTURE", "截图录屏"},
    {"CHAIN", "联动"},
    {"CODE", "代码"},
    {"CODE EDITOR", "代码编辑器"},
    {"COMMANDS", "命令"},
    {"COMPACT BAR", "紧凑菜单栏"},
    {"CONSOLE", "控制台"},
    {"COPY", "复制"},
    {"CRT MONITOR", "CRT 滤镜"},
    {"CUT", "剪切"},
    {"DB16", "DB16 配色"},
    {"DRAG MAP", "拖动地图"},
    {"DRAW", "绘制"},
    {"EDIT", "编辑"},
    {"EDITOR", "编辑器"},
    {"ENDESGA 16", "ENDESGA 16 配色"},
    {"ERASE", "清除"},
    {"EXPORT", "导出"},
    {"FILL", "填充"},
    {"FIND", "查找"},
    {"FLAGS", "标志"},
    {"FLIP HORZ", "水平翻转"},
    {"FLIP VERT", "垂直翻转"},
    {"FOLLOW", "跟随播放"},
    {"FULLSCREEN", "全屏"},
    {"GAME MENU", "游戏菜单"},
    {"GOTO", "跳转行"},
    {"GRID", "网格"},
    {"HELP", "帮助"},
    {"HOTKEYS", "快捷键"},
    {"HTML", "网页"},
    {"INTEGER SCALE", "整数倍缩放"},
    {"KEY EMACS", "Emacs 键位"},
    {"KEY STANDARD", "标准键位"},
    {"KEY VI", "Vi 键位"},
    {"KEYS", "键盘"},
    {"LICENSE", "许可证"},
    {"LINES", "行号"},
    {"LINUX", "Linux 版"},
    {"LINUX ARM", "Linux ARM 版"},
    {"LOOP", "循环播放"},
    {"MAC INTEL", "Mac Intel 版"},
    {"MACOS", "macOS 版"},
    {"MAP", "地图"},
    {"MAP EDITOR", "地图编辑器"},
    {"MENU", "工具"},
    {"MODE AUTO", "自动缩进模式"},
    {"MODE SPACES", "空格模式"},
    {"MODE TABS", "制表符模式"},
    {"MUSIC", "音乐"},
    {"MUSIC EDITOR", "音乐编辑器"},
    {"NEW", "新建"},
    {"OPTIONS", "设置"},
    {"OUTLINE", "代码大纲"},
    {"PAGE 1", "第 1 页"},
    {"PAGE 2", "第 2 页"},
    {"PAGE 3", "第 3 页"},
    {"PAGE 4", "第 4 页"},
    {"PALETTE", "调色板"},
    {"PASTE", "粘贴"},
    {"PASTEL POP", "粉彩配色"},
    {"PIANO", "钢琴"},
    {"PICKER", "吸管"},
    {"PICO-8", "PICO-8 配色"},
    {"PLAY FRAME", "播放当前帧"},
    {"PLAY FROM NOW", "从此处播放"},
    {"PLAY TRACK", "播放音轨"},
    {"QUIT", "退出"},
    {"RAM", "内存"},
    {"RANDOM", "随机"},
    {"RECORD GIF", "录制 GIF"},
    {"REDO", "重做"},
    {"RESET TRACK", "重置音轨"},
    {"RESUME", "继续运行"},
    {"ROTATE", "旋转"},
    {"RUN", "运行"},
    {"SAVE", "保存"},
    {"SAVE SURF CARTS", "自动保存在线卡带"},
    {"SCREEN", "画面"},
    {"SCREENSHOT", "截图"},
    {"SELECT", "选取"},
    {"SFX", "音效"},
    {"SFX EDITOR", "音效编辑器"},
    {"SHADOW", "文字阴影"},
    {"SHINY 16", "亮彩 16"},
    {"SHOW TILES", "显示图块"},
    {"SIDEBAR", "侧栏"},
    {"SPEC", "规格"},
    {"SPRITE", "精灵"},
    {"SPRITE EDITOR", "精灵编辑器"},
    {"SPRITES", "精灵"},
    {"STARTUP", "启动参数"},
    {"STATUSBAR", "状态栏"},
    {"STOP", "停止"},
    {"SURF", "在线卡带"},
    {"SUSTAIN", "延音"},
    {"SWEETIE 16", "甜心 16"},
    {"TAB SIZE 1", "缩进宽度 1"},
    {"TAB SIZE 2", "缩进宽度 2"},
    {"TAB SIZE 4", "缩进宽度 4"},
    {"TAB SIZE 8", "缩进宽度 8"},
    {"TERMS", "术语"},
    {"TIC-80", "主菜单"},
    {"TILES", "图块"},
    {"TILESET", "图块集"},
    {"TINY FONT", "小字体"},
    {"TOOLS", "工具"},
    {"TRACKER", "轨道"},
    {"UNDO", "撤销"},
    {"VBANK0", "显示层 0"},
    {"VBANK1", "显示层 1"},
    {"VERSION", "版本"},
    {"VRAM", "显存"},
    {"WELCOME", "入门"},
    {"WIN", "Windows 版"},
    {"WOODSPARK", "木火配色"},
    {"WORLD MAP", "全景地图"},
};

const char* studioMenuTranslate(const char* label)
{
    if(!label)
        return "";

    s32 first = 0;
    s32 last = COUNT_OF(MenuLabels);

    while(first < last)
    {
        s32 mid = first + (last - first) / 2;
        s32 order = strcmp(label, MenuLabels[mid].english);
        if(!order)
            return MenuLabels[mid].chinese;
        if(order < 0)
            last = mid;
        else
            first = mid + 1;
    }

    return label;
}

static const struct
{
    u32 codepoint;
    u8 rows[StudioMenuGlyphHeight];
} MenuGlyphs[] =
{
#include "menu_zh_glyphs.inl"
};

static const u8* menuGlyph(u32 codepoint)
{
    s32 first = 0;
    s32 last = COUNT_OF(MenuGlyphs);

    while(first < last)
    {
        s32 mid = first + (last - first) / 2;
        u32 current = MenuGlyphs[mid].codepoint;
        if(current == codepoint)
            return MenuGlyphs[mid].rows;
        if(codepoint < current)
            last = mid;
        else
            first = mid + 1;
    }

    return NULL;
}

static u32 nextMenuCodepoint(const u8** text)
{
    u8 lead = *(*text)++;
    if(lead < 0x80)
        return lead;

    u32 codepoint;
    s32 remaining;

    if((lead & 0xe0) == 0xc0)
    {
        codepoint = lead & 0x1f;
        remaining = 1;
    }
    else if((lead & 0xf0) == 0xe0)
    {
        codepoint = lead & 0x0f;
        remaining = 2;
    }
    else if((lead & 0xf8) == 0xf0)
    {
        codepoint = lead & 0x07;
        remaining = 3;
    }
    else
        return '?';

    for(s32 i = 0; i < remaining; i++)
    {
        u8 next = **text;
        if((next & 0xc0) != 0x80)
            return '?';

        codepoint = (codepoint << 6) | (next & 0x3f);
        ++*text;
    }

    return codepoint;
}

s32 studioMenuTextWidth(const char* text)
{
    s32 width = 0;
    for(const u8* cursor = (const u8*)text; cursor && *cursor;)
    {
        u32 codepoint = nextMenuCodepoint(&cursor);
        width += codepoint < 0x80 ? TIC_FONT_WIDTH : MenuChineseAdvance;
    }
    return width;
}

void studioMenuDrawText(tic_mem* tic, const char* text, s32 x, s32 y, u8 color, s32 width)
{
    for(const u8* cursor = (const u8*)text; cursor && *cursor;)
    {
        u32 codepoint = nextMenuCodepoint(&cursor);
        s32 advance = codepoint < 0x80 ? TIC_FONT_WIDTH : MenuChineseAdvance;
        if(width < advance)
            break;

        bool drawn = false;
#if defined(_WIN32)
        if(codepoint >= 0x80)
            drawn = drawDinkieMenuGlyph(tic, codepoint, x, y, color);
#endif
        if(!drawn)
        {
            const u8* glyph = codepoint >= 0x80 ? menuGlyph(codepoint) : NULL;
            if(glyph)
            {
                for(s32 row = 0; row < StudioMenuGlyphHeight; row++)
                    for(s32 col = 0; col < MenuChineseAdvance - 1; col++)
                        if(glyph[row] & (0x80 >> col))
                            tic_api_pix(tic, x + col, y + row, color, false);
            }
            else
            {
                const char ascii[] = {codepoint < 0x80 ? (char)codepoint : '?', '\0'};
                tic_api_print(tic, ascii, x, y, color, true, 1, false);
            }
        }

        x += advance;
        width -= advance;
    }
}
