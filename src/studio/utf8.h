#pragma once

// The cart and syntax table use byte offsets. A malformed byte is a separate
// cell, so older carts with legacy font bytes can still be edited.
static inline s32 studioUtf8Decode(const char* text, u32* codepoint)
{
    const u8 lead = (u8)*text;
    *codepoint = lead;
    if(lead < 0x80)
        return lead != 0;

    const s32 size = lead >= 0xc2 && lead <= 0xdf ? 2
                   : lead >= 0xe0 && lead <= 0xef ? 3
                   : lead >= 0xf0 && lead <= 0xf4 ? 4 : 1;
    if(size == 1)
        return size;

    u32 value = lead & (0x7f >> size);
    for(s32 i = 1; i < size; i++)
    {
        const u8 byte = (u8)text[i];
        if((byte & 0xc0) != 0x80)
            return 1;
        value = (value << 6) | (byte & 0x3f);
    }

    if((size == 3 && value < 0x800) || (size == 4 && value < 0x10000) ||
        (value >= 0xd800 && value <= 0xdfff) || value > 0x10ffff)
        return 1;

    *codepoint = value;
    return size;
}

static inline s32 studioUtf8Length(const char* text)
{
    u32 unused;
    return studioUtf8Decode(text, &unused);
}

static inline char* studioUtf8Start(const char* start, char* position)
{
    char* lead = position;
    while(lead > start && position - lead < 3 && ((u8)*lead & 0xc0) == 0x80)
        --lead;
    return lead + studioUtf8Length(lead) > position ? lead : position;
}

static inline char* studioUtf8Previous(const char* start, char* position)
{
    return position > start ? studioUtf8Start(start, position - 1) : position;
}

static inline s32 studioUtf8Encode(u32 codepoint, char* text)
{
    if(codepoint < 0x80)
    {
        *text = (char)codepoint;
        return 1;
    }

    if((codepoint >= 0xd800 && codepoint <= 0xdfff) || codepoint > 0x10ffff)
        return 0;

    const s32 size = codepoint < 0x800 ? 2 : codepoint < 0x10000 ? 3 : 4;
    for(s32 i = size - 1; i > 0; i--)
    {
        text[i] = (char)(0x80 | (codepoint & 0x3f));
        codepoint >>= 6;
    }
    text[0] = (char)(((0xff << (8 - size)) & 0xff) | codepoint);
    return size;
}
