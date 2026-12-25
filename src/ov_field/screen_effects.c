#include "field.h"
#include "ov_field/field_parts.h"

/* Fading the screen, shadows, waves. */

void func_80317904(s32 r, s32 g, s32 b, s32 abr, s32 frames);

/* Set up fade layer i: a black screen-sized tile per buffer. */
void screenFadeInit(s32 i) {
    TILE *t = &gField.fades[i].tile[0];

    SetTile(t);
    t->r0 = 0;
    t->g0 = 0;
    t->b0 = 0;
    SetSemiTrans(t, 1);
    gField.fades[i].tile[0].y0 = 0;
    gField.fades[i].tile[0].x0 = 0;
    gField.fades[i].tile[0].w = gBufferWidth;
    gField.fades[i].tile[0].h = 0xE0;
    *(TILE *)((s32)&gField.fades[0].tile[1] + i * sizeof(Fade)) = *t; /* FAKE: `gField.fades[i].tile[1]` */
    gField.fades[i].abr = 2;
    gField.fades[i].left = 0;
    gField.fades[i].on = 0;
    gField.fades[i].color[2].w = 0;
    gField.fades[i].color[1].w = 0;
    gField.fades[i].color[0].w = 0;
    gField.fadedOut = 1;
}

/* Draw the two fades of the screen. */
void screenFadesDraw(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (gField.fades[i].on != 0) {
            gFadeWindows[gBufferIndex][i].y = 0;
            gFadeWindows[gBufferIndex][i].x = 0;
            gFadeWindows[gBufferIndex][i].w = 0xFF;
            gFadeWindows[gBufferIndex][i].h = 0xFF;
            SetDrawMode(&gField.fades[i].mode[gBufferIndex], 0, 0, GetTPage(0, gField.fades[i].abr, 0, 0), &gFadeWindows[gBufferIndex][i]);
            setRGB0(&gField.fades[i].tile[gBufferIndex], gField.fades[i].color[0].w >> 16, gField.fades[i].color[1].w >> 16, gField.fades[i].color[2].w >> 16);
            if (i == 0) {
                addPrim(gDrawBuffer->ot2, &gField.fades[0].tile[gBufferIndex]);
                addPrim(gDrawBuffer->ot2, &gField.fades[0].mode[gBufferIndex]);
            } else {
                addPrim(gDrawBuffer->ot, &gField.fades[1].tile[gBufferIndex]);
                addPrim(gDrawBuffer->ot, &gField.fades[1].mode[gBufferIndex]);
            }
        }
    }
}

/* Start to fade the screen to a color. */
void screenFadeStart(s32 i, s32 n, s32 r, s32 g, s32 b, s32 abr) {
    s32 dr, dg, db;

    if (gDevMachine) {
        func_80317904(r, g, b, abr, n);
    }
    if (n == 0) {
        n = 1;
    }
    dr = ((r << 16) - gField.fades[i].color[0].w) / n;
    dg = ((g << 16) - gField.fades[i].color[1].w) / n;
    db = ((b << 16) - gField.fades[i].color[2].w) / n;
    gField.fades[i].abr = abr;
    gField.fades[i].left = n;
    gField.fades[i].on = 1;
    gField.fades[i].step[0] = dr;
    gField.fades[i].step[1] = dg;
    gField.fades[i].step[2] = db;
}

/* Fade in from black. */
void fadeInFromBlack(s32 frames) {
    if (gField.fadedOut != 0) {
        gField.fades[0].color[0].w = gField.fades[0].color[1].w = gField.fades[0].color[2].w = 0xFF0000;
        gField.fadedOut = 0;
        screenFadeStart(0, frames, 0, 0, 0, 2);
    }
}

/* Fade out to black. */
void fadeOutToBlack(s32 frames) {
    if (gField.fadedOut != 1) {
        gField.fadedOut = 1;
        gField.fades[0].color[0].w = gField.fades[0].color[1].w = gField.fades[0].color[2].w = 0;
        screenFadeStart(0, frames, 0xFF, 0xFF, 0xFF, 2);
    }
}

/* Fade in from white. */
void fadeInFromWhite(s32 frames) {
    if (gField.fadedOut != 0) {
        gField.fades[0].color[0].w = gField.fades[0].color[1].w = gField.fades[0].color[2].w = 0xFF0000;
        gField.fadedOut = 0;
        screenFadeStart(0, frames, 0, 0, 0, 1);
    }
}

/* Fade out to white. */
void fadeOutToWhite(s32 frames) {
    if (gField.fadedOut != 1) {
        gField.fadedOut = 1;
        gField.fades[0].color[0].w = gField.fades[0].color[1].w = gField.fades[0].color[2].w = 0;
        screenFadeStart(0, frames, 0xFF, 0xFF, 0xFF, 1);
    }
}

