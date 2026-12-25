#include "gpu.h"

void *memcpy(void *, void *, s32);     /* not the built-in one: the copies stay calls */

s32 ResetGraph(s32 mode) {
    switch (mode & 7) {
    case 3:
    case 0:
        printfStub(gResetGraphId, gResetGraphVersion, &GEnv);
    case 5:
        gpuMemset((u8 *)&GEnv, 0, sizeof(GraphState));
        ResetCallback();
        GPU_cw((u32)GPU_table & 0xFFFFFF);
        GEnv.type = _reset(mode);
        GEnv.queued = 1;
        GEnv.w = gVramWidths[GEnv.type];
        GEnv.h = gVramHeights[GEnv.type];
        gpuMemset((u8 *)&GEnv.draw, -1, sizeof(DRAWENV));
        gpuMemset((u8 *)&GEnv.disp, -1, sizeof(DISPENV));
        return GEnv.type;
    default:
        if (GEnv.level >= 2) {
            GPU_printf(gResetGraphFormat, mode);
        }
        return GPU_table->reset(1);
    }
}

u8 SetGraphDebug(u8 level) {
    u8 old = GEnv.level;
    GEnv.level = level;
    if (level) {
        GPU_printf(gGraphDebugFormat, GEnv.level, GEnv.type, GEnv.reverse);
    }
    return old;
}

s32 SetGraphQueue(s32 mode) {
    s32 old = GEnv.queued;

    if (GEnv.level >= 2) {
        GPU_printf(gGraphQueueFormat, mode);
    }
    if (mode != GEnv.queued) {
        GPU_table->reset(1);
        GEnv.queued = mode;
        DMACallback(2, 0);
    }
    return old;
}

s32 GetGraphDebug(void) {
    return GEnv.level;
}

s32 (*DrawSyncCallback(s32 (*func)()))() {
    s32 (*old)();
    if (GEnv.level >= 2) {
        GPU_printf(gGetGraphDebugFormat, func);
    }
    old = GEnv.sync;
    GEnv.sync = func;
    return old;
}

void SetDispMask(s32 mask) {
    if (GEnv.level >= 2) {
        GPU_printf(gDispMaskFormat, mask);
    }
    if (mask == 0) {
        gpuMemset((u8 *)&GEnv.disp, -1, sizeof(DISPENV));
    }
    GPU_table->ctl(mask ? 0x03000000 : 0x03000001);
}

s32 DrawSync(s32 mode) {
    if (GEnv.level >= 2) {
        GPU_printf(gDrawSyncFormat, mode);
    }
    return GPU_table->sync(mode);
}

