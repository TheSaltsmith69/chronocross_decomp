#include "common.h"

INCLUDE_ASM("asm/ov_eff_opthedo/nonmatchings/opthedo_801C5E04", func_801C5E04);

INCLUDE_ASM("asm/ov_eff_opthedo/nonmatchings/opthedo_801C5E04", func_801C5F8C);

s32 func_80029C68_b189(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b189() asm("func_8002E5B8");
extern s32 D_801C631C_b189 asm("D_801C631C");

void func_801C61CC(void) {
    func_80029C68_b189(&D_801C631C_b189);
    func_8002E5B8_b189();
}

void func_801C61F8(void) {
}

typedef struct { s16 x, y, z, w; } H6200_h6200;
typedef struct { s32 m[8]; } M6200_h6200;
typedef struct { u8 pad[0x84]; s32 x, y, z; u8 pad2[0x16]; s16 xA6; } S6200_h6200;
typedef struct { S6200_h6200 *x0; s16 x4, x6, x8; } P6200_h6200;
extern P6200_h6200 *func_800309D0_h6200() asm("func_800309D0");
extern u8 D_801C631C_h6200[] asm("D_801C631C");
extern void func_80029C94_h6200() asm("func_80029C94");
extern void func_80031AC0_h6200() asm("func_80031AC0");
void func_801C6200(void) {
    M6200_h6200 b, a;
    H6200_h6200 v, w;
    P6200_h6200 *p;
    S6200_h6200 *q;
    s32 i;
    func_80029C94_h6200(D_801C631C_h6200);
    func_80031AC0_h6200(&a, 3, 0);
    func_80031AC0_h6200(&b, 4, 0);
    v.x = 0;
    v.y = 0;
    v.z = 0;
    w.x = b.m[5];
    w.y = b.m[6];
    w.z = b.m[7];
    i = 0;
    while ((p = func_800309D0_h6200(i++)) != 0) {
        q = p->x0;
        q->xA6 = 0xC00;
        q->x = p->x4 << 12;
        q->y = p->x6 << 12;
        q->z = p->x8 << 12;
    }
}
