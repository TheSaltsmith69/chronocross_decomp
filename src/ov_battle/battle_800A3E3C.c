#include "battle.h"
#include "battle_effect.h"

/* The ground, the numbers over the characters, and what happens before and after an action. */

/* Packets of the ground */
#define setSXY3(p, a, b, c) { *(s32 *)&(p)->x0 = a; *(s32 *)&(p)->x1 = b; *(s32 *)&(p)->x2 = c; }
#define setSXY4(p, a, b, c, d) { setSXY3(p, a, b, c); *(s32 *)&(p)->x3 = d; }
#define setColor3(p, a, b, c) { *(CVECTOR *)&(p)->r0 = a; *(CVECTOR *)&(p)->r1 = b; *(CVECTOR *)&(p)->r2 = c; }
#define setColor4(p, a, b, c, d) { setColor3(p, a, b, c); *(CVECTOR *)&(p)->r3 = d; }
#define copyUV3(p, f) { *(u32 *)&(p)->u0 = *(u32 *)(f)->uv0; *(u32 *)&(p)->u1 = *(u32 *)(f)->uv1; *(u16 *)&(p)->u2 = *(u16 *)(f)->uv2; } /* with clut and tpage */
#define copyUV4(p, cell) { *(u32 *)&(p)->u0 = *(u32 *)&cell.uv0[0]; *(u32 *)&(p)->u1 = *(u32 *)&cell.uv1[0]; *(u16 *)&(p)->u2 = *(u16 *)&cell.uv2[0]; *(u16 *)&(p)->u3 = *(u16 *)&cell.uv3[0]; }
#define setABR(p, abr) ((p)->tpage &= 0xFF9F, (p)->tpage |= abr) /* kind of transparency; as a block it does not match */
#define isLeftOfScreen(p) ((p)->x0 < 0 && (p)->x1 < 0 && (p)->x2 < 0 && (p)->x3 < 0)
#define isAboveScreen(p) ((p)->y0 < 0 && (p)->y1 < 0 && (p)->y2 < 0 && (p)->y3 < 0)

/* Colors between two others: the middle, and a quarter of the way from c2 to c1 */
#define middleColor(dst, c1, c2) { (dst).r = ((c1).r + (c2).r) >> 1; (dst).g = ((c1).g + (c2).g) >> 1; (dst).b = ((c1).b + (c2).b) >> 1; }
#define middleColorU(dst, c1, c2) { (dst).r = (u32)((c1).r + (c2).r) >> 1; (dst).g = (u32)((c1).g + (c2).g) >> 1; (dst).b = (u32)((c1).b + (c2).b) >> 1; }
#define quarterColor(dst, c1, c2) { (dst).r = (u32)((c1).r + (c2).r * 3) >> 2; (dst).g = (u32)((c1).g + (c2).g * 3) >> 2; (dst).b = (u32)((c1).b + (c2).b * 3) >> 2; }

/* FAKE: takes a place on the stack that nothing uses */
#define UNUSED_SLOT() { s32 unused; __asm__("" : : "g"(unused)); }

/* Draw the ground of the battle, for a task with the ordering table as its argument. */
void groundDraw(Ground *g, u32 *ot) {
    s16 box[4];
    CVECTOR c;

    memset(box, 0, 8);
    if (!(g->flags & 1)) {
        D_800D9AAA = g->flags & 2;
        D_800D9AAC = 0;
        c.r = g->color.r;
        c.g = g->color.g;
        c.b = g->color.b;
        D_800D9AA8 = D_800D8688;
        D_800D9AB0 = *(s32 *)&c;
        if (D_8006B30C != 0) {
            groundDrawFlatFog(g->verts, g->nprims4, g->prims4, ot);
            if (g->flags & 0x8000) {
                groundDrawCellsFineFog(g->cells, ot, box);
            } else {
                groundDrawCellsFog(g->cells, ot, box);
            }
            groundDrawShadedFog(g->verts, g->nprims20, g->prims20, ot);
            return;
        }
        groundDrawFlat(g->verts, g->nprims4, g->prims4, ot);
        if (g->flags & 0x8000) {
            groundDrawCellsFine(g->cells, ot, box);
        } else {
            groundDrawCells(g->cells, ot, box);
        }
        groundDrawShaded(g->verts, g->nprims20, g->prims20, ot);
    }
}

/* The same with a hole, for effects that draw a part of the ground themselves. */
void groundDrawWithHole(Ground *g, u32 *ot, s16 *box) {
    CVECTOR c;

    D_800D9AAC = 0;
    D_800D9AAA = g->flags & 2;
    c.r = g->color.r;
    c.g = g->color.g;
    c.b = g->color.b;
    D_800D9AA8 = D_800D8688;
    D_800D9AB0 = *(s32 *)&c;
    if (D_8006B30C != 0) {
        groundDrawFlatFog(g->verts, g->nprims4, g->prims4, ot);
        if (g->flags & 0x8000) {
            groundDrawCellsFineFog(g->cells, ot, box);
        } else {
            groundDrawCellsFog(g->cells, ot, box);
        }
        groundDrawShadedFog(g->verts, g->nprims20, g->prims20, ot);
        return;
    }
    groundDrawFlat(g->verts, g->nprims4, g->prims4, ot);
    if (g->flags & 0x8000) {
        groundDrawCellsFine(g->cells, ot, box);
    } else {
        groundDrawCells(g->cells, ot, box);
    }
    groundDrawShaded(g->verts, g->nprims20, g->prims20, ot);
}

