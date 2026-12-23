#include "common.h"

extern s32 D_80063D30_h04B4 asm("D_80063D30");
extern s8 D_80063CA1_h04B4[] asm("D_80063CA1");
extern s32 D_80063D34_h04B4 asm("D_80063D34");
extern char D_8006CE40_h04B4[] asm("D_8006CE40");
extern void write_h04B4(s32, char *, s32) asm("write");
void func_800104B4(char c) {
    switch (c) {
    case '\n':
        func_800104B4('\r');
        D_80063D30_h04B4 = 0;
        break;
    case '\t':
        do {
            func_800104B4(' ');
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
void func_800105B0(void) {
    if (D_80063D34 > 0) {
        write(1, D_8006CE40, D_80063D34);
        D_80063D34 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libc2/putchar", func_800105EC);
