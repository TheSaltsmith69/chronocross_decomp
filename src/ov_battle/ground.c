#include "battle.h"
#include "battle_effect.h"

/* The ground of a battle. */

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
    CVECTOR color;

    memset(box, 0, 8);
    if (!(g->flags & 1)) {
        gGroundTranslucent = g->flags & 2;
        gGroundHow = 0;
        color.r = g->color.r;
        color.g = g->color.g;
        color.b = g->color.b;
        gGroundDepth = gGroundDepthNext;
        gGroundColor = *(s32 *)&color;
        if (gFogOn != 0) {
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
void groundDrawWithHole(Ground *ground, u32 *ot, s16 *box) {
    CVECTOR color;

    gGroundHow = 0;
    gGroundTranslucent = ground->flags & 2;
    color.r = ground->color.r;
    color.g = ground->color.g;
    color.b = ground->color.b;
    gGroundDepth = gGroundDepthNext;
    gGroundColor = *(s32 *)&color;
    if (gFogOn != 0) {
        groundDrawFlatFog(ground->verts, ground->nprims4, ground->prims4, ot);
        if (ground->flags & 0x8000) {
            groundDrawCellsFineFog(ground->cells, ot, box);
        } else {
            groundDrawCellsFog(ground->cells, ot, box);
        }
        groundDrawShadedFog(ground->verts, ground->nprims20, ground->prims20, ot);
        return;
    }
    groundDrawFlat(ground->verts, ground->nprims4, ground->prims4, ot);
    if (ground->flags & 0x8000) {
        groundDrawCellsFine(ground->cells, ot, box);
    } else {
        groundDrawCells(ground->cells, ot, box);
    }
    groundDrawShaded(ground->verts, ground->nprims20, ground->prims20, ot);
}

/* Draw the triangles of one color each that are not in the grid. */
void groundDrawFlat(SVECTOR *v, u16 n, ModelFT3 *face, u32 *ot) {
    CVECTOR mixed[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col;
    POLY_FT3 *poly = (POLY_FT3 *)gPacket;
    s32 i;
    s16 groundDepth, translucent, groundHow;

    groundDepth = gGroundDepth;
    col = gGroundColor;
    translucent = gGroundTranslucent;
    groundHow = gGroundHow;
    for (i = n; i != 0; i--, face++) {
        gte_ldv3(&v[face->i0], &v[face->i1], &v[face->i2]);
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
        gte_stsxy3_ft3(poly);
        gte_avsz3();
        poly->tag.len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) {
            continue;
        }
        copyUV3(poly, face);
        colorMul(&mixed[0], (CVECTOR *)&col, &face->c);
        *(CVECTOR *)&poly->r0 = mixed[0];
        setPolyFT3(poly);
        if (translucent & 0xFFFF) {
            SetSemiTrans(poly, 1);
        }
        setABR(poly, groundHow);
        {
            u32 *otEntry = (u32 *)((groundDepth << 2) + ((otz << 2) + (u32)ot));

            *(u32 *)poly->tag.addr = (*otEntry & 0xFFFFFF) | 0x7000000;
            *otEntry = (u32)poly & 0xFFFFFF;
        }
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* Draw the shaded triangles that are not in the grid. */
void groundDrawShaded(SVECTOR *v, u16 n, ModelGT3 *face, u32 *ot) {
    CVECTOR color0[2], color1[2], color2[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col;
    POLY_GT3 *poly = (POLY_GT3 *)gPacket;
    s32 i;
    s16 groundDepth;
    u16 translucent, groundHow;

    groundDepth = gGroundDepth;
    col = gGroundColor;
    translucent = gGroundTranslucent;
    groundHow = gGroundHow;
    for (i = n; i != 0; i--, face++) {
        gte_ldv3(&v[face->i0], &v[face->i1], &v[face->i2]);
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
        gte_stsxy3_gt3(poly);
        gte_avsz3();
        poly->tag.len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) {
            continue;
        }
        copyUV3(poly, face);
        colorMul(&color0[0], (CVECTOR *)&col, &face->c[0]);
        colorMul(&color1[0], (CVECTOR *)&col, &face->c[1]);
        colorMul(&color2[0], (CVECTOR *)&col, &face->c[2]);
        setColor3(poly, color0[0], color1[0], color2[0]);
        setPolyGT3(poly);
        AddPrim(&ot[otz] + groundDepth, poly);
        if (translucent) {
            SetSemiTrans(poly, 1);
        }
        setABR(poly, groundHow);
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* As groundDrawShaded, with fog. */
void groundDrawShadedFog(SVECTOR *v, u16 n, ModelGT3 *face, u32 *ot) {
    CVECTOR color0[2], color1[2], color2[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col, depthPart;
    POLY_GT3 *poly = (POLY_GT3 *)gPacket;
    s32 i;
    s16 groundDepth;
    u16 translucent, groundHow;

    groundDepth = gGroundDepth;
    col = gGroundColor;
    translucent = gGroundTranslucent;
    groundHow = gGroundHow;
    for (i = n; i != 0; i--, face++) {
        gte_ldv3(&v[face->i0], &v[face->i1], &v[face->i2]);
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
        gte_stsxy3_gt3(poly);
        gte_avsz3();
        poly->tag.len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) {
            continue;
        }
        copyUV3(poly, face);
        colorMul(&color0[0], (CVECTOR *)&col, &face->c[0]);
        colorMul(&color1[0], (CVECTOR *)&col, &face->c[1]);
        colorMul(&color2[0], (CVECTOR *)&col, &face->c[2]);
        gte_stdp(&depthPart);
        DpqColor(&color0[0], depthPart, (CVECTOR *)&poly->r0);
        DpqColor(&color1[0], depthPart, (CVECTOR *)&poly->r1);
        DpqColor(&color2[0], depthPart, (CVECTOR *)&poly->r2);
        setPolyGT3(poly);
        AddPrim(&ot[otz] + groundDepth, poly);
        if (translucent) {
            SetSemiTrans(poly, 1);
        }
        setABR(poly, groundHow);
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* As groundDrawFlat, with fog: each corner has its own then. */
void groundDrawFlatFog(SVECTOR *v, u16 n, ModelFT3 *face, u32 *ot) {
    CVECTOR mixed[2];
    s32 unused[0x12]; /* FAKE: unused stack slot */
    s32 flg, otz, col, depthPart;
    POLY_GT3 *poly = (POLY_GT3 *)gPacket;
    s32 i;
    s16 groundDepth;
    u16 translucent, groundHow;

    groundDepth = gGroundDepth;
    col = gGroundColor;
    translucent = gGroundTranslucent;
    groundHow = gGroundHow;
    for (i = n; i != 0; i--, face++) {
        gte_ldv3(&v[face->i0], &v[face->i1], &v[face->i2]);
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
        gte_stsxy3_gt3(poly);
        gte_avsz3();
        poly->tag.len = 7;
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz >> (0xE - gDepthShift)) {
            continue;
        }
        colorMul(&mixed[0], (CVECTOR *)&col, &face->c);
        gte_stdp(&depthPart);
        DpqColor(&mixed[0], depthPart, (CVECTOR *)&poly->r0);
        DpqColor(&mixed[0], depthPart, (CVECTOR *)&poly->r1);
        DpqColor(&mixed[0], depthPart, (CVECTOR *)&poly->r2);
        copyUV3(poly, face);
        setPolyGT3(poly);
        AddPrim(&ot[otz] + groundDepth, poly);
        if (translucent) {
            SetSemiTrans(poly, 1);
        }
        setABR(poly, groundHow);
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* Draw the cells of the grid, but not those inside box (left, front, right, back). Cells close to the camera
 * are cut into 2 x 2, because the GPU bends textures on big polygons. The four thin triangles behind them
 * hide the gaps to the neighbors, which may not be cut. */
void groundDrawCells(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR color0[1], color1[1], color2[1], color3[1];
    s32 depths[4];
    GroundCell cell;
    s32 sxy[9];
    CVECTOR middle[5];
    s32 z, col, y, n;
    u16 semi = gGroundTranslucent;
    s16 abr = gGroundHow;
    u8 uTop, vTop, uLeft, vLeft, uRight, vRight, uBottom, vBottom, uMiddle, vMiddle;
    s16 pri = gGroundDepth;
    s32 x, i, j, k;
    POLY_GT4 *poly;

    n = 0;
    poly = (POLY_GT4 *)gPacket;
    col = gGroundColor;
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
                gte_stsz3c(depths);
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                gte_ldv0(&v[3]);
                gte_rtps();
                gte_stsxy(&poly->x3);
                if (isLeftOfScreen(poly)) {
                    continue;
                }
                if (isAboveScreen(poly)) {
                    continue;
                }
                gte_stsz(&depths[3]);
                z = depths[0];
                if (z < depths[1]) {
                    z = depths[1];
                }
                if (z < depths[2]) {
                    z = depths[2];
                }
                if (z < depths[3]) {
                    z = depths[3];
                }
                z >>= 2;
                z >>= gDepthShift;
                if (z >> (0xE - gDepthShift)) {
                    continue;
                }
                if (z < 0) {
                    continue;
                }
                if (z < 0x200) {
                    cell = cells[n];
                    colorMul(&cell.c[0], (CVECTOR *)&col, &cell.c[0]);
                    colorMul(&cell.c[1], (CVECTOR *)&col, &cell.c[1]);
                    colorMul(&cell.c[2], (CVECTOR *)&col, &cell.c[2]);
                    colorMul(&cell.c[3], (CVECTOR *)&col, &cell.c[3]);
                    uTop = (u32)(cell.uv0[0] + cell.uv1[0]) >> 1;
                    vTop = (u32)(cell.uv0[1] + cell.uv1[1]) >> 1;
                    uLeft = (u32)(cell.uv0[0] + cell.uv2[0]) >> 1;
                    vLeft = (u32)(cell.uv0[1] + cell.uv2[1]) >> 1;
                    uRight = (u32)(cell.uv1[0] + cell.uv3[0]) >> 1;
                    vRight = (u32)(cell.uv1[1] + cell.uv3[1]) >> 1;
                    uBottom = (u32)(cell.uv2[0] + cell.uv3[0]) >> 1;
                    vBottom = (u32)(cell.uv2[1] + cell.uv3[1]) >> 1;
                    uMiddle = (u32)(uLeft + uRight) >> 1;
                    vMiddle = (u32)(vLeft + vRight) >> 1;
                    middleColor(middle[0], cell.c[0], cell.c[1]);
                    middleColor(middle[1], cell.c[0], cell.c[2]);
                    middleColor(middle[2], cell.c[1], cell.c[3]);
                    middleColor(middle[3], cell.c[2], cell.c[3]);
                    middleColor(middle[4], middle[1], middle[2]);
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
                    setSXY4(poly, sxy[0], sxy[1], sxy[3], sxy[4]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, cell.uv0[0], cell.uv0[1], uTop, vTop, uLeft, vLeft, uMiddle, vMiddle);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, cell.c[0], middle[0], middle[1], middle[4]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        setABR(poly, abr);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        poly++;
                    }
                    setSXY4(poly, sxy[1], sxy[2], sxy[4], sxy[5]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, uTop, vTop, cell.uv1[0], cell.uv1[1], uMiddle, vMiddle, uRight, vRight);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, middle[0], cell.c[1], middle[4], middle[2]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        setABR(poly, abr);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        poly++;
                    }
                    setSXY4(poly, sxy[3], sxy[4], sxy[6], sxy[7]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, uLeft, vLeft, uMiddle, vMiddle, cell.uv2[0], cell.uv2[1], uBottom, vBottom);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, middle[1], middle[4], cell.c[2], middle[3]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        setABR(poly, abr);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        poly++;
                    }
                    setSXY4(poly, sxy[4], sxy[5], sxy[7], sxy[8]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, uMiddle, vMiddle, uRight, vRight, uBottom, vBottom, cell.uv3[0], cell.uv3[1]);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, middle[4], middle[2], middle[3], cell.c[3]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        setABR(poly, abr);
                        poly++;
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[3], sxy[6]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], uLeft, vLeft, cell.uv2[0], cell.uv2[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[0], middle[1], cell.c[2]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[2], sxy[8], sxy[5]);
                        setUV3(t, cell.uv1[0], cell.uv1[1], cell.uv3[0], cell.uv3[1], uRight, vRight);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[1], cell.c[3], middle[2]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[2], sxy[1]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], cell.uv1[0], cell.uv1[1], uTop, vTop);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[0], cell.c[1], middle[0]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[6], sxy[7], sxy[8]);
                        setUV3(t, cell.uv2[0], cell.uv2[1], uBottom, vBottom, cell.uv3[0], cell.uv3[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, cell.c[2], middle[3], cell.c[3]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                } else {
                    copyUV4(poly, cells[n]);
                    colorMul(color0, (CVECTOR *)&col, &cells[n].c[0]);
                    colorMul(color1, (CVECTOR *)&col, &cells[n].c[1]);
                    colorMul(color2, (CVECTOR *)&col, &cells[n].c[2]);
                    colorMul(color3, (CVECTOR *)&col, &cells[n].c[3]);
                    setColor4(poly, color0[0], color1[0], color2[0], color3[0]);
                    setPolyGT4(poly);
                    AddPrim(ot + z + pri, poly);
                    if (semi) {
                        SetSemiTrans(poly, 1);
                    }
                    setABR(poly, abr);
                    poly++;
                }
            }
        }
    }
    {
        POLY_GT4 **packet = (POLY_GT4 **)&gPacket;

        UNUSED_SLOT();
        *packet = poly;
    }
}

/* As groundDrawCells, with fog. */
void groundDrawCellsFog(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR color0[1], color1[1], color2[1], color3[1];
    s32 depths[4];
    GroundCell cell;
    s32 sxy[9];
    CVECTOR g[0x10];
    s32 depth0, depth1, depth2, z, depth3, col, x, y, n;
    u16 semi = gGroundTranslucent;
    s16 abr = gGroundHow;
    u8 uTop, vTop, uLeft, vLeft, uRight, vRight, uBottom, vBottom, uMiddle, vMiddle;
    s16 pri = gGroundDepth;
    s32 i, j, k;
    POLY_GT4 *poly;

    n = 0;
    poly = (POLY_GT4 *)gPacket;
    col = gGroundColor;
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
                gte_stdp(&depth0);
                gte_ldv0(&v[1]);
                gte_rtps();
                gte_stdp(&depth1);
                gte_ldv0(&v[2]);
                gte_rtps();
                gte_stdp(&depth2);
                gte_nclip();
                gte_stopz(&z);
                if (z <= 0) {
                    continue;
                }
                gte_stsz3c(depths);
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                gte_ldv0(&v[3]);
                gte_rtps();
                gte_stdp(&depth3);
                gte_stsxy(&poly->x3);
                if (isLeftOfScreen(poly)) {
                    continue;
                }
                if (isAboveScreen(poly)) {
                    continue;
                }
                gte_stsz(&depths[3]);
                z = depths[0];
                if (z < depths[1]) {
                    z = depths[1];
                }
                if (z < depths[2]) {
                    z = depths[2];
                }
                if (z < depths[3]) {
                    z = depths[3];
                }
                z >>= 2;
                z >>= gDepthShift;
                if (z >> (0xE - gDepthShift)) {
                    continue;
                }
                if (z < 0) {
                    continue;
                }
                if (z < 0x200) {
                    cell = cells[n];
                    colorMul(&cell.c[0], (CVECTOR *)&col, &cell.c[0]);
                    colorMul(&cell.c[1], (CVECTOR *)&col, &cell.c[1]);
                    colorMul(&cell.c[2], (CVECTOR *)&col, &cell.c[2]);
                    colorMul(&cell.c[3], (CVECTOR *)&col, &cell.c[3]);
                    uTop = (u32)(cell.uv0[0] + cell.uv1[0]) >> 1;
                    vTop = (u32)(cell.uv0[1] + cell.uv1[1]) >> 1;
                    uLeft = (u32)(cell.uv0[0] + cell.uv2[0]) >> 1;
                    vLeft = (u32)(cell.uv0[1] + cell.uv2[1]) >> 1;
                    uRight = (u32)(cell.uv1[0] + cell.uv3[0]) >> 1;
                    vRight = (u32)(cell.uv1[1] + cell.uv3[1]) >> 1;
                    uBottom = (u32)(cell.uv2[0] + cell.uv3[0]) >> 1;
                    vBottom = (u32)(cell.uv2[1] + cell.uv3[1]) >> 1;
                    uMiddle = (u32)(uLeft + uRight) >> 1;
                    vMiddle = (u32)(vLeft + vRight) >> 1;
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
                            gte_stdp(&depth0);
                            DpqColor(&g[k], depth0, &g[k]);
                        }
                    }
                    setSXY4(poly, sxy[0], sxy[1], sxy[3], sxy[4]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, cell.uv0[0], cell.uv0[1], uTop, vTop, uLeft, vLeft, uMiddle, vMiddle);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, g[0], g[1], g[3], g[4]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        setABR(poly, abr);
                        poly++;
                    }
                    setSXY4(poly, sxy[1], sxy[2], sxy[4], sxy[5]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, uTop, vTop, cell.uv1[0], cell.uv1[1], uMiddle, vMiddle, uRight, vRight);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, g[1], g[2], g[4], g[5]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        setABR(poly, abr);
                        poly++;
                    }
                    setSXY4(poly, sxy[3], sxy[4], sxy[6], sxy[7]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, uLeft, vLeft, uMiddle, vMiddle, cell.uv2[0], cell.uv2[1], uBottom, vBottom);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, g[3], g[4], g[6], g[7]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        setABR(poly, abr);
                        poly++;
                    }
                    setSXY4(poly, sxy[4], sxy[5], sxy[7], sxy[8]);
                    if (!isLeftOfScreen(poly) && !isAboveScreen(poly)) {
                        setUV4(poly, uMiddle, vMiddle, uRight, vRight, uBottom, vBottom, cell.uv3[0], cell.uv3[1]);
                        poly->clut = cell.clut;
                        poly->tpage = cell.tpage;
                        setColor4(poly, g[4], g[5], g[7], g[8]);
                        setPolyGT4(poly);
                        AddPrim(ot + z + pri, poly);
                        if (semi) {
                            SetSemiTrans(poly, 1);
                        }
                        setABR(poly, abr);
                        poly++;
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[3], sxy[6]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], uLeft, vLeft, cell.uv2[0], cell.uv2[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[0], g[3], g[6]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[2], sxy[8], sxy[5]);
                        setUV3(t, cell.uv1[0], cell.uv1[1], cell.uv3[0], cell.uv3[1], uRight, vRight);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[2], g[8], g[5]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[0], sxy[2], sxy[1]);
                        setUV3(t, cell.uv0[0], cell.uv0[1], cell.uv1[0], cell.uv1[1], uTop, vTop);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[0], g[2], g[1]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                    {
                        POLY_GT3 *t = (POLY_GT3 *)poly;

                        poly = (POLY_GT4 *)(t + 1);
                        setSXY3(t, sxy[6], sxy[7], sxy[8]);
                        setUV3(t, cell.uv2[0], cell.uv2[1], uBottom, vBottom, cell.uv3[0], cell.uv3[1]);
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        setColor3(t, g[6], g[7], g[8]);
                        setPolyGT3(t);
                        AddPrim(ot + z + pri, t);
                        if (semi) {
                            SetSemiTrans(t, 1);
                        }
                        setABR(t, abr);
                    }
                } else {
                    colorMul(color0, (CVECTOR *)&col, &cells[n].c[0]);
                    colorMul(color1, (CVECTOR *)&col, &cells[n].c[1]);
                    colorMul(color2, (CVECTOR *)&col, &cells[n].c[2]);
                    colorMul(color3, (CVECTOR *)&col, &cells[n].c[3]);
                    DpqColor(color0, depth0, &poly->r0);
                    DpqColor(color1, depth1, (CVECTOR *)&poly->r1);
                    DpqColor(color2, depth2, (CVECTOR *)&poly->r2);
                    DpqColor(color3, depth3, (CVECTOR *)&poly->r3);
                    copyUV4(poly, cells[n]);
                    poly->tpage = cells[n].tpage;
                    poly->clut = cells[n].clut;
                    setPolyGT4(poly);
                    AddPrim(ot + z + pri, poly);
                    if (semi) {
                        SetSemiTrans(poly, 1);
                    }
                    setABR(poly, abr);
                    poly++;
                }
            }
        }
    }
    {
        POLY_GT4 **packet = (POLY_GT4 **)&gPacket;

        UNUSED_SLOT();
        *packet = poly;
    }
}