/* Draw the triangles of one color each that are not in the grid. */
void groundDrawFlat(SVECTOR *v, u16 n, ModelFT3 *f, u32 *ot) {
    CVECTOR o[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col;
    POLY_FT3 *p = (POLY_FT3 *)D_1F800014;
    s32 i;
    s16 d, h1, h2;

    d = D_800D9AA8;
    col = D_800D9AB0;
    h1 = D_800D9AAA;
    h2 = D_800D9AAC;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_rtpt();
        gte_stflg(&flg);
        UNUSED_SLOT();
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) {
            continue;
        }
        if (flg < 0) {
            continue;
        }
        gte_stsxy3_ft3(p);
        gte_avsz3();
        p->tag.len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) {
            continue;
        }
        copyUV3(p, f);
        func_8001C244(&o[0], (CVECTOR *)&col, &f->c);
        *(CVECTOR *)&p->r0 = o[0];
        setPolyFT3(p);
        if (h1 & 0xFFFF) {
            func_80011474(p, 1);
        }
        setABR(p, h2);
        {
            u32 *q = (u32 *)((d << 2) + ((otz << 2) + (u32)ot));

            *(u32 *)p->tag.addr = (*q & 0xFFFFFF) | 0x7000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* Draw the shaded triangles that are not in the grid. */
void groundDrawShaded(SVECTOR *v, u16 n, ModelGT3 *f, u32 *ot) {
    CVECTOR o0[2], o1[2], o2[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col;
    POLY_GT3 *p = (POLY_GT3 *)D_1F800014;
    s32 i;
    s16 d;
    u16 h1, h2;

    d = D_800D9AA8;
    col = D_800D9AB0;
    h1 = D_800D9AAA;
    h2 = D_800D9AAC;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) {
            continue;
        }
        if (flg < 0) {
            continue;
        }
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->tag.len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) {
            continue;
        }
        copyUV3(p, f);
        func_8001C244(&o0[0], (CVECTOR *)&col, &f->c[0]);
        func_8001C244(&o1[0], (CVECTOR *)&col, &f->c[1]);
        func_8001C244(&o2[0], (CVECTOR *)&col, &f->c[2]);
        setColor3(p, o0[0], o1[0], o2[0]);
        setPolyGT3(p);
        AddPrim(&ot[otz] + d, p);
        if (h1) {
            func_80011474(p, 1);
        }
        setABR(p, h2);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* As groundDrawShaded, with fog. */
void groundDrawShadedFog(SVECTOR *v, u16 n, ModelGT3 *f, u32 *ot) {
    CVECTOR o0[2], o1[2], o2[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col, dp;
    POLY_GT3 *p = (POLY_GT3 *)D_1F800014;
    s32 i;
    s16 d;
    u16 h1, h2;

    d = D_800D9AA8;
    col = D_800D9AB0;
    h1 = D_800D9AAA;
    h2 = D_800D9AAC;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_rtpt();
        gte_stflg(&flg);
        UNUSED_SLOT();
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) {
            continue;
        }
        if (flg < 0) {
            continue;
        }
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->tag.len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) {
            continue;
        }
        copyUV3(p, f);
        func_8001C244(&o0[0], (CVECTOR *)&col, &f->c[0]);
        func_8001C244(&o1[0], (CVECTOR *)&col, &f->c[1]);
        func_8001C244(&o2[0], (CVECTOR *)&col, &f->c[2]);
        gte_stdp(&dp);
        DpqColor(&o0[0], dp, (CVECTOR *)&p->r0);
        DpqColor(&o1[0], dp, (CVECTOR *)&p->r1);
        DpqColor(&o2[0], dp, (CVECTOR *)&p->r2);
        setPolyGT3(p);
        AddPrim(&ot[otz] + d, p);
        if (h1) {
            func_80011474(p, 1);
        }
        setABR(p, h2);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* As groundDrawFlat, with fog: each corner has its own then. */
void groundDrawFlatFog(SVECTOR *v, u16 n, ModelFT3 *f, u32 *ot) {
    CVECTOR o0[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col, dp;
    POLY_GT3 *p = (POLY_GT3 *)D_1F800014;
    s32 i;
    s16 d;
    u16 h1, h2;

    d = D_800D9AA8;
    col = D_800D9AB0;
    h1 = D_800D9AAA;
    h2 = D_800D9AAC;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_rtpt();
        gte_stflg(&flg);
        UNUSED_SLOT();
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) {
            continue;
        }
        if (flg < 0) {
            continue;
        }
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->tag.len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) {
            continue;
        }
        func_8001C244(&o0[0], (CVECTOR *)&col, &f->c);
        gte_stdp(&dp);
        DpqColor(&o0[0], dp, (CVECTOR *)&p->r0);
        DpqColor(&o0[0], dp, (CVECTOR *)&p->r1);
        DpqColor(&o0[0], dp, (CVECTOR *)&p->r2);
        copyUV3(p, f);
        setPolyGT3(p);
        AddPrim(&ot[otz] + d, p);
        if (h1) {
            func_80011474(p, 1);
        }
        setABR(p, h2);
        p++;
    }
    D_1F800014 = (u8 *)p;
}

/* Draw the cells of the grid, but not those inside box (left, front, right, back). Cells close to the camera
 * are cut into 2 x 2, because the GPU bends textures on big polygons. The four thin triangles behind them
 * hide the gaps to the neighbors, which may not be cut. */
void groundDrawCells(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR k0[1], k1[1], k2[1], k3[1];
    s32 sz[4];
    GroundCell cell;
    s32 sxy[9];
    CVECTOR m[5];
    s32 z, col, y, n;
    u16 semi = D_800D9AAA;
    s16 abr = D_800D9AAC;
    u8 ua, va, ub, vb, uc, vc, ud, vd, ue, ve;
    s16 pri = D_800D9AA8;
    s32 x, i, j, k;
    POLY_GT4 *p;

    n = 0;
    p = (POLY_GT4 *)D_1F800014;
    col = D_800D9AB0;
    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                v[0].vx = x;
                v[0].vz = y;
                v[1].vx = x + 0x400;
                v[1].vz = y;
                v[2].vx = x;
                v[2].vz = y - 0x400;
                v[3].vx = x + 0x400;
                v[3].vz = y - 0x400;
                gte_ldv3(&v[0], &v[1], &v[2]);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&z);
                if (z <= 0) {
                    continue;
                }
                gte_stsz3c(sz);
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_ldv0(&v[3]);
                gte_rtps();
                gte_stsxy(&p->x3);
                if (isLeftOfScreen(p)) {
                    continue;
                }
                if (isAboveScreen(p)) {
                    continue;
                }
                gte_stsz(&sz[3]);
                z = sz[0];
                if (z < sz[1]) {
                    z = sz[1];
                }
                if (z < sz[2]) {
                    z = sz[2];
                }
                if (z < sz[3]) {
                    z = sz[3];
                }
                z >>= 2;
                z >>= D_800A1204;
                if (z >> (0xE - D_800A1204)) {
                    continue;
                }
                if (z < 0) {
                    continue;
                }
                if (z < 0x200) {
                    cell = cells[n];
                    func_8001C244(&cell.c[0], (CVECTOR *)&col, &cell.c[0]);
                    func_8001C244(&cell.c[1], (CVECTOR *)&col, &cell.c[1]);
                    func_8001C244(&cell.c[2], (CVECTOR *)&col, &cell.c[2]);
                    func_8001C244(&cell.c[3], (CVECTOR *)&col, &cell.c[3]);
                    ua = (u32)(cell.uv0[0] + cell.uv1[0]) >> 1;
                    va = (u32)(cell.uv0[1] + cell.uv1[1]) >> 1;
                    ub = (u32)(cell.uv0[0] + cell.uv2[0]) >> 1;
                    vb = (u32)(cell.uv0[1] + cell.uv2[1]) >> 1;
                    uc = (u32)(cell.uv1[0] + cell.uv3[0]) >> 1;
                    vc = (u32)(cell.uv1[1] + cell.uv3[1]) >> 1;
                    ud = (u32)(cell.uv2[0] + cell.uv3[0]) >> 1;
                    vd = (u32)(cell.uv2[1] + cell.uv3[1]) >> 1;
                    ue = (u32)(ub + uc) >> 1;
                    ve = (u32)(vb + vc) >> 1;
                    middleColor(m[0], cell.c[0], cell.c[1]);
                    middleColor(m[1], cell.c[0], cell.c[2]);
                    middleColor(m[2], cell.c[1], cell.c[3]);
                    middleColor(m[3], cell.c[2], cell.c[3]);
                    middleColor(m[4], m[1], m[2]);
                    k = 0;
                    for (i = 0; i < 3; i++) {
                        for (j = 0; j < 3; j++, k++) {
                            v[0].vx = x + j * 0x200;
                            v[0].vz = y - i * 0x200;
                            gte_ldv0(&v[0]);
                            gte_rtps();
                            gte_stsxy(&sxy[k]);
                        }
                    }
                    setSXY4(p, sxy[0], sxy[1], sxy[3], sxy[4]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, cell.uv0[0], cell.uv0[1], ua, va, ub, vb, ue, ve);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, cell.c[0], m[0], m[1], m[4]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        setABR(p, abr);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        p++;
                    }
                    setSXY4(p, sxy[1], sxy[2], sxy[4], sxy[5]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, ua, va, cell.uv1[0], cell.uv1[1], ue, ve, uc, vc);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, m[0], cell.c[1], m[4], m[2]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        setABR(p, abr);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        p++;
                    }
                    setSXY4(p, sxy[3], sxy[4], sxy[6], sxy[7]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, ub, vb, ue, ve, cell.uv2[0], cell.uv2[1], ud, vd);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, m[1], m[4], cell.c[2], m[3]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        setABR(p, abr);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        p++;
                    }
                    setSXY4(p, sxy[4], sxy[5], sxy[7], sxy[8]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, ue, ve, uc, vc, ud, vd, cell.uv3[0], cell.uv3[1]);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, m[4], m[2], m[3], cell.c[3]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        setABR(p, abr);
                        p++;
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[3], sxy[6]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], ub, vb, cell.uv2[0], cell.uv2[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[0], m[1], cell.c[2]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[2], sxy[8], sxy[5]);
                        setUV3(t, cell.uv1[0], cell.uv1[1], cell.uv3[0], cell.uv3[1], uc, vc);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[1], cell.c[3], m[2]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[2], sxy[1]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], cell.uv1[0], cell.uv1[1], ua, va);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[0], cell.c[1], m[0]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[6], sxy[7], sxy[8]);
                        setUV3(t, cell.uv2[0], cell.uv2[1], ud, vd, cell.uv3[0], cell.uv3[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[2], m[3], cell.c[3]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                } else {
                    copyUV4(p, cells[n]);
                    func_8001C244(k0, (CVECTOR *)&col, &cells[n].c[0]);
                    func_8001C244(k1, (CVECTOR *)&col, &cells[n].c[1]);
                    func_8001C244(k2, (CVECTOR *)&col, &cells[n].c[2]);
                    func_8001C244(k3, (CVECTOR *)&col, &cells[n].c[3]);
                    setColor4(p, k0[0], k1[0], k2[0], k3[0]);
                    setPolyGT4(p);
                    AddPrim(ot + z + pri, p);
                    if (semi) {
                        func_80011474(p, 1);
                    }
                    setABR(p, abr);
                    p++;
                }
            }
        }
    }
    {
        POLY_GT4 **pp = (POLY_GT4 **)&D_1F800014;

        UNUSED_SLOT();
        *pp = p;
    }
}

