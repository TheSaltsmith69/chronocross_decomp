#include "field.h"
#include "ov_field/field_parts.h"

/* Scrolling and drawing the background. */

/* Where an object is on the screen; returns the depth. */
s32 objectToScreen(s32 i, s32 *x, s32 *y, s32 dy) {
    MATRIX m0, m1;
    struct { SVECTOR v; DVECTOR sxy; s32 p, flag; } w;
    s32 z;

    matrixUnit(&m0);
    m0.t[0] = gFieldMap.objects[i].x.h.hi;
    m0.t[1] = gFieldMap.objects[i].y.h.hi + dy;
    m0.t[2] = gFieldMap.objects[i].z.h.hi;
    CompMatrix(&gFieldMap.camera, &m0, &m1);
    SetRotMatrix(&m1);
    SetTransMatrix(&m1);
    svectorClear(&w.v);
    z = RotTransPers(&w.v, (s32 *)&w.sxy, &w.p, &w.flag);
    *y = w.sxy.vy;
    *x = w.sxy.vx;
    return z >> gDepthShift;
}

/* Move the drawing origin to the buffer that is drawn now. */
void drawOffsetSet(void) {
    DrawBuffer *buf;
    DR_OFFSET *p, *q;

    gDrawOffsets[gBufferIndex].vx = gBufferIndex * gBufferWidth;
    gDrawOffsets[gBufferIndex].vy = 0;
    SetDrawOffset(&gDrawOffsetPrims[gBufferIndex], (u16 *)&gDrawOffsets[gBufferIndex]);
    SetDrawOffset(&gDrawOffsetPrims2[gBufferIndex], (u16 *)&gDrawOffsets[gBufferIndex]);
    p = &gDrawOffsetPrims[gBufferIndex];
    q = &gDrawOffsetPrims2[gBufferIndex];
    buf = gDrawBuffer;
    *(u32 *)&p->tag = (*(u32 *)&p->tag & 0xFF000000) | (buf->ot[0] & 0xFFFFFF);
    buf->ot[0] = (buf->ot[0] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    *(u32 *)&q->tag = (*(u32 *)&q->tag & 0xFF000000) | (buf->ot2[0] & 0xFFFFFF);
    buf->ot2[0] = (buf->ot2[0] & 0xFF000000) | ((u32)q & 0xFFFFFF);
}

/* Per frame: let the picture follow the leader (1/12 of the way each time) or what the script wants, within the borders of the area, and shake it. */
void scrollStep(s32 force) {
    s32 x, y, px, py, i;

    if (gDevScrolls == 0) {
        if (gField.followed == 0xFF) {
            if (!gField.bits.bit.scriptScrolls) {
                if (!gField.bits.bit.leaderHeld || force == 1) {
                    gLeaderDepth = objectToScreen(gField.leader, &x, &y, gField.followDy);
                    py = 0x78 - y;
                    px = 0xA0 - x;
                } else {
                    py = gLayerScroll[1];
                    px = gLayerScroll[0];
                }
            } else {
                px = gField.scrollX.h.hi;
                py = gField.scrollY.h.hi;
            }
        } else {
            objectToScreen(gField.followed, &x, &y, gField.followDy);
            py = 0x78 - y;
            px = 0xA0 - x;
        }
    } else {
        py = gDevScrollY;
        px = gDevScrollX;
    }
    if (gField.shakeLeft != 0) {
        gField.shakeLeft--;
        gField.shakeX += gField.shakeStepX;
        gField.shakeY += gField.shakeStepY;
    } else {
        gField.shakeX = gField.shakeToX << 16;
        gField.shakeY = gField.shakeToY << 16;
    }
    if (!gField.bits.bit.noBorders) {
        if (px > gField.maxX) {
            px = gField.maxX;
        }
        if (px < gField.minX) {
            px = gField.minX;
        }
        if (py > gField.maxY) {
            py = gField.maxY;
        }
        if (py < gField.minY) {
            py = gField.minY;
        }
    }
    if (gFirstFrames != 0) {
        for (i = 0; i < 0x40; i++) {
            gLayerScroll[1] -= (gLayerScroll[1] - py) / 12;
            gLayerScroll[0] -= (gLayerScroll[0] - px) / 12;
        }
        return;
    }
    if (!((gFieldBits >> 9) & 1)) {
        gLayerScroll[1] -= (gLayerScroll[1] - py) / 12;
        gLayerScroll[0] -= (gLayerScroll[0] - px) / 12;
    } else {
        gLayerScroll[1] = py;
        gLayerScroll[0] = px;
    }
    if (gField.shakeX != 0) {
        gShake.vx = ((rand() * (gField.shakeX >> 16) + 1) >> 15) - (gField.shakeX >> 16) / 2;
        if (!gField.bits.bit.noBorders) {
            if (gLayerScroll[0] + gShake.vx > gField.maxX) {
                gLayerScroll[0] = gField.maxX;
            }
            if (gLayerScroll[0] + gShake.vx < gField.minX) {
                gLayerScroll[0] = gField.minX;
            }
        }
    } else {
        gShake.vx = 0;
    }
    if (gField.shakeY != 0) {
        gShake.vy = ((rand() * (gField.shakeY >> 16) + 1) >> 15) - (gField.shakeY >> 16) / 2;
        if (!gField.bits.bit.noBorders) {
            if (gLayerScroll[1] + gShake.vy > gField.maxY) {
                gLayerScroll[1] = gField.maxY;
            }
            if (gLayerScroll[1] + gShake.vy < gField.minY) {
                gLayerScroll[1] = gField.minY;
            }
        }
    } else {
        gShakeY = 0;
    }
}

/* Join the tiles of each run to one list. */
void bgTilesJoin(void) {
    s32 i, j;

    for (i = 0; i < gFieldMap.nruns; i++) {
        for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1] - 1; j++) {
            CatPrim(&gFieldMap.tiles[j].p[0], &gFieldMap.tiles[j + 1].p[0]);
            CatPrim(&gFieldMap.tiles[j].p[1], &gFieldMap.tiles[j + 1].p[1]);
        }
    }
}

