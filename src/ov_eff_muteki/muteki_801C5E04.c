#include "effect.h"

typedef struct {
    s16 x0, x2;
    u16 x4, x6;
    s32 x8, xC, x10;
} S5EB4;
typedef struct {
    s16 h0;
    u16 h2;
} Ev;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4;
typedef struct {
    u8 t0, t1, t2, len;
    u32 w4;
} Dm;

extern u8 D_801C6398[];
extern BattleChar *D_801C63D8;

void func_801C5EB4(S5EB4 *a0);
void func_801C5F88(EffectMsg *arg0);
void func_801C6028(void);
void func_801C608C(void);
void func_801C6094(void);
static __inline__ void *al_h60C0(s32 n);
void func_801C60C0(Ev *e, s32 x, s32 y, u32 *ot, u32 c);

/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C6028();
        break;
    case 0x180:
        func_801C5F88(arg1);
        break;
    case 1:
        func_801C608C();
        break;
    case 2:
        func_801C6094();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5EB4(S5EB4 *a0) {
    Resource *r;
    a0->x8 += D_1F800010;
    r = func_80041F0C(0x15, 0x7A6E6572);
    if (r != 0) {
        func_801C60C0(func_80041F6C(r), a0->x0, a0->x2, D_8007EE0C, a0->x10);
    }
    a0->x0 += a0->x4 * (u16)D_1F800010;
    a0->x2 += a0->x6 * (u16)D_1F800010;
    if (a0->xC < a0->x8) {
        func_80033F20(a0);
    }
}

void func_801C5F88(EffectMsg *arg0) {
    u8 *temp_v0;

    temp_v0 = func_80033D80(0x14, func_801C5EB4);
    if (temp_v0 != NULL) {
        *(s32 *)(temp_v0 + 8) = 0;
        *(u16 *)temp_v0 = (u16) arg0->u[4];
        *(u16 *)(temp_v0 + 2) = (u16) arg0->u[5];
        *(u16 *)(temp_v0 + 4) = (u16) arg0->u[6];
        *(u16 *)(temp_v0 + 6) = (u16) arg0->u[7];
        *(temp_v0 + 0x10) = (u8) arg0->b[16];
        *(temp_v0 + 0x11) = (u8) arg0->b[18];
        *(temp_v0 + 0x12) = (u8) arg0->b[20];
        *(s32 *)(temp_v0 + 0xC) = (s32) arg0->h[2];
    }
}

void func_801C6028(void) {
    BattleChar *temp_v0;

    func_80029C68(D_801C6398);
    func_8002E5B8();
    func_800B4058(1);
    func_800B417C();
    temp_v0 = func_8003099C(0);
    D_801C63D8 = temp_v0;
    temp_v0->hC = 0x80;
    func_8009B0D8(temp_v0->actor, 0x80, temp_v0->b1A);
}

void func_801C608C(void) {
}

void func_801C6094(void) {
    func_80029C94(D_801C6398);
    func_800B409C();
}

static __inline__ void *al_h60C0(s32 n) {
    u8 *r = D_1F800014;
    D_1F800014 = r + n;
    return r;
}

void func_801C60C0(Ev *e, s32 x, s32 y, u32 *ot, u32 c) {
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
            SetRotMatrix(D_8007ED6C);
            SetTransMatrix(D_8007ED6C);
            func_8004257C((s16)(x >> 12), (s16)(y >> 12), e, i + 1, (s32)ot + 4, 2, 0x808080);
            x += sx;
            y += sy;
        }
        c &= 0xFFFFFF;
        if (c != 0) {
            s32 r, g, b, z;
            F4 *p;
            Dm *q;
            F4 *m0;
            s32 m;

            z = 0x25400;
            m0 = (F4 *)D_1F800014;
            p = m0;
            D_1F800014 = (u8 *)m0 + 24;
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
            func_80011474(p, 1);
            AddPrim(ot, p);
            q = al_h60C0(sizeof(Dm));
            q->len = 1;
            q->w4 = 0xE1000220;
            AddPrim(ot, q);
        }
    }
}
