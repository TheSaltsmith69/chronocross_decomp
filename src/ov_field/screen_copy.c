#include "field.h"
#include "ov_field/field_parts.h"

/* Copies of the screen that fade into the next picture. */

/* Set the bit for semitransparency of each dot in a part of the VRAM, 64 dots wide. */
void vramStpSet(s32 x, s32 y, s32 h) {
    u32 *dots = (u32 *)memAlloc(h << 7, 1, 2);
    u32 *dotPair;
    s32 i;

    vramStore(x, y, 0x40, h, dots);
    dotPair = dots;
    for (i = 0; i < (h << 5); i += 8) {
        dotPair[0] |= 0x80008000;
        dotPair[1] |= 0x80008000;
        dotPair[2] |= 0x80008000;
        dotPair[3] |= 0x80008000;
        dotPair[4] |= 0x80008000;
        dotPair[5] |= 0x80008000;
        dotPair[6] |= 0x80008000;
        dotPair[7] |= 0x80008000;
        dotPair += 8;
    }
    vramLoad(x, y, 0x40, h, dots);
    memFree(dots);
}

/* Color of a copy of the screen. */
void screenCopyColor(u8 color, s32 n) {
    s32 i;
    /* FAKE: gScreenCopies2[n].strips[i] */
    for (i = 0; i < 5; i++) {
        ((POLY_FT4 *)((s32)gScreenCopies2[0].strips + n * sizeof(ScreenCopy) + i * sizeof(gScreenCopies2[0].strips[0])))[gBufferIndex].r0 = color;
        ((POLY_FT4 *)((s32)gScreenCopies2[0].strips + n * sizeof(ScreenCopy) + i * sizeof(gScreenCopies2[0].strips[0])))[gBufferIndex].g0 = color;
        ((POLY_FT4 *)((s32)gScreenCopies2[0].strips + n * sizeof(ScreenCopy) + i * sizeof(gScreenCopies2[0].strips[0])))[gBufferIndex].b0 = color;
    }
}

/* Draw everything now and show it. */
void drawAndShowNow(void) {
    DrawSync(0);
    VSync(0);
    if (!((gFieldBits >> 5) & 1)) {
        ClearImage(&gDrawBuffer->draw.clip, 0, 0, 0);
    }
    gDrawBuffers[gBufferIndex & 1].draw.ofs[0] = (gBufferIndex & 1) * 320;
    gDrawBuffers[gBufferIndex & 1].draw.ofs[1] = 0;
    PutDrawEnv(&gDrawBuffer->draw);
    PutDispEnv(&gDrawBuffer->disp);
    DrawOTag(&gDrawBuffer->ot2[7]);
}

/* The last picture goes slowly away over the new one: set it up and draw it twice, for both frame buffers. */
void screenCopyFadeStart(s32 abe, s32 blend, s32 frames) {
    s32 i, x;

    screenCopySetUp(abe, blend, 0x280, 0, 0x280, 0, 0);
    frames = 0x800000 / frames;
    gScreenCopies2[0].color.w = 0x800000;
    gScreenCopies2[0].step = frames;
    for (i = 0; i < 2; i++) {
        fieldFrameBegin();
        screenCopyDraw(gDrawBuffer->ot2, 0);
        drawAndShowNow();
    }
    x = 0x280;
    for (i = 0; i < 5; i++) {
        vramStpSet(x, 0, 0xE0);
        x += 0x40;
    }
    for (i = 0; i < 2; i++) {
        fieldFrameBegin();
        screenCopyDraw(gDrawBuffer->ot2, 0);
        drawAndShowNow();
    }
}

