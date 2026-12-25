#include "common.h"

extern s32 D_80063D30_h04B4 asm("D_80063D30");
extern s8 D_80063CA1_h04B4[] asm("D_80063CA1");
extern s32 D_80063D34_h04B4 asm("D_80063D34");
extern char D_8006CE40_h04B4[] asm("D_8006CE40");
extern void write_h04B4(s32, char *, s32) asm("write");
void putcharBuffered(char c) {
    switch (c) {
    case '\n':
        putcharBuffered('\r');
        D_80063D30_h04B4 = 0;
        break;
    case '\t':
        do {
            putcharBuffered(' ');
        } while (D_80063D30_h04B4 & 7);
        return;
    default:
        if (D_80063CA1_h04B4[(u8)c] & 0x97) {
            D_80063D30_h04B4++;
        }
        break;
    }
    if (D_80063D34_h04B4 >= 0x20) {
        write_h04B4(1, D_8006CE40_h04B4, D_80063D34_h04B4);
        D_80063D34_h04B4 = 0;
    }
    {
        s32 *p = &D_80063D34_h04B4;
        s32 n = *p;
        D_8006CE40_h04B4[n] = c;
        *p = n + 1;
    }
}

extern s32 D_80063D34;
extern u8 D_8006CE40[];
s32 write(s32, void *, s32);
void putcharFlush(void) {
    if (D_80063D34 > 0) {
        write(1, D_8006CE40, D_80063D34);
        D_80063D34 = 0;
    }
}

typedef struct { s32 a; } Up_h05EC;
extern void putcharBuffered_h05EC(char) asm("putcharBuffered");
extern s32 write_h05EC(s32, u8 *, s32) asm("write");
extern s32 D_80063D30_h05EC asm("D_80063D30");
extern s8 D_80063CA1_h05EC[] asm("D_80063CA1");
extern s32 D_80063D34_h05EC asm("D_80063D34");
extern u8 D_8006CE40_h05EC[] asm("D_8006CE40");
static __inline__ void put(char c) {
    switch (c) {
    case '\n':
        putcharBuffered_h05EC('\r');
        D_80063D30_h05EC = 0;
        break;
    case '\t':
        do {
            putcharBuffered_h05EC(' ');
        } while (D_80063D30_h05EC & 7);
        return;
    default:
        if (D_80063CA1_h05EC[(u8)c] & 0x97) {
            D_80063D30_h05EC++;
        }
        break;
    }
    if (D_80063D34_h05EC >= 0x20) {
        write_h05EC(1, D_8006CE40_h05EC, D_80063D34_h05EC);
        D_80063D34_h05EC = 0;
    }
    D_8006CE40_h05EC[D_80063D34_h05EC++] = c;
}
static __inline__ void flush(void) {
    if (D_80063D34_h05EC > 0) {
        write_h05EC(1, D_8006CE40_h05EC, D_80063D34_h05EC);
        D_80063D34_h05EC = 0;
    }
}
void putchar(char c) {
    put(c);
    flush();
}
