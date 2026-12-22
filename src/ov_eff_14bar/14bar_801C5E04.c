#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b2_b700(s32, s32) asm("func_8002CEB4");
void func_801CAEDC_b0_b2_1C60D4_b700(void) asm("func_801C60D4");
void func_801CAE9C_b0_b2_1C6110_b700(s32) asm("func_801C6110");
void func_801CAEBC_b0_b2_1C61F0_b700(s32) asm("func_801C61F0");
void func_801CB014_b0_b2_1C6290_b700(void) asm("func_801C6290");
void func_801CB01C_b0_b2_1C62B0_b700(void) asm("func_801C62B0");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEDC_b0_b2_1C60D4_b700();
        break;
    case 0x180:
        func_801CAE9C_b0_b2_1C6110_b700(arg1);
        break;
    case 0x181:
        func_801CAEBC_b0_b2_1C61F0_b700(arg1);
        break;
    case 1:
        func_801CB014_b0_b2_1C6290_b700();
        break;
    case 2:
        func_801CB01C_b0_b2_1C62B0_b700();
        ret = func_8002CEB4_b0_b2_b700(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b2_b700(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 x, y, z, w; } Sv_h5ECC;
typedef struct { s32 w0; Sv_h5ECC *w4; u8 p[0xC]; u16 h14; } Gs_h5ECC;
extern Sv_h5ECC *D_800A123C_h5ECC asm("D_800A123C");
extern s32 D_801C6300_h5ECC asm("D_801C6300");
extern s32 func_80025114_h5ECC(s32) asm("func_80025114");
extern void func_80090E6C_h5ECC(Gs_h5ECC *, s32) asm("func_80090E6C");
/* Draw g with its vertices swaying. */
void func_801C5ECC(Gs_h5ECC *g, s32 b) {
    Sv_h5ECC *d = D_800A123C_h5ECC;
    Sv_h5ECC *v = g->w4;
    Sv_h5ECC *s = v;
    s32 n = g->h14;
    s32 unused[2];

    while (n != 0) {
        d->x = s->x;
        d->y = s->y + (func_80025114_h5ECC(s->z + (D_801C6300_h5ECC << 4)) * 100 >> 12);
        d->z = s->z + (func_80025114_h5ECC(s->y + (D_801C6300_h5ECC << 6)) * 200 >> 12);
        s++;
        d++;
        n--;
    }
    g->w4 = D_800A123C_h5ECC;
    func_80090E6C_h5ECC(g, b);
    g->w4 = v;
}

extern s32 D_8007EE0C_l asm("D_8007EE0C");
s32 func_80037E68_l(void) asm("func_80037E68");
u8 *func_80041F6C_l(s32) asm("func_80041F6C");
void func_801C5ECC_l(u8 *, s32) asm("func_801C5ECC");

/* Sync the object's sprite with it: angle, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while func_80037E68 is busy. */
void func_801C6004(u8 *arg0) {
    u8 *obj;
    u8 busy;
    u8 *spr;

    busy = func_80037E68_l();
    obj = arg0;
    spr = func_80041F6C_l(*(s32 *)(obj + 0x1C));
    if (busy == 0) {
        *(u16 *)(spr + 0x26) = *(u16 *)(obj + 0x7E);
        if (*(s32 *)(obj + 0x88) & 7) {
            *(u16 *)(spr + 0x1A) |= 2;
            *(u16 *)(spr + 0x20) |= 0x62;
            *(u16 *)(spr + 0x20) |= ((*(u8 *)(obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)(spr + 0x1A) &= ~2;
            *(u16 *)(spr + 0x20) &= ~2;
        }
        *(s32 *)(spr + 0x1C) = *(s32 *)(obj + 0x74);
        func_801C5ECC_l(spr, D_8007EE0C_l);
    }
}

s32 func_80029C68_b73(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b73() asm("func_8002E5B8");
extern s32 D_801C6304_b73 asm("D_801C6304");
extern s32 D_801C634C_b73 asm("D_801C634C");
extern s32 D_801C6394_b73 asm("D_801C6394");

void func_801C60D4(void) {
    D_801C634C_b73 = 0;
    D_801C6394_b73 = 0;
    func_80029C68_b73(&D_801C6304_b73);
    func_8002E5B8_b73();
}

typedef struct { u8 pad[8]; u32 x8; } T6110_h6110;
typedef struct { u8 pad[0x1C]; T6110_h6110 *x1C; } S6110_h6110;
extern s32 D_801C6394_h6110 asm("D_801C6394");
extern s32 D_801C6354_h6110 asm("D_801C6354");
extern s32 D_801C6358_h6110 asm("D_801C6358");
extern s32 D_801C635C_h6110 asm("D_801C635C");
extern s32 D_801C6360_h6110 asm("D_801C6360");
extern s32 func_8004208C_h6110() asm("func_8004208C");
extern S6110_h6110 *func_8003BD34_h6110() asm("func_8003BD34");
extern void func_8003B12C_h6110() asm("func_8003B12C");
extern void func_801C6004_h6110() asm("func_801C6004");
void func_801C6110(s16 *a0) {
    s32 pad[4];
    s32 i;
    S6110_h6110 *p;
    D_801C6394_h6110 = 1;
    D_801C6354_h6110 = a0[4];
    D_801C6358_h6110 = a0[5];
    D_801C635C_h6110 = a0[6];
    D_801C6360_h6110 = a0[7];
    i = 0;
    while ((i = func_8004208C_h6110(i, 0xA, 0x7261656E)) != 0) {
        p = 0;
        while ((p = func_8003BD34_h6110(p, i)) != 0) {
            if ((p->x1C->x8 & 0x3F) == 0xE) {
                func_8003B12C_h6110(p, func_801C6004_h6110);
            }
        }
    }
}

typedef struct { u8 pad[8]; u32 x8; } T61F0_h61F0;
typedef struct { u8 pad[0x1C]; T61F0_h61F0 *x1C; } S61F0_h61F0;
extern s32 D_801C6394_h61F0 asm("D_801C6394");
extern s32 func_8004208C_h61F0() asm("func_8004208C");
extern u8 D_80039038_h61F0[] asm("D_80039038");
extern S61F0_h61F0 *func_8003BD34_h61F0() asm("func_8003BD34");
extern void func_8003B12C_h61F0() asm("func_8003B12C");
void func_801C61F0(void) {
    s32 i = 0;
    S61F0_h61F0 *p;
    D_801C6394_h61F0 = 0;
    while ((i = func_8004208C_h61F0(i, 0xA, 0x7261656E)) != 0) {
        p = func_8003BD34_h61F0(0, i);
        if (p != 0 && (p->x1C->x8 & 0x3F) == 0xE) {
            func_8003B12C_h61F0(p, D_80039038_h61F0);
        }
    }
}

extern s32 D_801C6300_c asm("D_801C6300"); extern s16 D_1F800010_c asm("D_1F800010");
void func_801C6290(void) { D_801C6300_c += D_1F800010_c; }

s32 func_80029C94_b74(s32 *) asm("func_80029C94");
extern s32 D_801C6304_b74 asm("D_801C6304");

void func_801C62B0(void) {
    func_80029C94_b74(&D_801C6304_b74);
}