/* As groundDrawCells, with fog. */
void groundDrawCellsFog(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR k0[1], k1[1], k2[1], k3[1];
    s32 sz[4];
    GroundCell cell;
    s32 sxy[9];
    CVECTOR g[0x10];
    s32 d0, d1, d2, z, d3, col, x, y, n;
    u16 semi = D_800D9AAA;
    s16 abr = D_800D9AAC;
    u8 ua, va, ub, vb, uc, vc, ud, vd, ue, ve;
    s16 pri = D_800D9AA8;
    s32 i, j, k;
    POLY_GT4 *p;

    n = 0;
    p = (POLY_GT4 *)D_1F800014;
    col = D_800D9AB0;
    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                v[0].vx = x;
                v[0].vz = y;
                v[1].vx = x + 0x400;
                v[1].vz = y;
                v[2].vx = x;
                v[2].vz = y - 0x400;
                v[3].vx = x + 0x400;
                v[3].vz = y - 0x400;
                gte_ldv0(&v[0]);
                gte_rtps();
                gte_stdp(&d0);
                gte_ldv0(&v[1]);
                gte_rtps();
                gte_stdp(&d1);
                gte_ldv0(&v[2]);
                gte_rtps();
                gte_stdp(&d2);
                gte_nclip();
                gte_stopz(&z);
                if (z <= 0) {
                    continue;
                }
                gte_stsz3c(sz);
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_ldv0(&v[3]);
                gte_rtps();
                gte_stdp(&d3);
                gte_stsxy(&p->x3);
                if (isLeftOfScreen(p)) {
                    continue;
                }
                if (isAboveScreen(p)) {
                    continue;
                }
                gte_stsz(&sz[3]);
                z = sz[0];
                if (z < sz[1]) {
                    z = sz[1];
                }
                if (z < sz[2]) {
                    z = sz[2];
                }
                if (z < sz[3]) {
                    z = sz[3];
                }
                z >>= 2;
                z >>= D_800A1204;
                if (z >> (0xE - D_800A1204)) {
                    continue;
                }
                if (z < 0) {
                    continue;
                }
                if (z < 0x200) {
                    cell = cells[n];
                    func_8001C244(&cell.c[0], (CVECTOR *)&col, &cell.c[0]);
                    func_8001C244(&cell.c[1], (CVECTOR *)&col, &cell.c[1]);
                    func_8001C244(&cell.c[2], (CVECTOR *)&col, &cell.c[2]);
                    func_8001C244(&cell.c[3], (CVECTOR *)&col, &cell.c[3]);
                    ua = (u32)(cell.uv0[0] + cell.uv1[0]) >> 1;
                    va = (u32)(cell.uv0[1] + cell.uv1[1]) >> 1;
                    ub = (u32)(cell.uv0[0] + cell.uv2[0]) >> 1;
                    vb = (u32)(cell.uv0[1] + cell.uv2[1]) >> 1;
                    uc = (u32)(cell.uv1[0] + cell.uv3[0]) >> 1;
                    vc = (u32)(cell.uv1[1] + cell.uv3[1]) >> 1;
                    ud = (u32)(cell.uv2[0] + cell.uv3[0]) >> 1;
                    vd = (u32)(cell.uv2[1] + cell.uv3[1]) >> 1;
                    ue = (u32)(ub + uc) >> 1;
                    ve = (u32)(vb + vc) >> 1;
                    g[0] = cell.c[0];
                    g[2] = cell.c[1];
                    g[6] = cell.c[2];
                    g[8] = cell.c[3];
                    middleColor(g[1], cell.c[0], cell.c[1]);
                    middleColor(g[3], cell.c[0], cell.c[2]);
                    middleColor(g[5], cell.c[1], cell.c[3]);
                    middleColor(g[7], cell.c[2], cell.c[3]);
                    middleColor(g[4], g[1], g[2]);
                    k = 0;
                    for (i = 0; i < 3; i++) {
                        for (j = 0; j < 3; j++, k++) {
                            v[0].vx = x + j * 0x200;
                            v[0].vz = y - i * 0x200;
                            gte_ldv0(&v[0]);
                            gte_rtps();
                            gte_stsxy(&sxy[k]);
                            gte_stdp(&d0);
                            DpqColor(&g[k], d0, &g[k]);
                        }
                    }
                    setSXY4(p, sxy[0], sxy[1], sxy[3], sxy[4]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, cell.uv0[0], cell.uv0[1], ua, va, ub, vb, ue, ve);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, g[0], g[1], g[3], g[4]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        setABR(p, abr);
                        p++;
                    }
                    setSXY4(p, sxy[1], sxy[2], sxy[4], sxy[5]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, ua, va, cell.uv1[0], cell.uv1[1], ue, ve, uc, vc);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, g[1], g[2], g[4], g[5]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        setABR(p, abr);
                        p++;
                    }
                    setSXY4(p, sxy[3], sxy[4], sxy[6], sxy[7]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, ub, vb, ue, ve, cell.uv2[0], cell.uv2[1], ud, vd);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, g[3], g[4], g[6], g[7]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        setABR(p, abr);
                        p++;
                    }
                    setSXY4(p, sxy[4], sxy[5], sxy[7], sxy[8]);
                    if (!isLeftOfScreen(p) && !isAboveScreen(p)) {
                        setUV4(p, ue, ve, uc, vc, ud, vd, cell.uv3[0], cell.uv3[1]);
                        p->clut = cell.clut;
                        p->tpage = cell.tpage;
                        setColor4(p, g[4], g[5], g[7], g[8]);
                        setPolyGT4(p);
                        AddPrim(ot + z + pri, p);
                        if (semi) {
                            func_80011474(p, 1);
                        }
                        setABR(p, abr);
                        p++;
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[3], sxy[6]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], ub, vb, cell.uv2[0], cell.uv2[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[0], g[3], g[6]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[2], sxy[8], sxy[5]);
                        setUV3(t, cell.uv1[0], cell.uv1[1], cell.uv3[0], cell.uv3[1], uc, vc);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[2], g[8], g[5]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[2], sxy[1]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], cell.uv1[0], cell.uv1[1], ua, va);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[0], g[2], g[1]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)p;

                        p = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[6], sxy[7], sxy[8]);
                        setUV3(t, cell.uv2[0], cell.uv2[1], ud, vd, cell.uv3[0], cell.uv3[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[6], g[7], g[8]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            func_80011474(t, 1);
                        }
                        setABR(t, abr);
                    }
                } else {
                    func_8001C244(k0, (CVECTOR *)&col, &cells[n].c[0]);
                    func_8001C244(k1, (CVECTOR *)&col, &cells[n].c[1]);
                    func_8001C244(k2, (CVECTOR *)&col, &cells[n].c[2]);
                    func_8001C244(k3, (CVECTOR *)&col, &cells[n].c[3]);
                    DpqColor(k0, d0, &p->r0);
                    DpqColor(k1, d1, (CVECTOR *)&p->r1);
                    DpqColor(k2, d2, (CVECTOR *)&p->r2);
                    DpqColor(k3, d3, (CVECTOR *)&p->r3);
                    copyUV4(p, cells[n]);
                    p->tpage = cells[n].tpage;
                    p->clut = cells[n].clut;
                    setPolyGT4(p);
                    AddPrim(ot + z + pri, p);
                    if (semi) {
                        func_80011474(p, 1);
                    }
                    setABR(p, abr);
                    p++;
                }
            }
        }
    }
    {
        POLY_GT4 **pp = (POLY_GT4 **)&D_1F800014;

        UNUSED_SLOT();
        *pp = p;
    }
}