/* As groundDrawCells, but every cell is cut into four strips. */
void groundDrawCellsFine(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR color0[1], color1[1], color2[1], color3[1];
    s32 uLeft[5];
    s32 vLeft[5];
    s32 uRight[5];
    s32 vRight[5];
    CVECTOR colorsLeft[5];
    CVECTOR colorsRight[5];
    s32 col, flg, z, y;
    GroundCell *cell;
    s32 n;
    s16 pri = gGroundDepth;
    u16 semi = gGroundTranslucent;
    s16 abr = gGroundHow;
    s32 x, i, w;
    POLY_GT4 *poly;

    n = 0;
    poly = (POLY_GT4 *)gPacket;
    col = gGroundColor;
    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            w = 0x400;
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                cell = &cells[n];
                uLeft[0] = cell->uv0[0];
                vLeft[0] = cell->uv0[1];
                uRight[0] = cell->uv1[0];
                vRight[0] = cell->uv1[1];
                uLeft[4] = cell->uv2[0];
                vLeft[4] = cell->uv2[1];
                uRight[4] = cell->uv3[0];
                vRight[4] = cell->uv3[1];
                uLeft[1] = (u32)(uLeft[4] + uLeft[0] * 3) >> 2;
                vLeft[1] = (u32)(vLeft[4] + vLeft[0] * 3) >> 2;
                uRight[1] = (u32)(uRight[4] + uRight[0] * 3) >> 2;
                vRight[1] = (u32)(vRight[4] + vRight[0] * 3) >> 2;
                uLeft[2] = (u32)(uLeft[4] + uLeft[0]) >> 1;
                vLeft[2] = (u32)(vLeft[4] + vLeft[0]) >> 1;
                uRight[2] = (u32)(uRight[4] + uRight[0]) >> 1;
                vRight[2] = (u32)(vRight[4] + vRight[0]) >> 1;
                uLeft[3] = (u32)(uLeft[4] * 3 + uLeft[0]) >> 2;
                vLeft[3] = (u32)(vLeft[4] * 3 + vLeft[0]) >> 2;
                uRight[3] = (u32)(uRight[4] * 3 + uRight[0]) >> 2;
                vRight[3] = (u32)(vRight[4] * 3 + vRight[0]) >> 2;
                colorMul(color0, (CVECTOR *)&col, &cell->c[0]);
                colorMul(color1, (CVECTOR *)&col, &cell->c[1]);
                colorMul(color2, (CVECTOR *)&col, &cell->c[2]);
                colorMul(color3, (CVECTOR *)&col, &cell->c[3]);
                colorsLeft[0] = color0[0];
                colorsRight[0] = color1[0];
                colorsLeft[4] = color2[0];
                colorsRight[4] = color3[0];
                quarterColor(colorsLeft[1], colorsLeft[4], colorsLeft[0]);
                quarterColor(colorsRight[1], colorsRight[4], colorsRight[0]);
                middleColorU(colorsLeft[2], colorsLeft[4], colorsLeft[0]);
                middleColorU(colorsRight[2], colorsRight[4], colorsRight[0]);
                quarterColor(colorsLeft[3], colorsLeft[0], colorsLeft[4]);
                quarterColor(colorsRight[3], colorsRight[0], colorsRight[4]);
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
                    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                    gte_ldv0(&v[3]);
                    gte_rtps();
                    gte_stsxy(&poly->x3);
                    if (isLeftOfScreen(poly)) {
                        continue;
                    }
                    if (isAboveScreen(poly)) {
                        continue;
                    }
                    gte_avsz3();
                    gte_stotz(&z);
                    z >>= gDepthShift;
                    if (z >> (0xE - gDepthShift)) {
                        continue;
                    }
                    setUV4(poly, uLeft[i], vLeft[i], uRight[i], vRight[i], uLeft[i + 1], vLeft[i + 1], uRight[i + 1], vRight[i + 1]);
                    poly->tpage = cell->tpage;
                    poly->clut = cell->clut;
                    *(CVECTOR *)&poly->r0 = colorsLeft[i];
                    *(CVECTOR *)&poly->r1 = colorsRight[i];
                    *(CVECTOR *)&poly->r2 = colorsLeft[i + 1];
                    *(CVECTOR *)&poly->r3 = colorsRight[i + 1];
                    setPolyGT4(poly);
                    AddPrim(ot + z + pri, poly);
                    if (semi) {
                        SetSemiTrans(poly, 1);
                    }
                    setABR(poly, abr);
                    poly++;
                }
            }
        }
    }
    {
        POLY_GT4 **packet = (POLY_GT4 **)&gPacket;

        UNUSED_SLOT();
        *packet = poly;
    }
}