/* Set up a copy of the screen, five strips of 64 dots. */
void screenCopySetUp(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n) {
    s32 i;
    POLY_FT4 *strip, *strip2;
    SVECTOR *corners;
    RECT *window, *window2;

    gScreenCopies2[n].stp = 0;
    svectorClear(&gScreenCopies2[n].rot);
    {
        VECTOR *scale = &gScreenCopies2[n].scale;
        s16 *pos = &gScreenCopies2[n].x;

        scale->vx = 0x1000;
        scale->vy = 0x1000;
        scale->vz = 0x1000;
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = 0x200;
    }
    SetDrawStp(&gScreenCopies2[n].stpOn[0], 1);
    SetDrawStp(&gScreenCopies2[n].stpOn[1], 1);
    SetDrawStp(&gScreenCopies2[n].stpOff[0], 0);
    SetDrawStp(&gScreenCopies2[n].stpOff[1], 0);
    for (i = 0; i < 5; i++) {
        strip = gScreenCopies2[n].strips[i];
        corners = gScreenCopies2[n].corners[i];
        SetPolyFT4(strip);
        strip2 = strip + 1;
        SetPolyFT4(strip2);
        corners[0].vx = i * 0x40 - 0xA0;
        corners[0].vy = -0x78;
        corners[0].vz = 0;
        corners[1].vx = i * 0x40 - 0x60;
        corners[1].vy = -0x78;
        corners[1].vz = 0;
        corners[2].vx = i * 0x40 - 0xA0;
        corners[2].vy = 0x67;
        corners[2].vz = 0;
        corners[3].vx = i * 0x40 - 0x60;
        corners[3].vy = 0x67;
        corners[3].vz = 0;
        window = (RECT *)(i * sizeof(gScreenCopies2[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&gScreenCopies2[0].window[0][0]);
        window->x = 0;
        window->y = 0;
        window->w = 0xFF;
        window->h = 0xFF;
        window2 = (RECT *)(i * sizeof(gScreenCopies2[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&gScreenCopies2[0].window[0][1]);
        window2->x = 0;
        window2->y = 0;
        window2->w = 0xFF;
        window2->h = 0xFF;
        SetDrawMode(&gScreenCopies2[n].mode[i][0], 0, 0, GetTPage(2, blend, x0 + i * 0x40, y0), &gScreenCopies2[n].window[i][1]);
        SetDrawMode(&gScreenCopies2[n].mode[i][1], 0, 0, GetTPage(2, blend, x1 + i * 0x40, y1), &gScreenCopies2[n].window[i][0]);
        strip->r0 = 0x80;
        strip->g0 = 0x80;
        strip->b0 = 0x80;
        SetSemiTrans(strip, abe);
        if (i == 4) {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
            corners[1].vx = 0xA0;
            corners[1].vy = -0x78;
            corners[1].vz = 0;
            corners[3].vx = 0xA0;
            corners[3].vy = 0x67;
            corners[3].vz = 0;
        } else {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
        }
        *strip2 = *strip;
        strip->tpage = GetTPage(2, blend, x0 + i * 0x40, y0);
        strip2->tpage = GetTPage(2, blend, x1 + i * 0x40, y1);
    }
}

/* The same as screenCopySetUp for the other two. */
void screenCopy2SetUp(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n) {
    s32 i;
    POLY_FT4 *strip, *strip2;
    SVECTOR *corners;
    RECT *window, *window2;

    gScreenCopies[n].stp = 0;
    svectorClear(&gScreenCopies[n].rot);
    {
        VECTOR *scale = &gScreenCopies[n].scale;
        s16 *pos = &gScreenCopies[n].x;

        scale->vx = 0x1000;
        scale->vy = 0x1000;
        scale->vz = 0x1000;
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = 0x200;
    }
    SetDrawStp(&gScreenCopies[n].stpOn[0], 1);
    SetDrawStp(&gScreenCopies[n].stpOn[1], 1);
    SetDrawStp(&gScreenCopies[n].stpOff[0], 0);
    SetDrawStp(&gScreenCopies[n].stpOff[1], 0);
    for (i = 0; i < 5; i++) {
        strip = gScreenCopies[n].strips[i];
        corners = gScreenCopies[n].corners[i];
        SetPolyFT4(strip);
        strip2 = strip + 1;
        SetPolyFT4(strip2);
        corners[0].vx = i * 0x40 - 0xA0;
        corners[0].vy = -0x78;
        corners[0].vz = 0;
        corners[1].vx = i * 0x40 - 0x60;
        corners[1].vy = -0x78;
        corners[1].vz = 0;
        corners[2].vx = i * 0x40 - 0xA0;
        corners[2].vy = 0x67;
        corners[2].vz = 0;
        corners[3].vx = i * 0x40 - 0x60;
        corners[3].vy = 0x67;
        corners[3].vz = 0;
        window = (RECT *)(i * sizeof(gScreenCopies2[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&gScreenCopies[0].window[0][0]);
        window->x = 0;
        window->y = 0;
        window->w = 0xFF;
        window->h = 0xFF;
        window2 = (RECT *)(i * sizeof(gScreenCopies2[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&gScreenCopies[0].window[0][1]);
        window2->x = 0;
        window2->y = 0;
        window2->w = 0xFF;
        window2->h = 0xFF;
        SetDrawMode(&gScreenCopies[n].mode[i][0], 0, 0, GetTPage(2, blend, x0 + i * 0x40, y0), &gScreenCopies[n].window[i][1]);
        SetDrawMode(&gScreenCopies[n].mode[i][1], 0, 0, GetTPage(2, blend, x1 + i * 0x40, y1), &gScreenCopies[n].window[i][0]);
        strip->r0 = 0x80;
        strip->g0 = 0x80;
        strip->b0 = 0x80;
        SetSemiTrans(strip, abe);
        if (i == 4) {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
            corners[1].vx = 0xA0;
            corners[1].vy = -0x78;
            corners[1].vz = 0;
            corners[3].vx = 0xA0;
            corners[3].vy = 0x67;
            corners[3].vz = 0;
        } else {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
        }
        *strip2 = *strip;
        strip->tpage = GetTPage(2, blend, x0 + i * 0x40, y0);
        strip2->tpage = GetTPage(2, blend, x1 + i * 0x40, y1);
    }
}

/* Draw a copy of the screen. */
void screenCopyDraw(u32 *ot, s32 n) {
    MATRIX matrix;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 depthPart, flag, i;

    if (gScreenCopies2[n].stp) {
        addPrim(ot, &gScreenCopies2[n].stpOff[gBufferIndex]);
    }
    gCopyOffsets[gBufferIndex][0] = gLayerScroll[0] + gBufferIndex * 320;
    gCopyOffsets[gBufferIndex][1] = gLayerScroll[1];
    SetDrawOffset(&gScreenCopies2[n].offset2[gBufferIndex], gCopyOffsets[gBufferIndex]);
    addPrim(ot, &gScreenCopies2[n].offset2[gBufferIndex]);
    SetGeomScreen(0x200);
    RotMatrix_gte(&gScreenCopies2[n].rot, &matrix);
    matrix.t[0] = gScreenCopies2[n].x;
    matrix.t[1] = gScreenCopies2[n].y;
    matrix.t[2] = gScreenCopies2[n].z;
    ScaleMatrix(&matrix, &gScreenCopies2[n].scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&gScreenCopies2[n].corners[i][0], &gScreenCopies2[n].corners[i][1], &gScreenCopies2[n].corners[i][2], &gScreenCopies2[n].corners[i][3], (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x0, (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x1, (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x2, (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x3, &depthPart, &flag);
        addPrim(ot, &gScreenCopies2[n].strips[i][gBufferIndex]);
        addPrim(ot, &gScreenCopies2[n].mode[i][gBufferIndex]);
    }
    if (gScreenCopies2[n].stp) {
        addPrim(ot, &gScreenCopies2[n].stpOn[gBufferIndex]);
    }
    gCopyBackOffsets[gBufferIndex][0] = gBufferIndex * 320;
    gCopyBackOffsets[gBufferIndex][1] = 0;
    SetDrawOffset(&gScreenCopies2[n].offset[gBufferIndex], gCopyBackOffsets[gBufferIndex]);
    addPrim(ot, &gScreenCopies2[n].offset[gBufferIndex]);
    SetGeomScreen(gCameraLens);
}

/* The same as screenCopyDraw for the other two. */
void screenCopy2Draw(u32 *ot, s32 n) {
    MATRIX matrix;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 depthPart, flag, i;

    if (gScreenCopies[n].stp) {
        addPrim(ot, &gScreenCopies[n].stpOff[gBufferIndex]);
    }
    gCopy2Offsets[gBufferIndex][0] = gLayerScroll[0] + gBufferIndex * 320;
    gCopy2Offsets[gBufferIndex][1] = gLayerScroll[1];
    SetDrawOffset(&gScreenCopies[n].offset2[gBufferIndex], gCopy2Offsets[gBufferIndex]);
    addPrim(ot, &gScreenCopies[n].offset2[gBufferIndex]);
    SetGeomScreen(0x200);
    RotMatrix_gte(&gScreenCopies[n].rot, &matrix);
    matrix.t[0] = gScreenCopies[n].x;
    matrix.t[1] = gScreenCopies[n].y;
    matrix.t[2] = gScreenCopies[n].z;
    ScaleMatrix(&matrix, &gScreenCopies[n].scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&gScreenCopies[n].corners[i][0], &gScreenCopies[n].corners[i][1], &gScreenCopies[n].corners[i][2], &gScreenCopies[n].corners[i][3], (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x0, (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x1, (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x2, (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x3, &depthPart, &flag);
        addPrim(ot, &gScreenCopies[n].strips[i][gBufferIndex]);
        addPrim(ot, &gScreenCopies[n].mode[i][gBufferIndex]);
    }
    if (gScreenCopies[n].stp) {
        addPrim(ot, &gScreenCopies[n].stpOn[gBufferIndex]);
    }
    gCopy2BackOffsets[gBufferIndex][0] = gBufferIndex * 320;
    gCopy2BackOffsets[gBufferIndex][1] = 0;
    SetDrawOffset(&gScreenCopies[n].offset[gBufferIndex], gCopy2BackOffsets[gBufferIndex]);
    addPrim(ot, &gScreenCopies[n].offset[gBufferIndex]);
    SetGeomScreen(gCameraLens);
}