/* Make a tile of the background from its three words in the file. */
void bgTileMake(Tile *tile, u32 *words, s32 idx) {
    u32 w0, w1, w2;
    s32 h, x, y, cx, cy, u, v, tp, abr, w, st;

    w0 = *words++;
    w2 = words[1];
    w1 = words[0];
    h = w2 >> 16;
    x = w0 & 0xFFFF;
    y = w0 >> 16;
    cx = (w1 >> 11) & 0x1F;
    cy = (w1 >> 27) + 0xE0;
    u = w1 & 0x7FF;
    v = ((w1 >> 16) & 0x7FF) + 0x100;
    tp = (w2 >> 13) & 3;
    abr = (w2 >> 11) & 3;
    w = w2 & 0xFF;
    st = (w2 >> 15) & 1;
    if (h < 8) {
        h = 8;
    }
    gTileLayers[idx] = w;
    gTileDepths[idx] = h;
    SetDrawMode(&tile->p[0].mode, 0, 0, GetTPage(tp, abr, w1 & 0x7C0, 0x100), 0);
    SetDrawMode(&tile->p[1].mode, 0, 0, GetTPage(tp, abr, w1 & 0x7C0, 0x100), 0);
    SetSprt16(&tile->p[0].sprite);
    SetSprt16(&tile->p[1].sprite);
    tile->p[0].sprite.x0 = x;
    tile->p[1].sprite.x0 = x;
    tile->p[0].sprite.y0 = y;
    tile->p[1].sprite.y0 = y;
    if (!tp) {
        tile->p[0].sprite.u0 = u << 2;
        tile->p[1].sprite.u0 = u << 2;
    } else {
        tile->p[0].sprite.u0 = (u << 1) & 0x7F;
        tile->p[1].sprite.u0 = (u << 1) & 0x7F;
    }
    tile->p[0].sprite.v0 = v;
    tile->p[1].sprite.v0 = v;
    tile->p[0].sprite.r0 = 0x80;
    tile->p[0].sprite.g0 = 0x80;
    tile->p[0].sprite.b0 = 0x80;
    tile->p[1].sprite.r0 = 0x80;
    tile->p[1].sprite.g0 = 0x80;
    tile->p[1].sprite.b0 = 0x80;
    tile->p[0].sprite.clut = GetClut(cx, cy);
    tile->p[1].sprite.clut = GetClut(cx, cy);
    SetSemiTrans(&tile->p[0].sprite, st);
    SetSemiTrans(&tile->p[1].sprite, st);
    MargePrim(&tile->p[0].mode, &tile->p[0].sprite);
    MargePrim(&tile->p[1].mode, &tile->p[1].sprite);
}