/* As groundDrawCells, but every cell is cut into four strips. */
void groundDrawCellsFine(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR k0[1], k1[1], k2[1], k3[1];
    s32 ua[5];
    s32 va[5];
    s32 ub[5];
    s32 vb[5];
    CVECTOR ca[5];
    CVECTOR cb[5];
    s32 col, flg, z, y;
    GroundCell *c;
    s32 n;
    s16 pri = D_800D9AA8;
    u16 semi = D_800D9AAA;
    s16 abr = D_800D9AAC;
    s32 x, i, w;
    POLY_GT4 *p;

    n = 0;
    p = (POLY_GT4 *)D_1F800014;
    col = D_800D9AB0;
    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            w = 0x400;
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                c = &cells[n];
                ua[0] = c->uv0[0];
                va[0] = c->uv0[1];
                ub[0] = c->uv1[0];
                vb[0] = c->uv1[1];
                ua[4] = c->uv2[0];
                va[4] = c->uv2[1];
                ub[4] = c->uv3[0];
                vb[4] = c->uv3[1];
                ua[1] = (u32)(ua[4] + ua[0] * 3) >> 2;
                va[1] = (u32)(va[4] + va[0] * 3) >> 2;
                ub[1] = (u32)(ub[4] + ub[0] * 3) >> 2;
                vb[1] = (u32)(vb[4] + vb[0] * 3) >> 2;
                ua[2] = (u32)(ua[4] + ua[0]) >> 1;
                va[2] = (u32)(va[4] + va[0]) >> 1;
                ub[2] = (u32)(ub[4] + ub[0]) >> 1;
                vb[2] = (u32)(vb[4] + vb[0]) >> 1;
                ua[3] = (u32)(ua[4] * 3 + ua[0]) >> 2;
                va[3] = (u32)(va[4] * 3 + va[0]) >> 2;
                ub[3] = (u32)(ub[4] * 3 + ub[0]) >> 2;
                vb[3] = (u32)(vb[4] * 3 + vb[0]) >> 2;
                func_8001C244(k0, (CVECTOR *)&col, &c->c[0]);
                func_8001C244(k1, (CVECTOR *)&col, &c->c[1]);
                func_8001C244(k2, (CVECTOR *)&col, &c->c[2]);
                func_8001C244(k3, (CVECTOR *)&col, &c->c[3]);
                ca[0] = k0[0];
                cb[0] = k1[0];
                ca[4] = k2[0];
                cb[4] = k3[0];
                quarterColor(ca[1], ca[4], ca[0]);
                quarterColor(cb[1], cb[4], cb[0]);
                middleColorU(ca[2], ca[4], ca[0]);
                middleColorU(cb[2], cb[4], cb[0]);
                quarterColor(ca[3], ca[0], ca[4]);
                quarterColor(cb[3], cb[0], cb[4]);
                for (i = 0; i < 4; i++) {
                    v[0].vx = x;
                    v[0].vz = y - i * 0x100;
                    v[1].vx = x + w;
                    v[1].vz = y - i * 0x100;
                    v[2].vx = x;
                    v[2].vz = y - (i + 1) * 0x100;
                    v[3].vx = x + w;
                    v[3].vz = y - (i + 1) * 0x100;
                    gte_ldv3(&v[0], &v[1], &v[2]);
                    gte_rtpt();
                    gte_stflg(&flg);
                    if (flg < 0) {
                        continue;
                    }
                    gte_nclip();
                    gte_stopz(&z);
                    if (z <= 0) {
                        continue;
                    }
                    gte_stsxy3(&p->x0, &p->x1, &p->x2);
                    gte_ldv0(&v[3]);
                    gte_rtps();
                    gte_stsxy(&p->x3);
                    if (isLeftOfScreen(p)) {
                        continue;
                    }
                    if (isAboveScreen(p)) {
                        continue;
                    }
                    gte_avsz3();
                    gte_stotz(&z);
                    z >>= D_800A1204;
                    if (z >> (0xE - D_800A1204)) {
                        continue;
                    }
                    setUV4(p, ua[i], va[i], ub[i], vb[i], ua[i + 1], va[i + 1], ub[i + 1], vb[i + 1]);
                    p->tpage = c->tpage;
                    p->clut = c->clut;
                    *(CVECTOR *)&p->r0 = ca[i];
                    *(CVECTOR *)&p->r1 = cb[i];
                    *(CVECTOR *)&p->r2 = ca[i + 1];
                    *(CVECTOR *)&p->r3 = cb[i + 1];
                    setPolyGT4(p);
                    AddPrim(ot + z + pri, p);
                    if (semi) {
                        func_80011474(p, 1);
                    }
                    setABR(p, abr);
                    p++;
                }
            }
        }
    }
    {
        POLY_GT4 **pp = (POLY_GT4 **)&D_1F800014;

        UNUSED_SLOT();
        *pp = p;
    }
}

