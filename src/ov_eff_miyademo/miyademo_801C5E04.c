#include "effect.h"

typedef struct {
    u32 w0, w4;
    u32 f0 : 6;
    u32 f6 : 1;
    u32 f7 : 1;
    u32 f8 : 6;
    u32 f14 : 18;
} Hd;
typedef struct Nd {
    struct Nd *next;
    u32 w4;
} Nd;
typedef struct {
    u8 pad0[0x4];
    u8 b4;
} Ob;
typedef struct {
    s32 w0, w4;
    union { struct { u32 k : 6; u32 n : 8; u32 sz : 17; u32 f31 : 1; } a; struct { u32 k : 6; u32 b : 2; u32 pk : 6; u32 r : 18; } b; } u;
    s32 o[1];
} Nh;
typedef struct {
    s32 w0, w4, w8;
} Hd2;

extern s32 D_8006AF34;
extern u8 D_8006B394;
extern s32 D_8006B3FC;
extern u8 D_8006B440;
extern Nh *D_8006B490;
extern s32 D_8007EE1C;
extern u8 *D_8007EE20[2];
extern s32 D_8007EE28;
extern s32 D_8007EE30[2];
extern u8 *D_8007EE38;
extern Hd *D_801C69A4;
extern s32 D_801C69AC;
extern s32 D_801C69B0;
extern s16 D_801C69B4[];
extern u8 D_801C69C8[];
extern Nd *D_801C6A10;
extern Ob *D_801C6A20[];
extern u8 *D_801C6A40;
extern Hd *D_801C6A48;
extern s32 D_801C6A50;
extern s32 D_801C6A54;
extern s32 D_801C6A58;
extern s32 D_801C6A5C;
extern s32 D_801C6A60[2];
extern u8 D_801C6A68;
extern s32 D_801C6A6C;
extern s32 D_801C6A70;
s32 VSync(s32);
void *func_80029B50(s32);
s32 func_8002A040(s32);
void func_8002E430(s32, s32, s32, s32, s32);
void func_80032D40(Ob *);
void func_80033530(void *);
void func_8003CC2C(s32);
void func_8003D370(Nh *, s32);
s32 func_8003D9E0();
void func_80040928(Nh *);
Hd *func_800420FC(s32, u32, s32);
void func_8004A1DC(s32, s32, s32, s32);
void func_8008EBEC(s32);
Hd2 *func_8008ED38(Hd2 *, s32, s32);
void func_8008EEC8(Hd2 *);
s32 func_800A80B8(Hd2 *, s32);

static __inline__ s32 hsz_h62A8(Hd2 *o);
void func_801C62A8(Nh *a);
void func_801C64AC(Resource *a);
void func_801C6554(Hd *arg0);
void func_801C65BC(void);
void func_801C6728(void);
void func_801C6784(void);