/* Make all tiles of the background. */
void bgMake(s32 *p) {
    s32 i = 0;

    gFieldMap.nruns = *p;
    gFieldMap.runStart = memAlloc((gFieldMap.nruns + 1) * 2, 0, 2);
    gFieldMap.runLayer = memAlloc((gFieldMap.nruns + 1) * 2, 0, 2);
    gFieldMap.runDepth = memAlloc((gFieldMap.nruns + 1) * 2, 0, 2);
    p++;
    for (; i < gFieldMap.nruns; i++) {
        gFieldMap.runStart[i] = *p++;
    }
    gFieldMap.offset2[1] = gFieldMap.offset2[0] = gFieldMap.offset[1] = gFieldMap.offset[0] = memAlloc((gFieldMap.nruns + 1) * 48, 0, 2);
    gFieldMap.offset[1] = &gFieldMap.offset[0][gFieldMap.nruns + 1];
    gFieldMap.offset2[0] = &gFieldMap.offset[0][(gFieldMap.nruns + 1) * 2];
    gFieldMap.offset2[1] = &gFieldMap.offset[0][(gFieldMap.nruns + 1) * 3];
    gFieldMap.ntiles = (u16)*p++;
    gFieldMap.runStart[gFieldMap.nruns] = gFieldMap.ntiles;
    gFieldMap.tiles = memAlloc(gFieldMap.ntiles * 56, 0, 2);
    gTileLayers = memAlloc(gFieldMap.ntiles * 2, 0, 2);
    gTileDepths = memAlloc(gFieldMap.ntiles * 2, 0, 2);
    for (i = 0; i < gFieldMap.ntiles; i++) {
        bgTileMake(&gFieldMap.tiles[i], (u32 *)p, i);
        p += 3;
    }
    for (i = 0; i < gFieldMap.nruns; i++) {
        gFieldMap.runLayer[i] = gTileLayers[gFieldMap.runStart[i]];
        gFieldMap.runDepth[i] = gTileDepths[gFieldMap.runStart[i]];
    }
    memFree(gTileLayers);
    memFree(gTileDepths);
    bgTilesJoin();
}

/* Free the background. */
void bgFree(void) {
    memFree(gFieldMap.runStart);
    memFree(gFieldMap.runLayer);
    memFree(gFieldMap.runDepth);
    memFree(gFieldMap.offset[0]);
    memFree(gFieldMap.tiles);
}

/* Draw the background. Its layers scroll at different speeds, and each of them can be hidden. */
void bgDraw(u32 *ot) {
    u8 hidden[0x40];
    s32 i;
    u32 a, b;

    a = gField.flags[0];
    b = gField.flags[1];
    for (i = 0; i < 0x20; i++) {
        hidden[i] = a & 1;
        a >>= 1;
        hidden[i + 0x20] = b & 1;
        b >>= 1;
    }
    for (i = 0; i < gFieldMap.nlayers; i++) {
        ((DVECTOR *)gLayerScroll)[i].vx = gLayerSpeeds[i].vx + (((DVECTOR *)gLayerScroll)->vx << 12) / gFieldMap.layerScroll[i];
        ((DVECTOR *)gLayerScroll)[i].vy = gLayerSpeeds[i].vy + (((DVECTOR *)gLayerScroll)->vy << 12) / gFieldMap.layerScroll[i];
    }
    for (i = 0; i < gFieldMap.nruns; i++) {
        gBgOffsets[gBufferIndex].vx = ((DVECTOR *)gLayerScroll)->vx + gBufferIndex * gBufferWidth + gShake.vx;
        gBgOffsets[gBufferIndex].vy = ((DVECTOR *)gLayerScroll)->vy + gShake.vy;
        SetDrawOffset(&gFieldMap.offset2[gBufferIndex][i], (u16 *)&gBgOffsets[gBufferIndex]);
        setaddr(&gFieldMap.offset2[gBufferIndex][i], getaddr(&ot[gFieldMap.runDepth[i] - 2]));
        setaddr(&ot[gFieldMap.runDepth[i] - 2], &gFieldMap.offset2[gBufferIndex][i]);
        if (hidden[gFieldMap.runLayer[i]] == 0) {
            setaddr(&gFieldMap.tiles[gFieldMap.runStart[i + 1] - 1].p[gBufferIndex], getaddr(&ot[gFieldMap.runDepth[i]]));
            setaddr(&ot[gFieldMap.runDepth[i]], &gFieldMap.tiles[gFieldMap.runStart[i]].p[gBufferIndex]);
        }
    }
    for (i = 0; i < gFieldMap.nruns; i++) {
        gLayerOffsets[gBufferIndex].vx = ((DVECTOR *)gLayerScroll)[gFieldMap.runLayer[i]].vx + gBufferIndex * gBufferWidth + gShake.vx;
        gLayerOffsets[gBufferIndex].vy = ((DVECTOR *)gLayerScroll)[gFieldMap.runLayer[i]].vy + gShake.vy;
        SetDrawOffset(&gFieldMap.offset[gBufferIndex][i], (u16 *)&gLayerOffsets[gBufferIndex]);
        setaddr(&gFieldMap.offset[gBufferIndex][i], getaddr(&ot[gFieldMap.runDepth[i]]));
        setaddr(&ot[gFieldMap.runDepth[i]], &gFieldMap.offset[gBufferIndex][i]);
    }
}
