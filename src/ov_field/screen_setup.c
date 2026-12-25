#include "field.h"
#include "ov_field/field_parts.h"

/* Checking the disc, signs for ailments, copies of the screen that fade, and the screen buffers. */

void DecDCToutCallback(void (*done)(void));

/* Stop reading and set the drive to its usual mode. */
void discSetFieldMode(void) {
    if (gFromDisc != 0) {
        ((void (*)(s32))filesCancel)(0);
        filesWait(0);
        discSetMode(0);
        filesWait(0);
        VSync(3);
        do {
            VSync(3);
        } while (CdControlB(8, 0, gDriveAnswer) == 0);
    }
}

/* Read a file from the PC of the developers. */
void pcFileReadTo(char *name, void *dst, s32 size) {
    s32 pcFile;

    pcFile = PCopen(name, 0, 0);
    PCread(pcFile, dst, size);
    PCclose(pcFile);
}

/* Load the file tables of disc n; returns 0 if fine, 2 for a wrong disc type, 3 for the other disc. */
s32 discCheck(s32 n) {
    s32 buf[0xC];
    u8 loc[8];
    s32 r;

    filesWait(0);
    if (gFromDisc == 0) {
        r = 0;
        if (n == 1) {
            pcFileReadTo("c:\\work\\cdrom.mdg", gDiscFiles[0], 0x60E0);
            pcFileReadTo("c:\\work\\cdrom.fid", gDiscFiles[1], 0x22);
            pcFileReadTo("c:\\work\\cdrom.fnd", gDiscFiles[2], 0x60E00);
        } else {
            pcFileReadTo("c:\\work\\cdrom2.mdg", gDiscFiles[0], 0x60E0);
            pcFileReadTo("c:\\work\\cdrom2.fid", gDiscFiles[1], 0x22);
            pcFileReadTo("c:\\work\\cdrom2.fnd\0A    ", gDiscFiles[2], 0x60E00);
        }
        gDiscNumber = n;
    } else {
        CdIntToPos(0, loc);
        do {
            VSync(3);
            CdControlB(1, 0, gDriveAnswer);
        } while (!(gDriveAnswer[0] & 0x10));
        do {
            VSync(3);
            CdControlB(1, 0, gDriveAnswer);
        } while (gDriveAnswer[0] & 0x10);
        do {
            VSync(3);
            r = CdControlB(1, 0, gDriveAnswer);
        } while (!(gDriveAnswer[0] & 2) || r == 0);
        do {
            VSync(3);
        } while (CdControlB(0x13, 0, gDriveAnswer) == 0);
        do {
            VSync(3);
        } while (CdControlB(2, loc, gDriveAnswer) == 0);
        VSync(3);
        r = CdControlB(0x15, 0, gDriveAnswer);
        VSync(3);
        if (((gDriveAnswer[0] & 1) && (gDriveAnswer[1] & 0x40)) || r == 0) {
            return 2;
        }
        discSetMode(0xA0);
        filesWait(0);
        VSync(3);
        VSync(3);
        sectorsLoad(0x17, buf, 0x2C, 0);
        filesWait(0);
        r = 2;
        if (buf[8] == 0x4F524843 && buf[9] == 0x52434F4E) {
            r = 3;
            if (*(u8 *)buf == n) {
                sectorsLoad(0x18, gDiscFiles[0], 0x60E0, 0);
                r = 0;
                filesWait(0);
                sectorsLoad(0x25, gDiscFiles[1], 0x22, 0);
                filesWait(0);
            }
        }
    }
    if (r == 0) {
        gDiscNumber = n;
    }
    return r;
}

/* Draw the icons of the active ailments, right-aligned at x = 0x130. */
void ailmentsDraw(u32 *ot, s32 n) {
    s32 w = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gAilmentsShown[i] != 0) {
            w += gAilmentIcons[i * 4 + 2];
            (*(gAilmentPolys + i))[n].x0 = 0x130 - w; /* FAKE: `gAilmentPolys[i][n]` */
            gAilmentPolys[i][n].y0 = gAilmentIcons[i * 4 + 1] + 8;
            gAilmentPolys[i][n].x1 = gAilmentIcons[i * 4 + 2] + 0x130 - w;
            gAilmentPolys[i][n].y1 = gAilmentIcons[i * 4 + 1] + 8;
            gAilmentPolys[i][n].x2 = 0x130 - w;
            gAilmentPolys[i][n].y2 = gAilmentIcons[i * 4 + 1] + 8 + gAilmentIcons[i * 4 + 3];
            gAilmentPolys[i][n].x3 = gAilmentIcons[i * 4 + 2] + 0x130 - w;
            gAilmentPolys[i][n].y3 = gAilmentIcons[i * 4 + 1] + 8 + gAilmentIcons[i * 4 + 3];
            AddPrim(ot, &gAilmentPolys[i][n]);
        }
    }
}