/* As groundDrawCellsFine, with fog. */
void groundDrawCellsFineFog(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR k0[1], k1[1], k2[1], k3[1];
    s32 ua[5];
    s32 va[5];
    s32 ub[5];
    s32 vb[5];
    CVECTOR ca[5];
    CVECTOR cb[5];
    s32 col, flg, dp0, dp1, dp2, z, dp3, y;
    GroundCell *c;
    s32 n;
    s16 pri = D_800D9AA8;
    u16 semi = D_800D9AAA;
    s16 abr = D_800D9AAC;
    s32 x, i;
    POLY_GT4 *p;

    n = 0;
    p = (POLY_GT4 *)D_1F800014;
    col = D_800D9AB0;
    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                c = &cells[n];
                ua[0] = c->uv0[0];
                va[0] = c->uv0[1];
                ub[0] = c->uv1[0];
                vb[0] = c->uv1[1];
                ua[4] = c->uv2[0];
                va[4] = c->uv2[1];
                ub[4] = c->uv3[0];
                vb[4] = c->uv3[1];
                ua[1] = (u32)(ua[4] + ua[0] * 3) >> 2;
                va[1] = (u32)(va[4] + va[0] * 3) >> 2;
                ub[1] = (u32)(ub[4] + ub[0] * 3) >> 2;
                vb[1] = (u32)(vb[4] + vb[0] * 3) >> 2;
                ua[2] = (u32)(ua[4] + ua[0]) >> 1;
                va[2] = (u32)(va[4] + va[0]) >> 1;
                ub[2] = (u32)(ub[4] + ub[0]) >> 1;
                vb[2] = (u32)(vb[4] + vb[0]) >> 1;
                ua[3] = (u32)(ua[4] * 3 + ua[0]) >> 2;
                va[3] = (u32)(va[4] * 3 + va[0]) >> 2;
                ub[3] = (u32)(ub[4] * 3 + ub[0]) >> 2;
                vb[3] = (u32)(vb[4] * 3 + vb[0]) >> 2;
                func_8001C244(k0, (CVECTOR *)&col, &c->c[0]);
                func_8001C244(k1, (CVECTOR *)&col, &c->c[1]);
                func_8001C244(k2, (CVECTOR *)&col, &c->c[2]);
                func_8001C244(k3, (CVECTOR *)&col, &c->c[3]);
                ca[0] = k0[0];
                cb[0] = k1[0];
                ca[4] = k2[0];
                cb[4] = k3[0];
                quarterColor(ca[1], ca[4], ca[0]);
                quarterColor(cb[1], cb[4], cb[0]);
                middleColorU(ca[2], ca[4], ca[0]);
                middleColorU(cb[2], cb[4], cb[0]);
                quarterColor(ca[3], ca[0], ca[4]);
                quarterColor(cb[3], cb[0], cb[4]);
                for (i = 0; i < 4; i++) {
                    v[0].vx = x;
                    v[0].vz = y - i * 0x100;
                    v[1].vx = x + 0x400;
                    v[1].vz = y - i * 0x100;
                    v[2].vx = x;
                    v[2].vz = y - (i + 1) * 0x100;
                    v[3].vx = x + 0x400;
                    v[3].vz = y - (i + 1) * 0x100;
                    gte_ldv0(&v[0]);
                    gte_rtps();
                    gte_stflg(&flg);
                    if (flg & 0x80000000) {
                        continue;
                    }
                    gte_stdp(&dp0);
                    gte_ldv0(&v[1]);
                    gte_rtps();
                    gte_stflg(&flg);
                    if (flg & 0x80000000) {
                        continue;
                    }
                    gte_stdp(&dp1);
                    gte_ldv0(&v[2]);
                    gte_rtps();
                    gte_stflg(&flg);
                    if (flg & 0x80000000) {
                        continue;
                    }
                    gte_stdp(&dp2);
                    gte_nclip();
                    gte_stopz(&z);
                    if (z <= 0) {
                        continue;
                    }
                    gte_stsxy3(&p->x0, &p->x1, &p->x2);
                    gte_ldv0(&v[3]);
                    gte_rtps();
                    gte_stdp(&dp3);
                    gte_stsxy(&p->x3);
                    if (isLeftOfScreen(p)) {
                        continue;
                    }
                    if (isAboveScreen(p)) {
                        continue;
                    }
                    gte_avsz3();
                    gte_stotz(&z);
                    z >>= D_800A1204;
                    if (z >> (0xE - D_800A1204)) {
                        continue;
                    }
                    setUV4(p, ua[i], va[i], ub[i], vb[i], ua[i + 1], va[i + 1], ub[i + 1], vb[i + 1]);
                    p->tpage = c->tpage;
                    p->clut = c->clut;
                    DpqColor(&ca[i], dp0, &p->r0);
                    DpqColor(&cb[i], dp1, (CVECTOR *)&p->r1);
                    DpqColor(&ca[i + 1], dp2, (CVECTOR *)&p->r2);
                    DpqColor(&cb[i + 1], dp3, (CVECTOR *)&p->r3);
                    setPolyGT4(p);
                    AddPrim(ot + z + pri, p);
                    if (semi) {
                        func_80011474(p, 1);
                    }
                    setABR(p, abr);
                    p++;
                }
            }
        }
    }
    {
        POLY_GT4 **pp = (POLY_GT4 **)&D_1F800014;

        UNUSED_SLOT();
        *pp = p;
    }
}

/* Free a ground. */
void groundFree(Ground *g) {
    func_8003D504(g->verts);
    if (g->prims4) {
        func_8003D504(g->prims4);
    }
    if (g->prims20) {
        func_8003D504(g->prims20);
    }
    func_8003D504(g->cells);
    func_8003D504(g);
}

