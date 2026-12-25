#include "field.h"
#include "ov_field/field_parts.h"

/* Loading, showing and leaving an area; the main loop of the field. */

typedef struct { u8 b[0x4000]; } SoundData;
typedef struct { s16 v[0x200]; } StoryFlags;       /* what is saved of the script variables ... */
typedef struct { u8 b[0x3D0]; } StoryFlagsPart;    /* ... and what of it is copied in each frame */

typedef struct { u8 b[8]; } StoryFlagsHead;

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

void flashTask(void *t);
extern u8 gSmallFontData[];
extern NextMode gProgramState;
extern s32 gBattleSongSounds;
extern SoundData *gBattleSong;
extern SoundData gSongData;
extern FileLoad gAreaLoads[3];
extern u8 gFlashBackColor[4], gFlashFrontColor[4];
void newGamePlusStart(void);
void monsterMenuRun(void);
void standInMenuRun(void);
void partyMenuRun(void);
void func_80315DE8(void);
void func_80317888(char *name);
void func_803197C0(void);
void func_803198FC(u32 *ot, u32 *ot2, s32 buffer);

/* Start loading the third file of an area. */
void areaThirdFileLoad(s32 area) {
    s32 n;
    u8 *place;

    fileSetDirectory(5);
    n = area * 3 + 0x85;
    place = memAlloc(fileSize(n), 1, 2);
    gAreaTextureFile = place;
    fileLoad(n, place, 0);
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
    s32 firstFile;

    fileSetDirectory(5);
    firstFile = n * 3;
    gAreaLoads[0].file = firstFile + 0x83;
    gAreaLoads[0].dst = gAreaFile0 = memAlloc(fileSize(firstFile + 0x83), 1, 2);
    gAreaLoads[1].file = firstFile + 0x84;
    gAreaLoads[1].dst = gAreaFile1 = memAlloc(fileSize(firstFile + 0x84), 1, 2);
    gAreaLoads[2].file = 0;
    gAreaLoads[2].dst = 0;
    fileListLoad(gAreaLoads, 0);
}

/* Load the files of an area ahead; 0 when they are there, -1 while loading. Files of another area are thrown away. */
s32 areaLoadAhead(s32 area) {
    fileSetDirectory(5);
    if (filesLoading() != 0) {
        return -1;
    }
    if (area == gAreaAhead) {
        return 0;
    }
    if (gAreaAheadState == 0) {
        memFree(gAreaFile0);
        memFree(gAreaFile1);
        return gAreaAheadState = -1;
    }
    areaTwoFilesLoad(area);
    gAreaAhead = area;
    return -1;
}

