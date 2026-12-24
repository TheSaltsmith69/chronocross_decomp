#include "effect.h"

typedef struct {
    u16 h0, h2;
    CVECTOR from;
    CVECTOR to;
    BattleChar *wC;
} F2CD70;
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

extern u8 D_801C6508[];

void func_801C5F44(F2CD70 *arg0);
void func_801C6088(void);
void func_801C6208(void);
void func_801C6214(s32 arg0, EffectMsg *arg1);
void func_801C6250(s16 *a0);
void func_801C64BC(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    F2CD70 *t;
    BattleChar *ac;
    Actor *k;

    switch (mode) {
    case 0x101:
        t = func_8003C630(0x10, func_801C5F44);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->to.r = a->b[8];
        t->to.g = a->b[9];
        t->to.b = a->b[10];
        ac = func_8003099C(-1);
        t->wC = ac;
        k = ac->actor;
        t->from.r = k->color.r;
        t->from.g = k->color.g;
        t->from.b = k->color.b;
        func_801C5F44(t);
        break;
    case 0x100:
        func_801C6214(mode, a);
        break;
    case 0:
        func_801C6088();
        break;
    case 1:
        func_801C6208();
        break;
    case 2:
        func_801C64BC();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5F44(F2CD70 *arg0) {
    CVECTOR c;
    Actor *o;
    if (D_1F800010 != 0) {
        o = arg0->wC->actor;
        if ((s16)arg0->h2 != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * (s16)arg0->h0 / (s16)arg0->h2;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * (s16)arg0->h0 / (s16)arg0->h2;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * (s16)arg0->h0 / (s16)arg0->h2;
        }
        arg0->h0 += D_1F800010;
        if ((s16)arg0->h2 < (s16)arg0->h0) {
            c = arg0->to;
            func_80033F20(arg0);
        }
        o->color.r = c.r;
        o->color.g = c.g;
        o->color.b = c.b;
    }
}

void func_801C6088(void) {
    Resource *e;
    Actor *k;
    BattleChar *ac;
    s32 i;

    func_80029C68(D_801C6508);
    func_8002E5B8();
    func_800B4058(1);
    func_800B417C();
    func_80041F0C(0x1A, 0x627573);
    if (!((func_8003099C(0)->w14 >> 13) & 1)) {
        e = func_80041F0C(0x14, 0x30746361);
        if (e != 0) {
            k = func_80041F6C(e);
            func_800961E4(k, 1, 0, 0x1C0, 0x100);
            func_80096238(k, 0x100, 0xE2);
            func_8009B0D8(k, 0, 0);
            D_8006B480 = k;
            func_800A9EE0(k, 0);
        }
    } else {
        e = func_80041F0C(0x14, 0x31746361);
        if (e != 0) {
            k = func_80041F6C(e);
            func_800961E4(k, 1, 0, 0x200, 0x100);
            func_80096238(k, 0x100, 0xE3);
            func_8009B0D8(k, 0, 0);
            D_8006B480 = k;
            func_800A9EE0(k, 0);
        }
    }
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((ac = func_8003099C(i)) != 0) {
            ac->hC = 0x80;
            func_8009B0D8(ac->actor, 0x80, ac->b1A);
            i++;
        }
    }
}

/* Empty except for an unused buffer; the dead test keeps the delay slot filled. */
void func_801C6208(void) {
    u8 unused[0x68];
    s32 a = 1;
    long long c = a;

    if (c) {
    }
}

void func_801C6214(s32 arg0, EffectMsg *arg1)
{
  *(u16 *)func_8003C630(4, func_801C6250) = arg1->u[2];
}

void func_801C6250(s16 *a0) {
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

void func_801C64BC(void) {
    func_80029C94(D_801C6508);
    func_800B409C();
}
