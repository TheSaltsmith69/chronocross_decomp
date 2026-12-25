#include "common.h"

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); u8 e[0x5C]; u8 d[0x14]; } Ge_hraph;
typedef struct { s32 (*f[16])(); } Fn_hraph;
extern char gResetGraphId_hraph[] asm("gResetGraphId");
extern char gResetGraphFormat_hraph[] asm("gResetGraphFormat");
extern s32 func_80043B28_hraph() asm("printfStub");
extern void gpuMemset_hraph(void *, s32, s32) asm("gpuMemset");
extern s32 ResetCallback_hraph() asm("ResetCallback");
extern s32 GPU_cw_hraph(u32) asm("GPU_cw");
extern s32 _reset_hraph(s32) asm("_reset");
extern Ge_hraph GEnv_hraph asm("GEnv");
extern s32 gVramWidths_hraph[] asm("gVramWidths");
extern s32 gVramHeights_hraph[] asm("gVramHeights");
extern s32 gResetGraphVersion_hraph[] asm("gResetGraphVersion");
extern Fn_hraph *GPU_table_hraph asm("GPU_table");
extern s32 (*GPU_printf_hraph)() asm("GPU_printf");
s32 ResetGraph(s32 mode) {
    switch (mode & 7) {
    case 3:
    case 0:
        func_80043B28_hraph(gResetGraphId_hraph, gResetGraphVersion_hraph, &GEnv_hraph);
    case 5:
        gpuMemset_hraph(&GEnv_hraph, 0, 0x80);
        ResetCallback_hraph();
        GPU_cw_hraph((u32)GPU_table_hraph & 0xFFFFFF);
        GEnv_hraph.type = _reset_hraph(mode);
        GEnv_hraph.q = 1;
        GEnv_hraph.w = gVramWidths_hraph[GEnv_hraph.type];
        GEnv_hraph.h = gVramHeights_hraph[GEnv_hraph.type];
        gpuMemset_hraph(GEnv_hraph.e, -1, 0x5C);
        gpuMemset_hraph(GEnv_hraph.d, -1, 0x14);
        return GEnv_hraph.type;
    default:
        if (GEnv_hraph.level >= 2) {
            GPU_printf_hraph(gResetGraphFormat_hraph, mode);
        }
        return GPU_table_hraph->f[13](1);
    }
}

extern s32 gGraphDebugFormat_hebug asm("gGraphDebugFormat");
extern s32 (*GPU_printf_hebug)(s32 *, u8, u8, u8) asm("GPU_printf");
extern s32 GEnv_debug_hebug asm("GEnv_debug");
u8 SetGraphDebug(u8 arg0) {
    u8 old;
    s32 *p;
    p = &GEnv_debug_hebug;
    old = *(u8 *)&GEnv_debug_hebug;
    *(u8 *)p = arg0;
    if (arg0 & 0xFF) {
        do { } while (0); /* FAKE: steers register choice */
        GPU_printf_hebug(&gGraphDebugFormat_hebug, *p, *((u8 *)&GEnv_debug_hebug - 2), *((u8 *)&GEnv_debug_hebug + 1));
    }
    return old;
}

typedef struct { u8 b0, b1, b2; } Gp_hueue;
typedef struct { void *p[13]; void (*f34)(s32); } Gf_hueue;
extern Gp_hueue GEnv_hueue asm("GEnv");
extern char gGraphQueueFormat_hueue[] asm("gGraphQueueFormat");
extern void (*GPU_printf_hueue)(char *, s32) asm("GPU_printf");
extern Gf_hueue *GPU_table_hueue asm("GPU_table");
extern void DMACallback_hueue(s32, s32) asm("DMACallback");
s32 SetGraphQueue(s32 mode) {
    s32 old = GEnv_hueue.b1;

    if (GEnv_hueue.b2 >= 2) {
        GPU_printf_hueue(gGraphQueueFormat_hueue, mode);
    }
    if (mode != GEnv_hueue.b1) {
        GPU_table_hueue->f34(1);
        GEnv_hueue.b1 = mode;
        DMACallback_hueue(2, 0);
    }
    return old;
}

extern u8 GEnv_debug;
s32 GetGraphDebug(void) {
    return GEnv_debug;
}

extern s32 (*GPU_printf)(s32 *, s32);
typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnvT_b;
extern GEnvT_b GEnv_b asm("GEnv");
extern char gGetGraphDebugFormat_b[] asm("gGetGraphDebugFormat");
extern s32 (*GPU_printf_b)() asm("GPU_printf");
s32 (*DrawSyncCallback(s32 (*func)()))() {
    s32 (*old)();
    if (GEnv_b.level >= 2) {
        GPU_printf_b(gGetGraphDebugFormat_b, func);
    }
    old = GEnv_b.sync;
    GEnv_b.sync = func;
    return old;
}

extern u8 GEnv_debug_b0;
extern u8 GEnv_debug_b0;
extern u8 GEnv_debug_b0;
extern u8 GEnv_debug_b0;

typedef struct { u8 ver, x, lvl, y; } GENV_m;
extern volatile GENV_m GEnv_m asm("GEnv_debug-2");
extern s32 (*GPU_printf_g)(char *, ...) asm("GPU_printf");
typedef struct { void *f[16]; } GPUFN_dm;
extern GPUFN_dm *GPU_table_dm asm("GPU_table");
extern char gDispMaskFormat[];
void gpuMemset(u8 *, s32, s32);
void SetDispMask(s32 mask) {
    if (GEnv_m.lvl >= 2) {
        GPU_printf_g(gDispMaskFormat, mask);
    }
    if (mask == 0) {
        gpuMemset((u8 *)&GEnv_m + 0x6C, -1, 0x14);
    }
    ((void (*)(u32))GPU_table_dm->f[4])(mask ? 0x03000000 : 0x03000001);
}

