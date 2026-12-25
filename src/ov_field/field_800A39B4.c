#include "field.h"

typedef struct { u8 b[0x4000]; } SoundData;
typedef struct { s16 v[0x200]; } StoryFlags;       /* what is saved of the script variables ... */
typedef struct { u8 b[0x3D0]; } StoryFlagsPart;    /* ... and what of it is copied in each frame */

typedef struct { u8 b[8]; } StoryFlagsHead;

/* Two corners in one register each, for NormalClip and gte_ldsxy3. */
#define PACK_XZ(x, z) (((x) << 16) + (z))
#define CORNER(p) (((p).z << 16) + (p).x)

/* One bit of a word, read as a bitfield: `== 1` is other code than with a shift. */
#define BIT_OF(x, n) (((struct { u32 lo : n, bit : 1; } *)&(x))->bit)

/* A rectangle that is copied as two words. */
typedef struct { s32 xy, wh; } RectWords;

/* What the main program runs next. */
typedef struct { u32 lo : 4, next : 4; } NextMode;

/* First part of the file of an area. */
typedef struct {
    s16 camera[9], cameraX, cameraY, cameraZ;
    u16 distance;
    s16 maxX, minX, maxY, minY, nobjects, nlayers;
    s16 pad26;
    struct { u16 scroll, unused2; } layers[1]; /* 0x28, for layerScroll */
} AreaHeader;

void flashTask(void *task);
extern u8 gSmallFontData[];
extern NextMode gProgramState;
/* the library in libpress.c */
void DecDCTvlcBuild(void *table);
void DecDCTReset(s32 mode);
void DecDCTin(void *codes, s32 mode);
void DecDCTout(void *dots, s32 size);
void DecDCToutCallback(void (*done)(void));
void DecDCTvlcSize(s32 size);                    /* DecDCTvlcSize2 */
s32 DecDCTvlc(void *picture, void *codes, void *table);   /* DecDCTvlc2 */
extern volatile u32 D_1F801098;                  /* control of the DMA from the MDEC */
extern s32 gBattleSongSounds;
extern SoundData *gBattleSong;
extern SoundData gSongData;
extern FileLoad gAreaLoads[3];
extern u8 gFlashBackColor[4], gFlashFrontColor[4];
/* triangles and quadrangles of a model, with everything (slow) */
void actorDrawFT3(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFT4(Actor *, void *data, s32 count, u32 *ot);
void shopMain(s32);
void nameEntry(s32);
void traderMain(s32);
void smithMain(s32);
void menuMain(s32);
void newGamePlusStart(void);
void monsterMenuRun(void);
void standInMenuRun(void);
void partyMenuRun(void);
/* parts of the developers' tools, not on the disc */
s32 func_8031A4DC(void **data, MovieHeader **header);   /* filmPictureFind and ... */
void func_8031A5D8(void);                              /* filmKeepReading for a movie on the PC */
void func_80315DE8(void);
void func_80317888(char *name);
void func_80317904(s32 r, s32 g, s32 b, s32 abr, s32 frames);
void func_803197C0(void);
void func_803198FC(u32 *ot, u32 *ot2, s32 buffer);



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
    s32 fd;

    fd = PCopen(name, 0, 0);
    PCread(fd, dst, size);
    PCclose(fd);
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

/* Draw the mark for a slowed down (on = 0) or sped up game at x, y. */
void speedMarkDraw(s32 x, s32 y, u32 *ot, s32 n, s32 on) {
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
    if (on == 0) {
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
        POLY_FT4 *p = &gAilmentPolys[i][0];
        POLY_FT4 *q = &gAilmentPolys[i][1];

        SetPolyFT4(p);
        p->u0 = gAilmentIcons[i * 4];
        p->v0 = gAilmentIcons[i * 4 + 1] + 0x70;
        p->u1 = gAilmentIcons[i * 4] + gAilmentIcons[i * 4 + 2];
        p->v1 = gAilmentIcons[i * 4 + 1] + 0x70;
        p->u2 = gAilmentIcons[i * 4];
        p->v2 = gAilmentIcons[i * 4 + 1] + 0x70 + gAilmentIcons[i * 4 + 3];
        p->u3 = gAilmentIcons[i * 4] + gAilmentIcons[i * 4 + 2];
        p->v3 = gAilmentIcons[i * 4 + 1] + 0x70 + gAilmentIcons[i * 4 + 3];
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->clut = GetClut(0x30, 0xFB);
        p->tpage = GetTPage(0, 0, 0x380, 0x70);
        *q = *p;
    }
}

/* Prepare the polygons of the ailment icons and of the game speed marks. */
void ailmentsSpeedPrepare(void) {
    s32 i;

    ailmentsPrepare();
    for (i = 0; i < 3; i++) {
        POLY_FT4 *p = &gSpeedMarks[i][0];
        POLY_FT4 *q = &gSpeedMarks[i][1];

        SetPolyFT4(p);
        p->u0 = 0xA0;
        p->v0 = i * 15 + 0x80;
        p->u1 = 0xDC;
        p->v1 = i * 15 + 0x80;
        p->u2 = 0xA0;
        p->v2 = i * 15 + 0x8F;
        p->u3 = 0xDC;
        p->v3 = i * 15 + 0x8F;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->clut = GetClut(0x40, 0xFB);
        if (i == 0) {
            p->tpage = GetTPage(0, 2, 0x3A8, 0x80);
            p->code |= 2;
        } else {
            p->tpage = GetTPage(0, 0, 0x3A8, 0x80);
        }
        *q = p[0];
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
    void *p; /* FAKE: not used again */

    gFadeCopy = p = memAlloc(0x28000, 1, 2);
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
void cameraLookAt(MATRIX *m, SVECTOR *from, SVECTOR *at, SVECTOR *up) {
    VECTOR v, z, x, y;

    v.vx = up->vx;
    v.vy = up->vy;
    v.vz = up->vz;
    VectorNormal(&v, &y);
    v.vx = at->vx - from->vx;
    v.vy = at->vy - from->vy;
    v.vz = at->vz - from->vz;
    VectorNormal(&v, &z);
    OuterProduct12(&y, &z, &v);
    VectorNormal(&v, &x);
    OuterProduct12(&z, &x, &v);
    VectorNormal(&v, &y);
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    PushMatrix();
    ApplyMatrix(m, from, &v);
    m->t[0] = -v.vx;
    m->t[1] = -v.vy;
    m->t[2] = -v.vz;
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
    u32 *p = (u32 *)clut;

    n = n / 2;
    while (--n != -1) {
        *p++ &= 0x7FFF7FFF;
    }
}

/* Copy an image and its palette to video memory. */
void imageClutLoad(void *image, s32 x, s32 y, s32 clutX, s32 clutY) {
    timLoadAt(image, clutX, clutY, x, y);
    DrawSync(0);
}

/* Start loading the third file of area a. */
void areaThirdFileLoad(s32 a) {
    s32 n;
    u8 *p;

    fileSetDirectory(5);
    n = a * 3 + 0x85;
    p = memAlloc(fileSize(n), 1, 2);
    gAreaTextureFile = p;
    fileLoad(n, p, 0);
}

/* Is that file loaded? 0 if yes, -1 if not. */
s32 areaThirdFileReady(void) {
    if (filesLoading() != 0) {
        return -1;
    }
    gAreaAhead = -1;
    return 0;
}

/* Start loading the first two files of area n. */
void areaTwoFilesLoad(s32 n) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 f;

    fileSetDirectory(5);
    f = n * 3;
    gAreaLoads[0].file = f + 0x83;
    gAreaLoads[0].dst = gAreaFile0 = memAlloc(fileSize(f + 0x83), 1, 2);
    gAreaLoads[1].file = f + 0x84;
    gAreaLoads[1].dst = gAreaFile1 = memAlloc(fileSize(f + 0x84), 1, 2);
    gAreaLoads[2].file = 0;
    gAreaLoads[2].dst = 0;
    fileListLoad(gAreaLoads, 0);
}

/* Load the files of area n ahead; 0 when they are there, -1 while loading. Files of another area are thrown away. */
s32 areaLoadAhead(s32 n) {
    fileSetDirectory(5);
    if (filesLoading() != 0) {
        return -1;
    }
    if (n == gAreaAhead) {
        return 0;
    }
    if (gAreaAheadState == 0) {
        memFree(gAreaFile0);
        memFree(gAreaFile1);
        return gAreaAheadState = -1;
    }
    areaTwoFilesLoad(n);
    gAreaAhead = n;
    return -1;
}

/* Load the models of the party. */
void partyModelsLoad(void) {
    s32 i;

    fileSetDirectory(5);
    for (i = 0; i < 3; i++) {
        CharSlot *e = &gCharSlots[i];

        e->model = memAlloc(0x8800, 0, 2);
        e->x = gPartyTexturePlaces[i * 2];
        e->y = gPartyTexturePlaces[i * 2 + 1];
        e->clutX = 0;
        e->clutY = i + 0xF0;
    }
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            break;
        }
        *(CharModel *)gCharSlots[i].model = *(CharModel *)gPartyModelFiles[i];
        memFree(gPartyModelFiles[i]);
    }
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            break;
        }
        imageClutLoad(gPartyMotionFiles[i], gCharSlots[i].x, gCharSlots[i].y, gCharSlots[i].clutX, gCharSlots[i].clutY);
        memFree(gPartyMotionFiles[i]);
        partyModelReady(i);
    }
}

/* Free the models of the party. */
void partyModelsFree(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gParty[i] != 0xFF) {
            actorFileToOffsets(gCharSlots[i].model);
        }
        memFree(gCharSlots[i].model);
    }
}

/* The member of the party in place a, or 0. Below 0: the second list, ~a. */
BattleChar *fieldGetPartyMember(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) {
            return 0;
        }
        if (gPartyObjectNumbers[a] == 0xFF) {
            return 0;
        }
        gPartyChars[a].actor = gMapObjects[gPartyObjectNumbers[a]].actor;
        return &gPartyChars[a];
    }
    if (a >= 6) {
        return 0;
    }
    if (gField.partyObject[a] == 0xFF) {
        return 0;
    }
    gField.party[a].actor = gMapObjects[gField.partyObject[a]].actor;
    return &gField.party[a];
}

/* The same for the monsters. */
BattleChar *fieldGetMonster(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) {
            return 0;
        }
        if (gMonsterObjects[a] == 0xFF) {
            return 0;
        }
        gMonsterChars[a].actor = gMapObjects[gMonsterObjects[a]].actor;
        return &gMonsterChars[a];
    }
    if (a >= 6) {
        return 0;
    }
    if (gField.monsterObject[a] == 0xFF) {
        return 0;
    }
    gField.monsters[a].actor = gMapObjects[gField.monsterObject[a]].actor;
    return &gField.monsters[a];
}

/* The same for the others. */
BattleChar *fieldGetOther(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) {
            return 0;
        }
        if (gOtherObjects[a] == 0xFF) {
            return 0;
        }
        gOtherChars[a].actor = gMapObjects[gOtherObjects[a]].actor;
        return &gOtherChars[a];
    }
    if (a >= 6) {
        return 0;
    }
    if (gField.otherObject[a] == 0xFF) {
        return 0;
    }
    gField.others[a].actor = gMapObjects[gField.otherObject[a]].actor;
    return &gField.others[a];
}

#define START ((u8 *)file + *part)
#define PART(T) ((T *)(*part + (s32)file))

/* Set up the area from its files: camera, limits, layers, script, dialogue, sounds and models. */
void areaSetUp(void) {
    u8 unused[0x30]; /* FAKE: unused stack slot */
    s32 *file, *part, *q, *t;
    s32 cnt, base, i, len;
    void *a, *b, *src;
    s32 m;
    void *c;

    setTargetFinder(fieldGetMonster);
    setCasterFinder(fieldGetPartyMember);
    setCharFinder(fieldGetOther);
    initActors();
    gDepthShift = 2;
    gOtShift = 2;
    gGteShift = 3;
    fileSetDirectory(5);
    gAreaTools = c = memAlloc(fileSize(gArea * 3 + 0x84), 0, 1);
    src = gAreaFile1;
    memcpy(c, src, fileSize(gArea * 3 + 0x84));
    memFree(gAreaFile1);
    toolsFileLoaded(gAreaTools, 5, gArea * 3 + 0x84);
    fileOpen(gAreaTools);
    fileUseAll(gAreaTools);
    fileDropAfterDraw(gAreaTools);
    fileMakeAll(gAreaTools);
    file = gAreaFile0;
    base = 9;
    cnt = file[0];
    memSetKind(2);
    fileSetDirectory(5);
    part = file + 1;
    gFieldMap.camera.m[0][0] = ((s16 *)(START))[0];
    gFieldMap.camera.m[0][1] = ((s16 *)(START))[1];
    gFieldMap.camera.m[0][2] = PART(AreaHeader)->camera[2];
    gFieldMap.camera.m[1][0] = PART(AreaHeader)->camera[3];
    gFieldMap.camera.m[1][1] = PART(AreaHeader)->camera[4];
    gFieldMap.camera.m[1][2] = PART(AreaHeader)->camera[5];
    gFieldMap.camera.m[2][0] = PART(AreaHeader)->camera[6];
    gFieldMap.camera.m[2][1] = PART(AreaHeader)->camera[7];
    gFieldMap.camera.m[2][2] = PART(AreaHeader)->camera[8];
    gFieldMap.camera.t[0] = PART(AreaHeader)->cameraX;
    gFieldMap.camera.t[1] = PART(AreaHeader)->cameraY;
    gFieldMap.camera.t[2] = PART(AreaHeader)->cameraZ;
    gFieldMap.distance = PART(AreaHeader)->distance;
    gField.maxX = PART(AreaHeader)->maxX;
    gField.minX = PART(AreaHeader)->minX;
    gField.maxY = PART(AreaHeader)->maxY;
    gField.minY = PART(AreaHeader)->minY;
    gFieldMap.nobjects = PART(AreaHeader)->nobjects;
    gFieldMap.nlayers = PART(AreaHeader)->nlayers;
    i = 0;
    gFieldMap.layerScroll = memAlloc(gFieldMap.nlayers * 12, 0, 2);
    gLayerScroll = (s16 *)gFieldMap.layerScroll;
    gLayerSpeeds = (DVECTOR *)gFieldMap.layerScroll;
    gField.flags[0] = 0;
    gField.flags[1] = 0;
    gField.unused64 = 0;
    gField.unused68 = 0;
    gLayerScroll += gFieldMap.nlayers * 2;
    gLayerSpeeds += gFieldMap.nlayers * 2;
    gField.minY -= 0x18;
    for (i = 0; i < 0x40; i++) {
        gField.colors[i].r = gField.colors[i].g = gField.colors[i].b = 0x80;
    }
    for (i = 0; i < gFieldMap.nlayers; i++) {
        gFieldMap.layerScroll[i] = *(u16 *)((u8 *)file + i * 4 + *part + 0x28);
        if (gFieldMap.layerScroll[i] == 0) {
            gFieldMap.layerScroll[i]++;
        }
    }
    part++;
    vramLoad(0, 0xE0, 0x100, 0x10, START);
    part++;
    gZoneCount = unpackedSize(START) / 24;
    gZones = (Zone *)unpackNew(START, 0);
    part++;
    {
        s32 k;
        u8 *u;

        u = (u8 *)(gAreaScript = (AreaScript *)unpackNew(START, 0));
        k = *(s32 *)(u + 0x80);
        gScriptCode = u += 0x84;
        gScriptCode += k * 64;
    }
    part++;
    {
        s32 n;

        gFieldMap.ntriangles = *(s32 *)(START);
        n = gFieldMap.ntriangles * 14;
        gFieldMap.triangles = memAlloc(n, 0, 2);
        memcpy(gFieldMap.triangles, (void *)(*part + (s32)file + 4), n);
        part++;
    }
    {
        s32 n;

        n = *(u32 *)(START) / 8;
        n *= 8;
        gFieldMap.vertices = memAlloc(n, 0, 2);
        memcpy(gFieldMap.vertices, (void *)(*part + (s32)file + 4), n);
        part++;
    }
    gFieldMap.grounds = memAlloc(0x400, 0, 2);
    __builtin_memcpy(gFieldMap.grounds, START, 0x400);
    part++;
    len = unpackedSize(START);
    a = unpackNew(START, 1);
    part++;
    gAreaTexts = (FieldText *)unpackNew(START, 0);
    part++;
    gAreaHasSounds = 0;
    if (*(s32 *)(START) == 0x31736F79) {
        s32 n;

        n = ((s32 *)(START))[1];
        gAreaHasSounds = 1;
        gAreaSounds = memAlloc(n, 0, 2);
        memcpy(gAreaSounds, (void *)(*part + (s32)file + 8), n);
        part++;
        n = *(s32 *)(*part + (s32)file + 4);
        if ((u32)n > 16) {
            q = (s32 *)((u8 *)file + (*part + 8));
            t = q;
            m = *t;
            for (i = 0; i < m; i++) {
                t++;
                instrumentsLoad((u8 *)q + *t, 1);
            }
        }
        base = 11;
    } else {
        part--;
    }
    gAreaModelCount = 0;
    for (i = 0; i < cnt - base; i++) {
        s32 n;

        part++;
        n = *(s32 *)(START);
        gAreaModels[i].model = memAlloc(n, 0, 2);
        gAreaModels[i].x = *(u16 *)(*part + (s32)file + 4);
        gAreaModels[i].y = *(u16 *)(*part + (s32)file + 6);
        gAreaModels[i].clutX = *(u16 *)(*part + (s32)file + 8);
        gAreaModels[i].clutY = *(u16 *)(*part + (s32)file + 10);
        memcpy(gAreaModels[i].model, (void *)(*part + (s32)file + 12), n);
        actorFileToPointers(gAreaModels[i].model);
        gAreaModelCount++;
    }
    areaBitsSelect(gArea);
    for (i = 0; i < gFieldMap.nlayers; i++) {
        ((DVECTOR *)gLayerScroll)[i].vx = ((DVECTOR *)gLayerScroll)[i].vy = 0;
        gLayerSpeeds[i].vx = gLayerSpeeds[i].vy = 0;
    }
    fieldStateClear();
    for (i = 0; i < 0x200; i++) {
        gScriptVars[i + 0x200] = 0;
    }
    variableSet(0x3C, 0);
    variableSet(0x46, 1);
    if (PadInfoAct(0, -1, 1) == 0) {
        variableSet(0x38, 1);
    } else {
        variableSet(0x38, 0);
    }
    screenFadeInit(0);
    screenFadeInit(1);
    if (gDevMachine) {
        func_80315DE8();
    }
    objectsAlloc();
    windowsInit();
    memFree(gAreaFile0);
    b = memAlloc(len, 1, 2);
    memcpy(b, a, len);
    memFree(a);
    bgMake(b);
    memFree(b);
    cameraSetLens(gFieldMap.distance);
    SetGeomScreen(gFieldMap.distance);
    variableSet(6, gArea);
    if (gDevEndlessElements == 0 && gNoTestTools != 0) {
        variableSet(0x34, 1);
        gAreaVar34 = 1;
    } else {
        variableSet(0x34, 0);
        gAreaVar34 = 0;
    }
    gFieldWaterDepthNow = *gFieldWaterDepth;
    gAreaIsSetUp = 1;
    scriptsStartArea();
    gAreaIsSetUp = 0;
    gUnusedLeaderPlace = (u8 *)gLeaderPlace;
    dbgSetNarrow(1);
    gShowsWorldName = variableGet(0x52);
    if (gFieldStateSaved == 0 && gAreaSongWanted != 0) {
        gSongInPieces = 1;
        songChangeVolume(gAreaSongVolume, 0, 0, gSongVolume);
    }
}

/* Clear one of the six lists of characters used by the effects. */
void fightersClear(s32 k) {
    s32 i;

    for (i = 0; i < 6; i++) {
        switch (k) {
        case 0:
            gField.party[i].actor = 0;
            gField.partyObject[i] = 0xFF;
            gField.party[i].flags &= ~2;
            break;
        case 1:
            gField.monsters[i].actor = 0;
            gField.monsterObject[i] = 0xFF;
            gField.monsters[i].flags &= ~2;
            break;
        case 2:
            gField.others[i].actor = 0;
            gField.otherObject[i] = 0xFF;
            gField.others[i].flags &= ~2;
            break;
        case 3:
            gPartyChars[i].actor = 0;
            gPartyObjectNumbers[i] = 0xFF;
            gPartyChars[i].flags &= ~2;
            break;
        case 4:
            gMonsterChars[i].actor = 0;
            gMonsterObjects[i] = 0xFF;
            gMonsterChars[i].flags &= ~2;
            break;
        case 5:
            gOtherChars[i].actor = 0;
            gOtherObjects[i] = 0xFF;
            gOtherChars[i].flags &= ~2;
            break;
        }
    }
}

/* Clear the field state before a new area is loaded. */
void fieldStateClear(void) {
    s32 i, *v;

    for (i = 0; i < 6; i++) {
        fightersClear(i);
    }
    for (i = 0; i < 4; i++) {
        gField.stepKind[i] = 0xFF;
    }
    for (i = 0; i < 8; i++) {
        gField.watched[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        lightOff(i);
    }
    for (i = 0; i < 3; i++) {
        gField.gather[i].state = 0;
    }
    for (i = 0; i < 0x20; i++) {
        gModelUvMoved[i] = 0;
    }
    whiteListClear();
    ailmentsSpeedPrepare();
    gLoadingBits = 0;
    loadingSet(1);
    gSwitchDelay = 0x18;
    gMenuDelay = 0;
    gFirstFrames = 0;
    gWavesOn = 0;
    gMotionsLoading = 0;
    gMonsterMenuWanted = 0;
    gMenuWanted = 0;
    gSaveAtEndWanted = 0;
    gMenuByPlayerWanted = 0;
    gNameEntryWanted = 0;
    gSmithWanted = 0;
    gTraderWanted = 0;
    gElementShopWanted = 0;
    gNewGamePlusWanted = 0;
    gStartScreenWanted = 0;
    gWindowPictureLoading = 0;
    gField.wave[5] = 0;
    gField.wave[4] = 0;
    gField.wave[3] = 0;
    gField.wave[2] = 0;
    gField.wave[1] = 0;
    gField.wave[0] = 0;
    gField.waveFrames = 0;
    gField.wavesEnd = 0;
    gField.waveStep[5] = 0;
    gField.waveStep[4] = 0;
    gField.waveStep[3] = 0;
    gField.waveStep[2] = 0;
    gField.waveStep[1] = 0;
    gField.waveStep[0] = 0;
    gField.fadedOut = 0;
    gField.bits.w |= 0x4000;
    gSoundsLoading = 0;
    gField.bits.w &= ~0x400;
    gField.bits.w &= ~0x20000;
    gField.bits.w &= ~0x10000;
    gField.bits.w &= ~0x20;
    gField.bits.w &= ~0x200;
    gField.bits.w &= ~0x100;
    gField.bits.w &= ~0x40;
    gField.bits.w &= ~0x10;
    gField.bits.w &= ~0x8;
    gField.bits.w &= ~0x4;
    gField.bits.w &= ~0x2;
    gField.bits.w &= ~0x1;
    gField.bits.w &= ~0x80;
    gField.bits.w &= ~0x2000;
    gField.bits.w &= ~0x1000;
    gField.bits.w &= ~0x800;
    gField.bits.w &= ~0x8000;
    gField.bits.w &= ~0x40000;
    gField.bits.w &= ~0x80000;
    gFieldHidden = 0;
    gBattleStarts = 0;
    gMovieRuns = 0;
    gKeyItemListRuns = 0;
    gKeyItemUsed = 0;
    gDevFlagA6 = 0;
    gMonsterCount = 0;
    gPartyScreenWanted = 0;
    gAreaSongWanted = 0;
    gFieldVoices = 0;
    gAreaSoundCount = 0;
    gBattleSongLoading = 0;
    gPartyScreenOpen = 0;
    gField.speakerTurn = 0;
    gField.trailPoint[1] = 0;
    gField.trailPoint[0] = 0;
    gField.trailEnd[1] = 0;
    gField.trailEnd[0] = 0;
    gField.followDy = 0;
    gField.padAngle = 0;
    gField.scrollY.w = 0;
    gField.scrollX.w = 0;
    gField.leader = 0;
    gField.shakeLeft = 0;
    gField.shakeToY = 0;
    gField.shakeToX = 0;
    gField.shakeY = 0;
    gField.shakeX = 0;
    gField.shakeStepY = 0;
    gField.shakeStepX = 0;
    gField.copyDepth = 0;
    gField.voicesKept = 0;
    gSongInPieces = 0;
    gDiscChangeWanted = 0;
    gAreaRunStops = 0;
    gSongFadesIn = 0;
    gBattlePrepared = 0;
    gUnused4183 = 0;
    gPictureReady = 0;
    gField.fighter = -1;
    gDevScreenWindow[0] = gDevScreenWindow[1] = 0;
    gDevScreenWindow[2] = 0x140;
    gDevScreenWindow[3] = 0xD8;
    gBattleKeepsSong = 0xFF;
    gDevFramedObject = -1;
    gField.frameTime = 2;
    gField.stepVolume = 0x7F;
    gGatherTimeLeft = gNewGamePlusStarting = gGathering = gBattleWanted = gFaceWaits = gDevView = gMonsterMenuRuns = gPictureReady;
    svectorClear(&gField.rot);
    v = &gField.scale.vx;
    v[2] = v[1] = gField.scale.vx = 0x1000;
    gField.buttons = 0xFFFF;
    gField.followed = 0xFF;
    gField.water[0] = gField.water[1] = gField.water[2] = 0xA;
    gMovieWanted = 0;
    gField.carrySpeed = 5;
    svectorClear(&gField.ear);
    gField.near = gField.far = 0x7FFF;
    gField.waterColor.r = i;
    gField.waterColor.g = i;
    gField.waterColor.b = 0xB4;
    facesClear();
    for (i = 0; i < 16; i++) {
        gField.light[i].r = gField.light[i].g = gField.light[i].b = 0x80;
    }
    placeSoundsClear();
    SetPolyFT4(&gDiscMessage[0]);
    gDiscMessage[0].r0 = 0x80;
    gDiscMessage[0].g0 = 0x80;
    gDiscMessage[0].b0 = 0x80;
    gDiscMessage[0].tpage = GetTPage(0, 0, 0x380, 0xC8);
    gDiscMessage[0].clut = GetClut(0x20, 0xFB);
    gDiscMessage[1] = gDiscMessage[0];
    SetTile(&gDiscTiles[0]);
    gDiscTiles[0].r0 = 0x80;
    gDiscTiles[0].g0 = 0x80;
    gDiscTiles[0].b0 = 0x80;
    gDiscTiles[0].y0 = 0;
    gDiscTiles[0].x0 = 0;
    gDiscTiles[0].w = 0x140;
    gDiscTiles[0].h = 0xE0;
    SetSemiTrans(&gDiscTiles[0], 1);
    gDiscTiles[1] = gDiscTiles[0];
    for (i = 0; i < 2; i++) {
        SetDrawMode(&gDiscModes[i], 0, 0, GetTPage(0, 2, 0, 0), 0);
    }
    variableSet(0x3A, variableGet(2));
    variableSet(0x34, 0);
    gWorldNameAllowed = 0;
    variableSet(0x50, 0);
}

/* Show the message of a disc change: k = 0 or 1 is the disc wanted, 2 the message after a wrong disc. */
void discMessageShow(s32 k) {
    POLY_FT4 *q;

    if (k == 2) {
        gDiscMessage[0].x0 = 0x6D;
        gDiscMessage[0].y0 = 0x68;
        gDiscMessage[0].x1 = 0xED;
        gDiscMessage[0].y1 = 0x68;
        gDiscMessage[0].x2 = 0x6D;
        gDiscMessage[0].y2 = 0x78;
        gDiscMessage[0].x3 = 0xED;
        gDiscMessage[0].y3 = 0x78;
        gDiscMessage[0].u0 = 0;
        gDiscMessage[0].v0 = 0xD8;
        gDiscMessage[0].u1 = 0x80;
        gDiscMessage[0].v1 = 0xD8;
        gDiscMessage[0].u2 = 0;
        gDiscMessage[0].v2 = 0xE8;
        gDiscMessage[0].u3 = 0x80;
        gDiscMessage[0].v3 = 0xE8;
    } else {
        gDiscMessage[0].x0 = 0x48;
        gDiscMessage[0].y0 = 0x68;
        gDiscMessage[0].x1 = 0x147;
        gDiscMessage[0].y1 = 0x68;
        gDiscMessage[0].x2 = 0x48;
        gDiscMessage[0].y2 = 0x78;
        gDiscMessage[0].x3 = 0x147;
        gDiscMessage[0].y3 = 0x78;
        gDiscMessage[0].u0 = 0;
        gDiscMessage[0].v0 = 0xC8;
        gDiscMessage[0].u1 = 0xFF;
        gDiscMessage[0].v1 = 0xC8;
        gDiscMessage[0].u2 = 0;
        gDiscMessage[0].v2 = 0xD8;
        gDiscMessage[0].u3 = 0xFF;
        gDiscMessage[0].v3 = 0xD8;
        if (k == 0) {
            vramMove(0x3A3, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        } else {
            vramMove(0x3A7, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        }
    }
    q = &gDiscMessage[1];
    *q = q[-1]; /* FAKE: `gDiscMessage[1] = gDiscMessage[0]` */
}

/* Free everything that belongs to the area. */
void areaFree(void) {
    s32 i;
    u32 m;

    memFree(gFieldMap.triangles);
    memFree(gFieldMap.vertices);
    objectsFree();
    for (i = 0; i < gAreaModelCount; i++) {
        actorFileToOffsets(gAreaModels[i].model);
        memFree(gAreaModels[i].model);
    }
    bgFree();
    fileClose(gAreaTools);
    effectsReset();
    taskMemoryFree();
    drawAndVblankWait();
    packetBuffersFree();
    gVoicesToStop = (gFieldVoicesKept ^ 0xFF00) | (m = (u32)gFieldVoices | 0xFF00FF);
    if (gBattleStarts == 1) {
        soundStop(0, 0xFFFFFE);
    } else {
        soundStop(0, gVoicesToStop);
    }
    gVoicesToStop ^= 0xFFFFFF;
    if (gArea == 8) {
        soundStop(0, 0xFFFFFF);
    }
    if (gAreaHasSounds != 0) {
        memFree(gAreaSounds);
    }
    memFree(gFieldMap.layerScroll);
    memFree(gZones);
    memFree(gAreaScript);
    memFree(gAreaTexts);
    memFree(gAreaTools);
    memFree(gFieldMap.grounds);
    windowsCloseAll();
}

/* Forget all buttons. */
void fieldButtonsClear(void) {
    gHeld = 0;
    gHeld2 = 0;
    gJustPressed = 0;
    gJustPressed2 = 0;
    gPressed = 0;
    gPressed2 = 0;
    gButtonsSince = 0;
    gButtonsOffFrames = 0x18;
}

/* Get ready for a new area. */
void areaPrepare(void) {
    gAreaChangeWanted = 0;
    gPartyModelLoading = 0;
    gBufferIndex = 0;
    fieldButtonsClear();
    areaSetUp();
    fieldStateRestore();
}

/* Read the controllers. The confirm and cancel buttons also count as the ones used in the menus. */
void fieldButtonsRead(void) {
    if (gButtonsOffFrames != 0) {
        gHeld = 0;
        gHeld2 = 0;
        gJustPressed = 0;
        gJustPressed2 = 0;
        gPressed = 0;
        gPressed2 = 0;
        gButtonsSince = 0;
        CONTROLLERS.first.stickX = 0x80;
        CONTROLLERS.first.stickY = 0x80;
        gButtonsOffFrames--;
        return;
    }
    gHeld = CONTROLLERS.first.held & gFieldButtons;
    gHeld2 = CONTROLLERS.second.held & gFieldButtons;
    gJustPressed = CONTROLLERS.first.pressed & gFieldButtons;
    gJustPressed2 = CONTROLLERS.second.pressed & gFieldButtons;
    gPressed = CONTROLLERS.first.repeat & gFieldButtons;
    gPressed2 = CONTROLLERS.second.repeat & gFieldButtons;
    if (gHeld & 0x200) {
        gHeld |= 0x20;
    }
    if (gJustPressed & 0x200) {
        gJustPressed |= 0x20;
    }
    if (gPressed & 0x200) {
        gPressed |= 0x20;
    }
    if (gHeld & 0x400) {
        gHeld |= 0x40;
    }
    if (gJustPressed & 0x400) {
        gJustPressed |= 0x40;
    }
    if (gPressed & 0x400) {
        gPressed |= 0x40;
    }
    gButtonsSince |= gHeld;
}

/* Unit matrix without movement. */
void matrixUnit(MATRIX *m) {
    SVECTOR v;

    svectorClear(&v);
    RotMatrix_gte(&v, m);
    m->t[2] = 0;
    m->t[1] = 0;
    m->t[0] = 0;
}

/* Copy a matrix. */
void matrixCopy(MATRIX *to, MATRIX *from) {
    matrixCopyTurn(to, from);
    matrixCopyMove(to, from);
}

/* Only its movement. */
void matrixCopyMove(MATRIX *to, MATRIX *from) {
    to->t[0] = from->t[0];
    to->t[1] = from->t[1];
    to->t[2] = from->t[2];
}

/* Only its rotation. */
void matrixCopyTurn(MATRIX *to, MATRIX *from) {
    u16 *d = (u16 *)to->m;
    u16 *s = (u16 *)from->m;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
}

/* Remember when the frame began. */
void frameTimeStart(void) {
    gFrameLines = VSync(1);
}

/* Switch to the other screen buffer. */
void screenBufferSwap(void) {
    gBufferIndex = 1 - gBufferIndex;
    gDrawBuffer = &gDrawBuffers[gBufferIndex];
}

/* Three numbers 16.16 without their fractions. */
void fixedToShorts(s16 *to, s32 *from) {
    to[0] = from[0] >> 16;
    to[1] = from[1] >> 16;
    to[2] = from[2] >> 16;
}

/* Start a frame: controllers, screen buffer and empty drawing lists. */
void fieldFrameBegin(void) {
    SetSpadStack(0x1F8003FC);
    SetGeomScreen(gCameraLens);
    if (gMonsterMenuRuns == 0) {
        fieldButtonsRead();
    }
    screenBufferSwap();
    ClearOTagR(gDrawBuffer->ot, 0x1000);
    ClearOTagR(gDrawBuffer->ot2, 8);
    gOt = gDrawBuffer->ot;
    gOtFront = gDrawBuffer->ot;
    dbgSetOt(&gDrawBuffer->ot[2]);
    gOtFront = gDrawBuffer->ot2;
    dbgSetOt(&gDrawBuffer->ot2[2]);
    dbgSetOt(gDrawBuffer->ot2);
    packetBufferUse(gBufferIndex);
    cameraUse(&gFieldCamera);
    ResetSpadStack();
    __asm__("nop"); /* one more instruction in the original here */
}

/* One step of screen fade i. */
void screenFadeStep(s32 i) {
    if (gField.fades[i].on == 0) {
        return;
    }
    if (gField.fades[i].left <= 0) {
        Fade *p = &gField.fades[i];

        gField.fades[i].left = 0;
        if (p == 0) {
            return;
        }
        if (gField.fades[i].color[0].h.hi == 0 && gField.fades[i].color[1].h.hi == 0 && gField.fades[i].color[2].h.hi == 0) {
            gField.fades[i].on = 0;
        }
        return;
    }
    gField.fades[i].color[0].w += gField.fades[i].step[0];
    if ((gField.fades[i].color[0].w >> 16) >= 0x100) {
        gField.fades[i].color[0].w = 0xFF0000;
    }
    if (gField.fades[i].color[0].w < 0) {
        gField.fades[i].color[0].w = 0;
    }
    gField.fades[i].color[1].w += gField.fades[i].step[1];
    if ((gField.fades[i].color[1].w >> 16) >= 0x100) {
        gField.fades[i].color[1].w = 0xFF0000;
    }
    if (gField.fades[i].color[1].w < 0) {
        gField.fades[i].color[1].w = 0;
    }
    gField.fades[i].color[2].w += gField.fades[i].step[2];
    if ((gField.fades[i].color[2].w >> 16) >= 0x100) {
        gField.fades[i].color[2].w = 0xFF0000;
    }
    if (gField.fades[i].color[2].w < 0) {
        gField.fades[i].color[2].w = 0;
    }
    gField.fades[i].left--;
}

/* May the menu be opened now? 0 if yes, -1 if not. */
s32 menuAllowed(void) {
    if (gSwitchDelay != 0) {
        return -1;
    }
    if (gMenuDelay != 0) {
        return -1;
    }
    if (gButtonsOffFrames != 0) {
        return -1;
    }
    if (gKeyItemWindowIsOpen != 0) {
        return -1;
    }
    if (windowIsOpen() != 0) {
        return -1;
    }
    if (playerIsBusy() == 0) {
        return 0;
    }
    return -1;
}

/* One field frame: scroll and menu checks, game logic (once per elapsed step), scene building, then wait for the vertical blank and show the frame. */
s32 fieldFrame(void) {
    s32 x, y, z, i, j;
    u8 *p;
    u32 t, hh, mm, ss, fl;

    fileSetDirectory(10);
    gFieldInScene = variableGet(0x36);
    x = gMapObjects[gFieldLeader].x.h.hi;
    gLeaderPlace[0] = x;
    y = gMapObjects[gFieldLeader].y.h.hi;
    gLeaderPlace[1] = y;
    z = gMapObjects[gFieldLeader].z.h.hi;
    gLeaderPlace[2] = z;
    fieldFrameBegin();
    if ((gJustPressed2 & 2) && gNoTestSettings == 0) {
        gDevView ^= 1;
    }
    if (gDevView != 0) {
        if (CONTROLLERS.second.repeat & PAD_DOWN) {
            gDevScrollY -= 4;
        }
        if (CONTROLLERS.second.repeat & PAD_UP) {
            gDevScrollY += 4;
        }
        if (CONTROLLERS.second.repeat & PAD_LEFT) {
            gDevScrollX += 4;
        }
        if (CONTROLLERS.second.repeat & PAD_RIGHT) {
            gDevScrollX -= 4;
        }
        gLayerScroll[0] = gDevScrollX;
        gLayerScroll[1] = gDevScrollY;
        if (gLayerScroll[0] > gField.maxX) {
            gLayerScroll[0] = gField.maxX;
        }
        if (gLayerScroll[0] < gField.minX) {
            gLayerScroll[0] = gField.minX;
        }
        if (gLayerScroll[1] > gField.maxY) {
            gLayerScroll[1] = gField.maxY;
        }
        if (gLayerScroll[1] < gField.minY) {
            gLayerScroll[1] = gField.minY;
        }
    }
    if (gFieldInScene == 0 && gSwitchDelay == 0 && !((gFieldBits >> 13) & 1) && gKeyItemWindowIsOpen != 0 && playerIsBusy() == 0 && busyAny() == 0 && windowIsOpen() == 0) {
        controllersRead();
        fieldResetCheck();
        keyItemListRun(&gDrawBuffer->ot2[4], gBufferIndex);
        gDrawBuffers[gBufferIndex & 1].draw.ofs[0] = (gBufferIndex & 1) * 0x140;
        gDrawBuffers[gBufferIndex & 1].draw.ofs[1] = 0;
        PutDrawEnv(&gDrawBuffer->draw);
        PutDispEnv(&gDrawBuffer->disp);
        DrawOTag(&gDrawBuffer->ot2[7]);
        return 1;
    }
    if (gKeyItemUsed != 0) {
        if (variableGet(0x2A) == 0x401 || variableGet(0x2A) == 0x43D) {
            if (variableGet(0x46) == 1 && variableGet(0x3C) == 1) {
                if (variableGet(0x2A) == 0x401) {
                    gStandInWanted = 0;
                } else {
                    gStandInWanted = 1;
                }
                gPartyScreenWanted = 1;
            }
            gKeyItemUsed = 0;
        }
        if (variableGet(0x2A) == 0x43F) {
            if (variableGet(0x46) == 1 && variableGet(0x3C) == 1) {
                gShopNumber = variableGet(0x4A);
                menuProgramLoad(0xBD);
                gSmithWanted = 1;
            }
            gKeyItemUsed = 0;
        }
    }
    if (gDevMachine != 0) {
        func_80317888("INIT    ");
    }
    if (gFieldInScene == 0) {
        leaderChange();
    }
    gFramesLost = 0;
    if (gTimeShifterAllowed != 0) {
        if (gFieldInScene == 0 && gArea != 8 && gArea != 9 && busyAreaChange() == 0 && gMovieWanted == 0 && gScreenLeaveStep == -1) {
            if (gHeld & 2) {
                speedMarkDraw(0xEC, 0xB4, &gDrawBuffer->ot2[7], gBufferIndex, 0);
                gLastFrameTime = VSync(-1) - 8;
                soundSetSpeed(2);
            } else if (gHeld & 1) {
                speedMarkDraw(0x10, 0xB4, &gDrawBuffer->ot2[7], gBufferIndex, 1);
                gLastFrameTime = VSync(-1) - 1;
                soundSetSpeed(-1);
            } else {
                soundSetSpeed(0);
            }
        } else {
            soundSetSpeed(0);
        }
    }
    if (!((gFieldBits >> 1) & 1) && gScreenLeaveStep == -1 && busyAreaChange() == 0) {
        ailmentsDraw(&gDrawBuffer->ot2[7], gBufferIndex);
    }
    frameUpdate();
    if (gDevMachine != 0) {
        func_80317888("YMIDLE  ");
    }
    SetSpadStack(0x1F8003FC);
    if (PadInfoAct(0, -1, 1) == 0) {
        variableSet(0x38, 0);
    } else {
        variableSet(0x38, 1);
    }
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gFieldMap.objects[i].state.w &= ~0x10000;
    }
    for (i = 0; i < gFrames; i++) {
        scriptsRunAll();
        objectsMove();
        leaderTouch(gField.leader);
        keyItemListCheck();
        screenFadeStep(0);
        screenFadeStep(1);
        variableSet(0x12, gFieldMap.objects[gField.leader].x.h.hi);
        variableSet(0x16, gFieldMap.objects[gField.leader].y.h.hi);
        variableSet(0x14, gFieldMap.objects[gField.leader].z.h.hi);
        variableSet(0xA, gFieldMap.objects[gField.leader].angle & 0xFFF);
        variableSet(0xC, gParty[0]);
        variableSet(0xE, gParty[1]);
        variableSet(0x10, gParty[2]);
        scrollStep(0);
        if (!((gField.bits.w >> 1) & 1)) {
            gAilmentFrames++;
            if (gAilmentFrames > gAilmentRandom + 0x100) {
                gAilmentFrames = 0;
                gAilmentRandom = rand() & 0x1FF;
                for (j = 0; j < 3; j++) {
                    if (gParty[j] != 0xFF) {
                        if ((gSave.chars[gParty[j]].itemStatus | gSave.chars[gParty[j]].status) & 0x20) {
                            variableSet(0x40, 1);
                        }
                    }
                }
            }
            gBurnFrames++;
            if (gBurnFrames > 0xF0) {
                gBurnFrames = 0;
                for (j = 0; j < 3; j++) {
                    if (gParty[j] != 0xFF) {
                        if ((gSave.chars[gParty[j]].itemStatus | gSave.chars[gParty[j]].status) & 1) {
                            gSave.chars[gParty[j]].hp -= 4;
                            if (gSave.chars[gParty[j]].hp <= 0) {
                                gSave.chars[gParty[j]].hp = 1;
                            }
                        }
                    }
                }
            }
            if (gPoisonSteps > 0x80) {
                gPoisonSteps -= 0x80;
                gPoisonPulse = 8;
                for (j = 0; j < 3; j++) {
                    if (gParty[j] != 0xFF) {
                        if ((gSave.chars[gParty[j]].itemStatus | gSave.chars[gParty[j]].status) & 8) {
                            gSave.chars[gParty[j]].hp -= 4;
                        } else {
                            gSave.chars[gParty[j]].hp -= 2;
                        }
                        if (gSave.chars[gParty[j]].hp <= 0) {
                            gSave.chars[gParty[j]].hp = 1;
                        }
                    }
                }
            }
        }
    }
    i = 3;
    p = gAilmentsShown + i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    for (j = 0; j < 3; j++) {
        if (gParty[j] != 0xFF) {
            fl = gSave.chars[gParty[j]].itemStatus | gSave.chars[gParty[j]].status;
            if (fl & 1) {
                gAilmentsShown[3] = 1;
            }
            if (fl & 0x10) {
                gAilmentsShown[2] = 1;
            }
            if (fl & 8) {
                gAilmentsShown[1] = 1;
            }
            if (fl & 0x20) {
                gAilmentsShown[0] = 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (gField.watched[i] != -1) {
            variableSet(i * 6 + 0x300, gFieldMap.objects[gField.watched[i]].x.h.hi);
            variableSet(i * 6 + 0x302, gFieldMap.objects[gField.watched[i]].z.h.hi);
            variableSet(i * 6 + 0x304, gFieldMap.objects[gField.watched[i]].angle);
        }
    }
    variableSet(0x330, gLayerScroll[0]);
    variableSet(0x332, gLayerScroll[1]);
    gWorldNameAllowed = variableGet(0x50);
    variableSet(0x52, gShowsWorldName);
    t = gPlayTime;
    hh = t / 216000;
    t -= hh * 216000;
    mm = t / 3600;
    t -= mm * 3600;
    ss = t / 60;
    variableSet(0x2C, hh);
    variableSet(0x2E, mm);
    variableSet(0x30, ss);
    if (gDevMachine != 0) {
        func_80317888("EVENT   ");
    }
    if (gFilmShows24Bit != 0 && gMovieRuns != 0) {
        ResetSpadStack();
    } else {
        objectsTurn();
        if (gDevMachine != 0) {
            func_80317888("OBJANIM ");
        }
        if (gFieldHidden == 0) {
            bgDraw(gDrawBuffer->ot);
            wavesDraw(gDrawBuffer->ot);
            if (gDevMachine != 0) {
                func_80317888("MAP     ");
            }
        }
        objectsFrame(&gDrawBuffer->ot[2]);
        shadowsDraw(&gDrawBuffer->ot[4]);
        if (gDevMachine != 0) {
            func_80317888("OBJECT  ");
        }
        areaChangeFrame();
        screenFadesDraw();
        ResetSpadStack();
        windowsNumber();
        windowsRun(&gDrawBuffer->ot2[4], gBufferIndex);
        if (gDevMachine != 0) {
            func_80317888("MESSAGE ");
        }
        drawOffsetSet();
        if (gPoisonPulse > 0) {
            gPoisonPulse -= gFrames;
            if (gFieldFadeOn == 0) {
                gScreenCopies[1].rot.vz = ((rsin(gPoisonPulse << 5) << 5) >> 12) + 0x1000;
                gScreenCopies[1].rot.vy = gScreenCopies[1].rot.vz = gScreenCopies[1].rot.vx = 0x1000;
                gScreenCopies[1].scale.vz = 0x1000;
                gScreenCopies[1].scale.vy = gScreenCopies[1].scale.vx = ((rsin(gPoisonPulse << 7) << 4) >> 12) + 0x1010;
                gScreenCopies[1].x = (u32)rsin(gPoisonPulse << 6) >> 10;
                gScreenCopies[1].y = (u32)rcos(gPoisonPulse * 57) >> 10;
                gScreenCopies[1].stp = 1;
                screenCopy2Draw(gDrawBuffer->ot, 1);
            }
        }
        if (((gField.bits.w >> 10) & 1) && gMenuDelay == 0) {
            SVECTOR *d = &gScreenCopies2[1].rot;
            SVECTOR *s = &gField.rot;
            VECTOR *d2 = &gScreenCopies2[1].scale;
            Vec3 *s2 = &gField.scale;

            gScreenCopies2[1].stp = 1;
            d->vx = s->vx;
            d->vy = s->vy;
            d->vz = s->vz;
            d2->vx = s2->vx;
            d2->vy = s2->vy;
            d2->vz = s2->vz;
            screenCopyDraw(&gDrawBuffer->ot[gField.copyDepth], 1);
        }
        placeSoundsStep();
        if (gDevMachine != 0) {
            SetSpadStack(0x1F8003FC);
            func_803198FC(gDrawBuffer->ot, gDrawBuffer->ot2, gBufferIndex);
            ResetSpadStack();
        }
    }
    gDrawStartLine = VSync(1);
    gCpuLines = gDrawStartLine;
    DrawSync(0);
    gGpuLines = gFrameLines;
    songChangeStep(0);
    while (VSync(-1) < gFrameStart + gField.frameTime + ~-gFramesLost) { /* FAKE: `~-n` is `n - 1`, written so that the sum keeps its order */
    }
    if (gMonsterMenuRuns != 0) {
        gPictureReady = 1;
        VSync(0);
    } else {
        VSync(0);
        gDrawBuffers[gBufferIndex].draw.ofs[0] = gLayerScroll[0] + (gBufferIndex & 1) * 0x140;
        gDrawBuffers[gBufferIndex].draw.ofs[1] = gLayerScroll[1];
        movieBehindField(3);
        PutDrawEnv(&gDrawBuffer->draw);
        PutDispEnv(&gDrawBuffer->disp);
    }
    gFrameStart = VSync(-1);
    gDrawStartLine = VSync(1);
    SetSpadStack(0x1F8003FC);
    SetDispMask(1);
    if (!((gFieldBits >> 5) & 1)) {
        ClearImage(&gDrawBuffer->draw.clip, 0, 0, 0);
    }
    ResetSpadStack();
    movieBehindField(0);
    SetSpadStack(0x1F8003FC);
    if (gFilmShows24Bit == 0 || gMovieRuns == 0) {
        DrawOTag(&gDrawBuffer->ot[0xFFF]);
        DrawOTag(&gDrawBuffer->ot2[7]);
    }
    gUnusedPadAngle = gFieldPadAngle;
    if (gFirstFrames != 0) {
        gFirstFrames--;
    }
    ResetSpadStack();
    return 0;
}
__asm__(".section .rodata\n\t.word 0\n\t.text"); /* zero word between the strings and the next jump table */

/* 0: the files are loaded and the effect before a battle ("ecnt") is over; -1: not yet. */
s32 enctEffectDone(void) {
    if (filesLoading() != 0) {
        return -1;
    }
    if (timelineIsRunning(0x74636E65) == 0) {
        return 0;
    }
    return -1;
}

/* Start loading menu program a and the two files all menus share. */
void menuProgramLoad(s32 a) {
    cameraFreePaths();
    fileSetDirectory(9);
    gMenuProgram = memAllocAt(fileSize(a), gMenuProgramPlace);
    gMenuFileLoads[0].file = a;
    gMenuFileLoads[0].dst = gMenuProgram;
    gMenuFileLoads[1].file = 4;
    gMenuTextFile = memAlloc(fileSize(4), 1, 2);
    gMenuFileLoads[1].dst = gMenuTextFile;
    gMenuFileLoads[2].file = 5;
    gMenuPictureFile = memAlloc(fileSize(5), 1, 2);
    gMenuFileLoads[2].dst = gMenuPictureFile;
    gMenuFileLoads[3].file = 0;
    gMenuFileLoads[3].dst = 0;
    fileListLoad((FileLoad *)&gMenuFileLoads[0].file, 0);
}

/* Stop particles, camera scripts and flashes. */
void fieldEffectsStop(void) {
    Resource *p = 0;

    while ((p = resourceFindNext(p, 10, 0)) != 0) {
        genSetOff(resourceData(p), 1);
        genKill(p);
    }
    cameraScriptEndByName(0);
    timelineEnd(0);
    gFlashBackColor[0] = 0;
    gFlashBackColor[1] = 0;
    gFlashBackColor[2] = 0;
    gFlashFrontColor[0] = 0;
    gFlashFrontColor[1] = 0;
    gFlashFrontColor[2] = 0;
    taskEndAllOf(flashTask);
}

/* May the game be paused now? */
void pauseAllow(void) {
    s32 f = (gFieldBits >> 14) & 1;

    if (f == 1 && gLoadingBits == 0 && busyAny() == 0 && gArea != 9 && gArea != 8 && gFieldInScene == 0) {
        gPauseAllowed = f;
    } else {
        gPauseAllowed = 0;
    }
}

/* Load the models of party members again whose looks changed. */
void partyModelsReload(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 c = gParty[i];

        if (c == 0xFF) {
            return;
        }
        if (gPortraitsBefore[i] != gSave.chars[c].portrait) {
            partyModelLoad(i, i);
            filesWait(0);
            partyActorsFree(i);
            *(CharModel *)gCharSlots[i].model = *(CharModel *)gPartyModelFiles[i];
            memFree(gPartyModelFiles[i]);
            imageClutLoad(gPartyMotionFiles[i], gCharSlots[i].x, gCharSlots[i].y, gCharSlots[i].clutX, gCharSlots[i].clutY);
            memFree(gPartyMotionFiles[i]);
            partyModelReady(i);
            objectSetPartyModel(&gFieldMap.objects[gPartyObjects[i]], i);
        }
    }
}

/* Load small program n to 0x801EE000. */
void smallProgramLoad(s32 n) {
    void *p;

    loadingSet(3);
    fileSetDirectory(5);
    n += 0x719;
    p = memAllocAt(fileSize(n), (void *)0x801EE000);
    gSmallProgram = p;
    fileLoad(n, p, 0);
    filesWait(0);
    instructionCacheClear();
}

/* Free that small program. */
void smallProgramFree(void) {
    drawAndVblankWait();
    memFree(gSmallProgram);
    instructionCacheClear();
}

/* Take over what a New Game+ keeps: program playinit. */
void newGamePlusInit(void) {
    smallProgramLoad(3);
    newGamePlusStart();
    smallProgramFree();
}

/* Open the main menu, or the menu, shop or other screen that the script asked for. */
s32 fieldMenuOpen(void) {
    s32 mode, i;
    void *a, *b;
    s32 old;
    void *src, *dst;
    s32 k;
    RECT unused; /* FAKE: only its place on the stack */

    if (gMenuDelay > 0) {
        gMenuDelay -= gFrames;
    } else {
        gMenuDelay = 0;
        loadingClear(3);
    }
    if (gScreenLeaveStep == -1) {
        mode = 0;
        if (busyAny() == 0 && menuAllowed() == 0 && (gJustPressed & 0x10) && !((gFieldBits >> 12) & 1) && memLargest() > 0x50FFF) {
            menuProgramLoad(3);
            gMenuByPlayerWanted = 1;
        }
        if (gMonsterMenuWanted != 0 || gPartyScreenWanted != 0) {
            if (gMonsterMenuWanted != 0) {
                k = 1;
            } else {
                k = (gStandInWanted != 0) * 4;
            }
            soundSetSpeed(0);
            smallProgramLoad(k);
            if (gMonsterMenuWanted != 0) {
                gMonsterMenuWanted = 0;
                monsterMenuRun();
            } else {
                gPartyScreenWanted = 0;
                if (gStandInWanted == 0) {
                    partyMenuRun();
                } else {
                    standInMenuRun();
                }
                gStandInWanted = 0;
            }
            smallProgramFree();
            facesClear();
            if (gMonsterMenuWanted == 0) {
                scriptRunAtOnce(3);
            }
            loadingClear(3);
            return -1;
        }
        if (gMenuByPlayerWanted == 1 || gNewGamePlusWanted == 1 || gStartScreenWanted == 1 || gNameEntryWanted == 1 || gElementShopWanted == 1 || gTraderWanted == 1 || gMenuWanted == 1 || gSaveAtEndWanted == 1 || gSmithWanted == 1) {
            if (gStartScreenWanted == 1) {
                fieldEffectsStop();
            }
            loadingSet(3);
            drawAndVblankWait();
            ResetGraph(1);
            packetBuffersFree();
            soundSetSpeed(0);
            fadeCopyBegin();
            while (fadeCopyStep() == -1) {
            }
            while (gBufferIndex == 0) {
                fadeCopyStep();
            }
            DrawSyncCallback(0);
            drawAndVblankWait();
            SetDispMask(0);
            filesWait(0);
            fadeCopyFree();
            fieldSoundsHush();
            for (i = 0; i < 3; i++) {
                gSave.party[i] = gParty[i];
            }
            a = memAlloc(0x38000, 0, 2);
            b = memAlloc(0x1000, 0, 2);
            if (gStartScreenWanted != 0 || gNewGamePlusWanted != 0) {
                drawAndVblankWait();
                vramStore(0x280, 0, 0x180, 0x100, a);
            } else {
                vramStore(0, 0x100, 0x1C0, 0x100, a);
            }
            vramStore(0x1C0, 0x100, 0x40, 0x100, gVramKept);
            vramStore(0x200, 0xE0, 0x40, 0x20, b);
            vramMove(0, 0xE0, 0x200, 0x20, 0, 0x1E0);
            gStartMode = 0;
            old = gWindowFrame;
            fileSetDirectory(9);
            gMenuPicture = dst = memAlloc(fileSize(5), 0, 2);
            src = gMenuPictureFile;
            memcpy(dst, src, fileSize(5));
            memFree(gMenuPictureFile);
            if (gStartScreenWanted != 0 || gNewGamePlusWanted != 0) {
                vramClear(0x200, 0, 0x80, 0x1E0);
                if (gNewGamePlusWanted != 0) {
                    mode = 0x30;
                } else {
                    mode = 3;
                }
            }
            if (gNameEntryWanted != 0) {
                mode = 0x10;
            }
            if (gMenuByPlayerWanted != 0 || gMenuWanted != 0) {
                mode = variableGet(0x3C) != 1;
            }
            if (gElementShopWanted != 0) {
                mode = 0x20;
            }
            if (gTraderWanted != 0) {
                mode = 0x21;
            }
            if (gSmithWanted != 0) {
                mode = 0x22;
            }
            if (gSaveAtEndWanted != 0) {
                mode = 4;
            }
            for (i = 0; i < 3; i++) {
                gPortraitsBefore[i] = gSave.chars[gParty[i]].portrait;
            }
            drawAndVblankWait();
            vramClear(0, 0, 0x200, 0x1E0);
            variableSet(0x4C, menuProgramRun(mode, gMenuTextFile, gMenuPicture));
            drawAndVblankWait();
            ResetGraph(1);
            SetDispMask(0);
            DrawSyncCallback(frameTimeStart);
            fieldSoundsFadeIn();
            memFree(gMenuProgram);
            screenBuffersInit();
            vramClear(0, 0, 0x200, 0x1E0);
            vramClear(0x200, 0, 0x40, 0xE0);
            drawAndVblankWait();
            SetGeomOffset(0xA0, 0x78);
            SetGeomScreen(gFieldMap.distance);
            cameraSetLens(gFieldMap.distance);
            vramMove(0, 0x1E0, 0x200, 0x20, 0, 0xE0);
            vramLoad(0x200, 0xE0, 0x40, 0x20, b);
            vramLoad(0x1C0, 0x100, 0x40, 0x100, gVramKept);
            if (gStartScreenWanted != 0 || gNewGamePlusWanted != 0) {
                vramLoad(0x280, 0, 0x180, 0x100, a);
            } else {
                vramLoad(0, 0x100, 0x1C0, 0x100, a);
            }
            memFree(a);
            memFree(b);
            if (old != gWindowFrame) {
                windowWhiteClutMake();
            }
            packetBuffersMake(0x1C000, 0);
            facesClear();
            gFieldFadedOut = 1;
            fieldButtonsRead();
            fieldButtonsClear();
            gButtonsOffFrames = 4;
            gMenuDelay = 0x18;
            vramClear(0, 0, 0x280, 0xE0);
            if (gStartMode == 2 || gStartMode == 4) {
                songForget();
                if (gSongHandle != 0) {
                    songStop(gSongHandle);
                    gSongHandle = 0;
                }
                soundStop(0, 0xFFFFFF);
                drawAndVblankWait();
                vramClear(0, 0x100, 0x380, 0x100);
                *(StoryFlags *)gScriptVars = *(StoryFlags *)gSave.story;
                gMenuByPlayerWanted = 0;
                gSaveAtEndWanted = 0;
                gMenuWanted = 0;
                return 0;
            }
            switch (mode) {
            case 3:
            case 0x30:
                if (gNewGamePlusStarting != 0) {
                    evGameReset();
                    saveDataInitNewGame();
                    gSave.recruited[0] = 0;
                    newGamePlusInit();
                    gSave.recruited[0] = 1;
                }
                songForget();
                if (gSongHandle != 0) {
                    songStop(gSongHandle);
                    gSongHandle = 0;
                }
                soundStop(0, 0xFFFFFF);
                drawAndVblankWait();
                vramClear(0, 0x100, 0x380, 0x100);
                variableSet(0x42, 0);
                gSave.story[0x21] = 0;
                gStartScreenWanted = 0;
                gNewGamePlusWanted = 0;
                fadeInFromBlack(0x10);
                break;
            case 0x10:
                gNameEntryWanted = 0;
                fadeInFromBlack(0x10);
                break;
            case 0:
            case 1:
            case 4:
                partyModelsReload();
                gMenuByPlayerWanted = 0;
                gMenuWanted = 0;
                gSaveAtEndWanted = 0;
                variableSet(0x44, gWindowFrame);
                fadeInFromBlack(0x10);
                break;
            case 0x20:
                gElementShopWanted = 0;
                fadeInFromBlack(0x10);
                break;
            case 0x21:
                gTraderWanted = 0;
                fadeInFromBlack(0x10);
                break;
            case 0x22:
                gSmithWanted = 0;
                fadeInFromBlack(0x10);
                break;
            }
        }
    }
    return -1;
}

const s32 jtbl_800A344C_pad = 0;

/* Draw one frame of the disc change screen: a darkened copy of the picture and the message. */
void discScreenDraw(s32 brightness, s32 noMessage) {
    screenBufferSwap();
    ClearOTagR(gDiscOt[gBufferIndex], 2);
    gDiscTiles[0].r0 = brightness;
    gDiscTiles[0].g0 = brightness;
    gDiscTiles[0].b0 = brightness;
    (gDiscTiles + 1)->r0 = brightness; /* FAKE: written like this the address gets a register */
    (gDiscTiles + 1)->g0 = brightness;
    (gDiscTiles + 1)->b0 = brightness;
    if (!noMessage) {
        addPrim(gDiscOt[gBufferIndex], &gDiscMessage[gBufferIndex]);
    }
    addPrim(gDiscOt[gBufferIndex], &gDiscTiles[gBufferIndex]);
    addPrim(gDiscOt[gBufferIndex], &gDiscModes[gBufferIndex]);
    drawAndVblankWait();
    PutDrawEnv(&gDrawBuffer->draw);
    PutDispEnv(&gDrawBuffer->disp);
    vramLoad(gBufferIndex * 0x140, 0, 0x140, 0xE0, gDiscPicture);
    DrawOTag(&gDiscOt[gBufferIndex][1]);
}

/* Ask for the other disc if the script needs it and wait until the right one is in the drive. */
void discChange(void) {
    s32 k = variableGet(0x42);
    s32 old, i;

    if (k + 1 == gDiscNumber) {
        gDiscChangeWanted = 0;
        return;
    }
    old = gBufferIndex;
    drawAndVblankWait();
    screenBuffersInit();
    SetDispMask(1);
    gDiscPicture = memAlloc(0x28000, 0, 2);
    vramStore(gBufferIndex * 0x140, 0, 0x140, 0xE0, gDiscPicture);
    discMessageShow(k);
    for (i = 0; i < 0x20; i++) {
        discScreenDraw(i * 4, 0);
    }
    while (1) {
        if (discCheck(k + 1) == 0) {
            for (i = 0; i < 0x1F; i++) {
                discScreenDraw((0x1F - i) * 4, 1);
            }
            drawAndVblankWait();
            memFree(gDiscPicture);
            if (old != gBufferIndex) {
                screenBufferSwap();
            }
            gFrames = -1;
            return;
        }
        discMessageShow(2);
        for (i = 0; i < 0x7E; i++) {
            discScreenDraw(0x80, 0);
        }
        discMessageShow(k);
        for (i = 0; i < 4; i++) {
            discScreenDraw(0x80, 0);
        }
    }
}

/* Main loop of an area; ends when the area is left. */
s32 areaRun(void) {
    gFirstFrames = 2;
    if (gDevMachine != 0) {
        func_803197C0();
    }
    areaShow();
    objectsPrepare();
    scrollStep(1);
    scrollStep(1);
    gFrames = -1;
    gFrameStart = VSync(-1);
    gDrawStartLine = VSync(1);
    while (1) {
        if (gNoTestTools != 0 && (gSaveKeyItems2 & 0x20000000) == 0 && gDevEndlessElements == 0) {
            gTimeShifterAllowed = 0;
        } else {
            gTimeShifterAllowed = 1;
        }
        pauseAllow();
        if (fieldFrame() == 1) {
            continue;
        }
        *(StoryFlagsPart *)gSave.story = *(StoryFlagsPart *)gScriptVars;
        if (fieldMenuOpen() == 0) {
            discChange();
            break;
        }
        discChange();
        if (gBufferIndex != 1) {
            continue;
        }
        if (gScreenLeaveStep != -1) {
            continue;
        }
        if (areaLeave() == 0) {
            variableSet(2, gEntrance);
            break;
        }
        if (gMovieWanted == 1 && filesWait(1) == 0) {
            soundSetSpeed(0);
            loadingSet(5);
            filesWait(0);
            movieRun();
            gFrames = -1;
            gMovieWanted = 0;
            facesClear();
            if (gAreaRunStops != 0) {
                break;
            }
            loadingClear(5);
        }
        if (gBattleStarts != 1) {
            continue;
        }
        loadingSet(5);
        if (filesLoading() != 0) {
            continue;
        }
        if (gBattleSongLoading == 1) {
            if (gSongHandle != 0) {
                songStop(gSongHandle);
            }
            gSongData = *gBattleSong;
            instrumentsLoad((void *)gBattleSongSounds, 1);
            gSongChangeStep = -1;
            gSongSoundsNumber = 2;
            gSongWanted = 2;
            gSongNumber = 2;
            gSongHandle = (s32)songPlay(&gSongData);
            songVolume(0, 0x7F);
            memFree(gBattleSong);
            memFree((void *)gBattleSongSounds);
            gBattleSongLoading = 0;
            gBattleKeepsSong = 0xFF;
            if (gDevEndlessElements == 0) {
                battleLoad();
            }
            continue;
        }
        if (enctEffectDone() != 0) {
            continue;
        }
        fieldStateSave();
        break;
    }
    *(StoryFlagsPart *)gSave.story = *(StoryFlagsPart *)gScriptVars;
    drawAndVblankWait();
    areaFree();
    wavesStop();
}

/* One frame of the change from the last picture to the new area: it fades, slides away to the right (5) or down (6), and its part of the VRAM is put back at the end. */
void areaChangeFrame(void) {
    s32 unused[2]; /* FAKE: unused stack slot */

    switch (gScreenLeaveStep) {
    case 0:
    case 2:
    case 0x82:
        gScreenLeaveStep = -1;
        break;
    case 6:
        gScreenCopies2[0].y += gFrames * 12;
        if (gScreenCopies2[0].y > 0xF0) {
            gScreenLeaveStep = 0x81;
        }
        screenCopyDraw(gDrawBuffer->ot2, 0);
        break;
    case 5:
        gScreenCopies2[0].x += gFrames * 12;
        if (gScreenCopies2[0].x > 0x140) {
            gScreenLeaveStep = 0x81;
        }
        screenCopyDraw(gDrawBuffer->ot2, 0);
        break;
    case 0x81:
        gScreenLeaveStep = 0x80;
        screenCopyColor(0, 0);
        screenCopyDraw(gDrawBuffer->ot2, 0);
        break;
    case 1:
    case 3:
    case 4:
        gScreenCopies2[0].color.w -= gScreenCopies2[0].step * gFrames;
        if (gScreenCopies2[0].color.w < 0) {
            gScreenCopies2[0].color.w = 0;
            gScreenLeaveStep = 0x81;
        }
        ((void (*)(s16, s32))screenCopyColor)(/* FAKE: declared like this here */ gScreenCopies2[0].color.h.hi, 0);
        screenCopyDraw(gDrawBuffer->ot2, 0);
        break;
    case 0x80:
        vramLoad(0x380, 0, 0x40, 0x100, gVramKept);
        gScreenLeaveStep = 0x82;
        break;
    case -1:
        loadingClear(1);
        break;
    }
}

/* Put the party back together after a scene that split it up. */
void partyRestore(void) {
    s32 i;

    if ((gFieldBits >> 6) & 1) {
        for (i = 0; i < 3; i++) {
            gPartyObjects[i] = gPartyObjectsBefore[i];
            gParty[i] = gPartyBefore[i];
        }
        gField.leader = gField.leaderBefore;
        gField.bits.w &= ~0x40;
    }
}

/* Wait for the third file of the area and unpack it. */
void areaThirdFileUnpack(void) {
    filesWait(0);
    areaThirdFileReady();
    DrawSync(0);
    areaTexturesLoad();
    areaMemoryMake();
}

/* Start showing a new area, in the way the area before was left (gScreenLeaveStep). */
void areaShow(void) {
    s32 lim, n;
    s32 unused[2]; /* FAKE: unused stack slot */

    switch (gScreenLeaveStep) {
    case 5:
    case 6:
        areaThirdFileUnpack();
        fadeInFromBlack(0);
        break;
    case 0:
    case 4:
        areaThirdFileUnpack();
        fadeInFromBlack(0x30);
        break;
    case 2:
        areaThirdFileUnpack();
        fadeInFromWhite(0x20);
        break;
    case 1:
    case 3:
        if (gScreenLeaveStep == 1) {
            lim = 0x20000;
            n = 0x30;
        } else {
            lim = 0x30000;
            n = 0x20;
        }
        while (1) {
            fieldFrameBegin();
            gFrames = 1;
            if (gCdBytesLeft < lim) {
                break;
            }
            screenCopyDraw(gDrawBuffer->ot2, 0);
            drawAndShowNow();
        }
        areaChangeFrame();
        drawAndShowNow();
        while (areaThirdFileReady() == -1) {
            fieldFrameBegin();
            gFrames = 1;
            areaChangeFrame();
            drawAndShowNow();
        }
        DrawSync(0);
        areaTexturesLoad();
        areaMemoryMake();
        fadeInFromBlack(n);
        break;
    }
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* the next jump table starts at a multiple of 8 */

/* Leave the area: 0: fade to black, 2: to white, 1, 3 and 4: the picture fades into the next one, 5 and 6: it slides away. -1 while it is not finished. */
s32 areaLeave(void) {
    RECT r;
    s32 a, b, c;

    if (gAreaChangeWanted != 1) {
        return -1;
    }
    loadingSet(4);
    if (gField.waves) {
        gField.exitEffect = 0;
    }
    switch (gField.exitEffect) {
    case 0:
        fadeOutToBlack(0x50);
        if (areaLoadAhead(gArea)) {
            return -1;
        }
        if (gFieldFadeLeft) {
            return -1;
        }
        vramClear(0, 0, 0x280, 0xE0);
        break;
    case 2:
        fadeOutToWhite(0x40);
        if (areaLoadAhead(gArea)) {
            return -1;
        }
        if (gFieldFadeLeft) {
            return -1;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x280;
        r.h = 0xE0;
        ClearImage(&r, 0xFF, 0xFF, 0xFF);
        DrawSync(0);
        break;
    case 1:
        a = 1;
        b = 1;
        c = 0x60;
        goto common;
    case 3:
    case 4:
        a = 1;
        b = 1;
        c = 0x20;
        goto common;
    case 5:
    case 6:
        a = 0;
        b = 0;
        c = 0;
    common:
        if (areaLoadAhead(gArea)) {
            return -1;
        }
        vramStore(0x380, 0, 0x40, 0x100, gVramKept);
        vramMove(0x140, 0, 0x140, 0xE0, 0x280, 0);
        screenCopyFadeStart(a, b, c);
        break;
    default:
        goto fail;
    }
    partyRestore();
    gScreenLeaveStep = gField.exitEffect;
    gField.exitEffect = 0;
    return 0;
fail:
    return -1;
}

/* Get the field ready: party without doubles, files that are always needed, the first area. */
void fieldInit(void) {
    if (gSave.party[2] == gSave.party[1]) {
        gSave.party[2] = 0xFF;
    }
    if (gSave.party[2] == gSave.party[0]) {
        gSave.party[2] = 0xFF;
    }
    if (gSave.party[1] == gSave.party[0]) {
        gSave.party[1] = 0xFF;
    }
    fieldGraphicsInit();
    areaLoadCommon();
    filesWait(0);
    fieldFilesUnpack();
    partyModelsLoad();
    gAreaCommonLoaded = 0;
    gScreenLeaveStep = 0;
    gFieldExitEffect = 0;
    gFrames = -1;
    *(StoryFlags *)gScriptVars = *(StoryFlags *)gSave.story;
    dbgFontLoad(0x380, 0xF0);
    dbgTextWindow(0x10, 0x10, 0x140, 0xF0, 0, 0x200);
    areaLoad();
    while (areaLoadAhead(gArea) == -1) {
    }
    filesWait(0);
    gAreaLoaded = 0;
    if (gFieldStateSaved) {
        gAreaTextureFile = memMoveUp(gAreaTextureFile, 1);
        gAreaFile0 = memMoveUp(gAreaFile0, 1);
    }
    areaPrepare();
}

/* Main loop of the field: runs until the game leaves it. */
void fieldMain(void) {
    s32 i, n;
    void *a, *b;

    soundStop(0, 0xFFFFFF);
    fileSetDirectory(5);
    gProgramKind = 0;
    drawAndVblankWait();
    if (gFirstFieldStart) {
        gFirstFieldStart = 0;
        DecDCTReset(0);
    }
    if (gFieldStateSaved && (gBattleFlags & 4)) {
        for (i = 0; i < 3; i++) {
            if (gSave.party[i] == 0xFF) {
                break;
            }
            if (gSave.party[i] != 0xC && gSave.party[i] != 0x1B && (gBattleFlags & 4)) {
                gSave.chars[gSave.party[i]].portrait = 0x3B;
            }
        }
    }
    filesWait(0);
    gFieldFont = (Glyph *)gSmallFontData;
    gFieldTextArchive = gTextArchive;
    DrawSyncCallback(frameTimeStart);
    fieldInit();
    if (gDevMachine) {
        toolsNotify(2);
    }
    for (;;) {
        screenCopySetUp(1, 0, 0x140, 0, 0, 0, 1);
        screenCopy2SetUp(1, 0, 0x140, 0, 0, 0, 1);
        areaRun();
        fieldButtonsRead();
        fieldButtonsClear();
        if (gStartMode == 2 || gStartMode == 4) {
            if (gNewGamePlusStarting) {
                newGamePlusInit();
                gSave.keyItems[1] |= 0x100000;
            }
            drawAndVblankWait();
            fileClose(gFieldTools);
            memFree(gFieldTools);
            partyModelsFree();
            areaBitsClear();
            gFieldExitEffect = 0;
            variableSet(2, variableGet(0x3A));
            *(StoryFlagsHead *)gSave.story = *(StoryFlagsHead *)gScriptVars;
            if (gSongHandle) {
                songStop(gSongHandle);
                gSongHandle = 0;
            }
            soundStop(0, 0xFFFFFF);
            gArea = variableGet(6);
            gAreaCommonLoaded = 0;
            gAreaLoaded = 0;
            gSongNumber = -1;
            gSongSoundsNumber = -1;
            gSongWanted = -1;
            gSongChangeStep = -1;
            gWindowFrame = variableGet(0x44);
            gSongHandle = 0;
            gStartMode = 0;
            fieldInit();
        } else if (gBattleStarts != 1) {
            fileSetDirectory(5);
            n = fileSize(gArea * 3 + 0x83);
            a = memAlloc(n, 0, 2);
            memcpy(a, gAreaFile0, n);
            memFree(gAreaFile0);
            n = fileSize(gArea * 3 + 0x84);
            b = memAlloc(n, 0, 2);
            memcpy(b, gAreaFile1, n);
            memFree(gAreaFile1);
            fileSetDirectory(5);
            areaThirdFileLoad(gArea);
            n = fileSize(gArea * 3 + 0x83);
            gAreaFile0 = memAlloc(n, 1, 2);
            memcpy(gAreaFile0, a, n);
            memFree(a);
            n = fileSize(gArea * 3 + 0x84);
            gAreaFile1 = memAlloc(n, 1, 2);
            memcpy(gAreaFile1, b, n);
            memFree(b);
            areaPrepare();
        } else {
            break;
        }
    }
    drawAndVblankWait();
    fileClose(gFieldTools);
    memFree(gFieldTools);
    partyModelsFree();
    DrawSyncCallback(0);
    drawAndVblankWait();
    for (i = 0; i < 3; i++) {
        gSave.party[i] = *(u8 *)&gParty[i];
    }
    if (gBattleStarts == 1) {
        if (charHasJoined(gSave.party[3])) {
            gSave.party[3] = 0xFF;
        }
        gBattleResult = 0;
        gFieldBattle = 1;
        if (gDevEndlessElements == 0) {
            gProgramState.next = 8;
        } else {
            areaLoadAfterBattle();
            gProgramState.next = 2;
        }
    }
}

/* Memory for tasks and for the drawing packets of the area; area 8 gets more. */
void areaMemoryMake(void) {
    s32 a;

    if (gArea == 8) {
        taskMemoryMake(0xC000, 0);
        a = 0x20000;
    } else {
        taskMemoryMake(0x4000, 0);
        a = 0x1C000;
    }
    packetBuffersMake(a, 0);
    if (resourceFind(0x10, 0x706F6F6C) != 0) {
        timelineStartByName(0x706F6F6C);
    }
    memSetKind(2);
}

/* Copy the textures of the area to the VRAM; some are packed. */
void areaTexturesLoad(void) {
    s32 *p = (s32 *)gAreaTextureFile;
    s32 n = p[0];
    s32 *q = p;
    s32 i;

    if (n != 0x1201) {
        for (i = 0; i < n; i++) {
            s32 *e;

            q++;
            e = (s32 *)((u8 *)p + *q);
            if (*e != 0x6C7A7373) {
                timLoad(e);
                DrawSync(0);
            } else {
                void *r = unpackNew(e, 0);

                timLoad(r);
                DrawSync(0);
                memFree(r);
            }
        }
    }
    DrawSync(0);
    memFree(gAreaTextureFile);
    whiteListApply();
}

/* Unpack the images and the sounds that are always needed in the field. */
void fieldFilesUnpack(void) {
    typedef struct { s32 w; } W1;
    s32 *p = gFieldCommonFile;
    s32 *file, q, r;

    imageClutLoad((void *)((s32)p + p[1]), 0x200, 0xE0, 0, 0xFB);
    imageClutLoad((void *)((s32)p + p[2]), 0x390, 0xA0, 0x10, 0xFB);
    imageClutLoad((void *)((s32)p + p[3]), 0x3A0, 0x80, 0x100, 0xF4);
    fileSetDirectory(5);
    file = (s32 *)&gFieldTools; /* FAKE: read both ways */
    q = (((W1 *)&gFieldTools)->w = (s32)memAlloc(fileSize(0x714), 0, 2)); /* FAKE: stored as part of a struct */
    r = (s32)p + p[4];
    memcpy((void *)q, (void *)r, fileSize(0x714));
    fileOpen((Resource *)*file);
    fileUseAll(gFieldTools);
    fileDropAfterDraw((Resource *)*file);
    fileMakeAll(gFieldTools);
    imageClutLoad((void *)((s32)p + p[5]), 0x380, 0x80, 0x380, 0xC0);
    imageClutLoad((void *)((s32)p + p[6]), 0x380, 0xC8, 0x20, 0xFB);
    imageClutLoad((void *)((s32)p + p[7]), 0x3A8, 0x80, 0x40, 0xFB);
    imageClutLoad((void *)((s32)p + p[8]), 0x380, 0x70, 0x30, 0xFB);
    memFree(gFieldCommonFile);
    imageClutLoad(gWindowPictureFile, 0x380, 0, 0x100, 0xFD);
    memFree(gWindowPictureFile);
}

/* Change the volume of the sound that comes from an object, over some frames. */
void placeSoundVolume(s32 id, s32 target, s32 n) {
    s32 i;

    if (n == 0) {
        n = 1;
    }
    for (i = 0; i < gSoundSourceCount; i++) {
        if (gSoundSources[i].object == id) {
            gSoundSources[i].step = -((gSoundSources[i].volume - target) << 16) / n;
            gSoundSources[i].fading = 1;
            gSoundSources[i].left = n;
            gSoundSources[i].fade = gSoundSources[i].volume << 16;
        }
    }
}

/* Add a sound that comes from an object, or from a place if object is -1. At most 8. */
void placeSoundAdd(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 i;

    if (gSoundSourceCount < 8) {
        if (a0 != -1) {
            for (i = 0; i < gSoundSourceCount; i++) {
                if (gSoundSources[i].object == a0) {
                    gSoundSources[i].object = a0;
                    gSoundSources[i].sound = a1;
                    gSoundSources[i].distance = 0x7FFF;
                    gSoundSources[i].x = a2;
                    gSoundSources[i].y = a4;
                    gSoundSources[i].z = a3;
                    gSoundSources[i].volume = a5;
                    gSoundSources[i].once = a6;
                    gSoundSources[i].started = 0;
                    gSoundSources[i].fading = 0;
                    soundStop(0, 1 << gSoundSources[i].voice);
                    return;
                }
            }
        }
        gSoundSources[gSoundSourceCount].voice = gSoundSourceCount + 0x10;
        gSoundSources[gSoundSourceCount].object = a0;
        gSoundSources[gSoundSourceCount].sound = a1;
        gSoundSources[gSoundSourceCount].distance = 0x7FFF;
        gSoundSources[gSoundSourceCount].x = a2;
        gSoundSources[gSoundSourceCount].y = a4;
        gSoundSources[gSoundSourceCount].z = a3;
        gSoundSources[gSoundSourceCount].volume = a5;
        gSoundSources[gSoundSourceCount].once = a6;
        gSoundSources[gSoundSourceCount].started = 0;
        gSoundSources[gSoundSourceCount].fading = 0;
        soundStop(0, 1 << gSoundSources[gSoundSourceCount].voice);
        gSoundSourceCount++;
    }
}

/* Forget all sounds of the last area. */
void placeSoundsClear(void) {
    s32 i;

    gSoundSourceCount = 0;
    for (i = 0; i < 9; i++) {
        gSoundSources[i].object = -1;
        gSoundSources[i].voice = 0;
        gSoundSources[i].sound = 0xFF;
        gSoundSources[i].distance = 0x7FFF;
        gSoundSources[i].fading = 0;
    }
    gAreaSoundCount = gAreaSounds->count;
    if (gFieldStateSaved == 0) {
        for (i = 0; i < 8; i++) {
            gVoiceSounds[i].sound = 0xFF;
            gVoiceSounds[i].pitch = 0;
            gVoiceSounds[i].pan = 0;
            gVoiceSounds[i].volume = 0;
        }
    }
}

/* Address of sound n of the area. */
void *areaSoundGet(s32 n) {
    s32 i = n * 4;
    u8 *p = (u8 *)gAreaSounds;
    s32 four = 4; /* FAKE: `return (u8 *)gAreaSounds + gAreaSounds->offsets[n];` */

    p = p + four + i;
    return (void *)((s32)gAreaSounds + *(s32 *)p);
}

/* Play a sound: 0xFF: none, 0x100 and up: from the sounds that are always loaded. */
void fieldSoundPlay(s32 sound, s32 voices, s32 pan, s32 volume) {
    if (gAreaHasSounds != 0) {
        ((void (*)(s32))soundStop)(0); /* FAKE: the second argument is missing */
        if (gFieldStateSaved == 0 && sound != 0xFF) {
            if (!(sound & 0x100)) {
                gFieldVoices |= voices;
                if (sound < gAreaSoundCount) {
                    soundPlayData(areaSoundGet(sound), voices, pan, volume);
                }
            } else {
                gFieldVoices &= voices ^ 0xFFFFFF;
                soundPlay(sound & 0xFF, voices, pan, volume);
            }
        }
    }
}

/* Per frame: volume and direction of the sounds in the area. Only the four that are nearest to the leader are heard. */
void placeSoundsStep(void) {
    SVECTOR r;
    MATRIX m, w;
    s32 xy, p, flag, x, y, z, i, j, pan, vol, id, d, used;

    if (busyBattle() == -1) {
        return;
    }
    x = gMapObjects[gFieldLeader].x.h.hi;
    y = gMapObjects[gFieldLeader].y.h.hi;
    z = gMapObjects[gFieldLeader].z.h.hi;
    for (i = 0; i < gSoundSourceCount; i++) {
        if (gSoundSources[i].object == -1) {
            gSoundSources[i].distance = length3(x - gSoundSources[i].x, y - gSoundSources[i].y, z - gSoundSources[i].z);
        } else if ((s32)gMapObjects[gSoundSources[i].object].flags & 0x10) {
            if (soundIsPlaying(1 << gSoundSources[i].voice) != 0) {
                soundStop(0, 1 << gSoundSources[i].voice);
            }
            gSoundSources[i].distance = 0x7FFF;
            gSoundSources[i].sound = 0xFF;
            gSoundSources[i].volume = 0;
        } else {
            gSoundSources[i].distance = length3(x - gMapObjects[gSoundSources[i].object].x.h.hi, y - gMapObjects[gSoundSources[i].object].y.h.hi, z - gMapObjects[gSoundSources[i].object].z.h.hi);
        }
        if (gSoundSources[i].fading != 0) {
            for (j = 0; j < gFrames; j++) {
                if (gSoundSources[i].left > 0) {
                    gSoundSources[i].fade += gSoundSources[i].step;
                    gSoundSources[i].volume = gSoundSources[i].fade >> 16;
                    if (gSoundSources[i].volume >= 0x80) {
                        gSoundSources[i].volume = 0x7F;
                    }
                    if (gSoundSources[i].volume < 0) {
                        gSoundSources[i].volume = 0;
                    }
                } else {
                    gSoundSources[i].fading = 0;
                }
                gSoundSources[i].left--;
            }
        }
    }
    for (i = 0; i < gSoundSourceCount; i++) {
        for (j = 0; j < gSoundSourceCount - 1; j++) {
            if (gSoundSources[j].distance > gSoundSources[j + 1].distance) {
                gSoundSourceNow = (gSoundSources + 1)[j];
                (gSoundSources + 1)[j] = gSoundSources[j];
                gSoundSources[j] = gSoundSourceNow;
            }
        }
    }
    used = 0;
    svectorClear(&r);
    RotMatrix(&r, &w);
    for (i = 0; i < 4; i++) {
        if (i >= gSoundSourceCount) {
            break;
        }
        if (gSoundSources[i].object == -1) {
            w.t[0] = gSoundSources[i].x;
            w.t[1] = gSoundSources[i].y;
            w.t[2] = gSoundSources[i].z;
        } else {
            w.t[0] = gMapObjects[gSoundSources[i].object].x.h.hi;
            w.t[1] = gMapObjects[gSoundSources[i].object].y.h.hi;
            w.t[2] = gMapObjects[gSoundSources[i].object].z.h.hi;
        }
        CompMatrix(&gFieldCamera, &w, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        RotTransPers(&r, (s32 *)&xy, &p, &flag);
        pan = (((*(s16 *)&xy + gLayerScroll[0]) * 0x6666) >> 16) + 0x40;
        if (pan >= 0x100) {
            pan = 0xFF;
        }
        if (pan < 0) {
            pan = 0;
        }
        d = gSoundSources[i].distance;
        id = gSoundSources[i].sound;
        if (d > 0x900) {
            vol = 0;
        } else if (d < 0x100) {
            vol = 0x7F;
        } else {
            vol = (0x900 - d) >> 4;
        }
        if (vol >= 0x80) {
            vol = 0x7F;
        }
        if (gAreaHasSounds != 0) {
            vol = (vol * gSoundSources[i].volume) >> 7;
            if (soundIsPlaying(1 << gSoundSources[i].voice) == 0) {
                if (gSoundSources[i].started == 0) {
                    soundStop(0, 1 << gSoundSources[i].voice);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            gFieldVoices |= 1 << gSoundSources[i].voice;
                            if (id < gAreaSoundCount) {
                                soundPlayData(areaSoundGet(id), 1 << gSoundSources[i].voice, pan, vol);
                            }
                        } else {
                            gFieldVoices &= ~(1 << gSoundSources[i].voice);
                            soundPlay(id & 0xFF, 1 << gSoundSources[i].voice, pan, vol);
                        }
                        gSoundSources[i].started = 1;
                    }
                } else if (gSoundSources[i].once == 0) {
                    soundStop(0, 1 << gSoundSources[i].voice);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            if (id < gAreaSoundCount) {
                                gFieldVoices |= 1 << gSoundSources[i].voice;
                                soundStop(0, 1 << gSoundSources[i].voice);
                                soundPlayData(areaSoundGet(id), 1 << gSoundSources[i].voice, pan, vol);
                            }
                        } else {
                            gFieldVoices &= (1 << gSoundSources[i].voice) ^ 0xFFFFFF;
                            soundPlay(id & 0xFF, 1 << gSoundSources[i].voice, pan, vol);
                        }
                        gSoundSources[i].started = 1;
                    }
                } else {
                    soundStop(0, 1 << gSoundSources[i].voice);
                    gSoundSources[i].distance = 0x7FFF;
                    gSoundSources[i].sound = 0xFF;
                    gSoundSources[i].volume = 0;
                }
            } else if (id == 0xFF) {
                soundStop(0, 1 << gSoundSources[i].voice);
            } else {
                soundPan(0, 1 << gSoundSources[i].voice, pan);
                soundVolume(0, 1 << gSoundSources[i].voice, vol);
            }
        }
        used |= 1 << gSoundSources[i].voice;
    }
    if ((used ^ 0xFF0000) != 0) {
        soundStop(0, used ^ 0xFF0000);
    }
}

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
void scrollStep(s32 a0) {
    s32 x, y, px, py, i;

    if (gDevScrolls == 0) {
        if (gField.followed == 0xFF) {
            if (!gField.bits.bit.scriptScrolls) {
                if (!gField.bits.bit.leaderHeld || a0 == 1) {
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
void bgTileMake(Tile *tile, u32 *d, s32 idx) {
    u32 w0, w1, w2;
    s32 h, x, y, cx, cy, u, v, tp, abr, w, st;

    w0 = *d++;
    w2 = d[1];
    w1 = d[0];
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
                addPrim((u8 *)gDrawBuffer + 0x4070, &gField.fades[0].tile[gBufferIndex]);
                addPrim((u8 *)gDrawBuffer + 0x4070, &gField.fades[0].mode[gBufferIndex]);
            } else {
                addPrim((u8 *)gDrawBuffer + 0x70, &gField.fades[1].tile[gBufferIndex]);
                addPrim((u8 *)gDrawBuffer + 0x70, &gField.fades[1].mode[gBufferIndex]);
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
void wavesStart(s32 a) {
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
    if (a == 0) {
        t0 = scriptArg(1);
        t1 = scriptArg(3);
        t2 = scriptArg(5);
        t3 = scriptArg(7);
        t4 = scriptArg(9);
        t5 = scriptArg(11);
        wavesChange(t0, t1, t2, t3, t4, t5, scriptArg(13));
        gFieldWaveDepth = scriptArg(15);
    } else if (a == 0xFF) {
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
void wavesChange(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 n) {
    s32 t0, t1, t2, t3, t4, t5;

    if (n == 0) {
        n = 1;
    }
    t0 = ((a0 << 16) - gField.wave[0]) / n;
    t1 = ((a1 << 16) - gField.wave[1]) / n;
    t2 = ((a2 << 16) - gField.wave[2]) / n;
    t3 = ((a3 << 16) - gField.wave[3]) / n;
    t4 = ((a4 << 16) - gField.wave[4]) / n;
    t5 = ((a5 << 16) - gField.wave[5]) / n;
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

/* Height of the plane through three points at p, and its normal. */
void planeHeight(SVECTOR *o, SVECTOR *a, SVECTOR *b, SVECTOR *p, VECTOR *n) {
    VECTOR na, nb, d;

    d.vx = a->vx - o->vx;
    d.vy = a->vy - o->vy;
    d.vz = a->vz - o->vz;
    VectorNormal(&d, &na);
    d.vx = b->vx - o->vx;
    d.vy = b->vy - o->vy;
    d.vz = b->vz - o->vz;
    VectorNormal(&d, &nb);
    OuterProduct12(&na, &nb, n);
    if (n->vy == 0) {
        p->vy = 0;
        return;
    }
    p->vy = o->vy + (-(n->vx * (p->vx - o->vx)) - n->vz * (p->vz - o->vz)) / n->vy;
}

/* Centre of a triangle, 16.16. */
void triangleCenter(s32 n, s32 *out) {
    FieldMap *w = &gFieldMap;
    Triangle *t = (Triangle *)(n * 14 + (s32)w->triangles);
    SVECTOR *v = w->vertices;

    out[0] = ((v[t->v[0]].vx + v[t->v[1]].vx + v[t->v[2]].vx) / 3) << 16;
    out[1] = ((v[t->v[0]].vy + v[t->v[1]].vy + v[t->v[2]].vy) / 3) << 16;
    out[2] = ((v[t->v[0]].vz + v[t->v[1]].vz + v[t->v[2]].vz) / 3) << 16;
}

/* Find the floor at x, z. Floors can lie on top of each other: mode 0 takes the n-th from below, mode 1 the first that is not below height n. Returns the triangle or -1. */
s32 floorFind(s32 x, s32 z, SVECTOR *os, VECTOR *ov, s32 k, s32 md) {
    s32 unused[0xC]; /* FAKE: unused stack slot */
    SVECTOR a, b, c;
    s32 f0, f1, f2;
    Triangle *t = gFieldMap.triangles;
    SVECTOR *v = gFieldMap.vertices;
    s32 n = 0;
    s32 i, j, p0, p1, p2;
    s32 p = (x << 16) + z;
    s32 kk;
    FloorHit *h, *g;
    SVECTOR *ps;

    for (i = 0; i < gFieldMap.ntriangles; i++) {
        p0 = (v[t[i].v[0]].vx << 16) + v[t[i].v[0]].vz;
        p1 = (v[t[i].v[1]].vx << 16) + v[t[i].v[1]].vz;
        p2 = (v[t[i].v[2]].vx << 16) + v[t[i].v[2]].vz;
        gte_ldsxy3(p0, p1, p);
        gte_nclip();
        gte_stopz(&f0);
        if (f0 < 0) {
            continue;
        }
        gte_ldsxy3(p1, p2, p);
        gte_nclip();
        gte_stopz(&f1);
        if (f1 < 0) {
            continue;
        }
        gte_ldsxy3(p2, p0, p);
        gte_nclip();
        gte_stopz(&f2);
        if (f2 < 0) {
            continue;
        }
        a.vx = v[t[i].v[0]].vx;
        a.vy = v[t[i].v[0]].vy;
        a.vz = v[t[i].v[0]].vz;
        b.vx = v[t[i].v[1]].vx;
        b.vy = v[t[i].v[1]].vy;
        b.vz = v[t[i].v[1]].vz;
        c.vx = v[t[i].v[2]].vx;
        c.vy = v[t[i].v[2]].vy;
        c.vz = v[t[i].v[2]].vz;
        ps = &gFloorHits[n].point;
        ps->vx = x;
        ps->vy = 0;
        ps->vz = z;
        planeHeight(&a, &b, &c, ps, &gFloorHits[n].normal);
        gFloorHits[n].triangle = i;
        n++;
        if (n >= 8) {
            break;
        }
    }
    kk = k;
    if (kk >= n) {
        kk = 0;
    }
    if (n == 0) {
        svectorClear(os);
        vectorClear(ov);
        return -1;
    }
    for (i = 0; i < n; i++)
        gFloorHitOrder[i] = &gFloorHits[i];
    if (n != 1) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n - 1; j++) {
                h = gFloorHitOrder[j];
                g = gFloorHitOrder[j + 1];
                if (h->point.vy < g->point.vy) {
                    gFloorHitOrder[j + 1] = h;
                    gFloorHitOrder[j] = g;
                }
            }
        }
    }
    if (md == 0) {
        ov->vx = gFloorHitOrder[kk]->normal.vx;
        ov->vy = gFloorHitOrder[kk]->normal.vy;
        ov->vz = gFloorHitOrder[kk]->normal.vz;
        os->vx = gFloorHitOrder[kk]->point.vx;
        os->vy = gFloorHitOrder[kk]->point.vy;
        os->vz = gFloorHitOrder[kk]->point.vz;
        return gFloorHitOrder[kk]->triangle;
    } else {
        for (i = 0; i < n; i++) {
            if (kk >= gFloorHitOrder[i]->point.vy) {
                goto found;
            }
        }
        i = n - 1;
    found:
        ov->vx = gFloorHitOrder[i]->normal.vx;
        ov->vy = gFloorHitOrder[i]->normal.vy;
        ov->vz = gFloorHitOrder[i]->normal.vz;
        os->vx = gFloorHitOrder[i]->point.vx;
        os->vy = gFloorHitOrder[i]->point.vy;
        os->vz = gFloorHitOrder[i]->point.vz;
        return gFloorHitOrder[i]->triangle;
    }
}

/* Walk the floor mesh from o's triangle along the move d. Returns the new triangle, or -1 with the wall edge in out. */
s32 floorWalk(FieldObject *o, Vec3 *pos, Vec3 *d, SVECTOR *out) {
    s32 tri = o->triangle;
    Triangle *tris = gFieldMap.triangles;
    SVECTOR *vt = gFieldMap.vertices;
    s32 from, cnt, flags, to, last, side, a, b, c;
    u32 at;

    if (tri == -1) {
        return -1;
    }
    cnt = 0;
    flags = (s32)o->flags & 0x600000;
    to = PACK_XZ((pos->vx + d->vx) >> 16, (pos->vz + d->vz) >> 16);
    from = PACK_XZ(pos->vx >> 16, pos->vz >> 16);
    do {
        last = tri;
        a = PACK_XZ(vt[tris[last].v[0]].vx, vt[tris[last].v[0]].vz);
        b = PACK_XZ(vt[tris[last].v[1]].vx, vt[tris[last].v[1]].vz);
        c = PACK_XZ(vt[tris[last].v[2]].vx, vt[tris[last].v[2]].vz);
        side = (u32)NormalClip(a, b, to) >> 31;
        if (NormalClip(b, c, to) < 0) {
            side |= 2;
        }
        if (NormalClip(c, a, to) < 0) {
            side |= 4;
        }
        switch (side) {
        case 0:
            cnt = 0xFF;
            break;
        case 1:
            tri = tris[tri].next[0];
            break;
        case 2:
            tri = tris[tri].next[1];
            break;
        case 3:
            if (NormalClip(b, to, from) < 0) {
                tri = tris[tri].next[0];
                side = 1;
            } else {
                tri = tris[tri].next[1];
                side = 2;
            }
            break;
        case 4:
            tri = tris[tri].next[2];
            break;
        case 5:
            if (NormalClip(a, to, from) < 0) {
                tri = tris[tri].next[2];
                side = 4;
            } else {
                tri = tris[tri].next[0];
                side = 1;
            }
            break;
        case 6:
            if (NormalClip(c, to, from) < 0) {
                tri = tris[tri].next[1];
                side = 2;
            } else {
                tri = tris[tri].next[2];
                side = 4;
            }
            break;
        case 7:
            tri = -1;
            break;
        }
        at = gFieldMap.grounds[gFieldMap.triangles[tri].ground];
        if (at & flags) {
            tri = -1;
            break;
        }
        if (at & 0x800000) {
            tri = -1;
            break;
        }
        if (tri == -1) {
            break;
        }
    } while (++cnt < 0x40);
    if (tri != -1 && cnt != 0x80) {
        return tri;
    }
    switch (side) {
    case 1:
        out[0].vx = vt[tris[last].v[0]].vx;
        out[0].vy = vt[tris[last].v[0]].vy;
        out[0].vz = vt[tris[last].v[0]].vz;
        out[1].vx = vt[tris[last].v[1]].vx;
        out[1].vy = vt[tris[last].v[1]].vy;
        out[1].vz = vt[tris[last].v[1]].vz;
        break;
    case 2:
        out[0].vx = vt[tris[last].v[1]].vx;
        out[0].vy = vt[tris[last].v[1]].vy;
        out[0].vz = vt[tris[last].v[1]].vz;
        out[1].vx = vt[tris[last].v[2]].vx;
        out[1].vy = vt[tris[last].v[2]].vy;
        out[1].vz = vt[tris[last].v[2]].vz;
        break;
    case 4:
        out[0].vx = vt[tris[last].v[2]].vx;
        out[0].vy = vt[tris[last].v[2]].vy;
        out[0].vz = vt[tris[last].v[2]].vz;
        out[1].vx = vt[tris[last].v[0]].vx;
        out[1].vy = vt[tris[last].v[0]].vy;
        out[1].vz = vt[tris[last].v[0]].vz;
        break;
    }
    return -1;
}

/* Length of a vector. */
s32 length3(s32 x, s32 y, s32 z) {
    VECTOR in, out;

    in.vx = x;
    in.vy = y;
    in.vz = z;
    Square0(&in, &out);
    return SquareRoot0(out.vx + out.vy + out.vz);
}

/* The same with two parts. */
s32 length2(s32 x, s32 y) {
    VECTOR in, out;

    in.vx = x;
    in.vy = y;
    in.vz = 0;
    Square0(&in, &out);
    return SquareRoot0(out.vx + out.vy);
}

/* The same with one. */
s32 length1(s32 x) {
    VECTOR in, out;

    in.vx = x;
    Square0(&in, &out);
    return SquareRoot0(out.vx);
}

/* Turn a move so it slides along the wall v[0]-v[1]; returns the new heading. */
s32 wallSlide(s16 angle, SVECTOR *wall, VECTOR *move) {
    VECTOR d, n;
    s32 len, t, r;
    s16 along, ret;

    r = (0xC00 - angle) & 0xFFF;
    t = -ratan2(wall[1].vz - wall[0].vz, wall[1].vx - wall[0].vx) & 0xFFF;
    along = t;
    ret = t;
    r = (r + along) & 0xFFF;
    if ((u32)(r - 0x80) > 0xF00) {
        vectorClear(move);
        return along;
    }
    if (r < 0x800) {
        t += 0x800;
        ret = t & 0xFFF;
        d.vx = wall[0].vx - wall[1].vx;
        d.vy = 0;
        d.vz = wall[0].vz - wall[1].vz;
    } else {
        d.vx = wall[1].vx - wall[0].vx;
        d.vy = 0;
        d.vz = wall[1].vz - wall[0].vz;
    }
    VectorNormal(&d, &n);
    len = length2(move->vx / 4096, move->vz / 4096);
    move->vx = n.vx * len;
    move->vy = 0;
    move->vz = n.vz * len;
    return ret;
}

/* Try to move an object. A wall makes it slide along; on a slope the way over the ground stays as long as on a plane. -1: it cannot move. */
s32 objectTryMove(FieldObject *p, s32 angle, s32 object) {
    VECTOR d, w;
    SVECTOR sv;
    VECTOR v, n;
    s16 res = angle;
    VECTOR *wp = &w;
    s32 r, k, m;
    s32 ang = (s16)angle;
    SVECTOR *vt;
    Triangle *t;

    k = ang - 0x200;
    k &= 0xFFF;
    d.vx = p->move.vx + (rcos(k) << 7);
    d.vz = p->move.vz - (rsin(k) << 7);
    if (floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    k = ang + 0x200;
    k &= 0xFFF;
    d.vx = p->move.vx + (rcos(k) << 7);
    d.vz = p->move.vz - (rsin(k) << 7);
    if (floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    do {
        k = angle & 0xFFF;
    } while (0);
    d.vx = p->move.vx + (rcos(k) << 7);
    d.vz = p->move.vz - (rsin(k) << 7);
    if (floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
    hit:
        d.vx = p->move.vx;
        d.vy = p->move.vy;
        d.vz = p->move.vz;
        res = wallSlide(ang, (SVECTOR *)wp, &d);
    } else {
        d.vx = p->move.vx;
        d.vy = p->move.vy;
        d.vz = p->move.vz;
    }
    if (d.vx == 0 && d.vy == 0 && d.vz == 0) {
        return -1;
    }
    r = floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    sv.vx = (p->x.w + d.vx) >> 16;
    sv.vy = 0;
    sv.vz = (p->z.w + d.vz) >> 16;
    t = gFieldMap.triangles;
    vt = gFieldMap.vertices;
    planeHeight(&vt[t[r].v[0]], &vt[t[r].v[1]], &vt[t[r].v[2]], &sv, &p->normal);
    v.vx = -d.vx / 256;
    v.vy = ((sv.vy << 16) - p->y.w) / 256;
    v.vz = -d.vz / 256;
    VectorNormal(&v, &n);
    m = length2(d.vx / 4096, d.vz / 4096);
    d.vx = -(m * n.vx);
    d.vy = m * n.vy;
    d.vz = -(m * n.vz);
    r = floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    sv.vx = (p->x.w + d.vx) >> 16;
    sv.vy = 0;
    sv.vz = (p->z.w + d.vz) >> 16;
    planeHeight(&vt[t[r].v[0]], &vt[t[r].v[1]], &vt[t[r].v[2]], &sv, &p->normal);
    p->move.vx = d.vx;
    p->move.vz = d.vz;
    p->move.vy = (sv.vy << 16) - p->y.w;
    p->nextTriangle = r;
    if (!((s32)p->ground & 0x800) && !p->state.bit.toTrail) {
        do {
            p->angle = res;
        } while (0);
    }
    return 0;
}

/* Start a particle on the ground: a ripple or dust. */
void groundParticleMake(s32 x, s32 y, s32 z, s32 angle, Resource *kind) {
    if (gDevView == 0) {
        Particle *p = particleMakeAll(resourceData(kind));

        if (p != 0) {
            p->x = x << 16;
            p->y = y << 16;
            p->z = z << 16;
            p->rotZ = -angle;
        }
    }
}

/* 0: the player may do something now. */
s32 playerIsBusy(void) {
    u32 x = gFieldBits;

    if (!((x >> 19) & 1) && ((x >> 1) & 1)) {
        return -1;
    }
    if (gScreenLeaveStep != -1) {
        return -1;
    }
    return 0;
}

/* Set a character back to its starting state. */
void objectReset(s32 i, s32 keep) {
    Vec3 v;
    s32 j;

    shadowMake(&gFieldMap.floors[i].shadow);
    gFieldMap.objects[i].flags = 0x4000;
    if (!keep) {
        gFieldMap.objects[i].ground = 0;
        triangleCenter(0, (s32 *)&v);
        gFieldMap.objects[i].x.w = v.vx;
        gFieldMap.objects[i].y.w = v.vy;
        gFieldMap.objects[i].z.w = v.vz;
        vectorClear(&gFieldMap.objects[i].move);
        svectorClear(&gFieldMap.objects[i].rot);
        gFieldMap.objects[i].normal.vx = 0x1000;
        gFieldMap.objects[i].normal.vy = 0x1000;
        gFieldMap.objects[i].normal.vz = 0x1000;
        gFieldMap.objects[i].angle = 0;
        gFieldMap.objects[i].lookAngle = 0;
        gFieldMap.objects[i].walkAngle = 0x8000;
    }
    matrixUnit(&gFieldMap.objects[i].m);
    matrixUnit(&gFieldMap.floors[i].lean);
    gFieldMap.objects[i].scale.vx = 0x200;
    gFieldMap.objects[i].scale.vy = 0x200;
    gFieldMap.objects[i].scale.vz = 0x200;
    svectorClear(&gFieldMap.objects[i].handPos);
    svectorClear(&gFieldMap.objects[i].handRot);
    gFieldMap.objects[i].stepSounds[0] = gFieldMap.objects[i].stepSounds[1] = 0xFF;
    gFieldMap.objects[i].waitMotion = 4;
    gFieldMap.objects[i].headEase = 0xE00;
    gFieldMap.objects[i].speed = 0x50;
    gFieldMap.objects[i].turnMotionA = 6;
    gFieldMap.objects[i].turnMotionB = 7;
    gFieldMap.objects[i].walkMotion = 3;
    gFieldMap.objects[i].runMotion = 2;
    gFieldMap.objects[i].idleMotion = 4;
    gFieldMap.objects[i].standMotion = 1;
    gFieldMap.objects[i].motion = -1;
    gFieldMap.objects[i].fallMotion = 0;
    gFieldMap.objects[i].climbMotionA = 5;
    gFieldMap.objects[i].climbMotionB = 3;
    gFieldMap.objects[i].pausedMotion = -1;
    gFieldMap.objects[i].state.bit.leanNow = gFieldMap.objects[i].state.bit.noDust = 1;
    gFieldMap.objects[i].state2.bit.blendHow = gFieldMap.objects[i].ripples = gFieldMap.objects[i].wait = gFieldMap.objects[i].unused248 = gFieldMap.objects[i].unused24A = gFieldMap.objects[i].dy = gFieldMap.objects[i].surface = gFieldMap.objects[i].lastTime = gFieldMap.objects[i].surfaceAxis = gFieldMap.objects[i].depth = gFieldMap.objects[i].pc = gFieldMap.objects[i].slot = 0;
    gFieldMap.objects[i].state.bit.ownLight = gFieldMap.objects[i].state.bit.drawKind5 = gFieldMap.objects[i].state.bit.drawKind4 = gFieldMap.objects[i].state.bit.hasSteps = gFieldMap.objects[i].state.bit.holdsLeader = gFieldMap.objects[i].state.bit.running = gFieldMap.objects[i].state.bit.strolls = gFieldMap.objects[i].state.bit.upright = gFieldMap.objects[i].state2.bit.hidden = gFieldMap.objects[i].state2.bit.actorFlag8 = gFieldMap.objects[i].state2.bit.everyFrame = gFieldMap.objects[i].state2.bit.newMotion = gFieldMap.objects[i].state.bit.usesKeyItem = gFieldMap.objects[i].state.bit.actor2Hidden = gFieldMap.objects[i].state.bit.split = gFieldMap.objects[i].state.bit.ownModel2 = gFieldMap.objects[i].state.bit.noRipples = gFieldMap.objects[i].state.bit.leans = gFieldMap.objects[i].state.bit.alwaysDrawn = gFieldMap.objects[i].state.bit.backwards = gFieldMap.objects[i].state.bit.hasMotionFile = gFieldMap.objects[i].state.bit.unusedBit20 = gFieldMap.objects[i].state.bit.turns = gFieldMap.objects[i].state.bit.turnStart = gFieldMap.objects[i].state.bit.turning = gFieldMap.objects[i].state.bit.takesKeyItem = gFieldMap.objects[i].ncalls = gFieldMap.objects[i].unused26D = 0;
    gFieldMap.objects[i].model = 0;
    gFieldMap.objects[i].state.bit.strollSide = rand();
    gFieldMap.objects[i].state.bit.steers = gFieldMap.objects[i].state.bit.toTrail = gFieldMap.objects[i].state.bit.onTrail = 0;
    gFieldMap.objects[i].state.bit.groundInAir = 0;
    gFieldMap.objects[i].state.bit.pushable = 0;
    gFieldMap.objects[i].lastMotion = -1;
    gFieldMap.objects[i].height = 0x12C;
    gFieldMap.objects[i].radius = gFieldMap.objects[i].width = gFieldMap.objects[i].length = 0x26;
    gFieldMap.objects[i].bumped = 0;
    gFieldMap.objects[i].idleWait = (rand() & 0xFF) + 0xFF;
    gFieldMap.objects[i].idleLeft = (rand() & 0xFF) + 0xFF;
    gFieldMap.objects[i].motionSpeed = 0x1000;
    gFieldMap.objects[i].oldTurnSpeed = gFieldMap.objects[i].turnSpeed = gFieldMap.objects[i].steer = 0x80;
    gFieldMap.objects[i].r = gFieldMap.objects[i].g = gFieldMap.objects[i].b = 0x80;
    gFieldMap.objects[i].color[0] = gFieldMap.objects[i].color[1] = gFieldMap.objects[i].color[2] = gFieldMap.objects[i].light[0] = gFieldMap.objects[i].light[1] = gFieldMap.objects[i].light[2] = 0x80;
    gFieldMap.objects[i].shadowColor = 0x40;
    gFieldMap.objects[i].character = gFieldMap.objects[i].speaker = -1;
    for (j = 0; j < 8; j++) {
        gFieldMap.objects[i].scripts[j].wait = gFieldMap.objects[i].scripts[j].callState = gFieldMap.objects[i].scripts[j].awaited = gFieldMap.objects[i].scripts[j].keepAngle = 0;
        gFieldMap.objects[i].scripts[j].priority = 0xF;
        gFieldMap.objects[i].scripts[j].left = -1;
        gFieldMap.objects[i].scripts[j].pc = 0xFFFF;
        gFieldMap.objects[i].scripts[j].entry = 0xFF;
        gFieldMap.objects[i].scripts[j].calledSlot = 0;
    }
    gFieldMap.objects[i].actor = 0;
    gFieldMap.objects[i].actor2 = 0;
    gFieldMap.objects[i].windowX = gFieldMap.objects[i].windowY = gFieldMap.objects[i].windowColumns = gFieldMap.objects[i].windowRows = gFieldMap.objects[i].windowFlags = gFieldMap.objects[i].holder = 0;
    gFieldMap.objects[i].strollTime = (rand() & 0x1F) + 0x20;
    objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
}

/* Memory for the objects of the area. */
void objectsAlloc(void) {
    s32 i;

    gFieldMap.objects = memAlloc(gFieldMap.nobjects * sizeof(FieldObject), 0, 2);
    gFieldMap.floors = memAlloc(gFieldMap.nobjects * sizeof(ObjectFloor), 0, 2);
    for (i = 0; i < gFieldMap.nobjects; i++) {
        objectReset(i, 0);
        objectToFloor(i, 0);
    }
}

/* Work out the corners of an object that is a box, turned by its angle. */
void objectBoxCorners(s32 object, s32 width, s32 length, s32 angle) {
    SVECTOR v[8];
    VECTOR r;
    MATRIX m;
    s32 flg, i, x, z;

    v[0].vx = 0;
    v[0].vy = angle + 0x400;
    v[0].vz = 0;
    RotMatrix_gte(&v[0], &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    v[0].vx = -width;
    v[0].vy = 0;
    v[0].vz = length;
    v[1].vx = width;
    v[1].vy = 0;
    v[1].vz = length;
    v[2].vx = width;
    v[2].vy = 0;
    v[2].vz = -length;
    v[3].vx = -width;
    v[3].vy = 0;
    v[3].vz = -length;
    width += 0x20;
    length += 0x20;
    v[4].vx = -width;
    v[4].vy = 0;
    v[4].vz = length;
    v[5].vx = width;
    v[5].vy = 0;
    v[5].vz = length;
    v[6].vx = width;
    v[6].vy = 0;
    v[6].vz = -length;
    v[7].vx = -width;
    v[7].vy = 0;
    v[7].vz = -length;
    x = (gFieldMap.objects[object].x.w + gFieldMap.objects[object].move.vx) >> 16;
    z = (gFieldMap.objects[object].z.w + gFieldMap.objects[object].move.vz) >> 16;
    for (i = 0; i < 8; i++) {
        gte_ldv0(&v[i]);
        gte_rt();
        gte_stlvnl(&r);
        gte_stflg(&flg);
        r.vx += x;
        r.vz += z;
        gFieldMap.objects[object].corners[i] = (r.vz << 16) + r.vx;
    }
}

/* Height of the first floor at x, z that is not below y. */
s32 floorHeightAbove(s32 x, s32 z, s32 y, VECTOR *normal) {
    SVECTOR point;

    floorFind(x, z, &point, normal, y, 1);
    return point.vy;
}

/* Height of floor n at x, z. */
s32 floorHeight(s32 x, s32 z, s32 n) {
    SVECTOR point;
    VECTOR normal;

    floorFind(x, z, &point, &normal, n, 0);
    return point.vy;
}

/* Find the floor triangle under actor n; returns its height. */
s32 objectFindFloor(s32 object, s32 n) {
    SVECTOR point;

    gFieldMap.objects[object].triangle = floorFind((gFieldMap.objects[object].x.w + gFieldMap.objects[object].move.vx) >> 16, (gFieldMap.objects[object].z.w + gFieldMap.objects[object].move.vz) >> 16, &point, &gFieldMap.objects[object].normal, n, 0);
    if (gFieldMap.objects[object].triangle == -1) {
        gFieldMap.objects[object].triangle = gFieldMap.objects[object].normal.vx = gFieldMap.objects[object].normal.vz = 0;
        gFieldMap.objects[object].normal.vy = 0x1000;
        gFieldMap.objects[object].flags |= 0x40000;
    } else {
        gFieldMap.objects[object].flags &= ~0x40000;
    }
    gFieldMap.objects[object].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[object].triangle].ground];
    return point.vy << 16;
}

/* Put an object on the floor. */
void objectToFloor(s32 object, s32 n) {
    gMapObjects[object].y.w = objectFindFloor(object, n);
}

/* Free all objects. */
void objectsFree(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x4000)) {
            if ((gFieldMap.objects[i].state.w >> 12) & 1) {
                actorClearMoreMotions(gFieldMap.objects[i].actor);
            }
            actorFree(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                if ((gFieldMap.objects[i].state.w >> 12) & 1) {
                    actorClearMoreMotions(gFieldMap.objects[i].actor2);
                }
                actorFree(gFieldMap.objects[i].actor2);
            }
            if ((gFieldMap.objects[i].state.w >> 12) & 1) {
                memFree(gFieldMap.objects[i].motionFile);
            }
        }
    }
    memFree(gFieldMap.objects);
    memFree(gFieldMap.floors);
}

/* Speed to turn from one angle to another in some frames. -1: it is less than 28 degrees. */
s32 objectTurnSpeed(s32 from, s32 to, s32 frames, s16 *speed) {
    s32 d;
    s32 t = (from - to) & 0xFFF;

    if (t < 0x800) {
        d = t;
    } else {
        d = (to - from) & 0xFFF;
    }
    *speed = d / frames;
    if (d < 0x140) {
        return -1;
    }
    return 1;
}

/* Turn an angle by one step the shorter way. */
s32 turnStep(s32 from, s32 to, s32 step) {
    if (((from - to) & 0xFFF) < 0x800) {
        from -= step;
        if (((from - to) & 0xFFF) >= 0x800) {
            from = to;
        }
    } else {
        from += step;
        if (((from - to) & 0xFFF) < 0x801) {
            from = to;
        }
    }
    return from & 0xFFF;
}

/* Go one step from a number towards another. */
s32 numberStep(s32 from, s32 to, s32 step) {
    if (from == to) {
        return from;
    }
    if (from < to) {
        from += step;
        if (to < from) {
            from = to;
        }
    } else {
        from -= step;
        if (from < to) {
            from = to;
        }
    }
    return from;
}

/* Draw the shadows, as they lie on the floor. They vanish on water and ladders. */
void shadowsDraw(u32 *ot) {
    VECTOR nx, nz, up, tv;
    MATRIX m, m2;
    s32 otz, z, i;
    FieldObject *c, *e;
    ObjectFloor *q;

    up.vx = 0;
    up.vy = 0;
    up.vz = 0x1000;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        c = (FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */;
        if (!(c->flags & 0x10C420)) {
            e = &gFieldMap.objects[i];
            q = &gFieldMap.floors[i];
            if (!(c->ground & 0x6E000)) {
                c->shadowColor = numberStep(c->shadowColor, (c->r + c->g + c->b) / 6, 4);
            } else {
                c->shadowColor = numberStep(c->shadowColor, 0, 4);
            }
            gFieldMap.floors[i].shadow.poly[gBufferIndex].r0 = gFieldMap.floors[i].shadow.poly[gBufferIndex].g0 = gFieldMap.floors[i].shadow.poly[gBufferIndex].b0 = e->shadowColor;
            gte_ldopv1(&up);
            gte_ldopv2(&e->normal);
            gte_op12();
            gte_stlvnl(&tv);
            VectorNormal(&tv, &nz);
            gte_ldopv1(&nz);
            gte_ldopv2(&e->normal);
            gte_op12();
            gte_stlvnl(&tv);
            VectorNormal(&tv, &nx);
            m.m[0][0] = nz.vx;
            m.m[0][1] = nz.vy;
            m.m[0][2] = nz.vz;
            m.m[1][0] = e->normal.vx;
            m.m[1][1] = e->normal.vy;
            m.m[1][2] = e->normal.vz;
            m.m[2][0] = nx.vx;
            m.m[2][1] = nx.vy;
            m.m[2][2] = nx.vz;
            m.t[0] = e->x.h.hi;
            m.t[1] = e->shadowY;
            m.t[2] = e->z.h.hi;
            gte_SetRotMatrix(&gFieldCamera);
            gte_ldclmv(&m.m[0][0]);
            gte_rtir();
            gte_stclmv(&m2.m[0][0]);
            gte_ldclmv(&m.m[0][1]);
            gte_rtir();
            gte_stclmv(&m2.m[0][1]);
            gte_ldclmv(&m.m[0][2]);
            gte_rtir();
            gte_stclmv(&m2.m[0][2]);
            gte_SetTransMatrix(&gFieldCamera);
            gte_ldlv0(&m.t[0]);
            gte_rt();
            gte_stlvnl(&m2.t[0]);
            ScaleMatrix(&m2, &gFieldMap.objects[i].scale);
            gte_SetRotMatrix(&m2);
            gte_SetTransMatrix(&m2);
            gte_ldv3(&q->shadow.v[0], &q->shadow.v[1], &q->shadow.v[2]);
            gte_rtpt();
            gte_ldv0(&q->shadow.v[3]);
            gte_stsxy3(&q->shadow.poly[gBufferIndex].x0, &q->shadow.poly[gBufferIndex].x1, &q->shadow.poly[gBufferIndex].x2);
            gte_stszotz(&otz);
            gte_rtps();
            gte_stsxy(&q->shadow.poly[gBufferIndex].x3);
            otz >>= gDepthShift;
            if (!gDevView) {
                ((OT_TAG *)&q->shadow.poly[gBufferIndex])->addr = ((OT_TAG *)(gFieldMap.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr;
                ((OT_TAG *)(gFieldMap.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr = (u32)&q->shadow.poly[gBufferIndex];
            }
        } else {
            c->shadowColor = 0;
        }
    }
}

/* For the developers: the frame around an object. */
void dbgObjectFrame(s16 x0, s16 x1, s32 y0, s32 y1) {
    TilePair *r;
    s32 a = x0 + gLayerScroll[0];
    s32 b = x1 + gLayerScroll[0];
    s32 c = (y0 >> 16) + gLayerScroll[1];
    s32 d = (y1 >> 16) + gLayerScroll[1];
    s32 w;

    if (a < b) {
        r = &gDevFrameTiles;
        w = b - a;
        r->p[0].x0 = a;
        r->p[0].w = w;
        r->p[1].x0 = a;
    } else {
        r = &gDevFrameTiles;
        w = a - b;
        r->p[0].x0 = b;
        r->p[0].w = w;
        r->p[1].x0 = b;
    }
    r->p[1].w = w;
    if (c < d) {
        r = &gDevFrameTiles;
        w = d - c;
        r->p[0].y0 = c;
        r->p[0].h = w;
        r->p[1].y0 = c;
        r->p[1].h = w;
    } else {
        r = &gDevFrameTiles;
        w = c - d;
        r->p[0].y0 = d;
        r->p[0].h = w;
        r->p[1].y0 = d;
        r->p[1].h = w;
    }
}

/* Set a vector to 0. */
void svectorClear(SVECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

/* The same for a long one. */
void vectorClear(VECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

/* Which objects are on the screen (the others are not drawn), and the light that the floor gives them. */
void objectsCheckVisible(void) {
    MATRIX m2, m;
    SVECTOR v[4];
    SVECTOR s;
    DVECTOR xy[4];
    s32 i, x0, x1;

    svectorClear(&v[0]);
    svectorClear(&v[1]);
    svectorClear(&v[2]);
    svectorClear(&v[3]);
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gFieldMap.objects[i].flags &= 0xFFFF7FFF;
        if (gFieldMap.objects[i].flags & 0x4020) {
            continue;
        }
        if ((gFieldMap.objects[i].state.bit.alwaysDrawn != 1 && gFirstFrames == 0) || ((gFieldMap.objects[i].state.w >> 24) & 1)) {
            m.t[0] = gFieldMap.objects[i].x.h.hi;
            m.t[1] = gFieldMap.objects[i].y.h.hi + gFieldMap.objects[i].dy;
            m.t[2] = gFieldMap.objects[i].z.h.hi;
            s.vx = gFieldMap.objects[i].rot.vx;
            s.vy = 0;
            s.vz = gFieldMap.objects[i].rot.vz;
            RotMatrix_gte(&s, &m);
            ScaleMatrix(&m, &gFieldMap.objects[i].scale);
            gte_SetRotMatrix(&gFieldCamera);
            gte_ldclmv(&m.m[0][0]);
            gte_rtir();
            gte_stclmv(&m2.m[0][0]);
            gte_ldclmv(&m.m[0][1]);
            gte_rtir();
            gte_stclmv(&m2.m[0][1]);
            gte_ldclmv(&m.m[0][2]);
            gte_rtir();
            gte_stclmv(&m2.m[0][2]);
            gte_SetTransMatrix(&gFieldCamera);
            gte_ldlv0(&m.t[0]);
            gte_rt();
            gte_stlvnl(&m2.t[0]);
            gte_SetRotMatrix(&m2);
            gte_SetTransMatrix(&m2);
            v[0].vx = v[2].vz = -(gFieldMap.objects[i].modelWidth / 2);
            v[1].vx = v[3].vz = gFieldMap.objects[i].modelWidth / 2;
            v[3].vy = -gFieldMap.objects[i].modelHeight;
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3(&xy[0], &xy[1], &xy[2]);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&xy[3]);
            if (gDevMachine && gDevFramedObject == i) {
                ((void (*)(s32, s32, s32, s32))dbgObjectFrame)(/* FAKE: declared like this here */ *(s32 *)&xy[0], *(s32 *)&xy[1], *(s32 *)&xy[2], *(s32 *)&xy[3]);
            }
            x0 = xy[0].vx;
            x1 = xy[1].vx;
            gFieldMap.objects[i].screenX = (x0 + gLayerScroll[0] + (x1 + gLayerScroll[0])) / 2;
            if (x0 + gLayerScroll[0] > 320 || x1 + gLayerScroll[0] < 0 || xy[2].vy + gLayerScroll[1] < 0 || xy[3].vy + gLayerScroll[1] > 224) {
                goto hide;
            }
        }
        gFieldMap.objects[i].color[0] = numberStep(gFieldMap.objects[i].color[0], gFieldMap.objects[i].light[0], 16);
        gFieldMap.objects[i].color[1] = numberStep(gFieldMap.objects[i].color[1], gFieldMap.objects[i].light[1], 16);
        gFieldMap.objects[i].color[2] = numberStep(gFieldMap.objects[i].color[2], gFieldMap.objects[i].light[2], 16);
        if ((s32)gFieldMap.objects[i].state.w < 0) {
            gFieldMap.objects[i].light[0] = gFieldMap.objects[i].light[1] = gFieldMap.objects[i].light[2] = 128;
        } else {
            gFieldMap.objects[i].light[0] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].r;
            gFieldMap.objects[i].light[1] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].g;
            gFieldMap.objects[i].light[2] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].b;
        }
        gFieldMap.objects[i].actor->color.r = (gFieldMap.objects[i].color[0] * gFieldMap.objects[i].r) / 128;
        gFieldMap.objects[i].actor->color.g = (gFieldMap.objects[i].color[1] * gFieldMap.objects[i].g) / 128;
        gFieldMap.objects[i].actor->color.b = (gFieldMap.objects[i].color[2] * gFieldMap.objects[i].b) / 128;
        continue;
    hide:
        if (!(gFieldMap.objects[i].flags & 0x400000) && !(gFieldMap.objects[i].state.b[3] & 1)) {
            gFieldMap.objects[i].flags |= 0x8000;
        }
    }
    gVisibleChecks++;
}

/* Per frame: work out the motions; not of what is in a hand. */
void objectsBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x83C020)) {
            actorBoneMatrices(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorBoneMatrices(gFieldMap.objects[i].actor2);
            }
        }
    }
}

/* ... of what is in a hand. */
void objectsHeldBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        s32 f = gFieldMap.objects[i].flags;

        if (!(f & 0x3C020)) {
            if (f & 0x800000) {
                actorBoneMatrices(gFieldMap.objects[i].actor);
                if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                    actorBoneMatrices(gFieldMap.objects[i].actor2);
                }
            }
        }
    }
}

/* ... and the bones. */
void objectsWorldBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x81C020)) {
            gParentMatrix = (MATRIX *)&gFieldMap.objects[i];
            actorWorldMatrices(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorWorldMatrices(gFieldMap.objects[i].actor2);
            }
        }
    }
}

/* ... of what is in a hand. */
void objectsHeldWorldBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        s32 f = gFieldMap.objects[i].flags;

        if (!(f & 0x1C020)) {
            if (f & 0x800000) {
                gParentMatrix = (MATRIX *)&gFieldMap.objects[i];
                actorWorldMatrices(gFieldMap.objects[i].actor);
                if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                    actorWorldMatrices(gFieldMap.objects[i].actor2);
                }
            }
        }
    }
}

/* Put things into the hands that hold them. */
void objectsPutInHands(void) {
    MATRIX m, m2;
    VECTOR v;
    SVECTOR s, *ps;
    MATRIX *pm;
    s32 i, t0, t1, t2;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0x1C020) {
            continue;
        }
        if (!(gFieldMap.objects[i].flags & 0x800000)) {
            continue;
        }
        RotMatrix_gte(&gFieldMap.objects[i].handRot, &m);
        actorGetPoint(gFieldMap.objects[gFieldMap.objects[i].holder].actor, gFieldMap.objects[i].bone, (s32 *)&ps, &pm);
        m.t[0] = ps->vx + gFieldMap.objects[i].handPos.vx;
        m.t[1] = ps->vy + gFieldMap.objects[i].handPos.vy;
        m.t[2] = ps->vz + gFieldMap.objects[i].handPos.vz;
        gte_SetRotMatrix(pm);
        gte_ldclmv(&m.m[0][0]);
        gte_rtir();
        gte_stclmv(&m2.m[0][0]);
        gte_ldclmv(&m.m[0][1]);
        gte_rtir();
        gte_stclmv(&m2.m[0][1]);
        gte_ldclmv(&m.m[0][2]);
        gte_rtir();
        gte_stclmv(&m2.m[0][2]);
        gte_SetTransMatrix(pm);
        gte_ldlv0(&m.t[0]);
        gte_rt();
        gte_stlvnl(&m2.t[0]);
        gFieldMap.objects[i].m = m2;
        v.vx = m2.t[0] << 12;
        v.vy = m2.t[1] << 12;
        v.vz = m2.t[2] << 12;
        svectorClear(&s);
        actorSetPos(gFieldMap.objects[i].actor, &v);
        actorSetRot(gFieldMap.objects[i].actor, &s);
        t0 = gFieldMap.objects[i].scale.vx << 3;
        s.vx = t0;
        t1 = gFieldMap.objects[i].scale.vy << 3;
        s.vy = t1;
        t2 = gFieldMap.objects[i].scale.vz << 3;
        s.vz = t2;
        gFieldMap.objects[i].actor->scale.vx = s.vx;
        gFieldMap.objects[i].actor->scale.vy = s.vy;
        gFieldMap.objects[i].actor->scale.vz = s.vz;
        if ((gFieldMap.objects[i].state.w >> 11) & 1) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = (gFieldMap.objects[i].surface - gFieldMap.objects[i].x.h.hi) << 12;
                break;
            case 16:
                v.vz = (gFieldMap.objects[i].surface - gFieldMap.objects[i].z.h.hi) << 12;
                break;
            case 8:
                v.vy = (gFieldMap.objects[i].surface - gFieldMap.objects[i].y.h.hi) << 12;
                break;
            }
            actorSetPos(gFieldMap.objects[i].actor2, &v);
            actorSetRot(gFieldMap.objects[i].actor2, &s);
            gFieldMap.objects[i].actor2->scale.vx = gFieldMap.objects[i].scale.vx;
            gFieldMap.objects[i].actor2->scale.vy = gFieldMap.objects[i].scale.vy;
            gFieldMap.objects[i].actor2->scale.vz = gFieldMap.objects[i].scale.vz;
        }
    }
}

/* Place all objects. Some lean with the floor, slowly. */
void objectsPlace(void) {
    MATRIX m2, m, m3;
    VECTOR v;
    SVECTOR s, s1;
    VECTOR up, a, cr;
    VECTOR vec[3];
    VECTOR cr2, nn;
    MATRIX m4;
    s32 i, j, k, r, best, idx;
    FieldObject *e;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        e = (FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */;
        if (e->flags & 0x81C020) {
            continue;
        }
        m3.t[0] = m3.t[1] = m3.t[2] = 0;
        m.t[0] = m.t[1] = m.t[2] = 0;
        m2.t[0] = m2.t[1] = m2.t[2] = 0;
        if (!e->state.bit.upright) {
            if (e->state.bit.leans == 1 || BIT_OF(gFieldBits, 7) == 1) {
                up.vx = 0;
                up.vy = 0;
                up.vz = 0x1000;
                gte_ldopv1(&up);
                gte_ldopv2(&e->normal);
                gte_op12();
                gte_stlvnl(&cr);
                VectorNormal(&cr, &a);
                gte_ldopv1(&a);
                gte_ldopv2(&e->normal);
                gte_op12();
                gte_stlvnl(&cr);
                VectorNormal(&cr, &up);
                m3.m[0][0] = a.vx;
                m3.m[0][1] = a.vy;
                m3.m[0][2] = a.vz;
                m3.m[1][0] = e->normal.vx;
                m3.m[1][1] = e->normal.vy;
                m3.m[1][2] = e->normal.vz;
                m3.m[2][0] = up.vx;
                m3.m[2][1] = up.vy;
                m3.m[2][2] = up.vz;
                MatrixNormal(&m3, &m);
                if (gFirstFrames == 0 && !gFieldMap.objects[i].state.bit.leanNow) {
                    for (j = 0; j < 3; j++) {
                        for (k = 0; k < 3; k++) {
                            m.m[j][k] = numberStep(gFieldMap.floors[i].lean.m[j][k], m.m[j][k], 0xAA);
                        }
                    }
                }
                {
                    FieldObject *f = (FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */;

                    f->state.bit.leanNow = 0;
                    gFieldMap.floors[i].lean = m;
                    for (j = 0; j < 3; j++) {
                        vec[j].vx = m.m[j][0];
                        vec[j].vy = m.m[j][1];
                        vec[j].vz = m.m[j][2];
                    }
                }
                best = -1;
                idx = -1;
                OuterProduct12(&vec[0], &vec[1], &cr2);
                r = VectorNormal(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 2;
                }
                OuterProduct12(&vec[1], &vec[2], &cr2);
                r = VectorNormal(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 0;
                }
                OuterProduct12(&vec[0], &vec[2], &cr2);
                if (VectorNormal(&cr2, &nn) > best) {
                    idx = 1;
                }
                switch (idx) {
                case 0:
                    m4.m[1][0] = vec[1].vx;
                    m4.m[1][1] = vec[1].vy;
                    m4.m[1][2] = vec[1].vz;
                    m4.m[2][0] = vec[2].vx;
                    m4.m[2][1] = vec[2].vy;
                    m4.m[2][2] = vec[2].vz;
                    MatrixNormal_1(&m4, &m);
                    break;
                case 1:
                    m4.m[0][0] = vec[0].vx;
                    m4.m[0][1] = vec[0].vy;
                    m4.m[0][2] = vec[0].vz;
                    m4.m[2][0] = vec[2].vx;
                    m4.m[2][1] = vec[2].vy;
                    m4.m[2][2] = vec[2].vz;
                    MatrixNormal_2(&m4, &m);
                    break;
                case 2:
                    m4.m[0][0] = vec[0].vx;
                    m4.m[0][1] = vec[0].vy;
                    m4.m[0][2] = vec[0].vz;
                    m4.m[1][0] = vec[1].vx;
                    m4.m[1][1] = vec[1].vy;
                    m4.m[1][2] = vec[1].vz;
                    MatrixNormal_0(&m4, &m);
                    break;
                }
                {
                    SVECTOR *p = &((FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */)->rot;

                    s.vx = p->vx;
                    s.vy = p->vy;
                    s.vz = p->vz;
                }
                s1.vx = 0;
                s1.vy = gFieldMap.objects[i].lookAngle - 0x800;
                s1.vz = 0;
                RotMatrix_gte(&s1, &m3);
                MulMatrix(&m, &m3);
            } else {
                {
                    SVECTOR *p = &((FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */)->rot;

                    s.vx = p->vx;
                    s.vy = p->vy;
                    s.vz = p->vz;
                }
                s1.vx = 0;
                s1.vy = gFieldMap.objects[i].lookAngle;
                s1.vz = 0;
                RotMatrix_gte(&s1, &m);
            }
        } else {
            svectorClear(&s);
            s1.vx = gFieldMap.objects[i].rot.vx;
            s1.vy = gFieldMap.objects[i].lookAngle;
            s1.vz = gFieldMap.objects[i].rot.vz;
            RotMatrix_gte(&s1, &m);
        }
        gFieldMap.objects[i].m = m;
        v.vx = gFieldMap.objects[i].x.w >> 4;
        v.vy = (gFieldMap.objects[i].y.w >> 4) + (gFieldMap.objects[i].dy << 12);
        v.vz = gFieldMap.objects[i].z.w >> 4;
        actorSetPos(gFieldMap.objects[i].actor, &v);
        actorSetRot(gFieldMap.objects[i].actor, &s);
        gFieldMap.objects[i].actor->scale.vx = gFieldMap.objects[i].scale.vx;
        gFieldMap.objects[i].actor->scale.vy = gFieldMap.objects[i].scale.vy;
        gFieldMap.objects[i].actor->scale.vz = gFieldMap.objects[i].scale.vz;
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = (gFieldMap.objects[i].surface - gFieldMap.objects[i].x.h.hi) << 12;
                break;
            case 16:
                v.vz = (gFieldMap.objects[i].surface - gFieldMap.objects[i].z.h.hi) << 12;
                break;
            case 8:
                v.vy = (gFieldMap.objects[i].surface - gFieldMap.objects[i].y.h.hi) << 12;
                break;
            }
            actorSetPos(gFieldMap.objects[i].actor2, &v);
            actorSetRot(gFieldMap.objects[i].actor2, &s);
            gFieldMap.objects[i].actor2->scale.vx = gFieldMap.objects[i].scale.vx;
            gFieldMap.objects[i].actor2->scale.vy = gFieldMap.objects[i].scale.vy;
            gFieldMap.objects[i].actor2->scale.vz = gFieldMap.objects[i].scale.vz;
        }
    }
}

/* Speed of the motions. On a ladder they stop, or run backwards, with the way up and down. */
void objectsMotionSpeed(void) {
    s32 i, v;
    s16 s;
    s32 w;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x1C020)) {
            if ((s32)gFieldMap.objects[i].ground & 0xC000) {
                if (gFieldMap.objects[i].climbY == gFieldMap.objects[i].y.h.hi) {
                    v = 0;
                } else {
                    if (gFieldMap.objects[i].y.h.hi < gFieldMap.objects[i].climbY) {
                        v = (gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                    } else {
                        v = -(gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                    }
                }
                w = gFieldMap.objects[i].y.h.hi;
                gFieldMap.objects[i].climbY = w;
            } else {
                if (!((gFieldMap.objects[i].state.w >> 10) & 1)) {
                    v = (gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                } else {
                    v = -(gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                }
            }
            s = v;
            actorSetMotionSpeed(gFieldMap.objects[i].actor, s);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorSetMotionSpeed(gFieldMap.objects[i].actor2, s);
            }
        }
    }
}

/* Number of the sound of a step: Poshul (0xC) and Starky (0x19) have steps of their own. */
s32 stepSoundNumber(s32 kind, s32 who, s32 n) {
    switch (kind) {
    case 0:
    case 1:
        if (who == 0xC) {
            return n + 0x12E;
        }
        if (who == 0x19) {
            return n + 0x1BB;
        }
        if (kind == 0) {
            return n + 0x102;
        }
        return n + 0x12A;
    case 2:
        return n + 0x12C;
    case 3:
        return n;
    case 4:
        return n + 2;
    }
    return 0;
}

/* Sound of a step, for the leader and those that are marked. The first argument of length3 is the place itself, not the distance to ear.vx: a mistake of the original. */
void stepSoundPlay(s32 step, s32 ground, s32 object) {
    s32 k, v, d, n, lo, hi;

    if (object == gField.leader || (gMapObjects[object].state.b[3] & 1)) {
        if (step & 0x30) {
            s32 t0 = (s16)gMapObjects[object].stepSounds[((step >> 4) - 1) & 1];

            if (t0 == 0xFF) {
                s32 t = gField.stepKind[ground & 3];

                if (t == 0xFF) {
                    return;
                }
                if (gMapObjects[object].character == -1) {
                    return;
                }
                k = stepSoundNumber(t, gMapObjects[object].character & 0x3F, step & 1);
            } else {
                k = t0;
            }
            v = ((gMapObjects[object].screenX * 0x6666) >> 16) + 0x40;
            if (v > 0xFF) {
                v = 0xFF;
            }
            if (v < 0) {
                v = 0;
            }
            d = length3(gMapObjects[object].x.h.hi, gField.ear.vy - gMapObjects[object].y.h.hi, gField.ear.vz - gMapObjects[object].z.h.hi);
            hi = gField.far;
            lo = gField.near;
            n = 0;
            if (hi >= d) {
                if (d < lo) {
                    n = 0x7F;
                } else {
                    s32 r = hi - lo;
                    s32 e = d - lo;

                    if (r == 0) {
                        r = 1;
                    }
                    n = (e * (0x800000 / r)) >> 16;
                    if (n >= 0x80) {
                        n = 0x7F;
                    }
                    n = 0x7F - n;
                }
            }
            n = (n * ((gFieldStepVolume << 16) / 128)) >> 16;
            fieldSoundPlay(k, 1 << ((gStepVoice & 1) + 6), v, n);
            gStepVoice++;
        }
    }
}

/* Draw all objects, with ripples or dust at their feet. */
void objectsDraw(u32 *ot) {
    VECTOR v;
    s32 i, j, k, a, b, f, m;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0x10C020) {
            continue;
        }
        if (gFieldMap.objects[i].ground & 0x60000) {
            gFieldMap.objects[i].actor->water = gField.water[((gFieldMap.objects[i].ground & 0x60000) >> 17) - 1];
            gFieldMap.objects[i].actor->waterDepth = gField.waterDepth;
            gFieldMap.objects[i].actor->waterColor.r = gField.waterColor.r;
            gFieldMap.objects[i].actor->waterColor.g = gField.waterColor.g;
            gFieldMap.objects[i].actor->waterColor.b = gField.waterColor.b;
            f = 1;
            a = 1;
            b = 1;
            if (!gFieldMap.objects[i].state.bit.noRipples) {
                if (gFieldMap.objects[i].motion == gFieldMap.objects[i].runMotion || gFieldMap.objects[i].motion == gFieldMap.objects[i].walkMotion) {
                    m = 3;
                } else {
                    m = 15;
                }
                if (gFieldMap.objects[i].actor->water - gFieldMap.objects[i].y.h.hi < -40) {
                    if (!(gFieldMap.objects[i].ripples & m)) {
                        groundParticleMake(gFieldMap.objects[i].x.h.hi, gFieldMap.objects[i].actor->water, gFieldMap.objects[i].z.h.hi, gFieldMap.objects[i].lookAngle, gRipples);
                    }
                } else {
                    k = gFieldMap.objects[i].actor->vars[1];
                    for (j = 0; j < 4; j++) {
                        if (k & 1) {
                            actorGetPointPos(gFieldMap.objects[i].actor, gFootBones[j], &v);
                            groundParticleMake(v.vx, gFieldMap.objects[i].y.h.hi, v.vz, gFieldMap.objects[i].lookAngle, gFootRipples);
                        }
                        k >>= 1;
                    }
                }
                gFieldMap.objects[i].ripples++;
            }
            if (gFieldMap.objects[i].state.bit.split) {
                actorSetFlags(gFieldMap.objects[i].actor2, 8);
            }
        } else {
            gFieldMap.objects[i].actor->waterDepth = 0;
            gFieldMap.objects[i].actor->water = 0;
            f = 0;
            if (gFieldMap.objects[i].state.bit.split) {
                gFieldMap.objects[i].actor2->waterDepth = 0;
                gFieldMap.objects[i].actor2->water = 0;
            }
            if (!gFieldMap.objects[i].state.bit.noDust) {
                k = gFieldMap.objects[i].actor->vars[1];
                for (j = 0; j < 4; j++) {
                    if (k & 1) {
                        actorGetPointPos(gFieldMap.objects[i].actor, gFootBones[j], &v);
                        groundParticleMake(v.vx, gFieldMap.objects[i].y.h.hi, v.vz, gFieldMap.objects[i].lookAngle, gFootDust);
                    }
                    k >>= 1;
                }
            }
            if (gFieldMap.objects[i].state.bit.split) {
                actorClearFlags(gFieldMap.objects[i].actor2, 8);
                actorClearFlags(gFieldMap.objects[i].actor2, 4);
                actorClearFlags(gFieldMap.objects[i].actor2, 16);
                actorSetFlags(gFieldMap.objects[i].actor2, gFieldMap.objects[i].surfaceAxis);
                a = 0;
                b = 3;
            } else {
                b = 0;
                a = 0;
            }
            if (gFieldMap.objects[i].state.bit.drawKind4) {
                a = 4;
            }
        }
        if (gFieldMap.objects[i].state.bit.drawKind5) {
            switch (gFieldMap.objects[i].state2.bit.blendHow) {
            case 2:
                actorSetFlags(gFieldMap.objects[i].actor, 0x40);
                break;
            case 3:
                actorSetFlags(gFieldMap.objects[i].actor, 0x20);
                break;
            }
            a = 5;
        }
        if (!(gFieldMap.objects[i].ground & 0xC000)) {
            stepSoundPlay(gFieldMap.objects[i].actor->vars[1], f, i);
        }
        gFieldMap.objects[i].actor->vars[1] = 0;
        if (gFieldMap.objects[i].state2.bit.actorFlag8) {
            actorSetFlags(gFieldMap.objects[i].actor, 0x100);
        }
        if (gDevView == 1 && (gFieldMap.objects[i].state2.bit.hidden == 1 || (gHeld2 & 0x40))) {
            continue;
        }
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        actorSetDraw(gFieldMap.objects[i].actor, (void *)gModelDrawKinds[a]);
        actorDraw(gFieldMap.objects[i].actor, ot + gFieldMap.objects[i].depth);
        if (gFieldMap.objects[i].state.bit.split && !gFieldMap.objects[i].state.bit.actor2Hidden) {
            gte_SetRotMatrix(gActorCamera);
            gte_SetTransMatrix(gActorCamera);
            actorSetDraw(gFieldMap.objects[i].actor2, (void *)gModelDrawKinds[b]);
            actorDraw(gFieldMap.objects[i].actor2, ot + gField.waterDepth + gFieldMap.objects[i].depth);
        }
    }
}

/* Motions that change into others. */
void objectsBlendMotions(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x1C020) && gFieldMap.objects[i].actor->scripts != 0) {
            gParentMatrix = (MATRIX *)&gFieldMap.objects[i];
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                scriptRun(gFieldMap.objects[i].actor2);
            }
            scriptRun(gFieldMap.objects[i].actor);
        }
    }
}

/* Advance the motions. */
void objectsAdvanceMotions(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x1C020)) {
            actorUpdateMotion(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorUpdateMotion(gFieldMap.objects[i].actor2);
            }
        }
    }
}

/* To save time only every other object gets new motions in a frame, if it neither walks nor runs. Now and then those that stand do their waiting motion. */
void objectsUpdateMotions(void) {
    s32 i, odd;

    odd = gObjectFrames & 1;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0xC020) {
            continue;
        }
        if ((i & 1) == odd || gFieldMap.objects[i].motion == gFieldMap.objects[i].walkMotion || gFieldMap.objects[i].motion == gFieldMap.objects[i].runMotion || gFieldMap.objects[i].actor->blendTime != 0) {
            gFieldMap.objects[i].flags &= ~0x20000;
        } else {
            gFieldMap.objects[i].flags |= 0x20000;
        }
        if (gFieldMap.objects[i].motion == gFieldMap.objects[i].pausedMotion) {
            gFieldMap.objects[i].actor->loop = 0;
            if (gFieldMap.objects[i].lastTime != gFieldMap.objects[i].actor->time) {
                gFieldMap.objects[i].lastTime = gFieldMap.objects[i].actor->time;
            } else if (gFieldMap.objects[i].wait) {
                gFieldMap.objects[i].flags |= 0x10000;
                gFieldMap.objects[i].wait--;
                goto skip;
            } else {
                gFieldMap.objects[i].wait = (rand() & 0x3F) + 0x40;
                gFieldMap.objects[i].actor->time = 0;
                gFieldMap.objects[i].lastTime = -1;
            }
        }
        gFieldMap.objects[i].flags &= ~0x10000;
    skip:
        if ((gFieldMap.objects[i].state2.w >> 9) & 1) {
            gFieldMap.objects[i].flags &= ~0x20000;
        }
    }
}

/* Per frame: move and draw all objects. */
void objectsFrame(u32 *a) {
    gActorCamera = &gFieldCamera;
    objectsCheckVisible();
    objectsUpdateMotions();
    objectsPlace();
    objectsMotionSpeed();
    objectsBlendMotions();
    objectsAdvanceMotions();
    objectsBones();
    objectsWorldBones();
    objectsPutInHands();
    objectsHeldBones();
    objectsHeldWorldBones();
    allocVertexBuffer(0x800, 0);
    objectsDraw(a);
    freeVertexBuffer();
    gObjectFrames++;
}

/* -1: the object would be inside a box. */
s32 objectHitsBox(s32 a) {
    s32 t, i, xy, x, z;

    x = (gFieldMap.objects[a].x.w + gFieldMap.objects[a].move.vx) >> 16;
    z = (gFieldMap.objects[a].z.w + gFieldMap.objects[a].move.vz) >> 16;
    xy = (z << 16) + x;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x400050) && i != a && (gFieldMap.objects[i].flags & 0x200)) {
            gte_ldsxy3(gFieldMap.objects[i].corners[0], gFieldMap.objects[i].corners[1], xy);
            gte_nclip();
            gte_stopz(&t);
            gte_ldsxy0(gFieldMap.objects[i].corners[1]);
            gte_ldsxy1(gFieldMap.objects[i].corners[2]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            gte_ldsxy0(gFieldMap.objects[i].corners[2]);
            gte_ldsxy1(gFieldMap.objects[i].corners[3]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            gte_ldsxy0(gFieldMap.objects[i].corners[3]);
            gte_ldsxy1(gFieldMap.objects[i].corners[0]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            if (t <= 0) {
                return -1;
            }
        }
    }
    return 0;
}

/* Per frame: move everything. Running is 2.5 times as fast as walking. Whoever stands in the way of the leader is an obstacle; some are pushed, some let the leader through after 64 frames. */
void objectsMove(void) {
    VECTOR d, d2;
    VECTOR unused[2]; /* FAKE: unused stack slot */
    VECTOR v;
    s32 op, i, p, x, z, y, y2, xz, n, a0, a1, b, ang, s0;
    u32 fl;

    gTouchedBox2 = -1;
    gTouchedBox1 = -1;
    gTouched1 = -1;
    gTouched3 = -1;
    gTouched2 = -1;
    p = gField.leader;
    n = gFieldMap.nobjects;
    for (i = 0; i < n; i++) {
        gFieldMap.objects[i].nextTriangle = gFieldMap.objects[i].triangle;
        if (gFieldMap.objects[i].flags & 0x50) {
            continue;
        }
        a0 = gFieldMap.objects[i].ground;
        ang = gFieldMap.objects[i].walkAngle;
        if ((a0 & 0x800) && !gFieldMap.objects[i].state.bit.toTrail && !(i == p && gField.bits.bit.leaderHeld == 1) && (!(gFieldMap.objects[i].flags & 0x40) || gFieldMap.objects[i].state.bit.groundInAir)) {
            a1 = a0 & 0x700;
            a1 <<= 1;
            b = a1 & 0xFFF;
            s0 = gField.carrySpeed * 12;
            gFieldMap.objects[i].move.vx += rcos(b) * s0;
            gFieldMap.objects[i].move.vz -= rsin(b) * s0;
            ang = a1;
            if (!(gFieldMap.objects[i].walkAngle & 0x8000)) {
                if (!gFieldMap.objects[i].state.bit.running) {
                    s0 = gFieldMap.objects[i].speed;
                } else {
                    s0 = gFieldMap.objects[i].speed * 2 + (gFieldMap.objects[i].speed >> 1);
                }
                gFieldMap.objects[i].move.vx += rcos(gFieldMap.objects[i].walkAngle & 0xFFF) * s0;
                gFieldMap.objects[i].move.vz -= rsin(gFieldMap.objects[i].walkAngle & 0xFFF) * s0;
                gFieldMap.objects[i].angle = gFieldMap.objects[i].walkAngle;
            }
        } else if (!(ang & 0x8000)) {
            a0 = ang & 0xFFF;
            if (!gFieldMap.objects[i].state.bit.running) {
                s0 = gFieldMap.objects[i].speed;
            } else {
                s0 = gFieldMap.objects[i].speed * 2 + (gFieldMap.objects[i].speed >> 1);
            }
            gFieldMap.objects[i].move.vx += rcos(a0) * s0;
            gFieldMap.objects[i].move.vz -= rsin(a0) * s0;
            gFieldMap.objects[i].angle = ang;
        } else {
            ang = gFieldMap.objects[i].angle;
        }
        if (gFieldMap.objects[i].ground & 0x1000) {
            gFieldMap.objects[i].move.vx >>= 1;
            gFieldMap.objects[i].move.vz >>= 1;
        }
        if (i == p) {
            VECTOR *q = &((FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */)->move;

            v.vx = q->vx;
            v.vy = q->vy;
            v.vz = q->vz;
        }
        if (gFieldMap.objects[i].move.vx != 0 || gFieldMap.objects[i].move.vy != 0 || gFieldMap.objects[i].move.vz != 0) {
            if (objectTryMove(&gFieldMap.objects[i], ang, i)) {
                vectorClear(&gFieldMap.objects[i].move);
            } else {
                gFieldMap.objects[i].state.bit.moved = 1;
            }
        }
        gFieldMap.objects[i].walkAngle |= 0x8000;
    }
    s0 = 0;
    y = (gFieldMap.objects[p].y.w + gFieldMap.objects[p].move.vy) >> 16;
    y2 = (y - gFieldMap.objects[p].height) << 16;
    x = (gFieldMap.objects[p].x.w + gFieldMap.objects[p].move.vx) >> 16;
    z = (gFieldMap.objects[p].z.w + gFieldMap.objects[p].move.vz) >> 16;
    xz = (z << 16) + x;
    for (i = 0; i < n; i++) {
        if (i == p) {
            continue;
        }
        fl = gFieldMap.objects[i].flags;
        if (fl & 0x10) {
            goto move;
        }
        if (!(fl & 0x100)) {
            goto move;
        }
        if (gFieldMap.objects[i].y.w >= y2 && (gFieldMap.objects[i].y.w >> 16) - gFieldMap.objects[i].height <= y) {
            if (!(fl & 0x200)) {
                d.vx = ((gFieldMap.objects[i].x.w + gFieldMap.objects[i].move.vx) >> 16) - x;
                d.vz = ((gFieldMap.objects[i].z.w + gFieldMap.objects[i].move.vz) >> 16) - z;
                d.vy = gFieldMap.objects[i].radius + gFieldMap.objects[gField.leader].radius;
                gte_ldlvl(&d);
                gte_sqr0();
                gte_stlvnl(&d2);
                if (d2.vx + d2.vz < d2.vy) {
                    if (!gFieldMap.objects[i].state.bit.pushable || gFieldMap.objects[i].bumped < 0x40) {
                        s0++;
                    }
                    gTouched3 = i;
                    goto hit;
                }
            } else {
                if (((gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF) != (gFieldMap.objects[i].angle & 0xFFF) || gFieldMap.objects[i].state.bit.moved) {
                    objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
                }
                gte_ldsxy3(gFieldMap.objects[i].corners[0], gFieldMap.objects[i].corners[1], xz);
                gte_nclip();
                gte_stopz(&op);
                gte_ldsxy0(gFieldMap.objects[i].corners[1]);
                gte_ldsxy1(gFieldMap.objects[i].corners[2]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                gte_ldsxy0(gFieldMap.objects[i].corners[2]);
                gte_ldsxy1(gFieldMap.objects[i].corners[3]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                gte_ldsxy0(gFieldMap.objects[i].corners[3]);
                gte_ldsxy1(gFieldMap.objects[i].corners[0]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                if (op > 0) {
                    goto move;
                }
                gTouchedBox1 = i;
                if (!gFieldMap.objects[i].state.bit.pushable || gFieldMap.objects[i].bumped < 0x40) {
                    s0++;
                }
                goto hit;
            }
        }
    move:
        gFieldMap.objects[i].bumped = 0;
        gFieldMap.objects[i].triangle = gFieldMap.objects[i].nextTriangle;
        gFieldMap.objects[i].x.w += gFieldMap.objects[i].move.vx;
        gFieldMap.objects[i].z.w += gFieldMap.objects[i].move.vz;
        gFieldMap.objects[i].y.w += gFieldMap.objects[i].move.vy;
        if ((fl & 0xC0) != 0x40) {
            gFieldMap.objects[i].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[i].triangle].ground];
        } else if (gFieldMap.objects[i].state.bit.groundInAir) {
            gFieldMap.objects[i].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[i].triangle].ground];
        } else {
            gFieldMap.objects[i].ground = 0;
        }
        vectorClear(&gFieldMap.objects[i].move);
        continue;
    hit:
        gFieldMap.objects[i].bumped++;
        gFieldMap.objects[i].flags |= 0x80000;
        if (gFieldMap.objects[i].flags & 0x2000) {
            gFieldMap.objects[i].move.vx = v.vx;
            gFieldMap.objects[i].move.vy = v.vy;
            gFieldMap.objects[i].move.vz = v.vz;
            if (objectHitsBox(i)) {
                vectorClear(&gFieldMap.objects[i].move);
            }
        } else {
            vectorClear(&gFieldMap.objects[i].move);
        }
    }
    if (s0 == 0) {
        gFieldMap.objects[p].triangle = gFieldMap.objects[p].nextTriangle;
        gFieldMap.objects[p].x.w += gFieldMap.objects[p].move.vx;
        gFieldMap.objects[p].z.w += gFieldMap.objects[p].move.vz;
        gFieldMap.objects[p].y.w += gFieldMap.objects[p].move.vy;
        gFieldMap.objects[p].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[p].nextTriangle].ground];
    }
    vectorClear(&gFieldMap.objects[p].move);
}

/* Per frame: turn every character towards its goal and pick its animation. */
void objectsTurn(void) {
    s32 i, r, turned, dir;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        turned = 0;
        if (!(gFieldMap.objects[i].flags & 0x10)) {
            if (gFieldMap.objects[i].ground & 0xC000) {
                gFieldMap.objects[i].angle = ratan2(-gFieldMap.objects[i].normal.vz, gFieldMap.objects[i].normal.vx);
            }
            if ((gFieldMap.objects[i].flags & 0x200) && (((gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF) != (gFieldMap.objects[i].angle & 0xFFF) || gFieldMap.objects[i].state.bit.moved)) {
                turned = 1;
            }
            if (!(gFieldMap.objects[i].flags & 0x4000)) {
                gFieldMap.objects[i].state2.bit.newMotion |= gFieldMap.objects[i].actor->vars[0];
                if (gFieldMap.objects[i].state.bit.turns == 1) {
                    if (gFieldMap.objects[i].state.bit.turnStart == 1) {
                        gFieldMap.objects[i].state2.bit.newMotion = 1;
                        if (!gFieldMap.objects[i].state.bit.turning) {
                            gFieldMap.objects[i].oldTurnSpeed = gFieldMap.objects[i].turnSpeed;
                        }
                        r = objectTurnSpeed(gFieldMap.objects[i].lookAngle + 0x400, gFieldMap.objects[i].angle, 0x30, &gFieldMap.objects[i].turnSpeed);
                        if (gFieldMap.objects[i].turnSpeed == 0) {
                            gFieldMap.objects[i].state.bit.turnStart = 0;
                            gFieldMap.objects[i].lookAngle = gFieldMap.objects[i].angle - 0x400;
                            goto back;
                        } else {
                            if (r != -1) {
                                dir = gFieldMap.objects[i].angle - 0x400;
                                if (((gFieldMap.objects[i].lookAngle - dir) & 0xFFF) < 0x800) {
                                    gFieldMap.objects[i].motion = gFieldMap.objects[i].turnMotionB;
                                } else {
                                    gFieldMap.objects[i].motion = gFieldMap.objects[i].turnMotionA;
                                }
                                gFieldMap.objects[i].state2.bit.newMotion = 1;
                                gFieldMap.objects[i].lastMotion = -1;
                            }
                            gFieldMap.objects[i].state.bit.turnStart = 0;
                            gFieldMap.objects[i].state.bit.turning = 1;
                        }
                    } else if (gFieldMap.objects[i].state.bit.turning == 1) {
                        if (((gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF) == (gFieldMap.objects[i].angle & 0xFFF)) {
                        back:
                            gFieldMap.objects[i].state.bit.turnStart = 0;
                            gFieldMap.objects[i].turnSpeed = gFieldMap.objects[i].oldTurnSpeed;
                            gFieldMap.objects[i].state.bit.turning = 0;
                        }
                    }
                } else if (gFieldMap.objects[i].state.bit.turning == 1) {
                    gFieldMap.objects[i].turnSpeed = gFieldMap.objects[i].oldTurnSpeed;
                    gFieldMap.objects[i].state.bit.turning = 0;
                    gFieldMap.objects[i].state.bit.turnStart = 0;
                }
                if (gFieldMap.objects[i].ground & 0xC000) {
                    if (gFieldMap.objects[i].ground & 0x8000) {
                        gFieldMap.objects[i].motion = gFieldMap.objects[i].climbMotionB;
                    } else {
                        gFieldMap.objects[i].motion = gFieldMap.objects[i].climbMotionA;
                    }
                    if (gFieldMap.objects[i].motion != gFieldMap.objects[i].lastMotion) {
                        gFieldMap.objects[i].state2.bit.newMotion = 1;
                    }
                }
                if (gFieldMap.objects[i].motion != gFieldMap.objects[i].lastMotion && (gFieldMap.objects[i].motion != gFieldMap.objects[i].standMotion || gFieldMap.objects[i].actor->blendTime == 0)) {
                    if (gFieldMap.objects[i].actor->scripts == 0) {
                        actorStartMotion(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0x20);
                    } else {
                        scriptStart(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    }
                    if (gFieldMap.objects[i].state.bit.split) {
                        if (gFieldMap.objects[i].actor2->scripts == 0) {
                            actorStartMotion(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0x20);
                        } else {
                            scriptStart(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                        }
                    }
                    gFieldMap.objects[i].lastMotion = gFieldMap.objects[i].motion;
                }
            } else {
                gFieldMap.objects[i].state2.bit.newMotion = 1;
            }
            if (gFirstFrames == 0) {
                if (gFieldMap.objects[i].turnSpeed) {
                    gFieldMap.objects[i].lookAngle = turnStep(gFieldMap.objects[i].lookAngle + 0x400, gFieldMap.objects[i].angle, gFieldMap.objects[i].turnSpeed * gFrames) - 0x400;
                }
            } else if (gFieldMap.objects[i].turnSpeed) {
                gFieldMap.objects[i].lookAngle = gFieldMap.objects[i].angle - 0x400;
            }
            if (turned) {
                objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
            }
        }
    }
}

/* What the leader touches or talks to: starts its script. To talk, the leader must look at it. */
void leaderTouch(s32 n) {
    VECTOR d, d2, r, r2;
    s32 op, ra, rb, y, y2, x, z, t, xz, i, j, k, st, dist, ang;

    y = gFieldMap.objects[n].y.h.hi;
    y2 = y - gFieldMap.objects[n].height;
    ra = gFieldMap.objects[n].radius + 0x10;
    rb = gFieldMap.objects[n].radius + 0x30;
    z = gFieldMap.objects[n].z.h.hi;
    x = gFieldMap.objects[n].x.h.hi;
    xz = (z << 16) + x;
    t = windowWaitsForPlayer();
    st = 0;
    for (i = 1; i < gFieldMap.nobjects; i++) {
        k = 0xFF;
        if (!(gFieldMap.objects[i].flags & 0x400012) && gFieldMap.objects[i].y.h.hi >= y2 && gFieldMap.objects[i].y.h.hi - gFieldMap.objects[i].height <= y) {
            if (!(gFieldMap.objects[i].flags & 0x200)) {
                d.vx = gFieldMap.objects[i].x.h.hi - x;
                d.vz = gFieldMap.objects[i].z.h.hi - z;
                gte_ldlvl(&d);
                gte_sqr0();
                gte_stlvnl(&d2);
                r.vx = ra + gFieldMap.objects[i].radius;
                r.vz = rb + gFieldMap.objects[i].radius;
                dist = d2.vx + d2.vz;
                gte_ldlvl(&r);
                gte_sqr0();
                gte_stlvnl(&r2);
                if (dist < r2.vz && gFieldMap.objects[i].state.bit.takesKeyItem == 1 && gKeyItemUsed == 1) {
                    k = 4;
                    st = 2;
                } else {
                    if (dist < r2.vz) {
                        gTouched1 = i;
                    }
                    if (dist < r2.vx) {
                        gTouched2 = i;
                    }
                    if (dist < r2.vz && (gJustPressed & 0x20) && !((gFieldBits >> 1) & 1) && !(gFieldMap.objects[i].flags & 8)) {
                        if (t == 0) {
                            ang = -ratan2(d.vz, d.vx);
                            ang = ((gFieldMap.objects[n].angle & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                            if (ang >= 0x545 && ang < 0xABC) {
                                gJustPressed = 0;
                                k = 2;
                                st = 3;
                            }
                        }
                    } else if (dist < r2.vx) {
                        if (!(gFieldMap.objects[i].flags & 4)) {
                            k = 3;
                            st = 4;
                        }
                    }
                }
            } else {
                gte_ldsxy3(gFieldMap.objects[i].outer[0], gFieldMap.objects[i].outer[1], xz);
                gte_nclip();
                gte_stopz(&op);
                if (op <= 0) {
                    gte_ldsxy3(gFieldMap.objects[i].outer[1], gFieldMap.objects[i].outer[2], xz);
                    gte_nclip();
                    gte_stopz(&op);
                    if (op <= 0) {
                        gte_ldsxy3(gFieldMap.objects[i].outer[2], gFieldMap.objects[i].outer[3], xz);
                        gte_nclip();
                        gte_stopz(&op);
                        if (op <= 0) {
                            gte_ldsxy3(gFieldMap.objects[i].outer[3], gFieldMap.objects[i].outer[0], xz);
                            gte_nclip();
                            gte_stopz(&op);
                            if (op <= 0) {
                                gTouchedBox2 = i;
                                if (gFieldMap.objects[i].state.bit.takesKeyItem == 1 && gKeyItemUsed == 1) {
                                    k = 4;
                                    st = 2;
                                } else if ((gJustPressed & 0x20) && !((gFieldBits >> 1) & 1) && !(gFieldMap.objects[i].flags & 8)) {
                                    if (t == 0) {
                                        if (!(gFieldMap.objects[i].flags & 0x1000)) {
                                            gJustPressed = 0;
                                            k = 2;
                                            st = 3;
                                        } else {
                                            d.vx = gFieldMap.objects[i].x.h.hi - x;
                                            d.vz = gFieldMap.objects[i].z.h.hi - z;
                                            ang = -ratan2(d.vz, d.vx);
                                            ang = ((gFieldMap.objects[n].angle & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                                            if (ang >= 0x545 && ang < 0xABC) {
                                                k = 2;
                                                st = 3;
                                            }
                                        }
                                    }
                                } else if (!(gFieldMap.objects[i].flags & 4)) {
                                    k = 3;
                                    st = 4;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (k != 0xFF) {
            for (j = 0; j < 8; j++) {
                if (gFieldMap.objects[i].scripts[j].entry == (k & 0xFF)) {
                    break;
                }
            }
            if (j == 8) {
                for (j = 0; j < 8; j++) {
                    if (gFieldMap.objects[i].scripts[j].priority == 15 && gFieldMap.objects[i].scripts[j].awaited == 0) {
                        gFieldMap.objects[i].scripts[j].pc = scriptGetEntry(i, k);
                        gFieldMap.objects[i].scripts[j].priority = st;
                        gFieldMap.objects[i].scripts[j].entry = k;
                        if (k == 2) {
                            gFieldMap.objects[i].state.bit.usesKeyItem = 1;
                        }
                        break;
                    }
                }
            }
        }
    }
    gKeyItemUsed = 0;
}

/* Get the objects of a new area ready. */
void objectsPrepare(void) {
    s32 i, j;

    gRipples = resourceFind(0xA, 0x31307A6D);
    gFootRipples = resourceFind(0xA, 0x32307A6D);
    gFootDust = resourceFind(0xA, 0x31697361);
    gActorCamera = &gFieldMap.camera;
    for (i = 0; i < 2; i++) {
        gFrames = (rand() & 0xF) + 1;
        objectsUpdateMotions();
        objectsPlace();
        objectsMotionSpeed();
        objectsAdvanceMotions();
        objectsBlendMotions();
        objectsBones();
        for (j = 0; j < gFieldMap.nobjects; j++) {
            gFieldMap.objects[j].lastMotion = -1;
        }
        objectsTurn();
    }
    gFrames = 1;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x4000)) {
            if (gFieldMap.objects[i].state.bit.ownLight) {
                gFieldMap.objects[i].light[0] = gFieldMap.objects[i].light[1] = gFieldMap.objects[i].light[2] = 0x80;
            } else {
                gFieldMap.objects[i].light[0] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].r;
                gFieldMap.objects[i].light[1] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].g;
                gFieldMap.objects[i].light[2] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].b;
            }
            gFieldMap.objects[i].color[0] = gFieldMap.objects[i].light[0];
            gFieldMap.objects[i].color[1] = gFieldMap.objects[i].light[1];
            gFieldMap.objects[i].color[2] = gFieldMap.objects[i].light[2];
            gFieldMap.objects[i].actor->color.r = (gFieldMap.objects[i].color[0] * gFieldMap.objects[i].r) / 128;
            gFieldMap.objects[i].actor->color.g = (gFieldMap.objects[i].color[1] * gFieldMap.objects[i].g) / 128;
            gFieldMap.objects[i].actor->color.b = (gFieldMap.objects[i].color[2] * gFieldMap.objects[i].b) / 128;
            gFieldMap.objects[i].actor->lastTime = gFieldMap.objects[i].actor->blendTime = 0;
            gFieldMap.objects[i].actor->time = (((gFieldMap.objects[i].actor->length >> 8) * rand()) >> 15) << 8;
            if (gFieldMap.objects[i].state.bit.split) {
                gFieldMap.objects[i].actor2->blendTime = gFieldMap.objects[i].actor2->lastTime = 0;
                gFieldMap.objects[i].actor2->time = gFieldMap.objects[i].actor->time;
            }
        }
    }
}

/* Select: another member of the party becomes the leader. */
void leaderChange(void) {
    s32 i, t;

    if (gSwitchDelay > 0) {
        gSwitchDelay--;
        return;
    }
    if (!(gJustPressed & 0x100)) {
        return;
    }
    if (busyAny() == -1) {
        return;
    }
    if (gParty[1] == 0xFF) {
        return;
    }
    if ((gFieldBits >> 11) & 1) {
        return;
    }
    if ((gFieldBits >> 1) & 1) {
        return;
    }
    if ((gFieldBits >> 6) & 1) {
        return;
    }
    DrawSync(0);
    partyActorsFree(0);
    partyActorsFree(1);
    partyActorsFree(2);
    partyExchange(0, 1);
    partyExchange(1, 2);
    if (gParty[2] == 0xFF) {
        t = gParty[0];
        gParty[0] = gParty[1];
        gParty[1] = t;
    } else {
        t = gParty[0];
        gParty[0] = gParty[1];
        gParty[1] = gParty[2];
        gParty[2] = t;
    }
    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF) {
            objectSetPartyModel(&gFieldMap.objects[gPartyObjects[i]], i);
        }
    }
    objectsPlace();
    objectsAdvanceMotions();
    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF && !(gFieldMap.objects[gPartyObjects[i]].flags & 0x1C020)) {
            actorUpdateMotion(gFieldMap.objects[gPartyObjects[i]].actor);
            if ((gFieldMap.objects[gPartyObjects[i]].state.w >> 11) & 1) {
                actorUpdateMotion(gFieldMap.objects[gPartyObjects[i]].actor2);
            }
        }
    }
    objectsBones();
    objectsWorldBones();
}

/* Remember where the leader is, for those behind. */
void trailAdd(s32 object, s32 n) {
    gTrails[n][gField.trailEnd[n]].x = gFieldMap.objects[object].x.w >> 16;
    gTrails[n][gField.trailEnd[n]].y = gFieldMap.objects[object].y.w >> 16;
    gTrails[n][gField.trailEnd[n]].z = gFieldMap.objects[object].z.w >> 16;
    gTrails[n][gField.trailEnd[n]].normalX = *(u16 *)&gFieldMap.objects[object].normal.vx;
    gTrails[n][gField.trailEnd[n]].normalY = *(u16 *)&gFieldMap.objects[object].normal.vy;
    gTrails[n][gField.trailEnd[n]].normalZ = *(u16 *)&gFieldMap.objects[object].normal.vz;
    gTrails[n][gField.trailEnd[n]].triangle = *(u16 *)&gFieldMap.objects[object].triangle;
    gTrails[n][gField.trailEnd[n]].angle = gFieldMap.objects[object].angle;
    gTrails[n][gField.trailEnd[n]].motion = gFieldMap.objects[object].motion;
    gTrails[n][gField.trailEnd[n]].unused12 = 0;
    gField.trailEnd[n] = (gField.trailEnd[n] + 1) & 0x7F;
}

/* Number in the code of the scripts. */
s16 scriptReadShort(s32 pc) {
    u8 *p = gScriptCode + pc;

    return p[0] + (p[1] << 8);
}

/* The switches of an area are kept until three others have been visited. */
void areaBitsSelect(s32 area) {
    AreaBits tmp[3];
    s32 i, n;

    for (i = 0; i < 3; i++) {
        tmp[i].area = -1;
        tmp[i].bits = 0;
    }
    i = 0;
    n = 0;
    for (; i < 3; i++) {
        if (gArea == gAreaSwitches[i].area) {
            n++;
            tmp[0] = gAreaSwitches[i];
            gAreaSwitches[i].area = -1;
            break;
        }
    }
    i = 0;
    if (n == 0) {
        n = 1;
        gAreaSwitches[2].area = -1;
        tmp[0].area = gArea;
    }
    for (; i < 3; i++) {
        if (gAreaSwitches[i].area != -1) {
            tmp[n++] = gAreaSwitches[i];
        }
    }
    for (i = 0; i < 3; i++) {
        gAreaSwitches[i] = tmp[i];
    }
}

/* Turn on a switch of this area. */
void areaBitSet(s32 n) {
    gAreaSwitches[0].bits |= 1 << n;
}

/* -1: it is on. */
s32 areaBitIsSet(s32 n) {
    s32 m, *p;

    p = &gAreaSwitchesNow;
    m = 1 << n;
    if (!(gAreaSwitchesNow & m)) {
        return 0;
    }
    return -1;
}

/* Put the leader at entrance n of the area. */
void leaderToEntrance(s32 n) {
    if (gScriptCode[0] == 0xFF) {
        s32 b = n << 3;
        s32 v;

        gScriptObject->x.w = scriptReadShort(b | 1) << 16;
        gScriptObject->z.w = scriptReadShort(b | 3) << 16;
        v = scriptReadShort(b | 5) & 0xFFF;
        gScriptObject->angle = gScriptObject->lookAngle = v;
        objectToFloor(gScriptObjectIndex, scriptReadShort(b | 7));
    }
}

/* Where a script of an object begins. */
s32 scriptGetEntry(s32 object, s32 entry) {
    return gAreaScript->entries[0][(object << 5) + entry]; /* FAKE: `entries[object][entry]` */
}

/* -1: the variable has no sign. */
s32 variableIsUnsigned(s32 variable) {
    if (!(((u32 *)gAreaScript)[variable >> 6] & (1 << ((variable >> 1) & 0x1F)))) { /* FAKE: `gAreaScript->isUnsigned[...]` */
        return 0;
    }
    return -1;
}

/* Value of a variable. */
s32 variableGet(s32 variable) {
    if (!(((u32 *)gAreaScript)[variable >> 6] & (1 << ((variable >> 1) & 0x1F)))) { /* FAKE: `gAreaScript->isUnsigned[...]` */
        return gScriptVars[variable >> 1];
    }
    return (u16)gScriptVars[variable >> 1];
}

/* Set a variable. */
void variableSet(s32 variable, s32 value) {
    s32 i, i2;
    s16 v;

    i2 = variable >> 1;
    if (v || variable /* FAKE: both ways do the same */) {
        v = (s16)value;
        i = variable >> 1;
        gScriptVars[i] = v;
    } else {
        v = (s16)value;
        i = i2;
        gScriptVars[i] = v;
    }
}

/* Number after the command that runs. */
s16 scriptArgS16(s32 n) {
    u8 *p = gScriptCode + (gScriptObject->pc + n);

    return p[0] + (p[1] << 8);
}

/* ... without sign. */
u16 scriptArgU16(s32 n) {
    u8 *p = gScriptCode + (gScriptObject->pc + n);

    return p[0] | (p[1] << 8);
}

/* Argument of a command: a number with 0x8000, or a variable. */
s32 scriptArg(s32 n) {
    u16 v = scriptArgU16(n);

    if (v & 0x8000) {
        return v & 0x7FFF;
    }
    return variableGet(v);
}

/* Argument of a command: a number if the flag is set, or a variable. */
s32 scriptArgFlag(s32 n, s32 flags, s32 mask) {
    if (!(flags & mask)) {
        return variableGet(scriptArgU16(n));
    }
    return scriptArgS16(n);
}

/* Command AB: Move the whole picture on the screen. */
void evPictureOffset(void) {
    DVECTOR p;

    p.vx = scriptArg(1);
    p.vy = scriptArg(3);
    toolsSetPoint(p);
    gScriptObject->pc += 5;
}

/* Command FE 22: Volume of a voice, reached after some frames. */
void evVoiceFade(void) {
    s32 ch = scriptArg(1);
    s32 a;

    gVoiceSounds[ch].volume = scriptArg(5);
    a = scriptArg(3);
    soundVolumeFade(0, 1 << (ch + 8), a, scriptArg(5));
    gScriptObject->pc += 7;
}

/* Command C7: Stop a voice. */
void evVoiceStop(void) {
    s32 v = scriptArg(1) & 7;

    soundStop(0, 1 << (v + 8));
    gVoiceSounds[v].sound = 0xFF;
    gVoiceSounds[v].volume = 0;
    gScriptObject->pc += 3;
}

/* Command C6: Play a sound on one of eight voices. */
void evVoicePlay(void) {
    s32 sound;
    s32 pan = 0x80;
    s32 volume, ch;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        volume = 0x7F;
        sound = scriptArg(2);
        ch = scriptArg(4);
        gScriptObject->pc += 6;
    } else {
        sound = scriptArg(2);
        pan = scriptArg(4);
        volume = scriptArg(6);
        ch = scriptArg(8);
        gScriptObject->pc += 10;
    }
    ch &= 7;
    gVoiceSounds[ch].sound = sound;
    gVoiceSounds[ch].volume = volume;
    gVoiceSounds[ch].pan = pan;
    gVoiceSounds[ch].pitch = 0;
    fieldSoundPlay(sound, 1 << (ch + 8), pan, volume);
}

/* Command C8: A sound that comes from a place: the nearer the leader, the louder. */
void evSoundAtPlace(void) {
    s32 x = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 9], 0x40);
    s32 z = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 9], 0x20);
    s32 y = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 9], 0x10);
    s32 sound = scriptArg(1);
    s32 volume = scriptArg(10);
    s32 once = scriptArg(12);

    placeSoundAdd(-1, sound, x, z, y, volume, once);
    gScriptObject->pc += 0xE;
}

/* Command C5: ... that comes from the object itself. */
void evSoundAtObject(void) {
    s32 sound = scriptArg(1);
    s32 volume = scriptArg(3);
    s32 once = scriptArg(5);

    placeSoundAdd(gScriptObjectIndex, sound, 0, 0, 0, volume, once);
    gScriptObject->pc += 7;
}

/* Command AC: Change the part of the texture that an object shows (faces, for example); 0: the normal one. */
void evFacePart(void) {
    s32 i, n, k;

    i = scriptArgObject(1);
    if (i != 0xFF) {
        n = scriptArg(2);
        if (!(gFieldMap.objects[i].flags & 0x4000)) {
            if (n == 0) {
                actorClearFlags(gFieldMap.objects[i].actor, ACTOR_TRANSLUCENT);
                if (gFieldMap.objects[i].state.bit.split) {
                    actorClearFlags(gFieldMap.objects[i].actor2, ACTOR_TRANSLUCENT);
                }
            } else {
                actorSetFlags(gFieldMap.objects[i].actor, ACTOR_TRANSLUCENT);
                n--;
                if (gFieldMap.objects[i].state.bit.split) {
                    actorSetFlags(gFieldMap.objects[i].actor2, ACTOR_TRANSLUCENT);
                }
                if (!((gFieldBits >> 6) & 1)) {
                    k = objectPartyPlace(i);
                } else {
                    k = objectPartyPlaceOld(i);
                }
                if (k != -1) {
                    actorSetTexture(gFieldMap.objects[i].actor, 1, n, gCharSlots[k].x, gCharSlots[k].y);
                    if (gFieldMap.objects[i].state.bit.split) {
                        actorSetTexture(gFieldMap.objects[i].actor2, 1, n, gCharSlots[k].x, gCharSlots[k].y);
                    }
                } else {
                    actorSetTexture(gFieldMap.objects[i].actor, 1, n, gAreaModels[gFieldMap.objects[i].model].x, gAreaModels[gFieldMap.objects[i].model].y);
                    if (gFieldMap.objects[i].state.bit.split) {
                        actorSetTexture(gFieldMap.objects[i].actor2, 1, n, gAreaModels[gFieldMap.objects[i].model].x, gAreaModels[gFieldMap.objects[i].model].y);
                    }
                }
            }
        }
    }
    gScriptObject->pc += 4;
}

/* Command AD: Lean with the floor or not. */
void evLeanWithFloor(void) {
    gScriptObject->state.bit.upright = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command AA: Turn an object around x, y or z. */
void evObjectRotate(void) {
    s32 n = scriptArgObject(2);

    if (n != 0xFF) {
        s32 v = scriptArg(3);

        switch (gScriptCode[gScriptObject->pc + 1]) {
        case 0:
            gMapObjects[n].rot.vx = v;
            break;
        case 1:
            gMapObjects[n].rot.vy = v;
            break;
        case 2:
            gMapObjects[n].rot.vz = v;
            break;
        }
    }
    gScriptObject->pc += 5;
}

/* Command 27: Turn around x. */
void evRotateX(void) {
    s16 v = scriptArg(1);

    gScriptObject->rot.vx = v;
    gScriptObject->pc += 3;
}

/* Command 28: Turn around y. */
void evRotateY(void) {
    s16 v = scriptArg(1);

    gScriptObject->rot.vy = v;
    gScriptObject->pc += 3;
}

/* Command 29: Turn around z. */
void evRotateZ(void) {
    s16 v = scriptArg(1);

    gScriptObject->rot.vz = v;
    gScriptObject->pc += 3;
}

/* Command 2A: Draw it further in front or behind. */
void evDrawDepth(void) {
    gScriptObject->depth = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* How far an object goes in a frame; running is 2.5 times as fast. */
s32 objectGetSpeed(FieldObject *object) {
    if (!(object->state.bit.running)) {
        return object->speed;
    }
    return object->speed * 2 + (object->speed >> 1);
}

/* Command 85: Walk the party to the places that command DF or 84 chose. Those behind the leader follow the trail first. */
void evPartyWalk(void) {
    VECTOR in, out;
    s32 dist, i, id, cnt;
    s32 hit = 0;
    s32 j, n, idx, dx, dz, y, spd;
    FieldObject *a;
    FieldMap *mh = &gFieldMap;

    cnt = 0;
    for (i = 0; i < 3; i++) {
        id = gPartyObjects[i];
        if (id != 0xFF) {
            a = &mh->objects[id];
            spd = a->speed;
            switch (gField.gather[i].state) {
            case 0:
                dx = a->x.h.hi;
                dz = a->z.h.hi;
                y = a->y.h.hi;
                dist = length2(gGatherX - dx, gGatherZ - dz);
                n = i - 1;
                idx = (gField.trailEnd[n] - 1) & 0x7F;
                for (j = 0; j < 0x80; j++) {
                    if (length3(dx - gTrails[n][idx].x, y - gTrails[n][idx].y, dz - gTrails[n][idx].z) < 0x32) {
                        hit = 1;
                        break;
                    }
                    idx = (idx - 1) & 0x7F;
                }
                in.vx = gTrails[n][idx].x - a->x.h.hi;
                in.vy = gTrails[n][idx].y - a->y.h.hi;
                in.vz = gTrails[n][idx].z - a->z.h.hi;
                VectorNormal(&in, &out);
                a->x.w += out.vx * spd;
                a->y.w += out.vy * spd;
                a->z.w += out.vz * spd;
                dx = gTrails[n][idx].x - a->x.h.hi;
                dz = gTrails[n][idx].z - (a->z.w >> 16);
                if (a->scripts[gScriptObject->slot].keepAngle == 0 && a->turnSpeed) {
                    a->angle = a->walkAngle = -ratan2(dz, dx) & 0xFFF;
                }
                a->triangle = gTrails[n][idx].triangle;
                a->normal.vx = gTrails[n][idx].normalX;
                a->normal.vy = gTrails[n][idx].normalY;
                a->normal.vz = gTrails[n][idx].normalZ;
                a->motion = a->runMotion;
                a->state2.w |= 0x100;
                if (dist < 0x78 || !hit) {
                    gField.gather[i].state = 1;
                }
                if (i == 1) {
                    trailAdd(id, 1);
                }
                break;
            case 1:
                if ((length2(gField.gather[i].x - a->x.h.hi, gField.gather[i].z - a->z.h.hi) << 4) <= spd * 2) {
                    a->x.w = gField.gather[i].x << 16;
                    a->y.w = gField.gather[i].y << 16;
                    a->z.w = gField.gather[i].z << 16;
                    objectToFloor(id, gField.gather[i].n);
                    a->y.w = gField.gather[i].y << 16;
                    a->motion = a->standMotion;
                    if (a->scripts[gScriptObject->slot].keepAngle == 0 && a->turnSpeed) {
                        a->angle = gField.gather[i].angle | 0x8000;
                    }
                    gField.gather[i].state = 2;
                } else {
                    in.vx = gField.gather[i].x - a->x.h.hi;
                    in.vy = gField.gather[i].y - a->y.h.hi;
                    in.vz = gField.gather[i].z - a->z.h.hi;
                    VectorNormal(&in, &out);
                    a->x.w += out.vx * spd;
                    a->y.w += out.vy * spd;
                    a->z.w += out.vz * spd;
                    a->motion = a->walkMotion;
                    dx = gField.gather[i].x - a->x.h.hi;
                    dz = gField.gather[i].z - a->z.h.hi;
                    if (a->scripts[gScriptObject->slot].keepAngle == 0 && a->turnSpeed) {
                        a->angle = (-ratan2(dz, dx) & 0xFFF) | 0x8000;
                    }
                }
                break;
            case 2:
                cnt++;
                break;
            }
            objectFindFloor(id, gField.gather[i].n);
        } else {
            cnt++;
        }
    }
    if (cnt == 3) {
        gScriptObject->pc++;
        gField.bits.w &= ~8;
    }
    gScriptWaits = 1;
}

/* Put the others next to the leader, 45 degrees to each side, and begin new trails. */
void partyPlaceBeside(void) {
    VECTOR a, b;
    s32 r, i;

    gField.trailEnd[1] = 0;
    gField.trailEnd[0] = 0;
    r = gFieldMap.objects[gField.leader].angle & 0xFFF;
    a.vx = gFieldMap.objects[gField.leader].x.w - (rcos(r + 0x200) << 11);
    a.vy = gFieldMap.objects[gField.leader].y.w;
    a.vz = gFieldMap.objects[gField.leader].z.w + (rsin(r + 0x200) << 11);
    b.vx = gFieldMap.objects[gField.leader].x.w - (rcos(r - 0x200) << 11);
    b.vy = gFieldMap.objects[gField.leader].y.w;
    b.vz = gFieldMap.objects[gField.leader].z.w + (rsin(r - 0x200) << 11);
    if (gPartyObjects[1] != 0xFF) {
        gFieldMap.objects[gPartyObjects[1]].x.w = a.vx;
        gFieldMap.objects[gPartyObjects[1]].y.w = a.vy;
        gFieldMap.objects[gPartyObjects[1]].z.w = a.vz;
        gFieldMap.objects[gPartyObjects[1]].lookAngle = r - 0x400;
        gFieldMap.objects[gPartyObjects[1]].angle = r;
    }
    if (gPartyObjects[2] != 0xFF) {
        gFieldMap.objects[gPartyObjects[2]].x.w = b.vx;
        gFieldMap.objects[gPartyObjects[2]].y.w = b.vy;
        gFieldMap.objects[gPartyObjects[2]].z.w = b.vz;
        gFieldMap.objects[gPartyObjects[2]].lookAngle = r - 0x400;
        gFieldMap.objects[gPartyObjects[2]].angle = r;
    }
    for (i = 0; i < 0x80; i++)
        trailAdd(gField.leader, 0);
    if (gPartyObjects[1] != 0xFF) {
        for (i = 0; i < 0x80; i++)
            trailAdd(gPartyObjects[1], 1);
    }
}

/* Command 86: After a scene: the party goes back to the leader. First call: choose the places. */
void evPartyGather(void) {
    VECTOR v, o;
    s32 i, n, d, ang, spd;
    FieldObject *p;
    Vec3 *a, *b, *c, *e;

    n = 0;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        gField.bits.w |= 0x10;
        for (i = 0; i < 3; i++) {
            gField.regroup[i].angle = gFieldMap.objects[gField.leader].angle & 0xFFF;
            if (gPartyObjects[i] != 0xFF) {
                gField.regroup[i].done = 0;
            } else {
                gField.regroup[i].done = 1;
            }
        }
        gField.regroup[0].done = 1;
        a = &gField.regroup[0].pos;
        ang = gFieldMap.objects[gField.leader].angle & 0xFFF;
        b = (Vec3 *)&gFieldMap.objects[gField.leader].x.w;
        a->vx = b->vx;
        a->vy = b->vy;
        a->vz = b->vz;
        c = &gField.regroup[1].pos;
        c->vx = gFieldMap.objects[gField.leader].x.w - rcos(ang + 0x200) * 0x800;
        c->vy = gFieldMap.objects[gField.leader].y.w;
        c->vz = gFieldMap.objects[gField.leader].z.w + rsin(ang + 0x200) * 0x800;
        e = &gField.regroup[2].pos;
        e->vx = gFieldMap.objects[gField.leader].x.w - rcos(ang - 0x200) * 0x800;
        e->vy = gFieldMap.objects[gField.leader].y.w;
        e->vz = gFieldMap.objects[gField.leader].z.w + rsin(ang - 0x200) * 0x800;
        gScriptObject->pc += 2;
    } else {
        for (i = 0; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                p = &gFieldMap.objects[gPartyObjects[i]];
                p->state2.w |= 0x100;
                spd = p->speed;
                switch (gField.regroup[i].done) {
                case 0:
                    d = length2((gField.regroup[i].pos.vx - p->x.w) >> 16, (gField.regroup[i].pos.vz - p->z.w) >> 16) << 4;
                    if (!(spd * 2 < d)) {
                        Vec3 *q = &gField.regroup[i].pos;

                        p->x.w = q->vx;
                        p->y.w = q->vy;
                        p->z.w = q->vz;
                        p->motion = p->standMotion;
                        p->angle = gField.regroup[i].angle | 0x8000;
                        gField.regroup[i].done = 1;
                    } else {
                        v.vx = (gField.regroup[i].pos.vx - p->x.w) >> 16;
                        v.vy = (gField.regroup[i].pos.vy - p->y.w) >> 16;
                        v.vz = (gField.regroup[i].pos.vz - p->z.w) >> 16;
                        VectorNormal(&v, &o);
                        p->x.w += o.vx * spd;
                        p->y.w += o.vy * spd;
                        p->z.w += o.vz * spd;
                        p->motion = p->walkMotion;
                        p->angle = (-ratan2((gField.regroup[i].pos.vz - p->z.w) >> 16, (gField.regroup[i].pos.vx - p->x.w) >> 16) & 0xFFF) | 0x8000;
                    }
                    break;
                case 1:
                    p->motion = p->standMotion;
                    n++;
                    p->angle = gField.regroup[i].angle | 0x8000;
                    break;
                }
            } else {
                n++;
            }
        }
    }
    if (n == 3) {
        partyPlaceBeside();
        gField.bits.w &= ~0x10;
        gScriptObject->pc += 2;
    }
    gScriptWaits = 1;
}

/* Motions from 0x80 on are in the motion file: without one, the standing motion. */
s32 objectMotionNumber(FieldObject *object, s32 motion) {
    u16 stand;

    if (object->state.bit.hasMotionFile) {
        return motion;
    }
    if (!(motion & 0x80)) {
        return motion;
    }
    stand = object->standMotion;
    if (!(stand & 0x80)) {
        return (s16)stand;
    }
    return 1;
}

/* Command BF: Load the special motions of somebody in the party. The second call waits until they are there. */
void evPartyMotionsLoad(void) {
    s32 n, k, id;
    MotionFile *f;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (busyAny() == -1) {
            gScriptWaits = 1;
            return;
        }
        n = scriptArgObject(2);
        if (n != 0xFF && (k = objectPartyPlace(n)) != -1) {
            if (gFieldMap.objects[n].state.bit.hasMotionFile) {
                filesWait(0);
                gFieldMap.objects[n].motion = gFieldMap.objects[n].standMotion;
                gFieldMap.objects[n].state2.w |= 0x100;
                actorStartMotion(gFieldMap.objects[n].actor, objectMotionNumber(&gFieldMap.objects[n], gFieldMap.objects[n].standMotion), 0);
                actorUpdateMotion(gFieldMap.objects[n].actor);
                if (gFieldMap.objects[n].state.bit.split) {
                    actorStartMotion(gFieldMap.objects[n].actor2, objectMotionNumber(&gFieldMap.objects[n], gFieldMap.objects[n].standMotion), 0);
                    actorUpdateMotion(gFieldMap.objects[n].actor2);
                }
                memFree(gFieldMap.objects[n].motionFile);
            }
            id = gSave.chars[gParty[k]].portrait + 0x795;
            gMotionsLoading = 1;
            filesWait(0);
            fileSetDirectory(5);
            gFieldMap.objects[n].motionFile = memAlloc(0x8000, 0, 2);
            gFieldMap.objects[n].state.bit.hasMotionFile = 1;
            fileLoad(id, gFieldMap.objects[n].motionFile, 0);
            gScriptObject->pc += 3;
        } else {
            gScriptWaits = 1;
            gScriptObject->pc += 5;
        }
    } else {
        if (gAreaIsSetUp != 0) {
            filesWait(0);
        }
        if (filesWait(1) != 0) {
            gScriptWaits = 1;
            return;
        }
        filesWait(0);
        n = scriptArgObject(-1);
        f = gFieldMap.objects[n].motionFile;
        actorSetMoreMotions(gFieldMap.objects[n].actor, (void *)((s32)f + f->motions));
        scriptSetMore(gFieldMap.objects[n].actor, (u8 *)f + f->scripts);
        if (gFieldMap.objects[n].state.bit.split) {
            f = gFieldMap.objects[n].motionFile;
            actorSetMoreMotions(gFieldMap.objects[n].actor2, (void *)((s32)f + f->motions));
            scriptSetMore(gFieldMap.objects[n].actor2, (u8 *)f + f->scripts);
        }
        gMotionsLoading = 0;
        gScriptObject->pc += 2;
    }
}

/* Command C0: Give the motions back. */
void evPartyMotionsFree(void) {
    s32 n;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    n = scriptArgObject(1);
    if (n != 0xFF) {
        FieldMap *g = &gFieldMap;

        if (g->objects[n].state.bit.hasMotionFile) {
            if (((u16)g->objects[n].lastMotion & 0x80) || g->objects[n].actor->blendTime != 0) {
                gScriptWaits = 1;
                return;
            }
            actorClearMoreMotions(g->objects[n].actor);
            if (g->objects[n].state.bit.split) {
                actorClearMoreMotions(g->objects[n].actor2);
            }
            memFree(g->objects[n].motionFile);
            g->objects[n].state.bit.hasMotionFile = 0;
        }
    }
    gScriptObject->pc += 2;
}

/* Command DD: Load more sounds; the second call waits. */
void evSoundsLoad(void) {
    s32 id;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (busyAny() == -1) {
            gScriptWaits = 1;
            return;
        }
        id = scriptArg(2) + 0x8B;
        filesWait(0);
        fileSetDirectory(10);
        fileLoad(id, gSoundsFile = memAlloc(fileSize(id), 0, 2), 0);
        fileSetDirectory(5);
        gSoundsLoading = 1;
        gScriptObject->pc += 4;
        return;
    }
    if (filesWait(1) != 0) {
        gScriptWaits = 1;
        return;
    }
    filesWait(0);
    instrumentsLoad(gSoundsFile, 1);
    memFree(gSoundsFile);
    gSoundsLoading = 0;
    gScriptObject->pc += 2;
}

/* Command C1: Load motions from a file by number. */
void evMotionFileLoad(void) {
    s32 id, k, sz;
    MotionFile *h;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (busyAny() == -1) {
            gScriptWaits = 1;
            return;
        }
        id = scriptArgObject(2);
        k = scriptArg(3);
        if (!(k & 0x100)) {
            k = (k & 0xFF) + 0x7D6;
            sz = 0xC000;
        } else {
            k = (k & 0xFF) + 0x795;
            sz = 0x8000;
        }
        if (id != 0xFF) {
            if (gFieldMap.objects[id].state.bit.hasMotionFile) {
                gFieldMap.objects[id].motion = gFieldMap.objects[id].standMotion;
                gFieldMap.objects[id].state2.w |= 0x100;
                actorStartMotion(gFieldMap.objects[id].actor, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 0);
                actorUpdateMotion(gFieldMap.objects[id].actor);
                if (gFieldMap.objects[id].state.bit.split) {
                    actorStartMotion(gFieldMap.objects[id].actor2, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 0);
                    actorUpdateMotion(gFieldMap.objects[id].actor2);
                }
                memFree(gFieldMap.objects[id].motionFile);
            }
            gMotionsLoading = 1;
            filesWait(0);
            fileSetDirectory(5);
            gFieldMap.objects[id].motionFile = memAlloc(sz, 0, 2);
            gFieldMap.objects[id].state.bit.hasMotionFile = 1;
            fileLoad(k, gFieldMap.objects[id].motionFile, 0);
            gScriptObject->pc += 5;
        } else {
            gScriptWaits = 1;
            gScriptObject->pc += 7;
        }
    } else {
        if (filesWait(1) != 0) {
            gScriptWaits = 1;
            return;
        }
        filesWait(0);
        id = scriptArgObject(-3);
        h = gFieldMap.objects[id].motionFile;
        actorSetMoreMotions(gFieldMap.objects[id].actor, (void *)((s32)h + h->motions));
        scriptSetMore(gFieldMap.objects[id].actor, (u8 *)h + h->scripts);
        if (gFieldMap.objects[id].state.bit.split) {
            h = gFieldMap.objects[id].motionFile;
            actorSetMoreMotions(gFieldMap.objects[id].actor2, (void *)((s32)h + h->motions));
            scriptSetMore(gFieldMap.objects[id].actor2, (u8 *)h + h->scripts);
        }
        gMotionsLoading = 0;
        gScriptObject->pc += 2;
    }
}

/* Command BE: Wait until the party stands still, but not longer than 240 frames. */
void evPartyWait(void) {
    s32 i, n;

    if (!((gFieldBits >> 3) & 1)) {
        if (gGathering == 0) {
            gGatherTimeLeft = 0xF0;
        } else {
            gGatherTimeLeft--;
        }
        gGathering = 1;
        for (i = 0, n = 0; i < 3; i++) {
            if (gPartyObjects[i] == 0xFF) {
                n++;
            } else if (gFieldMap.objects[gPartyObjects[i]].motion != 2) {
                if (gFieldMap.objects[gPartyObjects[i]].motion != 3) {
                    n++;
                }
            }
        }
        if (n == 3 || gGatherTimeLeft == 0) {
            gField.bits.w |= 0x10;
            gScriptObject->pc += 1;
            gGathering = 0;
        }
    }
    gScriptWaits = 1;
}

/* Command DF: Choose places for the party: the leader at x, z, the others behind. */
void evPartyPlaces(void) {
    SVECTOR a, c, unused; /* FAKE: `unused` sets the frame size */
    s16 r;
    s32 ang;
    s32 i = 0;
    s32 z;

    if (gField.bits.bit.gathers == 0) {
        gField.bits.bit.gathers = 1;
        gField.bits.bit.gatherRuns = 1;
        gGatherX = gFieldMap.objects[gField.leader].x.h.hi;
        gGatherZ = gFieldMap.objects[gField.leader].z.h.hi;
        r = scriptArg(6);
        gField.gather[2].angle = gField.gather[1].angle = gField.gather[0].angle = r;
        ang = r;
        gField.gather[2].n = gField.gather[1].n = gField.gather[0].n = gScriptCode[gScriptObject->pc + 8];
        gField.gather[0].x = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        gField.gather[0].z = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
        gField.gather[1].x = ((gField.gather[0].x << 16) - (rcos(ang + 0x200) << 11)) >> 16;
        gField.gather[1].z = ((gField.gather[0].z << 16) + (rsin(ang + 0x200) << 11)) >> 16;
        gField.gather[2].x = ((gField.gather[0].x << 16) - (rcos(ang - 0x200) << 11)) >> 16;
        gField.gather[2].z = ((gField.gather[0].z << 16) + (rsin(ang - 0x200) << 11)) >> 16;
        for (; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                gField.gather[i].state = 0;
                if (floorFind(gField.gather[i].x, gField.gather[i].z, &a, (VECTOR *)&c, gField.gather[i].n, 0) != -1) {
                    gField.gather[i].y = a.vy;
                } else {
                    gField.gather[i].y = gFieldMap.objects[gField.leader].y.w >> 16;
                }
            } else {
                gField.gather[i].state = 1;
            }
        }
        {
            s16 one, q;

            do { /* FAKE: only steers register allocation */
                one = 1;
                q = gField.bits.bit.gatherRuns;
            } while (0);
            gField.gather[0].state = one;
            if (q == 1) {
                gField.gather[2].state = q;
                gField.gather[1].state = q;
                asm volatile("" : : "r"(one)); /* FAKE: keeps `one` alive */
            }
        }
        gScriptObject->pc += 9;
    }
    gScriptWaits++;
}

/* Command 84: ... each with a place of its own. */
void evPartyPlacesEach(void) {
    FieldState *p;
    SVECTOR a, c, unused; /* FAKE: `unused` sets the frame size */
    s32 i;
    s16 one, q;

    if (gField.bits.bit.gathers == 0) {
        gField.bits.bit.gathers = 1;
        gField.bits.bit.gatherRuns = 1;
        gGatherX = gMapObjects[gField.leader].x.h.hi;
        gGatherZ = gMapObjects[gField.leader].z.h.hi;
        gField.gather[0].x = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 0xD], 0x80);
        gField.gather[0].z = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 0xD], 0x40);
        gField.gather[1].x = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 0xD], 0x20);
        gField.gather[1].z = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 0xD], 0x10);
        gField.gather[2].x = scriptArgFlag(9, gScriptCode[gScriptObject->pc + 0xD], 0x8);
        gField.gather[2].z = scriptArgFlag(11, gScriptCode[gScriptObject->pc + 0xD], 0x4);
        gField.gather[0].angle = scriptArg(0xE);
        gField.gather[1].angle = scriptArg(0x10);
        gField.gather[2].angle = scriptArg(0x12);
        gField.gather[0].n = gScriptCode[gScriptObject->pc + 0x14];
        gField.gather[1].n = gScriptCode[gScriptObject->pc + 0x15];
        gField.gather[2].n = gScriptCode[gScriptObject->pc + 0x16];
        for (i = 0; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                gField.gather[i].state = 0;
                floorFind(gField.gather[i].x, gField.gather[i].z, &a, (VECTOR *)&c, gField.gather[i].n, 0);
                do { /* FAKE: only steers scheduling */
                    gField.gather[i].y = a.vy;
                } while (0);
            } else {
                gField.gather[i].state = 1;
            }
        }
        p = &gField;
        one = 1;
        q = p->bits.bit.gatherRuns;
        p->gather[0].state = one;
        if (q == 1) {
            p->gather[2].state = q;
            p->gather[1].state = q;
            __asm__("" : : "r"(one)); /* FAKE: keeps the two constants 1 apart */
        }
        gScriptObject->pc += 0x17;
    }
    if (p) { /* FAKE: leaves no code, decides the delay slot of the first branch */
        i = 1;
    }
    gScriptWaits++;
}

/* Command 83: How far the picture scrolls. */
void evScrollLimits(void) {
    gField.maxX = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 9], 0x80);
    gField.minX = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 9], 0x40);
    gField.maxY = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 9], 0x20);
    gField.minY = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 9], 0x10);
    gScriptObject->pc += 10;
}

/* Command 26: Put the object at x, z, y. */
void evPlaceAt(void) {
    s32 v;
    FieldObject *c;

    gScriptObject->x.w = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80) << 16;
    gScriptObject->z.w = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40) << 16;
    v = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
    c = gScriptObject;
    c->flags |= 0x40;
    c->y.w = v << 16;
    v = c->y.w;
    if (gAreaIsSetUp != 0) {
        objectToFloor(gScriptObjectIndex, 0);
    } else if (c->state.bit.groundInAir) {
        objectFindFloor(gScriptObjectIndex, 0);
    }
    gScriptObject->y.w = v;
    gScriptObject->state.w |= 0x10000;
    gScriptObject->pc += 8;
}

/* Command 25: Put it at x, z on a floor. */
void evPlaceOnFloor(void) {
    gScriptObject->x.w = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80) << 16;
    gScriptObject->z.w = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40) << 16;
    gScriptObject->flags &= ~0x40;
    objectToFloor(gScriptObjectIndex, scriptArg(6));
    gScriptObject->state.w |= 0x10000;
    gScriptObject->pc += 8;
}

/* Command 22: variable = sine * number */
void evVarSin(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;
    s32 a = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    s32 b = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);

    variableSet(v, (rsin(a) * b) >> 12);
    gScriptObject->pc += 8;
}

/* Command FE 78: Play music with a volume. */
void evSongPlayVolume(void) {
    s32 a;

    if (gAreaIsSetUp != 0) {
        gSongVolume = scriptArg(3);
        gAreaSongWanted = 1;
        gAreaSongVolume = scriptArg(1);
        gScriptObject->pc += 5;
        return;
    }
    if (busyAny() == -1) {
        gScriptWaits = 1;
        gScriptObject->pc--;
        return;
    }
    a = scriptArg(1);
    gSongInPieces = 1;
    if (songChangeVolume(a, 0, 0, scriptArg(3)) == 0) {
        gCommandsLeft++;
        gScriptObject->pc += 5;
        return;
    }
    gScriptWaits = 1;
    gScriptObject->pc--;
}

/* Command 88: Play music. 0xFF: none. */
void evSongPlay(void) {
    s32 a;

    if (gAreaIsSetUp != 0) {
        gSongVolume = 0x7F;
        gAreaSongWanted = 1;
        gAreaSongVolume = scriptArg(1);
        gScriptObject->pc += 3;
        return;
    }
    if (busyAny() != -1) {
        a = scriptArg(1);
        if (a != 0xFF) {
            s32 r = songNeedsPieces(a);

            if (r == 1) {
                gSongInPieces = r;
            }
        }
        if (songChange(a, 0, 0) == 0) {
            gCommandsLeft++;
            gScriptObject->pc += 3;
            return;
        }
    }
    gScriptWaits = 1;
}

/* Command 89: Load music for later. */
void evSongLoad(void) {
    if (busyAny() != -1 && songChange(scriptArg(1), 0, 0) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 8A: Wait until no music is being loaded. */
void evSongWait(void) {
    if (gSongChangeStep == -1) {
        gScriptObject->pc++;
        return;
    }
    gScriptWaits = 1;
}

/* Command 87: Color of the water. */
void evWaterColor(void) {
    gField.waterColor.r = scriptArg(1);
    gField.waterColor.g = scriptArg(3);
    gField.waterColor.b = scriptArg(5);
    gScriptObject->pc += 7;
}

/* Command 23: variable = cosine * number */
void evVarCos(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;
    s32 a = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    s32 b = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);

    variableSet(v, (rcos(a) * b) >> 12);
    gScriptObject->pc += 8;
}

/* Command 8B: Radius and height of the object. */
void evObjectSize(void) {
    gScriptObject->radius = scriptArg(1);
    gScriptObject->height = scriptArg(3);
    gScriptObject->pc += 5;
}

/* Command 8C: It is a box, this wide and long. */
void evObjectBox(void) {
    gScriptObject->width = scriptArg(1);
    gScriptObject->length = scriptArg(3);
    gScriptObject->pc += 5;
}

/* Command 8D: Whether it is in the way: 0: yes, 1: no; 2 and 3: with flag 0x1000 too, to talk to it from any side. */
void evObjectSolid(void) {
    FieldObject *c = gScriptObject;

    switch (gScriptCode[c->pc + 1]) {
    case 0:
        c->flags |= 0x200;
        break;
    case 1:
        c->flags &= ~0x200;
        break;
    case 2:
        c->flags |= 0x1200;
        break;
    case 3:
        c->flags &= ~0x1200;
        break;
    }
    gScriptObject->pc += 2;
}

/* Command 92: Make a layer of the background semitransparent. */
void evLayerStp(void) {
    s32 b = gScriptCode[gScriptObject->pc + 1];
    s32 id = scriptArg(2);
    s32 i, j;

    DrawSync(0);
    for (i = 0; i < gFieldMap.nruns; i++) {
        if (gFieldMap.runLayer[i] == id) {
            for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1]; j++) {
                SetSemiTrans(&gFieldMap.tiles[j].p[0].sprite, b);
                SetSemiTrans(&gFieldMap.tiles[j].p[1].sprite, b);
            }
        }
    }
    gScriptObject->pc += 4;
}

/* Command C3: variables = how far the picture has scrolled */
void evGetScroll(void) {
    variableSet(scriptArgU16(1), gLayerScroll[0]);
    variableSet(scriptArgU16(3), gLayerScroll[1]);
    gScriptObject->pc += 5;
}

/* Command C2: Color of a layer. */
void evLayerColor(void) {
    s32 id = scriptArg(1);
    s32 r = scriptArg(3);
    s32 g = scriptArg(5);
    s32 b = scriptArg(7);
    s32 i, j;

    gField.colors[id].r = r;
    gField.colors[id].g = g;
    gField.colors[id].b = b;
    DrawSync(0);
    for (i = 0; i < gFieldMap.nruns; i++) {
        if (gFieldMap.runLayer[i] == id) {
            for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1]; j++) {
                gFieldMap.tiles[j].p[0].sprite.r0 = r;
                gFieldMap.tiles[j].p[0].sprite.g0 = g;
                gFieldMap.tiles[j].p[0].sprite.b0 = b;
                gFieldMap.tiles[j].p[1].sprite.r0 = r;
                gFieldMap.tiles[j].p[1].sprite.g0 = g;
                gFieldMap.tiles[j].p[1].sprite.b0 = b;
            }
        }
    }
    gScriptObject->pc += 9;
    gScriptWaits = 1;
}

/* Command 91: Switch bit 5 of the state; nobody has been found that reads it. */
void evStateBit5(void) {
    gField.bits.bit.movieEffect = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command 8F: Let the picture move in waves. */
void evWavesStart(void) {
    wavesStart(0);
    gScriptObject->pc += 0x11;
}

/* Command 90: Waves in the picture: let them become flat, wait for it, stop them, begin. */
void evWavesControl(void) {
    switch (gScriptCode[gScriptObject->pc + 1]) {
    case 0:
        wavesChange(0, 0, 0, 0, 0, 0, scriptArg(2));
        gField.wavesEnd = 1;
        gScriptObject->pc += 4;
        break;
    case 1:
        if (gField.waves == 0) {
            gScriptObject->pc += 2;
        }
        break;
    case 2:
        gField.waves = 0;
        DrawSync(0);
        gScriptObject->pc += 2;
        break;
    case 3:
        DrawSync(0);
        wavesStop();
        gScriptObject->pc += 2;
        break;
    }
    gScriptWaits = 1;
}

/* Command 94: If somebody is in the party (not: go to the number that follows; so do all the `if` commands). */
void evIfInParty(void) {
    s32 v = scriptArg(1);
    s32 i = 0;
    FieldObject *c = gScriptObject;
    s32 *t = gParty;

    for (; i < 3; i++, t++) {
        if (v == *t) {
            c->pc += 5;
            return;
        }
    }
    gScriptObject->pc = scriptArgU16(3);
}

/* 0: had joined before the party was broken up (command FE 6F). */
s32 charWasFriend(s32 character) {
    if (character < 0x2C) {
        if (gSave.oldFriends[character >> 5] & (1 << (character & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

/* 0: has joined, now or before the party was broken up. */
s32 charIsOrWasFriend(s32 character) {
    if (character < 0x2C) {
        if ((gSave.oldFriends[character >> 5] | (u32)gSave.recruited[character >> 5]) & (1 << (character & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

/* 0: had joined in the last game (New Game+: lastGame), but not yet in this one. True only once: the bit is cleared. */
s32 charFromLastGame(s32 character) {
    if (character < 0x2C) {
        if ((gSave.lastGame[character >> 5] & ~(u32)gSave.recruited[character >> 5]) & (1 << (character & 0x1F))) {
            gSave.lastGame[character >> 5] &= ~(1 << (character & 0x1F));
            return 0;
        }
        gSave.lastGame[character >> 5] &= ~(1 << (character & 0x1F));
    }
    return -1;
}

/* Somebody joins ... */
void charJoin(s32 character) {
    if (character < 0x2C) {
        gSave.recruited[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... leaves. */
void charLeave(s32 character) {
    if (character < 0x2C) {
        gSave.recruited[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Is not available for now ... */
void charSetGone(s32 character) {
    if (character < 0x2C) {
        gSave.gone[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... is again. */
void charSetBack(s32 character) {
    if (character < 0x2C) {
        gSave.gone[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* The player may not take this character out of the party ... */
void charPin(s32 character) {
    if (character < 0x2C) {
        gSave.pinned[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... may again. */
void charUnpin(s32 character) {
    if (character < 0x2C) {
        gSave.pinned[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Command 95: If a character has joined. */
void evIfJoined(void) {
    if (charHasJoined(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command E5: If a character had joined before the party was broken up. */
void evIfWasFriend(void) {
    if (charWasFriend(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command E6: If a character has joined, now or before the party was broken up. */
void evIfIsOrWasFriend(void) {
    if (charIsOrWasFriend(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command E8: If a character had joined in the last game (New Game+), but not yet in this one. */
void evIfFromLastGame(void) {
    if (charFromLastGame(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 96: Somebody joins. */
void evCharJoin(void) {
    charJoin(scriptArg(1));
    gScriptObject->pc += 3;
}

/* Command 97: Somebody leaves. */
void evCharLeave(void) {
    charLeave(scriptArg(1));
    gScriptObject->pc += 3;
}

/* Command 98: variable = place in the party, -1: not in it */
void evVarPartyPlace(void) {
    s32 v = scriptArg(3);
    s32 i;

    for (i = 0; i < 3; i++) {
        if (v == gParty[i]) {
            variableSet(scriptArgU16(1), i);
            gScriptObject->pc += 5;
            return;
        }
    }
    variableSet(scriptArgU16(1), -1);
    gScriptObject->pc += 5;
}

/* Command D7: End a program (an effect) with this name of four letters, "0000": all. */
void evTaskEnd(void) {
    s32 pc = gScriptObject->pc;
    s32 key;
    Resource *res;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    if (key == 0x30303030) {
        cameraScriptEndByName(0);
        timelineEnd(0);
    } else {
        res = resourceFind(0x10, key);
        if (res != 0) {
            timelineEnd(res);
        }
    }
    gScriptObject->pc += 5;
}

/* Command D3: Start a program with this name. */
void evTaskStart(void) {
    s32 pc = gScriptObject->pc;
    s32 key;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    if (resourceFind(0x10, key) != 0) {
        timelineStartByName(key);
    }
    gScriptObject->pc += 5;
}

/* Command B6: Start the particles with this name of four letters. */
void evParticlesStart(void) {
    s32 pc = gScriptObject->pc;
    s32 key;
    Resource *res;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    res = resourceFind(10, key);
    if (res != 0) {
        genStart(res);
    }
    gScriptObject->pc += 5;
}

/* Command DE: ... at a bone of an object. */
void evParticlesAtBone(void) {
    SVECTOR *place;
    MATRIX *m;
    s32 n = scriptArgObject(5);

    if (n != 0xFF) {
        s32 pc = gScriptObject->pc;
        s32 key;
        Resource *res;

        key = gScriptCode[pc + 1];
        key |= gScriptCode[pc + 2] << 8;
        key |= gScriptCode[pc + 3] << 16;
        key |= gScriptCode[pc + 4] << 24;
        res = resourceFind(10, key);
        if (res != 0) {
            actorGetPoint(gMapObjects[n].actor, scriptArg(6), (s32 *)&place, &m);
            m->t[0] += place->vx;
            m->t[1] += place->vy;
            m->t[2] += place->vz;
            genSetMatrix(res, m);
            genStart(res);
        }
    }
    gScriptObject->pc += 8;
}

/* Command 9B: ... at the object. */
void evParticlesAtObject(void) {
    s32 i = scriptArgObject(5);
    s32 key;
    Resource *res;

    if (i != 0xFF) {
        s32 pc = gScriptObject->pc;

        key = gScriptCode[pc + 1];
        key |= gScriptCode[pc + 2] << 8;
        key |= gScriptCode[pc + 3] << 16;
        key |= gScriptCode[pc + 4] << 24;
        res = resourceFind(10, key);
        if (res != 0) {
            genSetMatrix(res, (MATRIX *)((s32)gMapObjects[i].actor->bones + 0x24));
            genStart(res);
        }
    }
    gScriptObject->pc += 6;
}

/* End particles, "0000": all. Those in the air vanish at once, or only no new ones come. */
void scriptParticlesEnd(s32 atOnce) {
    s32 pc = gScriptObject->pc;
    s32 key;
    Resource *res;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    res = 0;
    if (key == 0x30303030) {
        while ((res = resourceFindNext(res, 10, 0)) != 0) {
            genKill(res);
            genSetOff(resourceData(res), 1);
        }
    } else {
        res = resourceFind(10, key);
        if (res != 0) {
            if (atOnce == 0) {
                genStop(res);
            } else {
                genKill(res);
            }
        }
    }
    gScriptObject->pc += 5;
}

/* Command E7: End particles at once. */
void evParticlesKill(void) {
    scriptParticlesEnd(1);
}

/* Command 9C: Make no new particles. */
void evParticlesStop(void) {
    scriptParticlesEnd(0);
}

/* Which of the party an object is, -1: none. */
s32 objectPartyPlace(s32 object) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] == object) {
            return i;
        }
    }
    return -1;
}

/* ... in the party as it was before it was sorted for a scene. */
s32 objectPartyPlaceOld(s32 object) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjectsBefore[i] == object) {
            return i;
        }
    }
    return -1;
}

/* Command 9A: If this object is somebody in the party, but not this character. */
void evIfNotThisChar(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] == gScriptObjectIndex) {
            if (gParty[i] == scriptArg(1)) {
                gScriptObject->pc = scriptArgU16(3);
            } else {
                gScriptObject->pc += 5;
            }
            return;
        }
    }
    gScriptObject->pc += 5;
}

/* Command 99: variable = character at a place of the party */
void evVarPartyChar(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, gParty[scriptArg(3)]);
    gScriptObject->pc += 5;
}

/* Command 93: 0: it has a shadow, 1: it has none. */
void evNoShadow(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags &= ~0x400;
    } else {
        c->flags |= 0x400;
    }
    gScriptObject->pc += 2;
}

/* Command 8E: Flag 0x100; nothing that uses it has been found. */
void evFlag100(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags |= 0x100;
    } else {
        c->flags &= ~0x100;
    }
    gScriptObject->pc += 2;
}

/* Command 24: variable = angle of a direction */
void evVarAngle(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;
    s32 a = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    s32 b = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);

    variableSet(v, (s16)ratan2(a, b));
    gScriptObject->pc += 8;
}

/* Command 1E: variable = random, 0 to 0x7FFF */
void evVarRand(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, rand());
    gScriptObject->pc += 3;
}

/* Command 1F: variable = random, 0 to n */
void evVarRandMax(void) {
    s32 r = rand();
    s32 v = (r * (scriptArg(3) + 1)) >> 15;

    variableSet(scriptArgU16(1), v);
    gScriptObject->pc += 5;
}

/* Command 1D: variable >>= n */
void evVarShiftRight(void) {
    s32 x = variableGet(scriptArgU16(1));

    x >>= scriptArg(3);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 5;
}

/* Command 1C: variable <<= n */
void evVarShiftLeft(void) {
    s32 x = variableGet(scriptArgU16(1));

    x <<= scriptArg(3);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 5;
}

/* Command 20: variable *= n */
void evVarMul(void) {
    s32 x = variableGet(scriptArgU16(1));

    x *= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 21: variable /= n; by 0 is by 1 */
void evVarDiv(void) {
    s32 x = variableGet(scriptArgU16(1));
    s32 d = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);

    if (d == 0) {
        d = 1;
    }
    x /= d;
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 1B: variable ^= n */
void evVarXor(void) {
    s32 x = variableGet(scriptArgU16(1));

    x ^= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 1A: variable |= n */
void evVarOr(void) {
    s32 x = variableGet(scriptArgU16(1));

    x |= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 19: variable &= n */
void evVarAnd(void) {
    s32 x = variableGet(scriptArgU16(1));

    x &= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 18: variable-- */
void evVarDec(void) {
    s32 v = variableGet(scriptArgU16(1)) - 1;

    variableSet(scriptArgU16(1), v);
    gScriptObject->pc += 3;
}

/* Command 17: variable++ */
void evVarInc(void) {
    s32 v = variableGet(scriptArgU16(1)) + 1;

    variableSet(scriptArgU16(1), v);
    gScriptObject->pc += 3;
}

/* Command 16: Clear a bit of a variable. */
void evVarClearBit(void) {
    s32 x = variableGet(scriptArgU16(1));

    x &= ~(1 << scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40));
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 15: Set a bit of a variable. */
void evVarSetBit(void) {
    s32 x = variableGet(scriptArgU16(1));

    x |= 1 << scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 14: variable -= n */
void evVarSub(void) {
    s32 x = variableGet(scriptArgU16(1));

    x -= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 13: variable += n */
void evVarAdd(void) {
    s32 x = variableGet(scriptArgU16(1));

    x += scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 12: variable = 0 */
void evVarZero(void) {
    variableSet(scriptArgU16(1), 0);
    gScriptObject->pc += 3;
}

/* Command 11: variable = 1 */
void evVarOne(void) {
    variableSet(scriptArgU16(1), 1);
    gScriptObject->pc += 3;
}

/* Command 10: variable = n */
void evVarSet(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40));
    gScriptObject->pc += 6;
}

/* Place in the party of a character, -1: none. */
s32 charPartyPlace(s32 character) {
    s32 i;

    if (character == 0xFF) {
        return -1;
    }
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            return -1;
        }
        if (gParty[i] == character) {
            return i;
        }
    }
    return -1;
}

/* Character that an argument means: 0xFF, 0xFE, 0xFD: the third, second, first of the party. */
s32 scriptCharNumber(s32 n) {
    if (n == 0xFF) {
        return gPartyChar2;
    }
    if (n == 0xFE) {
        return gPartyChar1;
    }
    if (n == 0xFD) {
        return gParty[0];
    }
    if (n == 0xFC) {
        return 0xFF;
    }
    if (n < 0x2C) {
        return n;
    }
    return 0xFF;
}

/* Command 2F: Look in one of eight directions. */
void evLook8(void) {
    FieldObject *c = gScriptObject;
    s32 f;
    s32 v = gScriptCode[c->pc + 1];

    f = gAreaIsSetUp;
    c->angle = ((v << 9) & 0xFFF) | 0x8000;
    if (f == 0) {
        c->state.w |= 0x4000;
    }
    gScriptObject->pc += 2;
}

/* Command 30: Look in a direction. */
void evLookAngle(void) {
    FieldObject *p, *q;
    s32 v;

    v = scriptArg(1);
    p = gScriptObject;
    p->angle = (s16)((v & 0xFFF) | 0x8000);
    if (gAreaIsSetUp == 0) {
        p->state.w = (s32)p->state.w | 0x4000;
    }
    q = gScriptObject;
    q->pc = q->pc + 3;
}

/* Command 32: Turn right or left. */
void evTurnBy(void) {
    s32 a = scriptArg(2);
    FieldObject *c;

    if (a >= 0x800) {
        a -= 2;
    }
    c = gScriptObject;
    if (gScriptCode[c->pc + 1] == 0) {
        c->angle = ((c->angle + a) & 0xFFF) | 0x8000;
    } else {
        c->angle = ((c->angle - a) & 0xFFF) | 0x8000;
    }
    if (gAreaIsSetUp == 0) {
        gScriptObject->state.w |= 0x4000;
    }
    gScriptObject->pc += 4;
}

/* Command 34: Draw it or not; it is there all the same. */
void evDraw(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->state.w |= 0x20000000;
        c->flags &= ~0x20;
    } else {
        c->flags |= 0x20;
    }
    gScriptObject->pc += 2;
}

/* Command 36: An object is there or not; its motion starts anew. */
void evObjectExists(void) {
    s32 id = scriptArgObject(2);

    if (id != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1]) {
            gFieldMap.objects[id].flags &= ~0x10;
            if (!(gFieldMap.objects[id].flags & 0x4000)) {
                gFieldMap.objects[id].motion = gFieldMap.objects[id].standMotion;
                gFieldMap.objects[id].state2.w |= 0x100;
                gFieldMap.objects[id].lastMotion = 0;
                actorStartMotion(gFieldMap.objects[id].actor, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 8);
                actorUpdateMotion(gFieldMap.objects[id].actor);
                if (gFieldMap.objects[id].state.bit.split) {
                    actorStartMotion(gFieldMap.objects[id].actor2, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 8);
                    actorUpdateMotion(gFieldMap.objects[id].actor2);
                }
            }
        } else {
            gMapObjects[id].flags |= 0x10;
        }
    }
    gScriptObject->pc += 3;
}

/* Command 37: 1: the leader can touch it. */
void evTouchable(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags |= 0x2;
    } else {
        c->flags &= ~0x2;
    }
    gScriptObject->pc += 2;
}

/* Command 38: 1: touching it starts its script. */
void evTouchStarts(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags |= 0x4;
    } else {
        c->flags &= ~0x4;
    }
    gScriptObject->pc += 2;
}

/* Command 39: 1: one can talk to it. */
void evTalkable(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags |= 0x8;
    } else {
        c->flags &= ~0x8;
    }
    gScriptObject->pc += 2;
}

/* Command A8: Let the picture appear, or turn it black, in some frames. */
void evFadeBlack(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        fadeInFromBlack(scriptArg(2));
    } else {
        fadeOutToBlack(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command A7: For the developers: move the window with the picture. */
void evDbgScreenWindow(void) {
    DVECTOR v;
    RECT r;

    if (gDevMachine != 0) {
        gDevScreenWindow[0] = scriptArg(1);
        gDevScreenWindow[1] = scriptArg(3);
        gDevScreenWindow[2] = scriptArg(5);
        gDevScreenWindow[3] = scriptArg(7);
        r.x = gDevScreenWindow[0];
        r.y = gDevScreenWindow[1];
        r.w = gDevScreenWindow[2];
        r.h = gDevScreenWindow[3];
        toolsSetArea(&r);
        v.vx = gDevScreenWindow[0];
        v.vy = gDevScreenWindow[1];
        toolsSetPoint(v);
    }
    gScriptObject->pc += 9;
}

/* Command A6: gDevFlagA6 off or on; nobody reads it. */
void evUnusedFlag(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        gDevFlagA6 = 1;
    } else {
        gDevFlagA6 = 0;
    }
    gScriptObject->pc += 2;
}

/* Command B5: Speed at which the floors carry somebody. */
void evFloorCarrySpeed(void) {
    gField.carrySpeed = scriptArg(1);
    gScriptObject->pc += 3;
}

/* 0: the party has it. Below 0x200: an item, below 0x400: an element, below 0x440: a key item. */
s32 thingOwned(s32 thing) {
    if (thing < 0x400) {
        if (thingFindLine(thing) != -1) {
            return 0;
        }
        return -1;
    }
    if (thing < 0x440) {
        if (keyItemOwned(thing - 0x401) != 0) {
            return 0;
        }
    }
    return -1;
}

/* Its line in the list, or a free one. */
s32 thingFindOrMakeLine(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        if (thing == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == thing && gSave.itemCounts[i] != 0) {
                return i;
            }
        }
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == 0) {
                gSave.itemCounts[i] = 0;
                return i;
            }
            if (gSave.itemCounts[i] == 0) {
                gSave.items[i] = 0;
                return i;
            }
        }
        return -1;
    }
    if (thing == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == thing - 0x200 && gSave.elementCounts[i] != 0) {
            return i;
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == 0) {
            gSave.elementCounts[i] = 0;
            return i;
        }
        if (gSave.elementCounts[i] == 0) {
            gSave.elements[i] = 0;
            return i;
        }
    }
    return -1;
}

/* Give elements, 99 at most. */
void elementsGive(s32 element, s32 count, s32 atLeastOne) {
    s32 i;
    u32 n;

    if (element != -1) {
        i = thingFindOrMakeLine(element + 0x200);
        if (i != -1) {
            gSave.elements[i] = element;
            if (atLeastOne != 0) {
                n = (u16)element;
                do { } while (0); /* FAKE */
                if (!((gSave.elementsSeen[n >> 3] >> (n & 7)) & 1)) {
                    count = 1;
                }
            }
            gSave.elementCounts[i] += count;
            if (gSave.elementCounts[i] >= 99) {
                gSave.elementCounts[i] = 99;
            }
            if (gSave.elementCounts[i] == 0) {
                gSave.elements[i] = 0;
            }
        }
    }
}

/* Its line in the list, -1: none; 0x200 more for elements. */
s32 thingFindLine(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        if (thing == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == thing && gSave.itemCounts[i] != 0) {
                return i;
            }
        }
        return -1;
    }
    if (thing == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == thing - 0x200 && gSave.elementCounts[i] != 0) {
            return i + 0x200;
        }
    }
    return -1;
}

/* Give items, 99 at most. */
void itemsGive(s32 item, s32 count) {
    if (item != -1) {
        s32 i = thingFindOrMakeLine(item);

        if (i != -1) {
            gSave.items[i] = item;
            if ((u8)(gSave.itemCounts[i] += count) >= 100) {
                gSave.itemCounts[i] = 99;
            }
        }
    }
}

/* Give one thing; of the elements 0x61 to 0x6B five. */
void thingGive(s32 thing) {
    if (thing < 0x200) {
        itemsGive(thing, 1);
    } else if (thing < 0x400) {
        if (thing >= 0x261 && thing < 0x26C) {
            elementsGive(thing - 0x200, 5, 0);
        } else {
            elementsGive(thing - 0x200, 1, 0);
        }
    } else if (thing < 0x440) {
        keyItemSet(thing - 0x400, 1);
    }
}

/* Take one away. */
void thingTake(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        i = thingFindLine(thing);
        if (i != -1) {
            if (gSave.itemCounts[i] == 1) {
                gSave.items[i] = 0;
                gSave.itemCounts[i] = 0;
            } else {
                gSave.itemCounts[i]--;
            }
        }
    } else if (thing < 0x400) {
        i = thingFindLine(thing);
        if (i != -1) {
            i -= 0x200;
            if (gSave.elementCounts[i] == 1) {
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            } else {
                gSave.elementCounts[i]--;
            }
        }
    } else if (thing < 0x440) {
        keyItemSet(thing - 0x400, 0);
    }
}

/* Command BC: If the party has this much money: gSaveMoney is gSave.money. */
void evIfMoney(void) {
    FieldObject *c = gScriptObject;
    s32 pc = c->pc;
    s32 key;

    key = gScriptCode[pc + 1];
    key += gScriptCode[pc + 2] << 8;
    key += gScriptCode[pc + 3] << 16;
    key += gScriptCode[pc + 4] << 24;
    if (gSaveMoney >= key) {
        c->pc = pc + 7;
    } else {
        gScriptObject->pc = scriptArgU16(5);
    }
}

/* Command BD: Give or take money, 9999999 at most. */
void evMoney(void) {
    s32 a = scriptArg(2);
    SaveData *p = &gSave;
    s32 v;

    v = p->money;
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        v += a;
        if (0x98967F < v) {
            v = 0x98967F;
        }
    } else {
        v -= a;
        if (v < 0) {
            v = 0;
        }
    }
    p->money = v;
    __asm__ volatile("" ::: "memory"); /* FAKE: keeps the order */
    gScriptObject->pc += 4;
}

/* Command BB: Give or take a thing. */
void evThingGiveTake(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        thingGive(scriptArg(2));
    } else {
        thingTake(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command D5: variable = how many of a thing */
void evVarThingCount(void) {
    s32 r = 0;
    s32 a = scriptArg(3);
    s32 i;

    if (a < 0x200) {
        i = thingFindLine(a);
        if (i != -1) {
            r = gSave.itemCounts[i];
        }
    } else if (a < 0x400) {
        i = thingFindLine(a);
        if (i != -1) {
            r = gSave.elementCounts[i - 0x200];
        }
    } else if (a < 0x440) {
        if (keyItemOwned(a - 0x401)) {
            r = 1;
        }
    }
    variableSet(scriptArgU16(1), r);
    gScriptObject->pc += 5;
}

/* Command B4: If the party has a thing. */
void evIfThing(void) {
    if (thingOwned(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command B3: If an object is on the screen. */
void evIfOnScreen(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF && !(gMapObjects[v].flags & 0x8000)) {
        gScriptObject->pc += 4;
    } else {
        gScriptObject->pc = scriptArgU16(2);
    }
}

/* Command B2: Sort the party by number of the character, with one of them in front, for a scene; and back. */
void evPartySort(void) {
    s32 i, j, t, u;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (gField.bits.bit.partySorted == 0) {
            gScriptObject->pc += 2;
            return;
        }
        for (i = 0; i < 3; i++) {
            gPartyObjects[i] = gPartyObjectsBefore[i];
            gParty[i] = gPartyBefore[i];
        }
        gField.leader = gField.leaderBefore;
        gField.bits.bit.partySorted = 0;
        gScriptObject->pc += 2;
    } else {
        if (gField.bits.bit.partySorted == 1) {
            gScriptObject->pc += 4;
            return;
        }
        gField.bits.bit.partySorted = 1;
        t = scriptArg(2);
        for (i = 0; i < 3; i++) {
            gPartyObjectsBefore[i] = gPartyObjects[i];
            gPartyBefore[i] = gParty[i];
        }
        for (j = 0; j < 3; j++) {
            for (i = 0; i < 2; i++) {
                if (gParty[i + 1] == t || (gParty[i] != t && gParty[i + 1] < gParty[i])) {
                    u = gPartyObjects[i + 1];
                    gPartyObjects[i + 1] = gPartyObjects[i];
                    gPartyObjects[i] = u;
                    u = gParty[i + 1];
                    gParty[i + 1] = gParty[i];
                    gParty[i] = u;
                }
            }
        }
        gField.leaderBefore = gField.leader;
        gScriptObject->pc += 4;
    }
    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF) {
            gFieldMap.objects[gPartyObjects[i]].flags &= ~1;
            if (gFieldMap.objects[gPartyObjects[i]].character == gParty[0]) {
                gField.leader = gPartyObjects[i];
                gFieldMap.objects[gPartyObjects[i]].flags |= 1;
            }
        }
    }
}

/* Command B1: Fall to the floor, faster and faster. The first call sets the speed to 0. */
void evFall(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->fall = 0;
        c->pc += 2;
    } else {
        c->fall += 0x4000;
        c->dy += c->fall >> 16;
        if (c->dy > 0) {
            c->dy = 0;
            c->pc += 2;
        }
    }
}

/* Command B0: Height above the floor. */
void evHeight(void) {
    gScriptObject->dy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* Command AF: How a layer of the background moves by itself. */
void evLayerSpeed(void) {
    s32 a = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
    s32 b = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    s32 i = scriptArg(6);

    if (i < gFieldLayerCount) {
        gLayerSpeeds[i].vx = a;
        gLayerSpeeds[i].vy = b;
    }
    gScriptObject->pc += 8;
}

/* Command AE: 1: the leader can use a key item on it. */
void evTakesKeyItem(void) {
    gScriptObject->state.bit.takesKeyItem = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command A4: Depth of the water. */
void evWaterDepth(void) {
    gField.waterDepth = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command CF: How fast an object turns. */
void evObjectTurnSpeed(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        gMapObjects[v].turnSpeed = scriptArg(2);
    }
    gScriptObject->pc += 4;
}

/* Command A5: How fast it turns. */
void evTurnSpeed(void) {
    s16 v = scriptArg(1);

    gScriptObject->turnSpeed = v;
    gScriptObject->pc += 3;
}

/* Command C4: Wait until the motion of an object is over. */
void evMotionWait(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF && !(gMapObjects[v].flags & 0x4000) && !((gMapObjects[v].state2.w >> 8) & 1)) {
        gScriptWaits = 1;
    } else {
        gScriptObject->pc += 2;
    }
}

/* Command 3C: Start a motion. */
void evMotion(void) {
    s32 v;
    FieldObject *c;

    if (gFirstFrames != 0) {
        gScriptWaits = 1;
        return;
    }
    v = scriptArg(1);
    if (v == 0xFF) {
        gScriptObject->lastMotion = -1;
    } else {
        gScriptObject->motion = v;
    }
    c = gScriptObject;
    if (!((s32)c->flags & 0x4000)) {
        s32 n = gCommandsLeft;

        c->actor->vars[0] = 0;
        gCommandsLeft = n + 1;
        c->state2.w &= ~0x100;
    }
    gScriptObject->pc += 3;
}

/* Command A9: Start a motion of another object. */
void evObjectMotion(void) {
    s32 n, v;

    if (gFirstFrames != 0) {
        gScriptWaits = 1;
        return;
    }
    n = scriptArgObject(1);
    if (n != 0xFF) {
        FieldMap *g;

        v = scriptArg(2);
        if (v == 0xFF) {
            gMapObjects[n].lastMotion = -1;
        } else {
            gMapObjects[n].motion = v;
        }
        g = &gFieldMap;
        if (!(g->objects[n].flags & 0x4000)) {
            g->objects[n].actor->vars[0] = 0;
            g->objects[n].state2.w &= ~0x100;
        }
        gCommandsLeft++;
    }
    gScriptObject->pc += 4;
}

/* Command A1: Color of an object. */
void evObjectColor(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        gFieldMap.objects[i].r = scriptArg(2);
        gFieldMap.objects[i].g = scriptArg(4);
        gFieldMap.objects[i].b = scriptArg(6);
    }
    gScriptObject->pc += 8;
}

/* Command D2: After a battle: if it is won, the object vanishes and its switch is turned on. */
void evBattleResult(void) {
    gCommandsLeft += 0x40;
    if (gBattleResult < 2) {
        FieldObject *c = gScriptObject;

        c->flags |= 0x30;
        c->pc += 4;
        areaBitSet(c->beaten);
    } else {
        gScriptObject->pc += 1;
    }
}

/* Where the music is now. */
s32 songGetPlace(void) {
    if (gSongNumber == -1) {
        return 0;
    }
    return *(s16 *)(gSong + 0x56);
}

/* Command C9: Battle by its number + 0x200: which, where, flags (1: the music goes on, 0x40: song 0x31 and not 0x14). */
void evBattle200(void) {
    s32 flags;

    if (gFaceWaits == 1) {
        gScriptWaits = 1;
        return;
    }
    gBattleWanted = 1;
    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gScriptObject->state.w |= 1;
    gField.bits.w |= 2;
    gBattleFlags = flags = scriptArg(5);
    if (gBattlePrepared == 0) {
        if ((songNeedsPieces(0x14) == 1 || (flags & 0x40)) && !(flags & 1)) {
            gSongInPieces = 1;
            gSongPlaceBefore = songGetPlace();
            gSongBefore = gSongNumber;
            songKeep();
            if (flags & 0x40) {
                songChange(0x31, 0, 0);
            } else {
                songChange(0x14, 0, 0);
            }
            gBattlePrepared = 1;
            gScriptWaits = 1;
            gBattleSongLoading = 0;
            return;
        }
    }
    fieldSoundsHush();
    soundStop(0, 0xFFFFFE);
    if (gBattlePrepared == 0) {
        gSongPlaceBefore = songGetPlace();
        gSongBefore = gSongNumber;
        if (!(flags & 1)) {
            songKeep();
            gBattleKeepsSong = 0;
            battleSongLoad(2);
            gBattleSongLoading = 1;
        } else {
            gBattleKeepsSong = 0xFF;
            gBattleSongLoading = 0;
            if (gDevEndlessElements == 0) {
                battleLoad();
            }
        }
    } else {
        songVolume(0, 0x7F);
        gBattleKeepsSong = 0xFF;
        if (gDevEndlessElements == 0) {
            battleLoad();
        }
    }
    gPartyObjectNumbers[0] = *(u8 *)&gScriptObjectIndex;
    if (gField.fighter == -1) {
        gMonsterObjects[0] = *(u8 *)&gField.leader;
    } else {
        gMonsterObjects[0] = *(u8 *)&gField.fighter;
    }
    if (resourceFind(0x10, 0x74636E65 /* "enct" */) != 0) {
        timelineStartByName(0x74636E65);
    }
    gBattleStarts = 1;
    gEncounter = scriptArg(1) + 0x200;
    gBattleGround = scriptArg(3);
    gScriptWaits = 1;
    gScriptObject->pc += 7;
}

/* Command A3: ... by its number. */
void evBattle(void) {
    s32 flags;

    if (gFaceWaits == 1) {
        gScriptWaits = 1;
        return;
    }
    gBattleWanted = 1;
    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gScriptObject->state.w |= 1;
    gField.bits.w |= 2;
    gBattleFlags = flags = scriptArg(5);
    if (gBattlePrepared == 0) {
        if ((songNeedsPieces(0x14) == 1 || (flags & 0x40)) && !(flags & 1)) {
            gSongInPieces = 1;
            gSongPlaceBefore = songGetPlace();
            gSongBefore = gSongNumber;
            songKeep();
            if (flags & 0x40) {
                songChange(0x31, 0, 0);
            } else {
                songChange(0x14, 0, 0);
            }
            gBattlePrepared = 1;
            gScriptWaits = 1;
            gBattleSongLoading = 0;
            return;
        }
    }
    fieldSoundsHush();
    soundStop(0, 0xFFFFFE);
    if (gBattlePrepared == 0) {
        gSongPlaceBefore = songGetPlace();
        gSongBefore = gSongNumber;
        if (!(flags & 1)) {
            songKeep();
            gBattleKeepsSong = 0;
            battleSongLoad(2);
            gBattleSongLoading = 1;
        } else {
            gBattleKeepsSong = 0xFF;
            gBattleSongLoading = 0;
            if (gDevEndlessElements == 0) {
                battleLoad();
            }
        }
    } else {
        gBattleKeepsSong = 0xFF;
        gBattleSongLoading = 0;
        songVolume(0, 0x7F);
        if (gDevEndlessElements == 0) {
            battleLoad();
        }
    }
    gPartyObjectNumbers[0] = *(u8 *)&gScriptObjectIndex;
    if (gField.fighter == -1) {
        gMonsterObjects[0] = *(u8 *)&gField.leader;
    } else {
        gMonsterObjects[0] = *(u8 *)&gField.fighter;
    }
    if (resourceFind(0x10, 0x74636E65 /* "enct" */) != 0) {
        timelineStartByName(0x74636E65);
    }
    gBattleStarts = 1;
    gEncounter = scriptArg(1);
    gBattleGround = scriptArg(3);
    gScriptWaits = 1;
    gScriptObject->pc += 7;
}

/* Command A2: Speed of an object, * 16. */
void evObjectSpeed16(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        gMapObjects[v].speed = scriptArg(2) << 4;
    }
    gScriptObject->pc += 4;
}

/* Command FE 0F: Speed of an object. */
void evObjectSpeed(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        gMapObjects[v].speed = scriptArg(2);
    }
    gScriptObject->pc += 4;
}

/* Command FE 0E: Speed. */
void evSpeed(void) {
    s16 v = scriptArg(1);

    gScriptObject->speed = v;
    gScriptObject->pc += 3;
}

/* Command 41: Speed, * 16. */
void evSpeed16(void) {
    s32 v = scriptArg(1);

    gScriptObject->speed = v << 4;
    gScriptObject->pc += 3;
}

/* Command 3F: Go to x, z, y, through the air; the ways are in objectFlyTo, objectWalkTo, objectWalkToObject and objectFlyToObject. */
void evFlyTo(void) {
    FieldObject *c = gScriptObject;

    c->scripts[c->slot].left = -1;
    objectFlyTo(9);
}

/* Command 42: Walk to x, z. */
void evWalkTo(void) {
    FieldObject *c = gScriptObject;

    c->scripts[c->slot].left = -1;
    objectWalkTo(9);
}

/* Command 43: ... for some frames at most. */
void evWalkToTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(7);
        FieldObject *c = gScriptObject;

        c->scripts[c->slot].left = v;
    }
    objectWalkTo(0xB);
}

/* Command 44: Walk to an object. */
void evWalkToObject(void) {
    FieldObject *c = gScriptObject;

    c->scripts[c->slot].left = -1;
    objectWalkToObject(3);
}

/* Command 45: ... for some frames at most. */
void evWalkToObjectTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(3);
        FieldObject *c = gScriptObject;

        c->scripts[c->slot].left = v;
    }
    objectWalkToObject(5);
}

/* Command B8: Walk to an object, up and down too. */
void evFlyToObject(void) {
    FieldObject *c = gScriptObject;

    c->scripts[c->slot].left = -1;
    objectFlyToObject(3);
}

/* Command B9: ... for some frames at most. */
void evFlyToObjectTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(3);
        FieldObject *c = gScriptObject;

        c->scripts[c->slot].left = v;
    }
    objectFlyToObject(5);
}

/* Command 40: Go to x, z, y, for some frames at most. */
void evFlyToTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(9);
        FieldObject *c = gScriptObject;

        c->scripts[c->slot].left = v;
    }
    objectFlyTo(0xB);
}

/* Fly to an object, until the two circles touch. `length`: of the whole command. Its last two bytes (01 and the kind) are run again in each frame. */
void objectFlyToObject(s32 length) {
    VECTOR v, o;
    s32 speed, n, d, dx, dy, dz;

    speed = objectGetSpeed(gScriptObject);
    gScriptObject->flags |= 0x40;
    gScriptObject->state.bit.moved = 1;
    n = scriptArgObject(2);
    if (n != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            gScriptObject->pc += length;
            return;
        }
        dx = gMapObjects[n].x.h.hi;
        dz = gMapObjects[n].z.h.hi;
        dy = gMapObjects[n].y.h.hi;
        (gScriptObject->goals + gScriptObject->slot)->vx = dx;
        (gScriptObject->goals + gScriptObject->slot)->vy = dy;
        (gScriptObject->goals + gScriptObject->slot)->vz = dz;
        dx -= ((s16 *)&gScriptObject->x.w)[1];
        dz -= ((s16 *)&gScriptObject->z.w)[1];
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(dz, dx) & 0xFFF) | 0x8000;
        }
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
        d = length3(gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1], gScriptObject->goals[gScriptObject->slot].vy - ((s16 *)&gScriptObject->y.w)[1], gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1]) << 4;
        if (!(speed * 2 + (gMapObjects[n].radius + gScriptObject->radius * 16) < d)) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            if (gScriptObject->state.bit.groundInAir) {
                objectFindFloor(gScriptObjectIndex, 0);
            }
            gScriptObject->pc += 3;
        } else {
            v.vx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
            v.vy = gScriptObject->goals[gScriptObject->slot].vy - ((s16 *)&gScriptObject->y.w)[1];
            v.vz = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
            VectorNormal(&v, &o);
            gScriptObject->x.w += o.vx * speed;
            gScriptObject->y.w += o.vy * speed;
            gScriptObject->z.w += o.vz * speed;
            if (gScriptObject->state.bit.groundInAir) {
                objectFindFloor(gScriptObjectIndex, 0);
            }
            gScriptWaits++;
            if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
                gScriptObject->pc += 3;
            }
        }
        gScriptObject->scripts[gScriptObject->slot].left--;
    } else {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            s32 k = gScriptObject->pc + 3;

            gScriptObject->pc = k + length;
        } else {
            gScriptObject->pc += 3;
        }
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
    }
}

/* Fly to x, z, y (kind 2: that far from here). */
void objectFlyTo(s32 length) {
    VECTOR v, o;
    s32 speed, x, y, z, d;

    speed = objectGetSpeed(gScriptObject);
    gScriptObject->flags |= 0x40;
    gScriptObject->state.bit.moved = 1;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40);
        y = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        if (gScriptCode[gScriptObject->pc + 1] == 2) {
            x += ((s16 *)&gScriptObject->x.w)[1];
            y += ((s16 *)&gScriptObject->y.w)[1];
            z += ((s16 *)&gScriptObject->z.w)[1];
        }
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = y;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += length;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - ((s16 *)&gScriptObject->z.w)[1], x - ((s16 *)&gScriptObject->x.w)[1]) & 0xFFF) | 0x8000;
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    d = length3(gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1], gScriptObject->goals[gScriptObject->slot].vy - ((s16 *)&gScriptObject->y.w)[1], gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1]) << 4;
    if (!(speed < d)) {
        gScriptObject->x.w = gScriptObject->goals[gScriptObject->slot].vx << 16;
        gScriptObject->y.w = gScriptObject->goals[gScriptObject->slot].vy << 16;
        gScriptObject->z.w = gScriptObject->goals[gScriptObject->slot].vz << 16;
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
    } else {
        v.vx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
        v.vy = gScriptObject->goals[gScriptObject->slot].vy - ((s16 *)&gScriptObject->y.w)[1];
        v.vz = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
        VectorNormal(&v, &o);
        gScriptObject->x.w += o.vx * speed;
        gScriptObject->y.w += o.vy * speed;
        gScriptObject->z.w += o.vz * speed;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Is something going on? Each of these returns -1 (yes) or 0. This one: the menu, opened by a script. */
s32 busyMenu(void) {
    if (gMenuWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the menu to save after the end */
s32 busySaveAtEnd(void) {
    if (gSaveAtEndWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the menu, opened by the player */
s32 busyMenuByPlayer(void) {
    if (gMenuByPlayerWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the screen for a name */
s32 busyNameEntry(void) {
    if (gNameEntryWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the element shop */
s32 busyElementShop(void) {
    if (gElementShopWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the trader */
s32 busyTrader(void) {
    if (gTraderWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the smith */
s32 busySmith(void) {
    if (gSmithWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the start screen, the choice of a game for New Game+ */
s32 busyStartScreen(void) {
    if (gStartScreenWanted == 1) {
        return -1;
    }
    if (gNewGamePlusWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... a character's model is being loaded */
s32 busyPartyModel(void) {
    if (gPartyModelLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... a song is being loaded */
s32 busySong(void) {
    if (gSongChangeStep != -1) {
        return -1;
    }
    return 0;
}

/* ... the area changes */
s32 busyAreaChange(void) {
    if (gAreaChangeWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... a movie */
s32 busyMovie(void) {
    if (gMovieWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... a face for a window is being loaded */
s32 busyFace(void) {
    if (gFaceLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... motions are being loaded */
s32 busyMotions(void) {
    if (gMotionsLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... a battle begins */
s32 busyBattle(void) {
    if (gBattleStarts != 0) {
        return -1;
    }
    return 0;
}

/* ... another picture for the windows is being loaded */
s32 busyWindowPicture(void) {
    if (gWindowPictureLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... the choice of the party */
s32 busyPartyScreen(void) {
    if (gPartyScreenWanted != 0) {
        return -1;
    }
    return 0;
}

/* ... the choice of three monsters */
s32 busyMonsterScreen(void) {
    if (gMonsterMenuWanted != 0) {
        return -1;
    }
    return 0;
}

/* ... sounds are being loaded */
s32 busySounds(void) {
    if (gSoundsLoading != 0) {
        return -1;
    }
    return 0;
}

/* Tell the scripts in variable 0x4E what is busy, one bit each. */
void busyTellScripts(void) {
    s16 f = busyAreaChange() == -1;

    if (busySong() == -1) {
        f |= 2;
    }
    if (busyPartyModel() == -1) {
        f |= 4;
    }
    if (busyBattle() == -1) {
        f |= 8;
    }
    if (busyFace() == -1) {
        f |= 0x10;
    }
    if (busyMotions() == -1) {
        f |= 0x20;
    }
    variableSet(0x4E, f);
}

/* Any of them but the song and the face? */
s32 busyButSongOrFace(void) {
    if (gAreaIsSetUp != 0) {
        filesWait(0);
    }
    if (busyAreaChange() == -1) {
        return -1;
    }
    if (busyPartyModel() == -1) {
        return -1;
    }
    if (busyBattle() == -1) {
        return -1;
    }
    if (busyPartyScreen() == -1) {
        return -1;
    }
    if (busyWindowPicture() == -1) {
        return -1;
    }
    if (busyMonsterScreen() == -1) {
        return -1;
    }
    if (busySounds() == -1) {
        return -1;
    }
    if (busyTrader() == -1) {
        return -1;
    }
    if (busySmith() == -1) {
        return -1;
    }
    if (busyMenuByPlayer() == -1) {
        return -1;
    }
    if (busyMenu() == -1) {
        return -1;
    }
    if (busySaveAtEnd() == -1) {
        return -1;
    }
    if (busyNameEntry() == -1) {
        return -1;
    }
    if (busyElementShop() == -1) {
        return -1;
    }
    if (busyStartScreen() == -1) {
        return -1;
    }
    if (busyMovie() == -1) {
        return -1;
    }
    if (busyMotions() == -1) {
        return -1;
    }
    return 0;
}

/* ... but the face? */
s32 busyButFace(void) {
    if (busyButSongOrFace() == -1) {
        return -1;
    }
    if (busySong() == -1) {
        return -1;
    }
    return 0;
}

/* ... any of them at all? */
s32 busyAny(void) {
    if (busyButFace() == -1) {
        return -1;
    }
    if (busyFace() == -1) {
        return -1;
    }
    return 0;
}

/* Command DC: Where to go after a movie: area, entrance. */
void evAreaAfterMovie(void) {
    gMovie.area = scriptArg(1);
    gMovie.entrance = scriptArg(3);
    gMovie.ownArea = 1;
    gScriptObject->pc += 5;
}

/* Command 5A: Go to another area, as soon as nothing is busy: area, entrance. Variable 8 becomes the area left. */
void evAreaChange(void) {
    FieldObject *c;
    s32 v;

    gScriptObject->state.w |= 1;
    gField.bits.w |= 2;
    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    variableSet(8, gArea);
    gAreaChangeWanted = 1;
    gArea = scriptArg(1);
    v = scriptArg(3);
    c = gScriptObject;
    {
        s32 pc = c->pc;

        gEntrance = v;
        c->pc = pc + 5;
    }
}

/* Command 59: Run 64 more commands in this frame. */
void evMoreCommands(void) {
    gCommandsLeft += 0x40;
    gScriptObject->pc++;
}

/* 0: the point is inside the four corners, -1: it is not. */
s32 pointInCorners(s32 a, s32 b, s32 c, s32 d, s32 point) {
    if (NormalClip(a, b, point) < 0) {
        return -1;
    }
    if (NormalClip(b, c, point) < 0) {
        return -1;
    }
    if (NormalClip(c, d, point) < 0) {
        return -1;
    }
    if (NormalClip(d, a, point) >= 0) {
        return 0;
    }
    return -1;
}

/* Command 57: If the leader is in the zone, call a part of the script; up to four calls deep. */
void evZoneCall(void) {
    s32 k = gScriptCode[gScriptObject->pc + 1];

    if (pointInCorners(CORNER(gZones[k].v[0]), CORNER(gZones[k].v[1]), CORNER(gZones[k].v[2]), CORNER(gZones[k].v[3]), (gMapObjects[gField.leader].z.h.hi << 16) + gMapObjects[gField.leader].x.h.hi) == 0 && gScriptObject->ncalls != 4) {
        gLeaderZone = k;
        gScriptObject->calls[gScriptObject->ncalls] = gScriptObject->pc + 4;
        gScriptObject->pc = scriptArgU16(2);
        gScriptObject->ncalls++;
    } else {
        gScriptObject->pc += 4;
        gCommandsLeft++;
    }
}

/* Command 58: ... and the height of the zone is between feet and head. */
void evZoneHeightCall(void) {
    u8 *pc = (u8 *)(gScriptObject->pc + (s32)gScriptCode);
    FieldObject *q = gMapObjects;
    FieldObject *o = (FieldObject *)(gField.leader * sizeof(FieldObject) + (u32)q); /* FAKE: &gMapObjects[gField.leader] */

    if (o->y.h.hi > gZones[pc[1]].v[0].y && o->y.h.hi - o->height < gZones[pc[1]].v[0].y) {
        evZoneCall();
    } else {
        gScriptObject->pc += 4;
        gCommandsLeft++;
    }
}

/* Command 55: If the leader is in the zone. */
void evIfInZone(void) {
    s32 k = gScriptCode[gScriptObject->pc + 1];

    if (pointInCorners(CORNER(gZones[k].v[0]), CORNER(gZones[k].v[1]), CORNER(gZones[k].v[2]), CORNER(gZones[k].v[3]), (gMapObjects[gField.leader].z.h.hi << 16) + gMapObjects[gField.leader].x.h.hi) == 0) {
        gLeaderZone = k;
        gScriptObject->pc += 4;
        return;
    }
    gScriptObject->pc = scriptArgU16(2);
    gCommandsLeft++;
}

/* Command 56: ... and the height of the zone is between feet and head. */
void evIfInZoneHeight(void) {
    s32 k = gScriptCode[gScriptObject->pc + 1];

    if (gMapObjects[gField.leader].y.h.hi > gZones[k].v[0].y && gMapObjects[gField.leader].y.h.hi - gMapObjects[gField.leader].height < gZones[k].v[0].y) {
        evIfInZone();
    } else {
        gScriptObject->pc = scriptArgU16(2);
        gCommandsLeft++;
    }
}

/* Command 54: Forget the buttons that were pressed so far. */
void evButtonsForget(void) {
    gButtonsSince = 0;
    gScriptObject->pc++;
}

/* If one of these buttons is among the pressed ones. */
void scriptIfAnyButton(s32 buttons) {
    if ((u16)(scriptArgU16(1) & buttons) != 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* If exactly these buttons are pressed. */
void scriptIfButtons(s32 buttons) {
    if (scriptArgU16(1) == (u16)buttons) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 53: If exactly these buttons were held since command 54. */
void evIfButtonsSince(void) {
    scriptIfButtons(gButtonsSince);
}

/* Command 52: ... are held now. */
void evIfButtonsNow(void) {
    scriptIfButtons(gHeld);
}

/* Command 51: If one of these buttons was held since command 54. */
void evIfAnyButtonSince(void) {
    scriptIfAnyButton(gButtonsSince);
}

/* Command 50: ... is held now. */
void evIfAnyButtonNow(void) {
    scriptIfAnyButton(gHeld);
}

/* Command 4F: variable = distance of two objects */
void evVarObjectDistance(void) {
    s32 i = scriptArgObject(3);
    s32 j = scriptArgObject(4);
    s32 x0 = gMapObjects[i].x.h.hi;
    s32 z0 = gMapObjects[i].z.h.hi;
    s32 y0 = gMapObjects[i].y.h.hi;
    s32 x1 = gMapObjects[j].x.h.hi;
    s32 z1 = gMapObjects[j].z.h.hi;
    s32 y1 = gMapObjects[j].y.h.hi;
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, length3(x1 - x0, y1 - y0, z1 - z0));
    gScriptObject->pc += 5;
}

/* Command 4E: ... without the height */
void evVarObjectDistance2D(void) {
    s32 a = scriptArgObject(3);
    s32 b = scriptArgObject(4);
    s32 ax = gMapObjects[a].x.h.hi;
    s32 az = gMapObjects[a].z.h.hi;
    s32 bx = gMapObjects[b].x.h.hi;
    s32 bz = gMapObjects[b].z.h.hi;
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, length2(bx - ax, bz - az));
    gScriptObject->pc += 5;
}

/* Command 4D: variable = distance of two points */
void evVarPointDistance(void) {
    s32 a = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 0xF], 0x40);
    s32 b = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 0xF], 0x20);
    s32 c = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 0xF], 0x10);
    s32 d = scriptArgFlag(9, gScriptCode[gScriptObject->pc + 0xF], 8);
    s32 e = scriptArgFlag(0xB, gScriptCode[gScriptObject->pc + 0xF], 4);
    s32 f = scriptArgFlag(0xD, gScriptCode[gScriptObject->pc + 0xF], 2);
    s32 var = (u16)scriptArgU16(1);

    variableSet(var, length3(d - a, f - c, e - b));
    gScriptObject->pc += 0x10;
}

/* Command 4C: ... without the height */
void evVarPointDistance2D(void) {
    s32 a = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 0xB], 0x40);
    s32 b = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 0xB], 0x20);
    s32 c = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 0xB], 0x10);
    s32 d = scriptArgFlag(9, gScriptCode[gScriptObject->pc + 0xB], 0x8);
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, length2(c - a, d - b));
    gScriptObject->pc += 0xC;
}

/* Command 5D: Move the picture to x, y in some frames. 0: at once, 0x7FFF: one dot per frame. */
void evScrollTo(void) {
    s32 tx, ty, n, x0, y0;

    gField.bits.w |= 1;
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        tx = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80) << 16;
        ty = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40) << 16;
        n = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        gField.scrollLeft = n;
        if (n == 0) {
            gField.scrollX.w = tx;
            gField.scrollY.w = ty;
            gScriptObject->pc += 11;
        } else {
            x0 = gLayerScroll[0] << 16;
            y0 = gLayerScroll[1] << 16;
            gField.scrollX.w = x0;
            gField.scrollY.w = y0;
            if (n == 0x7FFF) {
                n = length2((tx - x0) >> 16, (ty - y0) >> 16);
            }
            gField.scrollLeft = n;
            gField.scrollStepX = (tx - x0) / n + 1;
            gField.scrollStepY = (ty - y0) / n + 1;
            gScriptObject->pc += 9;
        }
    } else if (gField.scrollLeft < 0) {
        gField.scrollX.w = scriptArgFlag(-7, gScriptCode[gScriptObject->pc - 1], 0x80) << 16;
        gField.scrollY.w = scriptArgFlag(-5, gScriptCode[gScriptObject->pc - 1], 0x40) << 16;
        gField.scrollStepY = 0;
        gField.scrollStepX = 0;
        gScriptObject->pc += 2;
    } else {
        gField.scrollX.w += gField.scrollStepX;
        gField.scrollY.w += gField.scrollStepY;
    }
    gField.scrollLeft--;
    gScriptWaits = 1;
}

/* Command 60: The picture follows the leader. */
void evScrollFollowLeader(void) {
    gField.followed = 0xFF;
    gScriptObject->pc++;
}

/* Command 5F: The picture follows an object. */
void evScrollFollowObject(void) {
    gField.followed = scriptArgObject(1);
    gScriptObject->pc += 2;
}

/* Command 69: If variable 0 < n (0x69 to 0x6D work with variable 0). */
void evIfVar0Less(void) {
    s32 v = scriptArg(1);

    if (variableGet(0) < v) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command CD: If variable 0 <= n. */
void evIfVar0LessEqual(void) {
    s32 v = scriptArg(1);

    if (v >= variableGet(0)) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 6A: If variable 0 > n. */
void evIfVar0Greater(void) {
    s32 v = scriptArg(1);

    if (v < variableGet(0)) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command CE: If variable 0 >= n. */
void evIfVar0GreaterEqual(void) {
    s32 v = scriptArg(1);

    if (variableGet(0) >= v) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 6B: If variable 0 == n. */
void evIfVar0Equal(void) {
    s32 v = scriptArg(1);

    if (variableGet(0) == v) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 6C: variable 0 = n; and 32 more commands in this frame. */
void evVar0Set(void) {
    gCommandsLeft += 0x20;
    variableSet(0, scriptArg(1));
    gScriptObject->pc += 3;
}

/* Command 6D: variable = variable 0 */
void evVar0Get(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, variableGet(0));
    gScriptObject->pc += 3;
}

/* Command 6E: Exchange two variables. */
void evVarSwap(void) {
    s32 a = variableGet(scriptArgU16(1));
    s32 b = variableGet(scriptArgU16(3));

    variableSet(scriptArgU16(3), a);
    variableSet(scriptArgU16(1), b);
    gScriptObject->pc += 5;
}

/* Command 6F: variable = byte of a table in the script */
void evVarTableByte(void) {
    u16 v = scriptArgU16(1) + scriptArg(5);

    variableSet(scriptArgU16(3), gScriptCode[v]);
    gScriptObject->pc += 7;
}

/* Command 70: variable = two bytes of a table in the script (0: without sign) */
void evVarTableShort(void) {
    u16 off = scriptArgU16(1) + scriptArg(5);

    if (gScriptCode[gScriptObject->pc + 7] == 0) {
        variableSet(scriptArgU16(3), gScriptCode[off] | (gScriptCode[off + 1] << 8));
    } else {
        variableSet(scriptArgU16(3), (s16)(gScriptCode[off] + (gScriptCode[off + 1] << 8)));
    }
    gScriptObject->pc += 8;
}

/* Command 71: Set a bit: number of the variable * 16 + bit. */
void evFlagBitSet(void) {
    u32 v = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);

    variableSet(idx, variableGet(idx) | bit);
    gScriptObject->pc += 4;
}

/* Command 72: Clear it. */
void evFlagBitClear(void) {
    u32 v = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);

    variableSet(idx, variableGet(idx) & ~bit);
    gScriptObject->pc += 4;
}

/* Command 73: If it is set. */
void evIfFlagBit(void) {
    u32 v = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    s32 bit = 1 << (v & 0xF);

    if (variableGet(v >> 4) & bit) {
        gScriptObject->pc += 6;
    } else {
        gScriptObject->pc = scriptArgU16(4);
    }
}

/* Command 68: Change the color of the screen: how, r, g, b, frames. */
void evScreenColor(void) {
    s32 a = scriptArg(9);
    s32 b = scriptArg(3) & 0xFF;
    s32 c = scriptArg(5) & 0xFF;
    s32 d = scriptArg(7) & 0xFF;

    screenFadeStart(1, a, b, c, d, scriptArg(1));
    gScriptObject->pc += 0xB;
}

/* Command 67: Colors of the light on the 16 kinds of floor, from a table in the script. */
void evGroundLights(void) {
    s32 i;
    u16 r = scriptArgU16(1);

    for (i = 0; i < 16; i++) {
        gField.light[i].r = gScriptCode[i * 4 + r];
        gField.light[i].g = gScriptCode[i * 4 + r + 1];
        gField.light[i].b = gScriptCode[i * 4 + r + 2];
    }
    gScriptObject->pc += 3;
}

/* Command 66: Height of the water of kind 0 to 2. */
void evWaterHeight(void) {
    s32 v = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 4], 0x80);

    gField.water[gScriptCode[gScriptObject->pc + 1]] = v;
    gScriptObject->pc += 5;
}

/* Command 64: How much lower the picture follows. */
void evFollowOffset(void) {
    gField.followDy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* One of the bytes that the scripts keep. */
s32 scriptByteGet(s32 n, s32 i) {
    switch (i) {
    case 0:
        return gScriptBytes[n][0];
    case 1:
        return gScriptBytes[n][1];
    case 2:
        return gScriptBytes[n][2];
    case 3:
        return gScriptBytes[n][3];
    }
    return 0;
}

/* Change it. (Returns nothing, but was declared as if.) */
s32 scriptByteSet(s32 n, s32 i, s32 value) {
    switch (i) {
    case 0:
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & ~0xFF) | value;
        break;
    case 1:
        value <<= 8;
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & 0xFFFF00FF) | value;
        break;
    case 2:
        value <<= 16;
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & 0xFF00FFFF) | value;
        break;
    case 3:
        value <<= 24;
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & 0x00FFFFFF) | value;
        break;
    }
}

/* Command 75: byte = n */
void evByteSet(void) {
    s32 v = scriptArg(3);

    scriptByteSet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2], v);
    gScriptObject->pc += 5;
}

/* Command 76: byte |= n */
void evByteOr(void) {
    s32 v = scriptByteGet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2]);

    v |= scriptArg(3);
    scriptByteSet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2], v);
    gScriptObject->pc += 5;
}

/* Command 77: variable = byte */
void evVarByte(void) {
    s32 v = scriptByteGet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2]);

    variableSet(scriptArgU16(3), v);
    gScriptObject->pc += 5;
}

/* Command 78: byte &= n */
void evByteAnd(void) {
    s32 v = scriptByteGet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2]);

    v &= scriptArg(3);
    scriptByteSet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2], v);
    gScriptObject->pc += 5;
}

/* Look for a free place in the party. -1: none, or already in it. */
s32 partyFindFree(s32 character, s32 *slot) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gParty[i] == character) {
            return -1;
        }
        if (gParty[i] == 0xFF) {
            *slot = i;
            return 0;
        }
    }
    return -1;
}

/* Begin to load the model and the texture of somebody in the party. */
void partyModelLoad(s32 character, s32 slot) {
    s32 size;

    fileSetDirectory(5);
    filesWait(0);
    gCharFileLoads[0].file = gSave.chars[gParty[slot]].portrait * 2 + 2;
    gCharFileLoads[0].dst = gPartyModelFiles[slot] = memAlloc(0x8800, 1, 2);
    size = fileSize(gSave.chars[gParty[slot]].portrait * 2 + 3);
    gCharFileLoads[1].file = gSave.chars[gParty[slot]].portrait * 2 + 3;
    gCharFileLoads[1].dst = gPartyMotionFiles[slot] = memAlloc(size, 1, 2);
    gCharFileLoads[2].dst = 0;
    gCharFileLoads[2].file = 0;
    fileListLoad(gCharFileLoads, 0);
    gLoadingCharacter = character;
    gLoadingSlot = slot;
}

/* Command D9: Give a character another model (clothes, for example). The second part waits for it. */
void evCharModel(void) {
    s32 portrait, character, slot;
    Character *p;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    portrait = scriptArg(3);
    character = scriptCharNumber(scriptArg(1));
    if (character != 0xFF) {
        {
            Character *base = gSave.chars; /* FAKE: `p = &gSave.chars[character]` */

            p = base + character;
        }
        if (p->portrait != portrait) {
            slot = charPartyPlace(character);
            if (slot != -1) {
                if (gPartyModelLoading == 0) {
                    p->portrait = portrait;
                    DrawSync(0);
                    gPartyModelLoading = 1;
                    partyModelLoad(character, slot);
                    gScriptWaits = 1;
                    gScriptObject->pc += 5;
                } else {
                    gScriptWaits = 1;
                }
                return;
            }
            p->portrait = portrait;
        }
    }
    gScriptObject->pc += 6;
}

/* Command DB: variable = number of the model of a character */
void evVarCharModel(void) {
    s32 i = scriptCharNumber(scriptArg(1));
    s32 v = 0;

    if (i != 0xFF) {
        v = gSave.chars[i].portrait;
    }
    variableSet(scriptArgU16(3), v);
    gScriptObject->pc += 5;
}

/* Command 7B: Put a character into the party. */
void evPartyAdd(void) {
    s32 a, slot;

    if (busyAny() != -1 && gPartyModelLoading == 0) {
        filesWait(0);
        a = scriptArg(1);
        if (a < 0x2C) {
            charJoin(a);
            if (partyFindFree(a, &slot) == 0) {
                gPartyModelLoading = 1;
                gParty[slot] = a;
                partyModelLoad(a, slot);
                gScriptObject->pc += 3;
                return;
            }
        }
        gScriptObject->pc += 4;
    } else {
        gScriptWaits = 1;
    }
}

/* Width and height of the model. */
void objectSizeFromModel(Actor *actor, FieldObject *object) {
    s16 size[4];

    actorGetModelSize(actor, size);
    if (size[0] < size[2]) {
        object->modelWidth = size[2];
    } else {
        object->modelWidth = size[0];
    }
    object->modelHeight = size[1];
}

/* Somebody new in the party: start the object that says (with command 0E) that it is this character anew, at the leader's place. */
void partyObjectStart(s32 character) {
    s32 i, pc, oldObject, oldPc, old6478;
    FieldObject *old;

    if (gAreaIsSetUp == 0) {
        old6478 = gScriptStops;
        old = gScriptObject;
        oldPc = old->pc;
        oldObject = gScriptObjectIndex;
        for (i = 0; i < gFieldMap.nobjects; i++) {
            gScriptObject = &gFieldMap.objects[i];
            gScriptObjectIndex = i;
            pc = scriptGetEntry(i, 0);
            gScriptObject->pc = pc;
            if (gScriptCode[pc] == 0xE && scriptCharNumber(gScriptCode[pc + 1]) == character) {
                objectReset(i, 1);
                gScriptObject = &gFieldMap.objects[i];
                gScriptObjectIndex = i;
                pc = scriptGetEntry(i, 2);
                gScriptObject->pc = pc;
                if (gScriptCode[pc] == 0) {
                    gScriptObject->flags |= 8;
                }
                pc = scriptGetEntry(i, 3);
                gScriptObject->pc = pc;
                if (gScriptCode[pc] == 0) {
                    gScriptObject->flags |= 4;
                }
                gScriptObject->pc = scriptGetEntry(i, 0);
                gScriptStops = 0;
                gJoinsInArea = 1;
                scriptRunCommands(0xFFFF);
                gScriptObject->x.w = gFieldMap.objects[gField.leader].x.w;
                gScriptObject->y.w = gFieldMap.objects[gField.leader].y.w;
                gScriptObject->z.w = gFieldMap.objects[gField.leader].z.w;
                gScriptObject->normal.vx = gFieldMap.objects[gField.leader].normal.vx;
                gScriptObject->normal.vy = gFieldMap.objects[gField.leader].normal.vy;
                gScriptObject->normal.vz = gFieldMap.objects[gField.leader].normal.vz;
                gScriptObject->ground = gFieldMap.objects[gField.leader].ground;
                gScriptObject->triangle = gFieldMap.objects[gField.leader].triangle;
                gScriptObject->walkAngle = gFieldMap.objects[gField.leader].walkAngle;
                gScriptObject->angle = gFieldMap.objects[gField.leader].angle;
                gScriptObject->lookAngle = gFieldMap.objects[gField.leader].lookAngle;
                gJoinsInArea = 0;
                break;
            }
        }
        gScriptStops = old6478;
        gScriptObject = old;
        old->pc = oldPc;
        gScriptObjectIndex = oldObject;
    }
}

/* Make an actor from a model. */
Actor *actorMakeFixed(void *model, s32 mode) {
    Actor *actor = memAlloc(0x1000, mode, 2);

    actorCreateAt(model, actor, (u8 *)actor + 0x1000);
    return actor;
}

/* Give an object the model of somebody in the party. */
void objectSetPartyModel(FieldObject *object, s32 slot) {
    Actor *actor;

    actor = actorMakeFixed(gCharSlots[slot].model, 0);
    object->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(object->actor, 1, 0, gCharSlots[slot].x, gCharSlots[slot].y);
    actorSetClut(object->actor, gCharSlots[slot].clutX, gCharSlots[slot].clutY);
    actorStartMotion(object->actor, objectMotionNumber(object, object->standMotion), 0);
    actorUpdateMotion(object->actor);
    actorBoneMatrices(object->actor);
    gParentMatrix = (MATRIX *)object;
    actorWorldMatrices(object->actor);
    objectSizeFromModel(object->actor, object);
    object->lastMotion = -1;
    object->unused26D = 0;
    object->state2.w |= 0x100;
    object->flags &= ~0x4000;
    object->character = gParty[slot];
    object->speaker = gParty[slot];
    if (object->state.bit.split) {
        if (!((object->state.w >> 28) & 1)) {
            actor = actorMakeFixed(gCharSlots[slot].model, 0);
            object->actor2 = actor;
            actorClearFlags(actor, ACTOR_SHADOW);
            actorSetTexture(object->actor2, 1, 0, gCharSlots[slot].x, gCharSlots[slot].y);
            actorSetClut(object->actor2, gCharSlots[slot].clutX, gCharSlots[slot].clutY);
        } else {
            actor = actorCreate(gAreaModels[object->model2].model, 0);
            object->actor2 = actor;
            actorClearFlags(actor, ACTOR_SHADOW);
            actorSetTexture(object->actor2, 1, 0, gAreaModels[object->model2].x, gAreaModels[object->model2].y);
            actorSetClut(object->actor2, gAreaModels[object->model2].clutX, gAreaModels[object->model2].clutY);
        }
        actorSetFlags(object->actor2, object->surfaceAxis);
        actorStartMotion(object->actor2, objectMotionNumber(object, object->standMotion), 0);
        actorUpdateMotion(object->actor2);
        actorBoneMatrices(object->actor2);
        gParentMatrix = (MATRIX *)object;
        actorWorldMatrices(object->actor2);
    }
}

/* Command DA: The second part of D9: wait until the model is there, then use it. */
void evCharModelWait(void) {
    s32 n, m;

    if (filesWait(1) == 0) {
        filesWait(0);
        partyActorsFree(gLoadingSlot);
        *(CharModel *)gCharSlots[gLoadingSlot].model = *(CharModel *)gPartyModelFiles[gLoadingSlot];
        memFree(gPartyModelFiles[gLoadingSlot]);
        imageClutLoad(gPartyMotionFiles[gLoadingSlot], gCharSlots[gLoadingSlot].x, gCharSlots[gLoadingSlot].y, gCharSlots[gLoadingSlot].clutX, gCharSlots[gLoadingSlot].clutY);
        memFree(gPartyMotionFiles[gLoadingSlot]);
        partyModelReady(gLoadingSlot);
        gScriptObject->pc -= 5;
        n = scriptCharNumber(scriptArg(1));
        if (n != 0xFF) {
            m = charPartyPlace(n);
            if (m != -1 && gPartyObjects[m] != 0xFF) {
                objectSetPartyModel(&gMapObjects[gPartyObjects[m]], m);
            }
        }
        gPartyModelLoading = 0;
        gScriptObject->pc += 6;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 7C: The second part of 7B: wait until the model is there, then bring the character into the area. */
void evPartyAddWait(void) {
    if (gAreaIsSetUp != 0) {
        filesWait(0);
    }
    if (filesWait(1) == 0) {
        filesWait(0);
        *(CharModel *)gCharSlots[gLoadingSlot].model = *(CharModel *)gPartyModelFiles[gLoadingSlot];
        memFree(gPartyModelFiles[gLoadingSlot]);
        imageClutLoad(gPartyMotionFiles[gLoadingSlot], gCharSlots[gLoadingSlot].x, gCharSlots[gLoadingSlot].y, gCharSlots[gLoadingSlot].clutX, gCharSlots[gLoadingSlot].clutY);
        memFree(gPartyMotionFiles[gLoadingSlot]);
        partyModelReady(gLoadingSlot);
        partyObjectStart(gLoadingCharacter);
        partyPlaceBeside();
        gScriptObject->pc += 1;
        gPartyModelLoading = 0;
    } else {
        gScriptWaits = 1;
    }
}

/* Take the actors away from the object of somebody in the party. */
void partyActorsFree(s32 slot) {
    s32 object = gPartyObjects[slot];

    if (object == 0xFF) {
        return;
    }
    if (gFieldMap.objects[object].flags & 0x4000) {
        return;
    }
    gFieldMap.objects[object].motion = gFieldMap.objects[object].standMotion;
    gFieldMap.objects[object].state2.w |= 0x100;
    if (gFieldMap.objects[object].state.bit.hasMotionFile) {
        actorStartMotion(gFieldMap.objects[object].actor, objectMotionNumber(&gFieldMap.objects[object], gFieldMap.objects[object].standMotion), 0);
        actorUpdateMotion(gFieldMap.objects[object].actor);
        actorClearMoreMotions(gFieldMap.objects[object].actor);
    }
    actorFree(gFieldMap.objects[object].actor);
    if (gFieldMap.objects[object].state.bit.split) {
        if (gFieldMap.objects[object].state.bit.hasMotionFile) {
            actorStartMotion(gFieldMap.objects[object].actor2, objectMotionNumber(&gFieldMap.objects[object], gFieldMap.objects[object].standMotion), 0);
            actorUpdateMotion(gFieldMap.objects[object].actor2);
            actorClearMoreMotions(gFieldMap.objects[object].actor2);
        }
        actorFree(gFieldMap.objects[object].actor2);
    }
    if (gFieldMap.objects[object].state.bit.hasMotionFile) {
        memFree(gFieldMap.objects[object].motionFile);
    }
    gFieldMap.objects[object].state.w &= ~0x1000;
    gFieldMap.objects[object].flags |= 0x4000;
}

/* Make the model at a place ready ... */
void partyModelReady(s32 slot) {
    actorFileToPointers(gCharSlots[slot].model);
    actorFileMoveUvDown(gCharSlots[slot].model, 0, gCharSlots[slot].y);
}

/* ... undo it, so that it can be moved. */
void partyModelUnready(s32 slot) {
    actorFileMoveUvUp(gCharSlots[slot].model, 0, gCharSlots[slot].y);
    actorFileToOffsets(gCharSlots[slot].model);
}

/* Move the model and texture of b to a. */
void partyModelMove(s32 a, s32 b) {
    if (gParty[a] != 0xFF) {
        partyModelUnready(a);
    }
    if (gParty[b] != 0xFF) {
        partyModelUnready(b);
        *(CharModel *)gCharSlots[a].model = *(CharModel *)gCharSlots[b].model;
        vramMove(gCharSlots[b].x, gCharSlots[b].y, 0x40, 0x80, gCharSlots[a].x, gCharSlots[a].y);
        vramMove(gCharSlots[b].clutX, gCharSlots[b].clutY, 0x100, 1, gCharSlots[a].clutX, gCharSlots[a].clutY);
        partyModelReady(a);
    }
}

/* Exchange them. */
void partyModelsExchange(s32 a, s32 b) {
    void *buf;

    buf = memAlloc(0x4000, 0, 2);
    vramStore(gCharSlots[b].x, gCharSlots[b].y, 0x40, 0x80, buf);
    vramMove(gCharSlots[a].x, gCharSlots[a].y, 0x40, 0x80, gCharSlots[b].x, gCharSlots[b].y);
    vramLoad(gCharSlots[a].x, gCharSlots[a].y, 0x40, 0x80, buf);
    vramStore(gCharSlots[b].clutX, gCharSlots[b].clutY, 0x100, 1, buf);
    vramMove(gCharSlots[a].clutX, gCharSlots[a].clutY, 0x100, 1, gCharSlots[b].clutX, gCharSlots[b].clutY);
    vramLoad(gCharSlots[a].clutX, gCharSlots[a].clutY, 0x100, 1, buf);
    memFree(buf);
    buf = memAlloc(0x8800, 0, 2);
    *(CharModel *)buf = *(CharModel *)gCharSlots[b].model;
    *(CharModel *)gCharSlots[b].model = *(CharModel *)gCharSlots[a].model;
    *(CharModel *)gCharSlots[a].model = *(CharModel *)buf;
    memFree(buf);
}

/* Exchange two characters of the party. */
void partyExchange(s32 a, s32 b) {
    s32 t;
    u16 h;

    if (gParty[b] != 0xFF) {
        h = gSave.story[a + 0xB8];
        gSave.story[a + 0xB8] = gSave.story[b + 0xB8];
        gSave.story[b + 0xB8] = h;
        gScriptVars[0xB8] = gSave.story[0xB8];
        gScriptVars[0xB9] = gSave.story[0xB9];
        gScriptVars[0xBA] = gSave.story[0xBA];
        partyModelUnready(b);
        partyModelUnready(a);
        partyModelsExchange(b, a);
        partyModelReady(a);
        partyModelReady(b);
        t = gFieldMap.objects[gPartyObjects[b]].model2;
        gFieldMap.objects[gPartyObjects[b]].model2 = gFieldMap.objects[gPartyObjects[a]].model2;
        gFieldMap.objects[gPartyObjects[a]].model2 = t;
        t = gFieldMap.objects[gPartyObjects[b]].state.bit.ownModel2;
        gFieldMap.objects[gPartyObjects[b]].state.bit.ownModel2 = gFieldMap.objects[gPartyObjects[a]].state.bit.ownModel2;
        gFieldMap.objects[gPartyObjects[a]].state.bit.ownModel2 = t;
    }
}

/* The object of somebody in the party goes away. */
void partyObjectRemove(s32 slot) {
    if (gPartyObjects[slot] != 0xFF) {
        objectReset(gPartyObjects[slot], 1);
        gMapObjects[gPartyObjects[slot]].flags |= 0x10;
        gPartyObjects[slot] = 0xFF;
    }
}

/* Put the object of a where that of b is. */
void partyObjectPlaceAt(s32 a, s32 b) {
    if (b == 0xFF || a == 0xFF) {
        return;
    }
    gFieldMap.objects[gPartyObjects[a]].x.w = gFieldMap.objects[gPartyObjects[b]].x.w;
    gFieldMap.objects[gPartyObjects[a]].y.w = gFieldMap.objects[gPartyObjects[b]].y.w;
    gFieldMap.objects[gPartyObjects[a]].z.w = gFieldMap.objects[gPartyObjects[b]].z.w;
    gFieldMap.objects[gPartyObjects[a]].ground = gFieldMap.objects[gPartyObjects[b]].ground;
    gFieldMap.objects[gPartyObjects[a]].triangle = gFieldMap.objects[gPartyObjects[b]].triangle;
    gFieldMap.objects[gPartyObjects[a]].walkAngle = gFieldMap.objects[gPartyObjects[b]].walkAngle;
    gFieldMap.objects[gPartyObjects[a]].angle = gFieldMap.objects[gPartyObjects[b]].angle;
    gFieldMap.objects[gPartyObjects[a]].lookAngle = gFieldMap.objects[gPartyObjects[b]].lookAngle;
}

/* Command 7D: Take a character out of the party; those behind move up. */
void evPartyRemove(void) {
    s32 n, *q;

    if (gPartyModelLoading == 0) {
        n = charPartyPlace(scriptCharNumber(gScriptCode[gScriptObject->pc + 1]));
        if (gAreaIsSetUp != 0) {
            switch (n) {
            case 0:
                partyModelMove(0, 1);
                gParty[0] = gParty[1];
                gParty[1] = 0xFF;
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                break;
            case 1:
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                break;
            case 2:
                partyModelUnready(2);
                gParty[2] = 0xFF;
                break;
            }
        } else if (n != -1) {
            DrawSync(0);
            q = gPartyObjects;
            switch (n) {
            case 0:
                partyActorsFree(0);
                partyActorsFree(1);
                partyActorsFree(2);
                partyModelMove(0, 1);
                gParty[0] = gParty[1];
                gParty[1] = 0xFF;
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                if (q[1] == 0xFF) {
                    partyObjectRemove(0);
                } else {
                    objectSetPartyModel(&gFieldMap.objects[q[0]], 0);
                    if (q[2] == 0xFF) {
                        partyObjectRemove(1);
                    } else {
                        objectSetPartyModel(&gFieldMap.objects[q[1]], 1);
                        partyObjectPlaceAt(1, 2);
                        partyObjectRemove(2);
                    }
                }
                break;
            case 1:
                partyActorsFree(1);
                partyActorsFree(2);
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                if (q[2] == 0xFF) {
                    partyObjectRemove(1);
                } else {
                    objectSetPartyModel(&gFieldMap.objects[q[1]], 1);
                    partyObjectPlaceAt(1, 2);
                    partyObjectRemove(2);
                }
                break;
            case 2:
                partyActorsFree(2);
                partyModelUnready(2);
                gParty[2] = 0xFF;
                partyObjectRemove(2);
                break;
            }
        }
        gScriptObject->pc += 2;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 7A: If an object stands on this kind of floor. */
void evIfOnGround(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF && scriptArg(2) == gFieldMap.triangles[gFieldMap.objects[i].triangle].ground) {
        gScriptObject->pc += 6;
    } else {
        gScriptObject->pc = scriptArgU16(4);
    }
}

/* Command 79: If an object is nearer than n. */
void evIfNear(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        FieldObject *a = &gMapObjects[i];
        FieldObject *c = gScriptObject;
        s32 d = length3(c->x.h.hi - a->x.h.hi, c->y.h.hi - a->y.h.hi, c->z.h.hi - a->z.h.hi);

        if (d < scriptArg(2)) {
            gScriptObject->pc += 6;
            return;
        }
    }
    gScriptObject->pc = scriptArgU16(4);
}

/* Command D8: ... and in front, up to this angle to each side. */
void evIfNearInFront(void) {
    s32 n = scriptArgObject(1);

    if (n != 0xFF) {
        FieldObject *a = &gMapObjects[n];
        s32 d = length3(gScriptObject->x.h.hi - a->x.h.hi, gScriptObject->y.h.hi - a->y.h.hi, gScriptObject->z.h.hi - a->z.h.hi);

        if (d < scriptArg(2)) {
            s32 ang, lim;
            s32 dx = a->x.h.hi - gScriptObject->x.h.hi;

            ang = (-ratan2(a->z.h.hi - gScriptObject->z.h.hi, dx) - 0x400) & 0xFFF;
            ang = (ang - gScriptObject->lookAngle) & 0xFFF;
            lim = scriptArg(4);
            if (ang < lim || (-lim & 0xFFF) < ang) {
                gScriptObject->pc += 8;
                return;
            }
        }
    }
    gScriptObject->pc = scriptArgU16(6);
}

/* Command 80: Turn off one of 64 switches. */
void evSwitchOff(void) {
    s32 v = scriptArg(1);

    gField.flags[v >> 5] &= ~(1 << (v & 0x1F));
    gScriptObject->pc += 3;
}

/* Command 81: Turn it on. */
void evSwitchOn(void) {
    s32 v = scriptArg(1);

    gField.flags[v >> 5] |= 1 << (v & 0x1F);
    gScriptObject->pc += 3;
}

/* Command 7F: Wait until the movie is over. */
void evMovieWait(void) {
    if (gMovieWanted == 1) {
        gScriptWaits = 1;
        return;
    }
    gScriptObject->pc++;
}

/* Command 7E: Play a movie: its number, 0: only the movie, 1: the field goes on. */
void evMoviePlay(void) {
    s32 r, n, k;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gMovieUnused6738 = 1;
    gFilmSpeed = 1;
    r = scriptArg(1);
    gMovie.number = n = r & 0xFF;
    k = n * 6;
    gMovie.place = 1;
    if (gDiscNumber == 1) {
        gMovie.first = gMoviesDisc1[k];
        gMovie.soundOffset = gMoviesDisc1[k + 1];
        gMovie.last = gMoviesDisc1[k + 2];
        gMovie.kind = gMoviesDisc1[k + 3];
        gMovie.file = gMoviesDisc1[k + 4];
        gMovie.volume = gMoviesDisc1[k + 5];
    } else {
        gMovie.first = gMoviesDisc2[k];
        gMovie.soundOffset = gMoviesDisc2[k + 1];
        gMovie.last = gMoviesDisc2[k + 2];
        gMovie.kind = gMoviesDisc2[k + 3];
        gMovie.file = gMoviesDisc2[k + 4];
        gMovie.volume = gMoviesDisc2[k + 5];
    }
    if (gMovie.kind == 3) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 0;
    }
    if (gMovie.kind == 4) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 1;
    }
    gMovie.mode = r >> 8;
    gMovie.flags = 0;
    gMovie.placeWanted = 0;
    gMovie.stop = 0;
    gMovieWanted = 1;
    if (gMovie.ownArea != 0) {
        gMovie.flags = 8;
    }
    gScriptObject->pc += 3;
}

/* Command D4: ... with flags as well; the low two bits: the same as in 7E. */
void evMoviePlayFlags(void) {
    s32 r, n, k;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gMovieUnused6738 = 1;
    gFilmSpeed = 1;
    gMovie.file = gMovie.number = n = scriptArg(1) & 0xFF;
    k = n * 6;
    gMovie.place = 1;
    if (gDiscNumber == 1) {
        gMovie.first = gMoviesDisc1[k];
        gMovie.soundOffset = gMoviesDisc1[k + 1];
        gMovie.last = gMoviesDisc1[k + 2];
        gMovie.kind = gMoviesDisc1[k + 3];
        gMovie.file = gMoviesDisc1[k + 4];
        gMovie.volume = gMoviesDisc1[k + 5];
    } else {
        gMovie.first = gMoviesDisc2[k];
        gMovie.soundOffset = gMoviesDisc2[k + 1];
        gMovie.last = gMoviesDisc2[k + 2];
        gMovie.kind = gMoviesDisc2[k + 3];
        gMovie.file = gMoviesDisc2[k + 4];
        gMovie.volume = gMoviesDisc2[k + 5];
    }
    gMovie.placeWanted = 0;
    gMovie.stop = 0;
    r = scriptArg(3);
    gMovie.mode = r & 3;
    gMovieWanted = 1;
    gMovie.flags = r;
    if (gMovie.kind == 3) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 0;
    }
    if (gMovie.kind == 4) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 1;
    }
    if (gMovie.ownArea != 0) {
        gMovie.flags = r | 8;
    }
    gScriptObject->pc += 5;
}

/* Command 82: Size of an object. 1: x, 2: y, 4: z. */
void evObjectScale(void) {
    s32 a = scriptArgObject(2);

    if (a != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] & 1) {
            gMapObjects[a].scale.vx = scriptArg(3);
        }
        if (gScriptCode[gScriptObject->pc + 1] & 2) {
            gMapObjects[a].scale.vy = scriptArg(3);
        }
        if (gScriptCode[gScriptObject->pc + 1] & 4) {
            gMapObjects[a].scale.vz = scriptArg(3);
        }
    }
    gScriptObject->pc += 5;
}

/* Command 74: Speed of the motion of an object. */
void evObjectMotionSpeed(void) {
    s32 v = scriptArgObject(4);

    if (v != 0xFF) {
        gMapObjects[v].motionSpeed = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    }
    gScriptObject->pc += 5;
}

/* Command B7: Speed of its own motion. */
void evMotionSpeed(void) {
    gScriptObject->motionSpeed = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* Command 63: By how much the directions of the buttons are turned. */
void evButtonsTurn(void) {
    gField.padAngle = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command 62: Place, size and flags of the windows for what the object says: x, y, columns, rows, flags. */
void evWindowPlace(void) {
    gScriptObject->windowX = scriptArg(1);
    gScriptObject->windowY = scriptArg(3);
    gScriptObject->windowColumns = scriptArg(5);
    gScriptObject->windowRows = scriptArg(7);
    gScriptObject->windowFlags = scriptArg(9);
    gScriptObject->pc += 0xB;
}

/* Command 61: Move the picture so that an object is in the middle, in some frames. */
void evScrollToObject(void) {
    s32 x, y, i, n, a, b;

    gField.bits.w |= 1;
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        i = scriptArgObject(2);
        if (i != 0xFF) {
            objectToScreen(i, &x, &y, 0);
            y = 0x78 - y;
            x = 0xA0 - x;
            if (!((gField.bits.w >> 8) & 1)) {
                if (gField.maxX < x) {
                    x = gField.maxX;
                }
                if (x < gField.minX) {
                    x = gField.minX;
                }
                if (gField.maxY < y) {
                    y = gField.maxY;
                }
                if (y < gField.minY) {
                    y = gField.minY;
                }
            }
            x <<= 16;
            y <<= 16;
            n = scriptArg(3);
            if (n == 0) {
                gField.scrollX.w = x;
                gField.scrollY.w = y;
                gScriptObject->pc += 7;
            } else {
                a = gLayerScroll[0] << 16;
                b = gLayerScroll[1] << 16;
                gField.scrollX.w = a;
                gField.scrollY.w = b;
                if (n == 0x7FFF) {
                    n = length2((x - a) >> 16, (y - b) >> 16);
                }
                gField.scrollLeft = n;
                gField.scrollStepX = (x - a) / n + 1;
                gField.scrollStepY = (y - b) / n + 1;
                gScriptObject->pc += 5;
            }
        } else {
            gScriptObject->pc += 7;
        }
    } else if (gField.scrollLeft < 0) {
        gField.scrollStepY = 0;
        gField.scrollStepX = 0;
        gScriptObject->pc += 2;
    } else {
        gField.scrollX.w += gField.scrollStepX;
        gField.scrollY.w += gField.scrollStepY;
    }
    gField.scrollLeft--;
    gScriptWaits = 1;
}

/* Command 5E: Move the picture back to the leader, in some frames. */
void evScrollToLeader(void) {
    s32 x, y, a, b, tx, ty, n;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        gField.scrollX.w = a = gLayerScroll[0] << 16;
        gField.scrollY.w = b = gLayerScroll[1] << 16;
        gField.bits.w |= 1;
        objectToScreen(gField.leader, &x, &y, gField.followDy);
        tx = (0xA0 - x) << 16;
        ty = (0x78 - y) << 16;
        n = scriptArg(2);
        if (n == 0) {
            gScriptObject->pc += 6;
            gField.scrollStepY = 0;
            gField.scrollStepX = 0;
            gField.bits.w &= ~1;
            scrollStep(0);
        } else {
            if (n == 0x7FFF) {
                n = length2((tx - a) >> 16, (ty - b) >> 16);
            }
            gField.scrollLeft = n;
            gField.scrollStepX = (tx - a) / n + 1;
            gField.scrollStepY = (ty - b) / n + 1;
            gScriptObject->pc += 4;
        }
    } else if (gField.scrollLeft < 0) {
        gField.scrollStepY = 0;
        gField.scrollStepX = 0;
        gField.bits.w &= ~1;
        scrollStep(0);
        gScriptObject->pc += 2;
    } else {
        gField.scrollX.w += gField.scrollStepX;
        gField.scrollY.w += gField.scrollStepY;
    }
    gField.scrollLeft--;
    gScriptWaits = 1;
}

/* Command 4B: For the developers: print a variable. */
void evDbgPrintVar(void) {
    s32 v = variableGet(scriptArgU16(1));

    if (gNoTestSettings == 0) {
        dbgPrintf("DEBUG=%xh %d \n", v, v);
    }
    gScriptObject->pc += 3;
}

/* Command 65: variable = depth of the leader on the screen */
void evVarLeaderDepth(void) {
    variableSet(scriptArgU16(1), gLeaderDepth);
    gScriptObject->pc += 3;
}

/* Command 49: variable = angle of the object */
void evVarOwnAngle(void) {
    u16 v = scriptArgU16(1);

    variableSet(v, gScriptObject->angle & 0xFFF);
    gScriptObject->pc += 3;
}

/* Command 4A: variable = angle of another object */
void evVarObjectAngle(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        variableSet(scriptArgU16(2), gMapObjects[v].angle & 0xFFF);
    } else {
        variableSet(scriptArgU16(2), 0);
    }
    gScriptObject->pc += 4;
}

/* Command 48: variables = place of an object: x, z, y */
void evVarObjectPlace(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        variableSet(scriptArgU16(2), gFieldMap.objects[i].x.h.hi);
        variableSet(scriptArgU16(4), gFieldMap.objects[i].z.h.hi);
        variableSet(scriptArgU16(6), gFieldMap.objects[i].y.h.hi);
    } else {
        variableSet(scriptArgU16(2), 0);
        variableSet(scriptArgU16(4), 0);
        variableSet(scriptArgU16(6), 0);
    }
    gScriptObject->pc += 8;
}

/* Command 5C: Jump to x, z on a floor. Kind 0: in so many frames, 1: this fast, 2: this high; 3: under way. */
void evJumpToFloor(void) {
    s32 n, x, y, z, g;

    switch (gScriptCode[gScriptObject->pc + 1] & 3) {
    case 0:
        n = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
    common:
        if (n == 0) {
            n = 1;
        }
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40);
        y = floorHeight(x, z, scriptArg(9));
        y = ((y << 16) - gScriptObject->y.w) / n;
        gScriptObject->fall = -(n << 16);
        gScriptObject->jumpFrames = n;
        gScriptObject->jumpFrame = 0;
        gScriptObject->fall += y;
        gScriptObject->jumpX = ((x << 16) - gScriptObject->x.w) / (n + 1);
        gScriptObject->jumpZ = ((z << 16) - gScriptObject->z.w) / (n + 1);
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(((z << 16) - gScriptObject->z.w) >> 16, ((x << 16) - gScriptObject->x.w) >> 16) & 0xFFF) | 0x8000;
        }
        gScriptObject->pc += 0xB;
        break;
    case 1:
        x = (scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80) << 16) - gScriptObject->x.w;
        z = (scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40) << 16) - gScriptObject->z.w;
        n = length2(x >> 16, z >> 16) / scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        goto common;
    case 2:
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40);
        n = floorHeight(x, z, scriptArg(9)) - ((s16 *)&gScriptObject->y.w)[1];
        z = -scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        x = SquareRoot0(z);
        g = z - n;
        if (g < 0) {
            n = x - SquareRoot0(-g);
        } else {
            n = x + SquareRoot0(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (gScriptObject->jumpFrame < gScriptObject->jumpFrames) {
            gScriptObject->x.w += gScriptObject->jumpX;
            gScriptObject->z.w += gScriptObject->jumpZ;
            gScriptObject->y.w += gScriptObject->fall;
            gScriptObject->fall += 0x20000;
            gScriptObject->shadowY = floorHeightAbove(((s16 *)&gScriptObject->x.w)[1], ((s16 *)&gScriptObject->z.w)[1], ((s16 *)&gScriptObject->y.w)[1], &gScriptObject->normal);
            if (gScriptObject->fall > 0 && gScriptObject->motion != gScriptObject->fallMotion) {
                gScriptObject->motion = gScriptObject->fallMotion;
                gScriptObject->state2.w |= 0x100;
            }
        } else {
            gScriptObject->x.w = scriptArgFlag(-9, gScriptCode[gScriptObject->pc - 3], 0x80) << 16;
            gScriptObject->z.w = scriptArgFlag(-7, gScriptCode[gScriptObject->pc - 3], 0x40) << 16;
            gScriptObject->y.w = floorHeight(((s16 *)&gScriptObject->x.w)[1], ((s16 *)&gScriptObject->z.w)[1], scriptArg(-2)) << 16;
            gScriptObject->pc += 2;
        }
        gScriptObject->jumpFrame++;
        break;
    }
    gScriptWaits = 1;
}

/* Command 5B: Jump to x, z, y; the same kinds. */
void evJumpTo(void) {
    s32 n, x, y, z, k, g;

    gScriptObject->flags |= 0x40;
    switch (gScriptCode[gScriptObject->pc + 1] & 3) {
    case 0:
        n = scriptArgFlag(8, gScriptCode[gScriptObject->pc + 10], 0x10);
    common:
        if (n == 0) {
            n = 1;
        }
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 10], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 10], 0x40);
        y = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 10], 0x20);
        y = ((y << 16) - gScriptObject->y.w) / n;
        gScriptObject->fall = -(n << 16);
        gScriptObject->jumpFrames = n;
        gScriptObject->jumpFrame = 0;
        gScriptObject->fall += y;
        gScriptObject->jumpX = ((x << 16) - gScriptObject->x.w) / (n + 1);
        gScriptObject->jumpZ = ((z << 16) - gScriptObject->z.w) / (n + 1);
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - ((s16 *)&gScriptObject->z.w)[1], x - ((s16 *)&gScriptObject->x.w)[1]) & 0xFFF) | 0x8000;
        }
        gScriptObject->pc += 0xB;
        break;
    case 1:
        x = (scriptArgFlag(2, gScriptCode[gScriptObject->pc + 10], 0x80) << 16) - gScriptObject->x.w;
        z = (scriptArgFlag(4, gScriptCode[gScriptObject->pc + 10], 0x40) << 16) - gScriptObject->z.w;
        n = length2(x >> 16, z >> 16) / scriptArgFlag(8, gScriptCode[gScriptObject->pc + 10], 0x10);
        goto common;
    case 2:
        n = ((scriptArgFlag(6, gScriptCode[gScriptObject->pc + 10], 0x20) << 16) - gScriptObject->y.w) >> 16;
        k = -scriptArgFlag(8, gScriptCode[gScriptObject->pc + 10], 0x10);
        z = SquareRoot0(k);
        g = k - n;
        if (g < 0) {
            n = z - SquareRoot0(-g);
        } else {
            n = z + SquareRoot0(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (gScriptObject->jumpFrame < gScriptObject->jumpFrames) {
            gScriptObject->x.w += gScriptObject->jumpX;
            gScriptObject->z.w += gScriptObject->jumpZ;
            gScriptObject->y.w += gScriptObject->fall;
            gScriptObject->fall += 0x20000;
            if (gScriptObject->fall > 0 && gScriptObject->motion != gScriptObject->fallMotion) {
                gScriptObject->motion = gScriptObject->fallMotion;
                gScriptObject->state2.w |= 0x100;
            }
        } else {
            gScriptObject->x.w = scriptArgFlag(-9, gScriptCode[gScriptObject->pc - 1], 0x80) << 16;
            gScriptObject->z.w = scriptArgFlag(-7, gScriptCode[gScriptObject->pc - 1], 0x40) << 16;
            gScriptObject->y.w = scriptArgFlag(-5, gScriptCode[gScriptObject->pc - 1], 0x20) << 16;
            gScriptObject->pc += 2;
        }
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
        gScriptObject->jumpFrame++;
        break;
    }
    gScriptWaits = 1;
}

/* Command 47: Do not turn while walking. */
void evKeepAngle(void) {
    gScriptObject->scripts[gScriptObject->slot].keepAngle = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command 46: Walk in a direction for some frames. */
void evWalkAngle(void) {
    VECTOR v, o;
    s32 speed, x, z, d, k, angle, r;

    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        gScriptObject->scripts[gScriptObject->slot].left = scriptArg(4);
    }
    speed = objectGetSpeed(gScriptObject);
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        angle = scriptArg(2);
        x = (((rcos(angle) * speed) / 16) * gScriptObject->scripts[gScriptObject->slot].left * 2) / 0x1000 + ((s16 *)&gScriptObject->x.w)[1];
        z = -(((rsin(angle) * speed) / 16) * gScriptObject->scripts[gScriptObject->slot].left * 2) / 0x1000 + ((s16 *)&gScriptObject->z.w)[1];
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = 0;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += 6;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - ((s16 *)&gScriptObject->z.w)[1], x - ((s16 *)&gScriptObject->x.w)[1]) & 0xFFF) | 0x8000;
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    d = length2(gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1], gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1]) << 4;
    if (!(speed * 2 < d)) {
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
    } else {
        if (gScriptObject->state.bit.steers) {
            x = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
            z = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
            r = turnStep(gScriptObject->ways[gScriptObject->slot], -ratan2(z, x) & 0xFFF, gScriptObject->steer);
            angle = (s16)r;
            k = angle & 0xFFF;
            gScriptObject->ways[gScriptObject->slot] = r;
            gScriptObject->lookAngle = angle + 0x400;
            gScriptObject->move.vx += rcos(k) * speed;
            gScriptObject->move.vz -= rsin(k) * speed;
        } else {
            v.vx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
            v.vy = 0;
            v.vz = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
            VectorNormal(&v, &o);
            gScriptObject->move.vx = o.vx * speed;
            gScriptObject->move.vz = o.vz * speed;
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Command BA: Fly in a direction for some frames: angle, angle up. (n << 13 should be n * 2, as for x and z: the goal is 4096 times too high.) */
void evFlyAngle(void) {
    VECTOR v, o;
    s32 m, speed, x, y, z, d, angle, n;

    n = 1;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        n = gScriptObject->scripts[gScriptObject->slot].left = scriptArg(6);
    }
    speed = objectGetSpeed(gScriptObject);
    gScriptObject->flags |= 0x40;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        angle = scriptArg(2);
        x = (((rcos(angle) * speed) / 16) * (m = n * 2)) / 0x1000 + ((s16 *)&gScriptObject->x.w)[1];
        z = -(((rsin(angle) * speed) / 16) * m) / 0x1000 + ((s16 *)&gScriptObject->z.w)[1];
        y = (((rsin(scriptArg(4)) * speed) / 16) * (n << 13)) / 0x1000 + ((s16 *)&gScriptObject->y.w)[1];
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = y;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += 8;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            do { /* FAKE: only steer register allocation */
                do {
                    gScriptObject->angle = (-ratan2(z - ((s16 *)&gScriptObject->z.w)[1], x - ((s16 *)&gScriptObject->x.w)[1]) & 0xFFF) | 0x8000;
                } while (0);
            } while (0);
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    d = length3(gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1], gScriptObject->goals[gScriptObject->slot].vy - ((s16 *)&gScriptObject->y.w)[1], gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1]) << 4;
    if (!(speed * 2 < d)) {
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
    } else {
        v.vx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
        v.vy = gScriptObject->goals[gScriptObject->slot].vy - ((s16 *)&gScriptObject->y.w)[1];
        v.vz = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
        VectorNormal(&v, &o);
        gScriptObject->x.w += o.vx * speed;
        gScriptObject->y.w += o.vy * speed;
        gScriptObject->z.w += o.vz * speed;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Walk to x, z (kind 2: that far from here). */
void objectWalkTo(s32 length) {
    VECTOR v, o;
    s32 speed, x, z, d, k, angle, r;

    speed = objectGetSpeed(gScriptObject);
    gScriptObject->state.bit.moved = 1;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 6], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 6], 0x40);
        if (gScriptCode[gScriptObject->pc + 1] == 2) {
            x += ((s16 *)&gScriptObject->x.w)[1];
            z += ((s16 *)&gScriptObject->z.w)[1];
        }
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = 0;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += length;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - ((s16 *)&gScriptObject->z.w)[1], x - ((s16 *)&gScriptObject->x.w)[1]) & 0xFFF) | 0x8000;
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        gScriptObject->ways[gScriptObject->slot] = gScriptObject->lookAngle + 0x400;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    d = length2(gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1], gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1]) << 4;
    if (!(speed * 2 < d)) {
        gScriptObject->x.w = gScriptObject->goals[gScriptObject->slot].vx << 16;
        gScriptObject->z.w = gScriptObject->goals[gScriptObject->slot].vz << 16;
        vectorClear(&gScriptObject->move);
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
    } else {
        if (gScriptObject->state.bit.steers) {
            x = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
            z = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
            r = turnStep(gScriptObject->ways[gScriptObject->slot], -ratan2(z, x) & 0xFFF, gScriptObject->steer);
            angle = (s16)r;
            k = angle & 0xFFF;
            gScriptObject->ways[gScriptObject->slot] = r;
            gScriptObject->lookAngle = angle - 0x400;
            gScriptObject->move.vx += rcos(k) * speed;
            gScriptObject->move.vz -= rsin(k) * speed;
        } else {
            v.vx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
            v.vy = 0;
            v.vz = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
            VectorNormal(&v, &o);
            gScriptObject->move.vx = o.vx * speed;
            gScriptObject->move.vz = o.vz * speed;
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Walk to an object, until the two circles touch. */
void objectWalkToObject(s32 length) {
    VECTOR v, o;
    s32 speed, n, d, dx, dz, angle, t;

    speed = objectGetSpeed(gScriptObject);
    n = scriptArgObject(2);
    if (n != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            gScriptObject->pc += length;
            return;
        }
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
        dx = gMapObjects[n].x.h.hi;
        dz = gMapObjects[n].z.h.hi;
        (gScriptObject->goals + gScriptObject->slot)->vx = dx;
        (gScriptObject->goals + gScriptObject->slot)->vy = 0;
        (gScriptObject->goals + gScriptObject->slot)->vz = dz;
        dx -= ((s16 *)&gScriptObject->x.w)[1];
        dz -= ((s16 *)&gScriptObject->z.w)[1];
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(dz, dx) & 0xFFF) | 0x8000;
        }
        d = length2(gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1], gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1]) << 4;
        if (!(speed * 2 + (gMapObjects[n].radius + gScriptObject->radius * 16) < d)) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 3;
        } else {
            if (gScriptObject->state.bit.steers) {
                dx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
                t = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
                dz = t;
                t = gScriptObject->ways[gScriptObject->slot] = turnStep(gScriptObject->ways[gScriptObject->slot], -ratan2(dz, dx) & 0xFFF, gScriptObject->steer);
                gScriptObject->lookAngle = t;
                angle = t & 0xFFF;
                gScriptObject->move.vx += rcos(angle) * speed;
                gScriptObject->move.vz -= rsin(angle) * speed;
            } else {
                v.vx = gScriptObject->goals[gScriptObject->slot].vx - ((s16 *)&gScriptObject->x.w)[1];
                v.vy = 0;
                v.vz = gScriptObject->goals[gScriptObject->slot].vz - ((s16 *)&gScriptObject->z.w)[1];
                VectorNormal(&v, &o);
                gScriptObject->move.vx = o.vx * speed;
                gScriptObject->move.vz = o.vz * speed;
            }
            gScriptWaits++;
            if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
                gScriptObject->pc += 3;
            }
        }
        gScriptObject->scripts[gScriptObject->slot].left--;
    } else {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            s32 k = gScriptObject->pc + 3;

            gScriptObject->pc = k + length;
        } else {
            gScriptObject->pc += 3;
        }
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
    }
}

/* Command 3E: Go on n commands of three bytes (01 address) further: a table of places to jump to. */
void evJumpTable(void) {
    s32 n = scriptArg(1);

    gScriptObject->pc += 3;
    gScriptObject->pc += n * 3;
}

/* Command 3D: Which motion the object shows when it: 0 stands, 1 walks, 2 runs, 3 falls, 4, 6 climbs, 5 waits for long, 7, 8 turns. */
void evMotionFor(void) {
    switch (gScriptCode[gScriptObject->pc + 1]) {
    case 0:
        gScriptObject->standMotion = scriptArg(2);
        break;
    case 1:
        gScriptObject->walkMotion = scriptArg(2);
        break;
    case 2:
        gScriptObject->runMotion = scriptArg(2);
        break;
    case 3:
        gScriptObject->fallMotion = scriptArg(2);
        break;
    case 4:
        gScriptObject->climbMotionA = scriptArg(2);
        break;
    case 5:
        gScriptObject->idleMotion = scriptArg(2);
        break;
    case 6:
        gScriptObject->climbMotionB = scriptArg(2);
        break;
    case 7:
        gScriptObject->turnMotionA = scriptArg(2);
        break;
    case 8:
        gScriptObject->turnMotionB = scriptArg(2);
        break;
    }
    gScriptObject->pc += 4;
}

/* Command 3B: Stand still from now on (for ever). */
void objectStandStill(void) {
    gScriptObject->walkAngle |= 0x8000;
    vectorClear(&gScriptObject->move);
    gScriptWaits = 1;
}

/* Command 3A: Stand still. */
void evStandStill(void) {
    objectStandStill();
    gScriptObject->pc++;
}

/* Command 35: 0: show an object, 1: do not draw it. */
void evObjectDraw(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] == 0) {
            gFieldMap.objects[object].flags &= ~0x20;
            gFieldMap.objects[object].state.w |= 0x20000000;
        } else {
            gMapObjects[object].flags |= 0x20;
        }
    }
    gScriptObject->pc += 3;
}

/* Command D6: The object that runs this is carried by another one (at this bone). 0: not any more. */
void evCarriedBy(void) {
    s32 object;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        gScriptObject->holder = 0;
        gScriptObject->flags &= ~0x800000;
    } else {
        object = scriptArgObject(1);
        if (object != 0xFF) {
            gMapObjects[object].state.w |= 0x200;
            gScriptObject->holder = object;
            gScriptObject->state.w |= 0x200;
            gScriptObject->bone = scriptArg(2);
            gScriptObject->flags |= 0x800000;
        }
    }
    gScriptObject->pc += 4;
}

/* Command 33: Turn an object towards another one. */
void evObjectTurnToObject(void) {
    s32 object = scriptArgObject(1);
    s32 other = scriptArgObject(2);

    if (object != 0xFF) {
        gFieldMap.objects[object].angle = (-ratan2((gFieldMap.objects[other].z.w - gFieldMap.objects[object].z.w) >> 16, (gFieldMap.objects[other].x.w - gFieldMap.objects[object].x.w) >> 16) & 0xFFF) | 0x8000;
        if (gAreaIsSetUp == 0) {
            gFieldMap.objects[object].state.w |= 0x4000;
        }
    }
    gScriptObject->pc += 3;
}

/* Command 31: Turn an object to an angle. */
void evObjectTurnTo(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gFieldMap.objects[object].angle = (scriptArg(2) & 0xFFF) | 0x8000;
        if (gAreaIsSetUp == 0) {
            gFieldMap.objects[object].state.w |= 0x4000;
        }
    }
    gScriptObject->pc += 4;
}

/* Command A0: Stroll about. 1: does not stand still in between. */
void evStroll(void) {
    s32 step;

    if (--gScriptObject->strollTime < 0) {
        gScriptObject->state.w = (gScriptObject->state.w & ~4) | ((rand() & 1) << 2);
        gScriptObject->strollTime = (rand() & 0x1F) + 0x20;
    }
    if (!(gScriptObject->state.bit.strolls)) {
        gScriptObject->walkAngle = gScriptObject->angle | 0x8000;
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            goto end;
        }
    }
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    if (!(rand() & 0xFF)) {
        gScriptObject->state.w = (gScriptObject->state.w & ~8) | ((rand() & 1) << 3);
    }
    if (gScriptObject->state.bit.strollSide) {
        step = 0x80;
    } else {
        step = -0x80;
    }
    if (!(rand() & 0xF)) {
        if (rand() & 7) {
            gScriptObject->walkAngle = (gScriptObject->angle + step) & 0xFFF;
        } else {
            gScriptObject->walkAngle = (gScriptObject->angle - step) & 0xFFF;
        }
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
    } else {
        gScriptObject->walkAngle = gScriptObject->angle & 0xFFF;
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
    }
end:
    gScriptObject->pc += 2;
}

/* Command 9F: The object has no face and no name. */
void evNoSpeaker(void) {
    gScriptObject->speaker = -1;
    gScriptObject->pc++;
}

/* Command 9E: Whose face and name are shown when the object says something. */
void evSpeaker(void) {
    s16 speaker = scriptArg(1);

    gScriptObject->speaker = speaker;
    gScriptObject->pc += 3;
}

/* Command 9D: Close the window of an object. */
void evWindowClose(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        s32 window = windowOfObject(object);

        if (window != -1) {
            DrawSync(0);
            fieldWindowClose(window);
        }
    }
    gScriptObject->pc += 2;
}

/* Command 2E: Turn towards an object. */
void evTurnToObject(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gScriptObject->angle = (-ratan2((gMapObjects[object].z.w - gScriptObject->z.w) >> 16, (gMapObjects[object].x.w - gScriptObject->x.w) >> 16) & 0xFFF) | 0x8000;
        if (gAreaIsSetUp == 0) {
            gScriptObject->state.w |= 0x4000;
        }
    }
    gScriptObject->pc += 2;
}

/* Command 2D: Wait some frames. */
void evWait(void) {
    if (gScriptObject->scripts[gScriptObject->slot].wait == 0) {
        gScriptObject->scripts[gScriptObject->slot].wait = scriptArg(1);
    } else {
        gScriptObject->scripts[gScriptObject->slot].wait--;
    }
    if (gScriptObject->scripts[gScriptObject->slot].wait == 0) {
        gScriptObject->pc += 3;
    }
    gScriptWaits = 1;
}

/* Command 2B: The player can move the leader again, as far as this object is concerned. 1: no object holds it any more. */
void evControlOn(void) {
    FieldObject *c = gScriptObject;
    s32 i;

    if (gScriptCode[c->pc + 1] == 0) {
        c->state.w &= ~1;
    } else {
        for (i = 0; i < gFieldMap.nobjects; i++) {
            gFieldMap.objects[i].state.w &= ~1;
        }
    }
    gScriptObject->pc += 2;
}

/* Command 2C: The player cannot move the leader until 2B. */
void evControlOff(void) {
    FieldObject *p = gScriptObject;

    p->state.w |= 1;
    gField.bits.w |= 2;
    gCommandsLeft += 0x40;
    p->pc++;
}

/* Command 0F: The object gets a model of the area. */
void evModel(void) {
    s32 n;
    Actor *actor;

    n = scriptArg(1);
    actor = actorCreate(gAreaModels[n].model, 0);
    gScriptObject->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(gScriptObject->actor, 1, 0, gAreaModels[n].x, gAreaModels[n].y);
    actorSetClut(gScriptObject->actor, gAreaModels[n].clutX, gAreaModels[n].clutY);
    if (!gModelUvMoved[n]) {
        actorMoveUvDown(gScriptObject->actor);
        gModelUvMoved[n] = 1;
    }
    if (gScriptObject->actor->scripts == 0) {
        gScriptObject->standMotion = 0;
        gScriptObject->motion = 0;
        gScriptObject->state2.w |= 0x100;
    } else {
        gScriptObject->state2.w |= 0x800;
    }
    actorSetMotionSpeed(gScriptObject->actor, 0x80);
    actorStartMotion(gScriptObject->actor, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
    actorUpdateMotion(gScriptObject->actor);
    actorBoneMatrices(gScriptObject->actor);
    gParentMatrix = (MATRIX *)gScriptObject;
    actorWorldMatrices(gScriptObject->actor);
    objectSizeFromModel(gScriptObject->actor, gScriptObject);
    objectToFloor(gScriptObjectIndex, 0);
    gScriptObject->unused26D = 0;
    gScriptObject->model = n;
    gScriptObject->flags = (gScriptObject->flags & ~0x4000) | 0x200100;
    gScriptObject->pc += 3;
}

/* Command D1: The same for a monster: it is there only until it has been beaten. */
void evMonster(void) {
    s32 n;
    Actor *actor;

    n = scriptArg(1);
    actor = actorCreate(gAreaModels[n].model, 0);
    gScriptObject->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(gScriptObject->actor, 1, 0, gAreaModels[n].x, gAreaModels[n].y);
    actorSetClut(gScriptObject->actor, gAreaModels[n].clutX, gAreaModels[n].clutY);
    if (!gModelUvMoved[n]) {
        actorMoveUvDown(gScriptObject->actor);
        gModelUvMoved[n] = 1;
    }
    if (gScriptObject->actor->scripts == 0) {
        gScriptObject->standMotion = 0;
        gScriptObject->motion = 0;
        gScriptObject->state2.w |= 0x100;
    }
    actorSetMotionSpeed(gScriptObject->actor, 0x80);
    actorStartMotion(gScriptObject->actor, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
    actorUpdateMotion(gScriptObject->actor);
    actorBoneMatrices(gScriptObject->actor);
    gParentMatrix = (MATRIX *)gScriptObject;
    actorWorldMatrices(gScriptObject->actor);
    objectSizeFromModel(gScriptObject->actor, gScriptObject);
    objectToFloor(gScriptObjectIndex, 0);
    gScriptObject->model = n;
    gScriptObject->flags = (gScriptObject->flags & ~0x4000) | 0x200100;
    if (areaBitIsSet(gMonsterCount)) {
        gScriptObject->flags |= 0x200030;
    }
    gScriptObject->beaten = gMonsterCount;
    gScriptObject->state2.w |= 0x800;
    gScriptObject->state.w |= 0x100000;
    gScriptObject->unused26D = 0;
    gMonsterCount++;
    gScriptObject->pc += 3;
}

/* Command 0E: The object is this character. If it is not in the party, the object goes away. */
void evIsCharacter(void) {
    u32 place = charPartyPlace(scriptCharNumber(scriptArg(1)));
    s32 i;

    if (place != -1) {
        gScriptObject->unused26D = 0;
        if (place == 0) {
            gField.leader = gScriptObjectIndex;
            gScriptObject->flags |= 1;
        }
        gScriptObject->character = gScriptObject->speaker = *(u16 *)&gParty[place];
        gPartyObjects[place] = gScriptObjectIndex;
        objectSetPartyModel(gScriptObject, place);
        if (gJoinsInArea == 0) {
            leaderToEntrance(variableGet(2));
        }
        if (place < 2) {
            for (i = 0; i < 0x80; i++) {
                gTrails[place][i].x = gScriptObject->x.w >> 16;
                gTrails[place][i].y = gScriptObject->y.w >> 16;
                gTrails[place][i].z = gScriptObject->z.w >> 16;
            }
        }
        gScriptObject->flags |= 0x400000;
    } else {
        gScriptStops = 1;
        gScriptWaits = 1;
        gScriptObject->flags |= 0x30;
    }
    gScriptObject->state2.w |= 0x800;
    gScriptObject->pc += 3;
}

/* The object has just moved: some time until it may show idleMotion. */
void idleWaitStart(void) {
    gScriptObject->idleWait = (rand() & 0x3FF) + 0x200;
}

/* Command D0: If the stick is not moved (much). */
void evIfStickStill(void) {
    s32 moved = 0;

    if (CONTROLLERS.first.analog == 1) {
        if ((u32)(CONTROLLERS.first.stickY - 0x4C) >= 0x69 || CONTROLLERS.first.stickX < 0x4C || CONTROLLERS.first.stickX >= 0xB5) {
            moved = 1;
        }
    }
    if (moved) {
        gScriptObject->pc += 3;
    } else {
        gScriptObject->pc = scriptArgU16(1);
    }
}

/* Command 0A: Each frame for the party. The leader goes where the player wants: a sprain (0x10) keeps it from running, the flu (0x20) leads it astray. The others follow on its trail; on ladders exactly. */
void evPartyControl(void) {
    VECTOR a, b;
    s32 i, sprained, flu, trail, point, angle, x, y, z, d, d2, speed, locked, triangle;

    sprained = 0;
    flu = 0;
    for (i = 0; i < 3; i++) {
        s32 id = gParty[i];

        if (id != 0xFF) {
            s32 f = gSave.chars[id].itemStatus | (s32)gSave.chars[id].status;

            if (f & 0x10) {
                sprained++;
            }
            if (f & 0x20) {
                flu++;
            }
        }
    }
    locked = gButtonsOffFrames;
    if ((gScriptObject->flags & 1) && (gScriptObject->ground & 0xC800)) {
        locked = 0;
    }
    if (!(gField.bits.bit.gatherRuns) && locked == 0) {
        if (gScriptObject->flags & 1) {
            if (!(gField.bits.w & 6)) {
                if ((gHeld & 0x40) && sprained == 0) {
                    if (!(gRunSettings & 1)) {
                        gScriptObject->motion = gScriptObject->runMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w |= 2;
                    } else {
                        gScriptObject->motion = gScriptObject->walkMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w &= ~2;
                    }
                } else {
                    if ((gRunSettings & 1) && sprained == 0) {
                        gScriptObject->motion = gScriptObject->runMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w |= 2;
                    } else {
                        gScriptObject->motion = gScriptObject->walkMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w &= ~2;
                    }
                }
                if (CONTROLLERS.first.analog == 1) {
                    gStickDistance = length2(0x7F - CONTROLLERS.first.stickY, CONTROLLERS.first.stickX - 0x7F);
                    gStickDistanceNow = gStickDistance;
                    if (CONTROLLERS.first.stickY >= 0x4C && CONTROLLERS.first.stickY <= 0xB4 && CONTROLLERS.first.stickX >= 0x4C && CONTROLLERS.first.stickX <= 0xB4) {
                        gScriptObject->walkAngle = gButtonAngles[(gHeld >> 12) ^ 0xF];
                        gStickDistance = 0;
                        gStickDistanceNow = 0;
                    } else {
                        gScriptObject->walkAngle = -ratan2(0x7F - CONTROLLERS.first.stickY, CONTROLLERS.first.stickX - 0x7F) & 0xFFF;
                        if (gStickDistance >= 0x7D && (gRunSettings & 2)) {
                            if ((gHeld & 0x40) && (gRunSettings & 1)) {
                            walk:
                                gScriptObject->motion = gScriptObject->walkMotion;
                                gScriptObject->state2.w |= 0x100;
                                gScriptObject->state.w &= ~2;
                            } else {
                                if (sprained != 0) {
                                    goto walk;
                                }
                                gScriptObject->motion = gScriptObject->runMotion;
                                gScriptObject->state2.w |= 0x100;
                                gScriptObject->state.w |= 2;
                            }
                        }
                    }
                    if (!(CONTROLLERS.first.rightY >= 0x4C && CONTROLLERS.first.rightY <= 0xB4 && CONTROLLERS.first.rightX >= 0x4C && CONTROLLERS.first.rightX <= 0xB4)) {
                        gScriptObject->angle = (-ratan2(0x7F - CONTROLLERS.first.rightY, CONTROLLERS.first.rightX - 0x7F) & 0xFFF) | 0x8000;
                    }
                } else {
                    gScriptObject->walkAngle = gButtonAngles[(gHeld >> 12) ^ 0xF];
                }
                if (gScriptObject->ground & 0xC800) {
                    gScriptObject->motion = gScriptObject->walkMotion;
                    gScriptObject->state2.w |= 0x100;
                    gScriptObject->state.w &= ~2;
                }
                if (gField.bits.bit.alwaysRuns) {
                    gScriptObject->motion = gScriptObject->runMotion;
                    gScriptObject->state2.w |= 0x100;
                    gScriptObject->state.w |= 2;
                }
                if (gAreaChangeWanted == 1) {
                    gScriptObject->walkAngle |= 0x8000;
                }
                if (!(gScriptObject->walkAngle & 0x8000) && flu != 0) {
                    gScriptObject->walkAngle = (gScriptObject->walkAngle + ((rsin(gFluAngle) << 9) >> 12)) & 0xFFF;
                }
                if (!(gScriptObject->walkAngle & 0x8000) || (gScriptObject->ground & 0x800)) {
                    if (gScriptObject->ground & 0x10000) {
                        if (!(gScriptObject->state.bit.running)) {
                            gPoisonSteps += 2;
                        } else {
                            gPoisonSteps += 5;
                        }
                    } else {
                        gPoisonSteps = 0;
                    }
                    idleWaitStart();
                    if (!(gScriptObject->walkAngle & 0x8000)) {
                        gScriptObject->walkAngle = (gScriptObject->walkAngle + gField.padAngle) & 0xFFF;
                    } else {
                        gScriptObject->motion = gScriptObject->standMotion;
                        gScriptObject->state2.w |= 0x100;
                    }
                    trailAdd(gScriptObjectIndex, 0);
                }
            } else {
                gScriptObject->walkAngle = gScriptObject->lookAngle | 0x8000;
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
            }
        } else {
            gScriptObject->flags |= 0xC0;
            x = gScriptObject->x.w >> 16;
            z = gScriptObject->z.w >> 16;
            y = gScriptObject->y.w >> 16;
            d = length3(x - (gFieldMap.objects[gField.leader].x.w >> 16), y - (gFieldMap.objects[gField.leader].y.w >> 16), z - (gFieldMap.objects[gField.leader].z.w >> 16));
            if (gPartyObject1 == gScriptObjectIndex) {
                d2 = d;
                trail = 0;
            } else {
                trail = 1;
                d2 = length3(x - (gFieldMap.objects[gPartyObject1].x.w >> 16), y - (gFieldMap.objects[gPartyObject1].y.w >> 16), z - (gFieldMap.objects[gPartyObject1].z.w >> 16));
            }
            if (gScriptObject->state.bit.toTrail == 1) {
                point = gScriptObject->trailPoint;
                goto found;
            } else if (gScriptObject->state.bit.onTrail == 1) {
                point = gScriptObject->trailPoint;
                gScriptObject->x.w = gTrails[trail][point].x << 16;
                gScriptObject->y.w = gTrails[trail][point].y << 16;
                gScriptObject->z.w = gTrails[trail][point].z << 16;
                gScriptObject->angle = gScriptObject->walkAngle = gTrails[trail][point].angle;
                gScriptObject->motion = gTrails[trail][point].motion;
                gScriptObject->state2.w |= 0x100;
                if (!(gFieldMap.grounds[gFieldMap.triangles[gTrails[trail][point].triangle].ground] & 0x800) || point == ((gField.trailEnd[trail] - 1) & 0x7F)) {
                    gScriptObject->state.w &= ~0x20000;
                } else {
                    gScriptObject->trailPoint = (gScriptObject->trailPoint + 1) & 0x7F;
                }
                goto done;
            } else if (d < 0x50 && gGathering == 0) {
                speed = gScriptObject->speed;
                x = gFieldMap.objects[gField.leader].x.w;
                z = gFieldMap.objects[gField.leader].z.w;
                x = (x >> 16) - (gScriptObject->x.w >> 16);
                z = (z >> 16) - (gScriptObject->z.w >> 16);
                angle = ratan2(z, x) & 0xFFF;
                if ((((gFieldMap.objects[gField.leader].angle & 0xFFF) + angle) & 0xFFF) > trail + 0x7FF) {
                    angle += 0x80;
                } else {
                    angle -= 0x80;
                }
                x = -rcos(angle) << 11;
                z = rsin(angle) << 11;
                x += gFieldMap.objects[gField.leader].x.w;
                y = gFieldMap.objects[gField.leader].y.w;
                z = gFieldMap.objects[gField.leader].z.w - z;
                a.vx = (x >> 16) - (gScriptObject->x.w >> 16);
                a.vy = (y >> 16) - (gScriptObject->y.w >> 16);
                a.vz = (z >> 16) - (gScriptObject->z.w >> 16);
                VectorNormal(&a, &b);
                gScriptObject->x.w += b.vx * speed;
                gScriptObject->y.w += b.vy * speed;
                gScriptObject->z.w += b.vz * speed;
                gScriptObject->angle = gScriptObject->walkAngle = -ratan2(z, x) & 0xFFF;
                gScriptObject->angle = gScriptObject->walkAngle = -angle & 0xFFF;
                gScriptObject->state.w |= 0x400;
                gScriptObject->motion = gScriptObject->walkMotion;
                gScriptObject->state2.w |= 0x100;
                idleWaitStart();
                if (trail == 0) {
                    trailAdd(gScriptObjectIndex, 1);
                }
            } else if (d2 > 0xC8) {
                point = (gField.trailEnd[trail] - 1) & 0x7F;
                angle = 0x64;
                if (!(gFieldMap.grounds[gFieldMap.triangles[gTrails[trail][point].triangle].ground] & 0xC800) && !(gScriptObject->ground & 0xC800)) {
                    angle = 0x32;
                }
                for (i = 0; i < 0x80; i++) {
                    a.vx = x - gTrails[trail][point].x;
                    a.vy = y - gTrails[trail][point].y;
                    a.vz = z - gTrails[trail][point].z;
                    gte_ldlvl(&a);
                    gte_sqr0();
                    gte_stlvnl(&b);
                    if (SquareRoot0(b.vx + b.vy + b.vz) < angle) {
                        break;
                    }
                    point = (point - 1) & 0x7F;
                }
            found:
                gField.trailPoint[trail] = point;
                speed = gScriptObject->speed - ((trail + 1) << 4);
                if (d2 > 0xE6) {
                    speed += gScriptObject->speed >> 1;
                    speed += 0x20;
                    gScriptObject->motion = gScriptObject->runMotion;
                    gScriptObject->state2.w |= 0x100;
                }
                if (d2 > 0x15E) {
                    speed = gScriptObject->speed * 3;
                    gScriptObject->motion = gScriptObject->runMotion;
                    gScriptObject->state2.w |= 0x100;
                } else if (d2 < 0xFA) {
                    gScriptObject->motion = gScriptObject->walkMotion;
                    gScriptObject->state2.w |= 0x100;
                }
                if (!(gScriptObject->state.bit.toTrail)) {
                    if (gFieldMap.grounds[gFieldMap.triangles[gTrails[trail][point].triangle].ground] & 0x800) {
                        gScriptObject->trailPoint = point;
                        gScriptObject->state.w |= 0x20000;
                        gScriptObject->state.w |= 0x40000;
                    }
                } else {
                    d2 = length3(gTrails[trail][point].x - (gScriptObject->x.w >> 16), gTrails[trail][point].y - (gScriptObject->y.w >> 16), gTrails[trail][point].z - (gScriptObject->z.w >> 16));
                    if ((d2 << 4) <= speed * 2) {
                        gScriptObject->state.w &= ~0x40000;
                    }
                }
                a.vx = gTrails[trail][point].x - (gScriptObject->x.w >> 16);
                a.vy = gTrails[trail][point].y - (gScriptObject->y.w >> 16);
                a.vz = gTrails[trail][point].z - (gScriptObject->z.w >> 16);
                VectorNormal(&a, &b);
                gScriptObject->x.w += b.vx * speed;
                gScriptObject->y.w += b.vy * speed;
                gScriptObject->z.w += b.vz * speed;
                gScriptObject->angle = gScriptObject->walkAngle = -ratan2(gTrails[trail][point].z - (gScriptObject->z.w >> 16), gTrails[trail][point].x - (gScriptObject->x.w >> 16)) & 0xFFF;
            done:
                gScriptObject->triangle = triangle = gTrails[trail][point].triangle;
                gScriptObject->ground = gFieldMap.grounds[gFieldMap.triangles[triangle].ground];
                gScriptObject->normal.vx = gTrails[trail][point].normalX;
                gScriptObject->normal.vy = gTrails[trail][point].normalY;
                gScriptObject->normal.vz = gTrails[trail][point].normalZ;
                if (trail == 0) {
                    trailAdd(gScriptObjectIndex, 1);
                }
                idleWaitStart();
            } else {
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
            }
        }
        if ((gScriptObject->walkAngle & 0x8000) && !(gScriptObject->state.w & 0x60000)) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
        }
    } else {
        gScriptObject->walkAngle = gScriptObject->lookAngle | 0x8000;
    }
    if (!(gField.bits.w & 6) && !(gScriptObject->state.w & 0x60000)) {
        if (gScriptObject->idleWait > 0) {
            gScriptObject->idleWait--;
        } else {
            gScriptObject->motion = gScriptObject->waitMotion;
            gScriptObject->state2.w |= 0x100;
            if (gScriptObject->idleLeft > 0) {
                gScriptObject->idleLeft--;
            } else {
                gScriptObject->idleLeft = (rand() & 0x3FF) + 0x100;
                if (rand() & 1) {
                    gScriptObject->waitMotion = gScriptObject->idleMotion;
                } else {
                    gScriptObject->waitMotion = gScriptObject->standMotion;
                }
            }
        }
    }
    gScriptObject->pc++;
}

/* Command 0B: The same, for ever. */
void evPartyControlLoop(void) {
    s32 pc = gScriptObject->pc;

    evPartyControl();
    gScriptObject->pc = pc;
    gScriptWaits = 1;
}

/* Command FF: Does nothing. */
void evNothing(void) {
    gScriptObject->pc++;
}

/* Command 00: The end of a script. */
void evEnd(void) {
    FieldObject *c = gScriptObject;

    gScriptWaits = 1;
    c->scripts[c->slot].priority = 0xF;
    gScriptStops = 1;
    c->scripts[c->slot].entry = 0xFF;
}

/* Command 01: Go on at another place. */
void evGoto(void) {
    gScriptObject->pc = scriptArgU16(1);
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* the next jump table starts at a multiple of 8, and so does the one after it */

#define COMMAND ((u8 *)(gScriptObject->pc + (s32)gScriptCode)) /* FAKE: gScriptCode[gScriptObject->pc + n] */

/* Command 02: If: two values (byte 5, upper half: which of them are variables), the comparison (lower half), where to go on if it is not true. */
void evIf(void) {
    s32 b = 0;
    s32 a = b;
    s32 yes;

    switch (COMMAND[5] & 0xF0) {
    case 0:
        a = variableGet(scriptArgU16(1));
        b = variableGet(scriptArgU16(3));
        if (variableIsUnsigned(scriptArgU16(1)) != 0) {
            b &= 0xFFFF;
        } else {
            b = (s16)b;
        }
        break;
    case 0x40:
        a = variableGet(scriptArgU16(1));
        b = scriptArgS16(3);
        if (variableIsUnsigned(scriptArgU16(1)) != 0) {
            b &= 0xFFFF;
        }
        break;
    case 0x80:
        a = scriptArgS16(1);
        b = variableGet(scriptArgU16(3));
        if (variableIsUnsigned(scriptArgU16(3)) != 0) {
            a &= 0xFFFF;
        }
        break;
    case 0xC0:
        a = scriptArgS16(1);
        b = scriptArgS16(3);
        break;
    }
    yes = 0;
    switch (COMMAND[5] & 0xF) {
    case 0:
        if (a == b) {
            yes++;
        }
        break;
    case 1:
        if (a != b) {
            yes++;
        }
        break;
    case 2:
        if (a > b) {
            yes++;
        }
        break;
    case 3:
        if (a < b) {
            yes++;
        }
        break;
    case 4:
        if (a >= b) {
            yes++;
        }
        break;
    case 5:
        if (a <= b) {
            yes++;
        }
        break;
    case 6:
        if (a & b) {
            yes++;
        }
        break;
    case 7:
        if (a != b) {
            yes++;
        }
        break;
    case 8:
        if (a | b) {
            yes++;
        }
        break;
    case 9:
        if (a & b) {
            yes++;
        }
        break;
    case 10:
        if (~a & b) {
            yes++;
        }
        break;
    }
    if (yes == 1) {
        gScriptObject->pc += 8;
    } else {
        gScriptObject->pc = scriptArgU16(6);
    }
}

__asm__(".section .rodata\n.align 3\n.section .text");

/* Command 05: Call a part of the script; up to four calls deep. */
void evCall(void) {
    FieldObject *c = gScriptObject;

    if (c->ncalls != 4) {
        c->calls[c->ncalls] = c->pc + 3;
        gScriptObject->pc = scriptArgU16(1);
        gScriptObject->ncalls++;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 0D: Return from it; or the end of the script. */
void evReturn(void) {
    FieldObject *c = gScriptObject;
    u8 n = c->ncalls;

    if (n == 0) {
        gScriptStops = 1;
        c->scripts[c->slot].priority = 0xF;
        gScriptWaits = 1;
        c->scripts[c->slot].entry = 0xFF;
    } else {
        FieldObject *d;

        c->ncalls = n - 1;
        d = gScriptObject;
        d->pc = d->calls[d->ncalls];
    }
}

/* Command 03: The end of the script, and script 1 (what the object always does) starts from the beginning. */
void evRestart(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gScriptObject->scripts[i].priority == 7) {
            s32 v = scriptGetEntry(gScriptObjectIndex, 1);
            FieldObject *c = gScriptObject;

            c->scripts[i].pc = v;
            c->scripts[i].priority = 0xF;
            c->scripts[i].left = -1;
            c->scripts[i].pc = 0xFFFF;
            c->scripts[i].awaited = 0;
            c->scripts[i].callState = 0;
            c->scripts[i].wait = 0;
            c->scripts[i].keepAngle = 0;
            c->scripts[i].entry = 0xFF;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].priority = 0xF;
    gScriptWaits = 1;
    gScriptObject->scripts[gScriptObject->slot].entry = 0xFF;
}

/* Command 04: End all scripts of the object. What should end its calls as well (ncalls) hits object 8 of the area instead, whoever that is: a bug of the original. */
s32 evEndAll(void) {
    s32 i;
    FieldObject *q, *c, **pp;

    for (i = 0; i < 8; i++) {
        gScriptObject->scripts[i].awaited = 0;
        gScriptObject->scripts[i].callState = 0;
        gScriptObject->scripts[i].wait = 0;
        gScriptObject->scripts[i].keepAngle = 0;
        gScriptObject->scripts[i].priority = 0xF;
        gScriptObject->scripts[i].left = -1;
        gScriptObject->scripts[i].pc = 0xFFFF;
        gScriptObject->scripts[i].entry = 0xFF;
        gScriptObject->scripts[i].calledSlot = 0;
    }
    c = gScriptObject;
    pp = &gMapObjects;
    q = (FieldObject *)(i * sizeof(FieldObject) + (s32)*pp); /* one behind the last: i is 8 here; FAKE: written so that the order stays */
    q->ncalls = 0;
    gScriptWaits = 1;
    q->state.w &= ~0x80;
    c->slot = 0;
    c->pc = 0;
    c->state.w &= ~1;
}

/* Argument of a script command that means an object. 0xFF, 0xFE, 0xFD: the first, second, third of the party, 0xFB: itself, from 0x80 on: a character. Returns 0xFF if there is none. */
s32 scriptArgObject(s32 n) {
    s32 v = gScriptCode[gScriptObject->pc + n];

    if (v == 0xFF) {
        v = gPartyObjects[0];
    } else if (v == 0xFE) {
        v = gPartyObject1;
    } else if (v == 0xFD) {
        v = gPartyObject2;
    } else {
        if (v == 0xFB) {
            v = gScriptObjectIndex;
        }
        if (v >= 0x80) {
            v = charPartyPlace(v - 0x80);
            if (v == -1) {
                v = 0xFF;
            } else {
                v = gPartyObjects[v];
            }
        }
    }
    return v;
}

/* -1: the object has that script to run already. */
s32 objectHasScript(FieldObject *object, s32 entry) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (entry == object->scripts[i].entry) {
            return -1;
        }
    }
    return 0;
}

/* Command 07: Another object has to run one of its scripts: object, script (5 bits) and priority. Goes on at once. */
void evObjectRun(void) {
    s32 id;
    FieldObject *object;
    s32 i;

    id = scriptArgObject(1);
    if (busyButSongOrFace() == -1) {
        gScriptWaits = 1;
        return;
    }
    if (id != 0xFF) {
        object = &gMapObjects[id];
        if (object->flags & 0x10) {
            gScriptObject->scripts[gScriptObject->slot].callState = 0;
            object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
        } else if (objectHasScript(object, gScriptCode[gScriptObject->pc + 2] & 0x1F) != -1) {
            for (i = 0; i < 8; i++) {
                if (object->scripts[i].priority == 15 && object->scripts[i].awaited == 0) {
                    object->scripts[i].pc = scriptGetEntry(id, gScriptCode[gScriptObject->pc + 2] & 0x1F);
                    object->scripts[i].priority = gScriptCode[gScriptObject->pc + 2] >> 5;
                    object->scripts[i].entry = gScriptCode[gScriptObject->pc + 2] & 0x1F;
                    gScriptObject->pc += 3;
                    return;
                }
            }
            return;
        }
    }
    gScriptObject->pc += 3;
}

/* Command 09: ... waits until it is done. */
void evObjectRunWait(void) {
    s32 id = scriptArgObject(1);
    s32 i, slot;
    FieldObject *object;

    if (busyButSongOrFace() == -1) {
        gScriptWaits = 1;
        return;
    }
    if (id != 0xFF) {
        object = &gFieldMap.objects[id];
        if (object->flags & 0x10) {
            gScriptObject->scripts[gScriptObject->slot].callState = 0;
            object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
        } else {
            switch (gScriptObject->scripts[gScriptObject->slot].callState) {
            case 0:
                if (objectHasScript(object, gScriptCode[gScriptObject->pc + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (object->scripts[i].priority == 15 && object->scripts[i].awaited == 0) {
                        object->scripts[i].pc = scriptGetEntry(id, gScriptCode[gScriptObject->pc + 2] & 0x1F);
                        object->scripts[i].priority = gScriptCode[gScriptObject->pc + 2] >> 5;
                        object->scripts[i].entry = gScriptCode[gScriptObject->pc + 2] & 0x1F;
                        gScriptObject->scripts[gScriptObject->slot].calledSlot = i;
                        object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 1;
                        gScriptObject->scripts[gScriptObject->slot].callState = 1;
                        return;
                    }
                }
                return;
            case 1:
                slot = gScriptObject->scripts[gScriptObject->slot].calledSlot;
                if (object->slot == slot || object->scripts[slot].priority == 15) {
                    gScriptObject->scripts[gScriptObject->slot].callState = 2;
                } else {
                    gScriptWaits = 1;
                }
                return;
            case 2:
                if (object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].priority == 15) {
                    gScriptObject->scripts[gScriptObject->slot].callState = 0;
                    object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
                    gScriptObject->pc += 3;
                } else {
                    gScriptWaits = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    gScriptObject->pc += 3;
}

/* Command 08: ... waits until it has begun. */
void evObjectRunStarted(void) {
    s32 id, i;
    FieldObject *object;

    if (busyButSongOrFace() == -1) {
        gScriptWaits = 1;
        return;
    }
    id = scriptArgObject(1);
    if (id != 0xFF) {
        object = &gMapObjects[id];
        if ((s32)object->flags & 0x10) {
            gScriptObject->scripts[gScriptObject->slot].callState = 0;
            object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
        } else {
            switch (gScriptObject->scripts[gScriptObject->slot].callState) {
            case 0:
                if (objectHasScript(object, gScriptCode[gScriptObject->pc + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (object->scripts[i].priority == 0xF && object->scripts[i].awaited == 0) {
                        object->scripts[i].pc = scriptGetEntry(id, gScriptCode[gScriptObject->pc + 2] & 0x1F);
                        object->scripts[i].priority = gScriptCode[gScriptObject->pc + 2] >> 5;
                        object->scripts[i].entry = gScriptCode[gScriptObject->pc + 2] & 0x1F;
                        gScriptObject->scripts[gScriptObject->slot].calledSlot = i;
                        object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 1;
                        gScriptObject->scripts[gScriptObject->slot].callState = 1;
                        return;
                    }
                }
                return;
            case 1:
                if (object->slot == gScriptObject->scripts[gScriptObject->slot].calledSlot || object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].priority == 0xF) {
                    gScriptObject->pc += 3;
                    gScriptObject->scripts[gScriptObject->slot].callState = 0;
                    object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
                } else {
                    gScriptWaits = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    gScriptObject->pc += 3;
}

/* Command E2: Wait until the window is closed; variable 4 is the line that was chosen. The window closes if the object goes off the screen. */
void evSayWait(void) {
    s32 window;

    if (objectHasWindow(gScriptObjectIndex) == -1) {
        gCommandsLeft += 0x20;
        variableSet(4, gScriptObject->answer);
        gScriptWaits = 1;
        gScriptObject->pc += 1;
        return;
    }
    if (gScriptObject->flags & 0x8000) {
        window = windowOfObject2(gScriptObjectIndex);
        if (window != -1) {
            if (!(gWindows[window]->state.b[3] & 1)) {
                FieldObject *c;

                window = windowOfObject(gScriptObjectIndex);
                if (window != -1) {
                    DrawSync(0);
                    fieldWindowClose(window);
                }
                c = gScriptObject;
                c->scripts[c->slot].priority = 0xF;
                gScriptWaits = 1;
                c->scripts[c->slot].entry = 0xFF;
            }
        }
    }
    gScriptWaits = 1;
}

/* Command E1: The player can choose a line in the window: the first, the last one. */
void evSayChoice(void) {
    if (objectHasWindow(gScriptObjectIndex) == 0) {
        s32 window = windowOfObject(gScriptObjectIndex);

        gWindows[window]->state.bit.noChoice = 0;
        gWindows[window]->state.bit.choice = gWindows[window]->firstChoice = gScriptCode[gScriptObject->pc + 1] >> 4;
        gWindows[window]->lastChoice = gScriptCode[gScriptObject->pc + 1] & 0xF;
        gWindows[window]->state.bit.asks = 1;
        gChoiceFirst = gScriptCode[gScriptObject->pc + 1] >> 4;
        gChoiceLast = gScriptCode[gScriptObject->pc + 1] & 0xF;
    }
    gScriptObject->pc += 2;
    gScriptWaits = 1;
}

/* Command E4: An object says something: object, text, flags, 4 bytes more. */
void evObjectSayLong(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gScriptObject->pc += 1;
        if (objectSay(object, 1) == -1) {
            gScriptObject->pc -= 1;
        }
        gScriptWaits = 1;
    } else {
        gScriptObject->pc += 8;
    }
}

/* Command E3: An object says something: object, text, flags, 2 bytes more. */
void evObjectSay(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gScriptObject->pc += 1;
        if (objectSay(object, 1) == -1) {
            gScriptObject->pc -= 1;
        }
        gScriptWaits = 1;
    } else {
        gScriptObject->pc += 6;
    }
}

/* Command E0: The object says something: text, flags. */
void evSay(void) {
    objectSay(gScriptObjectIndex, 0);
}

/* No faces are loaded. */
void facesClear(void) {
    s32 i;
    s16 v = -1;

    gFaceLoading = 0;
    gFaceSlotNext = 0;
    gFaceWanted = -1;
    for (i = 3; i >= 0; i--) {
        gFacesLoaded[i] = v;
    }
}

/* Which face an object has in a window. Pip (43) changes its face with its form; two flags change those of Serge and Kid. */
s32 faceNumber(s32 object, s32 side) {
    u16 t;
    u8 face;

    face = gFaceOfModel[0][gMapObjects[object].speaker * 2 + side];
    if (face == 0x2B && (u32)(gSave.chars[0x2B].portrait - 0x2B) < 6) {
        t = gSave.chars[0x2B].portrait;
        face = t;
    }
    if (((gFieldBits >> 18) & 1) && face == 1) {
        face = 0x5B;
    }
    if (face == 0 && !((gFieldBits >> 17) & 1) && gSave.chars[0].portrait == 0x31) {
        face = 0x31;
    }
    return face;
}

/* Find the face of an object in the VRAM; there are 4 places. If it is not there, start to load it (-1: wait). `place` is -1 if it has no face. */
s32 faceFind(s32 *place, s32 object, s32 side) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 face, i;
    u16 *p;

    if (gMapObjects[object].speaker == -1) {
        *place = -1;
        return 0;
    }
    if (busyButFace() == -1) {
        return -1;
    }
    face = faceNumber(object, side);
    if (gFaceLoading != 0) {
        if (gFaceWanted != face) {
            return -1;
        }
        if (filesWait(1) != 0) {
            return -1;
        }
        filesWait(0);
        imageClutLoad(gFacePicture, ((gFaceSlotNext & 1) << 5) | 0x300, (gFaceSlotNext >> 1) << 6, 0, gFaceSlotNext + 0xF3);
        vramStore(0, gFaceSlotNext + 0xF3, 0x100, 1, gFacePicture);
        clutSetStp((u32 *)gFacePicture, 0x100);
        vramLoad(0, gFaceSlotNext + 0xF3, 0x100, 1, gFacePicture);
        p = gFacePicture;
        for (i = 0; i < 0x100; i++) {
            if (p[i] & 0x7FFF) {
                p[i] = 0xFFFF;
            }
        }
        vramLoad(0, gFaceSlotNext + 0xF7, 0x100, 1, gFacePicture);
        memFree(gFacePicture);
        gFacesLoaded[gFaceSlotNext] = gFaceWanted;
        gFaceLoading = 0;
        gFaceWanted = -1;
        gFaceSlotNext = (gFaceSlotNext + 1) & 3;
    }
    for (i = 0; i < 4; i++) {
        if (face == gFacesLoaded[i]) {
            *place = i;
            return 0;
        }
    }
    if (gFaceWanted == -1) {
        gFaceWanted = face;
        fileSetDirectory(5);
        gFacePicture = (u16 *)memAlloc(fileSize(gFaceWanted + 0x736), 0, 2);
        fileLoad(gFaceWanted + 0x736, gFacePicture, 0);
        gFaceLoading = 1;
    }
    return -1;
}

/* An object says something. -1: not possible yet.
 * Flags: 1: the window does not open from where the object is, 2: a big one in the middle (4: at the bottom),
 * bits 2 and 3: 0: above or below the object as there is room, 1: below, 2: above, 3: in the middle,
 * 0x40: without the face, 0x800, 0x1000: the face for left, for right, 0x400: stays when the object is off the screen. */
s32 objectSay(s32 object, s32 unused) {
    s32 place, x, y, px, py, x2, y2, t, text, face, under, angle, flags, side, window, columns, rows, width;

    face = 0;
    under = 0;
    if (busyButFace() == -1 || gScreenLeaveStep != -1 || gBattleWanted != 0) {
        return -1;
    }
    gFaceWaits = 1;
    angle = (gMapObjects[object].angle + gField.speakerTurn + gMapObjects[object].rot.vy) & 0xFFF;
    if (((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] == 0) {
        flags = gScriptObject->windowFlags;
    } else {
        flags = ((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] | (gScriptObject->windowFlags & 0xFF00);
    }
    {
        u32 k = angle - 0x401;

        side = k < 0x800;
    }
    if (flags & 0x1000) {
        side = 0;
    }
    if (flags & 0x800) {
        side = 1;
    }
    if (faceFind(&place, object, side) == -1) {
        return -1;
    }
    gFaceWaits = 0;
    if (objectHasWindow(gScriptObjectIndex) != -1) {
        return -1;
    }
    window = windowFindFree();
    if (window != -1) {
        text = scriptArgU16(1);
        columns = textColumns(text);
        rows = ((s32 (*)(s32))textRows)(text);
        width = textWidth(text, gFieldMap.objects[object].speaker, window);
        if ((gFieldMap.objects[object].angle & 0xFFF) < 0x800) {
            gFieldMap.objects[object].state.w |= 0x10;
        } else {
            gFieldMap.objects[object].state.w &= ~0x10;
        }
        if (((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] == 0) {
            flags = gScriptObject->windowFlags;
        } else {
            flags = ((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] | (gScriptObject->windowFlags & 0xFF00);
        }
        if (flags & 2) {
            columns = 0x14;
            rows = 4;
            width = 0xF0;
        }
        if (gScriptObject->windowColumns != 0) {
            columns = gScriptObject->windowColumns;
            width = columns * 12;
        }
        if (gScriptObject->windowRows != 0) {
            rows = gScriptObject->windowRows;
        }
        if (!(flags & 0x40) && place != -1) {
            face = 1;
            rows = 4;
            if (!(flags & 2)) {
                width += 0x40;
            }
        }
        objectToScreen(object, &x, &y, -(gFieldMap.objects[object].height / 2));
        objectToScreen(gField.leader, &px, &py, 0);
        angle = (gFieldMap.objects[object].angle + gField.speakerTurn + gFieldMap.objects[object].rot.vy) & 0xFFF;
        {
            u32 k = angle - 0x401;

            side = k < 0x800;
        }
        x += gLayerScroll[0] - width / 2;
        y += gLayerScroll[1] - (rows * 13) / 2;
        switch ((flags >> 2) & 3) {
        case 0:
            if (!(gFieldMap.objects[object].state.bit.looksDown)) {
                switch (windowNewestPlace()) {
                case -1:
                case 0:
                    goto below;
                case 1:
                    goto above;
                default:
                    goto below;
                }
            } else {
                switch (windowNewestPlace()) {
                case 0:
                    goto below;
                case -1:
                case 1:
                    goto above;
                default:
                    goto below;
                }
            }
        case 1:
        below:
            objectToScreen(object, &x2, &y2, 0);
            under = 1;
            t = y2 + 8;
            y2 = t + gLayerScroll[1];
            break;
        case 2:
        above:
            objectToScreen(object, &x2, &y2, -gMapObjects[object].height);
            y2 += -8 + (gLayerScroll[1] - rows * 13);
            break;
        case 3:
            x = 0xA0 - width / 2;
            y2 = 0x6C - (rows * 13) / 2;
            break;
        }
        x2 = x;
        if (gScriptObject->windowX != 0) {
            x2 = gScriptObject->windowX - width / 2;
        }
        if (gScriptObject->windowY != 0) {
            y2 = gScriptObject->windowY - (rows * 13) / 2;
        }
        if (flags & 2) {
            x2 = 0xA0 - width / 2;
            if (!((flags >> 2) & 1)) {
                y2 = 0x41 - (rows * 13) / 2;
            } else {
                y2 = 0xB7 - (rows * 13) / 2;
            }
        }
        if (flags & 1) {
            x = x2;
            y = y2;
        }
        if (y2 < 0x14) {
            y2 = 0x14;
        }
        if (y2 > 0xC4 - rows * 13) {
            y2 = 0xC4 - rows * 13;
        }
        if (x2 < 0x20) {
            x2 = 0x20;
        }
        if (x2 > 0x120 - width) {
            x2 = 0x120 - width;
        }
        ((void (*)())fieldWindowOpen)(window, text, x2, y2, columns, rows, 0x280, gWindowLetterPlaces[window], flags, object, width, x, y, place, face, under, side); /* FAKE: the parameters were not known to be s16 */
        gScriptObject->pc += 4;
        return 0;
    }
    return -1;
}

/* Does any object hold the leader? */
void leaderHeldCheck(void) {
    s32 i;

    gField.bits.bit.leaderHeld = 0;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x10)) {
            gField.bits.bit.leaderHeld |= gFieldMap.objects[i].state.bit.holdsLeader;
        }
    }
}

/* Run the scripts of all objects for this frame. Of the scripts of an object the one with the lowest priority number runs, up to 8 commands; script 1 if there is none. */
void scriptsRunAll(void) {
    s32 i, j, m;

    gLeaderZone = -1;
    gFluAngle += (rand() & 0x1F) + 0x20;
    leaderHeldCheck();
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (i == gPartyObjects[0] || i == gPartyObjects[1] || i == gPartyObjects[2]) {
            gFieldMap.objects[i].flags &= 0xFFF7FF3F;
        } else {
            gFieldMap.objects[i].flags &= 0xFFF7FF7F;
        }
        {
            FieldObject *q = (FieldObject *)(i * sizeof(FieldObject) + (s32)gFieldMap.objects); /* FAKE: &gFieldMap.objects[i] */

            q->state.bit.backwards = 0;
            q->state.bit.running = 0;
        }
        gFieldMap.objects[i].lastY = gFieldMap.objects[i].y.w;
        gFieldMap.objects[i].shadowY = gFieldMap.objects[i].y.w >> 16;
    }
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x10)) {
            if (gField.bits.bit.gathers == 0 || (i != gPartyObjects[0] && i != gPartyObjects[1] && i != gPartyObjects[2])) {
                gScriptObject = &gFieldMap.objects[i];
                gScriptObjectIndex = i;
                m = 15;
                for (j = 0; j < 8; j++) {
                    if (gScriptObject->scripts[j].priority <= m) {
                        m = gScriptObject->scripts[j].priority;
                        gScriptObject->slot = j;
                    }
                }
                if (m == 15) {
                    gScriptObject->scripts[0].pc = scriptGetEntry(i, 1);
                    gScriptObject->scripts[0].priority = 7;
                    gScriptObject->slot = 0;
                }
                gScriptObject->pc = gScriptObject->scripts[gScriptObject->slot].pc;
                gScriptStops = 1;
                if (gScriptObject->state.bit.usesKeyItem == 1 && gScriptObject->scripts[gScriptObject->slot].entry == 2) {
                    gScriptObject->state.bit.usesKeyItem = 0;
                }
                scriptRunCommands(8);
                gScriptObject->scripts[gScriptObject->slot].pc = gScriptObject->pc;
            }
        }
    }
    leaderHeldCheck();
}

/* A new area: start the scripts of all objects (script 0 runs until it ends) and place the party. */
void scriptsStartArea(void) {
    s32 i, object;

    gField.leader = 0;
    gJoinsInArea = 0;
    gPartyObjects[0] = gPartyObjects[1] = gPartyObjects[2] = 0xFF;
    gFrames = 0x20;
    gAreaIsNew = 1;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gScriptObjectIndex = i;
        gScriptObject = &gFieldMap.objects[i];
        gScriptObject->pc = scriptGetEntry(i, 2);
        if (gScriptCode[gScriptObject->pc] == 0 || i == 0) {
            gScriptObject->flags |= 8;
        }
        gScriptObject->pc = scriptGetEntry(i, 3);
        if (gScriptCode[gScriptObject->pc] == 0 || i == 0) {
            gScriptObject->flags |= 4;
        }
        gScriptObject->pc = scriptGetEntry(i, 0);
    }
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gScriptObjectIndex = i;
        gScriptStops = 0;
        gScriptObject = &gFieldMap.objects[i];
        scriptRunCommands(0xFFFF);
        if (gFieldMap.objects[i].motion == -1) {
            gFieldMap.objects[i].motion = gFieldMap.objects[i].standMotion;
            gFieldMap.objects[i].state2.w |= 0x100;
        }
        gFieldMap.objects[i].lookAngle = gFieldMap.objects[i].angle - 0x400;
        objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
    }
    if (gField.leader == 0) {
        for (i = 0; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                gField.leader = gPartyObjects[i];
                gFieldMap.objects[gPartyObjects[i]].flags |= 1;
                break;
            }
        }
    }
    if (gAreaIsNew) {
        scrollStep(0);
        partyPlaceBeside();
        return;
    }
    gField.trailEnd[0] = gField.trailEnd[1] = 0;
    for (i = 0; i < 8; i++) {
        object = gField.watched[i];
        if (object != -1) {
            gFieldMap.objects[object].x.w = variableGet(i * 6 + 0x300) << 16;
            gFieldMap.objects[object].z.w = variableGet(i * 6 + 0x302) << 16;
            gFieldMap.objects[object].angle = variableGet(i * 6 + 0x304);
            objectToFloor(object, 0);
        }
    }
    if (gPartyObjects[1] != 0xFF && gFieldMap.objects[gPartyObjects[1]].triangle == 0) {
        gFieldMap.objects[gPartyObjects[1]].y.w = gFieldMap.objects[gField.leader].y.w;
        gFieldMap.objects[gPartyObjects[1]].ground = gFieldMap.objects[gField.leader].ground;
        gFieldMap.objects[gPartyObjects[1]].triangle = gFieldMap.objects[gField.leader].triangle;
    }
    if (gPartyObjects[2] != 0xFF && gFieldMap.objects[gPartyObjects[2]].triangle == 0) {
        gFieldMap.objects[gPartyObjects[2]].y.w = gFieldMap.objects[gField.leader].y.w;
        gFieldMap.objects[gPartyObjects[2]].ground = gFieldMap.objects[gField.leader].ground;
        gFieldMap.objects[gPartyObjects[2]].triangle = gFieldMap.objects[gField.leader].triangle;
    }
    for (i = 0; i < 0x80; i++) {
        trailAdd(gField.leader, 0);
    }
    if (gPartyObjects[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            trailAdd(gPartyObjects[1], 1);
        }
    }
}

/* Command FE 00: 0: the object leans with the floor, 1: all of them do. */
void evLeanNow(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->state.w |= 0x20000100;
    } else {
        gField.bits.bit.leanNow = 1;
    }
    gScriptObject->pc += 2;
}

/* Command FE 01: 1: never leave the object out as off the screen. */
void evAlwaysDrawn(void) {
    gScriptObject->state.bit.alwaysDrawn = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 02: How the picture goes away when the area is left. */
void evExitEffect(void) {
    gField.exitEffect = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 51: The part behind the surface gets another model. 0xFF: its own again. */
void evSurfaceModel(void) {
    s32 model, n;

    if (gScriptObject->state.bit.split) {
        DrawSync(0);
        actorFree(gScriptObject->actor2);
        n = scriptArg(1);
        if (n == 0xFF) {
            gScriptObject->state.bit.ownModel2 = 0;
            if (gScriptObject->flags & 0x400000) {
                model = objectPartyPlace(gScriptObjectIndex);
                if (model == -1) {
                    goto end;
                }
                {
                    gScriptObject->actor2 = actorMakeFixed(gCharSlots[model].model, 0);
                    actorClearFlags(gScriptObject->actor2, ACTOR_SHADOW);
                    actorSetTexture(gScriptObject->actor2, 1, 0, gCharSlots[model].x, gCharSlots[model].y);
                    actorSetClut(gScriptObject->actor2, gCharSlots[model].clutX, gCharSlots[model].clutY);
                }
            } else {
                model = gScriptObject->model;
                gScriptObject->actor2 = actorCreate(gAreaModels[model].model, 0);
                actorClearFlags(gScriptObject->actor2, ACTOR_SHADOW);
                actorSetTexture(gScriptObject->actor2, 1, 0, gAreaModels[model].x, gAreaModels[model].y);
                actorSetClut(gScriptObject->actor2, gAreaModels[model].clutX, gAreaModels[model].clutY);
            }
            actorStartMotion(gScriptObject->actor2, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
        } else {
            gScriptObject->model2 = n;
            gScriptObject->state.bit.ownModel2 = 1;
            gScriptObject->actor2 = actorCreate(gAreaModels[(s16)n].model, 0);
            actorClearFlags(gScriptObject->actor2, ACTOR_SHADOW);
            actorSetTexture(gScriptObject->actor2, 1, 0, gAreaModels[gScriptObject->model2].x, gAreaModels[gScriptObject->model2].y);
            actorSetClut(gScriptObject->actor2, gAreaModels[gScriptObject->model2].clutX, gAreaModels[gScriptObject->model2].clutY);
            actorStartMotion(gScriptObject->actor2, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
        }
        actorSetFlags(gScriptObject->actor2, gScriptObject->surfaceAxis);
        actorUpdateMotion(gScriptObject->actor2);
        actorBoneMatrices(gScriptObject->actor2);
        gParentMatrix = (MATRIX *)gScriptObject;
        actorWorldMatrices(gScriptObject->actor2);
        gScriptObject->lastMotion = -1;
    }
end:
    gScriptObject->pc += 3;
}

/* Command FE 03: Something of the object is behind a surface (in water, for example): which axis, where. That part becomes an actor of its own. */
void evSurface(void) {
    s32 s; /* FAKE: an object, a number and a CharSlot, one after the other in the same register */
    s32 r;

    s = (s32)gScriptObject;
    if (!((FieldObject *)s)->state.bit.split) {
        if (((FieldObject *)s)->flags & 0x400000) {
            s = objectPartyPlace(gScriptObjectIndex);
            if (s == -1) {
                goto end;
            }
            {
                s32 t = (s32)gCharSlots;

                do { /* FAKE: only steers register allocation */
                    s = s * 16;
                } while (0);
                s = s + t;
            }
            r = (s32)actorMakeFixed(((CharSlot *)s)->model, 0);
            gScriptObject->actor2 = (Actor *)r;
            actorClearFlags((Actor *)r, ACTOR_SHADOW);
            actorSetTexture(gScriptObject->actor2, 1, 0, ((CharSlot *)s)->x, ((CharSlot *)s)->y);
            actorSetClut(gScriptObject->actor2, ((CharSlot *)s)->clutX, ((CharSlot *)s)->clutY);
        } else {
            s = ((FieldObject *)s)->model;
            {
                s32 t = (s32)gAreaModels;

                do { /* FAKE: only steers register allocation */
                    s = s * 16;
                } while (0);
                s = s + t;
            }
            r = (s32)actorCreate(((CharSlot *)s)->model, 0);
            gScriptObject->actor2 = (Actor *)r;
            actorClearFlags((Actor *)r, ACTOR_SHADOW);
            actorSetTexture(gScriptObject->actor2, 1, 0, ((CharSlot *)s)->x, ((CharSlot *)s)->y);
            actorSetClut(gScriptObject->actor2, ((CharSlot *)s)->clutX, ((CharSlot *)s)->clutY);
        }
        gScriptObject->state.bit.split = 1;
        switch (gScriptCode[gScriptObject->pc + 1]) {
        case 0:
            gScriptObject->surfaceAxis = 4;
            break;
        case 1:
            gScriptObject->surfaceAxis = 8;
            break;
        case 2:
            gScriptObject->surfaceAxis = 0x10;
            break;
        }
        actorSetFlags(gScriptObject->actor2, gScriptObject->surfaceAxis);
        actorSetMotionSpeed(gScriptObject->actor2, 0x80);
        actorStartMotion(gScriptObject->actor2, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
        actorUpdateMotion(gScriptObject->actor2);
        actorBoneMatrices(gScriptObject->actor2);
        gParentMatrix = (MATRIX *)gScriptObject;
        actorWorldMatrices(gScriptObject->actor2);
        gScriptObject->surface = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 4], 0x80) * 2;
    }
end:
    gScriptObject->pc += 5;
}

/* Command FE 04: 1: the picture may leave the area. */
void evScrollNoBorders(void) {
    gField.bits.bit.noBorders = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 05: Vertical blanks for one frame. */
void evFrameTime(void) {
    gField.frameTime = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 06: 0: only boxes stop the object, whatever else is in its way it goes through; 1: not any more. */
void evMoveThrough(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags |= 0x2000;
    } else {
        c->flags &= ~0x2000;
    }
    gScriptObject->pc += 2;
}

/* Command FE 07: Does the object make steps while it turns? */
void evTurnSteps(void) {
    FieldObject *c = gScriptObject;

    c->state.bit.turns = gScriptCode[c->pc + 1];
    if (!c->state.bit.turns) {
        if (c->state.bit.turning == 1) {
            c->turnSpeed = c->oldTurnSpeed;
        }
        gScriptObject->state.bit.turning = 0;
        gScriptObject->state.bit.turnStart = 0;
    }
    gScriptObject->pc += 2;
}

/* Command FE 0C: ... another object. */
void evObjectTurnSteps(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        FieldMap *map = &gFieldMap;

        map->objects[object].state.bit.turns = gScriptCode[gScriptObject->pc + 1] & 1;
        if (!map->objects[object].state.bit.turns) {
            if (map->objects[object].state.bit.turning == 1) {
                map->objects[object].turnSpeed = map->objects[object].oldTurnSpeed;
            }
            map->objects[object].state.bit.turning = 0;
            map->objects[object].state.bit.turnStart = 0;
        }
    }
    gScriptObject->pc += 3;
}

/* Nothing waits for other colors. */
void whiteListClear(void) {
    s16 m;
    s32 i;

    gWhiteListNext = 0;
    m = -1;
    for (i = 15; i >= 0; i--) {
        gWhiteList[i].object = m;
    }
}

/* A model shall get other colors, as soon as whiteListApply runs. */
void whiteListAdd(s32 object, s32 colors) {
    gWhiteList[gWhiteListNext].object = object;
    gWhiteList[gWhiteListNext].colors = colors;
    gWhiteListNext = (gWhiteListNext + 1) & 0x1F;
}

/* Give the models that wait their new colors. (Looks at 16 of the 32 places only.) */
void whiteListApply(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gWhiteList[i].object != -1) {
            actorMakeWhiteClut(gFieldMap.objects[gWhiteList[i].object].actor, 0, 0x100, gWhiteList[i].colors + 0xF5);
            gWhiteList[i].object = -1;
        }
    }
}

/* Command FE 45: Make an object white (all colors of its palette); 0: only clear the flag. */
void evObjectWhite(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        if (!(gFieldMap.objects[object].flags & 0x4000) && gScriptCode[gScriptObject->pc + 1] != 0) {
            s32 colors = scriptArg(3);

            if (gAreaIsSetUp != 0) {
                whiteListAdd(object, colors);
            } else {
                actorMakeWhiteClut(gFieldMap.objects[object].actor, 0, 0x100, colors + 0xF5);
            }
        }
        gMapObjects[object].state.w = (gMapObjects[object].state.w & 0xF7FFFFFF) | ((gScriptCode[gScriptObject->pc + 1] & 1) << 27);
    }
    if (gScriptCode[gScriptObject->pc + 1] != 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc += 3;
    }
}

/* Command FE 08: Tell the effects which object is number n of the others. */
void evFighterOther(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.otherObject[scriptArg(2)] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 09: ... of the party. */
void evFighterParty(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.partyObject[scriptArg(2)] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 0A: ... of the monsters. */
void evFighterMonster(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.monsterObject[scriptArg(2)] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 0B: Clear one of the lists of the effects. */
void evFightersClear(void) {
    fightersClear(gScriptCode[gScriptObject->pc + 1]);
    gScriptObject->pc += 2;
}

/* Command FE 10: Wait until the battle is over; then the object does not hold the leader any more. */
void evBattleWait(void) {
    gCommandsLeft += 0x40;
    if (gBattleStarts == 0) {
        gScriptObject->pc++;
        gScriptObject->state.w &= ~1;
    } else {
        gScriptWaits = 1;
        gScriptObject->pc--;
    }
}

/* Command FE 11: 1: the picture moves at once, not slowly. */
void evScrollAtOnce(void) {
    gField.bits.bit.scrollsAtOnce = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 0D: Size of all objects (0x1000 is normal). */
void evAllObjectsScale(void) {
    s32 scale = scriptArg(1);
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        gFieldMap.objects[i].scale.vx = scale;
        gFieldMap.objects[i].scale.vy = scale;
        gFieldMap.objects[i].scale.vz = scale;
    }
    gScriptObject->pc += 3;
}

/* Command CB: Wait until the object looks where it should. */
void evTurnWait(void) {
    FieldObject *c = gScriptObject;

    if ((c->ground & 0xC000) || ((c->lookAngle + 0x400) & 0xFFF) == (c->angle & 0xFFF)) {
        c->pc++;
    }
    gScriptWaits = 1;
}

/* Command CC: ... another object. */
void evObjectTurnWait(void) {
    s32 object = scriptArgObject(1);

    if (object == 0xFF || (gMapObjects[object].ground & 0xC000) || ((gMapObjects[object].lookAngle + 0x400) & 0xFFF) == (gMapObjects[object].angle & 0xFFF)) {
        gScriptObject->pc += 2;
    }
    gScriptWaits = 1;
}

/* Command CA: Look where the walking command that follows leads to, before it starts. */
void evTurnBeforeWalk(void) {
    if (!(gScriptObject->state.bit.turnStart)) {
        s32 x = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x80);
        s32 z = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x40);

        if (gScriptCode[gScriptObject->pc + 3] == 2) {
            x += gScriptObject->x.h.hi;
            z += gScriptObject->z.h.hi;
        }
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
        }
        gScriptObject->state.w |= 0x6000;
    } else {
        gScriptObject->pc += 1;
    }
    gScriptWaits = 1;
}

/* Command FE 12: Scale of the copied picture. */
void evCopyScale(void) {
    gFieldCopyScale.vx = scriptArg(1);
    gFieldCopyScale.vy = scriptArg(3);
    gFieldCopyScale.vz = scriptArg(5);
    gScriptObject->pc += 7;
}

/* Command FE 13: ... its angles. */
void evCopyAngles(void) {
    gFieldCopyRot.vx = scriptArg(1);
    gFieldCopyRot.vy = scriptArg(3);
    gFieldCopyRot.vz = scriptArg(5);
    gScriptObject->pc += 7;
}

/* Command FE 14: ... 1: draw it. */
void evCopyShow(void) {
    gField.bits.bit.showsCopy = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 15: ... its place in the ordering table. */
void evCopyDepth(void) {
    gField.copyDepth = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 16: Not used, does nothing. */
void evUnusedFE16(void) {
}

/* Command FE 17: 1: Select does not change the leader. */
void evNoLeaderChange(void) {
    gField.bits.bit.noSwitch = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 18: 1: no menu. */
void evNoMenu(void) {
    gField.bits.bit.noMenu = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 7F: The same. */
void evNoMenu2(void) {
    evNoMenu();
}

/* Command FE 80: 1: the list of the key items does not open. */
void evNoItemWindow(void) {
    gField.bits.bit.noItemWindow = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 81: 1: although a script holds the leader, playerIsBusy says that he is not busy. */
void evNotBusyWhenHeld(void) {
    gField.bits.bit.notBusyWhenHeld = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 19: 1: the object looks for the floor under it in the air as well. */
void evGroundInAir(void) {
    gScriptObject->state.bit.groundInAir = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 26: Where the next pictures of the movie go in the VRAM. */
void evMoviePlace(void) {
    Movie *movie = &gMovie;
    FieldObject *c = gScriptObject;
    s32 v = gScriptCode[c->pc + 1];

    movie->placeWanted = 1;
    movie->newPlace = v;
    c->pc += 2;
}

/* Command FE 27: Stop the movie. */
void evMovieStop(void) {
    gMovie.stop = 1;
    gScriptObject->pc++;
}

/* Command FE 2A: 1: no ripples in water. */
void evNoRipples(void) {
    gScriptObject->state.bit.noRipples = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 2C: 1: no dust. */
void evNoDust(void) {
    gScriptObject->state.bit.noDust = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 2B: 0x10: volume of the steps, 0x11, 0x12: the sound of the steps on two kinds of ground. */
void evStepSounds(void) {
    switch (gScriptCode[gScriptObject->pc + 1]) {
    case 0x10:
        gField.stepVolume = scriptArg(2);
        break;
    case 0x11:
        gField.stepKind[0] = scriptArg(2);
        break;
    case 0x12:
        gField.stepKind[1] = scriptArg(2);
        break;
    }
    gScriptObject->pc += 4;
}

/* Command FE 2D: Walk in curves from now on: how far it turns in a frame. */
void evSteer(void) {
    s16 v = scriptArg(1);

    gScriptObject->steer = v;
    gScriptObject->state.w |= 0x2000000;
    gScriptObject->pc += 3;
}

/* Command FE 2E: ... not any more. */
void evSteerEnd(void) {
    gScriptObject->state.w &= ~0x02000000;
    gScriptObject->pc++;
}

/* Command FE 25: 1: the leader gets through when it pushes for a while. */
void evPushable(void) {
    gScriptObject->state.bit.pushable = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 33: 1: do not draw the part behind the surface. */
void evSurfacePartHide(void) {
    gScriptObject->state.bit.actor2Hidden = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 1A: Turn off all switches of the area. */
void evAreaBitsClear(void) {
    areaBitsClear();
    gScriptObject->pc++;
}

/* Command FE 1B: Begin to load another picture for the windows. */
void evWindowPictureLoad(void) {
    if (busyAny() == -1) {
        FieldObject *c = gScriptObject;
        s32 pc = c->pc;

        gScriptWaits = 1;
        c->pc = pc - 1;
        return;
    }
    filesWait(0);
    gWindowPictureLoading = 1;
    variableSet(0x44, gWindowFrame = scriptArg(1));
    fileSetDirectory(5);
    fileLoad(gWindowFrame + 0x725, gWindowPictureFile = memAlloc(fileSize(gWindowFrame + 0x725), 1, 2), 0);
    gScriptObject->pc += 3;
}

/* Command FE 1C: ... wait for it and use it. */
void evWindowPictureWait(void) {
    if (filesWait(1) != 0) {
        gScriptWaits = 1;
        gScriptObject->pc--;
    } else {
        filesWait(0);
        imageClutLoad(gWindowPictureFile, 0x380, 0, 0x100, 0xFD);
        memFree(gWindowPictureFile);
        windowWhiteClutMake();
        gWindowPictureLoading = 0;
        gScriptObject->pc++;
    }
}

/* Command FE 1D: Volume of the music: in how many frames, how much. */
void evSongVolume(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songFade(0, frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 1E: Pitch of the music: in how many frames, how many halftones. */
void evSongTranspose(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songTransposeFade(frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 1F: ... its tempo. */
void evSongTempo(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songTempoFade(frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 20: ... left or right. */
void evSongPan(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songPanFade(0, frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 23: Where a sound is, left or right: voice, frames, value. */
void evVoicePan(void) {
    s32 voice = scriptArg(1);
    s32 frames;

    gVoiceSounds[voice].pan = scriptArg(5);
    frames = scriptArg(3);
    soundPanFade(0, 1 << (voice + 8), frames, scriptArg(5));
    gScriptObject->pc += 7;
}

/* Command FE 24: ... its pitch. */
void evVoicePitch(void) {
    s32 voice = scriptArg(1);
    s32 frames;

    gVoiceSounds[voice].pitch = scriptArg(5);
    frames = scriptArg(3);
    soundPitchFade(0, 1 << (voice + 8), frames, scriptArg(5));
    gScriptObject->pc += 7;
}

/* Command FE 28: variable = frames that the movie still has */
void evVarMovieLeft(void) {
    u16 variable = scriptArgU16(1);

    variableSet(variable, gMovie.last - gFilmFrame);
    gScriptObject->pc += 3;
}

/* Command FE 21: Shake the picture: how much across and down, in how many frames. */
void evShake(void) {
    s16 left;
    s32 frames;

    gField.shakeLeft = left = scriptArg(5) + 1;
    frames = left;
    gField.shakeStepX = ((scriptArg(1) << 16) - gField.shakeX) / frames;
    gField.shakeStepY = ((scriptArg(3) << 16) - gField.shakeY) / frames;
    gField.shakeToX = scriptArg(1);
    gField.shakeToY = scriptArg(3);
    (*(FieldObject **)0x1F800004)->pc += 7; /* FAKE: gScriptObject */
}

/* Command FE 29: This voice goes on when the area is left (voicesKept is gFieldVoicesKept). */
void evVoiceKeep(void) {
    s32 v = scriptArg(1);

    gField.voicesKept |= 1 << ((v & 7) + 8);
    gScriptObject->pc += 3;
}

/* Command FE 34: From where the steps are heard: x, z, y, and how far. */
void evStepsEar(void) {
    SVECTOR *v;
    FieldState *s;

    gFieldEar.vx = scriptArgFlag(1, COMMAND[0xB], 0x80);
    v = &gFieldEar;
    v->vy = scriptArgFlag(5, COMMAND[0xB], 0x20);
    v->vz = scriptArgFlag(3, COMMAND[0xB], 0x40);
    s = (FieldState *)((u8 *)v - 0x6A8); /* FAKE: &gField */
    s->near = scriptArgFlag(7, COMMAND[0xB], 0x10);
    s->far = scriptArgFlag(9, COMMAND[0xB], 8);
    gScriptObject->pc += 0xC;
}

/* Command FE 49: The head looks to a side: height, angle. */
void evHeadSide(void) {
    VECTOR v;
    s32 angle;

    if (!(gScriptObject->flags & 0x4000)) {
        angle = (scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40) + gScriptObject->lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 6;
}

/* Command FE 53: ... of an object. */
void evObjectHeadSide(void) {
    VECTOR v;
    s32 i, angle;

    i = scriptArgObject(6);
    if (i != 0xFF && !(gFieldMap.objects[i].flags & 0x4000)) {
        angle = (scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40) + gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gFieldMap.objects[i].actor->look.vx = v.vx;
        gFieldMap.objects[i].actor->look.vy = v.vy;
        gFieldMap.objects[i].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[i].surface - v.vy;
                break;
            }
            gFieldMap.objects[i].actor2->look.vx = v.vx;
            gFieldMap.objects[i].actor2->look.vy = v.vy;
            gFieldMap.objects[i].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        }
    }
    gScriptObject->pc += 7;
}

/* Command FE 35: The head looks up or down: height. */
void evHeadUpDown(void) {
    VECTOR v;
    s32 angle;

    if (!(gScriptObject->flags & 0x4000)) {
        angle = (gScriptObject->lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 4;
}

/* Command FE 57: ... of an object. */
void evObjectHeadUpDown(void) {
    VECTOR v;
    s32 i, angle;

    i = scriptArgObject(4);
    if (i != 0xFF && !(gFieldMap.objects[i].flags & 0x4000)) {
        angle = (gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gFieldMap.objects[i].actor->look.vx = v.vx;
        gFieldMap.objects[i].actor->look.vy = v.vy;
        gFieldMap.objects[i].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[i].surface - v.vy;
                break;
            }
            gFieldMap.objects[i].actor2->look.vx = v.vx;
            gFieldMap.objects[i].actor2->look.vy = v.vy;
            gFieldMap.objects[i].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        }
    }
    gScriptObject->pc += 5;
}

/* Command FE 54: An object looks at a point: x, z, y. */
void evObjectLookAtPoint(void) {
    VECTOR v;
    s32 i;

    i = scriptArgObject(8);
    if (i != 0xFF && !(gFieldMap.objects[i].flags & 0x4000)) {
        v.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
        v.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
        v.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
        gFieldMap.objects[i].actor->look.vx = v.vx;
        gFieldMap.objects[i].actor->look.vy = v.vy;
        gFieldMap.objects[i].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i], gScriptObject->headEase);
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[i].surface - v.vy;
                break;
            }
            gFieldMap.objects[i].actor2->look.vx = v.vx;
            gFieldMap.objects[i].actor2->look.vy = v.vy;
            gFieldMap.objects[i].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        }
    }
    gScriptObject->pc += 9;
}

/* Command FE 30: The object looks at a point: x, z, y. */
void evLookAtPoint(void) {
    VECTOR v;

    if (!(gScriptObject->flags & 0x4000)) {
        v.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
        v.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
        v.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 8;
}

/* Command FE 55: An object, the second one, looks at the first one. */
void evObjectLookAtObject(void) {
    VECTOR v;
    s32 object, other;

    object = scriptArgObject(1);
    other = scriptArgObject(2);
    if (other != 0xFF && object != 0xFF && !(gFieldMap.objects[other].flags & 0x4000) && !(gFieldMap.objects[object].flags & 0x4000)) {
        actorGetPointPos(gFieldMap.objects[object].actor, 1, &v);
        gFieldMap.objects[other].actor->look.vx = v.vx;
        gFieldMap.objects[other].actor->look.vy = v.vy;
        gFieldMap.objects[other].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[other].actor, (MATRIX *)&gFieldMap.objects[other], gFieldMap.objects[other].headEase);
        if (gFieldMap.objects[other].state.bit.split) {
            switch (gFieldMap.objects[other].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[other].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[other].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[other].surface - v.vy;
                break;
            }
            gFieldMap.objects[other].actor2->look.vx = v.vx;
            gFieldMap.objects[other].actor2->look.vy = v.vy;
            gFieldMap.objects[other].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[other].actor2, (MATRIX *)&gFieldMap.objects[other], gFieldMap.objects[other].headEase);
        }
    }
    gScriptObject->pc += 3;
}

/* Command FE 31: The object looks at another one. */
void evLookAtObject(void) {
    VECTOR v;
    s32 object = scriptArgObject(1);

    if (object != 0xFF && !(gScriptObject->flags & 0x4000) && !(gMapObjects[object].flags & 0x4000)) {
        actorGetPointPos(gMapObjects[object].actor, 1, &v);
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 2;
}

/* Command FE 32: The object looks straight ahead again. */
void evLookEnd(void) {
    FieldObject *p = gScriptObject;

    if (!(p->flags & 0x4000)) {
        actorStopLook(p->actor, &p->m);
        if (gScriptObject->state.bit.split) {
            actorStopLook(gScriptObject->actor2, (MATRIX *)gScriptObject);
        }
    }
    gScriptObject->pc += 1;
}

/* Command FE 70: The object that the next battle starts at. */
void evBattleFighter(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.fighter = object;
    }
    gScriptObject->pc += 2;
}

/* Command FE 56: ... another object. */
void evObjectLookEnd(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        if (!(gFieldMap.objects[i].flags & 0x4000)) {
            actorStopLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i]);
            if (gFieldMap.objects[i].state.bit.split) {
                actorStopLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i]);
            }
        }
    }
    gScriptObject->pc += 2;
}

/* All HP for one of the party. */
void partyMemberHeal(s32 slot) {
    s32 character = gParty[slot];

    if (character != 0xFF) {
        gSave.chars[character].hp = gSave.chars[character].maxHp;
    }
}

/* Command FE 36: All HP: 0xF9: for everybody, 0xFA: for the party, 0xFD, 0xFE, 0xFF: for the first, second, third of it, below 0x2C: for a character. */
void evHeal(void) {
    s32 who = scriptArg(1);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 a = gSave.recruited[0];
        u32 b = gSave.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                gSave.chars[i].hp = gSave.chars[i].maxHp;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                gSave.chars[i + 0x20].hp = gSave.chars[i + 0x20].maxHp;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            partyMemberHeal(i);
        }
        break;
    case 0xFD:
        partyMemberHeal(0);
        break;
    case 0xFE:
        partyMemberHeal(1);
        break;
    case 0xFF:
        partyMemberHeal(2);
        break;
    default:
        if (who < 0x2C) {
            gSave.chars[who].hp = gSave.chars[who].maxHp;
        }
        break;
    }
    gScriptObject->pc += 3;
}

/* Give ailments to one of the party. */
void partyMemberMakeIll(s32 slot, s32 ailments) {
    s32 character = gParty[slot];

    if (character != 0xFF) {
        gSave.chars[character].status |= ailments;
    }
}

/* Take ailments (the low 8 bits) from one of the party. */
void partyMemberCure(s32 slot, s32 ailments) {
    s32 character = gParty[slot];

    if (character != 0xFF) {
        gSave.chars[character].status &= (ailments ^ 0xFF) | ~0xFF;
    }
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* as above, for this and the next one */

/* Command FE 3D: Give ailments: to whom (as in FE 36), which. */
void evMakeIll(void) {
    s32 who = scriptArg(1);
    s32 ailments = scriptArg(3);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 a = gSave.recruited[0];
        u32 b = gSave.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                gSave.chars[i].status |= ailments;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                gSave.chars[i + 0x20].status |= ailments;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            partyMemberMakeIll(i, ailments);
        }
        break;
    case 0xFD:
        partyMemberMakeIll(0, ailments);
        break;
    case 0xFE:
        partyMemberMakeIll(1, ailments);
        break;
    case 0xFF:
        partyMemberMakeIll(2, ailments);
        break;
    default:
        if (who < 0x2C) {
            gSave.chars[who].status |= ailments;
        }
        break;
    }
    gScriptObject->pc += 5;
}

__asm__(".section .rodata\n.align 3\n.section .text");

/* Command FE 3E: Take ailments away: from whom, which. */
void evCure(void) {
    s32 who = scriptArg(1);
    s32 ailments = scriptArg(3);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 a = gSave.recruited[0];
        u32 b = gSave.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                gSave.chars[i].status &= (ailments ^ 0xFF) | ~0xFF;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                gSave.chars[i + 0x20].status &= (ailments ^ 0xFF) | ~0xFF;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            partyMemberCure(i, ailments);
        }
        break;
    case 0xFD:
        partyMemberCure(0, ailments);
        break;
    case 0xFE:
        partyMemberCure(1, ailments);
        break;
    case 0xFF:
        partyMemberCure(2, ailments);
        break;
    default:
        if (who < 0x2C) {
            gSave.chars[who].status &= (ailments ^ 0xFF) | ~0xFF;
        }
        break;
    }
    gScriptObject->pc += 5;
}

/* Command FE 37: variable = HP of a character. */
void evVarHp(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        variableSet(scriptArgU16(1), gSave.chars[character].hp);
    } else {
        variableSet(scriptArgU16(1), 0);
    }
    gScriptObject->pc += 5;
}

/* Command FE 38: HP of a character: at least 1, not above the maximum. */
void evHpSet(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        s32 hp = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);

        if (hp <= 0) {
            hp = 1;
        }
        if (gSave.chars[character].maxHp < hp) {
            hp = gSave.chars[character].maxHp;
        }
        gSave.chars[character].hp = hp;
    }
    gScriptObject->pc += 6;
}

/* Command FE 39: More HP for a character. */
void evHpAdd(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        s32 hp = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80) + gSave.chars[character].hp;

        if (gSave.chars[character].maxHp < hp) {
            hp = gSave.chars[character].maxHp;
        }
        gSave.chars[character].hp = hp;
    }
    gScriptObject->pc += 6;
}

/* Command FE 3A: Less HP for a character, at least 1 is left; twice as much with burns (8). */
void evHpSub(void) {
    s32 character = scriptCharNumber(scriptArg(3));
    s32 hp;

    if (character != 0xFF) {
        if (((s32)gSave.chars[character].itemStatus | gSave.chars[character].status) & 8) {
            hp = gSave.chars[character].hp - scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80) * 2;
        } else {
            hp = gSave.chars[character].hp - scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        }
        if (hp <= 0) {
            hp = 1;
        }
        gSave.chars[character].hp = hp;
    }
    gScriptObject->pc += 6;
}

/* Command FE 3B: variable = ailments of a character. */
void evVarAilments(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        variableSet(scriptArgU16(1), (gSave.chars[character].itemStatus | (s32)gSave.chars[character].status) & 0xFF);
    }
    gScriptObject->pc += 5;
}

/* Command FE 64: Object bit 10 of state2 (actorFlag8): actorSetFlags(actor, 0x100). */
void evObjectActorFlag(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        gMapObjects[object].state2.bit.actorFlag8 = gScriptCode[gScriptObject->pc + 1];
    }
    gScriptObject->pc += 3;
}

/* Command FE 63: The next song is loaded piece by piece (gSongInPieces). */
void evSongInPieces(void) {
    if (busyAny() == -1) {
        gScriptWaits = 1;
        gScriptObject->pc--;
    } else {
        gSongInPieces = 1;
        gScriptObject->pc++;
    }
}

/* Command FE 62: How slowly the head of an object turns. */
void evObjectHeadEase(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gMapObjects[object].headEase = scriptArg(2);
    }
    gScriptObject->pc += 4;
}

/* Command FE 3C: How slowly the head turns. */
void evHeadEase(void) {
    s16 v = scriptArg(1);

    gScriptObject->headEase = v;
    gScriptObject->pc += 3;
}

/* Command FE 2F: A new game: the save data and all variables as at the start, but variable 0x34 stays. */
void evGameReset(void) {
    u16 kept = gScriptVars[0x1A];
    s32 i, v;

    saveDataInitAtStart();
    settingsReset();
    gArea = 8;
    variableSet(6, 8);
    newGameStory();
    for (i = 0x1E7; i >= 0; i--) {
        gScriptVars[i] = 0;
    }
    for (i = 0; i < 0x200; i++) {
        gScriptVars[i + 0x200] = 0;
    }
    gScriptVars[0x1A] = kept;
    gSave.story[0x1A] = kept;
    v = gDiscNumber - 1;
    gScriptVars[0x21] = v;
    gSave.story[0x21] = v;
    gScriptObject->pc += 1;
}

/* Command FE 3F: A new game begins. After the end of an old one the things of that one stay. */
void evGameNew(void) {
    if (gSave.story[0x3F] == 0) {
        saveDataInitNewGame();
        newGameParty();
        gSave.windowPictures = 0x203;
    } else {
        newGameParty();
        gSave.keyItems[1] |= 0x30000000;
    }
    gScriptObject->pc += 1;
}

/* Command FE 41: 1: the steps of the whole party are heard. */
void evPartySteps(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF) {
            gFieldMap.objects[gPartyObjects[i]].state.bit.hasSteps = gScriptCode[gScriptObject->pc + 1];
        }
    }
    gScriptObject->pc += 2;
}

/* Command FE 5C: The sound of the steps of an object: which of the two, sound (0xFF: from the ground). (Its bit is set in the object that runs this, not in the other one: probably a mistake.) */
void evObjectStepSound(void) {
    s32 object = scriptArgObject(2);
    s32 sound;

    if (object != 0xFF) {
        sound = scriptArg(3);
        gMapObjects[object].stepSounds[gScriptCode[gScriptObject->pc + 1]] = sound;
        if (sound == 0xFF) {
            gScriptObject->state.w &= ~0x1000000;
        } else {
            gScriptObject->state.w |= 0x1000000;
        }
    }
    gScriptObject->pc += 5;
}

/* Command FE 40: The steps of the object are heard: like those of which character. Not for the party. */
void evStepsLike(void) {
    if (!(gScriptObject->flags & 0x400000)) {
        gScriptObject->character = scriptArg(1);
        gScriptObject->state.w |= 0x1000000;
    }
    gScriptObject->pc += 3;
}

/* Command FE 43: The volume of the sound that comes from the object: volume, frames. */
void evOwnSoundVolume(void) {
    s32 volume = scriptArg(1);
    s32 frames = scriptArg(3);

    placeSoundVolume(gScriptObjectIndex, volume, frames);
    gScriptObject->pc += 5;
}

/* Command FE 42: 1: a reset with the controller is possible. */
void evSoftReset(void) {
    gField.bits.bit.softReset = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 4D: 1: the controller may shake. */
void evPadShake(void) {
    gVibrationOn = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* How often an element in a grid can be used: write it. */
void gridUsesWrite(s32 place, s32 character, s32 uses) {
    if (!(place & 1)) {
        gSave.gridUses[(place >> 1) + character * 22] = uses | (gSave.gridUses[(place >> 1) + character * 22] & 0xF0);
    } else {
        gSave.gridUses[(place >> 1) + character * 22] = (gSave.gridUses[(place >> 1) + character * 22] & 0xF) | (uses << 4);
    }
}

/* ... read it. */
s32 gridUsesRead(s32 place, s32 character) {
    if (!(place & 1)) {
        return gSave.gridUses[(place >> 1) + character * 22] & 0xF;
    }
    return gSave.gridUses[(place >> 1) + character * 22] >> 4;
}

/* Take all elements out of a grid, back to the others. */
void gridTakeAllOut(s32 character) {
    s32 i;

    for (i = 0; i < 0x30; i++) {
        if ((gSave.chars[character].grid[i] & 0x1FF) < 0x80) {
            u8 uses = gridUsesRead(i, character);

            elementsGive(gSave.chars[character].grid[i] & 0x1FF, uses, 1);
            gSave.chars[character].grid[i] &= 0xC000;
            gridUsesWrite(i, character, 0);
        }
    }
}

/* Command FE 6F: 0: Serge alone is left: the elements and armor of all go back, who was there is remembered. 1: all are there again. */
void evPartyBreakUp(void) {
    s32 i, j;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        u32 a, b;

        for (i = 0; i < 0x2C; i++) {
            if ((u32)gSave.recruited[i >> 5] & (1 << (i & 0x1F))) {
                gridTakeAllOut(i);
                for (j = 0; j < 3; j++) {
                    if (gSave.chars[i].accessories[j] != 0) {
                        thingGive(gSave.chars[i].accessories[j]);
                        gSave.chars[i].accessories[j] = 0;
                    }
                }
            }
        }
        a = gSave.recruited[0];
        b = gSave.recruited[1];
        gSave.recruited[0] = 1;
        gSave.recruited[1] = 0;
        gSave.pinned[1] = 0;
        gSave.gone[0] = 0;
        gSave.gone[1] = 0;
        gSave.pinned[0] = 1;
        gSave.oldFriends[0] = a;
        gSave.oldFriends[1] = b;
    } else {
        gSave.recruited[0] |= gSave.oldFriends[0];
        gSave.recruited[1] |= gSave.oldFriends[1];
    }
    gScriptObject->pc += 2;
}

/* Command FE 6B: 1: Serge's name stays although he looks different. */
void evOwnName(void) {
    gField.bits.bit.ownName = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 6E: variable = song that plays. */
void evVarSong(void) {
    variableSet(scriptArgU16(1), gSongNumber);
    gScriptObject->pc += 3;
}

/* Command FE 83: Clear bit 5 of the second of the 24 variables that the scripts of the battles keep. (resultDrops should do it as well when item 0x25 is won, but its test is never true.) */
void evBattleVarBit5Off(void) {
    gSave.story[0x1E9] &= ~0x20;
    gScriptVars[0x1E9] &= ~0x20;
    gScriptObject->pc++;
}

/* Command FE 82: variable = level stars. */
void evVarStars(void) {
    variableSet(scriptArgU16(1), gSave.stars);
    gScriptObject->pc += 3;
}

/* Command FE 6D: All level stars can be used for summons again. */
void evSummonStarsBack(void) {
    gSave.summonStars = gSave.stars;
    gScriptObject->pc++;
}

/* Command FE 6C: 1: Serge's face stays although he looks different. */
void evOwnFace(void) {
    gField.bits.bit.ownFace = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 44: Wait until the drawing is done. */
void evDrawWait(void) {
    DrawSync(0);
    gScriptObject->pc++;
}

/* Command FE 46: Where the object is in the hand of the one that carries it: x, z, y. */
void evHandPlace(void) {
    gScriptObject->handPos.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
    gScriptObject->handPos.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
    gScriptObject->handPos.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    gScriptObject->pc += 8;
}

/* Command FE 47: ... its angles. */
void evHandAngles(void) {
    gScriptObject->handRot.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
    gScriptObject->handRot.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
    gScriptObject->handRot.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    gScriptObject->pc += 8;
}

/* Command FE 48: variables = place of a bone: object, bone, x, z, y. */
void evVarBonePlace(void) {
    VECTOR v;
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        actorGetPointPos(gMapObjects[object].actor, scriptArg(2), &v);
        variableSet(scriptArgU16(4), v.vx);
        variableSet(scriptArgU16(6), v.vz);
        variableSet(scriptArgU16(8), v.vy);
    } else {
        variableSet(scriptArgU16(4), 0);
        variableSet(scriptArgU16(6), 0);
        variableSet(scriptArgU16(8), 0);
    }
    gScriptObject->pc += 10;
}

/* Command FE 50: The area looks as it was left: the objects of FE 4F and the picture are where they were. */
void evAreaAsLeft(void) {
    gAreaIsNew = 0;
    gLayerScroll[0] = variableGet(0x330);
    gLayerScroll[1] = variableGet(0x332);
    gScriptObject->pc++;
}

/* Command FE 4F: The place of an object is remembered: object, which of 8. */
void evPlaceRemember(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.watched[scriptArg(2) & 7] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 4C: This object is the leader now. */
void evLeader(void) {
    s32 object = scriptArgObject(1);
    s32 i;

    if (object != 0xFF) {
        for (i = 0; i < gFieldMap.nobjects; i++) {
            gFieldMap.objects[i].flags &= ~1;
        }
        gField.leader = object;
        ((FieldObject *)(object * sizeof(FieldObject) + (s32)gMapObjects))->flags |= 1; /* FAKE: gMapObjects[object] */
    }
    gScriptObject->pc += 2;
}

/* Command FE 4B: 1: the object is not drawn, and has no shadow. */
void evInvisible(void) {
    FieldObject *c = gScriptObject;

    if (gScriptCode[c->pc + 1] == 0) {
        c->flags &= ~0x100000;
    } else {
        c->flags |= 0x100000;
    }
    gScriptObject->pc += 2;
}

/* Command FE 52: This character goes to the first place of the party. */
void evPartyFirst(void) {
    s32 character = scriptArg(1);
    s32 i, t;

    for (i = 0; i < 3; i++) {
        if (gParty[i] == character) {
            break;
        }
    }
    if ((u32)(i - 1) < 2) {
        partyModelUnready(i);
        partyModelUnready(0);
        partyModelsExchange(i, 0);
        partyModelReady(0);
        partyModelReady(i);
        t = gParty[0];
        gParty[0] = gParty[i];
        gParty[i] = t;
    }
    gScriptObject->pc += 3;
}

/* Command FE 6A: Turn the angles that decide if a speaker looks left or right. */
void evSpeakerSideTurn(void) {
    gField.speakerTurn = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 69: 0: put Kid's elements away (into the variables 0x334 and 0x394), 1: give them back to the others. A mistake of the original: how often they can be used is stored as 4 bits, two in a variable, but looked up at i and not at i / 2. */
void evKidElements(void) {
    s32 i;
    u16 element;
    s32 uses;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        for (i = 0; i < 0x18; i++) {
            gSave.story[0x1CA + i] = gScriptVars[0x1CA + i] = 0;
            gSave.story[0x19A + i] = gScriptVars[0x19A + i] = 0;
        }
        for (i = 0; i < 0x30; i++) {
            element = gSave.chars[1].grid[i] & 0x1FF;
            if (element < 0x80) {
                gScriptVars[0x19A + i] = element;
                gSave.story[0x19A + i] = element;
                gSave.chars[1].grid[i] &= 0xC000;
                uses = gridUsesRead(i, 1);
                gridUsesWrite(i, 1, 0);
                if (!(i & 1)) {
                    gSave.story[0x1CA + (i >> 1)] = gScriptVars[0x1CA + (i >> 1)] |= uses & 0xFF;
                } else {
                    gSave.story[0x1CA + (i >> 1)] = gScriptVars[0x1CA + (i >> 1)] |= (uses & 0xFF) << 4;
                }
            }
        }
    } else {
        for (i = 0; i < 0x30; i++) {
            elementsGive(gSave.story[0x19A + i], (gSave.story[0x1CA + i] >> ((i & 1) << 2)) & 0xF, 1);
            gSave.story[0x19A + i] = 0;
            gScriptVars[0x19A + i] = 0;
        }
        for (i = 0; i < 0x18; i++) {
            gScriptVars[0x1CA + i] = gSave.story[0x1CA + i] = 0;
        }
    }
    gScriptObject->pc += 2;
}

/* Not now (1)? Something is being loaded or a window is open; then the command is tried again. */
s32 scriptNotNow(void) {
    gScriptWaits = 1;
    if (busyAny() == -1 || windowIsOpen() != 0) {
        gScriptObject->pc--;
        return 1;
    }
    return 0;
}

/* Command FE 4A: Give a character a name. */
void evNameEntry(void) {
    if (scriptNotNow() == 0) {
        gNameEntryWho = scriptArg(1);
        gNameEntryWanted = 1;
        menuProgramLoad(0x1);
        gScriptObject->pc += 3;
    }
}

/* Command FE 5E: The element shop: which. */
void evElementShop(void) {
    if (scriptNotNow() == 0) {
        gShopNumber = scriptArg(1);
        gElementShopWanted = 1;
        menuProgramLoad(0xBD);
        gScriptObject->pc += 3;
    }
}

/* Command FE 67: The trader: which. */
void evTrader(void) {
    if (scriptNotNow() == 0) {
        gShopNumber = scriptArg(1);
        gTraderWanted = 1;
        menuProgramLoad(0xBD);
        gScriptObject->pc += 3;
    }
}

/* Command FE 68: The smith: which. */
void evSmith(void) {
    if (scriptNotNow() == 0) {
        gShopNumber = scriptArg(1);
        gSmithWanted = 1;
        menuProgramLoad(0xBD);
        gScriptObject->pc += 3;
    }
}

/* Command FE 72: The menu. */
void evMenu(void) {
    if (scriptNotNow() == 0) {
        gMenuWanted = 1;
        menuProgramLoad(3);
        gScriptObject->pc++;
    }
}

/* Command FE 85: After the end: all equipment and elements go back, then the game can be saved. */
void evSaveAtEnd(void) {
    s32 i, j;

    if (scriptNotNow() == 0) {
        for (i = 0; i < 0x2C; i++) {
            if (((u32)gSave.recruited[i >> 5] | gSave.oldFriends[i >> 5]) & (1 << (i & 0x1F))) {
                gridTakeAllOut(i);
                if (gSave.chars[i].weapon != 0) {
                    thingGive(gSave.chars[i].weapon);
                    gSave.chars[i].weapon = 0;
                }
                if (gSave.chars[i].armor != 0) {
                    thingGive(gSave.chars[i].armor);
                    gSave.chars[i].armor = 0;
                }
                for (j = 0; j < 3; j++) {
                    if (gSave.chars[i].accessories[j] != 0) {
                        thingGive(gSave.chars[i].accessories[j]);
                        gSave.chars[i].accessories[j] = 0;
                    }
                }
            }
        }
        gScriptVars[0x3F] = 3;
        gSave.story[0x3F] = 3;
        menuProgramLoad(3);
        {
            FieldObject *c = gScriptObject;
            s32 pc = c->pc;

            gSaveAtEndWanted = 1;
            c->pc = pc + 1;
        }
    }
}

/* Command FE 84: New Game+: keep the save data and choose a saved game. */
void evNewGamePlus(void) {
    if (scriptNotNow() == 0) {
        SaveData *p;
        FieldObject *c;
        s32 t;

        gNewGamePlusStarting = 1;
        p = memTake(0x37D0, 0);
        gOldSave = p;
        *p = gSave;
        menuProgramLoad(3);
        c = gScriptObject;
        t = c->pc;
        gNewGamePlusWanted = 1;
        c->pc = t + 1;
    }
}

/* Command FE 59: The start screen. */
void evStartScreen(void) {
    if (scriptNotNow() == 0) {
        menuProgramLoad(3);
        gStartScreenWanted = 1;
        gScriptObject->pc++;
    }
}

/* Command FE 4E: 1: the leader always runs. */
void evAlwaysRun(void) {
    gField.bits.bit.alwaysRuns = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 5F: 1: never leave out the motions of the object. */
void evEveryFrame(void) {
    gScriptObject->state2.bit.everyFrame = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 5D: 0: a character has to stay in the party, 1: not any more. */
void evCharPin(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        charPin(scriptArg(2));
    } else {
        charUnpin(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command FE 60: 0: a character is gone for now, 1: is there again. */
void evCharGone(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        charSetGone(scriptArg(2));
    } else {
        charSetBack(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command FE 61: Wait until the menu, shop and so on are over. */
void evScreensWait(void) {
    if (gPartyScreenWanted == 0 && gMonsterMenuWanted == 0 && gNameEntryWanted == 0 && gElementShopWanted == 0 && gTraderWanted == 0 && gMenuWanted == 0 && gSaveAtEndWanted == 0 && gSmithWanted == 0 && gStartScreenWanted == 0 && gNewGamePlusWanted == 0) {
        gScriptObject->pc += 1;
    } else {
        gScriptWaits = 1;
        gScriptObject->pc -= 1;
    }
}

/* Command FE 66: The trail begins anew here. */
void evTrailsReset(void) {
    s32 i;

    if (gPartyObjects[0] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            trailAdd(gField.leader, 0);
        }
    }
    if (gPartyObjects[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            trailAdd(gPartyObjects[1], 1);
        }
    }
    gScriptObject->pc += 1;
}

/* How many bits are set in both? */
s32 bitsCountBoth(s32 bits, s32 mask) {
    s32 n = 0;
    u16 x = bits & mask;
    s32 i;

    for (i = 15; i >= 0; i--) {
        if (x & 1) {
            n++;
        }
        x >>= 1;
    }
    return n;
}

/* Command FE 7D: Take elements, armor and accessories from a character. */
void evCharStrip(void) {
    s32 character = scriptArg(1);
    s32 i;

    gridTakeAllOut(character);
    for (i = 0; i < 3; i++) {
        if (gSave.chars[character].accessories[i] != 0) {
            thingGive(gSave.chars[character].accessories[i]);
            gSave.chars[character].accessories[i] = 0;
        }
    }
    gScriptObject->pc += 3;
}

/* Command FE 7C: Give a character another weapon. */
void evCharWeapon(void) {
    s32 weapon = scriptArg(3);

    itemsGive(gSave.chars[scriptArg(1)].weapon, 1);
    gSave.chars[scriptArg(1)].weapon = weapon;
    gScriptObject->pc += 5;
}

/* Put an element into the last place of a level; what is there goes back to the others. */
void scriptGridPutLast(s32 level) {
    s32 i, place;
    s32 character = scriptArg(1);
    s32 old;

    i = 0;
    place = 0;
    for (; i < level; i++) {
        if (i == level - 1) {
            place += bitsCountBoth(gSave.chars[character].gridOpen[i], 0xFF);
        } else {
            place += bitsCountBoth(gSave.chars[character].gridOpen[i], 0xFFFF);
        }
    }
    place--;
    old = gSave.chars[character].grid[place] & 0x1FF;
    if (old != 0 && old < 0x80) {
        elementsGive(old, 1, 1);
    }
    gSave.chars[character].grid[place] = (scriptArg(3) - 0x200) | (gSave.chars[character].grid[place] & 0xC000);
    gScriptObject->pc += 5;
}

/* Command FE 73: An element at the end of level 7: character, element. */
void evGridLevel7(void) {
    scriptGridPutLast(7);
}

/* Command FE 74: ... of level 5. */
void evGridLevel5(void) {
    scriptGridPutLast(5);
}

/* Command FE 79: ... of level 3. */
void evGridLevel3(void) {
    scriptGridPutLast(3);
}

/* Command FE 65: 0: another disc is needed: which. Else: wait until it is there. */
void evDiscChange(void) {
    FieldObject *c = gScriptObject;
    s32 pc = c->pc;

    gScriptWaits = 1;
    if (gScriptCode[pc + 1] == 0) {
        gDiscChangeWanted = 1;
        variableSet(0x42, scriptArg(2));
        gScriptObject->pc += 4;
    } else {
        c->pc = gDiscChangeWanted ? pc - 1 : pc + 2;
    }
}

/* Command FE 77: The buttons that work. */
void evButtonsAllowed(void) {
    gField.buttons = scriptArgU16(1);
    gScriptObject->pc += 3;
}

/* Command FE 76: variable = place in the song. */
void evVarSongPlace(void) {
    s32 variable = scriptArgU16(1) & 0xFFFF;

    variableSet(variable, songGetPlace());
    gScriptObject->pc += 3;
}

/* Command FE 7B: The color of Serge. */
void evSergeColor(void) {
    s32 element = scriptArg(1);

    gSave.chars[0].element = (gSave.chars[0].element & 7) | (1 << (element + 3));
    gScriptObject->pc += 3;
}

/* Command E9: If picture n for the windows has been found; else go on at another place. */
void evIfWindowPicture(void) {
    s32 n = scriptArg(1);

    if ((gSave.windowPictures >> n) & 1) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command FE 7A: Picture n for the windows has been found. */
void evWindowPictureFound(void) {
    s32 n = scriptArg(1);

    gSave.windowPictures |= 1 << n;
    gScriptObject->pc += 3;
}

/* Command FE 75: Choose three monsters: which row. */
void evMonsterScreen(void) {
    if (busyAny() == -1) {
        gScriptObject->pc--;
    } else {
        FieldObject *c;
        s32 t;

        gMonsterChoiceRow = scriptArg(1);
        c = gScriptObject;
        t = c->pc;
        gMonsterMenuWanted = 1;
        c->pc = t + 3;
    }
    gScriptWaits = 1;
}

/* Command FE 5B: Choose the party. */
void evPartyScreen(void) {
    if (busyAny() == -1) {
        gScriptObject->pc--;
    } else {
        gPartyScreenWanted = 1;
        gScriptObject->pc++;
    }
    gScriptWaits = 1;
}

/* Command FE 71: 1: Kid has another face (0x5B). */
void evKidFace(void) {
    gField.bits.bit.otherFace = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 5A: 1: the light of the object does not depend on the floor. */
void evOwnLight(void) {
    gScriptObject->state.bit.ownLight = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 58: How the object is drawn: 0: as usual, 1: transparent as before, else: 2 and 3 are actor flags 0x40 and 0x20. */
void evDrawMode(void) {
    FieldObject *c = gScriptObject;

    switch (gScriptCode[c->pc + 1]) {
    case 0:
        c->state.w &= ~0x40000000;
        break;
    case 1:
        c->state.w |= 0x40000000;
        break;
    default:
        gScriptObject->state.w |= 0x40000000;
        gScriptObject->state2.b[0] = gScriptCode[gScriptObject->pc + 1];
        break;
    }
    gScriptObject->pc += 2;
}

/* Command FE 7E: If Mojo still has this name, he is called Mojoy now. */
void evMojoRename(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (gSave.names[0x1B].b[i] != gMojoName[i]) {
            gScriptObject->pc++;
            return;
        }
    }
    gSave.names[0x1B].b[4] = 100;
    gSave.names[0x1B].b[5] = 0;
    gScriptObject->pc += 1;
}

/* Command FE: The next byte is the number of another command. */
void evMore(void) {
    s32 pc = ++gScriptObject->pc;

    gMoreCommands[gScriptCode[pc]]();
}

/* Run up to n commands of the script of gScriptObject. In the first run (gScriptStops is 0) there is no limit. */
void scriptRunCommands(s32 n) {
    s32 i;

    gScriptWaits = 0;
    gCommandsLeft = n;
    busyTellScripts();
    for (i = 0; i < gCommandsLeft; i++) {
        FieldObject *c = gScriptObject;
        u8 *p = gScriptCode;

        p += c->pc;
        if (*p == 0) {
            c->scripts[c->slot].priority = 0xF;
            c->scripts[c->slot].entry = 0xFF;
            return;
        }
        gScriptCommands[*p]();
        if (gScriptStops == 0) {
            i = 0;
            gCommandsLeft = 0xFFFF;
        } else if (i >= 0x41) {
            return;
        }
        if (gScriptWaits == 1 && gScriptStops == 1) {
            return;
        }
    }
}

/* A variable (0x1A, 0x1C ...) as text. The second argument chooses one of two kinds of digits. */
u8 *textOfVariable(s32 n, s32 b) {
    s32 x = variableGet(n * 2 + 0x1A);
    s32 add, c, i, j;

    numberToDigits(x, gNumberTexts[n + b]);
    if (b == 0) {
        add = 0xD0;
        c = 0xF6;
    } else {
        add = 0x28;
        c = 0x23;
    }
    j = 0;
    for (i = 0; i < 4; i++) {
        if (gNumberTexts[n + b][i + 1] != 0) {
            break;
        }
        j++;
    }
    for (i = 0; i < 5; i++) {
        gNumberTexts[n + b][i + 1] += add;
    }
    if (x < 0) {
        gNumberTexts[n + b][j] = c;
        return &gNumberTexts[n + b][j];
    }
    return &gNumberTexts[n + b][j + 1];
}

/* Draw the hand of the player (or the arrow). */
void handDraw(s32 x, s32 y, u32 *ot, s32 buffer, s32 frame, s32 arrow) {
    POLY_FT4 *p = &gHandPolys[buffer + arrow];

    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 16;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 16;
    p->x3 = x + 16;
    p->y3 = y + 16;
    p->u0 = frame * 16 + arrow * 32;
    p->v0 = 0x50;
    p->u1 = frame * 16 + 16 + arrow * 32;
    p->v1 = 0x50;
    p->u2 = frame * 16 + arrow * 32;
    p->v2 = 0x60;
    p->u3 = frame * 16 + 16 + arrow * 32;
    p->v3 = 0x60;
    addPrim(ot, p);
}

/* A copy of the colors of the windows where every color is white, for the light parts. */
void windowWhiteClutMake(void) {
    u16 *buf = (u16 *)memAlloc(0x200, 0, 2);
    s32 i;

    vramStore(0x100, 0xFD, 0x100, 1, buf);
    for (i = 0; i < 0x100; i++) {
        if (buf[i] != 0) {
            buf[i] = 0xFFFF;
        }
    }
    vramLoad(0x100, 0xFE, 0x100, 1, buf);
    memFree(buf);
}

/* Other colors for the hand and the arrow. */
void handSetClut(s32 x, s32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gHandPolys[i].clut = GetClut(x, y);
    }
}

/* No windows are open. */
void windowsInit(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        gWindowIsOpen[i] = 0;
        gAllCapitals[i] = 0;
        gWordCase[i] = 0;
        gNameEndings[i] = 0;
    }
    windowWhiteClutMake();
    for (i = 0; i < 4; i++) {
        SetPolyFT4(&gHandPolys[i]);
        gHandPolys[i].r0 = 0x80;
        gHandPolys[i].g0 = 0x80;
        gHandPolys[i].b0 = 0x80;
        gHandPolys[i].clut = GetClut(0x100, 0xFD);
        gHandPolys[i].tpage = GetTPage(1, 0, 0x380, 0x50);
    }
    gHandFrame = 0;
}

/* 1: a window is under its speaker, 0: windows are open, but not there, -1: none is open. */
s32 windowNewestPlace(void) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0) {
            r = 1;
            if (gWindows[i]->state.bit.under == 1) {
                return r;
            }
        }
    }
    if (r == 1) {
        return 0;
    }
    return -1;
}

/* Is there a window that waits for the player? */
s32 windowWaitsForPlayer(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->state.bit.waits == 1) {
            return 1;
        }
    }
    return 0;
}

/* Is any window open? */
s32 windowIsOpen(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/* Close a window. */
void fieldWindowClose(s32 i) {
    memFree(gWindows[i]->lineEnds);
    memFree(gWindows[i]->letters);
    memFree(gWindows[i]->zeros);
    memFree(gWindows[i]);
    gWindowIsOpen[i] = 0;
    gAllCapitals[i] = 0;
    gWordCase[i] = 0;
    gNameEndings[i] = 0;
}

/* Close all windows. */
void windowsCloseAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (gWindowIsOpen[i] != 0) {
            fieldWindowClose(i);
        }
    }
}

/* If the window is full, its lines go up. */
void windowLinesUp(FieldWindow *window) {
    if (window->row >= window->rows) {
        window->scroll = 6;
        window->state.w |= 0x8000;
    }
}

/* The window that an object has opened, -1: none. */
s32 windowOfObject(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->object == object) {
            return i;
        }
    }
    return -1;
}

/* 0: an object has a window, -1: not. */
s32 objectHasWindow(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->object == object) {
            return 0;
        }
    }
    return -1;
}

/* The same as windowOfObject. */
s32 windowOfObject2(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] != 0 && gWindows[i]->object == object) {
            return i;
        }
    }
    return -1;
}

/* Play a sound of the menus. */
void menuSoundPlay(s32 sound) {
    soundPlay(sound, 1, 0x80, 0x7F);
}

/* A window that is free, -1: none. */
s32 windowFindFree(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gWindowIsOpen[i] == 0) {
            return i;
        }
    }
    return -1;
}

/* A number as five digits, from out[1] on. */
void numberToDigits(s32 v, u8 *out) {
    s32 a, b, c, d;

    out[0] = 0;
    if (v < 0) {
        v = -v;
    }
    a = v / 10000;
    v -= a * 10000;
    b = v / 1000;
    v -= b * 1000;
    c = v / 100;
    v -= c * 100;
    d = v / 10;
    v -= d * 10;
    out[6] = 0;
    out[1] = a;
    out[2] = b;
    out[3] = c;
    out[4] = d;
    out[5] = v;
}

/* Text n of a group. In group 0 the numbers from 0x200 on are elements (group 4), from 0x400 on key items (group 5).
 * Group 1: the names of the characters as the player has given them. Groups from 7 on: a word as each character says it; n: the model of the character. */
u8 *fieldTextGet(s32 group, s32 n) {
    u8 *p, *q;
    s32 base;

    if (group == 0 && n >= 0x200) {
        if (n < 0x400) {
            group = 4;
            n -= 0x200;
        } else {
            n -= 0x400;
            group = 5;
        }
    }
    if (group == 1) {
        if (n < 0x2C) {
            return gSave.names[n].b;
        }
        n = 0x31;
    } else if (group >= 7) {
        if (group == 0x26) {
            n++;
        } else {
            n = gDialectOfModel[n] + 1;
        }
    }
    q = *(u8 *volatile *)&gFieldTextArchive; /* FAKE: volatile and the integer copy keep the two loads apart */
    base = (s32)*(u8 *volatile *)&gFieldTextArchive;
    p = (u8 *)base;
    q += group * 4 + 4;
    p += *(s32 *)q;
    return p + *(u16 *)(n * 2 + p);
}

/* The name of a key item. */
u8 *keyItemName(s32 keyItem) {
    return fieldTextGet(5, keyItem);
}

/* Make the 16 letters of a key item for the list. Three key items cannot be used here and are dark. */
void keyItemLettersMake(s32 keyItem) {
    RECT r;
    s32 i, j, width, k;
    u32 c;
    u16 *src;

    for (i = 0; i < 16; i++) {
        width = 0;
        if ((gWindows[4]->plane & 3) == 0) {
            for (j = 0; j < 0x60; j++) {
                gWindows[4]->dots[j] = 0;
            }
        }
        if (*gWindows[4]->text < 0x20) {
            src = (u16 *)gFieldFont;
        } else {
            src = (u16 *)gWindows[4]->text;
            c = *(u8 *)src;
            width = gLetterWidths[(u8)(c - 0x20)];
            if (c < 0xF8) {
                gWindows[4]->text = (u8 *)src + 1;
                src = (u16 *)gFieldFont + (c - 0x20) * 11;
            } else {
                k = ((u8 *)src)[1] - 0x20;
                gWindows[4]->text = (u8 *)src + 2;
                src = (u16 *)gFieldFont + (((c - 0xF7) << 8) + k) * 11;
            }
        }
        glyphToPicture(gWindows[4]->dots, (Glyph *)src, gWindows[4]->plane & 3);
        r.x = gWindows[4]->texX;
        r.y = gWindows[4]->texY;
        r.w = 4;
        r.h = 0xC;
        LoadImage(&r, gWindows[4]->dots);
        if ((gWindows[4]->plane & 3) == 3) {
            DrawSync(0);
        }
        gWindows[4]->letters[gWindows[4]->nletters].u0 = gWindows[4]->texX * 4;
        gWindows[4]->letters[gWindows[4]->nletters].v0 = gWindows[4]->texY;
        gWindows[4]->letters[gWindows[4]->nletters].clut = GetClut(((gWindows[4]->plane & 3) << 4) | 0x380, 0xF8);
        gWindows[4]->letters[gWindows[4]->nletters].x0 = gWindows[4]->letterX;
        gWindows[4]->letters[gWindows[4]->nletters].y0 = gWindows[4]->letterY;
        gWindows[4]->letterX += width;
        gWindows[4]->plane++;
        if ((gWindows[4]->plane & 3) == 0) {
            gWindows[4]->texX += 3;
        }
        if (gWindows[4]->firstTexX + 0x3B < gWindows[4]->texX) {
            gWindows[4]->texX = gWindows[4]->firstTexX;
            gWindows[4]->texY += 0xC;
        }
        if ((keyItem == 0 || keyItem == 0x3E || keyItem == 0x3C) && gPartyChangeAllowed == 0) {
            gWindows[4]->letters[gWindows[4]->nletters].r0 = 0x40;
            gWindows[4]->letters[gWindows[4]->nletters].g0 = 0x40;
            gWindows[4]->letters[gWindows[4]->nletters].b0 = 0x40;
        } else {
            gWindows[4]->letters[gWindows[4]->nletters].r0 = gWindows[4]->r;
            gWindows[4]->letters[gWindows[4]->nletters].g0 = gWindows[4]->g;
            gWindows[4]->letters[gWindows[4]->nletters].b0 = gWindows[4]->b;
        }
        gWindows[4]->nletters++;
    }
}

/* Number of its name; 0: empty. */
s32 keyItemNameNumber(s32 keyItem) {
    if (keyItem == 0xFF) {
        return 0;
    }
    return keyItem + 1;
}

/* Is a key item there? Number of its name, 0: no. */
s32 keyItemOwned(s32 keyItem) {
    if (!(gSave.keyItems[keyItem >> 5] & (1 << (keyItem & 0x1F)))) {
        return 0;
    }
    return keyItem + 1;
}

/* Give or take a key item (counted from 1). */
void keyItemSet(s32 keyItem, s32 on) {
    if (on == 0) {
        keyItem--;
        gSave.keyItems[keyItem >> 5] &= ~(1 << (keyItem & 0x1F));
    } else {
        keyItem--;
        gSave.keyItems[keyItem >> 5] |= 1 << (keyItem & 0x1F);
    }
}

/* Is n in a list of 64? */
s32 listHas(s32 n, u8 *list) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (list[i] == n) {
            return 1;
        }
    }
    return 0;
}

/* Make the list of the key items that are there, in their order, and all their letters. */
void keyItemListMake(void) {
    u8 there[0x40];
    s32 i, j;

    for (i = 0; i < 64; i++) {
        there[i] = 0xFF;
        gKeyItemList[i] = 0xFF;
    }
    i = j = 0;
    for (; j < 64; j++) {
        if (gSave.keyItems[j >> 5] & (1 << (j & 0x1F))) {
            there[i++] = j;
        }
    }
    j = 0;
    for (i = 0; i < 64; i++) {
        if (listHas(gKeyItemOrder[i], there) == 1) {
            gKeyItemList[j++] = gKeyItemOrder[i];
        }
    }
    for (j = 0; j < 32; j++) {
        gWindows[4]->letterX += 0x14;
        gWindows[4]->text = keyItemName(keyItemNameNumber(gKeyItemList[j * 2]));
        keyItemLettersMake(gKeyItemList[j * 2]);
        gWindows[4]->letterX = 0xB2;
        gWindows[4]->text = keyItemName(keyItemNameNumber(gKeyItemList[j * 2 + 1]));
        keyItemLettersMake(gKeyItemList[j * 2 + 1]);
        gWindows[4]->letterX = gWindows[4]->x;
        gWindows[4]->letterY += 0xD;
    }
    DrawSync(0);
}

/* The list of the key items that opens in the area: the player shows or uses one (variable 0x2A: its number + 0x401). */
void keyItemListRun(u32 *ot, s32 buffer) {
    s32 unused[4]; /* FAKE: unused stack slot */
    MATRIX m;
    SVECTOR rot;
    s32 unused2[2]; /* FAKE: unused stack slot */
    s32 pz, flag, i, n;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 *p, *item, *sp2;

    if (variableGet(0x46) == 1 && variableGet(0x3C) == 1) {
        gPartyChangeAllowed = 1;
    } else {
        gPartyChangeAllowed = 0;
    }
    gHandFrame++;
    if (gHandFrame >= 32) {
        gHandFrame = 0;
    }
    if (gKeyItemWindowIsOpen == 0) {
        return;
    }
    if (gKeyItemListRuns == 0) {
        gRepeatDelay = 20;
        gRepeatMask = 3;
        gKeyItemScrolled = 0;
        gKeyItemTop = 0;
        gKeyItemRow = 0;
        gKeyItemColumn = 0;
        gKeyItemScrolls = 0;
        gKeyItemBackground = memAlloc(0x28000, 0, 2);
        vramStore(((buffer + 1) & 1) * 320, 0, 320, 224, gKeyItemBackground);
        vramLoad((buffer & 1) * 320, 0, 320, 224, gKeyItemBackground);
        gKeyItemListRuns = 1;
        keyItemListMake();
        gKeyItemSlide = 0x68;
        gKeyItemSlideSpeed = 0x13;
    }
    gFrames = 1;
    for (i = 0; i < gFrames; i++) {
        FieldWindow **w = gWindows;
        u8 *items = gKeyItemList;

        if (w[4]->size != 0x1000) {
            w[4]->size += 0x100;
            w[4]->offX.w += w[4]->stepX;
            w[4]->offY.w += w[4]->stepY;
        } else if (gJustPressed & 0xE0) {
            if (gJustPressed & 0x20) {
                item = &items[gKeyItemColumn + gKeyItemRow * 2 + gKeyItemTop * 2];
                if (*item != 0xFF) {
                    gKeyItemUsed = 1;
                    variableSet(0x2A, *item + 0x401);
                    if ((variableGet(0x2A) != 0x401 && variableGet(0x2A) != 0x43F && variableGet(0x2A) != 0x43D) || gPartyChangeAllowed == 1) {
                        menuSoundPlay(8);
                        goto done;
                    }
                }
                menuSoundPlay(24);
            } else {
                menuSoundPlay(6);
            done:
                gKeyItemListRuns = 0;
                DrawSync(0);
                memFree(gKeyItemBackground);
                fieldWindowClose(4);
                fieldButtonsClear();
                gButtonsOffFrames = 8;
                gFrames = -1;
                gRepeatDelay = 20;
                gRepeatMask = 0;
                return;
            }
        }
    }
    SetGeomScreen(0x80);
    if (gKeyItemSlide > 0) {
        gKeyItemSlide -= gKeyItemSlideSpeed;
        if (gKeyItemSlideSpeed >= 2) {
            gKeyItemSlideSpeed -= 2;
        }
    } else {
        handDraw(gWindows[4]->x + gKeyItemColumn * 120, gWindows[4]->y + gKeyItemRow * 13 - 2, ot, buffer, gHandFrame >> 3, 0);
    }
    gRepeatMask = 3;
    for (i = 0; i < 2; i++) {
        switch (gKeyItemScrolls) {
        case 0:
            if ((gPressed & 0x8000) && i == 0) {
                if (gKeyItemColumn != 0) {
                    menuSoundPlay(1);
                    gKeyItemColumn--;
                } else if (gKeyItemTop != 0) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 1;
                    goto up;
                } else if (gKeyItemRow != 0) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 1;
                    gKeyItemRow--;
                }
            }
            if ((gPressed & 0x2000) && i == 0) {
                if (gKeyItemColumn != 1) {
                    menuSoundPlay(1);
                    gKeyItemColumn++;
                } else if (gKeyItemTop != 26) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 0;
                    goto down;
                } else if (gKeyItemRow != 5) {
                    menuSoundPlay(1);
                    gKeyItemColumn = 0;
                    gKeyItemRow++;
                }
            }
            if (gPressed & 0x4000) {
            down:
                if (gKeyItemRow == 5) {
                    if (gKeyItemTop < 26) {
                        menuSoundPlay(1);
                        gKeyItemScrolls = 1;
                        goto scroll;
                    }
                } else {
                    gPressed = 0;
                    menuSoundPlay(1);
                    if (i == 0) {
                        gKeyItemRow++;
                    }
                }
            }
            if (gPressed & 0x1000) {
            up:
                if (gKeyItemRow == 0) {
                    if (gKeyItemTop != 0) {
                        menuSoundPlay(1);
                        gKeyItemTop--;
                        gKeyItemScrolled = 12;
                        gKeyItemScrolls = 2;
                        goto back;
                    }
                } else {
                    gPressed = 0;
                    menuSoundPlay(1);
                    if (i == 0) {
                        gKeyItemRow--;
                    }
                }
            }
            break;
        case 1:
        scroll:
            gKeyItemScrolled++;
            if (gKeyItemScrolled >= 13) {
                gKeyItemScrolled = 0;
                gKeyItemScrolls = 0;
                gKeyItemTop++;
            } else {
                gRepeatMask = 0;
            }
            break;
        case 2:
        back:
            if (gKeyItemScrolled <= 0) {
                gKeyItemScrolled = 0;
                gKeyItemScrolls = 0;
            } else {
                gRepeatMask = 0;
            }
            gKeyItemScrolled--;
            break;
        }
    }
    p = gPacket;
    gPacket = p + 0xC;
    SetDrawArea((DR_AREA *)p, &gWindows[4]->screen[buffer]);
    addPrim(ot, p);
    p = gPacket;
    sp2 = p + 0x1180;
    gPacket = p + 0x2300;
    *(SpritePage *)p = *(SpritePage *)(gWindows[4]->letters + gKeyItemTop * 32);
    *(SpritePage *)sp2 = *(SpritePage *)(gWindows[4]->letters + gKeyItemTop * 32);
    n = 192;
    if (gKeyItemSlide == 0) {
        n = 224;
    }
    for (i = 0; i < n; i++, p += 20) {
        ((SPRT *)p)->y0 -= gKeyItemTop * 13 + gKeyItemScrolled - gKeyItemSlide;
        addPrim(ot, p);
    }
    p = gPacket;
    gPacket = p + 0xC;
    *(DR_MODE *)p = gWindows[4]->mode[0];
    addPrim(ot, p);
    for (i = 0; i < n; i++, sp2 += 20) {
        ((SPRT *)sp2)->x0++;
        ((SPRT *)sp2)->y0++;
        ((SPRT *)sp2)->y0 -= gKeyItemTop * 13 + gKeyItemScrolled - gKeyItemSlide;
        ((SPRT *)sp2)->r0 = 0;
        ((SPRT *)sp2)->g0 = 0;
        ((SPRT *)sp2)->b0 = 0;
        addPrim(ot, sp2);
    }
    p = gPacket;
    gPacket = p + 0xC;
    *(DR_MODE *)p = gWindows[4]->mode[1];
    addPrim(ot, p);
    p = gPacket;
    gPacket = p + 0xC;
    if (gKeyItemSlide == 0) {
        SetDrawArea((DR_AREA *)p, &gWindows[4]->area[buffer]);
        addPrim(ot, p);
    }
    svectorClear(&rot);
    RotMatrix_gte(&rot, &m);
    m.t[0] = gWindows[4]->x + (dx = gWindows[4]->width / 2 - 160) + gWindows[4]->offX.h.hi;
    m.t[1] = gWindows[4]->y + (dy = (gWindows[4]->rows * 13) / 2 - 120) + gWindows[4]->offY.h.hi;
    m.t[2] = 128;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 10; i++) {
        (gWindows[4]->frame + i)->poly.r0 = 0x80;
        (gWindows[4]->frame + i)->poly.g0 = 0x80;
        (gWindows[4]->frame + i)->poly.b0 = 0x80;
    }
    for (i = 0; i < 8; i++) {
        RotTransPers4(&gWindows[4]->frame[i].corners[0], &gWindows[4]->frame[i].corners[1], &gWindows[4]->frame[i].corners[2], &gWindows[4]->frame[i].corners[3], (s32 *)&gWindows[4]->frame[i].poly.x0, (s32 *)&gWindows[4]->frame[i].poly.x1, (s32 *)&gWindows[4]->frame[i].poly.x2, (s32 *)&gWindows[4]->frame[i].poly.x3, &pz, &flag);
        gWindows[4]->frame[i].poly.y0 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y1 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y2 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y3 += gKeyItemSlide;
        p = gPacket;
        gPacket = p + 0x28;
        *(POLY_FT4 *)p = (gWindows[4]->frame + i)->poly;
        addPrim(ot, p);
        p = gPacket;
        gPacket = p + 0x28;
        *(POLY_FT4 *)p = (gWindows[4]->frame + i)->poly;
        ((POLY_FT4 *)p)->tpage = GetTPage(1, 2, 0x380, 0);
        ((POLY_FT4 *)p)->clut = GetClut(0x100, 0xFE);
        addPrim(ot, p);
        p = gPacket;
        gPacket = p + 0xC;
        *(DR_TWIN *)p = (gWindows[4]->frame + i)->window;
        addPrim(ot, p);
    }
    for (i = 8; i < 10; i++) {
        RotTransPers4(&gWindows[4]->frame[i].corners[0], &gWindows[4]->frame[i].corners[1], &gWindows[4]->frame[i].corners[2], &gWindows[4]->frame[i].corners[3], (s32 *)&gWindows[4]->frame[i].poly.x0, (s32 *)&gWindows[4]->frame[i].poly.x1, (s32 *)&gWindows[4]->frame[i].poly.x2, (s32 *)&gWindows[4]->frame[i].poly.x3, &pz, &flag);
        gWindows[4]->frame[i].poly.y0 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y1 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y2 += gKeyItemSlide;
        gWindows[4]->frame[i].poly.y3 += gKeyItemSlide;
        p = gPacket;
        gPacket = p + 0x28;
        *(POLY_FT4 *)p = (gWindows[4]->frame + i)->poly;
        colorDarken(gWindowFrame, &((POLY_FT4 *)p)->r0, &((POLY_FT4 *)p)->g0, &((POLY_FT4 *)p)->b0);
        addPrim(ot, p);
        p = gPacket;
        gPacket = p + 0x28;
        *(POLY_FT4 *)p = (gWindows[4]->frame + i)->poly;
        ((POLY_FT4 *)p)->tpage = GetTPage(1, 2, 0x380, 0);
        ((POLY_FT4 *)p)->clut = GetClut(0x100, 0xFE);
        colorDarken(gWindowFrame, &((POLY_FT4 *)p)->r0, &((POLY_FT4 *)p)->g0, &((POLY_FT4 *)p)->b0);
        addPrim(ot, p);
        p = gPacket;
        gPacket = p + 0xC;
        *(DR_TWIN *)p = (gWindows[4]->frame + i)->window;
        addPrim(ot, p);
    }
    DrawSync(0);
    VSync(0);
    vramLoad((buffer & 1) * 320, 0, 320, 224, gKeyItemBackground);
    SetGeomScreen(gCameraLens);
}

/* Set the part of the texture for a polygon; if it is seen from behind it needs a pixel less. (`u + h` should be `v + h`: a mistake of the original.) */
void polySetUv(POLY_FT4 *p, s32 u, s32 v, s32 w, s32 h) {
    s32 dx = p->x3 - p->x0;
    s32 dy = p->y3 - p->y0;

    if (dx < 0) {
        u--;
        if (u < 0) {
            u = 0;
            w--;
        }
    }
    if (dy < 0) {
        v--;
        if (v < 0) {
            v = 0;
            h--;
        }
    }
    if (u + w >= 0x100) {
        w--;
    }
    if (u + h >= 0x100) {
        h--;
    }
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + w;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + h;
    p->u3 = u + w;
    p->v3 = v + h;
}

/* Run and draw the windows of the speech, the newest first. In the text a byte below 0x20 is a command, the rest are letters: 0x32 to 0x4B: A to Z, 0x4C to 0x65: a to z.
 * Each letter goes into the VRAM as it appears; the player presses a button to go on, chooses a line or enters a number (variable 0x18).
 * A name may get a y or an i at its end ("Sergey"), if it does not have one yet. */
void windowsRun(u32 *ot, s32 buffer) {
    WindowWork *s = (WindowWork *)0x1F800100;
    s32 i, j, num, n, k, id, end, letter;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 n8;

    s->redFrom = s->redTo = 0;
    gField.bits.bit.windowAsks = 0;
    SetGeomScreen(0x80);
    for (i = 0; i < gFrames; i++) {
        gHandFrame++;
        if (gHandFrame >= 32) {
            gHandFrame = 0;
        }
    }
    num = gFrames;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            s->waits = 0;
            if (gWindowIsOpen[i] == 0 || gWindows[i]->order != j) {
                continue;
            }
            if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0) {
                gField.bits.bit.windowAsks = 1;
            }
            if (gWindows[i]->state.bit.number == 1 && gWindows[i]->order == 0) {
                gField.bits.bit.windowAsks = 1;
            }
            if (gWindows[i]->size == 0x1000) {
                if (gWindows[i]->state.bit.number == 1 && gWindows[i]->order == 0) {
                    if (gPressed & 0x1000) {
                        if (gWindows[i]->digits[gWindows[i]->digit] < 9) {
                            gWindows[i]->digits[gWindows[i]->digit]++;
                        } else {
                            gWindows[i]->digits[gWindows[i]->digit] = 0;
                        }
                    }
                    if (gPressed & 0x4000) {
                        if (gWindows[i]->digits[gWindows[i]->digit] == 0) {
                            gWindows[i]->digits[gWindows[i]->digit] = 9;
                        } else {
                            gWindows[i]->digits[gWindows[i]->digit]--;
                        }
                    }
                    if (gPressed & 0x8000) {
                        if (gWindows[i]->digit == 0) {
                            gWindows[i]->digit = gWindows[i]->ndigits - 1;
                        } else {
                            gWindows[i]->digit--;
                        }
                    }
                    if (gPressed & 0x2000) {
                        if (gWindows[i]->digit < gWindows[i]->ndigits - 1) {
                            gWindows[i]->digit++;
                        } else {
                            gWindows[i]->digit = 0;
                        }
                    }
                    gWindows[i]->redLetter = gWindows[i]->firstDigit + gWindows[i]->digit;
                    s->number = 0;
                    for (k = 0; k < gWindows[i]->ndigits; k++) {
                        s->number += gWindows[i]->digits[k] * gPowersOfTen[k + (8 - gWindows[i]->ndigits)];
                    }
                    variableSet(0x18, s->number);
                }
                if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0 && !gWindows[i]->state.bit.busy) {
                    if (gPressed & 0x1000) {
                        gWindows[i]->state.bit.choice--;
                        if (gWindows[i]->state.bit.choice < gWindows[i]->firstChoice) {
                            gWindows[i]->state.bit.choice = gWindows[i]->lastChoice;
                        }
                    }
                    if (gPressed & 0x4000) {
                        gWindows[i]->state.bit.choice++;
                        if (gWindows[i]->state.bit.choice > gWindows[i]->lastChoice) {
                            gWindows[i]->state.bit.choice = gWindows[i]->firstChoice;
                        }
                    }
                }
                if (gWindows[i]->state.bit.fadesIn) {
                    if (gWindows[i]->light < 0x80) {
                        gWindows[i]->light += gFrames * 2;
                    }
                }
                for (n = 0; n < gFrames; n++) {
                    if (gWindows[i]->state.bit.scrolls) {
                        if (gWindows[i]->scroll != 0) {
                            for (k = 0; k < gWindows[i]->nletters; k++) {
                                gWindows[i]->letters[k].y0 -= 2;
                            }
                            gWindows[i]->scroll--;
                            break;
                        }
                        gWindows[i]->nletters -= gWindows[i]->lineEnds[0];
                        memcpy(gWindows[i]->letters, (SPRT *)(gWindows[i]->lineEnds[0] * sizeof(SPRT) + (s32)gWindows[i]->letters), gWindows[i]->nletters * sizeof(SPRT));
                        memcpy(gWindows[i]->zeros, (u16 *)(gWindows[i]->lineEnds[0] * sizeof(u16) + (s32)gWindows[i]->zeros), gWindows[i]->nletters * sizeof(u16));
                        s->scrolled = gWindows[i]->lineEnds[0];
                        for (k = 0; k < gWindows[i]->rows - 1; k++) {
                            gWindows[i]->lineEnds[k] = gWindows[i]->lineEnds[k + 1] - s->scrolled;
                        }
                        gWindows[i]->row--;
                        gWindows[i]->letterY -= 13;
                        gWindows[i]->state.bit.scrolls = 0;
                        break;
                    }
                    if (gWindows[i]->pause > 0) {
                        if (gWindows[i]->pause != 0xFF) {
                            gWindows[i]->pause -= gFrames;
                        }
                        if (!gWindows[i]->state.bit.busy) {
                            goto wait;
                        }
                        break;
                    }
                    if (gWindows[i]->text >= gWindows[i]->textEnd) {
                        if (gWindows[i]->state.bit.fades) {
                            gWindows[i]->state.bit.fadesIn = 0;
                            gWindows[i]->light += gFrames * 2;
                            if (gWindows[i]->light < 0x100) {
                                break;
                            }
                        }
                        fieldWindowClose(i);
                        goto next;
                    }
                    if (*gWindows[i]->text < 0x20) {
                        switch (*gWindows[i]->text) {
                        case 0x00: /* end of the text: back to the text around it, or wait for a button */
                            n--;
                        wait:
                            if (gWindows[i]->state.bit.nest != 0) {
                                if (gWindows[i]->state.bit.nest == 1) {
                                    gWindows[i]->text = gWindows[i]->next;
                                    gWindows[i]->textEnd = gWindows[i]->nextEnd;
                                    gWindows[i]->state.bit.nest = 0;
                                    gWordCase[i] = 0;
                                    gNameEndings[i] = 0;
                                } else {
                                    gWindows[i]->text = gWindows[i]->next2;
                                    gWindows[i]->textEnd = gWindows[i]->nextEnd2;
                                    gWindows[i]->state.bit.nest = 1;
                                }
                                break;
                            }
                            if (gWindows[i]->order != 0) {
                                goto out;
                            }
                            if (gWindows[i]->state.bit.number) {
                                for (k = 0; k < gWindows[i]->ndigits; k++) {
                                    gWindows[i]->letters[gWindows[i]->firstDigit + k].u0 = gWindows[i]->digitTex[gWindows[i]->digits[k]].u;
                                    gWindows[i]->letters[gWindows[i]->firstDigit + k].v0 = gWindows[i]->digitTex[gWindows[i]->digits[k]].v;
                                    gWindows[i]->letters[gWindows[i]->firstDigit + k].clut = gWindows[i]->digitTex[gWindows[i]->digits[k]].clut;
                                }
                            }
                            gWindows[i]->state.bit.busy = 0;
                            s->waits = 1;
                            if (!(gJustPressed & 0x20)) {
                                goto out;
                            }
                            if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0 && !gWindows[i]->state.bit.busy) {
                                gMapObjects[gWindows[i]->object].answer = gWindows[i]->state.bit.choice;
                            }
                            gWindows[i]->pause = 0;
                            s->waits = 0;
                            gWindows[i]->textEnd = gWindows[i]->text;
                            goto out;
                        case 0x01: /* new line */
                            gWindows[i]->text++;
                            gWindows[i]->letterX = gWindows[i]->x;
                            gWindows[i]->letterY += 13;
                            gWindows[i]->lineEnds[gWindows[i]->row] = gWindows[i]->nletters;
                            gWindows[i]->row++;
                            windowLinesUp(gWindows[i]);
                            break;
                        case 0x02: /* wait for a button, then empty the window */
                            if (gWindows[i]->order != 0) {
                                goto out;
                            }
                            s->waits = 1;
                            if (!(gJustPressed & 0x20)) {
                                goto out;
                            }
                            gWindows[i]->text++;
                            gWindows[i]->text++;
                            gWindows[i]->letterX = gWindows[i]->x;
                            gWindows[i]->letterY = gWindows[i]->y;
                            gWindows[i]->lineEnds[0] = 0;
                            gWindows[i]->nletters = 0;
                            gWindows[i]->row = 0;
                            s->waits = 0;
                            goto out;
                        case 0x03: /* wait for a button */
                            if (gWindows[i]->order != 0) {
                                goto out;
                            }
                            s->waits = 1;
                            if (!(gJustPressed & 0x20)) {
                                goto out;
                            }
                            gWindows[i]->text++;
                            s->waits = 0;
                            goto out;
                        case 0x16: /* wait until variable 0x22 has a value */
                            gWindows[i]->text++;
                            s->value = variableGet(0x22);
                            if (*gWindows[i]->text == s->value) {
                                gWindows[i]->text++;
                            } else {
                                gWindows[i]->text--;
                            }
                            goto out;
                        case 0x17: /* set variable 0x22 */
                            gWindows[i]->text++;
                            variableSet(0x22, *gWindows[i]->text);
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x04: /* pause */
                            gWindows[i]->text++;
                            gWindows[i]->pause = *gWindows[i]->text;
                            gWindows[i]->text++;
                            n = 0xFF;
                            break;
                        case 0x05: /* speed */
                            gWindows[i]->text++;
                            gWindows[i]->speed = *gWindows[i]->text;
                            n--;
                            if (gWindows[i]->speed == -1) {
                                gWindows[i]->speed = 0xFF;
                            }
                            if (gWindows[i]->speed == 0xFF) {
                                gFrames = 0xFF;
                            }
                            gWindows[i]->text++;
                            break;
                        case 0x06: /* pause, then close */
                            gWindows[i]->text++;
                            gWindows[i]->pause = *gWindows[i]->text;
                            gWindows[i]->text = gWindows[i]->textEnd + 1;
                            gWindows[i]->text++;
                            n = 0xFF;
                            if (!gWindows[i]->state.bit.noChoice) {
                                gWindows[i]->state.bit.busy = 0;
                            } else {
                                gWindows[i]->state.bit.waits = 0;
                            }
                            break;
                        case 0x1B: /* name of a button */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            s->text = fieldTextGet(3, buttonForAction(0, *gWindows[i]->text));
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x19: /* name of the thing in a variable */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            s->text = fieldTextGet(0, variableGet(*gWindows[i]->text * 2 + 0x1A));
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x07: /* name of a thing */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            s->text = fieldTextGet(0, gWindows[i]->text[0] | (gWindows[i]->text[1] << 8));
                            gWindows[i]->text++;
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x08: /* name of a character; 0x80 + n: the first n letters of Serge's, 0x83: 3 of Razzly's */
                            gWindows[i]->text++;
                            id = *gWindows[i]->text;
                            n8 = id;
                            n--;
                            if (id & 0x80) {
                                if (n8 == 0x83) {
                                    s->text = fieldTextGet(1, 0xD);
                                    *(CharName *)gNameEdited = *(CharName *)s->text;
                                    gNameEdited[textBytes(s->text, 3)] = 0;
                                    s->text = gNameEdited;
                                } else {
                                    if (gSave.chars[0].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                        s->text = fieldTextGet(1, 0x31);
                                    } else {
                                        s->text = fieldTextGet(1, 0);
                                    }
                                    *(CharName *)gNameEdited = *(CharName *)s->text;
                                    gNameEdited[textBytes(s->text, *gWindows[i]->text - 0x80)] = 0;
                                    s->text = gNameEdited;
                                }
                            } else if (id < 0x2C) {
                                if (gSave.chars[id].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                    s->text = fieldTextGet(1, 0x31);
                                } else {
                                    s->text = fieldTextGet(1, id);
                                }
                            } else {
                                s->text = fieldTextGet(1, 0);
                            }
                            if (gNameEndings[i] != 0) {
                                *(CharName *)gNameEdited = *(CharName *)s->text;
                                end = textBytes(s->text, 6);
                                letter = gNameEdited[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x4A;
                                        } else {
                                            gNameEdited[end] = 0x3A;
                                        }
                                    } else {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x64;
                                        } else {
                                            gNameEdited[end] = 0x54;
                                        }
                                    }
                                    gNameEdited[end + 1] = 0;
                                    s->text = gNameEdited;
                                }
                            }
                            gWindows[i]->text++;
                            if (gWindows[i]->state.bit.nest == 0) {
                                gWindows[i]->next = gWindows[i]->text;
                                gWindows[i]->nextEnd = gWindows[i]->textEnd;
                                gWindows[i]->state.bit.nest = 1;
                                gWindows[i]->text = s->text;
                                gWindows[i]->textEnd = s->text + 0x100;
                            } else {
                                gWindows[i]->next2 = gWindows[i]->text;
                                gWindows[i]->nextEnd2 = gWindows[i]->textEnd;
                                gWindows[i]->state.bit.nest = 2;
                                gWindows[i]->text = s->text;
                                gWindows[i]->textEnd = s->text + 0x100;
                            }
                            break;
                        case 0x15: /* name of the character in a variable */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            n--;
                            id = variableGet(*gWindows[i]->text * 2 + 0x1A);
                            if (id < 0x2C) {
                                if (gSave.chars[id].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                    s->text = fieldTextGet(1, 0x31);
                                } else {
                                    s->text = fieldTextGet(1, id);
                                }
                            } else {
                                s->text = fieldTextGet(1, 0);
                            }
                            if (gNameEndings[i] != 0) {
                                *(CharName *)gNameEdited = *(CharName *)s->text;
                                end = textBytes(s->text, 6);
                                letter = gNameEdited[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x4A;
                                        } else {
                                            gNameEdited[end] = 0x3A;
                                        }
                                    } else {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x64;
                                        } else {
                                            gNameEdited[end] = 0x54;
                                        }
                                    }
                                    gNameEdited[end + 1] = 0;
                                    s->text = gNameEdited;
                                }
                            }
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x18: /* name of a party member */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            n--;
                            id = gParty[*gWindows[i]->text];
                            if (id == 0xFF) {
                                id = 0;
                            }
                            if (gSave.chars[id].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                                s->text = fieldTextGet(1, 0x31);
                            } else {
                                s->text = fieldTextGet(1, id);
                            }
                            if (gNameEndings[i] != 0) {
                                *(CharName *)gNameEdited = *(CharName *)s->text;
                                end = textBytes(s->text, 6);
                                letter = gNameEdited[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x4A;
                                        } else {
                                            gNameEdited[end] = 0x3A;
                                        }
                                    } else {
                                        if (gNameEndings[i] == 1) {
                                            gNameEdited[end] = 0x64;
                                        } else {
                                            gNameEdited[end] = 0x54;
                                        }
                                    }
                                    gNameEdited[end + 1] = 0;
                                    s->text = gNameEdited;
                                }
                            }
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x1C: /* capitals */
                            gWindows[i]->text++;
                            gWordCase[i] = *gWindows[i]->text + 1;
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x1E: /* the next names end in y or i */
                            gWindows[i]->text++;
                            gNameEndings[i] = *gWindows[i]->text + 1;
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x0A: /* number in a variable */
                        case 0x0B: /* number, the second kind of digits */
                            n--;
                            if (*gWindows[i]->text == 0xA) {
                                s->kind = 0;
                            } else {
                                s->kind = 4;
                            }
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            s->text = textOfVariable(*gWindows[i]->text, s->kind);
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x12: /* a word as the speaker says it */
                            gWindows[i]->text++;
                            gWindows[i]->state.bit.nest = 1;
                            s->text = fieldTextGet(*gWindows[i]->text + 6, gMapObjects[gWindows[i]->speaker].speaker);
                            gWindows[i]->text++;
                            gWindows[i]->next = gWindows[i]->text;
                            gWindows[i]->nextEnd = gWindows[i]->textEnd;
                            n--;
                            gWindows[i]->text = s->text;
                            gWindows[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x0E: /* color */
                            gWindows[i]->text++;
                            gWindows[i]->r = gTextColors[*gWindows[i]->text][0];
                            gWindows[i]->g = gTextColors[*gWindows[i]->text][1];
                            gWindows[i]->b = gTextColors[*gWindows[i]->text][2];
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x1F: /* nothing */
                            gWindows[i]->text++;
                            n--;
                            break;
                        case 0x10: /* the player enters a number */
                            gWindows[i]->text++;
                            gWindows[i]->ndigits = *gWindows[i]->text;
                            gWindows[i]->text++;
                            gWindows[i]->loading = 10;
                            gWindows[i]->digit = gWindows[i]->ndigits - 1;
                            gWindows[i]->firstDigit = gWindows[i]->nletters;
                            n--;
                            gWindows[i]->state.bit.number = 1;
                            for (k = 0; k < 8; k++) {
                                gWindows[i]->digits[k] = 0;
                            }
                            numberToDigits(variableGet(0x18), s->digits);
                            for (k = 0; k < gWindows[i]->ndigits; k++) {
                                gWindows[i]->digits[k] = s->digits[k + (6 - gWindows[i]->ndigits)];
                                gWindows[i]->text[k + 10] = gWindows[i]->digits[k] + 0x28;
                            }
                            gWindows[i]->redLetter = gWindows[i]->nletters;
                            break;
                        }
                    } else {
                        gWindows[i]->progress += gWindows[i]->speed;
                        if (gWindows[i]->progress >= 0x80) {
                            gWindows[i]->progress -= 0x80;
                            if ((gWindows[i]->plane & 3) == 0) {
                                for (k = 0; k < 0x60; k++) {
                                    gWindows[i]->dots[k] = 0;
                                }
                            }
                            if (gAllCapitals[i] == 1) {
                                s->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                s->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                gWindows[i]->text++;
                            } else {
                                switch (gWordCase[i]) {
                                case 0:
                                plain:
                                    s->width = gLetterWidths[(u8)(*gWindows[i]->text - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)gFieldFont + (*gWindows[i]->text - 0x20) * 11);
                                    gWindows[i]->text++;
                                    break;
                                case 1:
                                    s->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                    gWordCase[i] = 0;
                                    gWindows[i]->text++;
                                    break;
                                case 2:
                                    s->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                    gWindows[i]->text++;
                                    break;
                                case 3:
                                    if (gMapObjects[gWindows[i]->speaker].speaker != 0x23) {
                                        goto plain;
                                    }
                                    s->width = gLetterWidths[(u8)(letterToCapital(*gWindows[i]->text) - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)gFieldFont + (letterToCapital(*gWindows[i]->text) - 0x20) * 11);
                                    gWordCase[i] = 0;
                                    gWindows[i]->text++;
                                    break;
                                }
                            }
                            glyphToPicture(gWindows[i]->dots, s->glyph, gWindows[i]->plane & 3);
                            s->rect.x = gWindows[i]->texX;
                            s->rect.y = gWindows[i]->texY;
                            s->rect.w = 4;
                            s->rect.h = 0xC;
                            LoadImage(&s->rect, gWindows[i]->dots);
                            if ((gWindows[i]->plane & 3) == 3) {
                                DrawSync(0);
                            }
                            if (gWindows[i]->loading != 0) {
                                gWindows[i]->digitTex[10 - gWindows[i]->loading].u = gWindows[i]->texX * 4;
                                gWindows[i]->digitTex[10 - gWindows[i]->loading].v = gWindows[i]->texY;
                                gWindows[i]->digitTex[10 - gWindows[i]->loading].clut = GetClut(((gWindows[i]->plane & 3) << 4) | 0x380, 0xF8);
                                n--;
                                gWindows[i]->loading--;
                            } else {
                                gWindows[i]->letters[gWindows[i]->nletters].u0 = gWindows[i]->texX * 4;
                                gWindows[i]->letters[gWindows[i]->nletters].v0 = gWindows[i]->texY;
                                gWindows[i]->letters[gWindows[i]->nletters].clut = GetClut(((gWindows[i]->plane & 3) << 4) | 0x380, 0xF8);
                                gWindows[i]->zeros[gWindows[i]->nletters] = 0;
                                if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                                    gWindows[i]->letters[gWindows[i]->nletters].x0 = gWindows[i]->letterX + 0x40;
                                } else {
                                    gWindows[i]->letters[gWindows[i]->nletters].x0 = gWindows[i]->letterX;
                                }
                                gWindows[i]->letters[gWindows[i]->nletters].y0 = gWindows[i]->letterY;
                                gWindows[i]->letterX += s->width;
                                if (gWindows[i]->x + gWindows[i]->width < gWindows[i]->letterX) {
                                    if (*gWindows[i]->text == 1) {
                                        gWindows[i]->text++;
                                    }
                                    gWindows[i]->letterX = gWindows[i]->x;
                                    gWindows[i]->letterY += 13;
                                    gWindows[i]->lineEnds[gWindows[i]->row] = gWindows[i]->nletters + 1;
                                    gWindows[i]->row++;
                                    windowLinesUp(gWindows[i]);
                                }
                                gWindows[i]->letters[gWindows[i]->nletters].r0 = gWindows[i]->r;
                                gWindows[i]->letters[gWindows[i]->nletters].g0 = gWindows[i]->g;
                                gWindows[i]->letters[gWindows[i]->nletters].b0 = gWindows[i]->b;
                                gWindows[i]->nletters++;
                            }
                            gWindows[i]->plane++;
                            if ((gWindows[i]->plane & 3) == 0) {
                                gWindows[i]->texX += 3;
                            }
                            if (gWindows[i]->firstTexX + 0x3B < gWindows[i]->texX) {
                                gWindows[i]->texX = gWindows[i]->firstTexX;
                                gWindows[i]->texY += 0xC;
                            }
                        }
                    }
                }
            out:
                if (!gWindows[i]->state.bit.noChoice && gWindows[i]->order == 0 && !gWindows[i]->state.bit.busy) {
                    if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                        handDraw(gWindows[i]->x + 0x51, gWindows[i]->y + gWindows[i]->state.bit.choice * 13 - 2, ot, buffer, gHandFrame >> 3, 0);
                    } else {
                        handDraw(gWindows[i]->x + 0x11, gWindows[i]->y + gWindows[i]->state.bit.choice * 13 - 2, ot, buffer, gHandFrame >> 3, 0);
                    }
                } else if (s->waits != 0 && !gWindows[i]->state.bit.noFrame) {
                    if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                        handDraw(gWindows[i]->letterX + 0x40, gWindows[i]->letterY + 4, ot, buffer, gHandFrame >> 3, 2);
                    } else {
                        handDraw(gWindows[i]->letterX, gWindows[i]->letterY + 4, ot, buffer, gHandFrame >> 3, 2);
                    }
                }
                gWindows[i]->lineEnds[gWindows[i]->row] = gWindows[i]->nletters;
                s->prim = gPacket;
                gPacket += 0xC;
                if (gPacketEnd < s->prim + (gWindows[i]->nletters * 40 + 0x754)) {
                    continue;
                }
                SetDrawArea((DR_AREA *)s->prim, &gWindows[i]->screen[buffer]);
                addPrim(ot, s->prim);
                s->prim = gPacket;
                gPacket += gWindows[i]->nletters * 40;
                s->shadow = s->prim + gWindows[i]->nletters * 20;
                memcpy(s->prim, gWindows[i]->letters, gWindows[i]->nletters * 20);
                memcpy(s->shadow, gWindows[i]->letters, gWindows[i]->nletters * 20);
                if (gWindows[i]->state.bit.asks) {
                    if (!(gWindows[i]->state.w & 0x3FE)) {
                        s->redFrom = 0;
                    } else {
                        s->redFrom = gWindows[i]->lineEnds[gWindows[i]->state.bit.choice - 1];
                    }
                    s->redTo = gWindows[i]->lineEnds[gWindows[i]->state.bit.choice];
                }
                if (!(gWindows[i]->light & 0x80)) {
                    s->light = gWindows[i]->light;
                } else {
                    s->light = 0x80 - (gWindows[i]->light & 0x7F);
                }
                for (k = 0; k < gWindows[i]->nletters; k++) {
                    if (gWindows[i]->state.bit.fades) {
                        ((SPRT *)s->prim)->r0 = s->light;
                        ((SPRT *)s->prim)->g0 = s->light;
                        ((SPRT *)s->prim)->b0 = s->light;
                    }
                    if (((gWindows[i]->state.bit.noChoice) ? (1) : (!gWindows[i]->state.bit.busy)) && gWindows[i]->state.bit.asks && k >= s->redFrom && k < s->redTo && (u32)(s->light - 0x7D) < 7) {
                        ((SPRT *)s->prim)->r0 = 0x80;
                        ((SPRT *)s->prim)->g0 = 0x50;
                        ((SPRT *)s->prim)->b0 = 0x28;
                    }
                    if (gWindows[i]->redLetter == k) {
                        ((SPRT *)s->prim)->r0 = 0x80;
                        ((SPRT *)s->prim)->g0 = 0x50;
                        ((SPRT *)s->prim)->b0 = 0x28;
                    }
                    addPrim(ot, s->prim);
                    s->prim += 20;
                }
                s->prim = gPacket;
                gPacket += 0xC;
                *(DR_MODE *)s->prim = gWindows[i]->mode[0];
                addPrim(ot, s->prim);
                if (gWindows[i]->state.bit.shadow) {
                    s->light = 0;
                }
                for (k = 0; k < gWindows[i]->nletters; k++) {
                    ((SPRT *)s->shadow)->x0++;
                    ((SPRT *)s->shadow)->y0++;
                    ((SPRT *)s->shadow)->r0 = s->light;
                    ((SPRT *)s->shadow)->g0 = s->light;
                    ((SPRT *)s->shadow)->b0 = s->light;
                    addPrim(ot, s->shadow);
                    s->shadow += 20;
                }
                s->prim = gPacket;
                gPacket += 0xC;
                *(DR_MODE *)s->prim = gWindows[i]->mode[1];
                addPrim(ot, s->prim);
                s->prim = gPacket;
                gPacket += 0xC;
                SetDrawArea((DR_AREA *)s->prim, &gWindows[i]->area[buffer]);
                addPrim(ot, s->prim);
            }
            for (k = 0; k < gFrames; k++) {
                if (gWindows[i]->size != 0x1000) {
                    gWindows[i]->size += 0x100;
                    gWindows[i]->offX.w += gWindows[i]->stepX;
                    gWindows[i]->offY.w += gWindows[i]->stepY;
                }
            }
            if (!gWindows[i]->state.bit.noFrame) {
                s->scale.vx = gWindows[i]->size;
                s->scale.vy = gWindows[i]->size;
                s->scale.vz = 0x1000;
                svectorClear(&s->rot);
                RotMatrix_gte(&s->rot, &s->m);
                s->m.t[0] = gWindows[i]->x + (dx = gWindows[i]->width / 2 - 160) + gWindows[i]->offX.h.hi;
                s->m.t[1] = gWindows[i]->y + (dy = (gWindows[i]->rows * 13) / 2 - 120) + gWindows[i]->offY.h.hi;
                s->m.t[2] = 128;
                ScaleMatrix(&s->m, &s->scale);
                SetRotMatrix(&s->m);
                SetTransMatrix(&s->m);
                for (k = 0; k < 10; k++) {
                    if (gWindows[i]->frame[k].poly.r0 + gFrames * 6 < 0x80) {
                        gWindows[i]->frame[k].poly.r0 += gFrames * 6;
                        gWindows[i]->frame[k].poly.g0 += gFrames * 6;
                        gWindows[i]->frame[k].poly.b0 += gFrames * 6;
                    } else {
                        (gWindows[i]->frame + k)->poly.r0 = 0x80;
                        (gWindows[i]->frame + k)->poly.g0 = 0x80;
                        (gWindows[i]->frame + k)->poly.b0 = 0x80;
                    }
                }
                for (k = 0; k < 8; k++) {
                    RotTransPers4(&gWindows[i]->frame[k].corners[0], &gWindows[i]->frame[k].corners[1], &gWindows[i]->frame[k].corners[2], &gWindows[i]->frame[k].corners[3], (s32 *)&gWindows[i]->frame[k].poly.x0, (s32 *)&gWindows[i]->frame[k].poly.x1, (s32 *)&gWindows[i]->frame[k].poly.x2, (s32 *)&gWindows[i]->frame[k].poly.x3, &s->p, &s->flag);
                    s->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)s->prim = (gWindows[i]->frame + k)->poly;
                    addPrim(ot, s->prim);
                    s->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)s->prim = (gWindows[i]->frame + k)->poly;
                    ((POLY_FT4 *)s->prim)->tpage = GetTPage(1, 2, 0x380, 0);
                    ((POLY_FT4 *)s->prim)->clut = GetClut(0x100, 0xFE);
                    addPrim(ot, s->prim);
                    s->prim = gPacket;
                    gPacket += 0xC;
                    *(DR_TWIN *)s->prim = (gWindows[i]->frame + k)->window;
                    addPrim(ot, s->prim);
                }
                if (gWindows[i]->state.bit.face == 1 && gWindows[i]->state.bit.side == 0) {
                    s->faceX = -gWindows[i]->width / 2 + 0x1A;
                    s->corners[0].vx = s->faceX + 0x20;
                    s->corners[0].vy = -0x20;
                    s->corners[0].vz = 0;
                    s->corners[1].vx = s->faceX - 0x20;
                    s->corners[1].vy = -0x20;
                    s->corners[1].vz = 0;
                    s->corners[2].vx = s->faceX + 0x20;
                    s->corners[2].vy = 0x20;
                    s->corners[2].vz = 0;
                    s->corners[3].vx = s->faceX - 0x20;
                    s->corners[3].vy = 0x20;
                    s->corners[3].vz = 0;
                } else {
                    s->faceX = gWindows[i]->width / 2 - 0x1B;
                    s->corners[0].vx = s->faceX - 0x20;
                    s->corners[0].vy = -0x20;
                    s->corners[0].vz = 0;
                    s->corners[1].vx = s->faceX + 0x20;
                    s->corners[1].vy = -0x20;
                    s->corners[1].vz = 0;
                    s->corners[2].vx = s->faceX - 0x20;
                    s->corners[2].vy = 0x20;
                    s->corners[2].vz = 0;
                    s->corners[3].vx = s->faceX + 0x20;
                    s->corners[3].vy = 0x20;
                    s->corners[3].vz = 0;
                }
                polySetUv(&gWindows[i]->facePoly, gWindows[i]->faceU, gWindows[i]->faceV, 0x40, 0x40);
                if (gWindows[i]->state.bit.face) {
                    RotTransPers4(&s->corners[0], &s->corners[1], &s->corners[2], &s->corners[3], (s32 *)&gWindows[i]->facePoly.x0, (s32 *)&gWindows[i]->facePoly.x1, (s32 *)&gWindows[i]->facePoly.x2, (s32 *)&gWindows[i]->facePoly.x3, &s->p, &s->flag);
                    if (gWindows[i]->facePoly.r0 + gFrames * 6 < 0x80) {
                        gWindows[i]->facePoly.r0 += gFrames * 6;
                        gWindows[i]->facePoly.g0 += gFrames * 6;
                        gWindows[i]->facePoly.b0 += gFrames * 6;
                    } else {
                        gWindows[i]->facePoly.r0 = 0x80;
                        gWindows[i]->facePoly.g0 = 0x80;
                        gWindows[i]->facePoly.b0 = 0x80;
                    }
                    s->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)s->prim = gWindows[i]->facePoly;
                    addPrim(ot, s->prim);
                    s->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)s->prim = gWindows[i]->facePoly;
                    ((POLY_FT4 *)s->prim)->tpage = GetTPage(1, 2, 0x300, 0);
                    ((POLY_FT4 *)s->prim)->clut = GetClut(0, gWindows[i]->facePlace + 0xF7);
                    addPrim(ot, s->prim);
                    s->prim = gPacket;
                    gPacket += 0xC;
                    *(DR_TWIN *)s->prim = gWindows[i]->faceWindow;
                    addPrim(ot, s->prim);
                }
                for (k = 8; k < 10; k++) {
                    RotTransPers4(&gWindows[i]->frame[k].corners[0], &gWindows[i]->frame[k].corners[1], &gWindows[i]->frame[k].corners[2], &gWindows[i]->frame[k].corners[3], (s32 *)&gWindows[i]->frame[k].poly.x0, (s32 *)&gWindows[i]->frame[k].poly.x1, (s32 *)&gWindows[i]->frame[k].poly.x2, (s32 *)&gWindows[i]->frame[k].poly.x3, &s->p, &s->flag);
                    s->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)s->prim = (gWindows[i]->frame + k)->poly;
                    colorDarken(gWindowFrame, &((POLY_FT4 *)s->prim)->r0, &((POLY_FT4 *)s->prim)->g0, &((POLY_FT4 *)s->prim)->b0);
                    addPrim(ot, s->prim);
                    s->prim = gPacket;
                    gPacket += 0x28;
                    *(POLY_FT4 *)s->prim = (gWindows[i]->frame + k)->poly;
                    ((POLY_FT4 *)s->prim)->tpage = GetTPage(1, 2, 0x380, 0);
                    ((POLY_FT4 *)s->prim)->clut = GetClut(0x100, 0xFE);
                    colorDarken(gWindowFrame, &((POLY_FT4 *)s->prim)->r0, &((POLY_FT4 *)s->prim)->g0, &((POLY_FT4 *)s->prim)->b0);
                    addPrim(ot, s->prim);
                    s->prim = gPacket;
                    gPacket += 0xC;
                    *(DR_TWIN *)s->prim = (gWindows[i]->frame + k)->window;
                    addPrim(ot, s->prim);
                }
            }
        next:;
        }
    }
    SetGeomScreen(gCameraLens);
    gFrames = num;
}

/* Cut a rectangle so that it is inside another one. */
void rectClip(RECT *rect, RECT *limit) {
    if (rect->x >= limit->x + limit->w) {
        rect->x = limit->x;
        rect->y = limit->y;
        rect->w = 0;
        rect->h = 0;
        return;
    }
    if (rect->y >= limit->y + limit->h) {
        rect->x = limit->x;
        rect->y = limit->y;
        rect->w = 0;
        rect->h = 0;
        return;
    }
    if (rect->x < limit->x) {
        rect->w -= limit->x - rect->x;
        rect->x = limit->x;
    }
    if (rect->y < limit->y) {
        rect->h -= limit->y - rect->y;
        rect->y = limit->y;
    }
    if (rect->x + rect->w > limit->x + limit->w) {
        rect->w = limit->x + limit->w - rect->x;
    }
    if (rect->y + rect->h > limit->y + limit->h) {
        rect->h = limit->y + limit->h - rect->y;
    }
}

/* The corners of a rectangle. */
void rectCorners(SVECTOR *p, s32 x, s32 y, s32 w, s32 h) {
    p[0].vx = *(s16 *)&x;
    p[0].vy = *(s16 *)&y;
    p[0].vz = 0;
    p[1].vx = *(s16 *)&x + *(s16 *)&w;
    p[1].vy = *(s16 *)&y;
    p[1].vz = 0;
    p[2].vx = *(s16 *)&x;
    p[2].vy = *(s16 *)&y + *(s16 *)&h;
    p[2].vz = 0;
    p[3].vx = *(s16 *)&x + *(s16 *)&w;
    p[3].vy = *(s16 *)&y + *(s16 *)&h;
    p[3].vz = 0;
}

/* Open a window with a text. Window 4 is the list of the key items.
 * flags: 0x10: no frame, 0x20: it is open at once, 0x100, 0x200: the letters fade in, out, 0x400: it stays when the speaker is off the screen, 0x800, 0x1000: the face is on the right, left.
 * It grows from (fromX, fromY), where the speaker is. The frame has ten parts (table gWindowPieces): four corners, four sides and two halves of the inside. */
void fieldWindowOpen(s16 window, s16 text, s16 x, s16 y, s16 columns, s16 rows, s16 texX, s16 texY, u16 flags, s16 speaker, s16 width, s32 fromX, s32 fromY, s32 place, s32 face, s32 under, s32 side) {
    s32 i, j, n, vx, vy, du, dv, px, py, dw, dh;
    RECT rc;
    POLY_FT4 *q;

    if (window != 4) {
        windowsNumber();
        for (i = 0; i < 4; i++) {
            if (gWindowIsOpen[i] != 0) {
                gWindows[i]->order++;
            }
        }
    }
    gWindowIsOpen[window] = 1;
    gWindows[window] = memAlloc(0x54C, 0, 2);
    if (window != 4) {
        gWindows[window]->letters = memAlloc(columns * ((rows * 5) << 2) * 4, 0, 2);
        gWindows[window]->zeros = memAlloc(columns * (rows << 1) * 4, 0, 2);
        n = columns * rows * 2;
    } else {
        gWindows[4]->letters = memAlloc(0x5280, 0, 2);
        gWindows[4]->zeros = memAlloc(0x840, 0, 2);
        n = 0x420;
    }
    gWindows[window]->lineEnds = memAlloc((rows + 2) * 2, 0, 2);
    for (j = 0; j < rows + 1; j++) {
        gWindows[window]->lineEnds[j] = 0;
    }
    gWindows[window]->letterX = gWindows[window]->x = x;
    gWindows[window]->letterY = gWindows[window]->y = y;
    gWindows[window]->columns = columns;
    gWindows[window]->rows = rows;
    gWindows[window]->texX = gWindows[window]->firstTexX = texX;
    gWindows[window]->texY = texY;
    gWindows[window]->row = gWindows[window]->loading = gWindows[window]->progress = gWindows[window]->state.bit.scrolls = gWindows[window]->state.bit.asks = gWindows[window]->pause = gWindows[window]->state.bit.number = gWindows[window]->state.bit.shadow = gWindows[window]->state.bit.nest = 0;
    gWindows[window]->state.bit.under = under;
    gWindows[window]->redLetter = -1;
    gWindows[window]->speed = 0x80;
    gWindows[window]->speaker = speaker;
    gWindows[window]->object = gScriptObjectIndex;
    gWindows[window]->width = width;
    gWindows[window]->state.bit.noChoice = 1;
    gWindows[window]->state.bit.busy = 1;
    gWindows[window]->state.bit.face = face;
    gWindows[window]->state.bit.side = side;
    if (flags & 0x1000) {
        gWindows[window]->state.bit.side = 0;
    }
    if (flags & 0x800) {
        gWindows[window]->state.bit.side = 1;
    }
    gWindows[window]->r = gWindows[window]->g = gWindows[window]->b = 0x80;
    gWindows[window]->state.bit.waits = 1;
    gWindows[window]->order = 0;
    if (!(flags & 0x400)) {
        gWindows[window]->state.bit.stays = 0;
    } else {
        gWindows[window]->state.bit.stays = 1;
    }
    gWindows[window]->texWindow[0].x = 0;
    gWindows[window]->texWindow[0].y = 0;
    gWindows[window]->texWindow[0].w = 0xFF;
    gWindows[window]->texWindow[0].h = 0xFF;
    gWindows[window]->texWindow[1].x = 0;
    gWindows[window]->texWindow[1].y = 0;
    gWindows[window]->texWindow[1].w = 0xFF;
    gWindows[window]->texWindow[1].h = 0xFF;
    if (flags & 0x300) {
        SetDrawMode(&gWindows[window]->mode[0], 0, 0, GetTPage(0, 1, texX, 0), &gWindows[window]->texWindow[0]);
        SetDrawMode(&gWindows[window]->mode[1], 0, 0, GetTPage(0, 2, texX, 0), &gWindows[window]->texWindow[1]);
    } else {
        SetDrawMode(&gWindows[window]->mode[0], 0, 0, GetTPage(0, 0, texX, 0), &gWindows[window]->texWindow[0]);
        SetDrawMode(&gWindows[window]->mode[1], 0, 0, GetTPage(0, 0, texX, 0), &gWindows[window]->texWindow[1]);
        gWindows[window]->state.bit.shadow = 1;
    }
    gWindows[window]->area[0].x = x;
    gWindows[window]->area[0].y = y;
    gWindows[window]->area[0].w = width;
    gWindows[window]->area[0].h = rows * 13;
    gWindows[window]->area[1].x = x + 0x140;
    gWindows[window]->area[1].y = y;
    gWindows[window]->area[1].w = width;
    gWindows[window]->area[1].h = rows * 13;
    gWindows[window]->screen[0].x = 0;
    gWindows[window]->screen[0].y = 0;
    gWindows[window]->screen[0].w = 0x140;
    gWindows[window]->screen[0].h = 0xE0;
    gWindows[window]->screen[1].x = 0x140;
    gWindows[window]->screen[1].y = 0;
    gWindows[window]->screen[1].w = 0x140;
    gWindows[window]->screen[1].h = 0xE0;
    rectClip(&gWindows[window]->area[0], &gWindows[window]->screen[0]);
    rectClip(&gWindows[window]->area[1], &gWindows[window]->screen[1]);
    if (!(flags & 0x20)) {
        gWindows[window]->size = 0;
        vx = (fromX - x) << 16;
        gWindows[window]->offX.w = vx;
        vy = (fromY - y) << 16;
        gWindows[window]->offY.w = vy;
        gWindows[window]->stepX = -vx / 16;
        gWindows[window]->stepY = -vy / 16;
    } else {
        gWindows[window]->size = 0x1000;
        gWindows[window]->offX.w = gWindows[window]->offY.w = gWindows[window]->stepX = gWindows[window]->stepY = 0;
    }
    gWindows[window]->light = 0x7F;
    gWindows[window]->facePlace = place;
    q = &gWindows[window]->facePoly;
    SetPolyFT4(q);
    q->r0 = 0;
    q->g0 = 0;
    q->b0 = 0;
    q->tpage = GetTPage(1, 1, 0x300, 0);
    q->clut = GetClut(0, place + 0xF3);
    SetSemiTrans(q, 1);
    gWindows[window]->faceU = (place & 1) << 6;
    gWindows[window]->faceV = (place >> 1) << 6;
    rc.x = 0;
    rc.y = 0;
    rc.w = 0xFF;
    rc.h = 0xFF;
    SetTexWindow(&gWindows[window]->faceWindow, &rc);
    if (!(flags & 0x100)) {
        gWindows[window]->state.bit.fadesIn = 0;
    } else {
        gWindows[window]->state.bit.fadesIn = 1;
        gWindows[window]->light = 0;
    }
    if (!(flags & 0x200)) {
        gWindows[window]->state.bit.fades = 0;
    } else {
        gWindows[window]->state.bit.fades = 1;
    }
    if (!(flags & 0x10)) {
        gWindows[window]->state.bit.noFrame = 0;
    } else {
        gWindows[window]->state.bit.noFrame = 1;
    }
    gMapObjects[gScriptObjectIndex].answer = 0xFF;
    for (j = 0; j < n; j++) {
        SetSprt(&gWindows[window]->letters[j]);
        (gWindows[window]->letters + j)->r0 = 0;
        (gWindows[window]->letters + j)->g0 = 0;
        (gWindows[window]->letters + j)->b0 = 0;
        gWindows[window]->zeros[j] = 0;
        (gWindows[window]->letters + j)->w = (gWindows[window]->letters + j)->h = 0xB;
        if (flags & 0x300) {
            SetSemiTrans(&gWindows[window]->letters[j], 1);
        }
    }
    width += 8;
    gWindows[window]->text = (u8 *)gAreaTexts + gAreaTexts[text].start;
    gWindows[window]->textEnd = (u8 *)gAreaTexts + gAreaTexts[text + 1].start;
    gWindows[window]->nletters = 0;
    gWindows[window]->plane = 0;
    for (i = 0; i < 10; i++) {
        dv = 0;
        du = 0;
        j = i * 7;
        (gWindows[window]->frame + i)->texWindow.x = gWindowPieces[j];
        (gWindows[window]->frame + i)->texWindow.y = gWindowPieces[j + 1];
        (gWindows[window]->frame + i)->texWindow.w = gWindowPieces[j + 2];
        (gWindows[window]->frame + i)->texWindow.h = gWindowPieces[j + 3];
        SetPolyFT4(&(gWindows[window]->frame + i)->poly);
        (gWindows[window]->frame + i)->poly.r0 = 0;
        (gWindows[window]->frame + i)->poly.g0 = 0;
        (gWindows[window]->frame + i)->poly.b0 = 0;
        gWindows[window]->frame[i].poly.clut = GetClut(0x100, 0xFD);
        gWindows[window]->frame[i].poly.tpage = GetTPage(1, 1, 0x380, 0);
        SetSemiTrans(&(gWindows[window]->frame + i)->poly, 1);
        px = 0;
        dh = 0;
        dw = 0;
        py = -4;
        switch (gWindowPieces[j + 6]) {
        case 0:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            if (rows == 1) {
                dh -= 5;
            }
            break;
        case 1:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            px = width;
            if (rows == 1) {
                dh -= 5;
            }
            break;
        case 2:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            py = rows * 13 + 4;
            if (rows == 1) {
                py += 6;
                dh -= 6;
                dv = 6;
            }
            break;
        case 3:
            (gWindows[window]->frame + i)->texWindow.x = 0;
            (gWindows[window]->frame + i)->texWindow.y = 0;
            (gWindows[window]->frame + i)->texWindow.w = 0xFF;
            (gWindows[window]->frame + i)->texWindow.h = 0xFF;
            px = width;
            py = rows * 13 + 4;
            if (rows == 1) {
                py += 6;
                dh -= 6;
                dv = 6;
            }
            break;
        case 4:
            px += 0x10;
            dw = width - gWindowPieces[j + 2] - 0x20;
            break;
        case 5:
            px += 0x10;
            py = rows * 13 + 4;
            dw = width - gWindowPieces[j + 2] - 0x20;
            break;
        case 6:
            py += 0x10;
            dh = rows * 13 - gWindowPieces[j + 3] - 0x18;
            if (rows == 1) {
                dh = -0x10;
            }
            break;
        case 7:
            py += 0x10;
            px = width;
            dh = rows * 13 - gWindowPieces[j + 3] - 0x18;
            if (rows == 1) {
                dh = -0x10;
            }
            break;
        case 8:
            px -= 4;
            py -= 4;
            dw = (width + 8) / 2 - gWindowPieces[j + 2];
            dh = rows * 13 - gWindowPieces[j + 3] + 0x10;
            break;
        case 9:
            py -= 4;
            px = (width + 8) / 2 - 4;
            du = (width + 8) / 2;
            dw = du - gWindowPieces[j + 2];
            dh = rows * 13 - gWindowPieces[j + 3] + 0x10;
            break;
        default:
            px = 0;
            py = 0;
            break;
        }
        SetTexWindow(&gWindows[window]->frame[i].window, &gWindows[window]->frame[i].texWindow);
        rectCorners(gWindows[window]->frame[i].corners, px + (gWindowPieces[j] - gWindowPieces[j + 4]) - width / 2, py + (gWindowPieces[j + 1] - gWindowPieces[j + 5]) - (rows * 13) / 2, gWindowPieces[j + 2] + dw, gWindowPieces[j + 3] + dh);
        (gWindows[window]->frame + i)->poly.u0 = gWindowPieces[j] + du;
        (gWindows[window]->frame + i)->poly.v0 = gWindowPieces[j + 1] + dv;
        (gWindows[window]->frame + i)->poly.u1 = gWindowPieces[j] + gWindowPieces[j + 2] + dw + du;
        (gWindows[window]->frame + i)->poly.v1 = gWindowPieces[j + 1] + dv;
        (gWindows[window]->frame + i)->poly.u2 = gWindowPieces[j] + du;
        (gWindows[window]->frame + i)->poly.v2 = gWindowPieces[j + 1] + gWindowPieces[j + 3] + dh + dv;
        (gWindows[window]->frame + i)->poly.u3 = gWindowPieces[j] + gWindowPieces[j + 2] + dw + du;
        (gWindows[window]->frame + i)->poly.v3 = gWindowPieces[j + 1] + gWindowPieces[j + 3] + dh + dv;
    }
}

/* Number the open windows again, the newest is 0. */
void windowsNumber(void) {
    s16 list[4];
    s32 n = 0;
    s32 k, j;

    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            if (gWindowIsOpen[j] != 0 && gWindows[j]->order == k) {
                list[n++] = j;
            }
        }
    }
    for (k = 0; k < n; k++) {
        gWindows[list[k]]->order = k;
    }
}

/* Columns of a text, at most 22. */
s32 textColumns(s32 text) {
    s32 columns = gAreaTexts[text].columns;

    if (columns >= 0x17) {
        columns = 0x16;
    }
    return columns;
}

/* Bytes that the first n letters of a text take. A letter from 0xF8 on has two bytes. */
s32 textBytes(u8 *text, s32 n) {
    s32 off = 0;
    s32 i = 0;

    do {
        u8 c = text[off];

        if (c < 0x20) {
            break;
        }
        if (c < 0xF8) {
            off++;
        } else {
            off += 2;
        }
    } while (++i < n);
    return off;
}

/* A letter as a capital. */
s32 letterToCapital(s32 letter) {
    if ((u32)(letter - 0x4C) < 0x1A) {
        letter -= 0x1A;
    } else {
        switch (letter) {
        case 0x90:
            letter = 0x85;
            break;
        case 0x9D:
            letter = 0x8C;
            break;
        case 0xA1:
            letter = 0x8A;
            break;
        case 0x95:
            letter = 0x88;
            break;
        case 0x99:
            letter = 0xA6;
            break;
        }
    }
    return letter;
}

/* The first n letters of a name. */
static __inline__ void cutName(u8 *p, s32 n) {
    *(NameText *)gNameEdited = *(NameText *)p;
    gNameEdited[textBytes(p, n)] = 0;
}

/* Width of a name or word in dots, as the window will show it (see windowsRun). */
s32 wordWidth(s32 group, s32 n, s32 window, s32 speaker) {
    s32 width = 0;
    u8 *s;
    s32 end, letter;

    if (group == 1) {
        if (n & 0x80) {
            if (n == 0x83) {
                s = fieldTextGet(group, 0xD);
                cutName(s, 3);
            } else {
                if (gSave.chars[0].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                    s = fieldTextGet(group, 0x31);
                } else {
                    s = fieldTextGet(group, 0);
                }
                cutName(s, n - 0x80);
            }
            s = gNameEdited;
        } else {
            s = fieldTextGet(group, n);
        }
        if (gNameEndings[window] != 0) {
            *(CharName *)gNameEdited = *(CharName *)s;
            end = textBytes(s, 6);
            letter = gNameEdited[end - 1];
            if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                if ((u32)(letter - 0x32) < 0x1A) {
                    if (gNameEndings[window] == 1) {
                        gNameEdited[end] = 0x4A;
                    } else {
                        gNameEdited[end] = 0x3A;
                    }
                } else {
                    if (gNameEndings[window] == 1) {
                        gNameEdited[end] = 0x64;
                    } else {
                        gNameEdited[end] = 0x54;
                    }
                }
                gNameEdited[end + 1] = 0;
                s = gNameEdited;
            }
            gNameEndings[window] = 0;
        }
    } else {
        s = fieldTextGet(group, n);
    }
    while (1) {
        if (*s < 0x20) {
            switch (*s) {
            case 8:
                s++;
                width += wordWidth(1, *s, window, speaker);
                s++;
                break;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            case 0x1C:
            case 0x1E:
                s += 2;
                break;
            default:
                gWordCase[window] = 0;
                gNameEndings[window] = 0;
                return width;
            }
        } else {
            if (gAllCapitals[window] == 1) {
                goto kana;
            }
            switch (gWordCase[window]) {
            case 0:
            plain:
                width += gLetterWidths[(*s - 0x20) & 0xFF];
                s++;
                break;
            case 2:
            kana:
                width += gLetterWidths[(letterToCapital(*s) - 0x20) & 0xFF];
                s++;
                break;
            case 3:
                if (speaker != 0x23) {
                    goto plain;
                }
            case 1:
                width += gLetterWidths[(letterToCapital(*s++) - 0x20) & 0xFF];
                gWordCase[window] = 0;
                break;
            }
        }
    }
}

__asm__(".section .rodata\n.word 0\n.section .text"); /* the next jump table is in the file of the game after a word that nothing uses */

/* Width of the longest line of a text in dots. Character 8 speaks in capitals only. */
s32 textWidth(s32 text, s32 speaker, s32 window) {
    u8 *s, *end;
    s32 max, width, n;

    s = (u8 *)gAreaTexts + gAreaTexts[text].start;
    end = (u8 *)gAreaTexts + gAreaTexts[text + 1].start;
    gWordCase[window] = 0;
    gNameEndings[window] = 0;
    if (speaker == 8) {
        gAllCapitals[window] = 1;
    } else {
        gAllCapitals[window] = 0;
    }
    max = 0;
    width = 0;
    do {
        if (*s < 0x20) {
            switch (*s) {
            case 0:
            case 2:
                width += 12;
            case 1:
                if (width >= max) {
                    max = width;
                }
                width = 0;
                s++;
                break;
            case 3:
            case 0x1F:
                s++;
                break;
            case 6:
                if (width >= max) {
                    max = width;
                }
                width = 0;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            skip2:
                s += 2;
                break;
            case 7:
                s++;
                width += wordWidth(0, s[0] | (s[1] << 8), window, speaker);
                s += 2;
                break;
            case 0x19:
                s++;
                width += wordWidth(0, variableGet(*s * 2 + 0x1A), window, speaker);
                s++;
                break;
            case 0x1B:
                s++;
                width += wordWidth(3, buttonForAction(0, *s), window, speaker);
                s++;
                break;
            case 8:
                s++;
                width += wordWidth(1, *s, window, speaker);
                s++;
                break;
            case 0x15:
                s++;
                n = variableGet(*s * 2 + 0x1A);
                if (n < 0x2C) {
                    if (gSave.chars[n].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                        n = 0x31;
                    }
                } else {
                    n = 0;
                }
                width += wordWidth(1, n, window, speaker);
                s++;
                break;
            case 0x18:
                s++;
                n = gParty[*s];
                if (n == 0xFF) {
                    n = 0;
                }
                if (gSave.chars[n].portrait == 0x31 && gField.bits.bit.ownName == 0) {
                    width += wordWidth(1, 0x31, window, speaker);
                } else {
                    width += wordWidth(1, gParty[*s], window, speaker);
                }
                s++;
                break;
            case 9:
                s += 3;
                break;
            case 0xA:
                width += 0x48;
                goto skip2;
            case 0xB:
                width += 0x30;
                goto skip2;
            case 0x10:
                width -= 0x50;
                goto skip2;
            case 0x1C:
                s++;
                gWordCase[window] = *s++ + 1;
                break;
            case 0x1E:
                s++;
                gNameEndings[window] = *s++ + 1;
                break;
            case 0x12:
                s++;
                width += wordWidth(*s + 6, speaker, window, speaker);
                s++;
                break;
            }
        } else {
            if (gAllCapitals[window] == 1) {
                width += gLetterWidths[(letterToCapital(*s) - 0x20) & 0xFF];
            } else {
                width += gLetterWidths[(*s - 0x20) & 0xFF];
            }
            s++;
        }
    } while (s < end);
    return max;
}

/* Rows of a text. */
u16 textRows(s32 text) {
    return gAreaTexts[text].rows;
}

/* Put a letter of the font (11 x 12, a bit for each dot) into a picture with 4 bits for each dot, in one of its four planes. */
void glyphToPicture(void *dst, Glyph *glyph, s32 plane) {
    u16 *src = (u16 *)glyph;
    s32 hi = 0x10 << plane;
    s32 lo = 1 << plane;
    s32 i, j;

    for (i = 0; i < 12; i++) {
        u32 bits = *src;

        for (j = 0; j < 11; j++) {
            if (bits & 0x8000) {
                if (j & 1) {
                    ((u8 *)dst)[i * 8 + (j >> 1)] |= hi;
                } else {
                    ((u8 *)dst)[i * 8 + (j >> 1)] |= lo;
                }
            }
            bits <<= 1;
        }
        src++;
    }
}

/* Square opens the list of the key items, if nothing else is going on. */
void keyItemListCheck(void) {
    if (gKeyItemWindowIsOpen == 0 && windowWaitsForPlayer() == 0 && windowIsOpen() == 0 && !((gFieldBits >> 1) & 1) && gMenuWanted == 0 && gSaveAtEndWanted == 0 && gMenuByPlayerWanted == 0 && gNameEntryWanted == 0
        && gElementShopWanted == 0 && gTraderWanted == 0 && gSmithWanted == 0 && gNewGamePlusWanted == 0 && gStartScreenWanted == 0 && (gJustPressed & 0x80)) {
        fieldWindowOpen(4, 0, 0x28, 0x78, 0x14, 6, 0x280, 0x4E, 0, 0, 0xF0, 0x28, 0x78, 0xFF, 0, 0, 0);
    }
}

/* End the effect that belongs to the movie. */
void movieEffectEnd(void) {
    if (gMovieEffect != 0) {
        timelineEnd(gMovieEffect);
    }
}

/* Start the effect that belongs to the movie, if there is one ("mo1" or "mo2" and a letter). */
void movieEffectStart(void) {
    s32 name = 0x61326F6D;
    Resource *res;

    gMovieEffect = 0;
    if (gDiscNumber == 1) {
        name = 0x61316F6D;
    }
    res = resourceFind(0x10, name + (gMovie.number << 24));
    gMovieEffect = res;
    if (res != 0) {
        gFrames = 4;
        timelineStartNow(resourceData(res), res->name);
    }
}

/* Run the effect again for the picture that comes now. */
void movieEffectAgain(void) {
    void *task = 0;

    if (gMovieEffect != 0) {
        gFrames = 4;
        while ((task = taskFindNext(task, timelineFrame)) != 0) {
            if (((void **)task)[1] == resourceData(gMovieEffect)) {
                timelineFrame(task);
            }
        }
    }
}

/* Wait until everything is drawn and for the next frame. */
void drawAndVblankWait(void) {
    DrawSync(0);
    VSync(0);
}

/* Use the camera of the movie. */
void movieCameraUse(void) {
    FieldMap *map = &gFieldMap;
    s32 h = gMovieDistance;

    map->camera = gMovieCamera;
    map->distance = h;
    SetGeomScreen(h);
    cameraSetLens(map->distance);
}

/* A movie that plays while the field goes on.
 * 0: the next picture and its camera, 3: which part of the VRAM is shown; a line of a picture with 24 bits for each dot is 480 wide there and not 320. */
s32 movieBehindField(s32 mode) {
    s32 mode2, w;
    s32 unused[2]; /* FAKE: unused stack slot */

    if (gMovieRuns == 0) {
        return;
    }
    switch (mode) {
    case 0:
        if (gMovie.mode != 1) {
            return;
        }
        if (gFrames) {
            filmPictureShow();
        }
        movieCameraUse();
        if (gMovie.placeWanted) {
            filmSetPlaces(gMovie.newPlace, 0, 0, 0x140, 0);
            gMovie.placeWanted = 0;
        } else if ((gFilmShows24Bit & 1) && !(gFilmFrame < gMovie.last - 8)) {
            filmSetPlaces(0, 0, 0, 0x140, 0);
        }
        break;
    case 3:
        mode2 = gMovie.mode;
        if (mode2 != 1) {
            return;
        }
        if (gMovieIs24Bit) {
            w = 0x1E0;
        } else {
            w = 0x140;
        }
        gBufferWidth = w;
        if (gMovieNotShownYet == 0) {
            gDrawBuffers[gBufferIndex].disp.isrgb24 = gFilmShows24Bit & 1;
            SetDefDrawEnv(&gDrawBuffers[gBufferIndex].draw, w * gBufferIndex, 0, 0x140, 0xE0);
            gDrawBuffers[gBufferIndex].draw.ofs[0] = gLayerScroll[0] + w * gBufferIndex;
            gDrawBuffers[gBufferIndex].draw.ofs[1] = gLayerScroll[1];
            gDrawBuffers[gBufferIndex].disp.disp.x = (mode2 - gBufferIndex) * w;
        } else {
            gMovieNotShownYet--;
        }
        break;
    }
}

/* Clear a part of the VRAM. */
void vramClear(s32 x, s32 y, s32 w, s32 h) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
}

/* Move a part of the VRAM. */
void vramMove(s32 x, s32 y, s32 w, s32 h, s32 toX, s32 toY) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    MoveImage(&r, toX, toY);
    DrawSync(0);
}

/* Copy a part of the VRAM to memory. */
void vramStore(s32 x, s32 y, s32 w, s32 h, void *p) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    StoreImage(&r, p);
    DrawSync(0);
}

/* Copy a part of the VRAM back from memory. */
void vramLoad(s32 x, s32 y, s32 w, s32 h, void *p) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, p);
    DrawSync(0);
}

/* Tell the CD code which kind of movie comes. */
void movieSetKind(void) {
    if (gMovie.kind == 0) {
        fileSetDirectory(2);
    } else {
        fileSetDirectory(3);
    }
}

/* The next color of a picture with 24 bits for each dot, as 5 bits. */
u32 movieNextColor5(void) {
    s32 n = gBitsRead;
    u32 v, r;

    if (!(n & 3)) {
        gBitWord = *gBitNext++;
    }
    v = gBitWord;
    gBitsRead = n + 1;
    r = v & 0xFF;
    gBitWord = v >> 8;
    if (r != 0) {
        r >>= 3;
    }
    return r;
}

/* Change the last picture of the movie from 24 to 15 bits for each dot, 5 strips of 64 dots. */
void moviePictureTo16(void) {
    RECT r;
    DR_STP stp;
    u32 *film, *dots;
    s32 i, j;

    SetDrawStp(&stp, 0);
    DrawPrim(&stp);
    DrawSync(0);
    film = (u32 *)memAlloc(0xA800, 0, 2);
    dots = (u32 *)memAlloc(0x7000, 0, 2);
    for (i = 0; i < 5; i++) {
        r.x = i * 0x60 + 0x1E0;
        r.y = 0;
        r.w = 0x60;
        r.h = 0xE0;
        StoreImage((void *)&r, film);
        DrawSync(0);
        gBitNext = film;
        gBitDots = dots;
        gBitsRead = 0;
        for (j = 0; j < 0x1C00; j++) {
            u32 v = movieNextColor5();

            v |= movieNextColor5() << 5;
            v |= movieNextColor5() << 10;
            v |= movieNextColor5() << 16;
            v |= movieNextColor5() << 21;
            v |= movieNextColor5() << 26;
            *gBitDots = v;
            gBitDots++;
        }
        r.x = i << 6;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        LoadImage((void *)&r, dots);
        DrawSync(0);
    }
    memFree(film);
    memFree(dots);
}

/* Play the movie gMovie. Mode 1: the field goes on behind it (camera and objects), 0: only the movie.
 * flags: 4: gFieldHidden stays 0, 8: the area comes slowly out of the last picture, 0x40: the picture is cleared each frame, 0x200: a button ends it after 8 frames. All buttons of the soft reset together start the game again. */
void movieRun(void) {
    RECT r;
    MATRIX save;
    s32 old, ends, left;

    drawAndVblankWait();
    soundAllFadeOut(0x20);
    ends = 0;
    left = 8;
    gFilmFrame = 0;
    gMovieDistance = gFieldMap.distance;
    save = gFieldMap.camera;
    gMovieCamera = gFieldMap.camera;
    gMovie.unused26 = 0;
    old = gFieldMap.distance;
    movieSetKind();
    gFilmShows24Bit = 1;
    gMovieIs24Bit = 0;
    if (gMovie.ownArea != 0) {
        gMovie.flags |= 8;
    }
    switch (gMovie.mode) {
    case 1:
        gFilmShows24Bit = 0;
        gMovie.place = 0;
        drawAndVblankWait();
        vramStore(0x380, 0, 0x40, 0x100, gVramKept);
        gMovie.x0 = 0;
        gMovie.y0 = 0;
        gMovie.x1 = 0x140;
        gMovie.y1 = 0;
        filmInit();
        movieSetKind();
        gMovieIs24Bit = 1;
        filmStart(gMovie.file + 2, gMovie.first, gMovie.soundOffset, gMovie.last, 1, gMovie.kind, gMovie.place, gMovie.unused26, gMovie.x0, gMovie.y0, gMovie.x1, gMovie.y1, gMovie.volume);
        gMovieRuns = 1;
        gMovieNotShownYet = 1;
        movieEffectStart();
        if (!(gMovie.flags & 0x40)) {
            gField.bits.w |= 0x20;
        } else {
            gField.bits.w &= ~0x20;
        }
        if (!(gMovie.flags & 4)) {
            gFieldHidden = 1;
        } else {
            gFieldHidden = 0;
        }
        gFrames = -1;
        do {
            gLastFrameTime = VSync(-1) - 4;
            fieldFrame();
            if (ends != 0) {
                if (left != 0) {
                    left--;
                } else {
                    gMovie.stop = 1;
                }
            }
            if (((gMovie.flags & 0x200) || gDevMachine) && gJustPressed != 0 && ends == 0) {
                ends = 1;
                streamFade(0x14, 0);
            }
            if (gMovie.stop != 0) {
                if (!(gFilmShows24Bit & 1)) {
                    fieldFrame();
                    break;
                }
                filmSetPlaces(0, 0, 0, 0x140, 0);
            }
        } while (gFilmFrame < gMovie.last - 2);
        drawAndVblankWait();
        filmEnd();
        drawAndVblankWait();
        if (gMovieIs24Bit != 0) {
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
        } else {
            r.x = 0;
            r.y = 0;
            r.w = 0x280;
            r.h = 0xE0;
        }
        drawAndVblankWait();
        gBufferIndex = 0;
        screenBufferSwap();
        gBufferWidth = 0x140;
        screenBuffersInit();
        r.x = 0;
        r.y = 0;
        r.w = 0x140;
        r.h = 0xE0;
        MoveImage(&r, 0x140, 0);
        vramLoad(0x380, 0, 0x40, 0x100, gVramKept);
        gMovieRuns = 0;
        gFieldHidden = 0;
        gField.bits.w &= ~0x20;
        soundAllFadeIn(0x20);
        break;
    case 0:
        vramStore(0x380, 0, 0x40, 0x100, gVramKept);
        packetBuffersFree();
        gMovie.x0 = 0x140;
        gMovie.y0 = 0;
        gMovie.x1 = 0;
        gMovie.y1 = 0;
        gMovieIs24Bit = 1;
        gMovie.place = 1;
        filmInit();
        gFrames = -1;
        movieEffectStart();
        filmStart(gMovie.file + 2, gMovie.first, gMovie.soundOffset, gMovie.last, 1, gMovie.kind, gMovie.place, gMovie.unused26, gMovie.x0, gMovie.y0, gMovie.x1, gMovie.y1, gMovie.volume);
        while (1) {
            filmPictureShow();
            if (gFilmSpeed != 2) {
                movieEffectAgain();
            }
            controllersRead();
            fieldButtonsRead();
            DrawSync(0);
            gFilmPictureNew = 1;
            while (gFilmPictureNew != 0) {
            }
            if (ends != 0) {
                if (left == 0) {
                    break;
                }
                left--;
            }
            if (((gMovie.flags & 0x200) || gDevMachine) && gJustPressed != 0 && ends == 0) {
                ends = 1;
                streamFade(0x14, 0);
            }
            if (gFilmFrame >= gMovie.last - 2) {
                break;
            }
            if ((gPadRaw & 0x90F) == 0x90F) {
                soundAllFadeIn(0);
                drawAndVblankWait();
                soundStop(0, 0xFFFFFF);
                filmEnd();
                packetBuffersMake(0x1C000, 0);
                fieldButtonsClear();
                drawAndVblankWait();
                movieEffectEnd();
                softReset();
            }
        }
        drawAndVblankWait();
        filmEnd();
        if (gArea == 8) {
            packetBuffersMake(0x20000, 0);
        } else {
            packetBuffersMake(0x1C000, 0);
        }
        drawAndVblankWait();
        if (!(gMovie.flags & 8)) {
            soundAllFadeIn(0x20);
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
            ClearImage(&r, 0, 0, 0);
            drawAndVblankWait();
            screenBuffersInit();
            vramLoad(0x380, 0, 0x40, 0x100, gVramKept);
        } else {
            if (gBufferIndex == 1) {
                r.x = 0;
                r.y = 0;
                r.w = 0x1E0;
                r.h = 0xE0;
                MoveImage2(&r, 0x1E0, 0);
                drawAndVblankWait();
                screenBufferSwap();
                gDrawBuffers[gBufferIndex].disp.isrgb24 = gFilmShows24Bit & 1;
                gDrawBuffers[gBufferIndex].disp.disp.x = ((gBufferIndex + 1) & 1) * 480;
                PutDispEnv(&gDrawBuffer->disp);
            }
            moviePictureTo16();
            drawAndVblankWait();
            screenBufferSwap();
            drawAndVblankWait();
            screenBuffersInit();
            r.x = 0;
            r.y = 0;
            r.w = 0x140;
            r.h = 0xE0;
            MoveImage2(&r, 0x140, 0);
            MoveImage2(&r, 0x280, 0);
            if (gMovie.ownArea != 0) {
                soundAllFadeIn(0);
                drawAndVblankWait();
                soundStop(0, 0xFFFFFF);
                variableSet(8, gArea);
                gAreaChangeWanted = 1;
                gArea = gMovie.area;
                gEntrance = gMovie.entrance;
                variableSet(2, gMovie.entrance);
                while (areaLoadAhead(gArea) != 0) {
                }
                loadingSet(1);
                screenCopyFadeStart(1, 1, 0xA0);
                gScreenLeaveStep = 1;
                gFieldExitEffect = 0;
                partyRestore();
            } else {
                soundAllFadeIn(0x20);
                loadingSet(1);
                screenCopyFadeStart(1, 1, 0x60);
                gScreenLeaveStep = 1;
                fadeOutToBlack(0);
                fadeInFromBlack(0x60);
            }
        }
        break;
    default:
        soundAllFadeIn(0x20);
        break;
    }
    drawAndVblankWait();
    movieEffectEnd();
    fieldButtonsClear();
    fileSetDirectory(5);
    gFieldMap.camera = save;
    gFieldMap.distance = old;
    SetGeomScreen(old);
    cameraSetLens(gFieldMap.distance);
}

/* Forget the sounds that have ended, and let the others become silent in 32 frames. */
void fieldSoundsHush(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (soundIsPlaying(1 << (i + 8)) == 0) {
            gVoiceSounds[i].sound = 0xFF;
            gVoiceSounds[i].volume = 0;
        }
    }
    soundVolumeFade(0, soundGetVoices(), 0x20, 0);
}

/* Start the sounds again that were kept. */
void fieldSoundsRestart(void) {
    s32 i;

    soundStop(0, soundGetVoices());
    for (i = 0; i < 8; i++) {
        if (gVoiceSounds[i].sound != 0xFF) {
            fieldSoundPlay(gVoiceSounds[i].sound, 1 << (i + 8), gVoiceSounds[i].pan, gVoiceSounds[i].volume);
        }
    }
}

/* The sounds that were kept get their volume back in 30 frames. */
void fieldSoundsFadeIn(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gVoiceSounds[i].sound != 0xFF) {
            soundVolumeFade(0, 1 << (i + 8), 0x1E, gVoiceSounds[i].volume);
        }
    }
}

/* Give all objects their own motions back and free the motion files. */
void objectsMotionFilesFree(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if ((gFieldMap.objects[i].state.w >> 12) & 1) {
            actorStartMotion(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].standMotion), 0);
            actorUpdateMotion(gFieldMap.objects[i].actor);
            actorClearMoreMotions(gFieldMap.objects[i].actor);
            if (gFieldMap.objects[i].standMotion & 0x80) {
                gFieldMap.objects[i].standMotion = 1;
            }
            gFieldMap.objects[i].motion = gFieldMap.objects[i].standMotion;
            gFieldMap.objects[i].state2.w |= 0x100;
            gFieldMap.objects[i].state.w &= ~0x1000;
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorStartMotion(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].standMotion), 0);
                actorUpdateMotion(gFieldMap.objects[i].actor2);
                actorClearMoreMotions(gFieldMap.objects[i].actor2);
            }
            memFree(gFieldMap.objects[i].motionFile);
        }
    }
}

/* Save the state of the area before a battle or a menu: variables, bytes of the scripts, layers, trail, state, sounds, objects. */
void fieldStateSave(void) {
    s32 i;

    gStatePointer = gVramKept;
    __builtin_memcpy(gStatePointer, gScriptVars, sizeof(gScriptVars));
    gStatePointer += sizeof(gScriptVars);
    __builtin_memcpy(gStatePointer, gScriptBytes, 0x200);
    gStatePointer += 0x200;
    memcpy(gStatePointer, gFieldMap.layerScroll, gFieldMap.nlayers * 12);
    gStatePointer += gFieldMap.nlayers * 12;
    __builtin_memcpy(gStatePointer, gTrails[0], sizeof(gTrails[0]));
    gStatePointer += sizeof(gTrails[0]);
    __builtin_memcpy(gStatePointer, gTrails[1], sizeof(gTrails[0]));
    gStatePointer += sizeof(gTrails[0]);
    __builtin_memcpy(gStatePointer, &gField, sizeof(FieldState));
    gStatePointer += sizeof(FieldState);
    __builtin_memcpy(gStatePointer, gSoundSources, sizeof(gSoundSources));
    gStatePointer += sizeof(gSoundSources);
    __builtin_memcpy(gStatePointer, &gSoundSourceCount, 4);
    gStatePointer += 4;
    objectsMotionFilesFree();
    for (i = 0; i < gFieldMap.nobjects; i++) {
        s32 at = i * sizeof(FieldObject);
        FieldObject *src = (FieldObject *)(at + (s32)gFieldMap.objects);

        __builtin_memcpy(gStatePointer, src, sizeof(FieldObject));
        gStatePointer += sizeof(FieldObject);
    }
    gFieldStateSaved = 1;
}

/* Run a script of the area at once and to its end, with the leader as the object; the leader stays as it was. */
void scriptRunAtOnce(s32 script) {
    FieldObject save;
    FieldObject *leader = gMapObjects;
    MotionFile *file = leader->motionFile;
    Actor *actor = leader->actor;
    Actor *actor2 = leader->actor2;
    s32 hasFile = leader->state.bit.hasMotionFile;

    save = *leader;
    gScriptStops = 0;
    gScriptObjectIndex = 0;
    gAreaIsSetUp = 1;
    gScriptObject = gFieldMap.objects;
    gScriptObject->pc = scriptGetEntry(0, script);
    scriptRunCommands(0xFFFF);
    gAreaIsSetUp = 0;
    *gFieldMap.objects = save;
    gFieldMap.objects->actor = actor;
    gFieldMap.objects->actor2 = actor2;
    gFieldMap.objects->state.bit.hasMotionFile = hasFile;
    gFieldMap.objects->motionFile = file;
}

/* The opposite of fieldStateSave. The last 24 variables come from the saved game, so that a battle can change them. */
void fieldStateRestore(void) {
    s32 i, j;

    if (gFieldStateSaved) {
        gStatePointer = gVramKept;
        __builtin_memcpy(gScriptVars, gStatePointer, sizeof(gScriptVars));
        gStatePointer += sizeof(gScriptVars);
        for (i = 0; i < 24; i++) {
            gScriptVars[i + 0x1E8] = gSave.story[i + 0x1E8];
        }
        __builtin_memcpy(gScriptBytes, gStatePointer, 0x200);
        gStatePointer += 0x200;
        memcpy(gFieldMap.layerScroll, gStatePointer, gFieldMap.nlayers * 12);
        gStatePointer += gFieldMap.nlayers * 12;
        __builtin_memcpy(gTrails[0], gStatePointer, sizeof(gTrails[0]));
        gStatePointer += sizeof(gTrails[0]);
        __builtin_memcpy(gTrails[1], gStatePointer, sizeof(gTrails[0]));
        gStatePointer += sizeof(gTrails[0]);
        __builtin_memcpy(&gField, gStatePointer, sizeof(FieldState));
        gStatePointer += sizeof(FieldState);
        __builtin_memcpy(gSoundSources, gStatePointer, sizeof(gSoundSources));
        gStatePointer += sizeof(gSoundSources);
        __builtin_memcpy(&gSoundSourceCount, gStatePointer, 4);
        gStatePointer += 4;
        for (i = 0; i < gSoundSourceCount; i++) {
            gSoundSources[i].started = 0;
        }
        for (i = 0; i < gFieldMap.nobjects; i++) {
            s32 at = i * sizeof(FieldObject);
            FieldObject *object = (FieldObject *)(at + (s32)gFieldMap.objects);
            u32 hasFile = object->state.bit.hasMotionFile;
            MotionFile *file = object->motionFile;
            Actor *actor = object->actor;
            Actor *actor2 = object->actor2;

            __builtin_memcpy(object, gStatePointer, sizeof(FieldObject));
            gFieldMap.objects[i].actor = actor;
            gFieldMap.objects[i].actor2 = actor2;
            gFieldMap.objects[i].state.bit.hasMotionFile = hasFile;
            gStatePointer += sizeof(FieldObject);
            gFieldMap.objects[i].motionFile = file;
        }
        for (i = 0; i < gFieldMap.nobjects; i++) {
            if (!(gFieldMap.objects[i].flags & 0x4000)) {
                gFieldMap.objects[i].state2.w |= 0x100;
                if (gFieldMap.objects[i].actor->scripts == 0) {
                    actorStartMotion(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    if (gFieldMap.objects[i].state.bit.split) {
                        actorStartMotion(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    }
                } else {
                    scriptStart(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    if (gFieldMap.objects[i].state.bit.split) {
                        scriptStart(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    }
                }
            }
        }
        gFieldFadedOut = 1;
        variableSet(0x32, gBattleResult);
        gFieldStateSaved = 0;
        fieldSoundsRestart();
        scriptRunAtOnce(2);
        gSongNumber = gSongBefore;
        if (gSongBefore == -1) {
            gSongNumber = 0xFF;
        } else {
            gSongFadesIn = 1;
        }
        gSongInPieces = 1;
        if (!(gBattleFlags & 0x20)) {
            songChangeVolume(gSongNumber, 0, 0, gSongPlaceBefore);
        }
        while (songChangeStep(1)) {
            drawAndVblankWait();
        }
        for (i = 0; i < gFieldMap.nruns; i++) {
            u8 r = gField.colors[gFieldMap.runLayer[i]].r;
            u8 g = gField.colors[gFieldMap.runLayer[i]].g;
            u8 b = gField.colors[gFieldMap.runLayer[i]].b;

            for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1]; j++) {
                gFieldMap.tiles[j].p[0].sprite.r0 = r;
                gFieldMap.tiles[j].p[0].sprite.g0 = g;
                gFieldMap.tiles[j].p[0].sprite.b0 = b;
                gFieldMap.tiles[j].p[1].sprite.r0 = r;
                gFieldMap.tiles[j].p[1].sprite.g0 = g;
                gFieldMap.tiles[j].p[1].sprite.b0 = b;
            }
        }
        gButtonsOffFrames = 0;
    }
}

/* Set the bit for semitransparency of each dot in a part of the VRAM, 64 dots wide. */
void vramStpSet(s32 x, s32 y, s32 h) {
    u32 *dots = (u32 *)memAlloc(h << 7, 1, 2);
    u32 *p;
    s32 i;

    vramStore(x, y, 0x40, h, dots);
    p = dots;
    for (i = 0; i < (h << 5); i += 8) {
        p[0] |= 0x80008000;
        p[1] |= 0x80008000;
        p[2] |= 0x80008000;
        p[3] |= 0x80008000;
        p[4] |= 0x80008000;
        p[5] |= 0x80008000;
        p[6] |= 0x80008000;
        p[7] |= 0x80008000;
        p += 8;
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
    MATRIX m;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 p, flag, i;

    if (gScreenCopies2[n].stp) {
        addPrim(ot, &gScreenCopies2[n].stpOff[gBufferIndex]);
    }
    gCopyOffsets[gBufferIndex][0] = gLayerScroll[0] + gBufferIndex * 320;
    gCopyOffsets[gBufferIndex][1] = gLayerScroll[1];
    SetDrawOffset(&gScreenCopies2[n].offset2[gBufferIndex], gCopyOffsets[gBufferIndex]);
    addPrim(ot, &gScreenCopies2[n].offset2[gBufferIndex]);
    SetGeomScreen(0x200);
    RotMatrix_gte(&gScreenCopies2[n].rot, &m);
    m.t[0] = gScreenCopies2[n].x;
    m.t[1] = gScreenCopies2[n].y;
    m.t[2] = gScreenCopies2[n].z;
    ScaleMatrix(&m, &gScreenCopies2[n].scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&gScreenCopies2[n].corners[i][0], &gScreenCopies2[n].corners[i][1], &gScreenCopies2[n].corners[i][2], &gScreenCopies2[n].corners[i][3], (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x0, (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x1, (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x2, (s32 *)&gScreenCopies2[n].strips[i][gBufferIndex].x3, &p, &flag);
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
    MATRIX m;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 p, flag, i;

    if (gScreenCopies[n].stp) {
        addPrim(ot, &gScreenCopies[n].stpOff[gBufferIndex]);
    }
    gCopy2Offsets[gBufferIndex][0] = gLayerScroll[0] + gBufferIndex * 320;
    gCopy2Offsets[gBufferIndex][1] = gLayerScroll[1];
    SetDrawOffset(&gScreenCopies[n].offset2[gBufferIndex], gCopy2Offsets[gBufferIndex]);
    addPrim(ot, &gScreenCopies[n].offset2[gBufferIndex]);
    SetGeomScreen(0x200);
    RotMatrix_gte(&gScreenCopies[n].rot, &m);
    m.t[0] = gScreenCopies[n].x;
    m.t[1] = gScreenCopies[n].y;
    m.t[2] = gScreenCopies[n].z;
    ScaleMatrix(&m, &gScreenCopies[n].scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&gScreenCopies[n].corners[i][0], &gScreenCopies[n].corners[i][1], &gScreenCopies[n].corners[i][2], &gScreenCopies[n].corners[i][3], (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x0, (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x1, (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x2, (s32 *)&gScreenCopies[n].strips[i][gBufferIndex].x3, &p, &flag);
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

/* These four do nothing, and nobody calls them. */
void filmEmpty1(void) {
}

void filmEmpty2(void) {
}

void filmEmpty3(void) {
}

void filmEmpty4(void) {
}

/* If the disc has stopped and the movie is not at its end, go on reading. */
void filmKeepReading(void) {
    if (gMovieStream.reading == 0 && CdSync(1, 0) == 2 && gMovieStream.sector < gMovieStream.last) {
        filmReadStart();
    }
}

/* Show lines of the picture that scrolls; the first 60 of the screen stay free. */
void filmScrollDraw(RECT *rect, u8 *dots) {
    s32 y, h;

    y = rect->y;
    if (y < 0x3C) {
        h = (u16)rect->h;
        rect->y = 0x3C;
        h = h - 0x3C;
        h = h + y;
        rect->h = h;
        dots += (0x3C - y) * (0xD8 * 2);
        if ((s16)h <= 0) {
            return;
        }
    }
    rect->y = rect->y - 0x3C;
    LoadImage2(rect, dots);
}

/* In every vertical blank while a movie runs: show the new picture, scroll the picture next to it (movies of kind 3 and 4),
 * give the SPU the next part of the sound, and see that the disc is read. */
void filmVblank(void) {
    s32 i, right;

    if (gFilmVblankRuns == 0) {
        gFilmVblankRuns = 1;
        gFilmFrames++;
        if (gFilmPictureNew != 0) {
            screenBufferSwap();
            if (gFilmSpeed == 2) {
                gDrawBuffers[gBufferIndex].disp.screen.h = 0xD0;
            }
            gDrawBuffers[gBufferIndex].disp.isrgb24 = gFilmShows24Bit & 1;
            gDrawBuffers[gBufferIndex].disp.disp.x = ((gBufferIndex + 1) & 1) * 480;
            PutDispEnv(&gDrawBuffer->disp);
            gFilmPictureNew = 0;
        }
        if (gFilmSpeed == 2) {
            GetDispEnv(&gFilmDispEnv);
            right = gFilmDispEnv.disp.x != 0;
            if (gFilmWaitsForLines == 0) {
                while (IsIdleGPU(1) == -1) {
                }
                if (gFilmTopLine != 0x110) {
                    gFilmScroll1.x = right * 480;
                    gFilmScroll1.w = 0xD8;
                    gFilmScroll1.y = 0x110 - gFilmTopLine;
                    gFilmScroll1.h = gFilmTopLine;
                    filmScrollDraw(&gFilmScroll1, gFilmScrollDots);
                }
                gFilmScroll2.x = right * 480;
                gFilmScroll2.y = 0;
                gFilmScroll2.w = 0xD8;
                gFilmScroll2.h = 0x110 - gFilmTopLine;
                filmScrollDraw(&gFilmScroll2, gFilmScrollDots + gFilmTopLine * (0xD8 * 2));
            }
            if (gFilmWaitsForLines != 0) {
                if (gFilmLinesWaiting >= 5) {
                    gFilmWaitsForLines = 0;
                }
            } else if (gFilmLinesWaiting == 0) {
                gFilmWaitsForLines = 1;
            }
            if ((gFilmFrames & 1) && gFilmWaitsForLines == 0) {
                gFilmLinesWaiting--;
                gFilmTopLine++;
                gFilmLines++;
                if (gFilmTopLine >= 0x110) {
                    gFilmTopLine = 0;
                }
            }
        }
        if (gSoundStream.frame * gFilmSpeed >= (u32)gFilmLast) {
            streamStop();
        } else if (gFilmSoundCount - gSoundStream.frame <= 0) {
            gFilmSoundWaits = 1;
        } else if ((u32)(gFilmSoundCount - gSoundStream.frame) >= 5) {
            gFilmSoundWaits = 0;
        }
        if (gFilmSoundWaits == 0) {
            for (i = 0; i < 8; i++) {
                if (gFilmSoundThere[gFilmSoundNext] != 0) {
                    streamPartLoaded();
                    gFilmSoundThere[gFilmSoundNext] = 0;
                    gFilmSoundNext++;
                    if (gFilmSoundNext >= 8) {
                        gFilmSoundNext = 0;
                    }
                    break;
                }
            }
        }
        gFilmVblankRuns = 0;
    }
    if (gFilmOnDevPc != 0) {
        func_8031A5D8();
    } else if (gFilmNoRestart == 0) {
        for (i = 0; i < 8; i++) {
            filmKeepReading();
        }
    }
}

/* Four pictures are there. */
s32 filmPicturesReady(void) {
    return gFilmBuffers[4].state == 2;
}

/* Stop the disc. */
void filmDiscStop(void) {
    CdSyncCallback(0);
    CdReadyCallback(0);
    CdFlush();
    CdControl(9, 0, 0);
}

/* The MDEC has finished a strip: copy it to the VRAM and take the next one. */
void filmStripDone(void) {
    MovieDecoder *decoder;
    RECT r;

    if (gFilmOnDevPc == 0 && gFilmSectorWaits != 0) {
        filmSectorArrived(0xFF, 0);
        gFilmSectorWaits = 0;
    }
    if (gFilmSpeed == 2) {
        r.x = gMovieDecoder.slice.x + 0xE4;
        r.y = gMovieDecoder.slice.y + 0x50;
        r.w = gMovieDecoder.slice.w;
        r.h = gMovieDecoder.slice.h;
        LoadImage(&r, gMovieDecoder.strip[gMovieDecoder.stripNow]);
    } else {
        LoadImage(&gMovieDecoder.slice, gMovieDecoder.strip[gMovieDecoder.stripNow]);
    }
    decoder = &gMovieDecoder;
    decoder->slice.x += decoder->slice.w;
    decoder->stripNow = 1 - decoder->stripNow;
    if (decoder->slice.x >= decoder->rect[decoder->codesNow].w) {
        gFilmDecodes = 0;
    } else {
        DecDCTout(decoder->strip[decoder->stripNow], (decoder->slice.w * decoder->slice.h) / 2);
    }
}

/* Free the memory of the stream. */
void filmMemFree(void) {
    memFree(gFilmMemory);
    gFilmMemory = 0;
    if (gFilmSoundBuffer != 0) {
        memFree(gFilmSoundBuffer);
    }
}

/* Memory for 8 pictures and 8 parts of the sound. */
void filmMemMake(void) {
    s32 i;
    u8 *p;

    gFilmSoundBuffer = 0;
    gFilmDecodeNext = 0;
    gFilmReadNow = 0;
    gFilmSoundRead = 0;
    gFilmSoundNext = 0;
    gFilmSoundCount = 0;
    gFilmUnused66F0 = 0;
    gFilmUnused66C0 = 0;
    gFilmPictureNew = 0;
    gFilmUnused6680 = 0;
    gFilmSoundBuffer = memAlloc(0x8000, 0, 2);
    streamStart(gFilmSoundBuffer, 0x8000);
    gSoundStream.frame = 0;
    p = memTake(0x20000, 0);
    gFilmMemory = p;
    for (i = 0; i < 8; i++) {
        gFilmSoundThere[i] = 0;
        gFilmBuffers[i].data = (MovieHeader *)p;
        p += 0x4000;
        gFilmBuffers[i].sector = 0;
        gFilmBuffers[i].last = 0xFF;
        gFilmBuffers[i].unused2 = 0;
        gFilmBuffers[i].state = 0;
        gFilmBuffers[i].unused6 = 0;
    }
}

/* Set up the film player. */
void filmInit(void) {
    RECT r;
    s32 i, *dots;

    if (filesFromDisc() != 0) {
        gFilmOnDevPc = 0;
    } else {
        gFilmOnDevPc = 1;
    }
    DecDCToutCallback(0);
    DecDCTReset(0);
    gVlcTable = memAlloc(0x11000, 0, 2);
    DecDCTvlcBuild(gVlcTable);
    gMovieDecoder.codes[0] = memTake(0x14000, 0);
    gMovieDecoder.codes[1] = memTake(0x14000, 0);
    gMovieDecoder.codesNow = 0;
    gMovieDecoder.strip[0] = memTake(0x3000, 0);
    gMovieDecoder.strip[1] = memTake(0x3000, 0);
    gMovieDecoder.stripNow = 0;
    if (gFilmSpeed == 2) {
        dots = (s32 *)(gFilmScrollDots = memTake(0x1CB00, 0));
        for (i = 0x72BF; i >= 0; i--) {
            *dots++ = 0;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x3C0;
        r.h = 0xE0;
        ClearImage(&r, 0, 0, 0);
    }
    gFilmLinesWaiting = 0;
    gFilmLineRead = 0;
    gFilmTopLine = 0;
    gFilmWaitsForLines = 1;
    filmMemMake();
    gMovieStream.dest = 0;
    gMovieStream.mode = 0;
    gMovieStream.reading = 0;
    gMovieStream.sector = 0;
    gFilmSoundWaits = 0;
    gFilmSoundPauses = 0;
    gFilmSectorWaits = 0;
    gFilmUnused6790 = 0;
}

/* Set where the pictures go in the VRAM, from the next one on. */
void filmSetPlaces(s32 mode, s32 x0, s32 y0, s32 x1, s32 y1) {
    gFilmPlacesWanted = 1;
    gFilmIs24Bit = mode;
    gFilmX0 = x0;
    gFilmY0 = y0;
    gFilmX1 = x1;
    gFilmY1 = y1;
}

/* The picture has been used; its place is free again. */
void filmPictureUsed(void) {
    gFilmBuffers[gFilmDecodeNext].sector = 0;
    gFilmBuffers[gFilmDecodeNext].last = 0xFF;
    gFilmBuffers[gFilmDecodeNext].unused2 = 0;
    gFilmBuffers[gFilmDecodeNext].state = 0;
    gFilmDecodeNext ++;
    if ((u32)gFilmDecodeNext >= 8U) {
        gFilmDecodeNext = 0;
    }
}

/* The same. */
void filmPictureUsed2(void) {
    filmPictureUsed();
}

/* The disc has read a sector (CdReadyCallback): put it where it belongs. */
void filmSectorArrived(s32 status, u8 *result) {
    u8 loc[0xC];

    if (D_1F801098 & 0x1000000) {
        gFilmSectorWaits = 1;
        return;
    }
    if ((CdReady(1, result) & 0xFF) == 1 && gMovieStream.reading != 0) {
        CdGetSector(loc, 3);
        if (CdPosToInt(loc) != gMovieStream.sector) {
            gMovieStream.reading = 0;
        }
        if (gMovieStream.reading != 0) {
            gMovieStream.sector++;
            CdGetSector(&gFilmSector, 2);
            if (gDiscNumber == 2) {
                if (!(gFilmSector.type & 0x100)) {
                    gMovieStream.sector--;
                    gMovieStream.reading = 0;
                    goto next;
                }
            } else if (gFilmSector.type & 0x100) {
                gMovieStream.sector--;
                gMovieStream.reading = 0;
                goto next;
            }
            {
                switch (gFilmSector.type) {
                case 0:
                case 0x100:
                    CdGetSector(gFilmSoundBuffer + (gFilmSoundRead * 0x1000 + 8), 0x1FE);
                    break;
                case 1:
                case 0x101:
                    CdGetSector(gFilmSoundBuffer + (gFilmSoundRead * 0x1000 + 0x808), 0x1FE);
                    gFilmSoundThere[gFilmSoundRead] = 1;
                    gFilmSoundRead++;
                    if (gFilmSoundRead >= 8) {
                        gFilmSoundRead = 0;
                    }
                    gFilmSoundCount++;
                    if (gFilmSoundThere[gFilmSoundRead] != 0 || gFilmSoundRead == gStreamPart) {
                        filmDiscStop();
                        gMovieStream.reading = 0;
                        return;
                    }
                    break;
                case 3:
                case 0x103:
                    gFilmSectors++;
                    CdGetSector(gFilmScrollDots + gFilmLineRead * (0xD8 * 2), 6);
                    if (gFilmScrolls) {
                        CdGetSector(gFilmScrollDots + gFilmLineRead * (0xD8 * 2), 0x6C);
                    }
                    CdGetSector(gFilmScrollDots + gFilmLineRead * (0xD8 * 2), 0x6C);
                    gFilmLinesWaiting++;
                    gFilmLineRead++;
                    if (gFilmLineRead >= 0x110) {
                        gFilmLineRead = 0;
                    }
                    break;
                case 0x8001:
                case 0x8101:
                    if (gFilmSector.sector.h == 0) {
                        CdGetSector(gMovieStream.dest + 8, 0x1FE);
                        gMovieStream.dest += 0x800;
                    } else {
                        CdGetSector(gMovieStream.dest, 6);
                        CdGetSector(gMovieStream.dest, 0x1F8);
                        gMovieStream.dest += 0x7E0;
                    }
                    gFilmBuffers[gFilmReadNow].sector = gFilmSector.sector.b;
                    gFilmBuffers[gFilmReadNow].last = gFilmSector.nsectors - 1;
                    break;
                default:
                    gMovieStream.sector--;
                    gMovieStream.reading = 0;
                    break;
                case 2:
                case 4:
                case 0x102:
                case 0x104:
                    break;
                }
                if (gFilmBuffers[gFilmReadNow].sector == gFilmBuffers[gFilmReadNow].last) {
                    gFilmPicturesRead++;
                    gFilmReadNow; /* FAKE: read once more */
                    gFilmBuffers[gFilmReadNow].state = 2;
                    gFilmReadNow++;
                    if ((u32)gFilmReadNow >= 8) {
                        gFilmReadNow = 0;
                    }
                    gMovieStream.dest = (u8 *)gFilmBuffers[gFilmReadNow].data;
                    if (gFilmBuffers[gFilmReadNow].state != 0) {
                        filmDiscStop();
                        gMovieStream.reading = 0;
                        return;
                    }
                }
            }
        }
    } else {
        gMovieStream.reading = 0;
    }
next:
    if (gMovieStream.reading == 0) {
        filmReadStart();
    }
    if (gMovieStream.sector >= gMovieStream.last) {
        filmDiscStop();
    }
}

/* Seek to the stream and start reading; returns 1 on success. */
s32 filmReadStart(void) {
    u8 param[8];
    u8 loc[4];
    s32 mode;

    gMovieStream.reading = 0;
    CdSyncCallback(0);
    CdReadyCallback(0);
    mode = gMovieStream.mode;
    param[0] = mode;
    if ((mode & 0xFF) != CdMode()) {
        if (CdControl(0xE, param, 0) == 0) {
            return 0;
        }
    }
    CdFlush();
    CdIntToPos(gMovieStream.sector, loc);
    if (CdControl(2, loc, 0) == 0) {
        return 0;
    }
    CdReadyCallback(filmSectorArrived);
    CdControlF(6, 0);
    gMovieStream.reading = 1;
    return 1;
}

/* Start a movie from the disc, or from the PC of a developer. */
void filmStart(s32 file, s32 first, u16 w1C, u16 last, s32 a5, u16 kind, s32 mode, u16 h26, u16 x0, u16 y0, u16 x1, u16 y1, s32 volume) {
    u8 param[8];
    s16 v;

    gFilmOldDirectory = fileGetDirectory();
    gMovieDecoder.codesNow = 0;
    gFilmWidth = 0;
    gFilmHeight = 0;
    gFilmFrame = 0;
    gFilmPlacesWanted = 0;
    gFilmPlacesNew = 0;
    gFilmDecodes = 0;
    gFilmFadesOut = 0;
    gFilmFrames = 0;
    gFilmLines = 0;
    gFilmSectors = 0;
    gFilmSoundOffset = w1C;
    gFilmLast = last;
    gFilmPicturesRead = first;
    filmSetPlaces(mode, x0, y0, x1, y1);
    gFilmNoRestart = 0;
    fileSetDirectory(gFilmOldDirectory);
    gMovieStream.mode = 0xA0;
    gMovieStream.dest = (u8 *)gFilmBuffers[gFilmReadNow].data;
    gMovieStream.reading = 0;
    gMovieStream.sector = fileSector(file) + first * 10;
    gMovieStream.frame = first;
    gMovieStream.first = fileSector(file);
    gMovieStream.last = gMovieStream.sector + last * 10;
    gFilmSoundCount = gMovieStream.frame;
    gSoundStream.frame = gFilmSoundCount;
    v = volume;
    if (*(volatile u8 *)&gFilmOnDevPc == 0) {
        CdSyncCallback(0);
        CdReadyCallback(0);
        gFilmVblankRuns = 1;
        while (CdControlB(9, 0, 0) == 0) {
        }
        while (CdControlB(0xE, param, 0) == 0) {
        }
        VSync(3);
        while (filmReadStart() == 0) {
        }
        if (gFilmSoundOffset + gMovieStream.frame == 1) {
            streamVolume(v);
        } else {
            streamVolume(0);
            streamFade(0x28, v);
        }
        VSync(0);
        vblankCallAdd(gFilmVblankCall);
        DecDCToutCallback(filmStripDone);
        DecDCTvlcSize(0);
        while (filmPicturesReady() == 0) {
        }
        gFilmVblankRuns = 0;
    } else {
        gPcFile = PCopen(fileNameOnPc(file), 0, 0);
        PClseek(gPcFile, first * 10 * 2048, 0);
        gMovieStream.reading = 1;
        DecDCToutCallback(filmStripDone);
        DecDCTvlcSize(0);
        VSync(0);
        gFilmVblankRuns = 0;
        if (gFilmSoundOffset + gMovieStream.frame == 1) {
            do { /* FAKE: steers register allocation */
                do {
                    do {
                        streamVolume((s16)volume);
                    } while (0);
                } while (0);
            } while (0);
        } else {
            streamVolume(0);
            streamFade(0x28, (s16)volume);
        }
        vblankCallAdd(gFilmVblankCall);
    }
again:
    while ((gFilmPicture = (s32)filmPictureNext(gFilmLast, &gFilmHeader)) == 0) {
    }
    if (DecDCTvlc((void *)gFilmPicture, gMovieDecoder.codes[gMovieDecoder.codesNow], gVlcTable) == -1) {
        filmPictureUsed2();
        goto again;
    }
    filmPictureUsed2();
}

/* Show the next picture: decode the one that is prepared and prepare the one after it. */
void filmPictureShow(void) {
    s32 t;
    u32 *d;

    if (gFilmPlacesNew != 0) {
        gMovieDecoder.rect[0] = gMovieDecoder.newRect[0];
        gMovieDecoder.rect[1] = gMovieDecoder.newRect[1];
        *(RectWords *)&gMovieDecoder.slice = *(RectWords *)&gMovieDecoder.newSlice;
        gFilmPlacesNew = 0;
        gFilmDecodes24Bit = gFilmIs24Bit;
    }
    gMovieDecoder.slice.x = gMovieDecoder.rect[gMovieDecoder.codesNow].x;
    gMovieDecoder.slice.y = gMovieDecoder.rect[gMovieDecoder.codesNow].y;
    gFilmDecodes = 1;
    DecDCTin(gMovieDecoder.codes[gMovieDecoder.codesNow], gFilmDecodes24Bit);
    DecDCTout(gMovieDecoder.strip[gMovieDecoder.stripNow], (gMovieDecoder.slice.w * gMovieDecoder.slice.h) / 2);
top:
    while (d = &gFilmPicture, (*d = (s32)filmPictureNext(gFilmLast, &gFilmHeader)) == 0) {
        gFilmNoRestart = 1;
        filmKeepReading();
        filmKeepReading();
        gFilmNoRestart = 0;
        if (gFilmPicturesRead >= gFilmLast) {
            goto out;
        }
    }
    if (DecDCTvlc((void *)gFilmPicture, gMovieDecoder.codes[1 - gMovieDecoder.codesNow], gVlcTable) == -1) {
        filmPictureUsed2();
        goto top;
    }
    filmPictureUsed2();
out:
    t = VSync(-1) + 60;
    while (gFilmDecodes != 0) {
        if (t < VSync(-1)) {
            DecDCTReset(1);
            gFilmDecodes = 0;
            break;
        }
        gFilmNoRestart = 1;
        filmKeepReading();
        gFilmNoRestart = 0;
    }
    gMovieDecoder.codesNow = 1 - gMovieDecoder.codesNow;
    gFilmShows24Bit = gFilmDecodes24Bit;
    gFilmFrame = gFilmPicturesRead;
}

/* Find the next picture. 0: here it is, 1: there is none yet. Pictures that come too late for the sound are left out. */
s32 filmPictureFind(void **data, MovieHeader **header) {
    MovieHeader *now;
    u32 heard, frame;

    gFilmNoRestart = 1;
    filmKeepReading();
    gFilmNoRestart = 0;
    if (gFilmBuffers[gFilmDecodeNext].state == 2) {
        *header = gFilmBuffers[gFilmDecodeNext].data;
        *data = gFilmBuffers[gFilmDecodeNext].data + 1;
        now = gFilmBuffers[gFilmDecodeNext].data;
        if (gSoundStream.frame * gFilmSpeed >= (u32)gFilmLast - 5 && gFilmFadesOut == 0) {
            gFilmFadesOut = 1;
            streamFade(0x14, 0);
        }
        frame = now->frame;
        if (frame + 1 >= gSoundStream.frame) {
            return 0;
        }
        heard = gSoundStream.frame - 1;
        if ((s32)(heard - frame) < 3) {
            return 0;
        }
        filmPictureUsed();
    one:
        return 1;
    }
    if (!(CdStatus() & 0x10)) {
        goto one;
    }
    gSoundStream.frame = gFilmSoundCount;
    gFilmSoundWaits = 1;
    gMovieStream.reading = 0;
    CdControlF(1, 0);
    {
        register s32 r __asm__("$2") = 1; /* FAKE: keeps this return apart from the one above */
        __asm__("" : : "r"(r));
        return r;
    }
}

/* All parts of the sound are full. */
s32 filmSoundReady(void) {
    return gFilmSoundThere[gFilmSoundRead] != 0;
}

/* The next picture, 0: none yet. Sets the places in the VRAM when they or its size change. */
void *filmPictureNext(s32 last, MovieHeader **header) {
    void *data;
    MovieHeader *now;
    s32 none, x0, x1, width;

    if (gFilmSoundWaits == 1) {
        if (gFilmSoundPauses == 0) {
            soundPause(3);
            gFilmSoundPauses = 1;
        }
    } else if (gFilmSoundPauses == 1) {
        soundResume(3);
        gFilmSoundPauses = 0;
    }
    if (gFilmOnDevPc) {
        none = func_8031A4DC(&data, &now);
    } else {
        none = filmPictureFind(&data, &now);
    }
    if (none != 0) {
        return 0;
    }
    if (gFilmPicturesRead >= last) {
        return 0;
    }
    if (gFilmWidth != now->width || gFilmHeight != now->height || gFilmPlacesWanted == 1) {
        gFilmWidth = now->width;
        gFilmHeight = now->height;
        if (gFilmIs24Bit & 1) {
            gMovieDecoder.newSlice.w = 0x18;
            x0 = (gFilmX0 * 3) / 2;
            gMovieDecoder.newRect[0].x = x0;
            x1 = (gFilmX1 * 3) / 2;
            width = (gFilmWidth * 3) / 2;
            gMovieDecoder.newRect[1].x = x1;
            gMovieDecoder.newRect[0].w = x0 + width;
            gMovieDecoder.newRect[1].w = x1 + width;
        } else {
            if (gMovieIs24Bit) {
                gMovieDecoder.newRect[0].x = (gFilmX0 * 3) / 2;
                gMovieDecoder.newRect[1].x = (gFilmX1 * 3) / 2;
            } else {
                gMovieDecoder.newRect[0].x = gFilmX0;
                gMovieDecoder.newRect[1].x = gFilmX1;
            }
            gMovieDecoder.newSlice.w = 0x10;
            gMovieDecoder.newRect[0].w = gMovieDecoder.newRect[0].x + gFilmWidth;
            gMovieDecoder.newRect[1].w = gMovieDecoder.newRect[1].x + gFilmWidth;
        }
        gFilmPlacesNew = 1;
        gFilmPlacesWanted = 0;
        gMovieDecoder.newRect[0].y = gFilmY0;
        gMovieDecoder.newRect[1].y = gFilmY1;
        gMovieDecoder.newRect[0].h = gFilmY0 + gFilmHeight;
        gMovieDecoder.newRect[1].h = gFilmY1 + gFilmHeight;
        gMovieDecoder.newSlice.h = gFilmHeight;
    }
    *header = now;
    return data;
}

/* Stop the movie. */
void filmStop(void) {
    VSync(0);
    vblankCallRemove(gFilmVblankCall);
    VSync(0);
    DecDCToutCallback(0);
    DecDCTReset(0);
    VSync(0);
    if (gFilmOnDevPc == 0) {
        filmDiscStop();
    } else {
        PCclose(gPcFile);
    }
}

/* Stop the movie and free its memory. */
void filmEnd(void) {
    filmStop();
    DrawSync(0);
    VSync(0);
    streamStop();
    memFree(gMovieDecoder.codes[0]);
    memFree(gMovieDecoder.codes[1]);
    memFree(gMovieDecoder.strip[0]);
    memFree(gMovieDecoder.strip[1]);
    memFree(gVlcTable);
    filmMemFree();
    if (gFilmSpeed == 2) {
        memFree(gFilmScrollDots);
    }
    gMovieDecoder.codes[1] = 0;
    gMovieDecoder.codes[0] = 0;
}

/* Run a menu that is a program of its own: 0 to 4: the menu, 0x10: a name, 0x20 to 0x22: the shops and the smith.
 * file4 and file5: resources with those numbers; both are unpacked and freed here. For developers: held L1 gives items, L2 all pictures for the windows, Cross an element. */
s32 menuProgramRun(u32 mode, void *file4, void *file5) {
    RECT r;
    s32 i, old;
    s32 *heap;

    gProgramKind = 2;
    old = gRepeatMask;
    gRepeatMask = 2;
    gSaveForbidden = 0;
    gMenuResult = 0;
    if (gDevMachine | gDevEndlessElements) {
        if (PAD.held & 4) {
            for (i = 0; i < 0x100; i++) {
                gSave.items[i] = i + 1;
                gSave.itemCounts[i] = rand() % 100;
            }
        }
        if (PAD.held & 1) {
            gSave.windowPictures = 0xFFFF;
        }
        if (PAD.held & 0x40) {
            elementAddOne(0x72);
        }
    }
    switch (mode) {
    case 1:
        if (!(gDevMachine | gDevEndlessElements)) {
            gSaveForbidden = 1;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 0x10:
    case 0x20:
    case 0x21:
    case 0x22:
        break;
    }
    fileOpen(file4);
    fileUseAll(file4);
    fileClose(file4);
    memFree(file4);
    if (gSave.party[0] == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x240, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2(&r, 0, 0x1C0);
    } else if (gSave.party[1] == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x280, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2(&r, 0, 0x1C1);
    }
    fileOpen(file5);
    fileUseAll(file5);
    __asm__(".section .rodata\n.word 0\n.section .text"); /* FAKE: pads the first jump table to 8 bytes */
    fileMakeAll(file5);
    heap = tasksPutAway(0);
    instructionCacheClear();
    VSync(0);
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x30:
        SetDispMask(0);
        menuMain(mode);
        break;
    case 0x10:
        nameEntry(gNameEntryWho);
        break;
    case 0x20:
        shopMain(gShopNumber);
        break;
    case 0x21:
        traderMain(gShopNumber);
        break;
    case 0x22:
        smithMain(gShopNumber);
        break;
    }
    ResetGraph(1);
    tasksBringBack(heap);
    fileClose(file5);
    memFree(file5);
    gRepeatMask = old;
    gProgramKind = 0;
    return gMenuResult;
}

/* The column of a list that is drawn next is the active one ... */
void columnActive(void) {
    gColumnIsActive = 1;
}

/* ... or not: then it is half as bright (gColumnIsActive). */
void columnInactive(void) {
    gColumnIsActive = 0;
}

/* Use the saved settings; load: also the picture for the windows. */
void settingsUse(s32 load) {
    s32 settings = gSaveSettings;
    void *image;

    gRunSettings = 0;
    if (settings & 0x200) {
        gRunSettings = 1;
    }
    if (settings & 0x800) {
        gRunSettings |= 2;
    }
    if (settings & 0x400) {
        controllerSetVibration(1);
    } else {
        controllerSetVibration(0);
    }
    if (gSaveSettings & 4) {
        soundSetMono(1);
    } else {
        soundSetMono(0);
    }
    if (gSaveSettings & 0x100) {
        gButtonsStandard = 0;
    } else {
        gButtonsStandard = 1;
    }
    if (!((u32)gSave.settings & 8)) {
        gWindowFrame = 0;
    }
    if (load) {
        fileSetDirectory(5);
        image = memAlloc(fileSize(gWindowFrame + 0x725), 0, 6);
        fileLoad(gWindowFrame + 0x725, image, 0);
        filesWait(0);
        timToVram(image, 0x100, 0x1FD, 0x380, 0);
        memFree(image);
    }
    gSave.story[0x22] = gWindowFrame;
}

/* Start a list of `count` lines whose textures begin at `first`. */
void lineListStart(s32 first, u16 count) {
    s32 i;

    gListLines.count = count;
    for (i = 0; i < gListLines.count; i++) {
        gListLines.place[i] = first + i;
        gListLines.zeros[i] = 0;
    }
}

/* Set the texture of one line. */
void lineListSet(s32 count, s32 n, s32 place) {
    gListLines.count = count;
    gListLines.place[n] = place;
    gListLines.zeros[n] = 0;
}

/* The list goes down one line: the first texture is free and gets the new last line. */
void lineListDown(void) {
    u16 place = gListLines.place[0];
    u16 h2A = gListLines.zeros[0];
    s32 i;

    for (i = 0; i < gListLines.count - 1; i++) {
        gListLines.place[i] = gListLines.place[i + 1];
        gListLines.zeros[i] = gListLines.zeros[i + 1];
    }
    gListLines.place[gListLines.count - 1] = place;
    gListLines.zeros[gListLines.count - 1] = h2A;
    gListLines.change = 2;
    gListLines.next = gListLines.count - 1;
}

/* The list goes up one line: the last texture gets the new first line. */
void lineListUp(void) {
    s32 i, j;
    u16 place, h2A;

    j = gListLines.count - 1;
    place = gListLines.place[j];
    h2A = gListLines.zeros[j];
    i = j;
    while (i > 0) {
        gListLines.place[i] = gListLines.place[i - 1];
        gListLines.zeros[i] = gListLines.zeros[i - 1];
        j = i - 1;
        i = j;
    }
    gListLines.place[0] = place;
    gListLines.zeros[0] = h2A;
    gListLines.change = 1;
    gListLines.next = 0;
}

/* All lines have to be made again. */
void lineListAllNew(void) {
    gListLines.change = 3;
    gListLines.next = 0;
}

/* What changed. */
s32 lineListChange(void) {
    return gListLines.change;
}

/* The texture of a line. */
u16 lineListPlace(s32 n) {
    return gListLines.place[n];
}

/* Always 0. */
u16 lineListZero(s32 n) {
    return gListLines.zeros[n];
}

/* Go on to the next line that has to be made; 0: that was the last one. */
s32 lineListNext(u8 *unused) {
    s32 change = gListLines.change;

    switch (change) {
    case 0:
        return 0;
    case 1:
    case 2:
        gListLines.change = 0;
        break;
    case 3:
        if (gListLines.next < gListLines.count) {
            gListLines.change = change;
        } else {
            gListLines.change = 0;
        }
        break;
    }
    lineListPlace(gListLines.next);
    gListLines.next++;
    return gListLines.change;
}

/* The same again, for the shops. */
s32 lineListNextShop(u8 *unused) {
    s32 change = gListLines.change;

    switch (change) {
    case 0:
        return 0;
    case 1:
    case 2:
        gListLines.change = 0;
        break;
    case 3:
        if (gListLines.next < gListLines.count) {
            gListLines.change = change;
        } else {
            gListLines.change = 0;
        }
        break;
    }
    lineListPlace(gListLines.next);
    gListLines.next++;
    return gListLines.change;
}

/* Copy a TIM to the VRAM. x and y, and clutX and clutY: another place than the one in the file, if they are not 0. */
void timToVram(void *tim, s32 clutX, s32 clutY, s32 x, s32 y) {
    RECT r;
    s32 *p = (s32 *)tim + 2;

    if (((s32 *)tim)[1] & 8) {
        p = (s32 *)((u8 *)p + ((s32 *)tim)[2]);
        r = *(RECT *)((s32 *)tim + 3);
        if (clutX | clutY) {
            r.x = clutX;
            r.y = clutY;
        }
        LoadImage(&r, (s32 *)tim + 5);
        DrawSync(0);
    }
    clutX = (s32)p; /* FAKE: only steers register allocation */
    r = *(RECT *)((s32 *)clutX + 1);
    if (x | y) {
        r.x = x;
        r.y = y;
    }
    LoadImage(&r, (s32 *)clutX + 3);
    DrawSync(0);
}

/* Empty the list of texts. */
void textQueueClear(void) {
    gTextQueue.done = 0;
    gTextQueue.count = 0;
    gTextQueueDelay = 2;
}

/* Add a text. */
void textQueueAdd(char *text, s32 h) {
    s32 i = gTextQueue.count;

    gTextQueue.texts[i] = text;
    gTextQueue.h[i] = h;
    gTextQueue.count++;
}

/* Text n is done. */
s32 textQueueIsDone(s32 n) {
    return n < gTextQueue.done;
}

/* All texts are done. */
s32 textQueueAllDone(void) {
    return gTextQueue.done >= gTextQueue.count;
}

/* Do one text (this version does nothing with it). */
s32 textQueueStep(void) {
    if (gTextQueueDelay != 0) {
        gTextQueueDelay--;
        return 0;
    }
    if (gTextQueue.done >= gTextQueue.count) {
        return 1;
    }
    gTextQueue.busy[gTextQueue.done] = 0;
    gTextQueue.done++;
    return 0;
}

/* Text n is done. */
s32 textQueueIsDone2(s32 a, s32 b, s32 n) {
    return textQueueIsDone(n) != 0;
}

/* The same as textQueueStep without the wait at the start. */
s32 textQueueStepNoWait(void) {
    if (gTextQueue.done >= gTextQueue.count) {
        return 1;
    }
    gTextQueue.busy[gTextQueue.done] = 0;
    gTextQueue.done++;
    return 0;
}

/* The same. */
s32 textQueueIsDone3(s32 a, s32 b, s32 n) {
    return textQueueIsDone(n) != 0;
}

/* The character is there: has joined and has not left. */
s32 charIsAvailable(s32 character) {
    if (character < 0x20) {
        return ((u32)gSave.recruited[0] & ~(u32)gSave.gone[0]) & (1 << character);
    }
    return ((u32)gSave.recruited[1] & ~(u32)gSave.gone[1]) & (1 << (character - 0x20));
}

/* How often element n of the grid can still be used. */
s32 gridUsesGet(s32 character, s32 n) {
    u8 both = gSave.gridUses[character * 24 + n / 2];

    if (!(n & 1)) {
        return both & 0xF;
    }
    return both >> 4;
}

/* Set that. */
void gridUsesSet(s32 character, s32 n, s32 v) {
    s32 bits;

    if (n & 1) {
        bits = v << 4;
        v = 0xF;
    } else {
        bits = v & 0xF;
        v = 0xF0;
    }
    gSave.gridUses[character * 24 + n / 2] = (gSave.gridUses[character * 24 + n / 2] & v) | bits;
}

/* Fill up the elements in the grid of a member that are used up when they are used, from those that are left.
 * It cannot work: 0xC000 and 0xC0 should be 0x3FFF, n * member is no place, and full is 10 here but the array has 4 bits for each. */
s32 gridRefill(s32 member, Element *elements) {
    s32 n = 0;
    s32 level, j, character;
    u16 *grid, *open, element;

    character = gSave.party[member];
    grid = gSave.chars[character].grid;
    open = gSave.chars[character].gridOpen;
    for (level = 0; level < 8; level++) {
        for (j = 0; j < 11; j++) {
            if ((open[level] >> j) & 1) {
                element = grid[n];
                if (!(element & 0x4000) && ((u32)elements[element & 0xC000].flags & 0x30) == 0x10) {
                    while (gSave.gridUses[n * member] < 10) {
                        if (elementTakeOne(grid[n] & 0xC0) == 0) {
                            break;
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

/* Sort by number, empty places at the end. */
void listSortUp(u16 *ids, u8 *counts, s32 n) {
    s32 i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 a = ids[i];
            u16 b = ids[j];

            if (b < a || a == 0) {
                u8 t;

                ids[i] = b;
                ids[j] = a;
                t = counts[i];
                counts[i] = counts[j];
                counts[j] = t;
            }
        }
    }
}

/* The other way round. */
void listSortDown(u16 *ids, u8 *counts, s32 n) {
    s32 i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 a = ids[i];
            u16 b = ids[j];

            if (a < b || a == 0) {
                u8 t;

                ids[i] = b;
                ids[j] = a;
                t = counts[i];
                counts[i] = counts[j];
                counts[j] = t;
            }
        }
    }
}

/* Take the elements with numbers from `first` to `last` out of the inventory, sorted. Returns how many. */
s32 elementsTakeRange(u16 *ids, u8 *counts, u16 *ids2, u8 *counts2, s32 first, s32 last, s32 down) {
    s32 i, j, n;

    for (n = i = 0; i < 0xC0; i++) {
        s32 id = gSave.elements[i];

        if (id >= first && id <= last) {
            ids2[n] = id;
            counts2[n] = gSave.elementCounts[i];
            n++;
            gSave.elements[i] = 0;
            gSave.elementCounts[i] = 0;
        }
    }
    if (down) {
        listSortDown(ids2, counts2, n);
    } else {
        listSortUp(ids2, counts2, n);
    }
    for (j = i = 0; i < n; i++) {
        ids[j] = ids2[i];
        counts[j++] = counts2[i];
    }
    return j;
}

/* Sort the elements in the inventory.
 * 0: first the color of the character, then the others, then the opposite color, 1: ones that are used up first, 2: by kind. */
s32 elementsSort(s32 mode, s32 character, Element *elements) {
    s32 n = 0;
    s32 i, m, color, opposite, id;
    u16 *ids, *ids2;
    u8 *counts, *counts2;

    color = gSave.chars[character].element & 0xFC;
    switch (color) {
    case 4:
        opposite = 0x40;
        break;
    case 8:
        opposite = 0x10;
        break;
    case 0x10:
        opposite = 8;
        break;
    case 0x20:
        opposite = 0x80;
        break;
    case 0x40:
        opposite = 4;
        break;
    case 0x80:
        opposite = 0x20;
        break;
    }
    ids = memAlloc(0x180, 0, 6);
    counts = memAlloc(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ids[i] = 0;
        counts[i] = 0;
    }
    ids2 = memAlloc(0x180, 0, 6);
    counts2 = memAlloc(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ids2[i] = 0;
        counts2[i] = 0;
    }
    switch (mode) {
    case 0:
        for (i = 0, m = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0) {
                id = gSave.elements[i];
                if (!(elements[id].color & color)) {
                    continue;
                }
                ids2[m] = id;
                counts2[m] = gSave.elementCounts[i];
                m++;
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            }
        }
        listSortUp(ids2, counts2, m);
        n = 0;
        for (i = 0; i < m; i++) {
            ids[n] = ids2[i];
            counts[n] = counts2[i];
            n++;
        }
        for (i = 0, m = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0) {
                id = gSave.elements[i];
                if (!(elements[id].color & opposite)) {
                    continue;
                }
                ids2[m] = id;
                counts2[m] = gSave.elementCounts[i];
                m++;
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            }
        }
        listSortUp(gSave.elements, gSave.elementCounts, 0xC0);
        for (i = 0; i < 0xC0; i++) {
            if (gSave.elements[i] != 0) {
                ids[n] = gSave.elements[i];
                counts[n] = gSave.elementCounts[i];
                n++;
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            }
        }
        for (i = 0; i < m; i++) {
            ids[n] = ids2[i];
            counts[n] = counts2[i];
            n++;
        }
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 49, 9999, 0);
        break;
    case 1:
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 1, 48, 1);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 49, 9999, 0);
        break;
    case 2:
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 128, 128, 0);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 85, 107, 0);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 49, 84, 0);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 1, 48, 1);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 108, 125, 1);
        n += elementsTakeRange(&ids[n], &counts[n], ids2, counts2, 1, 9999, 0);
        break;
    }
    for (i = 0; i < 0xC0; i++) {
        gSave.elements[i] = ids[i];
        gSave.elementCounts[i] = counts[i];
    }
    memFree(ids);
    memFree(counts);
    memFree(ids2);
    memFree(counts2);
    return n;
}

/* List the elements in the inventory. kind 0: only those with bit 0x80, else all, after two empty lines. 0x4000: the character can use it. Returns the length. */
s32 elementListMake(s32 kind, s32 character, ElementUse *use, Element *elements, s16 *list) {
    s32 n = 0;
    s32 mask = 0x80;
    s32 none = -1;
    s32 i;
    u32 bit;

    for (i = 0xBF; i >= 0; i--) {
        list[i] = none;
    }
    if (kind) {
        n += 2;
        list[0] = -1;
        list[1] = -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] != 0) {
            if ((use[gSave.elements[i]].icon & mask) || kind) {
                list[n] = i;
                if (character < 0x20) {
                    bit = use[gSave.elements[i]].users[0] >> character;
                } else {
                    bit = use[gSave.elements[i]].users[1] >> (character - 0x20);
                }
                if (bit & 1) {
                    list[n] = i | 0x4000;
                }
                if (elements[gSave.elements[i]].flags < 0 && elements[gSave.elements[i]].color != gSave.chars[character].element) {
                    list[n] = i;
                }
                n++;
            }
        }
    }
    return n;
}

/* Take one away; 0: there is none. */
s32 elementTakeOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            if (gSave.elementCounts[i] != 0) {
                gSave.elementCounts[i]--;
                found = 1;
                if (gSave.elementCounts[i] == 0) {
                    gSave.elements[i] = 0;
                }
                break;
            }
        }
    }
    return found;
}

/* Add one, up to 99. */
s32 elementAddOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == id) {
            if (gSave.elementCounts[i] < 99) {
                gSave.elementCounts[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0xC0; i++) {
            if (gSave.elements[i] == 0) {
                gSave.elements[i] = id;
                gSave.elementCounts[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* List the elements in one level of the grid of a member, -1: empty place. Returns how many. */
s32 gridLevelList(s32 member, s32 level, s16 *list) {
    s32 n = 0;
    s32 count = 0;
    s32 none = -1;
    s32 i, j;
    u16 *open, *grid;

    open = gSave.chars[gSave.party[member]].gridOpen;
    grid = gSave.chars[gSave.party[member]].grid;
    for (j = 10; j >= 0; j--) {
        list[j] = none;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((open[i] >> j) & 1) {
                if (!(grid[n] & 0x4000) && i == level) {
                    list[j] = grid[n] & 0x3FFF;
                    count++;
                }
                n++;
            }
        }
    }
    return count;
}

/* The number in Character.grid of a place in the grid. */
s32 gridPlaceIndex(s32 member, s32 level, s32 at) {
    u8 *base = (u8 *)&gSave + member;
    u8 *grid, *open;
    u16 *element;
    s32 off = base[0x2DE4] * sizeof(Character);
    s32 n = 0;
    s32 best = n;
    s32 i = n;
    s32 j = 0;
    s32 bits;

    grid = (u8 *)gSave.chars[0].grid + off;
    open = (u8 *)gSave.chars[0].gridOpen + off;
    for (; i < 8; i++) {
        j = 0;
        bits = *(u16 *)open;
        element = (u16 *)(n * 2 + (u32)grid);
        for (; j < 11; j++) {
            if ((bits >> j) & 1) {
                if (!(*element & 0x4000) && i == level && at == j) {
                    best = n;
                }
                element += 1;
                n += 1;
            }
        }
        open += 2;
    }
    return best;
}

/* Put the lines with items below 0x20 at the end of the list. */
void listEmptyLast(s16 *list) {
    s32 n = 0;
    u16 *sorted = memAlloc(0x300, n, 6);
    s32 i;
    u16 none = 0x4000;

    for (i = 0x17F; i >= 0; i--) {
        sorted[i] = none;
    }
    n++;
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && gSave.items[list[i] & 0x3FFF] >= 0x20) {
            sorted[n++] = list[i];
        }
    }
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && gSave.items[list[i] & 0x3FFF] < 0x20) {
            sorted[n++] = list[i];
        }
    }
    for (i = 0; i < 0x180; i++) {
        list[i] = sorted[i];
    }
    memFree(sorted);
}

/* List the equipment in the inventory. kind: of equipment, side: which half of EquipmentUse.kind it is in, slot: of the character, for accessories.
 * 0x8000: the character can use it, and has no other accessory that does the same. 0x4000: empty line. */
s32 equipmentListMake(s32 kind, s32 side, s32 character, EquipmentUse *use, Equipment *equipment, s16 *list, s32 slot) {
    s32 i, j, n;
    s16 none;
    s32 mask = 0;

    switch (side) {
    case 0:
        mask = 0xF;
        break;
    case 1:
        mask = 0xF0;
        break;
    case 2:
        mask = 0xFF;
        break;
    }
    none = 0x4000;
    for (i = 0x17F; i >= 0; i--) {
        list[i] = none;
    }
    slot = gSave.chars[character].accessories[slot];
    for (i = 0, n = 0; i < 0x180; i++) {
        if (gSave.items[i] != 0 && ((kind == 2 && gSave.items[i] < 0x20) || (use[gSave.items[i]].kind & mask) == kind)) {
            list[n] = i;
            if (character < 0x20) {
                if ((use[gSave.items[i]].users[0] >> character) & 1) {
                    s32 can = -0x8000;

                    list[n] = i | can;
                }
            } else {
                u32 users = use[gSave.items[i]].users[1];

                if ((users >> (character - 0x20)) & 1) {
                    s32 can = -0x8000;

                    list[n] = i | can;
                }
            }
            if (kind == 2) {
                equipment[0].group = 0;
                if ((equipment[slot].group & equipment[gSave.items[i]].group) == 0) {
                    for (j = 0; j < 3; j++) {
                        if (equipment[gSave.chars[character].accessories[j]].group & equipment[gSave.items[i]].group) {
                            list[n] &= 0x7FFF;
                        }
                    }
                }
            }
            n++;
        }
    }
    if (kind == 2) {
        listEmptyLast(list);
    }
    return n + 1;
}

/* Take one away; 0: there is none. */
s32 equipmentTakeOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == id) {
            if (gSave.itemCounts[i] != 0) {
                gSave.itemCounts[i]--;
                found = 1;
                if (gSave.itemCounts[i] == 0) {
                    gSave.items[i] = 0;
                }
                break;
            }
        }
    }
    return found;
}

/* Add one, up to 99. */
s32 equipmentAddOne(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (gSave.items[i] == id) {
            if (gSave.itemCounts[i] < 99) {
                gSave.itemCounts[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == 0) {
                gSave.items[i] = id;
                gSave.itemCounts[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Draw an arrow of a list, which moves up or down again and again. */
void listArrowDraw(s32 x, s32 y, s32 n, s32 down, void *parts) {
    s32 way = gListArrows[n].h.hi;

    switch (down) {
    case 0:
        shapeDraw((s16)x, (s16)(y - way), parts, 5, gOt + 4, 0, 0x808080);
        break;
    case 1:
        shapeDraw((s16)x, (s16)(y + way), parts, 7, gOt + 4, 0, 0x808080);
        break;
    }
    if (gListArrows[n].w > 0x40000) {
        gListArrows[n].w = 0;
    } else {
        gListArrows[n].w += gFrames * 0x3000;
    }
}

/* For developers: show the controller and light up the buttons that are held. */
void dbgPadDraw(s32 x, s32 y, void *parts) {
    s32 buttons[0xE] = { 4, 1, 0x8000, 0x2000, 0x1000, 0x4000, 0x100, 0x800, 0x20, 0x40, 0x80, 0x10, 8, 2 };
    s32 colors[0xE];
    s32 i, left;

    if (gPacket + 0x320 <= gPacketEnd && gDevKeysShown != 0) {
        for (i = 0; i < 14; i++) {
            if (PAD.held & buttons[i]) {
                colors[i] = 0x808080;
            } else {
                colors[i] = 0x303030;
            }
        }
        left = x + 0x10;
        shapeDraw((s16)left, (s16)(y + 0x20), parts, 0xA9, gOt, 0, colors[0]);
        shapeDraw((s16)left, (s16)(y + 0x20), parts, 0xAA, gOt, 0, colors[1]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA3, gOt, 0, colors[2]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA4, gOt, 0, colors[3]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA5, gOt, 0, colors[4]);
        shapeDraw((s16)left, (s16)(y + 0x40), parts, 0xA6, gOt, 0, colors[5]);
        left = x + 0x2E;
        shapeDraw((s16)left, (s16)(y + 0x50), parts, 0xA7, gOt, 0, colors[6]);
        shapeDraw((s16)(x + 0x42), (s16)(y + 0x50), parts, 0xA8, gOt, 0, colors[7]);
        left = x + 0x4C;
        shapeDraw((s16)(x + 0x74), (s16)(y + 0x34), parts, 0x7C, gOt, 0, colors[8]);
        shapeDraw((s16)(x + 0x60), (s16)(y + 0x48), parts, 0x7D, gOt, 0, colors[9]);
        shapeDraw((s16)left, (s16)(y + 0x34), parts, 0x7E, gOt, 0, colors[0xA]);
        shapeDraw((s16)(x + 0x60), (s16)(y + 0x20), parts, 0x7F, gOt, 0, colors[0xB]);
        shapeDraw((s16)(x + 0x6A), (s16)(y + 0x20), parts, 0xAB, gOt, 0, colors[0xC]);
        shapeDraw((s16)(x + 0x6A), (s16)(y + 0x20), parts, 0xAC, gOt, 0, colors[0xD]);
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", fieldDrawLitGT3);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", fieldDrawLitGT4);

/* Draw a character of the field. */
void fieldActorDraw(Actor *actor, u32 *ot) {
    VECTOR pos;
    SVECTOR lightPos;
    s32 i, n;
    u8 flags;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(actor->flags & 1)) {
        actorGetPointPos(actor, 9, &pos);
        lightPos.vx = pos.vx;
        lightPos.vy = pos.vy;
        lightPos.vz = pos.vz;
        lightsApply(&lightPos, 0);
        if (actor->flags & 0x160) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, flags = 0; i < n; i++) {
                flags |= actor->colors[i].cd;
            }
            if (flags & 0x60) {
                actorSkin(actor, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(actor, &gVertsOut);
            }
        }
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        fieldModelDraw(actor, ot);
    }
}

/* Draw the parts of a model: groups of triangles (0x24) and quadrangles (0x2C), with a function for each kind. */
void fieldModelDraw(Actor *actor, u32 *ot) {
    s32 i, n, kind, data, count;
    CVECTOR c;
    s32 *p;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &p);
        n = *p++;
        c = actor->colors[i];
        gModelColor.r = (actor->color.r * c.r) / 128;
        gModelColor.g = (actor->color.g * c.g) / 128;
        gModelColor.b = (actor->color.b * c.b) / 128;
        gModelWaterColor.r = (actor->waterColor.r * c.r) / 128;
        gModelWaterColor.g = (actor->waterColor.g * c.g) / 128;
        gModelWaterColor.b = (actor->waterColor.b * c.b) / 128;
        gModelColor.cd = gModelWaterColor.cd = (c.cd | actor->flags) & 2;
        if (actor->flags & 2) {
            gModelTPage = actor->tpage;
        } else {
            gModelTPage = (actor->tpage & 0xFF9F) | ((c.cd & 0xC) << 3);
        }
        if (!(c.cd & 1)) {
            do {
                kind = *p++;
                data = *p++;
                count = kind >> 16;
                kind &= 0xFFFF;
                gModelColor.cd = (c.cd | actor->flags) & 2;
                switch (kind) {
                case 0x24:
                    if ((actor->flags & 0x160) || (c.cd & 0x60)) {
                        gModelColor.cd = c.cd;
                        actorDrawFT3(actor, (void *)data, count, ot);
                    } else if (gPacket + count * 32 < gPacketEnd) {
                        if (c.cd & 0x10) {
                            fieldModelDrawFT3Far(actor, (void *)data, count, ot);
                        } else {
                            fieldModelDrawFT3(actor, (void *)data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((actor->flags & 0x160) || (c.cd & 0x60)) {
                        gModelColor.cd = c.cd;
                        actorDrawFT4(actor, (void *)data, count, ot);
                    } else if (gPacket + count * 40 < gPacketEnd) {
                        if (c.cd & 0x10) {
                            fieldModelDrawFT4Far(actor, (void *)data, count, ot);
                        } else {
                            fieldModelDrawFT4(actor, (void *)data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", fieldModelDrawFT3);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", fieldModelDrawFT3Far);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", fieldModelDrawFT4);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", fieldModelDrawFT4Far);
