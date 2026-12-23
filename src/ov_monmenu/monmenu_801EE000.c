#include "common.h"

/* a textured quad (PsyQ POLY_FT4) */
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
} PolyFT4;
extern PolyFT4 D_801F1844[];

/* prim i: an 8x8 textured quad at (x, y + 4), texture rows picked by n, added to ot */
void func_801EE000(s32 x, s32 y, u32 *ot, s32 i, s32 n) {
    PolyFT4 *p;
    PolyFT4 *b = D_801F1844;

    p = &b[i];
    y += 4;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 8;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 8;
    p->x3 = x + 8;
    p->y3 = y + 8;
    p->u0 = 0x80;
    p->v0 = n * 12 - 0x80;
    p->u1 = 0x88;
    p->v1 = n * 12 - 0x80;
    p->u2 = 0x80;
    p->v2 = n * 12 - 0x73;
    p->u3 = 0x88;
    p->v3 = n * 12 - 0x73;
    p->tag = (p->tag & 0xFF000000) | (*ot & 0xFFFFFF);         /* addPrim(ot, p) */
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; u8 rest[0x10]; } PFT4_E0C0;
extern PFT4_E0C0 D_801F1844_hmE0C0[2] asm("D_801F1844");
void func_80011574_hmE0C0(PFT4_E0C0 *) asm("func_80011574"); u16 GetClut_hmE0C0(s32, s32) asm("GetClut"); u16 GetTPage_hmE0C0(s32, s32, s32, s32) asm("GetTPage");
void func_801EE0C0(void) { PFT4_E0C0 *p = D_801F1844_hmE0C0; func_80011574_hmE0C0(p); p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; p->clut = GetClut_hmE0C0(0x100, 0xF4); p->tpage = GetTPage_hmE0C0(0, 0, 0x3A0, 0x80); p[1] = p[0]; }

extern s32 D_801F1800_hmE168 asm("D_801F1800"); extern s32 D_801F17F4_hmE168[] asm("D_801F17F4"); extern s32 D_801F17FC_hmE168 asm("D_801F17FC"); extern u32 D_801F1804_hmE168[][4] asm("D_801F1804"); void ClearOTag_hmE168(u32 *, s32) asm("ClearOTag");
void func_801EE168(void) { D_801F1800_hmE168 = (D_801F1800_hmE168 + 1) & 1; D_801F17FC_hmE168 = D_801F17F4_hmE168[D_801F1800_hmE168]; ClearOTag_hmE168(D_801F1804_hmE168[D_801F1800_hmE168], 4); }

extern s32 D_801F17FC_b70 asm("D_801F17FC");

s32 func_801EE1C8(s32 arg0) {
    s32 temp_v1;
    s32 var_a0;

    var_a0 = arg0;
    temp_v1 = D_801F17FC_b70;
    if (var_a0 < 0) {
        var_a0 += 3;
    }
    D_801F17FC_b70 = temp_v1 + ((var_a0 >> 2) * 4);
    return temp_v1;
}

extern u16 D_8007E790_hmE1F4[] asm("D_8007E790"); extern u16 D_801F1824_hmE1F4[] asm("D_801F1824");
s32 func_801EE1F4(s32 a0) { s32 i; for (i = 0; i < 9; i++) if (D_8007E790_hmE1F4[i] == a0) return 0; for (i = 0; i < 3; i++) if (D_801F1824_hmE1F4[i] == a0) return 0; return 1; }

