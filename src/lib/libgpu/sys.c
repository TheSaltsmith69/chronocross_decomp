#include "common.h"

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); u8 e[0x5C]; u8 d[0x14]; } Ge_hraph;
typedef struct { s32 (*f[16])(); } Fn_hraph;
extern char D_800565B8_hraph[] asm("D_800565B8");
extern char D_800565D8_hraph[] asm("D_800565D8");
extern s32 func_80043B28_hraph() asm("func_80043B28");
extern void func_80014B3C_hraph(void *, s32, s32) asm("func_80014B3C");
extern s32 ResetCallback_hraph() asm("ResetCallback");
extern s32 func_800228F4_hraph(u32) asm("func_800228F4");
extern s32 func_80014258_hraph(s32) asm("func_80014258");
extern Ge_hraph D_80063DE0_hraph asm("D_80063DE0");
extern s32 D_80063E60_hraph[] asm("D_80063E60");
extern s32 D_80063E6C_hraph[] asm("D_80063E6C");
extern s32 D_80063D98_hraph[] asm("D_80063D98");
extern Fn_hraph *D_80063DD8_hraph asm("D_80063DD8");
extern s32 (*D_80063DDC_hraph)() asm("D_80063DDC");
s32 ResetGraph(s32 mode) {
    switch (mode & 7) {
    case 3:
    case 0:
        func_80043B28_hraph(D_800565B8_hraph, D_80063D98_hraph, &D_80063DE0_hraph);
    case 5:
        func_80014B3C_hraph(&D_80063DE0_hraph, 0, 0x80);
        ResetCallback_hraph();
        func_800228F4_hraph((u32)D_80063DD8_hraph & 0xFFFFFF);
        D_80063DE0_hraph.type = func_80014258_hraph(mode);
        D_80063DE0_hraph.q = 1;
        D_80063DE0_hraph.w = D_80063E60_hraph[D_80063DE0_hraph.type];
        D_80063DE0_hraph.h = D_80063E6C_hraph[D_80063DE0_hraph.type];
        func_80014B3C_hraph(D_80063DE0_hraph.e, -1, 0x5C);
        func_80014B3C_hraph(D_80063DE0_hraph.d, -1, 0x14);
        return D_80063DE0_hraph.type;
    default:
        if (D_80063DE0_hraph.level >= 2) {
            D_80063DDC_hraph(D_800565D8_hraph, mode);
        }
        return D_80063DD8_hraph->f[13](1);
    }
}

extern s32 D_800565EC_hebug asm("D_800565EC");
extern s32 (*D_80063DDC_hebug)(s32 *, u8, u8, u8) asm("D_80063DDC");
extern s32 D_80063DE2_hebug asm("D_80063DE2");
u8 SetGraphDebug(u8 arg0) {
    u8 old;
    s32 *p;
    p = &D_80063DE2_hebug;
    old = *(u8 *)&D_80063DE2_hebug;
    *(u8 *)p = arg0;
    if (arg0 & 0xFF) {
        do { } while (0); /* FAKE: steers register choice */
        D_80063DDC_hebug(&D_800565EC_hebug, *p, *((u8 *)&D_80063DE2_hebug - 2), *((u8 *)&D_80063DE2_hebug + 1));
    }
    return old;
}

typedef struct { u8 b0, b1, b2; } Gp_hueue;
typedef struct { void *p[13]; void (*f34)(s32); } Gf_hueue;
extern Gp_hueue D_80063DE0_hueue asm("D_80063DE0");
extern char D_80056618_hueue[] asm("D_80056618");
extern void (*D_80063DDC_hueue)(char *, s32) asm("D_80063DDC");
extern Gf_hueue *D_80063DD8_hueue asm("D_80063DD8");
extern void DMACallback_hueue(s32, s32) asm("DMACallback");
s32 SetGraphQueue(s32 mode) {
    s32 old = D_80063DE0_hueue.b1;

    if (D_80063DE0_hueue.b2 >= 2) {
        D_80063DDC_hueue(D_80056618_hueue, mode);
    }
    if (mode != D_80063DE0_hueue.b1) {
        D_80063DD8_hueue->f34(1);
        D_80063DE0_hueue.b1 = mode;
        DMACallback_hueue(2, 0);
    }
    return old;
}

extern u8 D_80063DE2;
s32 GetGraphDebug(void) {
    return D_80063DE2;
}

extern s32 (*D_80063DDC)(s32 *, s32);
typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnv_b;
extern GEnv_b D_80063DE0_b asm("D_80063DE0");
extern char D_8005662C_b[] asm("D_8005662C");
extern s32 (*D_80063DDC_b)() asm("D_80063DDC");
s32 (*DrawSyncCallback(s32 (*func)()))() {
    s32 (*old)();
    if (D_80063DE0_b.level >= 2) {
        D_80063DDC_b(D_8005662C_b, func);
    }
    old = D_80063DE0_b.sync;
    D_80063DE0_b.sync = func;
    return old;
}

extern u8 D_80063DE2_b0;
extern u8 D_80063DE2_b0;
extern u8 D_80063DE2_b0;
extern u8 D_80063DE2_b0;

typedef struct { u8 ver, x, lvl, y; } GENV_m;
extern volatile GENV_m D_80063DE0_m asm("D_80063DE2-2");
extern s32 (*D_80063DDC_g)(char *, ...) asm("D_80063DDC");
typedef struct { void *f[16]; } GPUFN_dm;
extern GPUFN_dm *D_80063DD8_dm asm("D_80063DD8");
extern char D_80056648[];
void func_80014B3C(u8 *, s32, s32);
void SetDispMask(s32 mask) {
    if (D_80063DE0_m.lvl >= 2) {
        D_80063DDC_g(D_80056648, mask);
    }
    if (mask == 0) {
        func_80014B3C((u8 *)&D_80063DE0_m + 0x6C, -1, 0x14);
    }
    ((void (*)(u32))D_80063DD8_dm->f[4])(mask ? 0x03000000 : 0x03000001);
}