/* Prepare a round shadow. */
void shadowMake(Shadow *s) {
    POLY_FT4 *p = &s->poly[0];
    POLY_FT4 *q = &s->poly[1];

    SetPolyFT4(p);
    s->v[3].vx = -0x200;
    s->v[3].vy = 0;
    s->v[3].vz = -0x200;
    s->v[2].vx = 0x200;
    s->v[2].vy = 0;
    s->v[2].vz = -0x200;
    s->v[1].vx = -0x200;
    s->v[1].vy = 0;
    s->v[1].vz = 0x200;
    s->v[0].vx = 0x200;
    s->v[0].vy = 0;
    s->v[0].vz = 0x200;
    p->r0 = 0x40;
    p->g0 = 0x40;
    p->b0 = 0x40;
    p->tpage = GetTPage(0, 2, 0x200, 0xE0);
    p->clut = GetClut(0, 0xFB);
    SetSemiTrans(p, 1);
    p->u0 = 0;
    p->v0 = 0xE0;
    p->u1 = 0x1E;
    p->v1 = 0xE0;
    p->u2 = 0;
    p->v2 = 0xFE;
    p->u3 = 0x1E;
    p->v3 = 0xFE;
    *q = *p;
}

/* Let the picture move in waves: it becomes a net of 20 * 17 squares. 0: values from the script, 0xFF: usual ones. */
void wavesStart(s32 preset) {
    RECT r;
    s32 i, j;
    POLY_FT4 *p, *q;
    s32 t0, t1, t2, t3, t4, t5, u, v, w, yb, ya;

    gField.waves = 1;
    if (gWavesOn == 0) {
        gField.waveCopy[0] = memAlloc(0x180, 0, 2);
        gField.waveCopy[1] = memAlloc(0x180, 0, 2);
        gField.wavePolys[0] = memAlloc(0x3840, 0, 2);
        gField.wavePolys[1] = memAlloc(0x3840, 0, 2);
        gField.waveDepth = 7;
        gWavesOn = 1;
        for (j = 0, yb = -0x450, ya = -0x460; j < 17; j++) {
            for (i = 0; i < 20; i++) {
                p = &gField.wavePolys[0][i + j * 20];
                q = &gField.wavePolys[1][i + j * 20];
                SetPolyFT4(p);
                SetSemiTrans(p, 0);
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
                p->x0 = i * 16;
                p->y0 = j * 16;
                p->x1 = i * 16 + 16;
                p->y1 = j * 16;
                p->x2 = i * 16;
                p->y2 = j * 16 + 16;
                p->x3 = i * 16 + 16;
                p->y3 = j * 16 + 16;
                if (j >= 14) {
                    u = (i * 16) & 0x3F;
                    v = (i >> 2) * 16 + ya;
                    w = (i >> 2) * 16 + yb;
                    p->u0 = u;
                    p->v0 = v;
                    p->u1 = u + 16;
                    p->v1 = v;
                    p->u2 = u;
                    p->v2 = w;
                    p->u3 = u + 16;
                    p->v3 = w;
                    p->tpage = GetTPage(2, 0, 0x340, 0);
                    *q = *p;
                } else {
                    p->u0 = (i * 16) & 0x3F;
                    p->v0 = j * 16;
                    p->u1 = ((i * 16) & 0x3F) + 16;
                    p->v1 = j * 16;
                    p->u2 = (i * 16) & 0x3F;
                    p->v2 = j * 16 + 16;
                    p->u3 = ((i * 16) & 0x3F) + 16;
                    p->v3 = j * 16 + 16;
                    p->tpage = GetTPage(2, 0, (i * 16) & 0xFFC0, 0);
                    *q = *p;
                    q->tpage = GetTPage(2, 0, ((i * 16) & 0xFFC0) + 0x140, 0);
                }
            }
            yb += 80;
            ya += 80;
        }
        r.x = 0;
        r.y = 0x20;
        r.w = 0x140;
        r.h = 0xC0;
        SetDrawMove(&gField.waveCopy[0][0], &r, 0, 0);
        r.x = 0x140;
        r.y = 0x20;
        r.w = 0x140;
        r.h = 0xC0;
        SetDrawMove(&gField.waveCopy[1][0], &r, 0x140, 0);
        r.w = 0x40;
        r.h = 0x10;
        for (j = 0; j < 15; j++) {
            r.x = gWaveCopyPlaces[j * 2];
            r.y = gWaveCopyPlaces[j * 2 + 1];
            SetDrawMove(&gField.waveCopy[0][j + 1], &r, 0x340, j * 16);
            r.x = gWaveCopyPlaces[j * 2] + 0x140;
            SetDrawMove(&gField.waveCopy[1][j + 1], &r, 0x340, j * 16);
        }
    }
    if (preset == 0) {
        t0 = scriptArg(1);
        t1 = scriptArg(3);
        t2 = scriptArg(5);
        t3 = scriptArg(7);
        t4 = scriptArg(9);
        t5 = scriptArg(11);
        wavesChange(t0, t1, t2, t3, t4, t5, scriptArg(13));
        gFieldWaveDepth = scriptArg(15);
    } else if (preset == 0xFF) {
        wavesChange(4, 4, 0x139, 0x100, 0x70, 0x82, 0x10);
        bgStpOn();
    }
    gFieldWavesEnd = 0;
}

