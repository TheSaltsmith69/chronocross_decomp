#include "common.h"

extern s32 gPutColumn_h04B4 asm("gPutColumn");
extern s8 _ctype__h04B4[] asm("_ctype_");
extern s32 gPutCount_h04B4 asm("gPutCount");
extern char gPutText_h04B4[] asm("gPutText");
extern void write_h04B4(s32, char *, s32) asm("write");
void putcharBuffered(char c) {
    switch (c) {
    case '\n':
        putcharBuffered('\r');
        gPutColumn_h04B4 = 0;
        break;
    case '\t':
        do {
            putcharBuffered(' ');
        } while (gPutColumn_h04B4 & 7);
        return;
    default:
        if (_ctype__h04B4[(u8)c] & 0x97) {
            gPutColumn_h04B4++;
        }
        break;
    }
    if (gPutCount_h04B4 >= 0x20) {
        write_h04B4(1, gPutText_h04B4, gPutCount_h04B4);
        gPutCount_h04B4 = 0;
    }
    {
        s32 *p = &gPutCount_h04B4;
        s32 n = *p;
        gPutText_h04B4[n] = c;
        *p = n + 1;
    }
}

extern s32 gPutCount;
extern u8 gPutText[];
s32 write(s32, void *, s32);
void putcharFlush(void) {
    if (gPutCount > 0) {
        write(1, gPutText, gPutCount);
        gPutCount = 0;
    }
}

typedef struct { s32 a; } Up_h05EC;
extern void putcharBuffered_h05EC(char) asm("putcharBuffered");
extern s32 write_h05EC(s32, u8 *, s32) asm("write");
extern s32 gPutColumn_h05EC asm("gPutColumn");
extern s8 _ctype__h05EC[] asm("_ctype_");
extern s32 gPutCount_h05EC asm("gPutCount");
extern u8 gPutText_h05EC[] asm("gPutText");
static __inline__ void put(char c) {
    switch (c) {
    case '\n':
        putcharBuffered_h05EC('\r');
        gPutColumn_h05EC = 0;
        break;
    case '\t':
        do {
            putcharBuffered_h05EC(' ');
        } while (gPutColumn_h05EC & 7);
        return;
    default:
        if (_ctype__h05EC[(u8)c] & 0x97) {
            gPutColumn_h05EC++;
        }
        break;
    }
    if (gPutCount_h05EC >= 0x20) {
        write_h05EC(1, gPutText_h05EC, gPutCount_h05EC);
        gPutCount_h05EC = 0;
    }
    gPutText_h05EC[gPutCount_h05EC++] = c;
}
static __inline__ void flush(void) {
    if (gPutCount_h05EC > 0) {
        write_h05EC(1, gPutText_h05EC, gPutCount_h05EC);
        gPutCount_h05EC = 0;
    }
}
void putchar(char c) {
    put(c);
    flush();
}