/* Make a ground out of a model: quads go into the grid, triangles stay as they are. */
Ground *groundMake(Model *s, s32 h) {
    s32 *l = s->prims;
    SVECTOR *v = s->verts;
    Ground *o = func_8003D8F4(sizeof(Ground), h, 6);
    s32 n;

    o->verts = func_8003D8F4(s->nverts * sizeof(SVECTOR), h, 6);
    memcpy(o->verts, v, s->nverts * sizeof(SVECTOR));
    o->nverts = s->nverts;
    o->hE = s->nfaces;
    o->flags = s->flags;
    o->color = s->color;
    o->cells = func_8003D8F4(100 * sizeof(GroundCell), h, 6);
    o->nprims20 = 0;
    o->prims20 = 0;
    o->nprims4 = 0;
    o->prims4 = 0;
    n = *l++;
    while (n != 0) {
        switch (((PrimList *)l)->type) {
        case 0x24:
            o->nprims4 = ((PrimList *)l)->count;
            o->prims4 = func_8003D8F4(((PrimList *)l)->count * sizeof(ModelFT3), h, 6);
            memcpy(o->prims4, ((PrimList *)l)->data, ((PrimList *)l)->count * sizeof(ModelFT3));
            break;
        case 0x2C:
            groundSortFlat(v, ((PrimList *)l)->count, ((PrimList *)l)->data, o->cells);
            break;
        case 0x34:
            o->nprims20 = ((PrimList *)l)->count;
            o->prims20 = func_8003D8F4(((PrimList *)l)->count * sizeof(ModelGT3), h, 6);
            memcpy(o->prims20, ((PrimList *)l)->data, ((PrimList *)l)->count * sizeof(ModelGT3));
            break;
        case 0x3C:
            groundSortShaded(v, ((PrimList *)l)->count, ((PrimList *)l)->data, o->cells);
            break;
        }
        l += 2;
        n--;
    }
    return o;
}

/* Sort flat quads of the ground into the grid, 10 cells wide. */
void groundSortFlat(SVECTOR *v, u16 n, ModelFT4 *f, GroundCell *o) {
    SVECTOR a, b, c, d;
    s32 x, z, k, i;
    GroundCell *q;

    k = n;
    while (k != 0) {
        a = v[f->i[0]];
        b = v[f->i[1]];
        c = v[f->i[2]];
        d = v[f->i[3]];
        a.vx += 0x1400;
        a.vz -= 0x1400;
        b.vx += 0x1400;
        b.vz -= 0x1400;
        c.vx += 0x1400;
        c.vz -= 0x1400;
        d.vx += 0x1400;
        d.vz -= 0x1400;
        x = ((a.vx + b.vx + c.vx + d.vx) >> 2) / 1024;
        z = -(((a.vz + b.vz + c.vz + d.vz) >> 2) / 1024);
        q = &o[x + z * 10];
        *(s32 *)q->uv0 = *(s32 *)f->uv0;
        *(s32 *)q->uv1 = *(s32 *)f->uv1;
        *(s32 *)q->uv2 = *(s32 *)f->uv2;
        q->c[0] = f->c;
        q->c[1] = f->c;
        q->c[2] = f->c;
        q->c[3] = f->c;
        f++;
        k--;
    }
}

/* Sort shaded quads of the ground into the grid. */
void groundSortShaded(SVECTOR *v, u16 n, ModelGT4 *f, GroundCell *o) {
    SVECTOR a, b, c, d;
    s32 x, z, k, i;
    GroundCell *q;

    for (k = n; k != 0; k--, f++) {
        a = v[f->i[0]];
        b = v[f->i[1]];
        c = v[f->i[2]];
        d = v[f->i[3]];
        a.vx += 0x1400;
        a.vz -= 0x1400;
        b.vx += 0x1400;
        b.vz -= 0x1400;
        c.vx += 0x1400;
        c.vz -= 0x1400;
        d.vx += 0x1400;
        d.vz -= 0x1400;
        x = ((a.vx + b.vx + c.vx + d.vx) >> 2) / 1024;
        z = -(((a.vz + b.vz + c.vz + d.vz) >> 2) / 1024);
        q = &o[x + z * 10];
        *(s32 *)q->uv0 = *(s32 *)f->uv0;
        *(s32 *)q->uv1 = *(s32 *)f->uv1;
        *(s32 *)q->uv2 = *(s32 *)f->uv2;
        q->c[0] = f->c[0];
        q->c[1] = f->c[1];
        q->c[2] = f->c[2];
        q->c[3] = f->c[3];
    }
}

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800A3E3C", func_800A8798);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800A3E3C", func_800A8D98);

/* Take a number out of the list and end its task. */
void numberRemove(ShownValue *n) {
    ShownValue *p = D_800D8690;
    ShownValue *prev = 0; /* BUG: never set, so taking out one drops all in front of it, too */

    while (p) {
        if (p == n) {
            if (prev) {
                prev->next = n->next;
            } else {
                D_800D8690 = n->next;
            }
        }
        p = p->next;
    }
    func_80033F20(n);
}

/* Task: keep the place of a number for a while. */
void numberTask(ShownValue *p) {
    p->time -= D_1F800010;
    if (p->time < 0) {
        numberRemove(p);
    }
}

/* Find a place on the screen for a number of len digits over a character: o is the offset, the return value how long
 * to wait, longer for each number that is in the way. */
s32 numberFindPlace(BattleChar *c, DVECTOR *o, s32 len) {
    SVECTOR v[3];
    VECTOR w;
    MATRIX m;
    RECT r;
    ShownValue *p, *q;
    s16 h;
    s32 wait = 0, unused;

    func_800324F0(c->actor, 0xB, v, &m);
    ApplyMatrix(D_8007ED6C, v, &w);
    w.vx += D_8007ED6C->t[0];
    w.vy += D_8007ED6C->t[1];
    w.vz += D_8007ED6C->t[2];
    h = D_8006B230;
    if (__builtin_abs(w.vz) < h >> 2) {
        w.vz = h >> 2;
    }
    v[0].vx = w.vx * h / __builtin_abs(w.vz);
    v[0].vy = w.vy * h / __builtin_abs(w.vz);
    if (v[0].vx > 0x82) {
        v[0].vx = 0x82;
    }
    if (v[0].vx < -0x82) {
        v[0].vx = -0x82;
    }
    if (v[0].vy > 0x28) {
        v[0].vy = 0x28;
    }
    if (v[0].vy < -0x5A) {
        v[0].vy = -0x5A;
    }
    o->vx = v[0].vx << D_1F800000;
    o->vy = v[0].vy << D_1F800000;
    r.w = len * 11;
    r.h = 12;
    r.x = v[0].vx - r.w;
    r.y = v[0].vy;
    for (p = D_800D8690; p != 0; p = p->next) {
        if (r.x < p->r.x + p->r.w && p->r.x < r.x + r.w && r.y < p->r.y + p->r.h && p->r.y < r.y + r.h) {
            wait += 0x10;
        }
    }
    q = func_8003C630(sizeof(ShownValue), numberTask);
    q->next = D_800D8690;
    q->time = 0x40;
    q->r = r;
    D_800D8690 = q;
    return wait;
}

