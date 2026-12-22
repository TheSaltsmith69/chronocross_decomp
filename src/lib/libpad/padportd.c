#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padportd", PadInitDirect);

void func_80017184(u8 *arg0) {
    s32 fill;
    s32 i;
    u8 *p;
    if (arg0[0x49] != 0) {
        p = arg0 + 0x5D;
        fill = 0xFF;
        i = 5;
        arg0[0x49] = 0;
        arg0[0x46] = 0;
        *(s16 *)(arg0 + 0xE6) = 0;
        *(s32 *)(arg0 + 0x14) = 0;
        *(s32 *)(arg0 + 0x18) = 0;
        arg0[0xE3] = 0;
        arg0[0xE4] = 0;
        *(s16 *)(arg0 + 0xE6) = 0;
        arg0[0xE9] = 0;
        arg0[0xEA] = 0;
        *(s32 *)arg0 = 0;
        *(s32 *)(arg0 + 4) = 0;
        *(s32 *)(arg0 + 8) = 0;
        do {
            *p = fill;
            i -= 1;
            p += 1;
        } while (i >= 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padportd", func_800171EC);

void func_800172E0(u8 *p) {
    u8 v = p[0x37];
    p[0x37] = 0;
    p[0x38] = v;
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padportd", func_800172F0);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padportd", func_800173AC);

extern u8 D_8006E880[];
s32 func_80017628(u8 *p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p == D_8006E880 + i * 0xF0) {
            return (i + 1) * 0x10;
        }
    }
    return 0xFF;
}

extern u8 D_8006E880[];
u8 *func_80017660(s32 port) {
    u8 *p = D_8006E880;
    if (port & 0xF0) {
        p += 0xF0;
    }
    return p;
}
