// iPhone editor keyboard geometry/gesture rules shared by draw and input.
#pragma once
enum { IOS_KEY_PAGES = 4 };
typedef struct { int key; const char* text; } IosEditorKey;
enum { IosEditorToggle = -1, IosEditorSymbols = -2, IosEditorPrev = -3, IosEditorNext = -4 };
#define K(code, label) {tic_key_##code, label}
static const IosEditorKey iosShortcutPages[IOS_KEY_PAGES][5] = {
    {K(escape,"ESC"), K(ctrl,"CTRL"), K(alt,"ALT"), K(shift,"SHIFT"), K(tab,"TAB")},
    {K(f1,"F1"), K(f2,"F2"), K(f3,"F3"), K(f4,"F4"), K(f5,"F5")},
    {K(f6,"F6"), K(f7,"F7"), K(f8,"F8"), K(f9,"F9"), K(f10,"F10")},
    {K(f11,"F11"), K(f12,"F12"), K(home,"HOME"), K(end,"END"), K(delete,"DEL")},
};
static const IosEditorKey iosLetterRows[3][10] = {
    {K(q,"Q"),K(w,"W"),K(e,"E"),K(r,"R"),K(t,"T"),K(y,"Y"),K(u,"U"),K(i,"I"),K(o,"O"),K(p,"P")},
    {K(a,"A"),K(s,"S"),K(d,"D"),K(f,"F"),K(g,"G"),K(h,"H"),K(j,"J"),K(k,"K"),K(l,"L")},
    {K(shift,"SH"),K(z,"Z"),K(x,"X"),K(c,"C"),K(v,"V"),K(b,"B"),K(n,"N"),K(m,"M"),K(backspace,"BS")},
};
static const IosEditorKey iosSymbolRows[3][10] = {
    {K(1,"1"),K(2,"2"),K(3,"3"),K(4,"4"),K(5,"5"),K(6,"6"),K(7,"7"),K(8,"8"),K(9,"9"),K(0,"0")},
    {K(minus,"-"),K(equals,"="),K(leftbracket,"["),K(rightbracket,"]"),K(backslash,"\\"),K(semicolon,";"),K(apostrophe,"'"),K(grave,"`"),K(backspace,"BS")},
    {K(shift,"SH"),K(comma,","),K(period,"."),K(slash,"/"),K(left,"L"),K(right,"R"),K(up,"UP"),K(down,"DN"),K(tab,"TAB")},
};
#undef K
typedef struct { SDL_Rect rect; IosEditorKey key; } IosEditorCap;
enum { IOS_MAX_CAPS = 40 };

static SDL_Rect iosKeyRect(SDL_Rect box, int col, int cols, int row)
{
    const int x1 = box.x + box.w * col / cols;
    const int x2 = box.x + box.w * (col + 1) / cols;
    const int y1 = box.y + box.h * row / 5;
    const int y2 = box.y + box.h * (row + 1) / 5;
    return (SDL_Rect){x1, y1, x2-x1, y2-y1};
}

static int iosMakeEditorCaps(SDL_Rect box, int page, bool symbols, IosEditorCap caps[IOS_MAX_CAPS])
{
    if(box.w <= 0 || box.h <= 0 || page < 0 || page >= IOS_KEY_PAGES) return 0;
    int n = 0;
    for(int i=0;i<5;i++) caps[n++] = (IosEditorCap){iosKeyRect(box,i,5,0),iosShortcutPages[page][i]};
    for(int r=0;r<3;r++)
    {
        int cols = r == 0 ? 10 : 9;
        SDL_Rect row = box;
        if(cols == 9) { row.x += box.w/20; row.w -= 2*(box.w/20); }
        for(int c=0;c<cols;c++)
            caps[n++] = (IosEditorCap){iosKeyRect(row,c,cols,r+1),symbols?iosSymbolRows[r][c]:iosLetterRows[r][c]};
    }
    static const int edges[] = {0,2,3,7,9,10};
    const IosEditorKey bottom[] = {{IosEditorSymbols,symbols?"ABC":"123"},
      {IosEditorPrev,"<"},{tic_key_space,"SPACE"},{tic_key_return,"ENTER"},{IosEditorNext,">"}};
    for(int i=0;i<5;i++)
    {
        SDL_Rect a=iosKeyRect(box,edges[i],10,4);
        a.w=box.x + box.w*edges[i+1]/10 - a.x;
        caps[n++]=(IosEditorCap){a,bottom[i]};
    }
    return n;
}

static int iosEditorAction(int startKey, int endKey, bool strip, int dx, int dy)
{
    if(strip && (dx >= 16 || dx <= -16) && dx*dx > dy*dy)
        return dx < 0 ? IosEditorNext : IosEditorPrev;
    if(dx > 10 || dx < -10 || dy > 10 || dy < -10 || startKey != endKey)
        return tic_key_unknown;
    return startKey;
}