typedef struct { s16 x, y, w, h; } Rc_hE254;
typedef struct { u32 a[3]; } Dm_hE254;
typedef struct { u32 a[3]; } Tw_hE254;
typedef struct { u32 tag; u8 r, g, b, c; s16 x, y, w, h; } Ti_hE254;
typedef struct { u32 tag; u8 r, g, b, c; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_hE254;
typedef struct { u8 p[0x2310]; u16 h2310[512]; } Gg_hE254;
typedef struct { Dm_hE254 d0, d1; Rc_hE254 r18, r20; Sp_hE254 s28[0x60C]; Ti_hE254 t[2]; Rc_hE254 c[2]; Rc_hE254 e[2]; u8 p1[0x60]; s16 h79B8, h79BA, h79BC, h79BE, h79C0, h79C2; s16 h79C4, h79C6, h79C8, h79CA, h79CC, h79CE; s32 w79D0, w79D4; } Wk_hE254;
typedef struct { Dm_hE254 d; Sp_hE254 s; Rc_hE254 r; s32 p[2]; Tw_hE254 w; Rc_hE254 t; } Pk_hE254;
#define SRECT_hE254(P, X, Y, W, H) { Rc_hE254 *p_ = P; p_->x = X; p_->y = Y; p_->w = W; p_->h = H; }
#define SRGB_hE254(P, R, G, B) { Sp_hE254 *q_ = P; q_->r = R; q_->g = G; q_->b = B; }
extern void func_801EE0C0_hE254(void) asm("func_801EE0C0");
extern s32 func_8003D8F4_hE254(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_801F17F4_hE254[] asm("D_801F17F4");
extern Wk_hE254 *D_801F1018_hE254 asm("D_801F1018");
extern u16 D_801F1024_hE254[] asm("D_801F1024");
extern Gg_hE254 D_8006EBC8_hE254 asm("D_8006EBC8");
extern u8 D_800724E5_hE254 asm("D_800724E5");
extern u16 D_8007E790_hE254[] asm("D_8007E790");
extern u16 D_801F182C_hE254[] asm("D_801F182C");
extern u16 D_801F1824_hE254[] asm("D_801F1824");
extern s32 func_801EE1F4_hE254(s32) asm("func_801EE1F4");
extern u16 GetTPage_hE254(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMode_hE254(Dm_hE254 *, s32, s32, s32, Rc_hE254 *) asm("SetDrawMode");
extern void func_800D489C_hE254(Rc_hE254 *, Rc_hE254 *) asm("func_800D489C");
extern void func_80011694_hE254(Ti_hE254 *) asm("func_80011694");
extern void func_80011474_hE254(Ti_hE254 *, s32) asm("func_80011474");
extern Ti_hE254 D_801F1894_hE254[] asm("D_801F1894");
extern Dm_hE254 D_801F18B4_hE254[] asm("D_801F18B4");
extern s32 D_801F18CC_hE254 asm("D_801F18CC");
extern s32 D_801F18D0_hE254 asm("D_801F18D0");
extern void func_80011614_hE254(Sp_hE254 *) asm("func_80011614");
extern Pk_hE254 D_801F18D4_hE254[] asm("D_801F18E0-0xC");
extern Pk_hE254 D_801F1964_hE254[] asm("D_801F1970-0xC");
extern u16 GetClut_hE254(s32, s32) asm("GetClut");
extern void SetTexWindow_hE254(Tw_hE254 *, Rc_hE254 *) asm("SetTexWindow");
void func_801EE254(s32 x, s32 y, s32 w, s32 h) {
    s32 i, j, n, b;
    u32 k;

    func_801EE0C0_hE254();
    D_801F17F4_hE254[0] = func_8003D8F4_hE254(0x5000, 0, 2);
    D_801F17F4_hE254[1] = func_8003D8F4_hE254(0x5000, 0, 2);
    D_801F1018_hE254 = (Wk_hE254 *)func_8003D8F4_hE254(0x79D8, 0, 2);
    n = 0xFFFF;
    for (i = 0x83; i >= 0; i--) {
        D_801F1024_hE254[i] = n;
    }
    i = n = b = 0;
    for (; i < 16; i++) {
        k = D_8006EBC8_hE254.h2310[i + 0x1F0];
        for (j = 15; j >= 0; j--) {
            if (k & 1) {
                D_801F1024_hE254[n] = b;
                n++;
            }
            k >>= 1;
            b++;
        }
        if (n >= 0x82) {
            break;
        }
    }
    for (i = D_800724E5_hE254 * 3; i < 9; i++) {
        D_8007E790_hE254[i] = 0xFF;
    }
    for (i = 0; i < 3; i++) {
        D_801F1824_hE254[i] = 0xFF;
        D_801F182C_hE254[i] = 0xFE;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x81; j++) {
            if (D_801F1024_hE254[j] != 0xFFFF && func_801EE1F4_hE254(j)) {
                D_801F1824_hE254[i] = j;
                D_801F1024_hE254[j] |= 0x8000;
                break;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (D_8007E790_hE254[i] != 0xFF) {
            D_801F1024_hE254[D_8007E790_hE254[i]] |= 0x8000;
        }
    }
    D_801F1018_hE254->h79BC = x;
    D_801F1018_hE254->h79BE = y;
    D_801F1018_hE254->h79B8 = x;
    D_801F1018_hE254->h79BA = y;
    D_801F1018_hE254->h79C0 = w;
    D_801F1018_hE254->h79C2 = h;
    D_801F1018_hE254->h79C8 = 0;
    D_801F1018_hE254->h79CC = 0x280;
    D_801F1018_hE254->h79C4 = 0x280;
    D_801F1018_hE254->h79C6 = 0;
    D_801F1018_hE254->h79CA = 0;
    D_801F1018_hE254->r18.x = 0;
    D_801F1018_hE254->r18.y = 0;
    D_801F1018_hE254->r18.w = 0xFF;
    D_801F1018_hE254->r18.h = 0xFF;
    D_801F1018_hE254->r20.x = 0;
    D_801F1018_hE254->r20.y = 0;
    D_801F1018_hE254->r20.w = 0xFF;
    D_801F1018_hE254->r20.h = 0xFF;
    SetDrawMode_hE254(&D_801F1018_hE254->d0, 0, 0, GetTPage_hE254(0, 0, 0x280, 0), &D_801F1018_hE254->r18);
    SetDrawMode_hE254(&D_801F1018_hE254->d1, 1, 0, GetTPage_hE254(0, 0, 0x280, 0), &D_801F1018_hE254->r20);
    D_801F1018_hE254->c[0].x = x;
    D_801F1018_hE254->c[0].y = y;
    D_801F1018_hE254->c[0].w = w * 12;
    D_801F1018_hE254->c[0].h = h * 13;
    D_801F1018_hE254->c[1].x = x + 0x140;
    D_801F1018_hE254->c[1].y = y;
    D_801F1018_hE254->c[1].w = w * 12;
    D_801F1018_hE254->c[1].h = h * 13;
    D_801F1018_hE254->e[0].x = 0;
    D_801F1018_hE254->e[0].y = 0;
    D_801F1018_hE254->e[0].w = 0x140;
    D_801F1018_hE254->e[0].h = 0xE0;
    D_801F1018_hE254->e[1].x = 0x140;
    D_801F1018_hE254->e[1].y = 0;
    D_801F1018_hE254->e[1].w = 0x140;
    D_801F1018_hE254->e[1].h = 0xE0;
    func_800D489C_hE254(&D_801F1018_hE254->c[0], &D_801F1018_hE254->e[0]);
    func_800D489C_hE254(&D_801F1018_hE254->c[1], &D_801F1018_hE254->e[1]);
    func_80011694_hE254(&D_801F1018_hE254->t[0]);
    D_801F1018_hE254->t[0].r = 0;
    D_801F1018_hE254->t[0].g = 0;
    D_801F1018_hE254->t[0].b = 0;
    D_801F1018_hE254->t[0].x = D_801F1018_hE254->c[0].x;
    D_801F1018_hE254->t[0].y = D_801F1018_hE254->c[0].y;
    D_801F1018_hE254->t[0].w = D_801F1018_hE254->c[0].w;
    D_801F1018_hE254->t[0].h = D_801F1018_hE254->c[0].h;
    D_801F1018_hE254->t[1] = D_801F1018_hE254->t[0];
    func_80011694_hE254(&D_801F1894_hE254[0]);
    D_801F1894_hE254[0].r = 0xFF;
    D_801F1894_hE254[0].g = 0xFF;
    D_801F1894_hE254[0].b = 0xFF;
    D_801F1894_hE254[0].x = 0;
    D_801F1894_hE254[0].y = 0;
    D_801F1894_hE254[0].w = 0x140;
    D_801F1894_hE254[0].h = 0xE0;
    func_80011474_hE254(&D_801F1894_hE254[0], 1);
    D_801F1894_hE254[1] = D_801F1894_hE254[0];
    SetDrawMode_hE254(&D_801F1018_hE254->d1, 1, 0, GetTPage_hE254(0, 0, 0x280, 0), &D_801F1018_hE254->r20);
    SetDrawMode_hE254(&D_801F18B4_hE254[0], 0, 0, GetTPage_hE254(2, 0, 0, 0), 0);
    SetDrawMode_hE254(&D_801F18B4_hE254[1], 0, 0, GetTPage_hE254(2, 0, 0, 0), 0);
    D_801F18CC_hE254 = 0;
    D_801F18D0_hE254 = 0xF8;
    for (j = 0; j < 0x60C; j++) {
        func_80011614_hE254(&D_801F1018_hE254->s28[j]);
        (D_801F1018_hE254->s28 + j)->r = 0x80;
        (D_801F1018_hE254->s28 + j)->g = 0x80;
        (D_801F1018_hE254->s28 + j)->b = 0x80;
        D_801F1018_hE254->s28[j].w = D_801F1018_hE254->s28[j].h = 11;
    }
    func_80011614_hE254(&D_801F18D4_hE254[0].s);
    SRGB_hE254(&D_801F18D4_hE254[0].s, 0x80, 0x80, 0x80)
    D_801F18D4_hE254[0].s.u = D_801F18D4_hE254[0].s.v = 0;
    D_801F18D4_hE254[0].s.x = 0;
    D_801F18D4_hE254[0].s.y = 0;
    D_801F18D4_hE254[0].s.w = 0x280;
    D_801F18D4_hE254[0].s.h = 0xDC;
    D_801F18D4_hE254[0].s.clut = GetClut_hE254(0x380, 0xC0);
    { Pk_hE254 *p = &D_801F18D4_hE254[1]; p->s = D_801F18D4_hE254[0].s; }
    SRECT_hE254(&D_801F18D4_hE254[0].r, 0, 0x80, 0x40, 0x40)
    SRECT_hE254(&D_801F18D4_hE254[1].r, 0, 0x80, 0x40, 0x40)
    SetDrawMode_hE254(&D_801F18D4_hE254[0].d, 0, 0, GetTPage_hE254(0, 0, 0x380, 0x80), &D_801F18D4_hE254[0].r);
    SetDrawMode_hE254(&D_801F18D4_hE254[1].d, 0, 0, GetTPage_hE254(0, 0, 0x380, 0x80), &D_801F18D4_hE254[1].r);
    SRECT_hE254(&D_801F18D4_hE254[0].t, 0, 0, 0xFF, 0xFF)
    SRECT_hE254(&D_801F18D4_hE254[1].t, 0, 0, 0xFF, 0xFF)
    SetTexWindow_hE254(&D_801F18D4_hE254[0].w, &D_801F18D4_hE254[0].t);
    SetTexWindow_hE254(&D_801F18D4_hE254[1].w, &D_801F18D4_hE254[1].t);
    func_80011614_hE254(&D_801F1964_hE254[0].s);
    SRGB_hE254(&D_801F1964_hE254[0].s, 0x80, 0x80, 0x80)
    D_801F1964_hE254[0].s.x = D_801F1018_hE254->c[0].x;
    D_801F1964_hE254[0].s.y = D_801F1018_hE254->c[0].y;
    D_801F1964_hE254[0].s.u = D_801F1964_hE254[0].s.v = 0;
    D_801F1964_hE254[0].s.w = D_801F1018_hE254->c[0].w;
    D_801F1964_hE254[0].s.h = D_801F1018_hE254->c[0].h;
    D_801F1964_hE254[0].s.clut = GetClut_hE254(0x380, 0xC0);
    { Pk_hE254 *p = &D_801F1964_hE254[1]; p->s = D_801F1964_hE254[0].s; }
    SRECT_hE254(&D_801F1964_hE254[0].r, 0, 0x80, 0x40, 0x40)
    SRECT_hE254(&D_801F1964_hE254[1].r, 0, 0x80, 0x40, 0x40)
    SetDrawMode_hE254(&D_801F1964_hE254[0].d, 0, 0, GetTPage_hE254(0, 0, 0x380, 0x80), &D_801F1964_hE254[0].r);
    SetDrawMode_hE254(&D_801F1964_hE254[1].d, 0, 0, GetTPage_hE254(0, 0, 0x380, 0x80), &D_801F1964_hE254[1].r);
    SRECT_hE254(&D_801F1964_hE254[0].t, 0, 0, 0xFF, 0xFF)
    SRECT_hE254(&D_801F1964_hE254[1].t, 0, 0, 0xFF, 0xFF)
    SetTexWindow_hE254(&D_801F1964_hE254[0].w, &D_801F1964_hE254[0].t);
    SetTexWindow_hE254(&D_801F1964_hE254[1].w, &D_801F1964_hE254[1].t);
}

typedef struct { s16 x, y, w, h; } Rc_hEAAC;
typedef struct { u8 b[22]; } Gl_hEAAC;
typedef struct { u8 p[0x30]; s16 h30, h32; u8 b34, b35; u16 h36; u8 p1[8]; } Sp_hEAAC;
typedef struct { s16 h0, h2; u8 b4, b5; u16 h6; u8 p1[12]; } Qd_hEAAC;
typedef struct { u8 p[0x30]; Qd_hEAAC t[0x60E]; u8 pA[16]; u8 b7958[0x60]; s32 w79B8; s16 h79BC, h79BE; s32 w79C0; s16 h79C4, h79C6, h79C8; u16 h79CA; s16 h79CC, h79CE; u8 *w79D0; } Wk_hEAAC;
extern Wk_hEAAC *D_801F1018_hEAAC asm("D_801F1018");
extern Gl_hEAAC *D_8007E6D0_hEAAC asm("D_8007E6D0");
extern u8 D_80072580_hEAAC[] asm("D_80072580");
extern u8 D_801F11C4_hEAAC[] asm("D_801F11C4");
extern void func_800D65C4_hEAAC(void *, void *, s32) asm("func_800D65C4");
extern void LoadImage_hEAAC(Rc_hEAAC *, void *) asm("LoadImage");
extern u16 GetClut_hEAAC(s32, s32) asm("GetClut");
s32 func_801EEAAC(void) {
    Rc_hEAAC r;
    s32 sum = 0;
    s32 i, j, n;
    Gl_hEAAC *g;
    u8 *t;

    for (i = 0; i < 12; i++) {
        n = 0;
        if (!(D_801F1018_hEAAC->h79CA & 3)) {
            for (j = 0; j < 0x60; j++) {
                D_801F1018_hEAAC->b7958[j] = 0;
            }
        }
        if (*D_801F1018_hEAAC->w79D0 < 0x20) {
            g = D_8007E6D0_hEAAC;
        } else {
            s32 k = *D_801F1018_hEAAC->w79D0 - 0x20;
            t = D_80072580_hEAAC;
            g = &D_8007E6D0_hEAAC[k];
            n = t[k];
            D_801F1018_hEAAC->w79D0++;
            sum += n;
        }
        func_800D65C4_hEAAC(D_801F1018_hEAAC->b7958, g, D_801F1018_hEAAC->h79CA & 3);
        r.x = D_801F1018_hEAAC->h79C4;
        r.y = D_801F1018_hEAAC->h79C6;
        r.w = 4;
        r.h = 12;
        LoadImage_hEAAC(&r, D_801F1018_hEAAC->b7958);
        D_801F1018_hEAAC->t[D_801F1018_hEAAC->h79C8].b4 = D_801F1018_hEAAC->h79C4 * 4;
        D_801F1018_hEAAC->t[D_801F1018_hEAAC->h79C8].b5 = D_801F1018_hEAAC->h79C6;
        D_801F1018_hEAAC->t[D_801F1018_hEAAC->h79C8].h6 = GetClut_hEAAC(((D_801F1018_hEAAC->h79CA & 3) << 4) | 0x380, 0xF8);
        D_801F1018_hEAAC->t[D_801F1018_hEAAC->h79C8].h0 = D_801F1018_hEAAC->h79BC;
        D_801F1018_hEAAC->t[D_801F1018_hEAAC->h79C8].h2 = D_801F1018_hEAAC->h79BE;
        D_801F1018_hEAAC->h79BC += n;
        if (!(++D_801F1018_hEAAC->h79CA & 3)) {
            D_801F1018_hEAAC->h79C4 += 3;
        }
        if (D_801F1018_hEAAC->h79C4 > D_801F1018_hEAAC->h79CC + 0x3B) {
            D_801F1018_hEAAC->h79C4 = D_801F1018_hEAAC->h79CC;
            D_801F1018_hEAAC->h79C6 += 12;
        }
        D_801F11C4_hEAAC[D_801F1018_hEAAC->h79C8] = n;
        D_801F1018_hEAAC->h79C8++;
    }
    return sum;
}

typedef struct { u8 p[0x79BC]; s16 h79BC; u16 h79BE; u8 p1[0x10]; s32 w79D0; } Mg_hED80;
extern Mg_hED80 *D_801F1018_hED80 asm("D_801F1018");
extern u16 D_801F1024_hED80[] asm("D_801F1024");
extern u8 D_801F1134_hED80[] asm("D_801F1134");
extern void func_801EE254_hED80(s32, s32, s32, s32) asm("func_801EE254");
extern s32 func_800CF764_hED80(s32, u8) asm("func_800CF764");
extern s32 func_801EEAAC_hED80() asm("func_801EEAAC");
void func_801EED80(void) {
    s32 i;

    func_801EE254_hED80(0x10, 0x80, 0x18, 6);
    for (i = 0; i < 42; i++) {
        D_801F1018_hED80->h79BC = 0x1C;
        D_801F1018_hED80->w79D0 = func_800CF764_hED80(6, D_801F1024_hED80[i * 3]);
        D_801F1134_hED80[i * 3] = func_801EEAAC_hED80();
        D_801F1018_hED80->h79BC = 0x7C;
        D_801F1018_hED80->w79D0 = func_800CF764_hED80(6, D_801F1024_hED80[i * 3 + 1]);
        D_801F1134_hED80[i * 3 + 1] = func_801EEAAC_hED80();
        D_801F1018_hED80->h79BC = 0xDC;
        D_801F1018_hED80->w79D0 = func_800CF764_hED80(6, D_801F1024_hED80[i * 3 + 2]);
        D_801F1134_hED80[i * 3 + 2] = func_801EEAAC_hED80();
        D_801F1018_hED80->h79BE += 13;
    }
}

extern s32 D_8006B3E4_b71 asm("D_8006B3E4");
extern s32 D_8006B3E8_b71 asm("D_8006B3E8");
extern s32 D_800E64EC_b71 asm("D_800E64EC");
extern s32 D_801F1B3C_b71 asm("D_801F1B3C");
extern s32 D_801F1B40_b71 asm("D_801F1B40");
extern s32 D_801F1B44_b71 asm("D_801F1B44");
extern s32 D_801F1B48_b71 asm("D_801F1B48");
extern s32 D_801F1B4C_b71 asm("D_801F1B4C");
extern s32 D_801F1B50_b71 asm("D_801F1B50");
extern s32 D_801F1B54_b71 asm("D_801F1B54");
extern s32 D_801F1B58_b71 asm("D_801F1B58");

void func_801EEEEC(void) {
    D_801F1B58_b71 = 0;
    D_801F1B40_b71 = 0;
    D_801F1B3C_b71 = 0;
    D_801F1B44_b71 = 0;
    D_801F1B48_b71 = 0;
    D_801F1B4C_b71 = 0;
    D_801F1B54_b71 = 0;
    D_801F1B50_b71 = 0;
    D_8006B3E4_b71 = 0x14;
    D_8006B3E8_b71 = 3;
    D_800E64EC_b71 = 0;
}

extern s32 D_801F1B58_hEF50 asm("D_801F1B58");
extern s32 D_801F1B40_hEF50 asm("D_801F1B40");
extern s32 D_801F1004_hEF50 asm("D_801F1004");
extern s32 D_801F1B44_hEF50 asm("D_801F1B44");
extern u16 D_800E5758_hEF50 asm("D_800E5758");
extern u16 D_800E5620_hEF50 asm("D_800E5620");
extern void func_800CF5FC_hEF50(s32) asm("func_800CF5FC");
extern s32 D_801F18CC_hEF50 asm("D_801F18CC");
extern u16 D_8007E790_hEF50[] asm("D_8007E790");
extern u8 D_800724E5_hEF50 asm("D_800724E5");
extern u16 D_801F1824_hEF50[] asm("D_801F1824");
extern u8 D_8007239C_hEF50[] asm("D_8007239C");
extern u16 D_801F1024_hEF50[] asm("D_801F1024");
extern s32 D_8006B3E8_hEF50 asm("D_8006B3E8");
extern s32 D_801F1B3C_hEF50 asm("D_801F1B3C");
extern s32 D_801F1B48_hEF50 asm("D_801F1B48");
extern s32 D_801F1B54_hEF50 asm("D_801F1B54");
extern s32 D_801F1B4C_hEF50 asm("D_801F1B4C");
extern s32 D_801F1B50_hEF50 asm("D_801F1B50");
void func_801EEF50(void) {
    s32 i, k;

    if (D_801F1B58_hEF50 != 0) {
        return;
    }
    if (D_801F1B40_hEF50 == 0) {
        D_801F1004_hEF50 = 0;
        if (D_800E5758_hEF50 & 0x8000) {
            func_800CF5FC_hEF50(1);
            if (D_801F1B44_hEF50 == 0) {
                D_801F1B44_hEF50 = 2;
            } else {
                D_801F1B44_hEF50--;
            }
        }
        if (D_800E5758_hEF50 & 0x2000) {
            func_800CF5FC_hEF50(1);
            if (D_801F1B44_hEF50 != 2) {
                D_801F1B44_hEF50++;
            } else {
                D_801F1B44_hEF50 = 0;
            }
        }
        if (D_800E5620_hEF50 & 0x20) {
            func_800CF5FC_hEF50(8);
            D_801F1B40_hEF50 = 1;
        }
        if (D_800E5620_hEF50 & 0x40) {
            func_800CF5FC_hEF50(8);
            D_801F1B58_hEF50 = D_801F18CC_hEF50 = 1;
            for (k = 0; k < 3; k++) {
                D_8007E790_hEF50[k + D_800724E5_hEF50 * 3] = D_801F1824_hEF50[k];
                D_8007239C_hEF50[k] = D_801F1024_hEF50[D_801F1824_hEF50[k]];
            }
        }
    } else {
        D_8006B3E8_hEF50 = 3;
        for (i = 0; i < 2; i++) {
            switch (D_801F1B3C_hEF50) {
            case 0:
                if ((D_800E5758_hEF50 & 0x8000) && i == 0) {
                    if (D_801F1B48_hEF50 != 0) {
                        func_800CF5FC_hEF50(1);
                        D_801F1B48_hEF50--;
                    } else if (D_801F1B54_hEF50 != 0) {
                        func_800CF5FC_hEF50(1);
                        D_801F1B48_hEF50 = 2;
                        goto up;
                    } else if (D_801F1B4C_hEF50 != 0) {
                        func_800CF5FC_hEF50(1);
                        D_801F1B48_hEF50 = 2;
                        D_801F1B4C_hEF50--;
                    }
                }
                if ((D_800E5758_hEF50 & 0x2000) && i == 0) {
                    if (D_801F1B48_hEF50 != 2) {
                        func_800CF5FC_hEF50(1);
                        D_801F1B48_hEF50++;
                    } else if (D_801F1B54_hEF50 != 0x24) {
                        func_800CF5FC_hEF50(1);
                        D_801F1B48_hEF50 = 0;
                        goto down;
                    } else if (D_801F1B4C_hEF50 != 5) {
                        func_800CF5FC_hEF50(1);
                        D_801F1B48_hEF50 = 0;
                        D_801F1B4C_hEF50++;
                    }
                }
                if (D_800E5758_hEF50 & 0x4000) {
                down:
                    if (D_801F1B4C_hEF50 == 5) {
                        if (D_801F1B54_hEF50 < 0x24) {
                            func_800CF5FC_hEF50(1);
                            D_801F1B3C_hEF50 = 1;
                            goto one;
                        }
                    } else {
                        func_800CF5FC_hEF50(1);
                        D_800E5758_hEF50 = 0;
                        if (i == 0) {
                            D_801F1B4C_hEF50++;
                        }
                    }
                }
                if (D_800E5758_hEF50 & 0x1000) {
                up:
                    if (D_801F1B4C_hEF50 == 0) {
                        if (D_801F1B54_hEF50 != 0) {
                            func_800CF5FC_hEF50(1);
                            D_801F1B54_hEF50--;
                            D_801F1B50_hEF50 = 0xC;
                            D_801F1B3C_hEF50 = 2;
                            goto two;
                        }
                    } else {
                        func_800CF5FC_hEF50(1);
                        D_800E5758_hEF50 = 0;
                        if (i == 0) {
                            D_801F1B4C_hEF50--;
                        }
                    }
                }
                break;
            case 1:
            one:
                D_801F1B50_hEF50++;
                if (D_801F1B50_hEF50 >= 0xD) {
                    D_801F1B50_hEF50 = 0;
                    D_801F1B3C_hEF50 = 0;
                    D_801F1B54_hEF50++;
                } else {
                    D_8006B3E8_hEF50 = 0;
                }
                break;
            case 2:
            two:
                if (D_801F1B50_hEF50 <= 0) {
                    D_801F1B50_hEF50 = 0;
                    D_801F1B3C_hEF50 = 0;
                } else {
                    D_8006B3E8_hEF50 = 0;
                }
                D_801F1B50_hEF50--;
                break;
            }
        }
        if (D_801F1B3C_hEF50 == 0) {
            if (D_800E5620_hEF50 & 0x20) {
                if ((D_801F1024_hEF50[D_801F1B48_hEF50 + D_801F1B4C_hEF50 * 3 + D_801F1B54_hEF50 * 3] & 0x8000) == 0) {
                    func_800CF5FC_hEF50(8);
                    D_801F1024_hEF50[D_801F1824_hEF50[D_801F1B44_hEF50]] &= 0xFF;
                    D_801F1824_hEF50[D_801F1B44_hEF50] = D_801F1B48_hEF50 + (D_801F1B54_hEF50 + D_801F1B4C_hEF50) * 3;
                    D_801F1024_hEF50[D_801F1824_hEF50[D_801F1B44_hEF50]] |= 0x8000;
                } else {
                    func_800CF5FC_hEF50(0x18);
                }
            }
            if (D_800E5620_hEF50 & 0x40) {
                func_800CF5FC_hEF50(8);
                D_801F1B40_hEF50 = 0;
            }
        }
    }
}

typedef struct { s16 x, y, w, h; } Rc_hF514;
typedef struct { s16 x, y; } Xy_hF514;
typedef struct { u32 a[3]; } P3_hF514;
typedef struct { u32 a[5]; } P5_hF514;
typedef struct { u32 a[16]; } P16_hF514;
typedef struct { u32 tag; u8 r, g, b, c; s16 x, y, w, h; } Ti_hF514;
typedef struct { u32 tag; u8 r, g, b, c; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_hF514;
typedef struct { Sp_hF514 s[12]; } Row_hF514;
typedef struct { Sp_hF514 s[252]; } Pg_hF514;
typedef struct { P3_hF514 d0, d1; Rc_hF514 r18, r20; Sp_hF514 s28[0x60C]; Ti_hF514 t[2]; Rc_hF514 c[2]; Rc_hF514 e[2]; u8 p1[0x60]; s16 h79B8, h79BA, h79BC, h79BE, h79C0, h79C2; } Wk_hF514;
typedef struct { P3_hF514 d; Sp_hF514 s; Rc_hF514 r; s32 p[2]; P3_hF514 w; Rc_hF514 t; } Pk_hF514;
typedef struct { u8 b[0x5C]; } Env_hF514;
#define ADDP_hF514(o, p) { (p)->tag = ((p)->tag & 0xFF000000) | (*(o) & 0xFFFFFF); *(o) = (*(o) & 0xFF000000) | ((u32)(p) & 0xFFFFFF); }
#define ADDW_hF514(o, p) { *(u32 *)(p) = (*(u32 *)(p) & 0xFF000000) | (*(o) & 0xFFFFFF); *(o) = (*(o) & 0xFF000000) | ((u32)(p) & 0xFFFFFF); }
#define ADDQ_hF514(o, p) { u32 *p_ = (u32 *)(p); *p_ = (*p_ & 0xFF000000) | (*(o) & 0xFFFFFF); *(o) = (*(o) & 0xFF000000) | ((u32)p_ & 0xFFFFFF); }
typedef struct { u32 addr : 24; u32 len : 8; } Tg_hF514;
#define ADDT_hF514(o, p) { ((Tg_hF514 *)(p))->addr = ((Tg_hF514 *)(o))->addr; ((Tg_hF514 *)(o))->addr = (u32)(p); }
#define ADDU_hF514(o, p) { Tg_hF514 *p_ = (Tg_hF514 *)(p); p_->addr = ((Tg_hF514 *)(o))->addr; ((Tg_hF514 *)(o))->addr = (u32)p_; }
#define ADDV_hF514(o, p) { Tg_hF514 *p_ = (Tg_hF514 *)(p); Tg_hF514 *o_ = (Tg_hF514 *)(o); p_->addr = o_->addr; o_->addr = (u32)p_; }
#define SRGB_hF514(P, R, G, B) { Sp_hF514 *q_ = P; q_->r = R; q_->g = G; q_->b = B; }
#define SXY_hF514(P, X, Y) { Sp_hF514 *s_ = P; s_->x = X; s_->y = Y; }
#define DD_hF514(X) do { X } while (0);
#define ADDX_hF514(o, p) { ((Tg_hF514 *)(p))->addr = ((Tg_hF514 *)(o))->addr; ((Tg_hF514 *)(o))->addr = (u32)(p) & 0xFFFFFF; }
#define ADDY_hF514(o, p) { u32 a_ = ((Tg_hF514 *)(o))->addr; ((Tg_hF514 *)(p))->addr = a_; ((Tg_hF514 *)(o))->addr = (u32)(p); }
extern s32 BreakDraw_hF514(void) asm("BreakDraw");
extern s32 IsIdleGPU_hF514(s32) asm("IsIdleGPU");
extern void PutDrawEnv_hF514(u8 *) asm("PutDrawEnv");
extern void PutDispEnv_hF514(u8 *) asm("PutDispEnv");
extern void SetDispMask_hF514(s32) asm("SetDispMask");
extern void GetDrawEnv_hF514(Env_hF514 *) asm("GetDrawEnv");
extern void SetDrawEnv_hF514(P16_hF514 *, Env_hF514 *) asm("SetDrawEnv");
extern void SetDrawArea_hF514(P3_hF514 *, Rc_hF514 *) asm("SetDrawArea");
extern void SetDrawOffset_hF514(P3_hF514 *, Xy_hF514 *) asm("SetDrawOffset");
extern void ContinueDraw_hF514(u32 *, s32) asm("ContinueDraw");
extern s32 PadChkVsync_hF514(void) asm("PadChkVsync");
extern void func_8002B6C0_hF514(void) asm("func_8002B6C0");
extern void func_800A71F0_hF514(void) asm("func_800A71F0");
extern void func_801EEF50_hF514(void) asm("func_801EEF50");
extern void func_801EE168_hF514(void) asm("func_801EE168");
extern void *func_801EE1C8_hF514(s32) asm("func_801EE1C8");
extern void func_801EE000_hF514(s32, s32, u32 *, s32, s32) asm("func_801EE000");
extern s32 D_801F1800_hF514 asm("D_801F1800");
extern u32 D_801F1804_hF514[][4] asm("D_801F1804");
extern s32 D_800E64EC_hF514 asm("D_800E64EC");
extern volatile u8 D_800E579A_hF514 asm("D_800E579A");
extern u8 *D_80086FB4_hF514 asm("D_80086FB4");
extern volatile s32 D_801F1BF4_hF514 asm("D_801F1BF4");
extern s32 D_800E3A44_hF514 asm("D_800E3A44");
extern s16 D_801F1B5C_hF514 asm("D_801F1B5C");
extern P16_hF514 D_801F1A94_hF514[] asm("D_801F1A94");
extern P3_hF514 D_801F19F4_hF514[] asm("D_801F19F4");
extern P3_hF514 D_801F1A54_hF514[] asm("D_801F1A54");
extern Rc_hF514 D_801F1A34_hF514[] asm("D_801F1A34");
extern Xy_hF514 D_801F1B2C_hF514[] asm("D_801F1B2C");
extern Wk_hF514 *D_801F1018_hF514 asm("D_801F1018");
extern s32 D_801F1B40_hF514 asm("D_801F1B40");
extern s32 D_801F1B44_hF514 asm("D_801F1B44");
extern s32 D_801F1B48_hF514 asm("D_801F1B48");
extern s32 D_801F1B4C_hF514 asm("D_801F1B4C");
extern s32 D_801F1B50_hF514 asm("D_801F1B50");
extern s32 D_801F1B54_hF514 asm("D_801F1B54");
extern u16 D_801F1824_hF514[] asm("D_801F1824");
extern u8 D_801F1134_hF514[] asm("D_801F1134");
extern u8 D_801F11C4_hF514[] asm("D_801F11C4");
extern u16 D_801F1024_hF514[] asm("D_801F1024");
extern Pk_hF514 D_801F1964_hF514[] asm("D_801F1970-0xC");
void func_801EF514(void) {
    Env_hF514 env;
    Rc_hF514 r0;
    Rc_hF514 *r;
    Xy_hF514 *o;
    s32 buf;
    s32 ret;
    u32 *ot;
    s32 i, j, k, n, x, y, t, u;
    Xy_hF514 *ob;
    Rc_hF514 *rb;
    s32 m;
    P3_hF514 *q;
    P16_hF514 *e;
    Sp_hF514 *a, *b;
    P3_hF514 *c;
    P3_hF514 *d;

    ret = BreakDraw_hF514();
    if (ret == -1) {
        return;
    }
    func_801EE168_hF514();
    ot = D_801F1804_hF514[D_801F1800_hF514];
    if (++D_800E64EC_hF514 >= 0x28) {
        D_800E64EC_hF514 = 0;
    }
    while (IsIdleGPU_hF514(1) == 1);
    if (D_800E579A_hF514) {
        PutDrawEnv_hF514(D_80086FB4_hF514);
        PutDispEnv_hF514(D_80086FB4_hF514 + 0x5C);
        D_801F1BF4_hF514 = D_800E3A44_hF514;
        D_800E579A_hF514 = 0;
        SetDispMask_hF514(D_801F1B5C_hF514);
    }
    while (IsIdleGPU_hF514(1) == 1);
    GetDrawEnv_hF514(&env);
    SetDrawEnv_hF514(&D_801F1A94_hF514[D_801F1800_hF514], &env);
    m = D_801F1800_hF514;
    q = &D_801F19F4_hF514[m];
    e = &D_801F1A94_hF514[m];
    r = &D_801F1A34_hF514[m];
    ob = D_801F1B2C_hF514;
    o = &ob[m];
    ADDT_hF514(ot, e)
    buf = 1 - D_801F1BF4_hF514;
    r->x = buf * 320;
    r->y = 0;
    r->w = 0x140;
    r->h = 0xE0;
    o->x = buf * 320;
    o->y = 0;
    SetDrawArea_hF514(q, r);
    SetDrawOffset_hF514(&D_801F1A54_hF514[D_801F1800_hF514], &D_801F1B2C_hF514[D_801F1800_hF514]);
    y = 100;
    if (D_801F1B40_hF514) {
        func_801EE000_hF514(D_801F1018_hF514->h79B8 + D_801F1B48_hF514 * 96, D_801F1018_hF514->h79BA + D_801F1B4C_hF514 * 13 - 2, ot, D_801F1800_hF514, D_800E64EC_hF514 >> 3);
    } else {
        s32 x2 = D_801F1B44_hF514 * 96 + 0x10;

        x2 = x2 - (D_801F1134_hF514[D_801F1824_hF514[D_801F1B44_hF514]] >> 1) + 0x22;
        func_801EE000_hF514(x2, y - 2, ot, D_801F1800_hF514, D_800E64EC_hF514 >> 3);
    }
    for (i = 0; i < 3; i++) {
        x = i * 96 + 0x16;
        a = func_801EE1C8_hF514(0xF0);
        b = func_801EE1C8_hF514(0xF0);
        if (D_801F1824_hF514[i] != 0xFF) {
            s32 nn;
            nn = D_801F1824_hF514[i] * 12;
            *(Row_hF514 *)a = *(Row_hF514 *)&D_801F1018_hF514->s28[D_801F1824_hF514[i] * 12];
            *(Row_hF514 *)b = *(Row_hF514 *)&D_801F1018_hF514->s28[D_801F1824_hF514[i] * 12];
            t = 0x2A - (D_801F1134_hF514[D_801F1824_hF514[i]] >> 1);
            u = t + 1;
            for (j = 0; j < 12; j++) {
                a->x = x + t;
                a->y = y;
                b->x = x + u;
                b->y = y + 1;
                if (D_801F1B44_hF514 == i) {
                    a->r = 0x80;
                    a->g = 0x50;
                    a->b = 0x28;
                }
                ADDX_hF514(ot, a)
                a++;
                b->r = 0;
                b->g = 0;
                b->b = 0;
                ADDX_hF514(ot, b)
                b++;
                {
                    u8 w = D_801F11C4_hF514[nn];
                    x += w;
                    nn++;
                }
            }
        }
    }
    c = func_801EE1C8_hF514(0xC);
    SetDrawArea_hF514(c, &D_801F1018_hF514->e[buf]);
    ADDT_hF514(ot, c)
    a = func_801EE1C8_hF514(0x13B0);
    b = func_801EE1C8_hF514(0x13B0);
    *(Pg_hF514 *)a = *(Pg_hF514 *)&D_801F1018_hF514->s28[D_801F1B54_hF514 * 3 * 12];
    *(Pg_hF514 *)b = *(Pg_hF514 *)&D_801F1018_hF514->s28[D_801F1B54_hF514 * 3 * 12];
    for (k = 0; k < 21; k++) {
        for (i = 0; i < 12; i++) {
            a->y -= D_801F1B54_hF514 * 13 + D_801F1B50_hF514;
            if (D_801F1024_hF514[D_801F1B54_hF514 * 3 + k] & 0x8000) {
                a->r = 0x80;
                a->g = 0;
                a->b = 0;
            }
            if (D_801F1B40_hF514 && D_801F1B48_hF514 + D_801F1B4C_hF514 * 3 == k) {
                a->r = 0x80;
                a->g = 0x50;
                a->b = 0x28;
            }
            ADDT_hF514(ot, a)
            a++;
        }
    }
    for (k = 0; k < 252; k++) {
        b->x++;
        b->y++;
        n = D_801F1B54_hF514;
        b->y -= D_801F1B50_hF514 + n * 13;
        b->r = 0;
        b->g = 0;
        b->b = 0;
        ADDT_hF514(ot, b)
        b++;
    }
    d = func_801EE1C8_hF514(0xC);
    *d = D_801F1018_hF514->d0;
    ADDT_hF514(ot, d)
    c = func_801EE1C8_hF514(0xC);
    SetDrawArea_hF514(c, &D_801F1018_hF514->c[buf]);
    ADDT_hF514(ot, c)
    a = func_801EE1C8_hF514(0xC);
    *(P3_hF514 *)a = D_801F1018_hF514->d1;
    ADDT_hF514(ot, a)
    {
        P3_hF514 *d = func_801EE1C8_hF514(0xC);
        *d = *(P3_hF514 *)((u32)&D_801F1964_hF514->w + buf * sizeof(Pk_hF514));
        ADDT_hF514(ot, d)
    }
    a = func_801EE1C8_hF514(0x14);
    *a = *(Sp_hF514 *)((u32)&D_801F1964_hF514->s + buf * sizeof(Pk_hF514));
    ADDT_hF514(ot, a)
    d = func_801EE1C8_hF514(0xC);
    *d = *(P3_hF514 *)((u32)&D_801F1964_hF514->d + buf * sizeof(Pk_hF514));
    ADDT_hF514(ot, d)
    {
        s32 m = D_801F1800_hF514;

        ADDT_hF514(ot, &D_801F1A54_hF514[m])
        ADDT_hF514(ot, &D_801F19F4_hF514[m])
    }
    while (IsIdleGPU_hF514(1) == -1);
    ContinueDraw_hF514(ot, ret);
    if (PadChkVsync_hF514()) {
        func_8002B6C0_hF514();
        func_800A71F0_hF514();
    }
    func_801EEF50_hF514();
}

extern s32 func_80044EE0_h002C(s32) asm("func_80044EE0");
extern s32 D_801F1B60_h002C asm("D_801F1B60");
extern s32 D_801F1BC8_h002C asm("D_801F1BC8");
extern void *D_801F1B94_h002C[] asm("D_801F1B94");
extern void *D_801F1B84_h002C[] asm("D_801F1B84");
extern void *D_801F1B74_h002C[] asm("D_801F1B74");
extern u8 D_801F1B64_h002C[] asm("D_801F1B64");
extern u8 D_801F1B68_h002C[] asm("D_801F1B68");
extern void func_8003332C_h002C(void *, s32, s16, s32, s32, s32, s16) asm("func_8003332C");
extern s32 DrawSync_h002C(s32) asm("DrawSync");
extern void func_8003D504_h002C(void *) asm("func_8003D504");
extern void func_80094C38_h002C(void *) asm("func_80094C38");
extern void *func_800954BC_h002C(void *, s32) asm("func_800954BC");
extern void func_800961A4_h002C(void *, s32) asm("func_800961A4");
extern void func_800961E4_h002C(void *, s32, s32, s16, s32) asm("func_800961E4");
extern void func_80096238_h002C(void *, s32, s16) asm("func_80096238");
extern void func_80096120_h002C(void *) asm("func_80096120");
extern void func_80096354_h002C(void *, s32) asm("func_80096354");
extern void func_8009635C_h002C(void *, s32, s32) asm("func_8009635C");
extern void func_80096888_h002C(void *) asm("func_80096888");
void func_801F002C(void) {
    if (func_80044EE0_h002C(1) == 0 && D_801F1B60_h002C != 0) {
        func_80044EE0_h002C(0);
        func_8003332C_h002C(D_801F1B94_h002C[D_801F1BC8_h002C], 1, D_801F1BC8_h002C * 64 + 0x240, 0x100, 1, 0, D_801F1BC8_h002C * 2 + 0xE8);
        DrawSync_h002C(0);
        func_8003D504_h002C(D_801F1B94_h002C[D_801F1BC8_h002C]);
        func_80094C38_h002C(D_801F1B84_h002C[D_801F1BC8_h002C]);
        D_801F1B74_h002C[D_801F1BC8_h002C] = func_800954BC_h002C(D_801F1B84_h002C[D_801F1BC8_h002C], 0);
        func_800961A4_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 0x200);
        func_800961E4_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 1, 0, D_801F1BC8_h002C * 64 + 0x240, 0x100);
        func_80096238_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 0, D_801F1BC8_h002C * 2 + 0xE8);
        func_80096120_h002C(D_801F1B74_h002C[D_801F1BC8_h002C]);
        func_80096354_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 0x80);
        func_8009635C_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 1, 0);
        func_80096888_h002C(D_801F1B74_h002C[D_801F1BC8_h002C]);
        D_801F1B64_h002C[D_801F1BC8_h002C] = 1;
        D_801F1B68_h002C[D_801F1BC8_h002C] = 1;
        D_801F1B60_h002C = 0;
    }
}