/* Show the number of a character: HP lost or won, or that it was missed. */
void numberShow(BattleChar *c) {
    u8 digits[8];
    DVECTOR v;
    s32 wait = 0;
    Resource *res;
    s32 life, i, x;
    s32 n;
    ParticleGen *gen;
    s16 *code;
    Particle *q;

    switch (c->h10) {
    case 3:
        res = func_8004227C(10, 0x76696167, D_800DDF38->flags & 0x3F); /* "gaiv" */
        break;
    case 1:
        res = func_8004227C(10, 0x76727567, D_800DDF38->flags & 0x3F); /* "gurv" */
        break;
    default:
        res = func_8004227C(10, 0x766D6164, D_800DDF38->flags & 0x3F); /* "damv" */
        break;
    }
    gen = func_80041F6C(res);
    code = func_80030814(gen->script, PTC_LIFE);
    n = (u16)c->h2A;
    life = code[1];
    v.vx = 0;
    v.vy = 0;
    if (c->h10 == 2) {
        q = func_80034024(gen);
        if (q != 0) {
            func_8003B134(q, digitFirstPart);
            q->h7A = 0xB; /* the picture behind the ten digits */
            if (D_800D868C != 0) {
                wait = numberFindPlace(c, &v, 3);
            }
            q->x += v.vx << 16;
            q->y += v.vy << 16;
            q->ground = wait;
        }
    } else if (n != 0xFFFF) {
        func_80029AA4(n, digits, 4, 0, 0);
        if (D_800D868C != 0) {
            wait = numberFindPlace(c, &v, digits[0]);
        }
        x = -(digits[0] * 0xC0);
        i = digits[0];
        for (; i != 0; i--) {
            n = digits[i];
            q = func_80034024(gen);
            if (q == 0) {
                break;
            }
            q->h7A = n + 1;
            q->x -= x << 16;
            func_8003B134(q, digitFirstPart);
            q->x += v.vx << 16;
            q->y += v.vy << 16;
            q->ground = i * 4 + wait;
            x += 0x180;
        }
        code[1] = life; /* nothing has changed it */
    }
}

/* A number over a target. With several targets the numbers stay on the screen and apart. */
void numberShowTarget(BattleChar *c) {
    if (func_800309D0(1)) {
        D_800D868C = 1;
    } else {
        D_800D868C = 0;
    }
    numberShow(c);
}

/* A number over the caster. */
void numberShowCaster(BattleChar *c) {
    D_800D868C = 1;
    numberShow(c);
}

/* Particle: the second part of a digit; at its end the third one ("dam2") takes over. */
void digitSecondPart(Particle *a) {
    if ((u8)func_8003B9A8(a)) {
        Particle *p = func_80034024(func_80041F6C(func_8004227C(10, 0x326D6164, D_800DDF38->flags & 0x3F)));

        if (p) {
            p->x = 0;
            p->y = 0;
            p->z = 0;
            p->h50 = 0x1000;
            p->h52 = 0x1000;
            p->h54 = 0x1000;
            p->x = a->x;
            p->y = a->y;
            p->z = a->z;
            p->res = a->res;
            p->h7A = a->h7A;
            p->v68 = a->v68;
            func_8003B210(p);
        }
    }
    func_80043B30(a);
}

/* Particle: wait, then the first part of a digit; at its end the second one ("dam1") takes over. */
void digitFirstPart(Particle *a) {
    s16 wait = a->ground;    /* it does not bounce, so the field is free */

    if (wait > 0) {
        wait -= D_1F800010;
        if (wait < 0) {
            wait = 0;
        }
        a->ground = wait;
        return;
    }
    if ((u8)func_8003B9A8(a)) {
        Particle *p = func_80034024(func_80041F6C(func_8004227C(10, 0x316D6164, D_800DDF38->flags & 0x3F)));

        if (p) {
            p->x = a->x;
            p->y = a->y;
            p->z = 0;
            p->h50 = 0x1000;
            p->h52 = 0x1000;
            p->h54 = 0x1000;
            p->res = a->res;
            p->h7A = a->h7A;
            p->v68 = a->v68;
            func_8003B134(p, digitSecondPart);
            func_8003B210(p);
        }
    }
    func_80043B30(a);
}

/* The decoration of the background off: all generators "bti0" stop (command EFC_BG_DECORE_OFF). */
void bgDecoreOff(void) {
    Resource *r;

    func_8002CA14(0x30697462);
    r = 0;
    while ((r = func_8004208C(r, 10, 0x30697462)) != 0) {
        ParticleGen *g = func_80041F6C(r);

        if (!(g->flags & 1)) {
            func_8003BEC4(g, 1);
        }
    }
    D_8006B440 = 1;
    D_800D8698 = 0;
}

/* ... on: they go on (EFC_BG_DECORE_ON). */
void bgDecoreOn(void) {
    Resource *r;

    func_8002CA80(0x30697462);
    r = 0;
    while ((r = func_8004208C(r, 10, 0x30697462)) != 0) {
        ParticleGen *g = func_80041F6C(r);

        if (g->flags & 1) {
            func_8003BEC4(g, 0);
        }
    }
    D_8006B440 = 0;
}

/* There is never another one in the list of all. */
s32 otherBattleChar(void) {
    return 0;
}

/* The target that is no character, or 0. */
BattleChar *otherTarget(void) {
    if (D_800D9AE8.actor == 0) {
        return 0;
    }
    return &D_800D9AE8;
}

/* The caster that is no character, or 0. */
BattleChar *otherCaster(void) {
    if (D_800D9AB8.actor == 0) {
        return 0;
    }
    return &D_800D9AB8;
}

/* Set that target; enemy: it stands on that side. */
void otherTargetSet(Actor *a, s32 enemy) {
    BattleChar *c = &D_800D9AE8;

    func_8003F884(c, sizeof(BattleChar));
    D_800D9AE8.actor = a;
    if (enemy) {
        c->w14 |= 0x80;
    } else {
        c->w14 &= ~0x80;
    }
}

/* Set that caster. */
void otherCasterSet(Actor *a, s32 enemy) {
    BattleChar *c = &D_800D9AB8;

    func_8003F884(c, sizeof(BattleChar));
    D_800D9AB8.actor = a;
    if (enemy) {
        c->w14 |= 0x80;
    } else {
        c->w14 &= ~0x80;
    }
}

/* Point the camera from a to b, but not from too close; speed 0: at once. */
void cameraLookFromTo(BattleChar *a, BattleChar *b, s32 speed) {
    SVECTOR p;
    SVECTOR q;
    MATRIX m;
    VECTOR d;
    VECTOR e;
    Actor *o = a->actor;
    Actor *t = b->actor;
    s32 r;

    D_8006B22C = 0;
    func_800324F0(t, 3, &q, &m);
    if (t == o) {
        func_800324F0(o, 2, &p, &m);
        do { /* FAKE */
            p.vz += (func_80025114(o->rot.vy + 0x800) * 0x900) / 4096;
            p.vx += (func_80025044(o->rot.vy + 0x800) * 0x900) / 4096;
        } while (0);
    } else {
        func_800324F0(o, 2, &p, &m);
    }
    d.vx = q.vx - p.vx;
    d.vy = q.vy - p.vy;
    d.vz = q.vz - p.vz;
    Square0(&d, &e);
    if (SquareRoot0(e.vx + e.vy + e.vz) < 0xA00) {
        r = func_80027684(p.vz - q.vz, p.vx - q.vx);
        p.vx = q.vx + func_80025114(r) * 0x900 / 4096;
        p.vz = q.vz + func_80025044(r) * 0x900 / 4096;
    }
    if (speed != 0) {
        func_80032E60(&p, &q, 0x200, speed);
    } else {
        D_8006B21C.vx = q.vx;
        D_8006B21C.vy = q.vy;
        D_8006B21C.vz = q.vz;
        D_8006B214.vx = p.vx;
        D_8006B214.vy = p.vy;
        D_8006B214.vz = p.vz;
        func_800318BC();
    }
}

