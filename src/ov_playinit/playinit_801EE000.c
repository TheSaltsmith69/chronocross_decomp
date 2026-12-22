#include "common.h"

typedef struct { u8 pad[0x2718]; u16 a[0x180]; u8 b[0x100]; } SE000_hE000;
extern SE000_hE000 *D_800E4184_hE000 asm("D_800E4184");
extern u8 D_801EE4F8_hE000[] asm("D_801EE4F8");
s32 func_801EE000(s32 a0) {
    s32 v = D_800E4184_hE000->a[a0];
    s32 i;
    if (D_800E4184_hE000->b[a0] == 0) {
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (D_801EE4F8_hE000[i] == v) {
            return -1;
        }
    }
    return v;
}

typedef struct { u8 pad[0x2B98]; u16 a[0xC0]; u8 b[0x100]; } SE05C_hE05C;
extern SE05C_hE05C *D_800E4184_hE05C asm("D_800E4184");
s32 func_801EE05C(s32 a0) {
    s32 v = D_800E4184_hE05C->a[a0];
    if (D_800E4184_hE05C->b[a0] == 0) {
        return -1;
    }
    if (v >= 0x7E) {
        return -1;
    }
    if ((u32)(v - 0x25) < 12) {
        return -1;
    }
    return v;
}

INCLUDE_ASM("asm/ov_playinit/nonmatchings/playinit_801EE000", func_801EE0B0);