/* As groundDrawCellsFine, with fog. */
void groundDrawCellsFineFog(GroundCell *cells, u32 *ot, s16 *box) {
    SVECTOR v[4];
    CVECTOR color0[1], color1[1], color2[1], color3[1];
    s32 uLeft[5];
    s32 vLeft[5];
    s32 uRight[5];
    s32 vRight[5];
    CVECTOR colorsLeft[5];
    CVECTOR colorsRight[5];
    s32 col, flg, dp0, dp1, dp2, z, dp3, y;
    GroundCell *cell;
    s32 n;
    s16 pri = gGroundDepth;
    u16 semi = gGroundTranslucent;
    s16 abr = gGroundHow;
    s32 x, i;
    POLY_GT4 *poly;

    n = 0;
    poly = (POLY_GT4 *)gPacket;
    col = gGroundColor;
    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                cell = &cells[n];
                uLeft[0] = cell->uv0[0];
                vLeft[0] = cell->uv0[1];
                uRight[0] = cell->uv1[0];
                vRight[0] = cell->uv1[1];
                uLeft[4] = cell->uv2[0];
                vLeft[4] = cell->uv2[1];
                uRight[4] = cell->uv3[0];
                vRight[4] = cell->uv3[1];
                uLeft[1] = (u32)(uLeft[4] + uLeft[0] * 3) >> 2;
                vLeft[1] = (u32)(vLeft[4] + vLeft[0] * 3) >> 2;
                uRight[1] = (u32)(uRight[4] + uRight[0] * 3) >> 2;
                vRight[1] = (u32)(vRight[4] + vRight[0] * 3) >> 2;
                uLeft[2] = (u32)(uLeft[4] + uLeft[0]) >> 1;
                vLeft[2] = (u32)(vLeft[4] + vLeft[0]) >> 1;
                uRight[2] = (u32)(uRight[4] + uRight[0]) >> 1;
                vRight[2] = (u32)(vRight[4] + vRight[0]) >> 1;
                uLeft[3] = (u32)(uLeft[4] * 3 + uLeft[0]) >> 2;
                vLeft[3] = (u32)(vLeft[4] * 3 + vLeft[0]) >> 2;
                uRight[3] = (u32)(uRight[4] * 3 + uRight[0]) >> 2;
                vRight[3] = (u32)(vRight[4] * 3 + vRight[0]) >> 2;
                colorMul(color0, (CVECTOR *)&col, &cell->c[0]);
                colorMul(color1, (CVECTOR *)&col, &cell->c[1]);
                colorMul(color2, (CVECTOR *)&col, &cell->c[2]);
                colorMul(color3, (CVECTOR *)&col, &cell->c[3]);
                colorsLeft[0] = color0[0];
                colorsRight[0] = color1[0];
                colorsLeft[4] = color2[0];
                colorsRight[4] = color3[0];
                quarterColor(colorsLeft[1], colorsLeft[4], colorsLeft[0]);
                quarterColor(colorsRight[1], colorsRight[4], colorsRight[0]);
                middleColorU(colorsLeft[2], colorsLeft[4], colorsLeft[0]);
                middleColorU(colorsRight[2], colorsRight[4], colorsRight[0]);
                quarterColor(colorsLeft[3], colorsLeft[0], colorsLeft[4]);
                quarterColor(colorsRight[3], colorsRight[0], colorsRight[4]);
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
                    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                    gte_ldv0(&v[3]);
                    gte_rtps();
                    gte_stdp(&dp3);
                    gte_stsxy(&poly->x3);
                    if (isLeftOfScreen(poly)) {
                        continue;
                    }
                    if (isAboveScreen(poly)) {
                        continue;
                    }
                    gte_avsz3();
                    gte_stotz(&z);
                    z >>= gDepthShift;
                    if (z >> (0xE - gDepthShift)) {
                        continue;
                    }
                    setUV4(poly, uLeft[i], vLeft[i], uRight[i], vRight[i], uLeft[i + 1], vLeft[i + 1], uRight[i + 1], vRight[i + 1]);
                    poly->tpage = cell->tpage;
                    poly->clut = cell->clut;
                    DpqColor(&colorsLeft[i], dp0, &poly->r0);
                    DpqColor(&colorsRight[i], dp1, (CVECTOR *)&poly->r1);
                    DpqColor(&colorsLeft[i + 1], dp2, (CVECTOR *)&poly->r2);
                    DpqColor(&colorsRight[i + 1], dp3, (CVECTOR *)&poly->r3);
                    setPolyGT4(poly);
                    AddPrim(ot + z + pri, poly);
                    if (semi) {
                        SetSemiTrans(poly, 1);
                    }
                    setABR(poly, abr);
                    poly++;
                }
            }
        }
    }
    {
        POLY_GT4 **packet = (POLY_GT4 **)&gPacket;

        UNUSED_SLOT();
        *packet = poly;
    }
}