/* Wait for the TV, so that a frame takes as long as the scene asks for. */
void battleVSync(void) {
    s32 m;

    if (D_8006B47C == 0 || (m = D_8006B47D) == 1) {
        m = 0;
    }
    VSync(m);
}

/* Free the effect with which the battle starts. */
void battleOpeningFree(void) {
    if (D_800D8694) {
        func_80041C0C(D_800D8694);
        D_800D8694 = 0;
    }
}

/* Turn everyone to the other side: targets to the middle of the casters and the other way round. */
void fightersFaceEachOther(void) {
    MATRIX m4, m3;
    SVECTOR a, b;
    BattleChar *c;
    Actor *k;
    s32 i;

    func_80031AC0(&m3, 3, 0);
    func_80031AC0(&m4, 4, 0);
    a.vx = m3.t[0];
    a.vy = m3.t[1];
    a.vz = m3.t[2];
    b.vx = m4.t[0];
    b.vy = m4.t[1];
    b.vz = m4.t[2];
    for (i = 0;; i++) {
        c = func_800309D0(i);
        if (c == 0) {
            break;
        }
        k = c->actor;
        if (a.vz == k->pos.vz >> 12 && a.vx == k->pos.vx >> 12) {
            k->rot.vy = -func_80027684(-a.vz, -a.vx) - 0x400;
        } else {
            k->rot.vy = -func_80027684(a.vz - (k->pos.vz >> 12), a.vx - (k->pos.vx >> 12)) - 0x400;
        }
    }
    for (i = 0;; i++) {
        c = func_8003099C(i);
        if (c == 0) {
            break;
        }
        k = c->actor;
        if (b.vz == k->pos.vz >> 12 && b.vx == k->pos.vx >> 12) {
            k->rot.vy = -func_80027684(-b.vz, -b.vx) - 0x400;
        } else {
            k->rot.vy = -func_80027684(b.vz - (k->pos.vz >> 12), b.vx - (k->pos.vx >> 12)) - 0x400;
        }
    }
}

/* Before an action with an effect: keep each character's flags, start to load what the caster needs. */
void actionPrepare(void) {
    BattleChar *p, *o;
    Actor *w;
    s32 i;
    Resource *t;

    p = func_8003099C(0);
    if (getAction() != 0 && getAction()->kind == 2 && p != 0 && p->hE != 0) {
        for (i = 0; (o = func_80030934(i)) != 0; i++) {
            w = o->actor;
            if (w->flags & 1) {
                o->w14 |= 0x100;
            } else {
                o->w14 &= ~0x100;
            }
            if (w->flags & 0x200) {
                o->w14 |= 0x1000000;
            } else {
                o->w14 &= ~0x1000000;
            }
        }
        func_80029F58(0);
        func_80032D78(0);
        if (D_800D8698 == 0) {
            func_8004A87C(0, 0x6D, 0xE6);
        }
        if (p->b2F != 0x3F && p->b2F != 0) {
            t = func_80041F0C(0x25, (D_800D9B18 << 24) + 0x30306863); /* "ch00", "ch01" ... */
            if (t != 0) {
                D_8006AF54 = func_80033974(func_80041F6C(t), 1);
                if (p->h18 > 0x40) {
                    func_8003F940(0x6E69736D, 0x100, 0x80, 0x7F); /* "msin" */
                } else {
                    func_8003F940(0x676E6973, 0x100, 0x80, 0x7F); /* "sing" */
                }
            }
        }
        func_8002B41C();
        D_800D9B1C = D_800A125C;
    }
}

/* The second half: give the loaded models to the casters, turn everyone, load the effect program. */
void actionLoadEffect(void) {
    s32 name;
    Resource *h;
    Resource *e;
    s32 i;
    u8 c;

    if (D_8006AF54 != 0) {
        name = 0x30306863;
        name += D_800D9B18 << 24;
        func_80041AEC(D_8006AF54);
        i = 1;
        func_80042004(D_8006AF54);
        func_8002A228(name);
        fightersFaceEachOther();
        h = func_80041F0C(0x10, name);
        while (func_8003099C(i) != 0) {
            e = func_8002AAAC(h, 1);
            func_8002AD1C(func_80041F6C(e), i, 0);
            func_8002A1DC(func_80041F6C(e), e->name);
            i++;
        }
        c = func_8003099C(0)->b2F;
        if (c != 0x3F && c != 0) {
            castersScript5();
        }
    }
    if (getAction() != 0 && getAction()->kind == 2) {
        func_8002E660(func_8003099C(0)->hE - 1);
        if (D_8006AF54 == 0) {
            func_8002BC6C();
        }
    }
}

/* Both halves, each on a stack that is big enough. */
void actionBegin(void) {
    BattleChar *p = func_8003099C(0);
    s32 bit;

    register s32 sp asm("$29");
    D_800D9B18 = 0;
    bit = 1;
    do {
        if (p->b2F & bit) {
            goto found; /* FAKE: a break here would rotate the loop */
        }
        bit <<= 1;
    } while (++D_800D9B18 < 5);
found:
    if (sp < 0) { /* not in the scratchpad yet */
        SetStack(0x1F800380);
        actionPrepare();
        ResetStack();
    } else {
        actionPrepare();
    }
    if (D_8006B476 == 0) {
        SetStack(D_80043A20);
    }
    D_8006B476++;
    actionLoadEffect();
    if (--D_8006B476 == 0) {
        ResetStack();
    }
    if (D_8006B476 < 0) {
        D_8006B476 = 0;
    }
    func_8003BC80(0);
}

/* After an action: put back what actionPrepare has kept. */
void actionRestore(void) {
    s32 i;
    BattleChar *c;
    Actor *o;
    Model *m;

    if (D_8006B3F4 == 0 || D_803483BC == 0) {
        func_8002C130();
    }
    c = func_8003099C(0);
    if (getAction() != 0 && getAction()->kind == 2) {
        D_800D8688 = 100;
        D_800A125C = D_800D9B1C;
        if (D_800D8698 == 0) {
            func_8004A87C(0, 0x60, 0x7F);
        }
        if (c != 0) {
            scriptStart(c->actor, 0xB, 0);
        }
    }
    i = 0;
    if (getAction()->kind == 2) {
        while ((c = func_80030934(i)) != 0) {
            o = c->actor;
            if (((u8 *)&c->w14)[3] & 1) { /* 0x1000000 */
                o->flags |= 0x200;
            } else {
                o->flags &= ~0x200;
            }
            if (o->other != 0) {
                actorFreeShadowCopy(o);
            }
            if (!(c->w14 & 1)) {
                scriptStart(o, 1, 0);
            }
            m = o->held[0].model;
            if (m != 0) {
                m->h26 = 0;
            }
            m = o->held[1].model;
            if (m != 0) {
                m->h26 = 0;
            }
            i++;
        }
    }
}

/* Run actionRestore on its own stack; nested calls keep the current one. */
void actionEnd(void) {
    if (D_8006B476 == 0) {
        SetStack(D_80043A20);
    }
    D_8006B476++;
    actionRestore();
    D_8006B476--;
    if (D_8006B476 == 0) {
        ResetStack();
    }
    if (D_8006B476 < 0) {
        D_8006B476 = 0;
    }
}