s32 func_80044924_b72(s32) asm("func_80044924");
s32 func_8004582C_b72(s32) asm("func_8004582C");

s32 func_801F0258(s32 arg0) {
    func_8004582C_b72(0xE);
    return func_80044924_b72((arg0 * 3) + 0xC3) <= 0xFFFF;
}

typedef struct { s16 h0, h2; } H2_h029C;
typedef struct { s32 w0; void *w4; s32 w8; void *wC; s32 w10; s32 w14; } Rq_h029C;
extern u8 D_801F1B64_h029C[] asm("D_801F1B64");
extern s32 D_801F1BC8_h029C asm("D_801F1BC8");
extern void *D_801F1B74_h029C[] asm("D_801F1B74");
extern s32 DrawSync_h029C(s32) asm("DrawSync");
extern void func_80095578_h029C(void *) asm("func_80095578");
extern void func_8004582C_h029C(s32) asm("func_8004582C");
extern u16 D_801F1834_h029C[] asm("D_801F1834");
extern u8 D_801F1024_h029C[][2] asm("D_801F1024");
extern s32 D_801F1BC4_h029C asm("D_801F1BC4");
extern H2_h029C D_801F0C94_h029C[] asm("D_801F0C94");
extern Rq_h029C D_801F1BA4_h029C asm("D_801F1BA4");
extern s32 func_80044924_h029C(s32) asm("func_80044924");
extern void *func_8003D8F4_h029C(s32, s32, s32) asm("func_8003D8F4");
extern void *D_801F1B94_h029C[] asm("D_801F1B94");
extern void *D_801F1B84_h029C[] asm("D_801F1B84");
extern void func_80046698_h029C(Rq_h029C *, s32) asm("func_80046698");
extern s32 D_801F1B60_h029C asm("D_801F1B60");
void func_801F029C(void) {
    s32 n;

    if (D_801F1B64_h029C[D_801F1BC8_h029C] != 0) {
        DrawSync_h029C(0);
        func_80095578_h029C(D_801F1B74_h029C[D_801F1BC8_h029C]);
    }
    func_8004582C_h029C(0xE);
    D_801F1834_h029C[D_801F1BC8_h029C] = D_801F1024_h029C[D_801F1BC4_h029C][0];
    n = D_801F0C94_h029C[D_801F1024_h029C[D_801F1BC4_h029C][0]].h0 * 3;
    D_801F1BA4_h029C.w0 = n + 2;
    D_801F1BA4_h029C.w4 = D_801F1B94_h029C[D_801F1BC8_h029C] = func_8003D8F4_h029C(func_80044924_h029C(n + 2), 1, 2);
    D_801F1BA4_h029C.w8 = n + 3;
    D_801F1BA4_h029C.wC = D_801F1B84_h029C[D_801F1BC8_h029C];
    D_801F1BA4_h029C.w10 = 0;
    D_801F1BA4_h029C.w14 = 0;
    func_80046698_h029C(&D_801F1BA4_h029C, 0);
    D_801F1B60_h029C = 1;
    func_8004582C_h029C(5);
}