/* Make the whole background semitransparent. */
void bgStpOn(void) {
    RECT r;
    s32 i;
    u8 *buf = memAlloc(0x1800, 0, 2);

    r.x = 0;
    r.y = 0xF0;
    r.w = 0x100;
    r.h = 0xC;
    StoreImage(&r, buf);
    DrawSync(0);
    clutSetStp((u32 *)buf, 0x100);
    LoadImage(&r, buf);
    DrawSync(0);
    gField.bits.w |= 0x20;
    for (i = 0; i < gFieldMap.ntiles; i++) {
        SetSemiTrans(&gFieldMap.tiles[i].p[0].sprite, 1);
        SetSemiTrans(&gFieldMap.tiles[i].p[1].sprite, 1);
    }
    memFree(buf);
}

/* ... and solid again. */
void bgStpOff(void) {
    RECT r;
    s32 i;
    u8 *buf = memAlloc(0x1800, 0, 2);

    r.x = 0;
    r.y = 0xF0;
    r.w = 0x100;
    r.h = 0xC;
    StoreImage(&r, buf);
    DrawSync(0);
    clutClearStp((u16 *)buf, 0x100);
    LoadImage(&r, buf);
    DrawSync(0);
    gField.bits.w &= ~0x20;
    for (i = 0; i < gFieldMap.ntiles; i++) {
        SetSemiTrans(&gFieldMap.tiles[i].p[0].sprite, 0);
        SetSemiTrans(&gFieldMap.tiles[i].p[1].sprite, 0);
    }
    memFree(buf);
}

/* Change the waves over n frames: height across and down, how close, how fast. */
void wavesChange(s32 w0, s32 w1, s32 w2, s32 w3, s32 w4, s32 w5, s32 n) {
    s32 t0, t1, t2, t3, t4, t5;

    if (n == 0) {
        n = 1;
    }
    t0 = ((w0 << 16) - gField.wave[0]) / n;
    t1 = ((w1 << 16) - gField.wave[1]) / n;
    t2 = ((w2 << 16) - gField.wave[2]) / n;
    t3 = ((w3 << 16) - gField.wave[3]) / n;
    t4 = ((w4 << 16) - gField.wave[4]) / n;
    t5 = ((w5 << 16) - gField.wave[5]) / n;
    gField.waveFrames = n;
    gField.waveStep[0] = t0;
    gField.waveStep[1] = t1;
    gField.waveStep[2] = t2;
    gField.waveStep[3] = t3;
    gField.waveStep[4] = t4;
    gField.waveStep[5] = t5;
}