/* Load the models of the party. */
void partyModelsLoad(void) {
    s32 i;

    fileSetDirectory(5);
    for (i = 0; i < 3; i++) {
        CharSlot *slot = &gCharSlots[i];

        slot->model = memAlloc(0x8800, 0, 2);
        slot->x = gPartyTexturePlaces[i * 2];
        slot->y = gPartyTexturePlaces[i * 2 + 1];
        slot->clutX = 0;
        slot->clutY = i + 0xF0;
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

/* The member of the party in a place, or 0. Below 0: the second list, ~place. */
BattleChar *fieldGetPartyMember(s32 place) {
    if (place < 0) {
        place = ~place;
        if (place >= 6) {
            return 0;
        }
        if (gPartyObjectNumbers[place] == 0xFF) {
            return 0;
        }
        gPartyChars[place].actor = gMapObjects[gPartyObjectNumbers[place]].actor;
        return &gPartyChars[place];
    }
    if (place >= 6) {
        return 0;
    }
    if (gField.partyObject[place] == 0xFF) {
        return 0;
    }
    gField.party[place].actor = gMapObjects[gField.partyObject[place]].actor;
    return &gField.party[place];
}

/* The same for the monsters. */
BattleChar *fieldGetMonster(s32 place) {
    if (place < 0) {
        place = ~place;
        if (place >= 6) {
            return 0;
        }
        if (gMonsterObjects[place] == 0xFF) {
            return 0;
        }
        gMonsterChars[place].actor = gMapObjects[gMonsterObjects[place]].actor;
        return &gMonsterChars[place];
    }
    if (place >= 6) {
        return 0;
    }
    if (gField.monsterObject[place] == 0xFF) {
        return 0;
    }
    gField.monsters[place].actor = gMapObjects[gField.monsterObject[place]].actor;
    return &gField.monsters[place];
}

/* The same for the others. */
BattleChar *fieldGetOther(s32 place) {
    if (place < 0) {
        place = ~place;
        if (place >= 6) {
            return 0;
        }
        if (gOtherObjects[place] == 0xFF) {
            return 0;
        }
        gOtherChars[place].actor = gMapObjects[gOtherObjects[place]].actor;
        return &gOtherChars[place];
    }
    if (place >= 6) {
        return 0;
    }
    if (gField.otherObject[place] == 0xFF) {
        return 0;
    }
    gField.others[place].actor = gMapObjects[gField.otherObject[place]].actor;
    return &gField.others[place];
}

#define START ((u8 *)file + *part)
#define PART(T) ((T *)(*part + (s32)file))

/* Set up the area from its files: camera, limits, layers, script, dialogue, sounds and models. */
void areaSetUp(void) {
    u8 unused[0x30]; /* FAKE: unused stack slot */
    s32 *file, *part, *sounds, *t;
    s32 cnt, base, i, len;
    void *unpacked, *b, *src;
    s32 count;
    void *tools;

    setTargetFinder(fieldGetMonster);
    setCasterFinder(fieldGetPartyMember);
    setCharFinder(fieldGetOther);
    initActors();
    gDepthShift = 2;
    gOtShift = 2;
    gGteShift = 3;
    fileSetDirectory(5);
    gAreaTools = tools = memAlloc(fileSize(gArea * 3 + 0x84), 0, 1);
    src = gAreaFile1;
    memcpy(tools, src, fileSize(gArea * 3 + 0x84));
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
    unpacked = unpackNew(START, 1);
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
            sounds = (s32 *)((u8 *)file + (*part + 8));
            t = sounds;
            count = *t;
            for (i = 0; i < count; i++) {
                t++;
                instrumentsLoad((u8 *)sounds + *t, 1);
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
    memcpy(b, unpacked, len);
    memFree(unpacked);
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
void fightersClear(s32 list) {
    s32 i;

    for (i = 0; i < 6; i++) {
        switch (list) {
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

/* Show the message of a disc change: message = 0 or 1 is the disc wanted, 2 the message after a wrong disc. */
void discMessageShow(s32 message) {
    POLY_FT4 *poly;

    if (message == 2) {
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
        if (message == 0) {
            vramMove(0x3A3, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        } else {
            vramMove(0x3A7, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        }
    }
    poly = &gDiscMessage[1];
    *poly = poly[-1]; /* FAKE: `gDiscMessage[1] = gDiscMessage[0]` */
}

/* Free everything that belongs to the area. */
void areaFree(void) {
    s32 i;
    u32 voicesKept;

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
    gVoicesToStop = (gFieldVoicesKept ^ 0xFF00) | (voicesKept = (u32)gFieldVoices | 0xFF00FF);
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
void matrixUnit(MATRIX *matrix) {
    SVECTOR v;

    svectorClear(&v);
    RotMatrix_gte(&v, matrix);
    matrix->t[2] = 0;
    matrix->t[1] = 0;
    matrix->t[0] = 0;
}

/* Copy a matrix. */
void matrixCopy(MATRIX *matrix, MATRIX *from) {
    matrixCopyTurn(matrix, from);
    matrixCopyMove(matrix, from);
}

/* Only its movement. */
void matrixCopyMove(MATRIX *matrix, MATRIX *from) {
    matrix->t[0] = from->t[0];
    matrix->t[1] = from->t[1];
    matrix->t[2] = from->t[2];
}

/* Only its rotation. */
void matrixCopyTurn(MATRIX *matrix, MATRIX *from) {
    u16 *dst = (u16 *)matrix->m;
    u16 *src = (u16 *)from->m;

    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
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
        Fade *fade = &gField.fades[i];

        gField.fades[i].left = 0;
        if (fade == 0) {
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
    u8 *ailment;
    u32 t, hours, minutes, seconds, status;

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
    ailment = gAilmentsShown + i;
    for (; i >= 0; i--) {
        *ailment-- = 0;
    }
    for (j = 0; j < 3; j++) {
        if (gParty[j] != 0xFF) {
            status = gSave.chars[gParty[j]].itemStatus | gSave.chars[gParty[j]].status;
            if (status & 1) {
                gAilmentsShown[3] = 1;
            }
            if (status & 0x10) {
                gAilmentsShown[2] = 1;
            }
            if (status & 8) {
                gAilmentsShown[1] = 1;
            }
            if (status & 0x20) {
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
    hours = t / 216000;
    t -= hours * 216000;
    minutes = t / 3600;
    t -= minutes * 3600;
    seconds = t / 60;
    variableSet(0x2C, hours);
    variableSet(0x2E, minutes);
    variableSet(0x30, seconds);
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
            SVECTOR *copyRot = &gScreenCopies2[1].rot;
            SVECTOR *rot = &gField.rot;
            VECTOR *copyScale = &gScreenCopies2[1].scale;
            Vec3 *scale = &gField.scale;

            gScreenCopies2[1].stp = 1;
            copyRot->vx = rot->vx;
            copyRot->vy = rot->vy;
            copyRot->vz = rot->vz;
            copyScale->vx = scale->vx;
            copyScale->vy = scale->vy;
            copyScale->vz = scale->vz;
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

/* Start loading a menu program and the two files all menus share. */
void menuProgramLoad(s32 program) {
    cameraFreePaths();
    fileSetDirectory(9);
    gMenuProgram = memAllocAt(fileSize(program), gMenuProgramPlace);
    gMenuFileLoads[0].file = program;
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
    Resource *res = 0;

    while ((res = resourceFindNext(res, 10, 0)) != 0) {
        genSetOff(resourceData(res), 1);
        genKill(res);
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
    s32 allowed = (gFieldBits >> 14) & 1;

    if (allowed == 1 && gLoadingBits == 0 && busyAny() == 0 && gArea != 9 && gArea != 8 && gFieldInScene == 0) {
        gPauseAllowed = allowed;
    } else {
        gPauseAllowed = 0;
    }
}

/* Load the models of party members again whose looks changed. */
void partyModelsReload(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 party = gParty[i];

        if (party == 0xFF) {
            return;
        }
        if (gPortraitsBefore[i] != gSave.chars[party].portrait) {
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
    void *place;

    loadingSet(3);
    fileSetDirectory(5);
    n += 0x719;
    place = memAllocAt(fileSize(n), (void *)0x801EE000);
    gSmallProgram = place;
    fileLoad(n, place, 0);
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
    void *savedVram, *b;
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
            savedVram = memAlloc(0x38000, 0, 2);
            b = memAlloc(0x1000, 0, 2);
            if (gStartScreenWanted != 0 || gNewGamePlusWanted != 0) {
                drawAndVblankWait();
                vramStore(0x280, 0, 0x180, 0x100, savedVram);
            } else {
                vramStore(0, 0x100, 0x1C0, 0x100, savedVram);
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
                vramLoad(0x280, 0, 0x180, 0x100, savedVram);
            } else {
                vramLoad(0, 0x100, 0x1C0, 0x100, savedVram);
            }
            memFree(savedVram);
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

/* Leave the area: 0: fade to black, 2: to white, 1, 3 and 4: the picture fades into the next one, 5 and 6: it slides away. -1 while it is not finished. */
s32 areaLeave(void) {
    RECT r;
    s32 how, b, frames;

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
        how = 1;
        b = 1;
        frames = 0x60;
        goto common;
    case 3:
    case 4:
        how = 1;
        b = 1;
        frames = 0x20;
        goto common;
    case 5:
    case 6:
        how = 0;
        b = 0;
        frames = 0;
    common:
        if (areaLoadAhead(gArea)) {
            return -1;
        }
        vramStore(0x380, 0, 0x40, 0x100, gVramKept);
        vramMove(0x140, 0, 0x140, 0xE0, 0x280, 0);
        screenCopyFadeStart(how, b, frames);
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
    void *saved, *b;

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
            saved = memAlloc(n, 0, 2);
            memcpy(saved, gAreaFile0, n);
            memFree(gAreaFile0);
            n = fileSize(gArea * 3 + 0x84);
            b = memAlloc(n, 0, 2);
            memcpy(b, gAreaFile1, n);
            memFree(gAreaFile1);
            fileSetDirectory(5);
            areaThirdFileLoad(gArea);
            n = fileSize(gArea * 3 + 0x83);
            gAreaFile0 = memAlloc(n, 1, 2);
            memcpy(gAreaFile0, saved, n);
            memFree(saved);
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
    s32 packetSize;

    if (gArea == 8) {
        taskMemoryMake(0xC000, 0);
        packetSize = 0x20000;
    } else {
        taskMemoryMake(0x4000, 0);
        packetSize = 0x1C000;
    }
    packetBuffersMake(packetSize, 0);
    if (resourceFind(0x10, 0x706F6F6C) != 0) {
        timelineStartByName(0x706F6F6C);
    }
    memSetKind(2);
}

/* Copy the textures of the area to the VRAM; some are packed. */
void areaTexturesLoad(void) {
    s32 *pack = (s32 *)gAreaTextureFile;
    s32 n = pack[0];
    s32 *offset = pack;
    s32 i;

    if (n != 0x1201) {
        for (i = 0; i < n; i++) {
            s32 *texture;

            offset++;
            texture = (s32 *)((u8 *)pack + *offset);
            if (*texture != 0x6C7A7373) {
                timLoad(texture);
                DrawSync(0);
            } else {
                void *r = unpackNew(texture, 0);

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
    s32 *common = gFieldCommonFile;
    s32 *file, tools, r;

    imageClutLoad((void *)((s32)common + common[1]), 0x200, 0xE0, 0, 0xFB);
    imageClutLoad((void *)((s32)common + common[2]), 0x390, 0xA0, 0x10, 0xFB);
    imageClutLoad((void *)((s32)common + common[3]), 0x3A0, 0x80, 0x100, 0xF4);
    fileSetDirectory(5);
    file = (s32 *)&gFieldTools; /* FAKE: read both ways */
    tools = (((W1 *)&gFieldTools)->w = (s32)memAlloc(fileSize(0x714), 0, 2)); /* FAKE: stored as part of a struct */
    r = (s32)common + common[4];
    memcpy((void *)tools, (void *)r, fileSize(0x714));
    fileOpen((Resource *)*file);
    fileUseAll(gFieldTools);
    fileDropAfterDraw((Resource *)*file);
    fileMakeAll(gFieldTools);
    imageClutLoad((void *)((s32)common + common[5]), 0x380, 0x80, 0x380, 0xC0);
    imageClutLoad((void *)((s32)common + common[6]), 0x380, 0xC8, 0x20, 0xFB);
    imageClutLoad((void *)((s32)common + common[7]), 0x3A8, 0x80, 0x40, 0xFB);
    imageClutLoad((void *)((s32)common + common[8]), 0x380, 0x70, 0x30, 0xFB);
    memFree(gFieldCommonFile);
    imageClutLoad(gWindowPictureFile, 0x380, 0, 0x100, 0xFD);
    memFree(gWindowPictureFile);
}
