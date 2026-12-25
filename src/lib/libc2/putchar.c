#include "common.h"

extern s32 gPutColumn;
extern s8 _ctype_[];
extern s32 gPutCount;
extern u8 gPutText[];

s32 write(s32, void *, s32);
void putcharBuffered(char);

void putcharBuffered(char c) {
    switch (c) {
    case '\n':
        putcharBuffered('\r');
        gPutColumn = 0;
        break;
    case '\t':
        do {
            putcharBuffered(' ');
        } while (gPutColumn & 7);
        return;
    default:
        if (_ctype_[(u8)c] & 0x97) {
            gPutColumn++;
        }
        break;
    }
    if (gPutCount >= 0x20) {
        write(1, gPutText, gPutCount);
        gPutCount = 0;
    }
    {
        s32 *p = &gPutCount;
        s32 n = *p;
        gPutText[n] = c;
        *p = n + 1;
    }
}

void putcharFlush(void) {
    if (gPutCount > 0) {
        write(1, gPutText, gPutCount);
        gPutCount = 0;
    }
}

static __inline__ void put(char c) {
    switch (c) {
    case '\n':
        putcharBuffered('\r');
        gPutColumn = 0;
        break;
    case '\t':
        do {
            putcharBuffered(' ');
        } while (gPutColumn & 7);
        return;
    default:
        if (_ctype_[(u8)c] & 0x97) {
            gPutColumn++;
        }
        break;
    }
    if (gPutCount >= 0x20) {
        write(1, gPutText, gPutCount);
        gPutCount = 0;
    }
    gPutText[gPutCount++] = c;
}

static __inline__ void flush(void) {
    if (gPutCount > 0) {
        write(1, gPutText, gPutCount);
        gPutCount = 0;
    }
}

void putchar(char c) {
    put(c);
    flush();
}