/* Free a ground. */
void groundFree(Ground *g) {
    memFree(g->verts);
    if (g->prims4) {
        memFree(g->prims4);
    }
    if (g->prims20) {
        memFree(g->prims20);
    }
    memFree(g->cells);
    memFree(g);
}

/* Make a ground out of a model: quads go into the grid, triangles stay as they are. */
Ground *groundMake(Model *model, s32 top) {
    s32 *list = model->prims;
    SVECTOR *v = model->verts;
    Ground *ground = memAlloc(sizeof(Ground), top, 6);
    s32 n;

    ground->verts = memAlloc(model->nverts * sizeof(SVECTOR), top, 6);
    memcpy(ground->verts, v, model->nverts * sizeof(SVECTOR));
    ground->nverts = model->nverts;
    ground->nfaces = model->nfaces;
    ground->flags = model->flags;
    ground->color = model->color;
    ground->cells = memAlloc(100 * sizeof(GroundCell), top, 6);
    ground->nprims20 = 0;
    ground->prims20 = 0;
    ground->nprims4 = 0;
    ground->prims4 = 0;
    n = *list++;
    while (n != 0) {
        switch (((PrimList *)list)->type) {
        case 0x24:
            ground->nprims4 = ((PrimList *)list)->count;
            ground->prims4 = memAlloc(((PrimList *)list)->count * sizeof(ModelFT3), top, 6);
            memcpy(ground->prims4, ((PrimList *)list)->data, ((PrimList *)list)->count * sizeof(ModelFT3));
            break;
        case 0x2C:
            groundSortFlat(v, ((PrimList *)list)->count, ((PrimList *)list)->data, ground->cells);
            break;
        case 0x34:
            ground->nprims20 = ((PrimList *)list)->count;
            ground->prims20 = memAlloc(((PrimList *)list)->count * sizeof(ModelGT3), top, 6);
            memcpy(ground->prims20, ((PrimList *)list)->data, ((PrimList *)list)->count * sizeof(ModelGT3));
            break;
        case 0x3C:
            groundSortShaded(v, ((PrimList *)list)->count, ((PrimList *)list)->data, ground->cells);
            break;
        }
        list += 2;
        n--;
    }
    return ground;
}