typedef struct { void *f[16]; } GPUFN_D;
extern GPUFN_D *GPU_table_D asm("GPU_table");
extern u8 GEnv_debug;
extern s32 (*GPU_printf_D)(char *, ...) asm("GPU_printf");
extern char gDrawSyncFormat[];
s32 DrawSync(s32 mode) {
    if (GEnv_debug >= 2) {
        GPU_printf_D(gDrawSyncFormat, mode);
    }
    return ((s32 (*)(s32))GPU_table_D->f[15])(mode);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnvT_h2018;
typedef struct { s32 (*f[16])(); } GFn_h2018;
typedef struct { s16 x, y, w, h; } Rct4_h2018;
extern GEnvT_h2018 GEnv_h2018 asm("GEnv");
extern char gBadRectFormat_h2018[] asm("gBadRectFormat");
extern char gRectNameFormat_h2018[] asm("gRectNameFormat");
extern char gRectFormat_h2018[] asm("gRectFormat");
extern s32 (*GPU_printf_h2018)() asm("GPU_printf");
void checkRECT(char *s, Rct4_h2018 *r) {
    switch (GEnv_h2018.level) {
    case 1:
        if (r->w > GEnv_h2018.w || r->w + r->x > GEnv_h2018.w || r->y > GEnv_h2018.h || r->y + r->h > GEnv_h2018.h || r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            GPU_printf_h2018(gBadRectFormat_h2018, s);
            GPU_printf_h2018(gRectFormat_h2018, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        GPU_printf_h2018(gRectNameFormat_h2018, s);
        GPU_printf_h2018(gRectFormat_h2018, r->x, r->y, r->w, r->h);
        break;
    }
}

typedef struct { void *f[16]; } GPUFN_C;
extern GPUFN_C *GPU_table_C asm("GPU_table");
extern char gClearImageName[];
void checkRECT_C(char *, void *) asm("checkRECT");
s32 ClearImage(void *rect, u8 r, u8 g, u8 b) {
    checkRECT_C(gClearImageName, rect);
    return ((s32 (*)(void *, void *, s32, u32))GPU_table_C->f[2])(GPU_table_C->f[3], rect, 8,
                                                                    (b << 16) | (g << 8) | r);
}

typedef struct { void *f[16]; } GPUFN_C2;
extern GPUFN_C2 *GPU_table_C2 asm("GPU_table");
extern char gClearImage2Name[];
void checkRECT_C2(char *, void *) asm("checkRECT");
s32 ClearImage2(void *rect, u8 r, u8 g, u8 b) {
    checkRECT_C2(gClearImage2Name, rect);
    return ((s32 (*)(void *, void *, s32, u32))GPU_table_C2->f[2])(GPU_table_C2->f[3], rect, 8,
                                                                     0x80000000 | (b << 16) | (g << 8) | r);
}

typedef struct { void *f[16]; } GPUFN_L;
extern GPUFN_L *GPU_table_L asm("GPU_table");
extern char gLoadImageName[];
void checkRECT_L(char *, void *) asm("checkRECT");
s32 LoadImage(void *rect, u32 *p) {
    checkRECT_L(gLoadImageName, rect);
    return ((s32 (*)(void *, void *, s32, u32 *))GPU_table_L->f[2])(GPU_table_L->f[8], rect, 8, p);
}

typedef struct { void *f[16]; } GPUFN_S;
extern GPUFN_S *GPU_table_S asm("GPU_table");
extern char gStoreImageName[];
void checkRECT_S(char *, void *) asm("checkRECT");
s32 StoreImage(void *rect, u32 *p) {
    checkRECT_S(gStoreImageName, rect);
    return ((s32 (*)(void *, void *, s32, u32 *))GPU_table_S->f[2])(GPU_table_S->f[7], rect, 8, p);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnvT_hmage;
typedef struct { s32 (*f[16])(); } GFn_hmage;
typedef struct { s16 x, y, w, h; } Rct4_hmage;
extern char gMoveImageName_hmage[] asm("gMoveImageName");
extern void checkRECT_hmage(char *, Rct4_hmage *) asm("checkRECT");
extern s32 gMovePacket_hmage[] asm("gMovePacket");
extern GFn_hmage *GPU_table_hmage asm("GPU_table");
s32 MoveImage(Rct4_hmage *r, s32 x, s32 y) {
    checkRECT_hmage(gMoveImageName_hmage, r);
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    gMovePacket_hmage[0] = *(s32 *)&r->x;
    gMovePacket_hmage[1] = (y << 16) | (x & 0xFFFF);
    gMovePacket_hmage[2] = *(s32 *)&r->w;
    return GPU_table_hmage->f[2](GPU_table_hmage->f[6], &gMovePacket_hmage[-2], 0x14, 0);
}

typedef struct { unsigned addr : 24; unsigned len : 8; } TAG_c;
typedef struct { void *f[16]; } GPUFN_T;
extern u8 GEnv_debug;
extern s32 (*GPU_printf_T)(char *, ...) asm("GPU_printf");
extern char gClearOTagFormat[];
extern u32 gOtLast;
extern u8 gOtEnd[];
u32 *ClearOTag(u32 *ot, s32 n) {
    u32 *t;
    if (GEnv_debug >= 2) {
        GPU_printf_T(gClearOTagFormat, ot, n);
    }
    while (--n) {
        ((TAG_c *)ot)->len = 0;
        ((TAG_c *)ot)->addr = (u32)(ot + 1);
        ot++;
    }
    t = &gOtLast;
    *t = ((u32)gOtEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

typedef struct { void *f[16]; } GPUFN_R;
extern GPUFN_R *GPU_table_R asm("GPU_table");
extern u8 GEnv_debug;
extern s32 (*GPU_printf_R)(char *, ...) asm("GPU_printf");
extern char gClearOTagRFormat[];
extern u32 gOtLast;
extern u8 gOtEnd[];
u32 *ClearOTagR(u32 *ot, s32 n) {
    u32 *t;
    if (GEnv_debug >= 2) {
        GPU_printf_R(gClearOTagRFormat, ot, n);
    }
    ((void (*)(u32 *, s32))GPU_table_R->f[11])(ot, n);
    t = &gOtLast;
    *t = ((u32)gOtEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

typedef struct { void (*f[16])(); } GPUFN_d;
extern GPUFN_d *GPU_table_d asm("GPU_table");
void DrawPrim(u8 *p) {
    s32 n = p[3];
    GPU_table_d->f[15](0);
    GPU_table_d->f[5](p + 4, n);
}

typedef struct { void *f[16]; } GPUFN_O;
extern GPUFN_O *GPU_table_O asm("GPU_table");
extern u8 GEnv_debug;
extern s32 (*GPU_printf_O)(char *, ...) asm("GPU_printf");
extern char gDrawOTagFormat[];
void DrawOTag(u32 *ot) {
    if (GEnv_debug >= 2) {
        GPU_printf_O(gDrawOTagFormat, ot);
    }
    ((void (*)(void *, u32 *, s32, s32))GPU_table_O->f[2])(GPU_table_O->f[6], ot, 0, 0);
}

typedef struct { u8 ver, x, lvl, y; } GENV_p;
extern volatile GENV_p GEnv_p asm("GEnv_debug-2");
extern s32 (*GPU_printf_g)(char *, ...) asm("GPU_printf");
typedef struct { void *f[16]; } GPUFN_pd;
extern GPUFN_pd *GPU_table_pd asm("GPU_table");
extern char gPutDrawEnvFormat[];
void SetDrawEnv2_p(void *, void *) asm("SetDrawEnv2");
void *memcpy(void *, void *, s32);
u8 *PutDrawEnv(u8 *env) {
    GPUFN_pd *g;
    if (GEnv_p.lvl >= 2) {
        GPU_printf_g(gPutDrawEnvFormat, env);
    }
    SetDrawEnv2_p(env + 0x1C, env);
    g = GPU_table_pd;
    *(u32 *)(env + 0x1C) |= 0xFFFFFF;
    ((void (*)(void *, void *, s32, s32))g->f[2])(g->f[6], env + 0x1C, 0x40, 0);
    memcpy((u8 *)&GEnv_p + 0x10, env, 0x5C);
    return env;
}

typedef struct { u8 ver, x, lvl, y; } GENV_o;
extern volatile GENV_o GEnv_o asm("GEnv_debug-2");
extern s32 (*GPU_printf_g)(char *, ...) asm("GPU_printf");
typedef struct { void *f[16]; } GPUFN_od;
extern GPUFN_od *GPU_table_od asm("GPU_table");
extern char gDrawOTagEnvFormat[];
void SetDrawEnv2_o(void *, void *) asm("SetDrawEnv2");
void *memcpy(void *, void *, s32);
void DrawOTagEnv(u32 *ot, u8 *env) {
    GPUFN_od *g;
    if (GEnv_o.lvl >= 2) {
        GPU_printf_g(gDrawOTagEnvFormat, ot, env);
    }
    SetDrawEnv2_o(env + 0x1C, env);
    g = GPU_table_od;
    *(u32 *)(env + 0x1C) = (*(u32 *)(env + 0x1C) & 0xFF000000) | ((u32)ot & 0xFFFFFF);
    ((void (*)(void *, void *, s32, s32))g->f[2])(g->f[6], env + 0x1C, 0x40, 0);
    memcpy((u8 *)&GEnv_o + 0x10, env, 0x5C);
}

extern u8 GEnv_draw[];
void *memcpy(void *, void *, s32);
void *GetDrawEnv(void *env) {
    memcpy(env, GEnv_draw, 0x5C);
    return env;
}

typedef struct { s16 x, y, w, h; } Rc4_hpEnv;
typedef struct { Rc4_hpEnv disp, screen; u8 isinter, isrgb24, pad0, pad1; } Dsp_hpEnv;
typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); u8 draw[0x5C]; Rc4_hpEnv disp, screen; s32 isinter; } Ge_hpEnv;
typedef struct { s32 w0, w4, w8, wC; s32 (*ctl)(u32); } Gt_hpEnv;
typedef struct { u16 a, b; } Hr_hpEnv;
#define CLP_hpEnv(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
extern volatile Ge_hpEnv GEnv_hpEnv asm("GEnv");
extern u8 GEnv_reverse_hpEnv asm("GEnv_reverse");
extern Gt_hpEnv *GPU_table_hpEnv asm("GPU_table");
extern void (*GPU_printf_hpEnv)() asm("GPU_printf");
extern Hr_hpEnv gScreenRanges_hpEnv[2][5] asm("gScreenRanges");
extern u8 gDotClocks_hpEnv[] asm("gDotClocks");
extern char gPutDispEnvFormat_hpEnv[] asm("gPutDispEnvFormat");
extern s32 GetVideoMode_hpEnv(void) asm("GetVideoMode");
extern void *memcpy_hpEnv(void *, void *, s32) asm("memcpy");
Dsp_hpEnv *PutDispEnv(Dsp_hpEnv *env) {
    s32 mode = 0x08000000;
    volatile Rc4_hpEnv *p;
    s32 t;
    s32 y0, y1, x0, x1, i, h, w;

    if (GEnv_hpEnv.level > 1) {
        GPU_printf_hpEnv(gPutDispEnvFormat_hpEnv, env);
    }
    GPU_table_hpEnv->ctl(((env->disp.y & 0x3FF) << 10) | ({ s32 t = (env->disp.x & 0x3FF) | 0x05000000; t; }));
    if (GEnv_hpEnv.isinter != *(s32 *)&env->isinter || (p = &GEnv_hpEnv.disp, p->x != env->disp.x || p->y != env->disp.y || p->w != env->disp.w || p->h != env->disp.h)) {
        env->pad0 = GetVideoMode_hpEnv();
        if (env->pad0 == 1) {
            mode |= 8;
        }
        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (GEnv_reverse_hpEnv) {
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
        GPU_table_hpEnv->ctl(mode);
        env->pad0 = 8;
    }
    if ((p = &GEnv_hpEnv.screen, p->x != env->screen.x || p->y != env->screen.y || p->w != env->screen.w || p->h != env->screen.h) || env->pad0 == 8) {
        env->pad0 = GetVideoMode_hpEnv();
        h = env->screen.y;
        y0 = env->pad0 ? h + 0x13 : h + 0x10;
        y1 = y0 + (env->screen.h ? env->screen.h : 0xF0);
        i = env->disp.w <= 280 ? 0 : env->disp.w <= 352 ? 1 : env->disp.w <= 400 ? 2 : env->disp.w <= 560 ? 3 : 4;
        x0 = gScreenRanges_hpEnv[env->pad0][i].a + env->screen.x * gDotClocks_hpEnv[i];
        w = gScreenRanges_hpEnv[env->pad0][i].b - gScreenRanges_hpEnv[env->pad0][i].a;
        x1 = x0 + (env->screen.w == 0 ? w : (w * env->screen.w) >> 8);
        if (env->pad0) {
            x0 = CLP_hpEnv(x0, 0x21C, 0xC94);
            x1 = CLP_hpEnv(x1, x0 + gDotClocks_hpEnv[i] * 4, 0xCBC);
            y0 = CLP_hpEnv(y0, 0x13, 0x12F);
            y1 = CLP_hpEnv(y1, y0 + 2, 0x131);
        } else {
            x0 = CLP_hpEnv(x0, 0x1F4, 0xCB2);
            x1 = CLP_hpEnv(x1, x0 + gDotClocks_hpEnv[i] * 4, 0xCDA);
            y0 = CLP_hpEnv(y0, 0x10, 0x101);
            y1 = CLP_hpEnv(y1, y0 + 2, 0x102);
        }
        GPU_table_hpEnv->ctl(((x1 & 0xFFF) << 12) | ({ s32 t = (x0 & 0xFFF) | 0x06000000; t; }));
        GPU_table_hpEnv->ctl(((y1 & 0x3FF) << 10) | ({ s32 t = (y0 & 0x3FF) | 0x07000000; t; }));
    }
    memcpy_hpEnv((void *)&GEnv_hpEnv.disp, env, sizeof(Dsp_hpEnv));
    return env;
}

extern u8 GEnv_disp[];
void *GetDispEnv(void *env) {
    memcpy(env, GEnv_disp, 0x14);
    return env;
}

typedef struct { u8 pad[0x38]; u32 (*status)(void); } GpuFuncs;
extern GpuFuncs *GPU_table;
u32 GetODE(void) {
    return GPU_table->status() >> 31;
}

typedef struct { s16 x, y, w, h; } RECT_da;
u32 get_cs_a(s32, s32) asm("get_cs");
u32 get_ce_a(s32, s32) asm("get_ce");
void SetDrawArea(u32 *p, RECT_da *r) {
    ((u8 *)p)[3] = 2;
    p[1] = get_cs_a(r->x, r->y);
    p[2] = get_ce_a((s16)(r->x + r->w - 1), (s16)(r->y + r->h - 1));
}

u32 get_ofs_s(s32, s32) asm("get_ofs");
void SetDrawOffset(u8 *p, s16 *ofs) {
    p[3] = 2;
    *(u32 *)(p + 4) = get_ofs_s(ofs[0], ofs[1]);
    *(u32 *)(p + 8) = 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_hwEnv;
typedef struct { s16 x, y, w, h; } Rc4_hwEnv;
typedef struct { Rc4_hwEnv clip; s16 ofs[2]; Rc4_hwEnv tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_hwEnv;
extern Ge_hwEnv GEnv_hwEnv asm("GEnv");
extern u32 get_cs_hwEnv(s32, s32) asm("get_cs");
extern u32 get_ce_hwEnv(s32, s32) asm("get_ce");
extern u32 get_ofs_hwEnv(s32, s32) asm("get_ofs");
extern u32 get_mode_hwEnv(s32, s32, s32) asm("get_mode");
extern u32 get_tw_hwEnv(Rc4_hwEnv *) asm("get_tw");
void SetDrawEnv(u32 *p0, Den_hwEnv *e) {
    Rc4_hwEnv r;
    s32 n;
    u32 *p = p0;
    p[1] = get_cs_hwEnv(e->clip.x, e->clip.y);
    p[2] = get_ce_hwEnv((s16)(e->clip.w + e->clip.x - 1), (s16)(e->clip.y + e->clip.h - 1));
    p[3] = get_ofs_hwEnv(e->ofs[0], e->ofs[1]);
    p[4] = get_mode_hwEnv(e->dfe, e->dtd, e->tpage);
    p[5] = get_tw_hwEnv(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->isbg) {
        r.x = e->clip.x;
        r.y = e->clip.y;
        r.w = e->clip.w;
        r.h = e->clip.h;
        r.w = r.w < 0 ? 0 : r.w > GEnv_hwEnv.w - 1 ? GEnv_hwEnv.w - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > GEnv_hwEnv.h - 1 ? GEnv_hwEnv.h - 1 : r.h;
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
extern Ge_h2FF4 GEnv_h2FF4 asm("GEnv");
extern u32 get_cs_h2FF4(s32, s32) asm("get_cs");
extern u32 get_ce_h2FF4(s32, s32) asm("get_ce");
extern u32 get_ofs_h2FF4(s32, s32) asm("get_ofs");
extern u32 get_mode_h2FF4(s32, s32, s32) asm("get_mode");
extern u32 get_tw_h2FF4(Rc4_h2FF4 *) asm("get_tw");
void SetDrawEnv2(u32 *p0, Den_h2FF4 *e) {
    Rc4_h2FF4 r;
    s32 n;
    u32 *p = p0;
    p[1] = get_cs_h2FF4(e->clip.x, e->clip.y);
    p[2] = get_ce_h2FF4((s16)(e->clip.w + e->clip.x - 1), (s16)(e->clip.y + e->clip.h - 1));
    p[3] = get_ofs_h2FF4(e->ofs[0], e->ofs[1]);
    p[4] = get_mode_h2FF4(e->dfe, e->dtd, e->tpage);
    p[5] = get_tw_h2FF4(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->isbg) {
        r.x = e->clip.x;
        r.y = e->clip.y;
        r.w = e->clip.w;
        r.h = e->clip.h;
        r.w = r.w < 0 ? 0 : r.w > GEnv_h2FF4.w - 1 ? GEnv_h2FF4.w - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > GEnv_h2FF4.h - 1 ? GEnv_h2FF4.h - 1 : r.h;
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
u32 get_mode(s32 dfe, s32 dtd, s32 tpage) {
    return (dtd ? 0xe1000200 : 0xe1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnvT_h3284;
typedef struct { s32 (*f[16])(); } GFn_h3284;
typedef struct { s16 x, y, w, h; } Rct4_h3284;
extern GEnvT_h3284 GEnv_h3284 asm("GEnv");
u32 get_cs(s16 x, s16 y) {
    x = x < 0 ? 0 : x > GEnv_h3284.w - 1 ? GEnv_h3284.w - 1 : x;
    y = y < 0 ? 0 : y > GEnv_h3284.h - 1 ? GEnv_h3284.h - 1 : y;
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } GEnvT_h331C;
typedef struct { s32 (*f[16])(); } GFn_h331C;
typedef struct { s16 x, y, w, h; } Rct4_h331C;
extern GEnvT_h331C GEnv_h331C asm("GEnv");
u32 get_ce(s16 x, s16 y) {
    x = x < 0 ? 0 : x > GEnv_h331C.w - 1 ? GEnv_h331C.w - 1 : x;
    y = y < 0 ? 0 : y > GEnv_h331C.h - 1 ? GEnv_h331C.h - 1 : y;
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

u32 get_ofs(u16 x, u16 y) {
    return 0xe5000000 | ((y & 0x7ff) << 11) | (x & 0x7ff);
}

typedef struct { s16 x, y, w, h; } RECT_gt;
u32 get_tw(RECT_gt *tw) {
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

extern volatile u32 *gpuStatusReg;
u32 _status(void) {
    return *gpuStatusReg;
}

extern volatile u32 *gGpuDpcr_t asm("gGpuDpcr");
extern volatile u32 *gOtDmaChcr_t asm("gOtDmaChcr");
extern volatile u32 *gOtDmaMadr_t asm("gOtDmaMadr");
extern volatile u32 *gOtDmaBcr_t asm("gOtDmaBcr");
void gpuSetAlarm(void);
s32 gpuGetAlarm(void);
extern volatile u32 *gGpuDpcr_b asm("gGpuDpcr");
extern volatile u32 *gOtDmaChcr_b asm("gOtDmaChcr");
extern volatile u32 *gOtDmaMadr_b asm("gOtDmaMadr");
extern volatile u32 *gOtDmaBcr_b asm("gOtDmaBcr");
extern void gpuSetAlarm_b(void) asm("gpuSetAlarm");
extern s32 gpuGetAlarm_b(void) asm("gpuGetAlarm");
s32 _otc(u32 *a, s32 n0) {
    s32 n = n0;
    *gGpuDpcr_b |= 0x08000000;
    *gOtDmaChcr_b = 0;
    *gOtDmaMadr_b = (u32)&a[n - 1];
    *gOtDmaBcr_b = n;
    *gOtDmaChcr_b = 0x11000002;
    gpuSetAlarm_b();
    while (*gOtDmaChcr_b & 0x01000000) {
        if (gpuGetAlarm_b()) {
            return -1;
        }
    }
    return n;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h3548;
typedef struct { s16 x, y, w, h; } Rc4_h3548;
typedef struct { Rc4_h3548 clip; s16 ofs[2]; Rc4_h3548 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3548;
extern Ge_h3548 GEnv_h3548 asm("GEnv");
extern volatile u32 *gGpuData_h3548 asm("gGpuData");
extern volatile u32 *gpuStatusReg_h3548 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h3548 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_h3548 asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_h3548 asm("gGpuDmaChcr");
extern s32 gpuGetAlarm_h3548() asm("gpuGetAlarm");
extern void gpuSetAlarm_h3548() asm("gpuSetAlarm");
extern u32 gClearPacket_h3548[] asm("gClearPacket");
extern u32 gClearPacketEnd_h3548[] asm("gClearPacketEnd");
extern u32 _param_h3548(u32) asm("_param");
extern void _cwc_h3548(u32 *) asm("_cwc");
s32 _clr(Rc4_h3548 *r, u32 c) {
    r->w = r->w < 0 ? 0 : r->w > GEnv_h3548.w - 1 ? GEnv_h3548.w - 1 : r->w;
    r->h = r->h < 0 ? 0 : r->h > GEnv_h3548.h - 1 ? GEnv_h3548.h - 1 : r->h;
    if ((r->x & 0x3F) || (r->w & 0x3F)) {
        gClearPacket_h3548[0] = ((u32)gClearPacketEnd_h3548 & 0xFFFFFF) | 0x08000000;
        gClearPacket_h3548[1] = 0xE3000000;
        gClearPacket_h3548[2] = 0xE4FFFFFF;
        gClearPacket_h3548[3] = 0xE5000000;
        gClearPacket_h3548[4] = 0xE6000000;
        gClearPacket_h3548[5] = 0xE1000000 | (*gpuStatusReg_h3548 & 0x7FF) | ((c >> 31) << 10);
        gClearPacket_h3548[6] = 0x60000000 | (c & 0xFFFFFF);
        gClearPacket_h3548[7] = *(u32 *)&r->x;
        gClearPacket_h3548[8] = *(u32 *)&r->w;
        gClearPacketEnd_h3548[0] = 0x03FFFFFF;
        gClearPacketEnd_h3548[1] = 0xE3000000 | _param_h3548(3);
        gClearPacketEnd_h3548[2] = 0xE4000000 | _param_h3548(4);
        gClearPacketEnd_h3548[3] = 0xE5000000 | _param_h3548(5);
    } else {
        gClearPacket_h3548[0] = 0x05FFFFFF;
        gClearPacket_h3548[1] = 0xE6000000;
        gClearPacket_h3548[2] = 0xE1000000 | (*gpuStatusReg_h3548 & 0x7FF) | ((c >> 31) << 10);
        gClearPacket_h3548[3] = 0x02000000 | (c & 0xFFFFFF);
        gClearPacket_h3548[4] = *(u32 *)&r->x;
        gClearPacket_h3548[5] = *(u32 *)&r->w;
    }
    _cwc_h3548(gClearPacket_h3548);
    return 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h3778;
typedef struct { s16 x, y, w, h; } Rc4_h3778;
typedef struct { Rc4_h3778 clip; s16 ofs[2]; Rc4_h3778 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3778;
extern Ge_h3778 GEnv_h3778 asm("GEnv");
extern volatile u32 *gGpuData_h3778 asm("gGpuData");
extern volatile u32 *gpuStatusReg_h3778 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h3778 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_h3778 asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_h3778 asm("gGpuDmaChcr");
extern s32 gpuGetAlarm_h3778() asm("gpuGetAlarm");
extern void gpuSetAlarm_h3778() asm("gpuSetAlarm");
s32 _dws(Rc4_h3778 *r, u32 *p) {
    s32 n, dma, m;
    s32 f = 0;
    gpuSetAlarm_h3778();
    r->w = r->w < 0 ? 0 : r->w > GEnv_h3778.w ? GEnv_h3778.w : r->w;
    r->h = r->h < 0 ? 0 : r->h > GEnv_h3778.h ? GEnv_h3778.h : r->h;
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
    while (!(*gpuStatusReg_h3778 & 0x04000000)) {
        if (gpuGetAlarm_h3778()) {
            return -1;
        }
    }
    *gpuStatusReg_h3778 = 0x04000000;
    *gGpuData_h3778 = 0x01000000;
    *gGpuData_h3778 = f ? 0xB0000000 : 0xA0000000;
    *gGpuData_h3778 = *(u32 *)&r->x;
    *gGpuData_h3778 = *(u32 *)&r->w;
    for (n--; n != -1; n--) {
        *gGpuData_h3778 = *p++;
    }
    if (dma) {
        *gpuStatusReg_h3778 = 0x04000002;
        *gGpuDmaMadr_h3778 = (u32)p;
        *gGpuDmaBcr_h3778 = (dma << 16) | 0x10;
        *gGpuDmaChcr_h3778 = 0x01000201;
    }
    return 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_h39B4;
typedef struct { s16 x, y, w, h; } Rc4_h39B4;
typedef struct { Rc4_h39B4 clip; s16 ofs[2]; Rc4_h39B4 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h39B4;
extern Ge_h39B4 GEnv_h39B4 asm("GEnv");
extern volatile u32 *gGpuData_h39B4 asm("gGpuData");
extern volatile u32 *gpuStatusReg_h39B4 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h39B4 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_h39B4 asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_h39B4 asm("gGpuDmaChcr");
extern s32 gpuGetAlarm_h39B4() asm("gpuGetAlarm");
extern void gpuSetAlarm_h39B4() asm("gpuSetAlarm");
s32 _drs(Rc4_h39B4 *r, u32 *p) {
    s32 n, dma, m;

    gpuSetAlarm_h39B4();
    r->w = r->w < 0 ? 0 : r->w > GEnv_h39B4.w ? GEnv_h39B4.w : r->w;
    r->h = r->h < 0 ? 0 : r->h > GEnv_h39B4.h ? GEnv_h39B4.h : r->h;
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
    while (!(*gpuStatusReg_h39B4 & 0x04000000)) {
        if (gpuGetAlarm_h39B4()) {
            return -1;
        }
    }
    *gpuStatusReg_h39B4 = 0x04000000;
    *gGpuData_h39B4 = 0x01000000;
    *gGpuData_h39B4 = 0xC0000000;
    *gGpuData_h39B4 = *(u32 *)&r->x;
    *gGpuData_h39B4 = *(u32 *)&r->w;
    while (!(*gpuStatusReg_h39B4 & 0x08000000)) {
        if (gpuGetAlarm_h39B4()) {
            return -1;
        }
    }
    for (n--; n != -1; n--) {
        *p++ = *gGpuData_h39B4;
    }
    if (dma) {
        *gpuStatusReg_h39B4 = 0x04000003;
        *gGpuDmaMadr_h39B4 = (u32)p;
        *gGpuDmaBcr_h39B4 = (dma << 16) | 0x10;
        *gGpuDmaChcr_h39B4 = 0x01000200;
    }
    return 0;
}

extern u8 gGpuControlCopy[];
void _ctl(u32 x) {
    *gpuStatusReg = x;
    gGpuControlCopy[x >> 24] = x;
}

u8 _getctl(s32 arg0) {
    return gGpuControlCopy[arg0];
}

extern s32 *gGpuData_w asm("gGpuData");
s32 _cwb(s32 *src, s32 n) {
    s32 v;
    s32 i;
    s32 *p;

    p = src;
    i = n - 1;
    *gpuStatusReg = 0x04000000;
    if (n != 0) {
        do {
            v = *p;
            p += 1;
            i -= 1;
            *gGpuData_w = v;
        } while (i != -1);
    }
    return 0;
}

extern volatile u32 *gpuStatusReg_r asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_r asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_r asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_r asm("gGpuDmaChcr");
void _cwc(u32 x) {
    *gpuStatusReg_r = 0x04000002;
    *gGpuDmaMadr_r = x;
    *gGpuDmaBcr_r = 0;
    *gGpuDmaChcr_r = 0x01000401;
}

extern volatile u32 *gpuStatusReg_f asm("gpuStatusReg");
extern volatile u32 *gGpuData;
u32 _param(u32 x) {
    *gpuStatusReg_f = x | 0x10000000;
    return *gGpuData & 0xFFFFFF;
}

void _addque2(s32, s32, s32, s32);
void _addque(s32 a, s32 b, s32 c) {
    _addque2(a, b, 0, c);
}

typedef struct { u8 type, q, level, rev; s16 w, h; volatile s32 res; s32 (*sync)(); } Ge_h3D48;
typedef struct { s16 x, y, w, h; } Rc4_h3D48;
typedef struct { Rc4_h3D48 clip; s16 ofs[2]; Rc4_h3D48 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3D48;
typedef struct { s32 (*func)(); u32 arg1, arg2, data[21]; } Qi_h3D48;
extern Ge_h3D48 GEnv_h3D48 asm("GEnv");
extern volatile u32 *gGpuData_h3D48 asm("gGpuData");
extern volatile u32 *gpuStatusReg_h3D48 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h3D48 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_h3D48 asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_h3D48 asm("gGpuDmaChcr");
extern s32 gpuGetAlarm_h3D48() asm("gpuGetAlarm");
extern void gpuSetAlarm_h3D48() asm("gpuSetAlarm");
extern volatile s32 _qin_h3D48 asm("_qin");
extern volatile s32 _qout_h3D48 asm("_qout");
extern s32 gAddqueMask_h3D48 asm("gAddqueMask");
extern s32 gExequeMask_h3D48 asm("gExequeMask");
extern s32 SetIntrMask_h3D48(s32) asm("SetIntrMask");
extern void DMACallback_h3D48(s32, void *) asm("DMACallback");
extern volatile Qi_h3D48 gGpuQueue_h3D48[] asm("gGpuQueue");
extern s32 _exeque_h3D48() asm("_exeque");
extern s32 _addque2_h3D48(s32 (*f)(), u32 *p, s32 n, u32 arg) asm("_addque2");
s32 _addque2_h3D48(s32 (*f)(), u32 *p, s32 n, u32 arg) {
    s32 i;
    gpuSetAlarm_h3D48();
    while (((_qin_h3D48 + 1) & 0x3F) == _qout_h3D48) {
        if (gpuGetAlarm_h3D48()) {
            return -1;
        }
        _exeque_h3D48();
    }
    gAddqueMask_h3D48 = SetIntrMask_h3D48(0);
    GEnv_h3D48.res = 1;
    if (GEnv_h3D48.q == 0 || (_qin_h3D48 == _qout_h3D48 && !(*gGpuDmaChcr_h3D48 & 0x01000000) && GEnv_h3D48.sync == 0)) {
        while (!(*gpuStatusReg_h3D48 & 0x04000000)) {
        }
        f(p, arg);
        SetIntrMask_h3D48(gAddqueMask_h3D48);
        return 0;
    }
    DMACallback_h3D48(2, _exeque_h3D48);
    if (n) {
        for (i = 0; i < n / 4; i++) {
            gGpuQueue_h3D48[_qin_h3D48].data[i] = p[i];
        }
        gGpuQueue_h3D48[_qin_h3D48].arg1 = (u32)gGpuQueue_h3D48[_qin_h3D48].data;
    } else {
        gGpuQueue_h3D48[_qin_h3D48].arg1 = (u32)p;
    }
    gGpuQueue_h3D48[_qin_h3D48].arg2 = arg;
    gGpuQueue_h3D48[_qin_h3D48].func = f;
    _qin_h3D48 = (_qin_h3D48 + 1) & 0x3F;
    SetIntrMask_h3D48(gAddqueMask_h3D48);
    _exeque_h3D48();
    return (_qin_h3D48 - _qout_h3D48) & 0x3F;
}

typedef struct { u8 type, q, level, rev; s16 w, h; volatile s32 res; s32 (*sync)(); } Ge_h3FF8;
typedef struct { s16 x, y, w, h; } Rc4_h3FF8;
typedef struct { Rc4_h3FF8 clip; s16 ofs[2]; Rc4_h3FF8 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_h3FF8;
typedef struct { s32 (*func)(); u32 arg1, arg2, data[21]; } Qi_h3FF8;
extern Ge_h3FF8 GEnv_h3FF8 asm("GEnv");
extern volatile u32 *gGpuData_h3FF8 asm("gGpuData");
extern volatile u32 *gpuStatusReg_h3FF8 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h3FF8 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_h3FF8 asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_h3FF8 asm("gGpuDmaChcr");
extern s32 gpuGetAlarm_h3FF8() asm("gpuGetAlarm");
extern void gpuSetAlarm_h3FF8() asm("gpuSetAlarm");
extern volatile s32 _qin_h3FF8 asm("_qin");
extern volatile s32 _qout_h3FF8 asm("_qout");
extern s32 gAddqueMask_h3FF8 asm("gAddqueMask");
extern s32 gExequeMask_h3FF8 asm("gExequeMask");
extern s32 SetIntrMask_h3FF8(s32) asm("SetIntrMask");
extern void DMACallback_h3FF8(s32, void *) asm("DMACallback");
extern volatile Qi_h3FF8 gGpuQueue_h3FF8[] asm("gGpuQueue");
extern s32 _exeque_h3FF8(void) asm("_exeque");
s32 _exeque_h3FF8(void) {
    if (*gGpuDmaChcr_h3FF8 & 0x01000000) {
        return 1;
    }
    gExequeMask_h3FF8 = SetIntrMask_h3FF8(0);
    while (_qin_h3FF8 != _qout_h3FF8 && !(*gGpuDmaChcr_h3FF8 & 0x01000000)) {
        if (((_qout_h3FF8 + 1) & 0x3F) == _qin_h3FF8 && GEnv_h3FF8.sync == 0) {
            DMACallback_h3FF8(2, 0);
        }
        while (!(*gpuStatusReg_h3FF8 & 0x04000000)) {
        }
        gGpuQueue_h3FF8[_qout_h3FF8].func(gGpuQueue_h3FF8[_qout_h3FF8].arg1, gGpuQueue_h3FF8[_qout_h3FF8].arg2);
        _qout_h3FF8 = (_qout_h3FF8 + 1) & 0x3F;
    }
    SetIntrMask_h3FF8(gExequeMask_h3FF8);
    if (_qin_h3FF8 == _qout_h3FF8 && !(*gGpuDmaChcr_h3FF8 & 0x01000000) && GEnv_h3FF8.res && GEnv_h3FF8.sync) {
        GEnv_h3FF8.res = 0;
        GEnv_h3FF8.sync();
    }
    return (_qin_h3FF8 - _qout_h3FF8) & 0x3F;
}

extern volatile u32 *gpuStatusReg_h4258 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h4258 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaChcr_h4258 asm("gGpuDmaChcr");
extern volatile u32 *gGpuDpcr_h4258 asm("gGpuDpcr");
extern volatile s32 _qin_h4258 asm("_qin");
extern volatile s32 _qout_h4258 asm("_qout");
extern s32 gGpuResetMask_h4258 asm("gGpuResetMask");
extern s32 gGpuAlarmTime_h4258 asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_h4258 asm("gGpuAlarmCount");
extern s32 SetIntrMask_h4258(s32) asm("SetIntrMask");
extern s32 VSync_h4258(s32) asm("VSync");
extern void gpuMemset_h4258(void *, s32, s32) asm("gpuMemset");
extern s32 _version_h4258(s32) asm("_version");
extern s32 _exeque_h4258() asm("_exeque");
extern void gpuSetAlarm_h4258() asm("gpuSetAlarm");
extern s32 gpuGetAlarm_h4258() asm("gpuGetAlarm");
extern s32 gGpuControlCopy_h4258[] asm("gGpuControlCopy");
extern s32 gGpuQueue_h4258[] asm("gGpuQueue");
extern char gGpuTimeoutFormat_h4258[] asm("gGpuTimeoutFormat");
extern s32 printfStub_h4258() asm("printfStub");
s32 _reset(s32 mode) {
    gGpuResetMask_h4258 = SetIntrMask_h4258(0);
    _qin_h4258 = _qout_h4258 = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *gGpuDmaChcr_h4258 = 0x401;
        *gGpuDpcr_h4258 |= 0x800;
        *gpuStatusReg_h4258 = 0;
        gpuMemset_h4258(gGpuControlCopy_h4258, 0, 0x100);
        gpuMemset_h4258(gGpuQueue_h4258, 0, 0x1800);
        break;
    case 1:
    case 3:
        *gGpuDmaChcr_h4258 = 0x401;
        *gGpuDpcr_h4258 |= 0x800;
        *gpuStatusReg_h4258 = 0x02000000;
        *gpuStatusReg_h4258 = 0x01000000;
        break;
    }
    SetIntrMask_h4258(gGpuResetMask_h4258);
    if (mode & 7) {
        return 0;
    }
    return _version_h4258(mode);
}

extern volatile u32 *gpuStatusReg_h43A8 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h43A8 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaChcr_h43A8 asm("gGpuDmaChcr");
extern volatile u32 *gGpuDpcr_h43A8 asm("gGpuDpcr");
extern volatile s32 _qin_h43A8 asm("_qin");
extern volatile s32 _qout_h43A8 asm("_qout");
extern s32 gGpuResetMask_h43A8 asm("gGpuResetMask");
extern s32 gGpuAlarmTime_h43A8 asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_h43A8 asm("gGpuAlarmCount");
extern s32 SetIntrMask_h43A8(s32) asm("SetIntrMask");
extern s32 VSync_h43A8(s32) asm("VSync");
extern void gpuMemset_h43A8(void *, s32, s32) asm("gpuMemset");
extern s32 _version_h43A8(s32) asm("_version");
extern s32 _exeque_h43A8() asm("_exeque");
extern void gpuSetAlarm_h43A8() asm("gpuSetAlarm");
extern s32 gpuGetAlarm_h43A8() asm("gpuGetAlarm");
extern s32 gGpuControlCopy_h43A8[] asm("gGpuControlCopy");
extern s32 gGpuQueue_h43A8[] asm("gGpuQueue");
extern char gGpuTimeoutFormat_h43A8[] asm("gGpuTimeoutFormat");
extern s32 printfStub_h43A8() asm("printfStub");
s32 _sync(s32 mode) {
    s32 n;
    if (mode == 0) {
        gpuSetAlarm_h43A8();
        while (_qin_h43A8 != _qout_h43A8) {
            _exeque_h43A8();
            if (gpuGetAlarm_h43A8()) {
                return -1;
            }
        }
        while ((*gGpuDmaChcr_h43A8 & 0x01000000) || !(*gpuStatusReg_h43A8 & 0x04000000)) {
            if (gpuGetAlarm_h43A8()) {
                return -1;
            }
        }
        return 0;
    }
    n = (_qin_h43A8 - _qout_h43A8) & 0x3F;
    if (n) {
        _exeque_h43A8();
    }
    if ((*gGpuDmaChcr_h43A8 & 0x01000000) || !(*gpuStatusReg_h43A8 & 0x04000000)) {
        return n ? n : 1;
    }
    return n;
}

s32 VSync(s32);
extern s32 gGpuAlarmTime;
extern s32 gGpuAlarmCount;
void gpuSetAlarm(void) {
    gGpuAlarmTime = VSync(-1) + 0xF0;
    gGpuAlarmCount = 0;
}

extern volatile u32 *gpuStatusReg_h4518 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_h4518 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaChcr_h4518 asm("gGpuDmaChcr");
extern volatile u32 *gGpuDpcr_h4518 asm("gGpuDpcr");
extern volatile s32 _qin_h4518 asm("_qin");
extern volatile s32 _qout_h4518 asm("_qout");
extern s32 gGpuResetMask_h4518 asm("gGpuResetMask");
extern s32 gGpuAlarmTime_h4518 asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_h4518 asm("gGpuAlarmCount");
extern s32 SetIntrMask_h4518(s32) asm("SetIntrMask");
extern s32 VSync_h4518(s32) asm("VSync");
extern void gpuMemset_h4518(void *, s32, s32) asm("gpuMemset");
extern s32 _version_h4518(s32) asm("_version");
extern s32 _exeque_h4518() asm("_exeque");
extern void gpuSetAlarm_h4518() asm("gpuSetAlarm");
extern s32 gpuGetAlarm_h4518() asm("gpuGetAlarm");
extern s32 gGpuControlCopy_h4518[] asm("gGpuControlCopy");
extern s32 gGpuQueue_h4518[] asm("gGpuQueue");
extern char gGpuTimeoutFormat_h4518[] asm("gGpuTimeoutFormat");
extern s32 printfStub_h4518() asm("printfStub");
s32 gpuGetAlarm(void) {
    if (VSync_h4518(-1) > gGpuAlarmTime_h4518 || gGpuAlarmCount_h4518++ > 0xF0000) {
        *gpuStatusReg_h4518;
        printfStub_h4518(gGpuTimeoutFormat_h4518, (_qin_h4518 - _qout_h4518) & 0x3F, *gpuStatusReg_h4518, *gGpuDmaChcr_h4518, *gGpuDmaMadr_h4518);
        gGpuResetMask_h4518 = SetIntrMask_h4518(0);
        _qin_h4518 = _qout_h4518 = 0;
        *gGpuDmaChcr_h4518 = 0x401;
        *gGpuDpcr_h4518 |= 0x800;
        *gpuStatusReg_h4518 = 0x02000000;
        *gpuStatusReg_h4518 = 0x01000000;
        SetIntrMask_h4518(gGpuResetMask_h4518);
        return -1;
    }
    return 0;
}

extern volatile u32 *gpuStatusReg_q asm("gpuStatusReg");
extern volatile u32 *gGpuData_q asm("gGpuData");
s32 _version(s32 mode) {
    *gpuStatusReg_q = 0x10000007;
    if ((*gGpuData_q & 0xFFFFFF) != 2) {
        *gGpuData_q = (*gpuStatusReg_q & 0x3FFF) | 0xE1001000;
        *gGpuData_q;
        return 0;
    }
    if (!(mode & 8)) {
        return 1;
    }
    *gpuStatusReg_q = 0x09000001;
    return 2;
}

typedef struct { void *f[16]; } GPUFN_L2;
extern GPUFN_L2 *GPU_table_L2 asm("GPU_table");
extern char gLoadImage2Name[];
extern volatile u32 *gGpuDmaChcr_l asm("gGpuDmaChcr");
extern volatile u32 *gpuStatusReg_l asm("gpuStatusReg");
extern s32 gGpuAlarmTime_l asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_l asm("gGpuAlarmCount");
void checkRECT_L2(char *, void *) asm("checkRECT");
s32 VSync_l(s32) asm("VSync");
s32 gpuGetAlarm(void);
void DMACallback_l(s32, void *) asm("DMACallback");
void _GPU_ResetCallback(void);
s32 LoadImage2(void *r, u32 *p) {
    checkRECT_L2(gLoadImage2Name, r);
    gGpuAlarmTime_l = VSync_l(-1) + 0xF0;
    gGpuAlarmCount_l = 0;
    while ((*gGpuDmaChcr_l & 0x01000000) || !(*gpuStatusReg_l & 0x04000000)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    DMACallback_l(2, _GPU_ResetCallback);
    ((void (*)(void *, u32 *))GPU_table_L2->f[8])(r, p);
    return 0;
}

typedef struct { void *f[16]; } GPUFN_S2;
extern GPUFN_S2 *GPU_table_S2 asm("GPU_table");
extern char gStoreImageName[];
extern volatile u32 *gGpuDmaChcr_l asm("gGpuDmaChcr");
extern volatile u32 *gpuStatusReg_l asm("gpuStatusReg");
extern s32 gGpuAlarmTime_l asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_l asm("gGpuAlarmCount");
void checkRECT_S2(char *, void *) asm("checkRECT");
s32 VSync_l(s32) asm("VSync");
s32 gpuGetAlarm(void);
void DMACallback_l(s32, void *) asm("DMACallback");
void _GPU_ResetCallback(void);
s32 StoreImage2(void *r, u32 *p) {
    checkRECT_S2(gStoreImageName, r);
    gGpuAlarmTime_l = VSync_l(-1) + 0xF0;
    gGpuAlarmCount_l = 0;
    while ((*gGpuDmaChcr_l & 0x01000000) || !(*gpuStatusReg_l & 0x04000000)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    DMACallback_l(2, _GPU_ResetCallback);
    ((void (*)(void *, u32 *))GPU_table_S2->f[7])(r, p);
    return 0;
}

typedef struct { u8 type, q, level, rev; s16 w, h; s32 res; s32 (*sync)(); } Ge_hage2;
typedef struct { s16 x, y, w, h; } Rc4_hage2;
typedef struct { Rc4_hage2 clip; s16 ofs[2]; Rc4_hage2 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } Den_hage2;
typedef struct { s32 (*f[16])(); } Fn_hage2;
extern Ge_hage2 GEnv_hage2 asm("GEnv");
extern volatile u32 *gGpuData_hage2 asm("gGpuData");
extern volatile u32 *gpuStatusReg_hage2 asm("gpuStatusReg");
extern volatile u32 *gGpuDmaMadr_hage2 asm("gGpuDmaMadr");
extern volatile u32 *gGpuDmaBcr_hage2 asm("gGpuDmaBcr");
extern volatile u32 *gGpuDmaChcr_hage2 asm("gGpuDmaChcr");
extern s32 gpuGetAlarm_hage2() asm("gpuGetAlarm");
extern void gpuSetAlarm_hage2() asm("gpuSetAlarm");
extern void checkRECT_hage2(char *, Rc4_hage2 *) asm("checkRECT");
extern char gMoveImageName_hage2[] asm("gMoveImageName");
extern s32 gGpuAlarmTime_hage2 asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_hage2 asm("gGpuAlarmCount");
extern s32 gMovePacket_hage2[] asm("gMovePacket");
extern s32 VSync_hage2(s32) asm("VSync");
extern void DMACallback_hage2(s32, void *) asm("DMACallback");
extern s32 _GPU_ResetCallback_hage2() asm("_GPU_ResetCallback");
extern Fn_hage2 *GPU_table_hage2 asm("GPU_table");
s32 MoveImage2(Rc4_hage2 *r, s32 x, s32 y) {
    checkRECT_hage2(gMoveImageName_hage2, r);
    gGpuAlarmTime_hage2 = VSync_hage2(-1) + 0xF0;
    gGpuAlarmCount_hage2 = 0;
    while ((*gGpuDmaChcr_hage2 & 0x01000000) || !(*gpuStatusReg_hage2 & 0x04000000)) {
        if (gpuGetAlarm_hage2()) {
            return -1;
        }
    }
    DMACallback_hage2(2, _GPU_ResetCallback_hage2);
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    gMovePacket_hage2[0] = *(s32 *)&r->x;
    gMovePacket_hage2[1] = (y << 16) | (x & 0xFFFF);
    gMovePacket_hage2[2] = *(s32 *)&r->w;
    GPU_table_hage2->f[6](&gMovePacket_hage2[-2]);
    return 0;
}

typedef void (*F_63DDC_hTag2)();
typedef struct { u8 p[0x18]; void (*f18_hTag2)(u32 *); } Gp_hTag2;
extern u8 GEnv_debug_hTag2 asm("GEnv_debug");
extern F_63DDC_hTag2 GPU_printf_hTag2 asm("GPU_printf");
extern char gDrawOTagFormat_hTag2[] asm("gDrawOTagFormat");
extern s32 VSync_hTag2(s32) asm("VSync");
extern s32 gGpuAlarmTime_hTag2 asm("gGpuAlarmTime");
extern s32 gGpuAlarmCount_hTag2 asm("gGpuAlarmCount");
extern volatile u32 *gGpuDmaChcr_hTag2 asm("gGpuDmaChcr");
extern volatile u32 *gpuStatusReg_hTag2 asm("gpuStatusReg");
extern s32 gpuGetAlarm_hTag2(void) asm("gpuGetAlarm");
extern void DMACallback_hTag2(s32, void *) asm("DMACallback");
extern void _GPU_ResetCallback_hTag2() asm("_GPU_ResetCallback");
extern Gp_hTag2 *GPU_table_hTag2 asm("GPU_table");
s32 DrawOTag2(u32 *p) {
    if (GEnv_debug_hTag2 >= 2) {
        GPU_printf_hTag2(gDrawOTagFormat_hTag2, p);
    }
    gGpuAlarmTime_hTag2 = VSync_hTag2(-1) + 0xF0;
    gGpuAlarmCount_hTag2 = 0;
    while ((*gGpuDmaChcr_hTag2 & 0x01000000) || !(*gpuStatusReg_hTag2 & 0x04000000)) {
        if (gpuGetAlarm_hTag2() != 0) {
            return -1;
        }
    }
    DMACallback_hTag2(2, _GPU_ResetCallback_hTag2);
    GPU_table_hTag2->f18_hTag2(p);
    return 0;
}

void DMACallback(s32, void (*)(void));
void _exeque(void);
void _GPU_ResetCallback(void) {
    DMACallback(2, _exeque);
}

void gpuMemset(u8 *p, s32 c, s32 n) {
    while (--n != -1) {
        *p++ = c;
    }
}
