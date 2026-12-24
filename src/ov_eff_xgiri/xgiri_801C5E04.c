#include "effect.h"

typedef struct {
    u8 pad0[0x84];
    VECTOR v;
} S5EFC;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} FT4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4;
typedef struct {
    u8 t[3];
    u8 len;
    u32 code[2];
} Stp;

extern u8 D_801C6334[];

void func_801C5EFC(Particle *a0);
void func_801C5FB0(void);
void func_801C6040(void);
void func_801C6048(s32 arg0, EffectMsg *arg1);
void func_801C6084(s16 *a0);
void func_801C62F0(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case 0x101:
        func_801C6048(mode, a);
        break;
    case 0x100:
        e = func_80041F0C(0xA, 0x306E6573);
        if (e != 0) {
            func_8003B2B0(func_80041F6C(e));
            func_8003B2B0(func_80041F6C(e));
        }
        break;
    case 0:
        func_801C5FB0();
        break;
    case 1:
        func_801C6040();
        break;
    case 2:
        func_801C62F0();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5EFC(Particle *a0) {
    VECTOR v, w;
    S5EFC *q;
    s32 d;
    if (func_8003099C(a0->h7A) != 0) {
        v.vx = (q->v.vx >> 12) - (a0->x >> 16);
        v.vy = (q->v.vy >> 12) - (a0->y >> 16);
        v.vz = (q->v.vz >> 12) - (a0->z >> 16);
        Square0(&v, &w);
        d = SquareRoot0(w.vx + w.vz);
        a0->h5E = -func_80027684(v.vz, v.vx);
        a0->h54 = d;
    }
    func_80043B30(a0);
}

void func_801C5FB0(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C6334);
    func_8002E5B8();
    func_800B4058(1);
    func_800B417C();
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = func_8003099C(i)) != 0) {
            c->hC = 0x80;
            func_8009B0D8(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void func_801C6040(void) {
}

void func_801C6048(s32 arg0, EffectMsg *arg1)
{
  *(u16 *)func_8003C630(4, func_801C6084) = arg1->u[2];
}

void func_801C6084(s16 *a0) {
    DISPENV env;
    RECT rc;
    FT4 *p;
    F4 *f;
    DR_MOVE *m;
    u32 *ot;
    s32 i;

    ot = D_8007EE0C;
    GetDispEnv(&env);
    a0[0] -= D_1F800010;
    if (a0[0] < 0) {
        func_80033F20(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4 *)D_1F800014;
        D_1F800014 += sizeof(FT4);
        func_80011574(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 64;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = env.disp.h;
        p->u3 = 64;
        p->v3 = env.disp.h;
        p->x0 = i * 64;
        p->y0 = 0;
        p->x1 = i * 64 + 64;
        p->y1 = 0;
        p->x2 = i * 64;
        p->y2 = env.disp.h;
        p->x3 = i * 64 + 64;
        p->y3 = env.disp.h;
        p->tpage = GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, p);
        f = (F4 *)D_1F800014;
        D_1F800014 += sizeof(F4);
        func_80011554(f);
        f->r0 = 0xFF;
        f->g0 = 0xFF;
        f->b0 = 0xFF;
        f->x0 = i * 64;
        f->y0 = 0;
        f->x1 = i * 64 + 64;
        f->y1 = 0;
        f->x2 = i * 64;
        f->y2 = env.disp.h;
        f->x3 = i * 64 + 64;
        f->y3 = env.disp.h;
        AddPrim(ot, f);
        {
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = (DR_MOVE *)D_1F800014;
        D_1F800014 += 0x18;
        SetDrawMove(m, &rc, 0x1C0, 0x100);
        AddPrim(ot, m);
        {
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
    }
}

void func_801C62F0(void) {
    func_80029C94(D_801C6334);
    func_800B409C();
}