/* Sort flat quads of the ground into the grid, 10 cells wide. */
void groundSortFlat(SVECTOR *v, u16 n, ModelFT4 *face, GroundCell *grid) {
    SVECTOR corner0, corner1, corner2, corner3;
    s32 x, z, k, i;
    GroundCell *cell;

    k = n;
    while (k != 0) {
        corner0 = v[face->i[0]];
        corner1 = v[face->i[1]];
        corner2 = v[face->i[2]];
        corner3 = v[face->i[3]];
        corner0.vx += 0x1400;
        corner0.vz -= 0x1400;
        corner1.vx += 0x1400;
        corner1.vz -= 0x1400;
        corner2.vx += 0x1400;
        corner2.vz -= 0x1400;
        corner3.vx += 0x1400;
        corner3.vz -= 0x1400;
        x = ((corner0.vx + corner1.vx + corner2.vx + corner3.vx) >> 2) / 1024;
        z = -(((corner0.vz + corner1.vz + corner2.vz + corner3.vz) >> 2) / 1024);
        cell = &grid[x + z * 10];
        *(s32 *)cell->uv0 = *(s32 *)face->uv0;
        *(s32 *)cell->uv1 = *(s32 *)face->uv1;
        *(s32 *)cell->uv2 = *(s32 *)face->uv2;
        cell->c[0] = face->c;
        cell->c[1] = face->c;
        cell->c[2] = face->c;
        cell->c[3] = face->c;
        face++;
        k--;
    }
}