/* Draw the mark for a slowed down (isFast = 0) or sped up game at x, y. */
void speedMarkDraw(s32 x, s32 y, u32 *ot, s32 n, s32 isFast) {
    s32 i;

    for (i = 0; i < 3; i++) {
        gSpeedMarks[i][n].x0 = x;
        gSpeedMarks[i][n].y0 = y;
        gSpeedMarks[i][n].x1 = x + 0x3C;
        gSpeedMarks[i][n].y1 = y;
        gSpeedMarks[i][n].x2 = x;
        gSpeedMarks[i][n].y2 = y + 0xF;
        gSpeedMarks[i][n].x3 = x + 0x3C;
        gSpeedMarks[i][n].y3 = y + 0xF;
    }
    if (isFast == 0) {
        AddPrim(ot, &gSpeedMarks[1][n]);
    } else {
        AddPrim(ot, &gSpeedMarks[2][n]);
    }
    AddPrim(ot, &gSpeedMarks[0][n]);
}

/* Prepare the polygons of the ailment icons. */
void ailmentsPrepare(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        POLY_FT4 *poly = &gAilmentPolys[i][0];
        POLY_FT4 *polyCopy = &gAilmentPolys[i][1];

        SetPolyFT4(poly);
        poly->u0 = gAilmentIcons[i * 4];
        poly->v0 = gAilmentIcons[i * 4 + 1] + 0x70;
        poly->u1 = gAilmentIcons[i * 4] + gAilmentIcons[i * 4 + 2];
        poly->v1 = gAilmentIcons[i * 4 + 1] + 0x70;
        poly->u2 = gAilmentIcons[i * 4];
        poly->v2 = gAilmentIcons[i * 4 + 1] + 0x70 + gAilmentIcons[i * 4 + 3];
        poly->u3 = gAilmentIcons[i * 4] + gAilmentIcons[i * 4 + 2];
        poly->v3 = gAilmentIcons[i * 4 + 1] + 0x70 + gAilmentIcons[i * 4 + 3];
        poly->r0 = 0x80;
        poly->g0 = 0x80;
        poly->b0 = 0x80;
        poly->clut = GetClut(0x30, 0xFB);
        poly->tpage = GetTPage(0, 0, 0x380, 0x70);
        *polyCopy = *poly;
    }
}

/* Prepare the polygons of the ailment icons and of the game speed marks. */
void ailmentsSpeedPrepare(void) {
    s32 i;

    ailmentsPrepare();
    for (i = 0; i < 3; i++) {
        POLY_FT4 *poly = &gSpeedMarks[i][0];
        POLY_FT4 *polyCopy = &gSpeedMarks[i][1];

        SetPolyFT4(poly);
        poly->u0 = 0xA0;
        poly->v0 = i * 15 + 0x80;
        poly->u1 = 0xDC;
        poly->v1 = i * 15 + 0x80;
        poly->u2 = 0xA0;
        poly->v2 = i * 15 + 0x8F;
        poly->u3 = 0xDC;
        poly->v3 = i * 15 + 0x8F;
        poly->r0 = 0x80;
        poly->g0 = 0x80;
        poly->b0 = 0x80;
        poly->clut = GetClut(0x40, 0xFB);
        if (i == 0) {
            poly->tpage = GetTPage(0, 2, 0x3A8, 0x80);
            poly->code |= 2;
        } else {
            poly->tpage = GetTPage(0, 0, 0x3A8, 0x80);
        }
        *polyCopy = poly[0];
    }
}

/* Soft reset when L1, L2, R1, R2, Select and Start are held. */
void fieldResetCheck(void) {
    if ((gPadRaw & 0x90F) == 0x90F) {
        softReset();
    }
}

/* Free the copy of the picture made for the fade below. */
void fadeCopyFree(void) {
    memFree(gFadeCopy);
}

/* Start a fade to black: keep a copy of the picture on the screen and prepare the darkening tiles. */
void fadeCopyBegin(void) {
    void *place; /* FAKE: not used again */

    gFadeCopy = place = memAlloc(0x28000, 1, 2);
    vramStore(gBufferIndex * 320, 0, 320, 0xE0, gFadeCopy);
    SetTile(&gFadeCopyTiles[0]);
    gFadeCopyTiles[0].r0 = 0;
    gFadeCopyTiles[0].g0 = 0;
    gFadeCopyTiles[0].b0 = 0;
    gFadeCopyTiles[0].y0 = 0;
    gFadeCopyTiles[0].x0 = 0;
    gFadeCopyTiles[0].w = 320;
    gFadeCopyTiles[0].h = 0xE0;
    gFadeCopyTiles[0].code |= 2;
    gFadeCopyTiles[1] = gFadeCopyTiles[0];
    SetDrawMode(&gFadeCopyModes[0], 0, 0, GetTPage(0, 2, 0, 0), 0);
    SetDrawMode(&gFadeCopyModes[1], 0, 0, GetTPage(0, 2, 0, 0), 0);
    DrawSync(0);
}