extern void func_801F002C_h03F4() asm("func_801F002C");
extern s32 func_80044EE0_h03F4(s32) asm("func_80044EE0");
extern s32 D_801F1B60_h03F4 asm("D_801F1B60");
extern u8 D_801F1B68_h03F4[] asm("D_801F1B68");
extern s32 D_801F1BC4_h03F4 asm("D_801F1BC4");
extern s32 D_801F1BC8_h03F4 asm("D_801F1BC8");
extern u16 D_801F1824_h03F4[] asm("D_801F1824");
extern u16 D_801F182C_h03F4[] asm("D_801F182C");
extern void func_801F029C_h03F4() asm("func_801F029C");
void func_801F03F4(void) {
    s32 i;

    func_801F002C_h03F4();
    if (func_80044EE0_h03F4(1) == 0 && D_801F1B60_h03F4 != 1) {
        for (i = 0; i < 3; i++) {
            s32 v = D_801F1824_h03F4[i];

            if (v != D_801F182C_h03F4[i] && v != 0xFF) {
                func_80044EE0_h03F4(0);
                D_801F1B68_h03F4[i] = 0;
                D_801F1BC4_h03F4 = D_801F182C_h03F4[i] = v;
                D_801F1BC8_h03F4 = i;
                func_801F029C_h03F4();
                break;
            }
        }
    }
}