typedef struct { void *f[16]; } GPUFN_D;
extern GPUFN_D *D_80063DD8_D asm("D_80063DD8");
extern u8 D_80063DE2;
extern s32 (*D_80063DDC_D)(char *, ...) asm("D_80063DDC");
extern char D_8005665C[];
s32 DrawSync(s32 mode) {
    if (D_80063DE2 >= 2) {
        D_80063DDC_D(D_8005665C, mode);
    }
    return ((s32 (*)(s32))D_80063DD8_D->f[15])(mode);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnv_h2018;
typedef struct { s32 (*f[16])(); } GFn_h2018;
typedef struct { s16 x, y, w, h; } Rct4_h2018;
extern GEnv_h2018 D_80063DE0_h2018 asm("D_80063DE0");
extern char D_80056670_h2018[] asm("D_80056670");
extern char D_80056690_h2018[] asm("D_80056690");
extern char D_8005667C_h2018[] asm("D_8005667C");
extern s32 (*D_80063DDC_h2018)() asm("D_80063DDC");
void func_80012018(char *s, Rct4_h2018 *r) {
    switch (D_80063DE0_h2018.level) {
    case 1:
        if (r->w > D_80063DE0_h2018.w || r->w + r->x > D_80063DE0_h2018.w || r->y > D_80063DE0_h2018.h || r->y + r->h > D_80063DE0_h2018.h || r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            D_80063DDC_h2018(D_80056670_h2018, s);
            D_80063DDC_h2018(D_8005667C_h2018, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_80063DDC_h2018(D_80056690_h2018, s);
        D_80063DDC_h2018(D_8005667C_h2018, r->x, r->y, r->w, r->h);
        break;
    }
}

typedef struct { void *f[16]; } GPUFN_C;
extern GPUFN_C *D_80063DD8_C asm("D_80063DD8");
extern char D_80056694[];
void func_80012018_C(char *, void *) asm("func_80012018");
s32 ClearImage(void *rect, u8 r, u8 g, u8 b) {
    func_80012018_C(D_80056694, rect);
    return ((s32 (*)(void *, void *, s32, u32))D_80063DD8_C->f[2])(D_80063DD8_C->f[3], rect, 8,
                                                                    (b << 16) | (g << 8) | r);
}

typedef struct { void *f[16]; } GPUFN_C2;
extern GPUFN_C2 *D_80063DD8_C2 asm("D_80063DD8");
extern char D_800566A0[];
void func_80012018_C2(char *, void *) asm("func_80012018");
s32 ClearImage2(void *rect, u8 r, u8 g, u8 b) {
    func_80012018_C2(D_800566A0, rect);
    return ((s32 (*)(void *, void *, s32, u32))D_80063DD8_C2->f[2])(D_80063DD8_C2->f[3], rect, 8,
                                                                     0x80000000 | (b << 16) | (g << 8) | r);
}

typedef struct { void *f[16]; } GPUFN_L;
extern GPUFN_L *D_80063DD8_L asm("D_80063DD8");
extern char D_800566AC[];
void func_80012018_L(char *, void *) asm("func_80012018");
s32 LoadImage(void *rect, u32 *p) {
    func_80012018_L(D_800566AC, rect);
    return ((s32 (*)(void *, void *, s32, u32 *))D_80063DD8_L->f[2])(D_80063DD8_L->f[8], rect, 8, p);
}

typedef struct { void *f[16]; } GPUFN_S;
extern GPUFN_S *D_80063DD8_S asm("D_80063DD8");
extern char D_800566B8[];
void func_80012018_S(char *, void *) asm("func_80012018");
s32 StoreImage(void *rect, u32 *p) {
    func_80012018_S(D_800566B8, rect);
    return ((s32 (*)(void *, void *, s32, u32 *))D_80063DD8_S->f[2])(D_80063DD8_S->f[7], rect, 8, p);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnv_hmage;
typedef struct { s32 (*f[16])(); } GFn_hmage;
typedef struct { s16 x, y, w, h; } Rct4_hmage;
extern char D_800566C4_hmage[] asm("D_800566C4");
extern void func_80012018_hmage(char *, Rct4_hmage *) asm("func_80012018");
extern s32 D_80063E80_hmage[] asm("D_80063E80");
extern GFn_hmage *D_80063DD8_hmage asm("D_80063DD8");
s32 MoveImage(Rct4_hmage *r, s32 x, s32 y) {
    func_80012018_hmage(D_800566C4_hmage, r);
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    D_80063E80_hmage[0] = *(s32 *)&r->x;
    D_80063E80_hmage[1] = (y << 16) | (x & 0xFFFF);
    D_80063E80_hmage[2] = *(s32 *)&r->w;
    return D_80063DD8_hmage->f[2](D_80063DD8_hmage->f[6], &D_80063E80_hmage[-2], 0x14, 0);
}

typedef struct { unsigned addr : 24; unsigned len : 8; } TAG_c;
typedef struct { void *f[16]; } GPUFN_T;
extern u8 D_80063DE2;
extern s32 (*D_80063DDC_T)(char *, ...) asm("D_80063DDC");
extern char D_800566D0[];
extern u32 D_80063EA0;
extern u8 D_80063E8C[];
u32 *ClearOTag(u32 *ot, s32 n) {
    u32 *t;
    if (D_80063DE2 >= 2) {
        D_80063DDC_T(D_800566D0, ot, n);
    }
    while (--n) {
        ((TAG_c *)ot)->len = 0;
        ((TAG_c *)ot)->addr = (u32)(ot + 1);
        ot++;
    }
    t = &D_80063EA0;
    *t = ((u32)D_80063E8C & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

typedef struct { void *f[16]; } GPUFN_R;
extern GPUFN_R *D_80063DD8_R asm("D_80063DD8");
extern u8 D_80063DE2;
extern s32 (*D_80063DDC_R)(char *, ...) asm("D_80063DDC");
extern char D_800566E8[];
extern u32 D_80063EA0;
extern u8 D_80063E8C[];
u32 *ClearOTagR(u32 *ot, s32 n) {
    u32 *t;
    if (D_80063DE2 >= 2) {
        D_80063DDC_R(D_800566E8, ot, n);
    }
    ((void (*)(u32 *, s32))D_80063DD8_R->f[11])(ot, n);
    t = &D_80063EA0;
    *t = ((u32)D_80063E8C & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

typedef struct { void (*f[16])(); } GPUFN_d;
extern GPUFN_d *D_80063DD8_d asm("D_80063DD8");
void DrawPrim(u8 *p) {
    s32 n = p[3];
    D_80063DD8_d->f[15](0);
    D_80063DD8_d->f[5](p + 4, n);
}

typedef struct { void *f[16]; } GPUFN_O;
extern GPUFN_O *D_80063DD8_O asm("D_80063DD8");
extern u8 D_80063DE2;
extern s32 (*D_80063DDC_O)(char *, ...) asm("D_80063DDC");
extern char D_80056700[];
void DrawOTag(u32 *ot) {
    if (D_80063DE2 >= 2) {
        D_80063DDC_O(D_80056700, ot);
    }
    ((void (*)(void *, u32 *, s32, s32))D_80063DD8_O->f[2])(D_80063DD8_O->f[6], ot, 0, 0);
}

typedef struct { u8 ver, x, lvl, y; } GENV_p;
extern volatile GENV_p D_80063DE0_p asm("D_80063DE2-2");
extern s32 (*D_80063DDC_g)(char *, ...) asm("D_80063DDC");
typedef struct { void *f[16]; } GPUFN_pd;
extern GPUFN_pd *D_80063DD8_pd asm("D_80063DD8");
extern char D_80056714[];
void func_80012FF4_p(void *, void *) asm("func_80012FF4");
void *memcpy(void *, void *, s32);
u8 *PutDrawEnv(u8 *env) {
    GPUFN_pd *g;
    if (D_80063DE0_p.lvl >= 2) {
        D_80063DDC_g(D_80056714, env);
    }
    func_80012FF4_p(env + 0x1C, env);
    g = D_80063DD8_pd;
    *(u32 *)(env + 0x1C) |= 0xFFFFFF;
    ((void (*)(void *, void *, s32, s32))g->f[2])(g->f[6], env + 0x1C, 0x40, 0);
    memcpy((u8 *)&D_80063DE0_p + 0x10, env, 0x5C);
    return env;
}

typedef struct { u8 ver, x, lvl, y; } GENV_o;
extern volatile GENV_o D_80063DE0_o asm("D_80063DE2-2");
extern s32 (*D_80063DDC_g)(char *, ...) asm("D_80063DDC");
typedef struct { void *f[16]; } GPUFN_od;
extern GPUFN_od *D_80063DD8_od asm("D_80063DD8");
extern char D_8005672C[];
void func_80012FF4_o(void *, void *) asm("func_80012FF4");
void *memcpy(void *, void *, s32);
void DrawOTagEnv(u32 *ot, u8 *env) {
    GPUFN_od *g;
    if (D_80063DE0_o.lvl >= 2) {
        D_80063DDC_g(D_8005672C, ot, env);
    }
    func_80012FF4_o(env + 0x1C, env);
    g = D_80063DD8_od;
    *(u32 *)(env + 0x1C) = (*(u32 *)(env + 0x1C) & 0xFF000000) | ((u32)ot & 0xFFFFFF);
    ((void (*)(void *, void *, s32, s32))g->f[2])(g->f[6], env + 0x1C, 0x40, 0);
    memcpy((u8 *)&D_80063DE0_o + 0x10, env, 0x5C);
}

extern u8 D_80063DF0[];
void *memcpy(void *, void *, s32);
void *GetDrawEnv(void *env) {
    memcpy(env, D_80063DF0, 0x5C);
    return env;
}

typedef struct { s16 x, y, w, h; } Rc4_hpEnv;
typedef struct { Rc4_hpEnv disp, screen; u8 isinter, isrgb24, pad0, pad1; } Dsp_hpEnv;
typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); u8 draw[0x5C]; Rc4_hpEnv disp, screen; s32 isinter; } Ge_hpEnv;
typedef struct { s32 w0, w4, w8, wC; s32 (*ctl)(u32); } Gt_hpEnv;
typedef struct { u16 a, b; } Hr_hpEnv;
#define CLP_hpEnv(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
extern volatile Ge_hpEnv D_80063DE0_hpEnv asm("D_80063DE0");
extern u8 D_80063DE3_hpEnv asm("D_80063DE3");
extern Gt_hpEnv *D_80063DD8_hpEnv asm("D_80063DD8");
extern void (*D_80063DDC_hpEnv)() asm("D_80063DDC");
extern Hr_hpEnv D_80063EB4_hpEnv[2][5] asm("D_80063EB4");
extern u8 D_80063EDC_hpEnv[] asm("D_80063EDC");
extern char D_80056748_hpEnv[] asm("D_80056748");
extern s32 func_800285D8_hpEnv(void) asm("func_800285D8");
extern void *memcpy_hpEnv(void *, void *, s32) asm("memcpy");
Dsp_hpEnv *PutDispEnv(Dsp_hpEnv *env) {
    s32 mode = 0x08000000;
    volatile Rc4_hpEnv *p;
    s32 t;
    s32 y0, y1, x0, x1, i, h, w;

    if (D_80063DE0_hpEnv.level > 1) {
        D_80063DDC_hpEnv(D_80056748_hpEnv, env);
    }
    D_80063DD8_hpEnv->ctl(((env->disp.y & 0x3FF) << 10) | ({ s32 t = (env->disp.x & 0x3FF) | 0x05000000; t; }));
    if (D_80063DE0_hpEnv.isinter != *(s32 *)&env->isinter || (p = &D_80063DE0_hpEnv.disp, p->x != env->disp.x || p->y != env->disp.y || p->w != env->disp.w || p->h != env->disp.h)) {
        env->pad0 = func_800285D8_hpEnv();
        if (env->pad0 == 1) {
            mode |= 8;
        }
        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (D_80063DE3_hpEnv) {
            mode |= 0x80;
        }
        if (env->disp.w <= 280) {
        } else if (env->disp.w <= 352) {
            mode |= 1;
        } else if (env->disp.w <= 400) {
            mode |= 0x40;
        } else if (env->disp.w <= 560) {
            mode |= 2;
        } else {
            mode |= 3;
        }
        { s32 q = env->disp.h; t = env->pad0 ? q <= 288 : q <= 256; }
        if (!t) {
            mode |= 0x24;
        }
        D_80063DD8_hpEnv->ctl(mode);
        env->pad0 = 8;
    }
    if ((p = &D_80063DE0_hpEnv.screen, p->x != env->screen.x || p->y != env->screen.y || p->w != env->screen.w || p->h != env->screen.h) || env->pad0 == 8) {
        env->pad0 = func_800285D8_hpEnv();
        h = env->screen.y;
        y0 = env->pad0 ? h + 0x13 : h + 0x10;
        y1 = y0 + (env->screen.h ? env->screen.h : 0xF0);
        i = env->disp.w <= 280 ? 0 : env->disp.w <= 352 ? 1 : env->disp.w <= 400 ? 2 : env->disp.w <= 560 ? 3 : 4;
        x0 = D_80063EB4_hpEnv[env->pad0][i].a + env->screen.x * D_80063EDC_hpEnv[i];
        w = D_80063EB4_hpEnv[env->pad0][i].b - D_80063EB4_hpEnv[env->pad0][i].a;
        x1 = x0 + (env->screen.w == 0 ? w : (w * env->screen.w) >> 8);
        if (env->pad0) {
            x0 = CLP_hpEnv(x0, 0x21C, 0xC94);
            x1 = CLP_hpEnv(x1, x0 + D_80063EDC_hpEnv[i] * 4, 0xCBC);
            y0 = CLP_hpEnv(y0, 0x13, 0x12F);
            y1 = CLP_hpEnv(y1, y0 + 2, 0x131);
        } else {
            x0 = CLP_hpEnv(x0, 0x1F4, 0xCB2);
            x1 = CLP_hpEnv(x1, x0 + D_80063EDC_hpEnv[i] * 4, 0xCDA);
            y0 = CLP_hpEnv(y0, 0x10, 0x101);
            y1 = CLP_hpEnv(y1, y0 + 2, 0x102);
        }
        D_80063DD8_hpEnv->ctl(((x1 & 0xFFF) << 12) | ({ s32 t = (x0 & 0xFFF) | 0x06000000; t; }));
        D_80063DD8_hpEnv->ctl(((y1 & 0x3FF) << 10) | ({ s32 t = (y0 & 0x3FF) | 0x07000000; t; }));
    }
    memcpy_hpEnv((void *)&D_80063DE0_hpEnv.disp, env, sizeof(Dsp_hpEnv));
    return env;
}

extern u8 D_80063E4C[];
void *GetDispEnv(void *env) {
    memcpy(env, D_80063E4C, 0x14);
    return env;
}

typedef struct { u8 pad[0x38]; u32 (*status)(void); } GpuFuncs;
extern GpuFuncs *D_80063DD8;
u32 GetODE(void) {
    return D_80063DD8->status() >> 31;
}

typedef struct { s16 x, y, w, h; } RECT_da;
u32 func_80013284_a(s32, s32) asm("func_80013284");
u32 func_8001331C_a(s32, s32) asm("func_8001331C");
void SetDrawArea(u32 *p, RECT_da *r) {
    ((u8 *)p)[3] = 2;
    p[1] = func_80013284_a(r->x, r->y);
    p[2] = func_8001331C_a((s16)(r->x + r->w - 1), (s16)(r->y + r->h - 1));
}

u32 func_800133B4_s(s32, s32) asm("func_800133B4");
void SetDrawOffset(u8 *p, s16 *ofs) {
    p[3] = 2;
    *(u32 *)(p + 4) = func_800133B4_s(ofs[0], ofs[1]);
    *(u32 *)(p + 8) = 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_hwEnv;
typedef struct { s16 x, y, w, h; } Rc4_hwEnv;
typedef struct { Rc4_hwEnv clip; s16 ofs[2]; Rc4_hwEnv tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_hwEnv;
extern Ge_hwEnv D_80063DE0_hwEnv asm("D_80063DE0");
extern u32 func_80013284_hwEnv(s32, s32) asm("func_80013284");
extern u32 func_8001331C_hwEnv(s32, s32) asm("func_8001331C");
extern u32 func_800133B4_hwEnv(s32, s32) asm("func_800133B4");
extern u32 func_80013264_hwEnv(s32, s32, s32) asm("func_80013264");
extern u32 func_800133D0_hwEnv(Rc4_hwEnv *) asm("func_800133D0");
void SetDrawEnv(u32 *p0, Den_hwEnv *e) {
    Rc4_hwEnv r;
    s32 n;
    u32 *p = p0;
    p[1] = func_80013284_hwEnv(e->clip.x, e->clip.y);
    p[2] = func_8001331C_hwEnv((s16)(e->clip.w + e->clip.x - 1), (s16)(e->clip.y + e->clip.h - 1));
    p[3] = func_800133B4_hwEnv(e->ofs[0], e->ofs[1]);
    p[4] = func_80013264_hwEnv(e->dfe, e->dtd, e->tpage);
    p[5] = func_800133D0_hwEnv(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->isbg) {
        r.x = e->clip.x;
        r.y = e->clip.y;
        r.w = e->clip.w;
        r.h = e->clip.h;
        r.w = r.w < 0 ? 0 : r.w > D_80063DE0_hwEnv.w - 1 ? D_80063DE0_hwEnv.w - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > D_80063DE0_hwEnv.h - 1 ? D_80063DE0_hwEnv.h - 1 : r.h;
        r.x -= e->ofs[0];
        r.y -= e->ofs[1];
        p[n++] = 0x60000000 | (e->b0 << 16) | (e->g0 << 8) | e->r0;
        p[n++] = *(u32 *)&r.x;
        p[n++] = *(u32 *)&r.w;
    }
    ((u8 *)p)[3] = n - 1;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h2FF4;
typedef struct { s16 x, y, w, h; } Rc4_h2FF4;
typedef struct { Rc4_h2FF4 clip; s16 ofs[2]; Rc4_h2FF4 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h2FF4;
extern Ge_h2FF4 D_80063DE0_h2FF4 asm("D_80063DE0");
extern u32 func_80013284_h2FF4(s32, s32) asm("func_80013284");
extern u32 func_8001331C_h2FF4(s32, s32) asm("func_8001331C");
extern u32 func_800133B4_h2FF4(s32, s32) asm("func_800133B4");
extern u32 func_80013264_h2FF4(s32, s32, s32) asm("func_80013264");
extern u32 func_800133D0_h2FF4(Rc4_h2FF4 *) asm("func_800133D0");
void func_80012FF4(u32 *p0, Den_h2FF4 *e) {
    Rc4_h2FF4 r;
    s32 n;
    u32 *p = p0;
    p[1] = func_80013284_h2FF4(e->clip.x, e->clip.y);
    p[2] = func_8001331C_h2FF4((s16)(e->clip.w + e->clip.x - 1), (s16)(e->clip.y + e->clip.h - 1));
    p[3] = func_800133B4_h2FF4(e->ofs[0], e->ofs[1]);
    p[4] = func_80013264_h2FF4(e->dfe, e->dtd, e->tpage);
    p[5] = func_800133D0_h2FF4(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->isbg) {
        r.x = e->clip.x;
        r.y = e->clip.y;
        r.w = e->clip.w;
        r.h = e->clip.h;
        r.w = r.w < 0 ? 0 : r.w > D_80063DE0_h2FF4.w - 1 ? D_80063DE0_h2FF4.w - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > D_80063DE0_h2FF4.h - 1 ? D_80063DE0_h2FF4.h - 1 : r.h;
        if ((r.x & 0x3F) || (r.w & 0x3F)) {
            r.x -= e->ofs[0];
            r.y -= e->ofs[1];
            p[n++] = 0x60000000 | (e->b0 << 16) | (e->g0 << 8) | e->r0;
            p[n++] = *(u32 *)&r.x;
            p[n++] = *(u32 *)&r.w;
        } else {
            p[n++] = 0x02000000 | (e->b0 << 16) | (e->g0 << 8) | e->r0;
            p[n++] = *(u32 *)&r.x;
            p[n++] = *(u32 *)&r.w;
        }
    }
    ((u8 *)p)[3] = n - 1;
}

/* _get_mode */
u32 func_80013264(s32 dfe, s32 dtd, s32 tpage) {
    return (dtd ? 0xe1000200 : 0xe1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnv_h3284;
typedef struct { s32 (*f[16])(); } GFn_h3284;
typedef struct { s16 x, y, w, h; } Rct4_h3284;
extern GEnv_h3284 D_80063DE0_h3284 asm("D_80063DE0");
u32 func_80013284(s16 x, s16 y) {
    x = x < 0 ? 0 : x > D_80063DE0_h3284.w - 1 ? D_80063DE0_h3284.w - 1 : x;
    y = y < 0 ? 0 : y > D_80063DE0_h3284.h - 1 ? D_80063DE0_h3284.h - 1 : y;
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnv_h331C;
typedef struct { s32 (*f[16])(); } GFn_h331C;
typedef struct { s16 x, y, w, h; } Rct4_h331C;
extern GEnv_h331C D_80063DE0_h331C asm("D_80063DE0");
u32 func_8001331C(s16 x, s16 y) {
    x = x < 0 ? 0 : x > D_80063DE0_h331C.w - 1 ? D_80063DE0_h331C.w - 1 : x;
    y = y < 0 ? 0 : y > D_80063DE0_h331C.h - 1 ? D_80063DE0_h331C.h - 1 : y;
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

u32 func_800133B4(u16 x, u16 y) {
    return 0xe5000000 | ((y & 0x7ff) << 11) | (x & 0x7ff);
}

typedef struct { s16 x, y, w, h; } RECT_gt;
u32 func_800133D0(RECT_gt *tw) {
    s32 pat[4];
    if (tw) {
        pat[0] = (tw->x & 0xFF) >> 3;
        pat[2] = ((-tw->w) & 0xFF) >> 3;
        pat[1] = (tw->y & 0xFF) >> 3;
        pat[3] = ((-tw->h) & 0xFF) >> 3;
        return 0xE2000000 | (pat[1] << 15) | (pat[0] << 10) | (pat[3] << 5) | pat[2];
    }
    return 0;
}

extern volatile u32 *D_80063EE8;
u32 func_80013450(void) {
    return *D_80063EE8;
}

extern volatile u32 *D_80063F04_t asm("D_80063F04");
extern volatile u32 *D_80063F00_t asm("D_80063F00");
extern volatile u32 *D_80063EF8_t asm("D_80063EF8");
extern volatile u32 *D_80063EFC_t asm("D_80063EFC");
void func_800144E4(void);
s32 func_80014518(void);
extern volatile u32 *D_80063F04_b asm("D_80063F04");
extern volatile u32 *D_80063F00_b asm("D_80063F00");
extern volatile u32 *D_80063EF8_b asm("D_80063EF8");
extern volatile u32 *D_80063EFC_b asm("D_80063EFC");
extern void func_800144E4_b(void) asm("func_800144E4");
extern s32 func_80014518_b(void) asm("func_80014518");
s32 func_80013468(u32 *a, s32 n0) {
    s32 n = n0;
    *D_80063F04_b |= 0x08000000;
    *D_80063F00_b = 0;
    *D_80063EF8_b = (u32)&a[n - 1];
    *D_80063EFC_b = n;
    *D_80063F00_b = 0x11000002;
    func_800144E4_b();
    while (*D_80063F00_b & 0x01000000) {
        if (func_80014518_b()) {
            return -1;
        }
    }
    return n;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h3548;
typedef struct { s16 x, y, w, h; } Rc4_h3548;
typedef struct { Rc4_h3548 clip; s16 ofs[2]; Rc4_h3548 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3548;
extern Ge_h3548 D_80063DE0_h3548 asm("D_80063DE0");
extern volatile u32 *D_80063EE4_h3548 asm("D_80063EE4");
extern volatile u32 *D_80063EE8_h3548 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h3548 asm("D_80063EEC");
extern volatile u32 *D_80063EF0_h3548 asm("D_80063EF0");
extern volatile u32 *D_80063EF4_h3548 asm("D_80063EF4");
extern s32 func_80014518_h3548() asm("func_80014518");
extern void func_800144E4_h3548() asm("func_800144E4");
extern u32 D_8006CE70_h3548[] asm("D_8006CE70");
extern u32 D_8006CE98_h3548[] asm("D_8006CE98");
extern u32 func_80013CF4_h3548(u32) asm("func_80013CF4");
extern void func_80013CAC_h3548(u32 *) asm("func_80013CAC");
s32 func_80013548(Rc4_h3548 *r, u32 c) {
    r->w = r->w < 0 ? 0 : r->w > D_80063DE0_h3548.w - 1 ? D_80063DE0_h3548.w - 1 : r->w;
    r->h = r->h < 0 ? 0 : r->h > D_80063DE0_h3548.h - 1 ? D_80063DE0_h3548.h - 1 : r->h;
    if ((r->x & 0x3F) || (r->w & 0x3F)) {
        D_8006CE70_h3548[0] = ((u32)D_8006CE98_h3548 & 0xFFFFFF) | 0x08000000;
        D_8006CE70_h3548[1] = 0xE3000000;
        D_8006CE70_h3548[2] = 0xE4FFFFFF;
        D_8006CE70_h3548[3] = 0xE5000000;
        D_8006CE70_h3548[4] = 0xE6000000;
        D_8006CE70_h3548[5] = 0xE1000000 | (*D_80063EE8_h3548 & 0x7FF) | ((c >> 31) << 10);
        D_8006CE70_h3548[6] = 0x60000000 | (c & 0xFFFFFF);
        D_8006CE70_h3548[7] = *(u32 *)&r->x;
        D_8006CE70_h3548[8] = *(u32 *)&r->w;
        D_8006CE98_h3548[0] = 0x03FFFFFF;
        D_8006CE98_h3548[1] = 0xE3000000 | func_80013CF4_h3548(3);
        D_8006CE98_h3548[2] = 0xE4000000 | func_80013CF4_h3548(4);
        D_8006CE98_h3548[3] = 0xE5000000 | func_80013CF4_h3548(5);
    } else {
        D_8006CE70_h3548[0] = 0x05FFFFFF;
        D_8006CE70_h3548[1] = 0xE6000000;
        D_8006CE70_h3548[2] = 0xE1000000 | (*D_80063EE8_h3548 & 0x7FF) | ((c >> 31) << 10);
        D_8006CE70_h3548[3] = 0x02000000 | (c & 0xFFFFFF);
        D_8006CE70_h3548[4] = *(u32 *)&r->x;
        D_8006CE70_h3548[5] = *(u32 *)&r->w;
    }
    func_80013CAC_h3548(D_8006CE70_h3548);
    return 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h3778;
typedef struct { s16 x, y, w, h; } Rc4_h3778;
typedef struct { Rc4_h3778 clip; s16 ofs[2]; Rc4_h3778 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3778;
extern Ge_h3778 D_80063DE0_h3778 asm("D_80063DE0");
extern volatile u32 *D_80063EE4_h3778 asm("D_80063EE4");
extern volatile u32 *D_80063EE8_h3778 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h3778 asm("D_80063EEC");
extern volatile u32 *D_80063EF0_h3778 asm("D_80063EF0");
extern volatile u32 *D_80063EF4_h3778 asm("D_80063EF4");
extern s32 func_80014518_h3778() asm("func_80014518");
extern void func_800144E4_h3778() asm("func_800144E4");
s32 func_80013778(Rc4_h3778 *r, u32 *p) {
    s32 n, dma, m;
    s32 f = 0;
    func_800144E4_h3778();
    r->w = r->w < 0 ? 0 : r->w > D_80063DE0_h3778.w ? D_80063DE0_h3778.w : r->w;
    r->h = r->h < 0 ? 0 : r->h > D_80063DE0_h3778.h ? D_80063DE0_h3778.h : r->h;
    m = (r->w * r->h + 1) / 2;
    if (m <= 0) {
        return -1;
    }
    n = m >> 4;
    {
        s32 t = n;
        n = m - t * 16;
        dma = t;
    }
    while (!(*D_80063EE8_h3778 & 0x04000000)) {
        if (func_80014518_h3778()) {
            return -1;
        }
    }
    *D_80063EE8_h3778 = 0x04000000;
    *D_80063EE4_h3778 = 0x01000000;
    *D_80063EE4_h3778 = f ? 0xB0000000 : 0xA0000000;
    *D_80063EE4_h3778 = *(u32 *)&r->x;
    *D_80063EE4_h3778 = *(u32 *)&r->w;
    for (n--; n != -1; n--) {
        *D_80063EE4_h3778 = *p++;
    }
    if (dma) {
        *D_80063EE8_h3778 = 0x04000002;
        *D_80063EEC_h3778 = (u32)p;
        *D_80063EF0_h3778 = (dma << 16) | 0x10;
        *D_80063EF4_h3778 = 0x01000201;
    }
    return 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h39B4;
typedef struct { s16 x, y, w, h; } Rc4_h39B4;
typedef struct { Rc4_h39B4 clip; s16 ofs[2]; Rc4_h39B4 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h39B4;
extern Ge_h39B4 D_80063DE0_h39B4 asm("D_80063DE0");
extern volatile u32 *D_80063EE4_h39B4 asm("D_80063EE4");
extern volatile u32 *D_80063EE8_h39B4 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h39B4 asm("D_80063EEC");
extern volatile u32 *D_80063EF0_h39B4 asm("D_80063EF0");
extern volatile u32 *D_80063EF4_h39B4 asm("D_80063EF4");
extern s32 func_80014518_h39B4() asm("func_80014518");
extern void func_800144E4_h39B4() asm("func_800144E4");
s32 func_800139B4(Rc4_h39B4 *r, u32 *p) {
    s32 n, dma, m;

    func_800144E4_h39B4();
    r->w = r->w < 0 ? 0 : r->w > D_80063DE0_h39B4.w ? D_80063DE0_h39B4.w : r->w;
    r->h = r->h < 0 ? 0 : r->h > D_80063DE0_h39B4.h ? D_80063DE0_h39B4.h : r->h;
    m = (r->w * r->h + 1) / 2;
    if (m <= 0) {
        return -1;
    }
    n = m >> 4;
    {
        s32 t = n;
        n = m - t * 16;
        dma = t;
    }
    while (!(*D_80063EE8_h39B4 & 0x04000000)) {
        if (func_80014518_h39B4()) {
            return -1;
        }
    }
    *D_80063EE8_h39B4 = 0x04000000;
    *D_80063EE4_h39B4 = 0x01000000;
    *D_80063EE4_h39B4 = 0xC0000000;
    *D_80063EE4_h39B4 = *(u32 *)&r->x;
    *D_80063EE4_h39B4 = *(u32 *)&r->w;
    while (!(*D_80063EE8_h39B4 & 0x08000000)) {
        if (func_80014518_h39B4()) {
            return -1;
        }
    }
    for (n--; n != -1; n--) {
        *p++ = *D_80063EE4_h39B4;
    }
    if (dma) {
        *D_80063EE8_h39B4 = 0x04000003;
        *D_80063EEC_h39B4 = (u32)p;
        *D_80063EF0_h39B4 = (dma << 16) | 0x10;
        *D_80063EF4_h39B4 = 0x01000200;
    }
    return 0;
}

extern u8 D_8006CEB8[];
void func_80013C34(u32 x) {
    *D_80063EE8 = x;
    D_8006CEB8[x >> 24] = x;
}

u8 func_80013C58(s32 arg0) {
    return D_8006CEB8[arg0];
}

extern s32 *D_80063EE4_w asm("D_80063EE4");
s32 func_80013C6C(s32 *src, s32 n) {
    s32 v;
    s32 i;
    s32 *p;

    p = src;
    i = n - 1;
    *D_80063EE8 = 0x04000000;
    if (n != 0) {
        do {
            v = *p;
            p += 1;
            i -= 1;
            *D_80063EE4_w = v;
        } while (i != -1);
    }
    return 0;
}

extern volatile u32 *D_80063EE8_r asm("D_80063EE8");
extern volatile u32 *D_80063EEC_r asm("D_80063EEC");
extern volatile u32 *D_80063EF0_r asm("D_80063EF0");
extern volatile u32 *D_80063EF4_r asm("D_80063EF4");
void func_80013CAC(u32 x) {
    *D_80063EE8_r = 0x04000002;
    *D_80063EEC_r = x;
    *D_80063EF0_r = 0;
    *D_80063EF4_r = 0x01000401;
}

extern volatile u32 *D_80063EE8_f asm("D_80063EE8");
extern volatile u32 *D_80063EE4;
u32 func_80013CF4(u32 x) {
    *D_80063EE8_f = x | 0x10000000;
    return *D_80063EE4 & 0xFFFFFF;
}

void func_80013D48(s32, s32, s32, s32);
void func_80013D24(s32 a, s32 b, s32 c) {
    func_80013D48(a, b, 0, c);
}

typedef struct { u8 type, q, level, rev; s16 w, h; volatile s32 res; s32 (*sync)(); } Ge_h3D48;
typedef struct { s16 x, y, w, h; } Rc4_h3D48;
typedef struct { Rc4_h3D48 clip; s16 ofs[2]; Rc4_h3D48 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3D48;
typedef struct { s32 (*func)(); u32 arg1, arg2, data[21]; } Qi_h3D48;
extern Ge_h3D48 D_80063DE0_h3D48 asm("D_80063DE0");
extern volatile u32 *D_80063EE4_h3D48 asm("D_80063EE4");
extern volatile u32 *D_80063EE8_h3D48 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h3D48 asm("D_80063EEC");
extern volatile u32 *D_80063EF0_h3D48 asm("D_80063EF0");
extern volatile u32 *D_80063EF4_h3D48 asm("D_80063EF4");
extern s32 func_80014518_h3D48() asm("func_80014518");
extern void func_800144E4_h3D48() asm("func_800144E4");
extern volatile s32 D_80063F08_h3D48 asm("D_80063F08");
extern volatile s32 D_80063F0C_h3D48 asm("D_80063F0C");
extern s32 D_80063F10_h3D48 asm("D_80063F10");
extern s32 D_80063F14_h3D48 asm("D_80063F14");
extern s32 SetIntrMask_h3D48(s32) asm("SetIntrMask");
extern void DMACallback_h3D48(s32, void *) asm("DMACallback");
extern volatile Qi_h3D48 D_8006CFC0_h3D48[] asm("D_8006CFC0");
extern s32 func_80013FF8_h3D48() asm("func_80013FF8");
extern s32 func_80013D48_h3D48(s32 (*f)(), u32 *p, s32 n, u32 arg) asm("func_80013D48");
s32 func_80013D48_h3D48(s32 (*f)(), u32 *p, s32 n, u32 arg) {
    s32 i;
    func_800144E4_h3D48();
    while (((D_80063F08_h3D48 + 1) & 0x3F) == D_80063F0C_h3D48) {
        if (func_80014518_h3D48()) {
            return -1;
        }
        func_80013FF8_h3D48();
    }
    D_80063F10_h3D48 = SetIntrMask_h3D48(0);
    D_80063DE0_h3D48.res = 1;
    if (D_80063DE0_h3D48.q == 0 || (D_80063F08_h3D48 == D_80063F0C_h3D48 && !(*D_80063EF4_h3D48 & 0x01000000) && D_80063DE0_h3D48.sync == 0)) {
        while (!(*D_80063EE8_h3D48 & 0x04000000)) {
        }
        f(p, arg);
        SetIntrMask_h3D48(D_80063F10_h3D48);
        return 0;
    }
    DMACallback_h3D48(2, func_80013FF8_h3D48);
    if (n) {
        for (i = 0; i < n / 4; i++) {
            D_8006CFC0_h3D48[D_80063F08_h3D48].data[i] = p[i];
        }
        D_8006CFC0_h3D48[D_80063F08_h3D48].arg1 = (u32)D_8006CFC0_h3D48[D_80063F08_h3D48].data;
    } else {
        D_8006CFC0_h3D48[D_80063F08_h3D48].arg1 = (u32)p;
    }
    D_8006CFC0_h3D48[D_80063F08_h3D48].arg2 = arg;
    D_8006CFC0_h3D48[D_80063F08_h3D48].func = f;
    D_80063F08_h3D48 = (D_80063F08_h3D48 + 1) & 0x3F;
    SetIntrMask_h3D48(D_80063F10_h3D48);
    func_80013FF8_h3D48();
    return (D_80063F08_h3D48 - D_80063F0C_h3D48) & 0x3F;
}

typedef struct { u8 type, q, level, rev; s16 w, h; volatile s32 res; s32 (*sync)(); } Ge_h3FF8;
typedef struct { s16 x, y, w, h; } Rc4_h3FF8;
typedef struct { Rc4_h3FF8 clip; s16 ofs[2]; Rc4_h3FF8 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3FF8;
typedef struct { s32 (*func)(); u32 arg1, arg2, data[21]; } Qi_h3FF8;
extern Ge_h3FF8 D_80063DE0_h3FF8 asm("D_80063DE0");
extern volatile u32 *D_80063EE4_h3FF8 asm("D_80063EE4");
extern volatile u32 *D_80063EE8_h3FF8 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h3FF8 asm("D_80063EEC");
extern volatile u32 *D_80063EF0_h3FF8 asm("D_80063EF0");
extern volatile u32 *D_80063EF4_h3FF8 asm("D_80063EF4");
extern s32 func_80014518_h3FF8() asm("func_80014518");
extern void func_800144E4_h3FF8() asm("func_800144E4");
extern volatile s32 D_80063F08_h3FF8 asm("D_80063F08");
extern volatile s32 D_80063F0C_h3FF8 asm("D_80063F0C");
extern s32 D_80063F10_h3FF8 asm("D_80063F10");
extern s32 D_80063F14_h3FF8 asm("D_80063F14");
extern s32 SetIntrMask_h3FF8(s32) asm("SetIntrMask");
extern void DMACallback_h3FF8(s32, void *) asm("DMACallback");
extern volatile Qi_h3FF8 D_8006CFC0_h3FF8[] asm("D_8006CFC0");
extern s32 func_80013FF8_h3FF8(void) asm("func_80013FF8");
s32 func_80013FF8_h3FF8(void) {
    if (*D_80063EF4_h3FF8 & 0x01000000) {
        return 1;
    }
    D_80063F14_h3FF8 = SetIntrMask_h3FF8(0);
    while (D_80063F08_h3FF8 != D_80063F0C_h3FF8 && !(*D_80063EF4_h3FF8 & 0x01000000)) {
        if (((D_80063F0C_h3FF8 + 1) & 0x3F) == D_80063F08_h3FF8 && D_80063DE0_h3FF8.sync == 0) {
            DMACallback_h3FF8(2, 0);
        }
        while (!(*D_80063EE8_h3FF8 & 0x04000000)) {
        }
        D_8006CFC0_h3FF8[D_80063F0C_h3FF8].func(D_8006CFC0_h3FF8[D_80063F0C_h3FF8].arg1, D_8006CFC0_h3FF8[D_80063F0C_h3FF8].arg2);
        D_80063F0C_h3FF8 = (D_80063F0C_h3FF8 + 1) & 0x3F;
    }
    SetIntrMask_h3FF8(D_80063F14_h3FF8);
    if (D_80063F08_h3FF8 == D_80063F0C_h3FF8 && !(*D_80063EF4_h3FF8 & 0x01000000) && D_80063DE0_h3FF8.res && D_80063DE0_h3FF8.sync) {
        D_80063DE0_h3FF8.res = 0;
        D_80063DE0_h3FF8.sync();
    }
    return (D_80063F08_h3FF8 - D_80063F0C_h3FF8) & 0x3F;
}

extern volatile u32 *D_80063EE8_h4258 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h4258 asm("D_80063EEC");
extern volatile u32 *D_80063EF4_h4258 asm("D_80063EF4");
extern volatile u32 *D_80063F04_h4258 asm("D_80063F04");
extern volatile s32 D_80063F08_h4258 asm("D_80063F08");
extern volatile s32 D_80063F0C_h4258 asm("D_80063F0C");
extern s32 D_80063F18_h4258 asm("D_80063F18");
extern s32 D_80063F1C_h4258 asm("D_80063F1C");
extern s32 D_80063F20_h4258 asm("D_80063F20");
extern s32 SetIntrMask_h4258(s32) asm("SetIntrMask");
extern s32 VSync_h4258(s32) asm("VSync");
extern void func_80014B3C_h4258(void *, s32, s32) asm("func_80014B3C");
extern s32 func_8001465C_h4258(s32) asm("func_8001465C");
extern s32 func_80013FF8_h4258() asm("func_80013FF8");
extern void func_800144E4_h4258() asm("func_800144E4");
extern s32 func_80014518_h4258() asm("func_80014518");
extern s32 D_8006CEB8_h4258[] asm("D_8006CEB8");
extern s32 D_8006CFC0_h4258[] asm("D_8006CFC0");
extern char D_80056760_h4258[] asm("D_80056760");
extern s32 func_80043B28_h4258() asm("func_80043B28");
s32 func_80014258(s32 mode) {
    D_80063F18_h4258 = SetIntrMask_h4258(0);
    D_80063F08_h4258 = D_80063F0C_h4258 = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_80063EF4_h4258 = 0x401;
        *D_80063F04_h4258 |= 0x800;
        *D_80063EE8_h4258 = 0;
        func_80014B3C_h4258(D_8006CEB8_h4258, 0, 0x100);
        func_80014B3C_h4258(D_8006CFC0_h4258, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_80063EF4_h4258 = 0x401;
        *D_80063F04_h4258 |= 0x800;
        *D_80063EE8_h4258 = 0x02000000;
        *D_80063EE8_h4258 = 0x01000000;
        break;
    }
    SetIntrMask_h4258(D_80063F18_h4258);
    if (mode & 7) {
        return 0;
    }
    return func_8001465C_h4258(mode);
}

extern volatile u32 *D_80063EE8_h43A8 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h43A8 asm("D_80063EEC");
extern volatile u32 *D_80063EF4_h43A8 asm("D_80063EF4");
extern volatile u32 *D_80063F04_h43A8 asm("D_80063F04");
extern volatile s32 D_80063F08_h43A8 asm("D_80063F08");
extern volatile s32 D_80063F0C_h43A8 asm("D_80063F0C");
extern s32 D_80063F18_h43A8 asm("D_80063F18");
extern s32 D_80063F1C_h43A8 asm("D_80063F1C");
extern s32 D_80063F20_h43A8 asm("D_80063F20");
extern s32 SetIntrMask_h43A8(s32) asm("SetIntrMask");
extern s32 VSync_h43A8(s32) asm("VSync");
extern void func_80014B3C_h43A8(void *, s32, s32) asm("func_80014B3C");
extern s32 func_8001465C_h43A8(s32) asm("func_8001465C");
extern s32 func_80013FF8_h43A8() asm("func_80013FF8");
extern void func_800144E4_h43A8() asm("func_800144E4");
extern s32 func_80014518_h43A8() asm("func_80014518");
extern s32 D_8006CEB8_h43A8[] asm("D_8006CEB8");
extern s32 D_8006CFC0_h43A8[] asm("D_8006CFC0");
extern char D_80056760_h43A8[] asm("D_80056760");
extern s32 func_80043B28_h43A8() asm("func_80043B28");
s32 func_800143A8(s32 mode) {
    s32 n;
    if (mode == 0) {
        func_800144E4_h43A8();
        while (D_80063F08_h43A8 != D_80063F0C_h43A8) {
            func_80013FF8_h43A8();
            if (func_80014518_h43A8()) {
                return -1;
            }
        }
        while ((*D_80063EF4_h43A8 & 0x01000000) || !(*D_80063EE8_h43A8 & 0x04000000)) {
            if (func_80014518_h43A8()) {
                return -1;
            }
        }
        return 0;
    }
    n = (D_80063F08_h43A8 - D_80063F0C_h43A8) & 0x3F;
    if (n) {
        func_80013FF8_h43A8();
    }
    if ((*D_80063EF4_h43A8 & 0x01000000) || !(*D_80063EE8_h43A8 & 0x04000000)) {
        return n ? n : 1;
    }
    return n;
}

s32 VSync(s32);
extern s32 D_80063F1C;
extern s32 D_80063F20;
void func_800144E4(void) {
    D_80063F1C = VSync(-1) + 0xF0;
    D_80063F20 = 0;
}

extern volatile u32 *D_80063EE8_h4518 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_h4518 asm("D_80063EEC");
extern volatile u32 *D_80063EF4_h4518 asm("D_80063EF4");
extern volatile u32 *D_80063F04_h4518 asm("D_80063F04");
extern volatile s32 D_80063F08_h4518 asm("D_80063F08");
extern volatile s32 D_80063F0C_h4518 asm("D_80063F0C");
extern s32 D_80063F18_h4518 asm("D_80063F18");
extern s32 D_80063F1C_h4518 asm("D_80063F1C");
extern s32 D_80063F20_h4518 asm("D_80063F20");
extern s32 SetIntrMask_h4518(s32) asm("SetIntrMask");
extern s32 VSync_h4518(s32) asm("VSync");
extern void func_80014B3C_h4518(void *, s32, s32) asm("func_80014B3C");
extern s32 func_8001465C_h4518(s32) asm("func_8001465C");
extern s32 func_80013FF8_h4518() asm("func_80013FF8");
extern void func_800144E4_h4518() asm("func_800144E4");
extern s32 func_80014518_h4518() asm("func_80014518");
extern s32 D_8006CEB8_h4518[] asm("D_8006CEB8");
extern s32 D_8006CFC0_h4518[] asm("D_8006CFC0");
extern char D_80056760_h4518[] asm("D_80056760");
extern s32 func_80043B28_h4518() asm("func_80043B28");
s32 func_80014518(void) {
    if (VSync_h4518(-1) > D_80063F1C_h4518 || D_80063F20_h4518++ > 0xF0000) {
        *D_80063EE8_h4518;
        func_80043B28_h4518(D_80056760_h4518, (D_80063F08_h4518 - D_80063F0C_h4518) & 0x3F, *D_80063EE8_h4518, *D_80063EF4_h4518, *D_80063EEC_h4518);
        D_80063F18_h4518 = SetIntrMask_h4518(0);
        D_80063F08_h4518 = D_80063F0C_h4518 = 0;
        *D_80063EF4_h4518 = 0x401;
        *D_80063F04_h4518 |= 0x800;
        *D_80063EE8_h4518 = 0x02000000;
        *D_80063EE8_h4518 = 0x01000000;
        SetIntrMask_h4518(D_80063F18_h4518);
        return -1;
    }
    return 0;
}

extern volatile u32 *D_80063EE8_q asm("D_80063EE8");
extern volatile u32 *D_80063EE4_q asm("D_80063EE4");
s32 func_8001465C(s32 mode) {
    *D_80063EE8_q = 0x10000007;
    if ((*D_80063EE4_q & 0xFFFFFF) != 2) {
        *D_80063EE4_q = (*D_80063EE8_q & 0x3FFF) | 0xE1001000;
        *D_80063EE4_q;
        return 0;
    }
    if (!(mode & 8)) {
        return 1;
    }
    *D_80063EE8_q = 0x09000001;
    return 2;
}

typedef struct { void *f[16]; } GPUFN_L2;
extern GPUFN_L2 *D_80063DD8_L2 asm("D_80063DD8");
extern char D_80056794[];
extern volatile u32 *D_80063EF4_l asm("D_80063EF4");
extern volatile u32 *D_80063EE8_l asm("D_80063EE8");
extern s32 D_80063F1C_l asm("D_80063F1C");
extern s32 D_80063F20_l asm("D_80063F20");
void func_80012018_L2(char *, void *) asm("func_80012018");
s32 VSync_l(s32) asm("VSync");
s32 func_80014518(void);
void DMACallback_l(s32, void *) asm("DMACallback");
void _GPU_ResetCallback(void);
s32 LoadImage2(void *r, u32 *p) {
    func_80012018_L2(D_80056794, r);
    D_80063F1C_l = VSync_l(-1) + 0xF0;
    D_80063F20_l = 0;
    while ((*D_80063EF4_l & 0x01000000) || !(*D_80063EE8_l & 0x04000000)) {
        if (func_80014518()) {
            return -1;
        }
    }
    DMACallback_l(2, _GPU_ResetCallback);
    ((void (*)(void *, u32 *))D_80063DD8_L2->f[8])(r, p);
    return 0;
}

typedef struct { void *f[16]; } GPUFN_S2;
extern GPUFN_S2 *D_80063DD8_S2 asm("D_80063DD8");
extern char D_800566B8[];
extern volatile u32 *D_80063EF4_l asm("D_80063EF4");
extern volatile u32 *D_80063EE8_l asm("D_80063EE8");
extern s32 D_80063F1C_l asm("D_80063F1C");
extern s32 D_80063F20_l asm("D_80063F20");
void func_80012018_S2(char *, void *) asm("func_80012018");
s32 VSync_l(s32) asm("VSync");
s32 func_80014518(void);
void DMACallback_l(s32, void *) asm("DMACallback");
void _GPU_ResetCallback(void);
s32 StoreImage2(void *r, u32 *p) {
    func_80012018_S2(D_800566B8, r);
    D_80063F1C_l = VSync_l(-1) + 0xF0;
    D_80063F20_l = 0;
    while ((*D_80063EF4_l & 0x01000000) || !(*D_80063EE8_l & 0x04000000)) {
        if (func_80014518()) {
            return -1;
        }
    }
    DMACallback_l(2, _GPU_ResetCallback);
    ((void (*)(void *, u32 *))D_80063DD8_S2->f[7])(r, p);
    return 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_hage2;
typedef struct { s16 x, y, w, h; } Rc4_hage2;
typedef struct { Rc4_hage2 clip; s16 ofs[2]; Rc4_hage2 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_hage2;
typedef struct { s32 (*f[16])(); } Fn_hage2;
extern Ge_hage2 D_80063DE0_hage2 asm("D_80063DE0");
extern volatile u32 *D_80063EE4_hage2 asm("D_80063EE4");
extern volatile u32 *D_80063EE8_hage2 asm("D_80063EE8");
extern volatile u32 *D_80063EEC_hage2 asm("D_80063EEC");
extern volatile u32 *D_80063EF0_hage2 asm("D_80063EF0");
extern volatile u32 *D_80063EF4_hage2 asm("D_80063EF4");
extern s32 func_80014518_hage2() asm("func_80014518");
extern void func_800144E4_hage2() asm("func_800144E4");
extern void func_80012018_hage2(char *, Rc4_hage2 *) asm("func_80012018");
extern char D_800566C4_hage2[] asm("D_800566C4");
extern s32 D_80063F1C_hage2 asm("D_80063F1C");
extern s32 D_80063F20_hage2 asm("D_80063F20");
extern s32 D_80063E80_hage2[] asm("D_80063E80");
extern s32 VSync_hage2(s32) asm("VSync");
extern void DMACallback_hage2(s32, void *) asm("DMACallback");
extern s32 _GPU_ResetCallback_hage2() asm("_GPU_ResetCallback");
extern Fn_hage2 *D_80063DD8_hage2 asm("D_80063DD8");
s32 MoveImage2(Rc4_hage2 *r, s32 x, s32 y) {
    func_80012018_hage2(D_800566C4_hage2, r);
    D_80063F1C_hage2 = VSync_hage2(-1) + 0xF0;
    D_80063F20_hage2 = 0;
    while ((*D_80063EF4_hage2 & 0x01000000) || !(*D_80063EE8_hage2 & 0x04000000)) {
        if (func_80014518_hage2()) {
            return -1;
        }
    }
    DMACallback_hage2(2, _GPU_ResetCallback_hage2);
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    D_80063E80_hage2[0] = *(s32 *)&r->x;
    D_80063E80_hage2[1] = (y << 16) | (x & 0xFFFF);
    D_80063E80_hage2[2] = *(s32 *)&r->w;
    D_80063DD8_hage2->f[6](&D_80063E80_hage2[-2]);
    return 0;
}

typedef void (*F_63DDC_hTag2)();
typedef struct { u8 p[0x18]; void (*f18_hTag2)(u32 *); } Gp_hTag2;
extern u8 D_80063DE2_hTag2 asm("D_80063DE2");
extern F_63DDC_hTag2 D_80063DDC_hTag2 asm("D_80063DDC");
extern char D_80056700_hTag2[] asm("D_80056700");
extern s32 VSync_hTag2(s32) asm("VSync");
extern s32 D_80063F1C_hTag2 asm("D_80063F1C");
extern s32 D_80063F20_hTag2 asm("D_80063F20");
extern volatile u32 *D_80063EF4_hTag2 asm("D_80063EF4");
extern volatile u32 *D_80063EE8_hTag2 asm("D_80063EE8");
extern s32 func_80014518_hTag2(void) asm("func_80014518");
extern void DMACallback_hTag2(s32, void *) asm("DMACallback");
extern void _GPU_ResetCallback_hTag2() asm("_GPU_ResetCallback");
extern Gp_hTag2 *D_80063DD8_hTag2 asm("D_80063DD8");
s32 DrawOTag2(u32 *p) {
    if (D_80063DE2_hTag2 >= 2) {
        D_80063DDC_hTag2(D_80056700_hTag2, p);
    }
    D_80063F1C_hTag2 = VSync_hTag2(-1) + 0xF0;
    D_80063F20_hTag2 = 0;
    while ((*D_80063EF4_hTag2 & 0x01000000) || !(*D_80063EE8_hTag2 & 0x04000000)) {
        if (func_80014518_hTag2() != 0) {
            return -1;
        }
    }
    DMACallback_hTag2(2, _GPU_ResetCallback_hTag2);
    D_80063DD8_hTag2->f18_hTag2(p);
    return 0;
}

void DMACallback(s32, void (*)(void));
void func_80013FF8(void);
void _GPU_ResetCallback(void) {
    DMACallback(2, func_80013FF8);
}

void func_80014B3C(u8 *p, s32 c, s32 n) {
    while (--n != -1) {
        *p++ = c;
    }
}
