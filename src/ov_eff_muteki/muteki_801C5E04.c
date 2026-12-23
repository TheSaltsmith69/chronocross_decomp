#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b2_b709(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2_1C6028_b709(void) asm("func_801C6028");
void func_801CAFCC_b2_1C608C_b709(void) asm("func_801C608C");
void func_801CB138_b2_1C6094_b709(void) asm("func_801C6094");
void func_801CAE84_b2_1C5F88_b709(s32) asm("func_801C5F88");
/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2_1C6028_b709();
        break;
    case 0x180:
        func_801CAE84_b2_1C5F88_b709(arg1);
        break;
    case 1:
        func_801CAFCC_b2_1C608C_b709();
        break;
    case 2:
        func_801CB138_b2_1C6094_b709();
        ret = func_8002CEB4_b2_b709(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2_b709(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 x0, x2; u16 x4, x6; s32 x8, xC, x10; } S5EB4_h5EB4;
extern s16 D_1F800010_h5EB4 asm("D_1F800010");
extern s32 func_80041F0C_h5EB4() asm("func_80041F0C");
extern s32 func_80041F6C_h5EB4() asm("func_80041F6C");
extern s32 D_8007EE0C_h5EB4 asm("D_8007EE0C");
extern void func_801C60C0_h5EB4() asm("func_801C60C0");
extern void func_80033F20_h5EB4() asm("func_80033F20");
void func_801C5EB4(S5EB4_h5EB4 *a0) {
    s32 r;
    a0->x8 += D_1F800010_h5EB4;
    r = func_80041F0C_h5EB4(0x15, 0x7A6E6572);
    if (r != 0) {
        func_801C60C0_h5EB4(func_80041F6C_h5EB4(r), a0->x0, a0->x2, D_8007EE0C_h5EB4, a0->x10);
    }
    a0->x0 += a0->x4 * (u16)D_1F800010_h5EB4;
    a0->x2 += a0->x6 * (u16)D_1F800010_h5EB4;
    if (a0->xC < a0->x8) {
        func_80033F20_h5EB4(a0);
    }
}

u8 *func_80033D80_b180(s32, s32 *) asm("func_80033D80");
void func_801C5EB4_b180() asm("func_801C5EB4");

void func_801C5F88(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = func_80033D80_b180(0x14, func_801C5EB4_b180);
    if (temp_v0 != NULL) {
        *(s32 *)(temp_v0 + 8) = 0;
        *(u16 *)temp_v0 = (u16) *(u16 *)(arg0 + 8);
        *(u16 *)(temp_v0 + 2) = (u16) *(u16 *)(arg0 + 0xA);
        *(u16 *)(temp_v0 + 4) = (u16) *(u16 *)(arg0 + 0xC);
        *(u16 *)(temp_v0 + 6) = (u16) *(u16 *)(arg0 + 0xE);
        *(u8 *)(temp_v0 + 0x10) = (u8) *(u8 *)(arg0 + 0x10);
        *(u8 *)(temp_v0 + 0x11) = (u8) *(u8 *)(arg0 + 0x12);
        *(u8 *)(temp_v0 + 0x12) = (u8) *(u8 *)(arg0 + 0x14);
        *(s32 *)(temp_v0 + 0xC) = (s32) *(s16 *)(arg0 + 4);
    }
}

s32 func_80029C68_b181(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b181() asm("func_8002E5B8");
u8 *func_8003099C_b181(s32) asm("func_8003099C");
s32 func_8009B0D8_b181(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b181(s32) asm("func_800B4058");
s32 func_800B417C_b181() asm("func_800B417C");
extern s32 D_801C6398_b181 asm("D_801C6398");
extern u8 *D_801C63D8_b181 asm("D_801C63D8");

void func_801C6028(void) {
    u8 *temp_v0;

    func_80029C68_b181(&D_801C6398_b181);
    func_8002E5B8_b181();
    func_800B4058_b181(1);
    func_800B417C_b181();
    temp_v0 = func_8003099C_b181(0);
    D_801C63D8_b181 = temp_v0;
    *(s16 *)(temp_v0 + 0xC) = 0x80;
    func_8009B0D8_b181(*(s32 *)temp_v0, 0x80, *(u8 *)(temp_v0 + 0x1A));
}

void func_801C608C(void) {
}

s32 func_80029C94_b182(s32 *) asm("func_80029C94");
s32 func_800B409C_b182() asm("func_800B409C");
extern s32 D_801C6398_b182 asm("D_801C6398");

void func_801C6094(void) {
    func_80029C94_b182(&D_801C6398_b182);
    func_800B409C_b182();
}

typedef struct { s16 h0; u16 h2; } Ev_h60C0;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h60C0;
typedef struct { u8 t0, t1, t2, len; u32 w4; } Dm_h60C0;
extern s32 D_8007ED6C_h60C0 asm("D_8007ED6C");
extern void SetRotMatrix_h60C0(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h60C0(s32) asm("SetTransMatrix");
extern void func_8004257C_h60C0(s16, s16, Ev_h60C0 *, s32, s32, s32, s32) asm("func_8004257C");
extern void func_80011474_h60C0(void *, s32) asm("func_80011474");
extern void AddPrim_h60C0(s32, void *) asm("AddPrim");
extern u8 *D_1F800014_h60C0 asm("D_1F800014");
static __inline__ void *al_h60C0(s32 n) {
    u8 *r = D_1F800014_h60C0;
    D_1F800014_h60C0 = r + n;
    return r;
}
void func_801C60C0(Ev_h60C0 *e, s32 x, s32 y, s32 ot, u32 c) {
    s32 n = e->h2;
    s32 dx, dy, sx, sy, i;

    if (x >= 0 && y >= 0 && x < 0x141 && y < 0xE1) {
        dx = 0x140 - x - x;
        sx = (dx << 12) / n;
        x <<= 12;
        dy = 0xE0 - y - y;
        sy = (dy << 12) / n;
        y <<= 12;
        for (i = 0; i < n; i++) {
            SetRotMatrix_h60C0(D_8007ED6C_h60C0);
            SetTransMatrix_h60C0(D_8007ED6C_h60C0);
            func_8004257C_h60C0(x >> 12, y >> 12, e, i + 1, ot + 4, 2, 0x808080);
            x += sx;
            y += sy;
        }
        c &= 0xFFFFFF;
        if (c != 0) {
            s32 r, g, b, z;
            F4_h60C0 *p;
            Dm_h60C0 *q;
            u8 *m0;
            s32 m;

            z = 0x25400;
            m0 = D_1F800014_h60C0;
            p = (F4_h60C0 *)m0;
            D_1F800014_h60C0 = m0 + 24;
            b = c >> 16;
            g = (c >> 8) & 0xFF;
            r = c & 0xFF;
            m = z - (dx * dx + dy * dy);
            if (r != 0) {
                r = z / r;
                r = m / r;
            }
            if (g != 0) {
                g = z / g;
                g = m / g;
            }
            if (b != 0) {
                b = z / b;
                b = m / b;
            }
            p->len = 5;
            p->code = 0x28;
            p->r0 = r;
            p->g0 = g;
            p->b0 = b;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 0x140;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 0xE0;
            p->x3 = 0x140;
            p->y3 = 0xE0;
            func_80011474_h60C0(p, 1);
            AddPrim_h60C0(ot, p);
            q = al_h60C0(sizeof(Dm_h60C0));
            q->len = 1;
            q->w4 = 0xE1000220;
            AddPrim_h60C0(ot, q);
        }
    }
}