/* Draw the waves. */
void wavesDraw(u32 *ot) {
    s32 ax, ay, dx, dy, pri, i, j, a, b, x, y;
    POLY_FT4 *p;

    if (gField.waves == 0) {
        return;
    }
    pri = gField.waveDepth;
    if (pri < 7) {
        pri = 7;
    }
    gWaveOffsets[gBufferIndex][0] = gLayerScroll[0] + gBufferIndex * gBufferWidth;
    gWaveOffsets[gBufferIndex][1] = gLayerScroll[1];
    SetDrawOffset(&gWaveOffsetPrims[gBufferIndex], gWaveOffsets[gBufferIndex]);
    addPrim(&ot[pri], &gWaveOffsetPrims[gBufferIndex]);
    for (i = 0; i < gFrames; i++) {
        if (gField.wavesEnd == 0) {
            if (gField.waveFrames > 0) {
            step:
                gField.wave[0] += gField.waveStep[0];
                gField.wave[1] += gField.waveStep[1];
                gField.wave[2] += gField.waveStep[2];
                gField.wave[3] += gField.waveStep[3];
                gField.wave[4] += gField.waveStep[4];
                gField.wave[5] += gField.waveStep[5];
                gField.waveFrames--;
            }
        } else {
            if (gField.waveFrames > 0) {
                goto step;
            }
            gField.wave[5] = 0;
            gField.wave[4] = 0;
            gField.wave[3] = 0;
            gField.wave[2] = 0;
            gField.wave[1] = 0;
            gField.wave[0] = 0;
            gField.waves = 0;
        }
        gField.phaseX += gField.wave[4] >> 16;
        gField.phaseY += gField.wave[5] >> 16;
    }
    ax = gField.wave[0] >> 16;
    ay = gField.wave[1] >> 16;
    dy = gField.wave[3] >> 16;
    dx = gField.wave[2] >> 16;
    b = (s16)gField.phaseY + dy * 11;
    for (i = 14; i < 17; i++) {
        y = (rcos(b) * ay) >> 12;
        b += dy;
        a = (s16)gField.phaseX;
        for (j = 0; j < 20; j++) {
            x = (rcos(a) * ax) >> 12;
            a += dx;
            p = &gField.wavePolys[gBufferIndex][i * 20 + j];
            if (j != 0) {
                p->x0 = p->x2 = (p - 1)->x1 = (p - 1)->x3 = j * 16 + x;
                if (j == 19) {
                    gField.wavePolys[gBufferIndex][i * 20 + j].x1 = gField.wavePolys[gBufferIndex][i * 20 + j].x3 = 0x141;
                }
            } else {
                gField.wavePolys[gBufferIndex][i * 20 + j].x0 = gField.wavePolys[gBufferIndex][i * 20 + j].x2 = 0;
            }
            gField.wavePolys[gBufferIndex][i * 20 + j].y0 = gField.wavePolys[gBufferIndex][i * 20 + j].y1 = gField.wavePolys[gBufferIndex][i * 20 + j - 20].y2 = gField.wavePolys[gBufferIndex][i * 20 + j - 20].y3 = i * 16 + y - 0x30;
            if (i == 16) {
                gField.wavePolys[gBufferIndex][i * 20 + j].y2 = gField.wavePolys[gBufferIndex][i * 20 + j].y3 = 0xE0;
            }
            addPrim(&ot[pri], p);
        }
    }
    addPrim(&ot[pri], gField.waveCopy[gBufferIndex]);
    b = (s16)gField.phaseY;
    for (i = 0; i < 14; i++) {
        y = (rcos(b) * ay) >> 12;
        b += dy;
        a = (s16)gField.phaseX;
        for (j = 0; j < 20; j++) {
            x = (rcos(a) * ax) >> 12;
            a += dx;
            p = &gField.wavePolys[gBufferIndex][i * 20 + j];
            if (i != 0) {
                if (i == 13) {
                    gField.wavePolys[gBufferIndex][i * 20 + j - 20].y2 = gField.wavePolys[gBufferIndex][i * 20 + j - 20].y3 = gField.wavePolys[gBufferIndex][i * 20 + j].y0 = gField.wavePolys[gBufferIndex][i * 20 + j].y1 = y + 0xF0;
                    y = (rcos(b) * ay) >> 12;
                    gField.wavePolys[gBufferIndex][i * 20 + j].y2 = gField.wavePolys[gBufferIndex][i * 20 + j].y3 = y + 0xF0;
                } else {
                    p->y0 = p->y1 = (p - 20)->y2 = (p - 20)->y3 = i * 16 + 0x20 + y;
                }
            } else {
                gField.wavePolys[gBufferIndex][j].y0 = gField.wavePolys[gBufferIndex][j].y1 = 0x20;
            }
            if (j != 0) {
                gField.wavePolys[gBufferIndex][i * 20 + j].x0 = gField.wavePolys[gBufferIndex][i * 20 + j].x2 = gField.wavePolys[gBufferIndex][i * 20 + j - 1].x1 = gField.wavePolys[gBufferIndex][i * 20 + j - 1].x3 = j * 16 + x;
                if (j == 19) {
                    gField.wavePolys[gBufferIndex][i * 20 + j].x1 = gField.wavePolys[gBufferIndex][i * 20 + j].x3 = 0x141;
                }
            } else {
                gField.wavePolys[gBufferIndex][i * 20 + j].x0 = gField.wavePolys[gBufferIndex][i * 20 + j].x2 = 0;
            }
            addPrim(&ot[pri], p);
        }
    }
    for (i = 0; i < 15; i++) {
        addPrim(&ot[pri], &gField.waveCopy[gBufferIndex][i + 1]);
    }
    gWaveBackOffsets[gBufferIndex][0] = gBufferIndex * gBufferWidth;
    gWaveBackOffsets[gBufferIndex][1] = 0;
    SetDrawOffset(&gWaveBackPrims[gBufferIndex], gWaveBackOffsets[gBufferIndex]);
    addPrim(&ot[pri], &gWaveBackPrims[gBufferIndex]);
}

/* Stop the waves and free them. */
void wavesStop(void) {
    gField.waves = 0;
    if (gWavesOn != 0) {
        memFree(gField.waveCopy[0]);
        memFree(gField.waveCopy[1]);
        memFree(gField.wavePolys[0]);
        memFree(gField.wavePolys[1]);
        gWavesOn = 0;
    }
}