s32 func_801C5E04(s32 a, EffectMsg *b) {
    s32 ret;
    s32 n, m;
    Hd2 *o;
    s32 cnt, n2;
    Hd *h, *h1;
    Ob *q;

    switch (a) {
    case 0x100:
        func_8004582C(6);
        func_80045F14(D_801C69B4[D_801C6A70++ % 9] + 0x12, D_801C6A48, 0);
        *(u8 *)&D_801C69AC = 1;
        break;
    case 0x101:
        if (*(u8 *)&D_801C69AC == 0) {
            break;
        }
        *(u8 *)&D_801C69AC = 0;
        func_80044EE0(0);
        func_80041C0C(D_800DDEE8);
        func_8003D504(D_800DDEE8);
        D_801C6A10 = (Nd *)((u8 *)D_800DDEE8 - 8);
        D_801C6A10 = D_801C6A10->next;
        n = func_8003DC64(D_801C6A48);
        func_8003D504(D_801C6A48);
        func_8003D070(n, D_801C6A48);
        func_80041AEC((Resource *)D_801C6A48);
        func_801C6554(D_801C6A48);
        func_801C62A8((Nh *)D_801C6A48);
        func_80041C0C((Resource *)D_801C6A48);
        m = func_8003DC64(D_801C6A48);
        func_8003D070(m, D_800DDEE8);
        memcpy(D_800DDEE8, D_801C6A48, m);
        func_8003D504(D_801C6A48);
        func_8003D070(n, D_801C6A48);
        func_80041AEC(D_800DDEE8);
        func_80042004(D_800DDEE8);
        func_80041FD4(D_800DDEE8);
        if (D_801C69A4 != 0) {
            func_8008EBEC((s32)func_80041F6C((Resource *)D_801C69A4));
            o = func_8008ED38(func_80041F6C((Resource *)D_801C69A4), 0, 1);
            h1 = func_800420FC(0x13, D_801C69A4->w4, func_800A80B8(o, 0));
            h1->f8 = ((Hd *)D_800DDEE8)->f0;
            func_8008EEC8(o);
            func_8003D504(D_801C69A4);
        }
        func_80042214(D_800DDEE8);
        if (D_801C69B0 < 5) {
            q = (Ob *)func_8004227C(0x16, 0, ((Hd *)D_800DDEE8)->f0);
            if (q != 0) {
                func_8004A1DC((s32)func_80041F6C((Resource *)q), 0x100, 0x80, 0x7F);
            }
            q = 0;
            cnt = 0;
            while ((q = (Ob *)func_800422E8((Resource *)q, 0xC, 0, ((Hd *)D_800DDEE8)->f0)) != 0) {
                if (q->b4 == 0x69) {
                    D_801C6A20[cnt] = q;
                    cnt++;
                }
            }
            if (cnt != 0) {
                func_80032D40(D_801C6A20[rand() % cnt]);
            }
        }
        if (D_801C69B0++ < 5) {
            func_8002A228(0x6179696D);
        }
        h = (Hd *)((((D_801C6A10->w4 & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n2 = func_8003DC64(h);
        if ((u32)n2 >= 0x11) {
            h = (Hd *)func_8003D070(n2, h);
            func_8003F884(h, 0xC);
            func_80041F94((Resource *)h);
            h->w4 = 0x6C6C6966;
            h->f0 = 7;
            h->f7 = 1;
            func_80041EB4((Resource *)h, 0);
            h->f8 = ((Hd *)D_800DDEE8)->f0;
        }
        break;
    case 0:
        func_801C65BC();
        break;
    case 1:
        func_801C6728();
        break;
    case 2:
        func_801C6784();
        ret = func_8002CEB4(2, b);
        break;
    default:
        ret = func_8002CEB4(a, b);
        break;
    }
    return ret;
}

static __inline__ s32 hsz_h62A8(Hd2 *o) { if (o->w4 & 8) { return ((Hd2 *)((s32)o + o->w8))->w8 + o->w8 + 8; } return o->w8 + 8; }

void func_801C62A8(Nh *a) {
    Nh *l = 0;
    Nh *r = 0;
    Nh *p, *q, *t;
    Hd2 *o;
    u8 k2;
    s32 i, n, sz, len;
    Nh *e;
    Hd2 *o2;
    s32 *op;

    DrawSync(0);
    n = a->u.a.n;
    op = &a->o[n - 1];
    for (i = n; i != 0; i--) {
        p = (Nh *)(*op-- + (s32)a);
        if (p->u.a.k == 0x12) {
            r = (Nh *)(D_801C69A4 = func_8003D8F4(p->u.a.sz * 4 + 0xC, 1, 1));
            memcpy(r, p, p->u.a.sz * 4 + 0xC);
        }
        if (p->u.a.k == 4 || p->u.a.k == 0x12 || p->u.a.k == 5) {
            func_80040928(p);
            l = p;
            if (D_8006B3F4 != 0 && (k2 = l->u.a.k) == 4) {
                o = func_80041F6C((Resource *)l);
                len = hsz_h62A8(o) + 0xC;
                q = func_80029B50(len);
                memcpy(q, p, len);
                func_80041EB4((Resource *)q, (Resource *)a);
            }
        } else {
            n = i;
            break;
        }
    }
    a->u.a.n = n;
    if (l != 0) {
        func_8003D370(a, (s32)l - (s32)a);
    }
}

void func_801C64AC(Resource *a) {
    switch (a->flags & 0x3F) {
    case 4:
        func_80033530(func_80041F6C(a));
        break;
    case 5:
        func_8004AC00(func_80041F6C(a), 1);
        break;
    case 8:
        func_8003332C(func_80041F6C(a), 0, 0, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 0x24:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6978);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6984);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6988);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6994);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6998);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69A4);

s32 D_801C69AC RODATA = 0;

s32 D_801C69B0 RODATA = 0;

s16 D_801C69B4[10] RODATA = {0xD, 0xE, 0xF, 0x16, 0x17, 0x1F, 0x27, 0x3F, 0x40, 0};

void func_801C6554(Hd *arg0) {
    u8 *var_s0;

    var_s0 = (u8 *)D_8006B490;
    if (var_s0 != NULL) {
        do {
            if ((((u32) *(u32 *)(var_s0 + 8) >> 8) & 0x3F) == (*(s32 *)((u8 *)arg0 + 8) & 0x3F)) {
                func_801C64AC((Resource *)var_s0);
            }
            var_s0 = *(u8 **)var_s0;
        } while (var_s0 != NULL);
    }
}

void func_801C65BC(void) {
    s32 n, f, q;
    u8 b;
    s32 unused[2];

    func_80029C68(D_801C69C8);
    func_8002E5B8();
    func_8002B41C();
    D_8006B43E = 0;
    D_801C6A70 = rand();
    D_8006B394 = 1;
    n = func_8003D9E0() & ~7;
    D_801C6A40 = func_8003D8F4(n, 1, 1);
    DrawSync(0);
    VSync(0);
    n >>= 1;
    b = *(volatile u8 *)&D_8006B440;
    *(volatile u8 *)&D_8006B440 = 0;
    f = *(volatile s32 *)&D_8007EE1C;
    q = D_8007EE28;
    *(volatile s32 *)&D_8007EE1C = n;
    D_801C6A50 = (s32)D_1F800014;
    D_801C6A54 = (s32)D_1F80000C;
    ((s32 *)&D_801C6A48)[0] = (s32)D_8007EE20[0];
    ((s32 *)&D_801C6A48)[1] = (s32)D_8007EE20[1];
    D_801C6A60[0] = D_8007EE30[0];
    D_801C6A60[1] = D_8007EE30[1];
    D_801C6A58 = (s32)D_8007EE38;
    D_801C6A5C = f;
    D_801C6A68 = b;
    D_801C6A6C = q;
    D_8007EE20[0] = D_801C6A40;
    D_8007EE20[1] = D_801C6A40 + n;
    D_1F800014 = D_801C6A40;
    D_8007EE38 = D_801C6A40;
    D_1F80000C = D_801C6A40 + n - D_8006B3FC - 0x800;
    func_8003CC2C(q);
}

void func_801C6728(void) {
    if (!(func_8002A040(0) & 0xFF) && (D_8006AF34 == 1) && (D_8007EE28 != D_801C6A6C)) {
        func_8002B434();
    }
}

void func_801C6784(void) {
    BattleChar *ac;
    Actor *k;
    s32 i;

    func_80029C94(D_801C69C8);
    DrawSync(0);
    VSync(2);
    func_8003D504(D_801C6A40);
    D_1F800014 = (u8 *)D_801C6A50;
    D_1F80000C = (u8 *)D_801C6A54;
    D_8007EE20[0] = ((u8 * *)&D_801C6A48)[0];
    D_8007EE20[1] = ((u8 * *)&D_801C6A48)[1];
    D_8007EE30[0] = D_801C6A60[0];
    D_8007EE30[1] = D_801C6A60[1];
    D_8007EE38 = (u8 *)D_801C6A58;
    D_8007EE1C = D_801C6A5C;
    D_8006B440 = D_801C6A68;
    func_8003CC2C(D_8007EE28);
    DrawSync(0);
    VSync(2);
    D_8006B394 = 0;
    i = 0;
    while ((ac = func_80030934(i++)) != 0) {
        k = ac->actor;
        if (!((ac->w14 >> 8) & 1)) {
            actorClearFlags(k, ACTOR_HIDDEN);
        }
    }
    func_8002E430(0, 0, 0, 2, 0x3C);
    D_8006B43E = 1;
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69C8);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A10);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A20);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A40);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A48);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A50);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A54);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A58);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A5C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A60);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A68);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A6C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A70);