/* Sort shaded quads of the ground into the grid. */
void groundSortShaded(SVECTOR *v, u16 n, ModelGT4 *face, GroundCell *grid) {
    SVECTOR corner0, corner1, corner2, corner3;
    s32 x, z, k, i;
    GroundCell *cell;

    for (k = n; k != 0; k--, face++) {
        corner0 = v[face->i[0]];
        corner1 = v[face->i[1]];
        corner2 = v[face->i[2]];
        corner3 = v[face->i[3]];
        corner0.vx += 0x1400;
        corner0.vz -= 0x1400;
        corner1.vx += 0x1400;
        corner1.vz -= 0x1400;
        corner2.vx += 0x1400;
        corner2.vz -= 0x1400;
        corner3.vx += 0x1400;
        corner3.vz -= 0x1400;
        x = ((corner0.vx + corner1.vx + corner2.vx + corner3.vx) >> 2) / 1024;
        z = -(((corner0.vz + corner1.vz + corner2.vz + corner3.vz) >> 2) / 1024);
        cell = &grid[x + z * 10];
        *(s32 *)cell->uv0 = *(s32 *)face->uv0;
        *(s32 *)cell->uv1 = *(s32 *)face->uv1;
        *(s32 *)cell->uv2 = *(s32 *)face->uv2;
        cell->c[0] = face->c[0];
        cell->c[1] = face->c[1];
        cell->c[2] = face->c[2];
        cell->c[3] = face->c[3];
    }
}

INCLUDE_ASM("asm/ov_battle/nonmatchings/ground", fighterDrawLitGT3);

INCLUDE_ASM("asm/ov_battle/nonmatchings/ground", fighterDrawLitGT4);