/* One step of the fade to black; -1 while it is still running, 0 at the end. */
s32 fadeCopyStep(void) {
    screenBufferSwap();
    ClearOTagR(gDrawBuffer->ot2, 8);
    addPrim(gDrawBuffer->ot2, &gFadeCopyTiles[gBufferIndex]);
    addPrim(gDrawBuffer->ot2, &gFadeCopyModes[gBufferIndex]);
    drawAndVblankWait();
    gDrawBuffers[gBufferIndex].draw.ofs[0] = gBufferIndex * 320;
    gDrawBuffers[gBufferIndex].draw.ofs[1] = 0;
    PutDrawEnv(&gDrawBuffer->draw);
    PutDispEnv(&gDrawBuffer->disp);
    SetDispMask(1);
    if (gFadeCopyTiles[gBufferIndex].r0 == 0xFC || gFadeCopyTiles[gBufferIndex].r0 == 0xFF) {
        ClearImage(&gDrawBuffer->draw.clip, 0, 0, 0);
        gFadeCopyTiles[gBufferIndex].r0 = gFadeCopyTiles[gBufferIndex].g0 = gFadeCopyTiles[gBufferIndex].b0 = 0xFF;
        return 0;
    }
    gFadeCopyTiles[gBufferIndex].r0 += 12;
    gFadeCopyTiles[gBufferIndex].g0 += 12;
    gFadeCopyTiles[gBufferIndex].b0 += 12;
    vramLoad(gBufferIndex * 320, 0, 320, 224, gFadeCopy);
    DrawOTag(&gDrawBuffer->ot2[7]);
    return -1;
}

/* Set the visible part of both screen buffers. */
void screenSetClip(void) {
    gDrawBuffers[0].disp.screen.y = 10;
    gDrawBuffers[1].disp.screen.y = 10;
    gDrawBuffers[0].disp.screen.w = 0x100;
    gDrawBuffers[1].disp.screen.w = 0x100;
    gDrawBuffers[0].disp.screen.x = 0;
    gDrawBuffers[1].disp.screen.x = 0;
    gDrawBuffers[0].disp.screen.h = 0xD8;
    gDrawBuffers[1].disp.screen.h = 0xD8;
}

/* Set up both screen buffers. */
void screenBuffersInit(void) {
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 0x140, 0xE0);
    SetDefDrawEnv(&gDrawBuffers[1].draw, 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x140, 0xE0);
    screenSetClip();
    VSync(0);
    PutDrawEnv(&gDrawBuffer->draw);
    PutDispEnv(&gDrawBuffer->disp);
}

/* Set up the graphics hardware for the field. */
void fieldGraphicsInit(void) {
    ResetGraph(1);
    InitGeom();
    SetGeomOffset(0xA0, 0x78);
    SetGeomScreen(0x80);
    screenBuffersInit();
    SetFarColor(0xFF, 0xFF, 0xFF);
    SetFogNear(0xBB8, 0x500);
    SetBackColor(0, 0, 0);
}

/* Make the camera matrix that looks from one point at another. */
void cameraLookAt(MATRIX *matrix, SVECTOR *from, SVECTOR *target, SVECTOR *upward) {
    VECTOR v, z, x, y;

    v.vx = upward->vx;
    v.vy = upward->vy;
    v.vz = upward->vz;
    VectorNormal(&v, &y);
    v.vx = target->vx - from->vx;
    v.vy = target->vy - from->vy;
    v.vz = target->vz - from->vz;
    VectorNormal(&v, &z);
    OuterProduct12(&y, &z, &v);
    VectorNormal(&v, &x);
    OuterProduct12(&z, &x, &v);
    VectorNormal(&v, &y);
    matrix->m[0][0] = x.vx;
    matrix->m[0][1] = x.vy;
    matrix->m[0][2] = x.vz;
    matrix->m[1][0] = y.vx;
    matrix->m[1][1] = y.vy;
    matrix->m[1][2] = y.vz;
    matrix->m[2][0] = z.vx;
    matrix->m[2][1] = z.vy;
    matrix->m[2][2] = z.vz;
    PushMatrix();
    ApplyMatrix(matrix, from, &v);
    matrix->t[0] = -v.vx;
    matrix->t[1] = -v.vy;
    matrix->t[2] = -v.vz;
    PopMatrix();
}

/* Set the semi-transparency bit in the colors of a palette. */
void clutSetStp(u32 *clut, s32 n) {
    n = n / 2;
    while (--n != -1) {
        *clut++ |= 0x80008000;
    }
}

/* Clear the semi-transparency bit in the colors of a palette. */
void clutClearStp(u16 *clut, s32 n) {
    u32 *dotPair = (u32 *)clut;

    n = n / 2;
    while (--n != -1) {
        *dotPair++ &= 0x7FFF7FFF;
    }
}

/* Copy an image and its palette to video memory. */
void imageClutLoad(void *image, s32 x, s32 y, s32 clutX, s32 clutY) {
    timLoadAt(image, clutX, clutY, x, y);
    DrawSync(0);
}
