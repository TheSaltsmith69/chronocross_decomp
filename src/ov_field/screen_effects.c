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
void screenFadeStart(s32 i, s32 frames, s32 r, s32 g, s32 b, s32 abr) {
    s32 stepR, stepG, stepB;

    if (gDevMachine) {
        func_80317904(r, g, b, abr, frames);
    }
    if (frames == 0) {
        frames = 1;
    }
    stepR = ((r << 16) - gField.fades[i].color[0].w) / frames;
    stepG = ((g << 16) - gField.fades[i].color[1].w) / frames;
    stepB = ((b << 16) - gField.fades[i].color[2].w) / frames;
    gField.fades[i].abr = abr;
    gField.fades[i].left = frames;
    gField.fades[i].on = 1;
    gField.fades[i].step[0] = stepR;
    gField.fades[i].step[1] = stepG;
    gField.fades[i].step[2] = stepB;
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
void shadowMake(Shadow *shadow) {
    POLY_FT4 *poly = &shadow->poly[0];
    POLY_FT4 *polyCopy = &shadow->poly[1];

    SetPolyFT4(poly);
    shadow->v[3].vx = -0x200;
    shadow->v[3].vy = 0;
    shadow->v[3].vz = -0x200;
    shadow->v[2].vx = 0x200;
    shadow->v[2].vy = 0;
    shadow->v[2].vz = -0x200;
    shadow->v[1].vx = -0x200;
    shadow->v[1].vy = 0;
    shadow->v[1].vz = 0x200;
    shadow->v[0].vx = 0x200;
    shadow->v[0].vy = 0;
    shadow->v[0].vz = 0x200;
    poly->r0 = 0x40;
    poly->g0 = 0x40;
    poly->b0 = 0x40;
    poly->tpage = GetTPage(0, 2, 0x200, 0xE0);
    poly->clut = GetClut(0, 0xFB);
    SetSemiTrans(poly, 1);
    poly->u0 = 0;
    poly->v0 = 0xE0;
    poly->u1 = 0x1E;
    poly->v1 = 0xE0;
    poly->u2 = 0;
    poly->v2 = 0xFE;
    poly->u3 = 0x1E;
    poly->v3 = 0xFE;
    *polyCopy = *poly;
}

/* Let the picture move in waves: it becomes a net of 20 * 17 squares. 0: values from the script, 0xFF: usual ones. */
void wavesStart(s32 preset) {
    RECT r;
    s32 i, j;
    POLY_FT4 *poly, *poly2;
    s32 wave0, wave1, wave2, wave3, wave4, wave5, u, v, w, bottomOffset, topOffset;

    gField.waves = 1;
    if (gWavesOn == 0) {
        gField.waveCopy[0] = memAlloc(0x180, 0, 2);
        gField.waveCopy[1] = memAlloc(0x180, 0, 2);
        gField.wavePolys[0] = memAlloc(0x3840, 0, 2);
        gField.wavePolys[1] = memAlloc(0x3840, 0, 2);
        gField.waveDepth = 7;
        gWavesOn = 1;
        for (j = 0, bottomOffset = -0x450, topOffset = -0x460; j < 17; j++) {
            for (i = 0; i < 20; i++) {
                poly = &gField.wavePolys[0][i + j * 20];
                poly2 = &gField.wavePolys[1][i + j * 20];
                SetPolyFT4(poly);
                SetSemiTrans(poly, 0);
                poly->r0 = 0x80;
                poly->g0 = 0x80;
                poly->b0 = 0x80;
                poly->x0 = i * 16;
                poly->y0 = j * 16;
                poly->x1 = i * 16 + 16;
                poly->y1 = j * 16;
                poly->x2 = i * 16;
                poly->y2 = j * 16 + 16;
                poly->x3 = i * 16 + 16;
                poly->y3 = j * 16 + 16;
                if (j >= 14) {
                    u = (i * 16) & 0x3F;
                    v = (i >> 2) * 16 + topOffset;
                    w = (i >> 2) * 16 + bottomOffset;
                    poly->u0 = u;
                    poly->v0 = v;
                    poly->u1 = u + 16;
                    poly->v1 = v;
                    poly->u2 = u;
                    poly->v2 = w;
                    poly->u3 = u + 16;
                    poly->v3 = w;
                    poly->tpage = GetTPage(2, 0, 0x340, 0);
                    *poly2 = *poly;
                } else {
                    poly->u0 = (i * 16) & 0x3F;
                    poly->v0 = j * 16;
                    poly->u1 = ((i * 16) & 0x3F) + 16;
                    poly->v1 = j * 16;
                    poly->u2 = (i * 16) & 0x3F;
                    poly->v2 = j * 16 + 16;
                    poly->u3 = ((i * 16) & 0x3F) + 16;
                    poly->v3 = j * 16 + 16;
                    poly->tpage = GetTPage(2, 0, (i * 16) & 0xFFC0, 0);
                    *poly2 = *poly;
                    poly2->tpage = GetTPage(2, 0, ((i * 16) & 0xFFC0) + 0x140, 0);
                }
            }
            bottomOffset += 80;
            topOffset += 80;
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
        wave0 = scriptArg(1);
        wave1 = scriptArg(3);
        wave2 = scriptArg(5);
        wave3 = scriptArg(7);
        wave4 = scriptArg(9);
        wave5 = scriptArg(11);
        wavesChange(wave0, wave1, wave2, wave3, wave4, wave5, scriptArg(13));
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

/* Change the waves over so many frames: height across and down, how close, how fast. */
void wavesChange(s32 sizeX, s32 sizeY, s32 stepX, s32 stepY, s32 speedX, s32 speedY, s32 frames) {
    s32 step0, step1, step2, step3, step4, step5;

    if (frames == 0) {
        frames = 1;
    }
    step0 = ((sizeX << 16) - gField.wave[0]) / frames;
    step1 = ((sizeY << 16) - gField.wave[1]) / frames;
    step2 = ((stepX << 16) - gField.wave[2]) / frames;
    step3 = ((stepY << 16) - gField.wave[3]) / frames;
    step4 = ((speedX << 16) - gField.wave[4]) / frames;
    step5 = ((speedY << 16) - gField.wave[5]) / frames;
    gField.waveFrames = frames;
    gField.waveStep[0] = step0;
    gField.waveStep[1] = step1;
    gField.waveStep[2] = step2;
    gField.waveStep[3] = step3;
    gField.waveStep[4] = step4;
    gField.waveStep[5] = step5;
}

/* Draw the waves. */
void wavesDraw(u32 *ot) {
    s32 sizeX, sizeY, dx, dy, pri, i, j, phaseX, phaseY, x, y;
    POLY_FT4 *poly;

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
    sizeX = gField.wave[0] >> 16;
    sizeY = gField.wave[1] >> 16;
    dy = gField.wave[3] >> 16;
    dx = gField.wave[2] >> 16;
    phaseY = (s16)gField.phaseY + dy * 11;
    for (i = 14; i < 17; i++) {
        y = (rcos(phaseY) * sizeY) >> 12;
        phaseY += dy;
        phaseX = (s16)gField.phaseX;
        for (j = 0; j < 20; j++) {
            x = (rcos(phaseX) * sizeX) >> 12;
            phaseX += dx;
            poly = &gField.wavePolys[gBufferIndex][i * 20 + j];
            if (j != 0) {
                poly->x0 = poly->x2 = (poly - 1)->x1 = (poly - 1)->x3 = j * 16 + x;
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
            addPrim(&ot[pri], poly);
        }
    }
    addPrim(&ot[pri], gField.waveCopy[gBufferIndex]);
    phaseY = (s16)gField.phaseY;
    for (i = 0; i < 14; i++) {
        y = (rcos(phaseY) * sizeY) >> 12;
        phaseY += dy;
        phaseX = (s16)gField.phaseX;
        for (j = 0; j < 20; j++) {
            x = (rcos(phaseX) * sizeX) >> 12;
            phaseX += dx;
            poly = &gField.wavePolys[gBufferIndex][i * 20 + j];
            if (i != 0) {
                if (i == 13) {
                    gField.wavePolys[gBufferIndex][i * 20 + j - 20].y2 = gField.wavePolys[gBufferIndex][i * 20 + j - 20].y3 = gField.wavePolys[gBufferIndex][i * 20 + j].y0 = gField.wavePolys[gBufferIndex][i * 20 + j].y1 = y + 0xF0;
                    y = (rcos(phaseY) * sizeY) >> 12;
                    gField.wavePolys[gBufferIndex][i * 20 + j].y2 = gField.wavePolys[gBufferIndex][i * 20 + j].y3 = y + 0xF0;
                } else {
                    poly->y0 = poly->y1 = (poly - 20)->y2 = (poly - 20)->y3 = i * 16 + 0x20 + y;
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
            addPrim(&ot[pri], poly);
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