#define gte_SetRotMatrix_h04CC(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h04CC(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s16 x, y, z, w; } Sv_h04CC;
typedef struct { s32 x, y, z, w; } Vc_h04CC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h04CC;
typedef struct { u8 r, g, b, c; } Col_h04CC;
extern s32 D_801F1010_h04CC asm("D_801F1010");
extern Mt_h04CC D_801F1BD4_h04CC asm("D_801F1BD4");
extern Mt_h04CC *D_800A1274_h04CC asm("D_800A1274");
extern Mt_h04CC *D_800A1258_h04CC asm("D_800A1258");
extern u8 D_801F1B68_h04CC[] asm("D_801F1B68");
extern s16 D_801F0C94_h04CC[] asm("D_801F0C94");
extern u16 D_801F1834_h04CC[] asm("D_801F1834");
extern s32 D_801F1004_h04CC asm("D_801F1004");
extern void *D_801F1B74_h04CC[] asm("D_801F1B74");
extern s16 D_1F800010_h04CC asm("D_1F800010");
extern u8 *D_80086FB4_h04CC asm("D_80086FB4");
extern u8 D_8009CC0C_h04CC[] asm("D_8009CC0C");
extern void RotMatrix_gte_h04CC(Sv_h04CC *, Mt_h04CC *) asm("RotMatrix_gte");
extern s32 func_80025044_h04CC(s32) asm("func_80025044");
extern void func_80026784_h04CC(s32, s32) asm("func_80026784");
extern void func_800267A4_h04CC(s32) asm("func_800267A4");
extern void func_800A52B0_h04CC(Mt_h04CC *, Sv_h04CC *, Sv_h04CC *, Sv_h04CC *) asm("func_800A52B0");
extern void SetRotMatrix_h04CC(Mt_h04CC *) asm("SetRotMatrix");
extern void SetTransMatrix_h04CC(Mt_h04CC *) asm("SetTransMatrix");
extern void ScaleMatrix_h04CC(Mt_h04CC *, Vc_h04CC *) asm("ScaleMatrix");
extern void func_80096354_h04CC(void *, s16) asm("func_80096354");
extern void func_80096270_h04CC(void *, Vc_h04CC *) asm("func_80096270");
extern void func_80096294_h04CC(void *, Sv_h04CC *) asm("func_80096294");
extern void func_8009B1A0_h04CC(void *) asm("func_8009B1A0");
extern void func_80096888_h04CC(void *) asm("func_80096888");
extern void func_80094140_h04CC(void *) asm("func_80094140");
extern void func_80094318_h04CC(void *) asm("func_80094318");
extern void func_80096178_h04CC(void *, void *) asm("func_80096178");
extern void func_80094118_h04CC(void *, void *) asm("func_80094118");
void func_801F04CC(void) {
    Sv_h04CC r;
    Mt_h04CC m;
    Vc_h04CC t, sc;
    Sv_h04CC s, a, b, c;
    s32 i, z;

    D_801F1010_h04CC += 0x10;
    RotMatrix_gte_h04CC(&r, &D_801F1BD4_h04CC);
    m.t[0] = m.t[1] = m.t[2] = 0;
    sc.x = 0x1000;
    sc.y = 0x1000;
    sc.z = 0x1000;
    r.x = 0x1000;
    r.y = ((func_80025044_h04CC(D_801F1010_h04CC) << 7) >> 12) + 0x1000;
    r.z = 0x1000;
    func_80026784_h04CC(0xA0, 0x70);
    a.x = 0;
    a.y = 0;
    a.z = 0;
    b.x = 0;
    b.y = 0;
    b.z = -0x1000;
    c.x = 0;
    c.y = 0x1000;
    c.z = 0;
    func_800A52B0_h04CC(&D_801F1BD4_h04CC, &b, &a, &c);
    D_800A1274_h04CC = &D_801F1BD4_h04CC;
    func_800267A4_h04CC(0x100);
    SetRotMatrix_h04CC(&D_801F1BD4_h04CC);
    SetTransMatrix_h04CC(&D_801F1BD4_h04CC);
    D_1F800010_h04CC = 4;
    for (i = 0; i < 3; i++) {
        if (D_801F1B68_h04CC[i] == 1) {
            RotMatrix_gte_h04CC(&r, &m);
            sc.x = D_801F0C94_h04CC[(D_801F1834_h04CC[i] * 2) | 1];
            sc.y = D_801F0C94_h04CC[(D_801F1834_h04CC[i] * 2) | 1];
            sc.z = D_801F0C94_h04CC[(D_801F1834_h04CC[i] * 2) | 1];
            D_801F1004_h04CC = 0;
            ScaleMatrix_h04CC(&m, &sc);
            func_80026784_h04CC(i * 0x60 + 0x40, 0x70);
            func_80096354_h04CC(D_801F1B74_h04CC[i], (z = D_1F800010_h04CC, z << 5));
            s.x = 0;
            s.y = 0;
            s.z = 0;
            t.x = 0;
            t.y = 0;
            t.z = 0;
            func_80096270_h04CC(D_801F1B74_h04CC[i], &t);
            func_80096294_h04CC(D_801F1B74_h04CC[i], &s);
            D_800A1258_h04CC = &m;
            func_8009B1A0_h04CC(D_801F1B74_h04CC[i]);
            func_80096888_h04CC(D_801F1B74_h04CC[i]);
            func_80094140_h04CC(D_801F1B74_h04CC[i]);
            func_80094318_h04CC(D_801F1B74_h04CC[i]);
            gte_SetRotMatrix_h04CC(D_800A1274_h04CC);
            gte_SetTransMatrix_h04CC(D_800A1274_h04CC);
            func_80096178_h04CC(D_801F1B74_h04CC[i], D_8009CC0C_h04CC);
            func_80094118_h04CC(D_801F1B74_h04CC[i], D_80086FB4_h04CC + 0x78);
        }
    }
    func_80026784_h04CC(0xA0, 0x78);
}