void checkRECT(char *name, RECT *r) {
    switch (GEnv.level) {
    case 1:
        if (r->w > GEnv.w || r->w + r->x > GEnv.w || r->y > GEnv.h || r->y + r->h > GEnv.h || r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            GPU_printf(gBadRectFormat, name);
            GPU_printf(gRectFormat, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        GPU_printf(gRectNameFormat, name);
        GPU_printf(gRectFormat, r->x, r->y, r->w, r->h);
        break;
    }
}

s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b) {
    checkRECT(gClearImageName, rect);
    return GPU_table->addque2(GPU_table->clr, rect, 8, (b << 16) | (g << 8) | r);
}

s32 ClearImage2(RECT *rect, u8 r, u8 g, u8 b) {
    checkRECT(gClearImage2Name, rect);
    return GPU_table->addque2(GPU_table->clr, rect, 8, 0x80000000 | (b << 16) | (g << 8) | r);
}

s32 LoadImage(RECT *rect, u32 *p) {
    checkRECT(gLoadImageName, rect);
    return GPU_table->addque2(GPU_table->dws, rect, 8, p);
}

s32 StoreImage(RECT *rect, u32 *p) {
    checkRECT(gStoreImageName, rect);
    return GPU_table->addque2(GPU_table->drs, rect, 8, p);
}

s32 MoveImage(RECT *r, s32 x, s32 y) {
    checkRECT(gMoveImageName, r);
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    gMovePacket[0] = *(u32 *)&r->x;
    gMovePacket[1] = (y << 16) | (x & 0xFFFF);
    gMovePacket[2] = *(u32 *)&r->w;
    return GPU_table->addque2(GPU_table->cwc, &gMovePacket[-2], 0x14, 0);
}

u32 *ClearOTag(u32 *ot, s32 n) {
    u32 *t;
    if (GEnv.level >= 2) {
        GPU_printf(gClearOTagFormat, ot, n);
    }
    while (--n) {
        ((OT_TAG *)ot)->len = 0;
        ((OT_TAG *)ot)->addr = (u32)(ot + 1);
        ot++;
    }
    t = &gOtLast;
    *t = ((u32)gOtEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

u32 *ClearOTagR(u32 *ot, s32 n) {
    u32 *t;
    if (GEnv.level >= 2) {
        GPU_printf(gClearOTagRFormat, ot, n);
    }
    GPU_table->otc(ot, n);
    t = &gOtLast;
    *t = ((u32)gOtEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u32)t & 0xFFFFFF;
    return ot;
}

void DrawPrim(u32 *p) {
    s32 n = ((P_TAG *)p)->len;
    GPU_table->sync(0);
    GPU_table->cwb(p + 1, n);
}

void DrawOTag(u32 *ot) {
    if (GEnv.level >= 2) {
        GPU_printf(gDrawOTagFormat, ot);
    }
    GPU_table->addque2(GPU_table->cwc, ot, 0, 0);
}

DRAWENV *PutDrawEnv(DRAWENV *env) {
    GraphFuncs *g;
    if (GEnv.level >= 2) {
        GPU_printf(gPutDrawEnvFormat, env);
    }
    SetDrawEnv2(env->dr_env, env);
    g = GPU_table;
    env->dr_env[0] |= 0xFFFFFF;
    g->addque2(g->cwc, env->dr_env, sizeof(env->dr_env), 0);
    memcpy(&GEnv.draw, env, sizeof(DRAWENV));
    return env;
}

void DrawOTagEnv(u32 *ot, DRAWENV *env) {
    GraphFuncs *g;
    if (GEnv.level >= 2) {
        GPU_printf(gDrawOTagEnvFormat, ot, env);
    }
    SetDrawEnv2(env->dr_env, env);
    g = GPU_table;
    env->dr_env[0] = (env->dr_env[0] & 0xFF000000) | ((u32)ot & 0xFFFFFF);
    g->addque2(g->cwc, env->dr_env, sizeof(env->dr_env), 0);
    memcpy(&GEnv.draw, env, sizeof(DRAWENV));
}

DRAWENV *GetDrawEnv(DRAWENV *env) {
    memcpy(env, &GEnv.draw, sizeof(DRAWENV));
    return env;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
DISPENV *PutDispEnv(DISPENV *env) {
    s32 mode = 0x08000000;
    volatile RECT *p;
    s32 t;
    s32 y0, y1, x0, x1, i, h, w;

    if (GEnv.level > 1) {
        GPU_printf(gPutDispEnvFormat, env);
    }
    GPU_table->ctl(((env->disp.y & 0x3FF) << 10) | ({ s32 t = (env->disp.x & 0x3FF) | 0x05000000; t; }));
    if (*(volatile s32 *)&GEnv.disp.isinter != *(s32 *)&env->isinter || (p = &GEnv.disp.disp, p->x != env->disp.x || p->y != env->disp.y || p->w != env->disp.w || p->h != env->disp.h)) {
        env->pad0 = GetVideoMode();
        if (env->pad0 == 1) {
            mode |= 8;
        }
        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (GEnv.reverse) {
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
        GPU_table->ctl(mode);
        env->pad0 = 8;
    }
    if ((p = &GEnv.disp.screen, p->x != env->screen.x || p->y != env->screen.y || p->w != env->screen.w || p->h != env->screen.h) || env->pad0 == 8) {
        env->pad0 = GetVideoMode();
        h = env->screen.y;
        y0 = env->pad0 ? h + 0x13 : h + 0x10;
        y1 = y0 + (env->screen.h ? env->screen.h : 0xF0);
        i = env->disp.w <= 280 ? 0 : env->disp.w <= 352 ? 1 : env->disp.w <= 400 ? 2 : env->disp.w <= 560 ? 3 : 4;
        x0 = gScreenRanges[env->pad0][i].start + env->screen.x * gDotClocks[i];
        w = gScreenRanges[env->pad0][i].end - gScreenRanges[env->pad0][i].start;
        x1 = x0 + (env->screen.w == 0 ? w : (w * env->screen.w) >> 8);
        if (env->pad0) {
            x0 = CLAMP(x0, 0x21C, 0xC94);
            x1 = CLAMP(x1, x0 + gDotClocks[i] * 4, 0xCBC);
            y0 = CLAMP(y0, 0x13, 0x12F);
            y1 = CLAMP(y1, y0 + 2, 0x131);
        } else {
            x0 = CLAMP(x0, 0x1F4, 0xCB2);
            x1 = CLAMP(x1, x0 + gDotClocks[i] * 4, 0xCDA);
            y0 = CLAMP(y0, 0x10, 0x101);
            y1 = CLAMP(y1, y0 + 2, 0x102);
        }
        GPU_table->ctl(((x1 & 0xFFF) << 12) | ({ s32 t = (x0 & 0xFFF) | 0x06000000; t; }));
        GPU_table->ctl(((y1 & 0x3FF) << 10) | ({ s32 t = (y0 & 0x3FF) | 0x07000000; t; }));
    }
    memcpy((void *)&GEnv.disp, env, sizeof(DISPENV));
    return env;
}

DISPENV *GetDispEnv(DISPENV *env) {
    memcpy(env, &GEnv.disp, sizeof(DISPENV));
    return env;
}

u32 GetODE(void) {
    return GPU_table->status() >> 31;
}

void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce((s16)(r->x + r->w - 1), (s16)(r->y + r->h - 1));
}

void SetDrawOffset(DR_OFFSET *p, s16 *ofs) {
    setlen(p, 2);
    p->code[0] = get_ofs(ofs[0], ofs[1]);
    p->code[1] = 0;
}

void SetDrawEnv(u32 *p0, DRAWENV *e) {
    RECT r;
    s32 n;
    u32 *p = p0;
    p[1] = get_cs(e->clip.x, e->clip.y);
    p[2] = get_ce((s16)(e->clip.w + e->clip.x - 1), (s16)(e->clip.y + e->clip.h - 1));
    p[3] = get_ofs(e->ofs[0], e->ofs[1]);
    p[4] = get_mode(e->dfe, e->dtd, e->tpage);
    p[5] = get_tw(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->isbg) {
        r.x = e->clip.x;
        r.y = e->clip.y;
        r.w = e->clip.w;
        r.h = e->clip.h;
        r.w = r.w < 0 ? 0 : r.w > GEnv.w - 1 ? GEnv.w - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > GEnv.h - 1 ? GEnv.h - 1 : r.h;
        r.x -= e->ofs[0];
        r.y -= e->ofs[1];
        p[n++] = 0x60000000 | (e->b0 << 16) | (e->g0 << 8) | e->r0;
        p[n++] = *(u32 *)&r.x;
        p[n++] = *(u32 *)&r.w;
    }
    ((P_TAG *)p)->len = n - 1;
}

void SetDrawEnv2(u32 *p0, DRAWENV *e) {
    RECT r;
    s32 n;
    u32 *p = p0;
    p[1] = get_cs(e->clip.x, e->clip.y);
    p[2] = get_ce((s16)(e->clip.w + e->clip.x - 1), (s16)(e->clip.y + e->clip.h - 1));
    p[3] = get_ofs(e->ofs[0], e->ofs[1]);
    p[4] = get_mode(e->dfe, e->dtd, e->tpage);
    p[5] = get_tw(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->isbg) {
        r.x = e->clip.x;
        r.y = e->clip.y;
        r.w = e->clip.w;
        r.h = e->clip.h;
        r.w = r.w < 0 ? 0 : r.w > GEnv.w - 1 ? GEnv.w - 1 : r.w;
        r.h = r.h < 0 ? 0 : r.h > GEnv.h - 1 ? GEnv.h - 1 : r.h;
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
    ((P_TAG *)p)->len = n - 1;
}

/* _get_mode */
u32 get_mode(s32 dfe, s32 dtd, s32 tpage) {
    return (dtd ? 0xe1000200 : 0xe1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}

u32 get_cs(s16 x, s16 y) {
    x = x < 0 ? 0 : x > GEnv.w - 1 ? GEnv.w - 1 : x;
    y = y < 0 ? 0 : y > GEnv.h - 1 ? GEnv.h - 1 : y;
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

u32 get_ce(s16 x, s16 y) {
    x = x < 0 ? 0 : x > GEnv.w - 1 ? GEnv.w - 1 : x;
    y = y < 0 ? 0 : y > GEnv.h - 1 ? GEnv.h - 1 : y;
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

u32 get_ofs(s32 x, s32 y) {
    return 0xe5000000 | ((y & 0x7ff) << 11) | (x & 0x7ff);
}

u32 get_tw(RECT *tw) {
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

u32 _status(void) {
    return *gpuStatusReg;
}

s32 _otc(u32 *a, s32 n0) {
    s32 n = n0;
    *gGpuDpcr |= 0x08000000;
    *gOtDmaChcr = 0;
    *gOtDmaMadr = (u32)&a[n - 1];
    *gOtDmaBcr = n;
    *gOtDmaChcr = 0x11000002;
    gpuSetAlarm();
    while (*gOtDmaChcr & 0x01000000) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    return n;
}

s32 _clr(RECT *r, u32 c) {
    r->w = r->w < 0 ? 0 : r->w > GEnv.w - 1 ? GEnv.w - 1 : r->w;
    r->h = r->h < 0 ? 0 : r->h > GEnv.h - 1 ? GEnv.h - 1 : r->h;
    if ((r->x & 0x3F) || (r->w & 0x3F)) {
        gClearPacket[0] = ((u32)gClearPacketEnd & 0xFFFFFF) | 0x08000000;
        gClearPacket[1] = 0xE3000000;
        gClearPacket[2] = 0xE4FFFFFF;
        gClearPacket[3] = 0xE5000000;
        gClearPacket[4] = 0xE6000000;
        gClearPacket[5] = 0xE1000000 | (*gpuStatusReg & 0x7FF) | ((c >> 31) << 10);
        gClearPacket[6] = 0x60000000 | (c & 0xFFFFFF);
        gClearPacket[7] = *(u32 *)&r->x;
        gClearPacket[8] = *(u32 *)&r->w;
        gClearPacketEnd[0] = 0x03FFFFFF;
        gClearPacketEnd[1] = 0xE3000000 | _param(3);
        gClearPacketEnd[2] = 0xE4000000 | _param(4);
        gClearPacketEnd[3] = 0xE5000000 | _param(5);
    } else {
        gClearPacket[0] = 0x05FFFFFF;
        gClearPacket[1] = 0xE6000000;
        gClearPacket[2] = 0xE1000000 | (*gpuStatusReg & 0x7FF) | ((c >> 31) << 10);
        gClearPacket[3] = 0x02000000 | (c & 0xFFFFFF);
        gClearPacket[4] = *(u32 *)&r->x;
        gClearPacket[5] = *(u32 *)&r->w;
    }
    _cwc(gClearPacket);
    return 0;
}

s32 _dws(RECT *r, u32 *p) {
    s32 n, dma, m;
    s32 f = 0;
    gpuSetAlarm();
    r->w = r->w < 0 ? 0 : r->w > GEnv.w ? GEnv.w : r->w;
    r->h = r->h < 0 ? 0 : r->h > GEnv.h ? GEnv.h : r->h;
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
    while (!(*gpuStatusReg & GPU_READY)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    *gpuStatusReg = 0x04000000;
    *gGpuData = 0x01000000;
    *gGpuData = f ? 0xB0000000 : 0xA0000000;
    *gGpuData = *(u32 *)&r->x;
    *gGpuData = *(u32 *)&r->w;
    for (n--; n != -1; n--) {
        *gGpuData = *p++;
    }
    if (dma) {
        *gpuStatusReg = 0x04000002;
        *gGpuDmaMadr = (u32)p;
        *gGpuDmaBcr = (dma << 16) | 0x10;
        *gGpuDmaChcr = 0x01000201;
    }
    return 0;
}

s32 _drs(RECT *r, u32 *p) {
    s32 n, dma, m;

    gpuSetAlarm();
    r->w = r->w < 0 ? 0 : r->w > GEnv.w ? GEnv.w : r->w;
    r->h = r->h < 0 ? 0 : r->h > GEnv.h ? GEnv.h : r->h;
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
    while (!(*gpuStatusReg & GPU_READY)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    *gpuStatusReg = 0x04000000;
    *gGpuData = 0x01000000;
    *gGpuData = 0xC0000000;
    *gGpuData = *(u32 *)&r->x;
    *gGpuData = *(u32 *)&r->w;
    while (!(*gpuStatusReg & GPU_CAN_READ)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    for (n--; n != -1; n--) {
        *p++ = *gGpuData;
    }
    if (dma) {
        *gpuStatusReg = 0x04000003;
        *gGpuDmaMadr = (u32)p;
        *gGpuDmaBcr = (dma << 16) | 0x10;
        *gGpuDmaChcr = 0x01000200;
    }
    return 0;
}

void _ctl(u32 x) {
    *gpuStatusReg = x;
    gGpuControlCopy[x >> 24] = x;
}

u8 _getctl(s32 arg0) {
    return gGpuControlCopy[arg0];
}

s32 _cwb(u32 *src, s32 n) {
    u32 v;
    s32 i;
    u32 *p;

    p = src;
    i = n - 1;
    *gpuStatusReg = 0x04000000;
    if (n != 0) {
        do {
            v = *p;
            p += 1;
            i -= 1;
            *gGpuData = v;
        } while (i != -1);
    }
    return 0;
}

void _cwc(u32 *list) {
    *gpuStatusReg = 0x04000002;
    *gGpuDmaMadr = (u32)list;
    *gGpuDmaBcr = 0;
    *gGpuDmaChcr = 0x01000401;
}

u32 _param(u32 x) {
    *gpuStatusReg = x | 0x10000000;
    return *gGpuData & 0xFFFFFF;
}

void _addque(s32 (*f)(), u32 *p, u32 arg) {
    _addque2(f, p, 0, arg);
}

s32 _addque2(s32 (*f)(), u32 *p, s32 n, u32 arg) {
    s32 i;
    gpuSetAlarm();
    while (((_qin + 1) & 0x3F) == _qout) {
        if (gpuGetAlarm()) {
            return -1;
        }
        _exeque();
    }
    gAddqueMask = SetIntrMask(0);
    GEnv.busy = 1;
    if (GEnv.queued == 0 || (_qin == _qout && !(*gGpuDmaChcr & GPU_DMA_BUSY) && GEnv.sync == 0)) {
        while (!(*gpuStatusReg & GPU_READY)) {
        }
        f(p, arg);
        SetIntrMask(gAddqueMask);
        return 0;
    }
    DMACallback(2, _exeque);
    if (n) {
        for (i = 0; i < n / 4; i++) {
            gGpuQueue[_qin].data[i] = p[i];
        }
        gGpuQueue[_qin].arg1 = (u32)gGpuQueue[_qin].data;
    } else {
        gGpuQueue[_qin].arg1 = (u32)p;
    }
    gGpuQueue[_qin].arg2 = arg;
    gGpuQueue[_qin].func = f;
    _qin = (_qin + 1) & 0x3F;
    SetIntrMask(gAddqueMask);
    _exeque();
    return (_qin - _qout) & 0x3F;
}

s32 _exeque(void) {
    if (*gGpuDmaChcr & GPU_DMA_BUSY) {
        return 1;
    }
    gExequeMask = SetIntrMask(0);
    while (_qin != _qout && !(*gGpuDmaChcr & GPU_DMA_BUSY)) {
        if (((_qout + 1) & 0x3F) == _qin && GEnv.sync == 0) {
            DMACallback(2, 0);
        }
        while (!(*gpuStatusReg & GPU_READY)) {
        }
        gGpuQueue[_qout].func(gGpuQueue[_qout].arg1, gGpuQueue[_qout].arg2);
        _qout = (_qout + 1) & 0x3F;
    }
    SetIntrMask(gExequeMask);
    if (_qin == _qout && !(*gGpuDmaChcr & GPU_DMA_BUSY) && GEnv.busy && GEnv.sync) {
        GEnv.busy = 0;
        GEnv.sync();
    }
    return (_qin - _qout) & 0x3F;
}

s32 _reset(s32 mode) {
    gGpuResetMask = SetIntrMask(0);
    _qin = _qout = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *gGpuDmaChcr = 0x401;
        *gGpuDpcr |= 0x800;
        *gpuStatusReg = 0;
        gpuMemset(gGpuControlCopy, 0, 0x100);
        gpuMemset((u8 *)gGpuQueue, 0, 0x40 * sizeof(GraphCall));
        break;
    case 1:
    case 3:
        *gGpuDmaChcr = 0x401;
        *gGpuDpcr |= 0x800;
        *gpuStatusReg = 0x02000000;
        *gpuStatusReg = 0x01000000;
        break;
    }
    SetIntrMask(gGpuResetMask);
    if (mode & 7) {
        return 0;
    }
    return _version(mode);
}

s32 _sync(s32 mode) {
    s32 n;
    if (mode == 0) {
        gpuSetAlarm();
        while (_qin != _qout) {
            _exeque();
            if (gpuGetAlarm()) {
                return -1;
            }
        }
        while ((*gGpuDmaChcr & GPU_DMA_BUSY) || !(*gpuStatusReg & GPU_READY)) {
            if (gpuGetAlarm()) {
                return -1;
            }
        }
        return 0;
    }
    n = (_qin - _qout) & 0x3F;
    if (n) {
        _exeque();
    }
    if ((*gGpuDmaChcr & GPU_DMA_BUSY) || !(*gpuStatusReg & GPU_READY)) {
        return n ? n : 1;
    }
    return n;
}

void gpuSetAlarm(void) {
    gGpuAlarmTime = VSync(-1) + 0xF0;
    gGpuAlarmCount = 0;
}

s32 gpuGetAlarm(void) {
    if (VSync(-1) > gGpuAlarmTime || gGpuAlarmCount++ > 0xF0000) {
        *gpuStatusReg;
        printfStub(gGpuTimeoutFormat, (_qin - _qout) & 0x3F, *gpuStatusReg, *gGpuDmaChcr, *gGpuDmaMadr);
        gGpuResetMask = SetIntrMask(0);
        _qin = _qout = 0;
        *gGpuDmaChcr = 0x401;
        *gGpuDpcr |= 0x800;
        *gpuStatusReg = 0x02000000;
        *gpuStatusReg = 0x01000000;
        SetIntrMask(gGpuResetMask);
        return -1;
    }
    return 0;
}

s32 _version(s32 mode) {
    *gpuStatusReg = 0x10000007;
    if ((*gGpuData & 0xFFFFFF) != 2) {
        *gGpuData = (*gpuStatusReg & 0x3FFF) | 0xE1001000;
        *gGpuData;
        return 0;
    }
    if (!(mode & 8)) {
        return 1;
    }
    *gpuStatusReg = 0x09000001;
    return 2;
}

s32 LoadImage2(RECT *rect, u32 *p) {
    checkRECT(gLoadImage2Name, rect);
    gGpuAlarmTime = VSync(-1) + 0xF0;
    gGpuAlarmCount = 0;
    while ((*gGpuDmaChcr & GPU_DMA_BUSY) || !(*gpuStatusReg & GPU_READY)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    GPU_table->dws(rect, p);
    return 0;
}

s32 StoreImage2(RECT *rect, u32 *p) {
    checkRECT(gStoreImageName, rect);
    gGpuAlarmTime = VSync(-1) + 0xF0;
    gGpuAlarmCount = 0;
    while ((*gGpuDmaChcr & GPU_DMA_BUSY) || !(*gpuStatusReg & GPU_READY)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    GPU_table->drs(rect, p);
    return 0;
}

s32 MoveImage2(RECT *r, s32 x, s32 y) {
    checkRECT(gMoveImageName, r);
    gGpuAlarmTime = VSync(-1) + 0xF0;
    gGpuAlarmCount = 0;
    while ((*gGpuDmaChcr & GPU_DMA_BUSY) || !(*gpuStatusReg & GPU_READY)) {
        if (gpuGetAlarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    gMovePacket[0] = *(u32 *)&r->x;
    gMovePacket[1] = (y << 16) | (x & 0xFFFF);
    gMovePacket[2] = *(u32 *)&r->w;
    GPU_table->cwc(&gMovePacket[-2]);
    return 0;
}

s32 DrawOTag2(u32 *p) {
    if (GEnv.level >= 2) {
        GPU_printf(gDrawOTagFormat, p);
    }
    gGpuAlarmTime = VSync(-1) + 0xF0;
    gGpuAlarmCount = 0;
    while ((*gGpuDmaChcr & GPU_DMA_BUSY) || !(*gpuStatusReg & GPU_READY)) {
        if (gpuGetAlarm() != 0) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    GPU_table->cwc(p);
    return 0;
}

void _GPU_ResetCallback(void) {
    DMACallback(2, _exeque);
}

void gpuMemset(u8 *p, s32 c, s32 n) {
    while (--n != -1) {
        *p++ = c;
    }
}
