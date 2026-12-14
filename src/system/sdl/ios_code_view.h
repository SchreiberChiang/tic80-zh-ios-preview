// The same source/destination pairs drive both the code view and its pointer.
#pragma once
typedef struct { SDL_Rect src, dst; } IosCodeLayer;
typedef struct { IosCodeLayer menu, body, status; } IosCodeView;

static IosCodeView iosMakeCodeView(SDL_Rect safe, int menuRows, int statusRows)
{
    enum { Side = 8, MenuHeight = 30, StatusHeight = 22, Gap = 6, Zoom = 3 };
    IosCodeView out = {0};
    const int w = safe.w - Side * 2;
    const int statusH = statusRows ? StatusHeight + Gap : 0;
    const int h = safe.h - MenuHeight - 2*Gap - statusH;
    const int sw = SDL_min(TIC80_WIDTH, w / Zoom);
    const int sh = SDL_min(TIC80_HEIGHT-menuRows-statusRows, h / Zoom);
    if(w <= 0 || sw < 30 || sh < 21 || menuRows <= 0) return out;
    out.menu = (IosCodeLayer){
        {TIC80_MARGIN_LEFT,TIC80_MARGIN_TOP,TIC80_WIDTH,menuRows},
        {safe.x+Side,safe.y+Gap,w,MenuHeight}
    };
    out.body = (IosCodeLayer){
        {TIC80_MARGIN_LEFT,TIC80_MARGIN_TOP+menuRows,sw,sh},
        {safe.x+Side,safe.y+Gap+MenuHeight+Gap,sw*Zoom,sh*Zoom}
    };
    if(statusRows)
        out.status = (IosCodeLayer){
            {TIC80_MARGIN_LEFT,TIC80_MARGIN_TOP+TIC80_HEIGHT-statusRows,TIC80_WIDTH,statusRows},
            {safe.x+Side,out.body.dst.y+out.body.dst.h+Gap,w,StatusHeight}
        };
    return out;
}

static bool iosCodeMapPoint(const IosCodeLayer* part, SDL_Point pt, SDL_Point* out)
{
    const SDL_Rect dst=part->dst,src=part->src;
    if(!SDL_PointInRect(&pt,&dst)) return false;
    out->x=src.x+(pt.x-dst.x)*src.w/dst.w;
    out->y=src.y+(pt.y-dst.y)*src.h/dst.h;
    return true;
}