typedef struct { u32 addr : 24, len : 8; } Ot_h07BC;
typedef struct { Ot_h07BC t; u8 p[64]; } Pk_h07BC;
typedef struct { s16 x, y; } XY_h07BC;
typedef struct { s16 x, y, w, h; } Rc_h07BC;
typedef struct { u8 p[0x5C]; u32 w5C; } Gs_h07BC;
extern void func_801F07BC_h07BC(void) asm("func_801F07BC");
extern void DrawSync_h07BC(s32) asm("DrawSync");
extern s32 VSync_h07BC(s32) asm("VSync");
extern void SetDispMask_h07BC(s32) asm("SetDispMask");
extern void func_8003CCB0_h07BC(void) asm("func_8003CCB0");
extern void func_8003CB78_h07BC(s32, s32) asm("func_8003CB78");
extern s32 D_801F1014_h07BC asm("D_801F1014");
extern s16 D_801F1B5C_h07BC asm("D_801F1B5C");
extern void func_800A5188_h07BC(void) asm("func_800A5188");
extern s32 D_801F1B58_h07BC asm("D_801F1B58");
extern s32 D_801F1B60_h07BC asm("D_801F1B60");
extern Gs_h07BC D_800E3A50_h07BC asm("D_800E3A50");
extern s16 *D_800E39E4_h07BC asm("D_800E39E4");
extern s32 D_801F1BF4_h07BC asm("D_801F1BF4");
extern s32 D_800E3A44_h07BC asm("D_800E3A44");
extern s16 D_801F1834_h07BC[] asm("D_801F1834");
extern u8 D_801F1B64_h07BC[] asm("D_801F1B64");
extern u8 D_801F1B68_h07BC[] asm("D_801F1B68");
extern s32 D_801F1B84_h07BC[] asm("D_801F1B84");
extern s32 func_8003D8F4_h07BC(s32, s32, s32) asm("func_8003D8F4");
extern void func_801EED80_h07BC(void) asm("func_801EED80");
extern void func_801EEEEC_h07BC(void) asm("func_801EEEEC");
extern void func_8003F920_h07BC(s32 *) asm("func_8003F920");
extern void func_8003F8C4_h07BC(s32 *) asm("func_8003F8C4");
extern s32 D_801F1008_h07BC[] asm("D_801F1008");
extern u8 D_800E3A12_h07BC asm("D_800E3A12");
extern void func_80098694_h07BC(s32, s32) asm("func_80098694");
extern void func_800A74F0_h07BC(void) asm("func_800A74F0");
extern void func_800A4DB0_h07BC(void) asm("func_800A4DB0");
extern Pk_h07BC D_801F1904_h07BC[] asm("D_801F1904");
extern u8 *D_80086FB4_h07BC asm("D_80086FB4");
extern void func_801F04CC_h07BC(void) asm("func_801F04CC");
extern void func_800ACACC_h07BC(u8 *) asm("func_800ACACC");
extern volatile u8 D_800E579A_h07BC asm("D_800E579A");
extern void ClearImage_h07BC(void *, s32, s32, s32) asm("ClearImage");
extern void DrawOTag_h07BC(u8 *) asm("DrawOTag");
extern void func_801F03F4_h07BC(void) asm("func_801F03F4");
extern void func_80098720_h07BC(void) asm("func_80098720");
extern s32 D_801F17F4_h07BC[] asm("D_801F17F4");
extern s32 D_801F1018_h07BC asm("D_801F1018");
extern void func_8003D504_h07BC(s32) asm("func_8003D504");
extern void func_80095578_h07BC(s32) asm("func_80095578");
extern s32 D_801F1B74_h07BC[] asm("D_801F1B74");
extern s32 D_8006B3E4_h07BC asm("D_8006B3E4");
extern s32 D_8006B3E8_h07BC asm("D_8006B3E8");
extern void func_800D6900_h07BC(void) asm("func_800D6900");
#define SetSpad_h07BC(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad_h07BC() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
void func_801F07BC_h07BC(void) {
    Rc_h07BC r;
    s32 x, y, i, t;

    DrawSync_h07BC(0);
    VSync_h07BC(0);
    SetDispMask_h07BC(0);
    func_8003CCB0_h07BC();
    func_8003CB78_h07BC(0x14000, 0);
    D_801F1014_h07BC = 0;
    D_801F1B5C_h07BC = 0;
    func_800A5188_h07BC();
    D_801F1B58_h07BC = 0;
    D_801F1B60_h07BC = 0;
    x = D_800E39E4_h07BC[0];
    y = D_800E39E4_h07BC[1];
    D_800E3A50_h07BC.w5C |= 1;
    D_800E3A50_h07BC.w5C &= ~2;
    D_800E39E4_h07BC[0] = 0;
    D_800E39E4_h07BC[1] = 0;
    D_801F1BF4_h07BC = D_800E3A44_h07BC;
    for (i = 0; i < 3; i++) {
        D_801F1834_h07BC[i] = 0;
        D_801F1B64_h07BC[i] = 0;
        D_801F1B68_h07BC[i] = 0;
        D_801F1B84_h07BC[i] = func_8003D8F4_h07BC(0x12000, 0, 2);
    }
    t = VSync_h07BC(-1);
    func_801EED80_h07BC();
    func_801EEEEC_h07BC();
    DrawSync_h07BC(0);
    VSync_h07BC(0);
    func_8003F920_h07BC(D_801F1008_h07BC);
    D_800E3A12_h07BC = 1;
    func_80098694_h07BC(0x1000, 0);
    do {
        func_800A74F0_h07BC();
        func_800A4DB0_h07BC();
        D_801F1904_h07BC[D_800E3A44_h07BC].t.addr = ((Ot_h07BC *)(D_80086FB4_h07BC + 0x4068))->addr;
        ((Ot_h07BC *)(D_80086FB4_h07BC + 0x4068))->addr = (u32)&D_801F1904_h07BC[D_800E3A44_h07BC];
        ((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x24))[D_800E3A44_h07BC].t.addr = ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr;
        ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr = (u32)&((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x24))[D_800E3A44_h07BC];
        ((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x30))[D_800E3A44_h07BC].t.addr = ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr;
        ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr = (u32)&((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x30))[D_800E3A44_h07BC];
        SetSpad_h07BC(0x1F8003FC);
        func_801F04CC_h07BC();
        func_800ACACC_h07BC(D_80086FB4_h07BC + 0x70);
        ResetSpad_h07BC();
        DrawSync_h07BC(0);
        while (VSync_h07BC(-1) < t + 1) {
        }
        D_800E579A_h07BC = 1;
        VSync_h07BC(0);
        D_801F1B5C_h07BC = 1;
        t = VSync_h07BC(-1);
        ClearImage_h07BC(D_80086FB4_h07BC, 0, 0, 0);
        DrawOTag_h07BC(D_80086FB4_h07BC + 0x406C);
        DrawOTag_h07BC(D_80086FB4_h07BC + 0x408C);
        func_801F03F4_h07BC();
    } while (D_801F1B58_h07BC != 1 || D_801F1B60_h07BC != 0 || D_801F1B68_h07BC[0] != 1 || D_801F1B68_h07BC[1] != 1 || D_801F1B68_h07BC[2] != 1);
    D_800E579A_h07BC = 1;
    D_801F1B5C_h07BC = 0;
    DrawSync_h07BC(0);
    VSync_h07BC(0);
    func_80098720_h07BC();
    D_800E3A12_h07BC = 0;
    func_8003F8C4_h07BC(D_801F1008_h07BC);
    VSync_h07BC(0);
    DrawSync_h07BC(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    ClearImage_h07BC(&r, 0, 0, 0);
    func_8003D504_h07BC(D_801F17F4_h07BC[0]);
    func_8003D504_h07BC(D_801F17F4_h07BC[1]);
    func_8003D504_h07BC(D_801F1018_h07BC);
    for (i = 0; i < 3; i++) {
        if (D_801F1B64_h07BC[i] != 0) {
            func_80095578_h07BC(D_801F1B74_h07BC[i]);
        }
        func_8003D504_h07BC(D_801F1B84_h07BC[i]);
    }
    D_800E39E4_h07BC[0] = x;
    D_8006B3E8_h07BC = 0;
    D_8006B3E4_h07BC = 0x14;
    D_800E39E4_h07BC[1] = y;
    D_800E3A50_h07BC.w5C &= ~1;
    D_800E3A50_h07BC.w5C |= 2;
    func_800D6900_h07BC();
    func_8003CCB0_h07BC();
    func_8003CB78_h07BC(0x1C000, 0);
}
