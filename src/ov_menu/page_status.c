#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The status page. */

/* The character of this page, for setCasterFinder. */
BattleChar *statusCharacter(void) {
    return &gStatusCaster;
}

/* Status page: start to load the equipment table and the character's model. */
void statusBeginLoad(void) {
    s32 portrait, b;

    menuLoadFirstPortrait(0);
    fileSetDirectory(9);
    portrait = menuPortraitOf(gSave.party[gMenu.member]);
    b = fileSize(8);
    memNameNext("WAA DATA");
    gMenu.equipment = memAlloc(b, 1, 6);
    gStatusTablesSize = 0x12C00;
    memNameNext("MODEL PACK");
    gStatusTables = memAlloc(gStatusTablesSize, 0, 6);
    gStatusLoads[0].file = 8;
    gStatusLoads[0].dst = gMenu.equipment;
    gStatusLoads[1].file = portrait + 0x40;
    gStatusLoads[1].dst = gStatusTables;
    gStatusLoads[2].dst = 0;
    fileListLoad(gStatusLoads, 0);
}

/* Remove the effects of the four states ("d01", "d02", "kaze", "yake"). */
void statusRemoveEffects(void) {
    genStop(resourceFind(0xA, 0x313064)); /* "d01" */
    genStop(resourceFind(0xA, 0x323064)); /* "d02" */
    genStop(resourceFind(0xA, 0x657A616B)); /* "kaze" */
    genStop(resourceFind(0xA, 0x656B6179)); /* "yake" */
}

/* Status page: set up the model with its weapons, the light, and the text about the character. */
void statusPageInit(void) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 facesActor, facesHeld0, facesHeld1, txt;
    u8 *clut, *end;
    s32 mdl, tim, sx, kind, character, n, motionFile, size, i;
    u8 *anim;
    void *anims;
    u8 *word;

    filesWait(0);
    ResetGraph(1);
    packetBuffersFree();
    character = menuCharacterOf(gSave.party[gMenu.member]);
    fileSetDirectory(9);
    kind = gMenu.equipment[gSave.chars[gSave.party[gMenu.member]].weapon].kind & 0xF;
    memFree(gMenu.equipment);
    txt = gStatusTables[1];
    clut = (u8 *)gStatusTables[2];
    end = (u8 *)gStatusTables[3];
    mdl = gStatusTables[4];
    tim = gStatusTables[5];
    txt += (s32)gStatusTables;
    clut += (s32)gStatusTables;
    end += (s32)gStatusTables;
    mdl += (s32)gStatusTables;
    tim += (s32)gStatusTables;
    imagesLoad((void *)(gStatusTables[6] + (s32)gStatusTables), 1, 0x240, 0, 1, 0, 0x1C3);
    gStatusNearest = strtoul(end, &gMenu.end, 0);
    {
        RECT r = { 0x240, 0, 0x40, 0x100 };

        MoveImage2(&r, 0x280, 0);
        timToVram((void *)tim, 0, 0x1C4, 0x2C0, 0);
        setRECT(&r, 0x2E0, 0, 0x10, 0x20);
        MoveImage2(&r, clut[0] + 0x280, clut[1]);
        setRECT(&r, 0x2F0, 0, 0x10, 0x20);
        MoveImage2(&r, clut[2] + 0x280, clut[3]);
    }
    memShrink(gStatusTables, 0xA000);
    taskMemoryMake(0x700, 0);
    size = fileSize(0xC1);
    memNameNext("ELEM RESOURCE");
    gStatusElementFile = memAlloc(size, 0, 6);
    fileLoad(0xC1, gStatusElementFile, 0);
    filesWait(0);
    fileOpen(gStatusElementFile);
    fileUseAll(gStatusElementFile);
    fileDropAfterDraw(gStatusElementFile);
    fileSetDirectory(0xE);
    motionFile = character * 3 + 4;
    size = fileSize(motionFile);
    memNameNext("WEP PACK");
    gStatusWeaponFile = memAlloc(size, 1, 6);
    fileLoad(motionFile, gStatusWeaponFile, 0);
    filesWait(0);
    sx = gStatusWeaponFile[kind * 2 + 1];
    anim = (u8 *)gStatusWeaponFile[kind * 2 + 2];
    sx += (s32)gStatusWeaponFile;
    anim += (s32)gStatusWeaponFile;
    timToVram((void *)sx, 0x300, 0xFF, 0x2C0, 0);
    if ((kind + 1) * 2 >= gStatusWeaponFile[0]) {
        n = size - gStatusWeaponFile[kind * 2 + 2];
    } else {
        n = gStatusWeaponFile[kind * 2 + 3] - gStatusWeaponFile[kind * 2 + 2];
    }
    memNameNext("WEP KMD DATA");
    anims = memAlloc(0x1400, 0, 6);
    memcpy(anims, anim, n);
    memFree(gStatusWeaponFile);
    gStatusWeaponFile = anims;
    anim = anims;
    actorFileToPointers((void *)mdl);
    gMenuActor = actorCreate((void *)mdl, 0);
    actorSetTexture(gMenuActor, 1, 0, 0x240, 0);
    actorSetClut(gMenuActor, 0, 0x1C3);
    actorSetMotionSpeed(gMenuActor, 0x40);
    actorMoveUvDown(gMenuActor);
    actorClearFlags(gMenuActor, ACTOR_SHADOW);
    if (kind == 5) {
        actorSetFlags(gMenuActor, ACTOR_COLOR_LIGHTS);
    }
    if ((gSave.chars[gSave.party[gMenu.member]].status & 0x39) || gSave.chars[gSave.party[gMenu.member]].hp < gSave.chars[gSave.party[gMenu.member]].maxHp / 8) {
        actorStartMotion(gMenuActor, 3, 0);
    } else {
        actorStartMotion(gMenuActor, 0, 0);
    }
    actorUpdateMotion(gMenuActor);
    actorBoneMatrices(gMenuActor);
    actorWorldMatrices(gMenuActor);
    actorSetWeapon(gMenuActor, anim, 0);
    if (menuPortraitOf(gSave.party[gMenu.member]) == 0x32) {
        actorSetWeapon(gMenuActor, anim, 1);
    }
    actorMakeWeapons(gMenuActor, 0);
    gMenuActor->held[0].model->flags = 0;
    modelMoveTexture(gMenuActor->held[0].model, 0x140, -0x100);
    modelSetClut(gMenuActor->held[0].model, 0x300, 0xFF);
    if (gSave.party[gMenu.member] == 0x19 || gSave.party[gMenu.member] == 0x16 || gSave.party[gMenu.member] == 0xB || gSave.party[gMenu.member] == 0x25) {
        gMenuActor->held[0].model->flags = MODEL_HIDDEN;
    }
    gLightDirection.vx = 1000;
    gLightDirection.vy = -700;
    gLightDirection.vz = 300;
    VectorNormalSS(&gLightDirection, &gLightDirection);
    word = strtok((u8 *)txt, "\n");
    gStatusTextLines = 0;
    for (; word != 0; word = strtok(0, "\n")) {
        if (end < word) {
            break;
        }
        gStatusTexts[gStatusTextLines] = word;
        gStatusTextLines++;
        if (gStatusTextLines >= 7) {
            break;
        }
    }
    gParentMatrix = 0;
    menuClearOffsets();
    gMenuBrightness = 0x80;
    gStatusTurns = 1;
    gStatusAngleY = 0;
    gStatusAngleX = 0;
    gStatusDistance = 2000;
    gStatusMotion = 0;
    gStatusShowsText = 1;
    gMenuActor->scale.vx = 0xCCC;
    gStatusCamera.vx = 0;
    gStatusCamera.vy = 0;
    gStatusCamera.vz = 0;
    gMenu.frames = 0;
    gMenu.delay = 0;
    actorPlainOn();
    toolsNotify(1);
    gStatusFinderBefore = gCasterFinder;
    memClear(&gStatusCaster, 0x30);
    gStatusCaster.actor = gMenuActor;
    gStatusCaster.flags &= ~0x80;
    setCasterFinder((BattleCharFunc)statusCharacter);
    if (!(gSave.chars[gSave.party[gMenu.member]].status & 1)) {
        genStop(resourceFind(0xA, 0x313064)); /* "d01" */
        genStop(resourceFind(0xA, 0x323064)); /* "d02" */
    }
    if (!(gSave.chars[gSave.party[gMenu.member]].status & 0x20)) {
        genStop(resourceFind(0xA, 0x657A616B)); /* "kaze" */
    }
    if (!(gSave.chars[gSave.party[gMenu.member]].status & 8)) {
        genStop(resourceFind(0xA, 0x656B6179)); /* "yake" */
    }
    actorCountFaces(gMenuActor, &facesActor);
    modelCountFaces(gMenuActor->held[0].model, &facesHeld0);
    modelCountFaces(gMenuActor->held[0].model, &facesHeld1);
    packetBuffersMake(0x9C40, 1);
    ClearOTagR(gDrawBuffers[0].ot, 0x1008);
    ClearOTagR(gDrawBuffers[1].ot, 0x1008);
    gStatusMotionOn = 1;
    gStatusLeaves = 0;
    if (gStatusDistance < gStatusNearest) {
        gStatusDistance = gStatusNearest;
    }
    if (gStatusDistance > 0x960) {
        gStatusDistance = 0x960;
    }
    if (gSave.party[gMenu.member] == 0x29) {
        actorSetMeshFlags(gMenuActor, 3, 1);
        for (i = 0; i < 3; i++) {
            if (gSave.chars[0x29].accessories[i] == 0xC1) {
                actorClearMeshFlags(gMenuActor, 3, 1);
            }
        }
    }
    menuPictureOn();
}

/* Draw the status page of one character. */
void statusDraw(void) {
    s32 x = 0x2A;
    s32 partX[2] = { x, 0xFD };
    s32 partY[6] = { 0x2A, 0xB4, 0xE4, 0x114, 0x12C, 0x144 };
    SVECTOR r;
    MATRIX viewMatrix, turnMatrix;
    s32 i, y, dy, *label;

    menuDrawMember(0x2A, 0x2A, gMenu.member, 1, gOt + 5);
    if (menuFirstMember() == -1) {
        menuDrawPart(0xE1, 0x172, gMenuWindowParts[0], buttonForAction(0, 4) + 0x7C, gOt + 5, 0, 0x808080);
        menuDrawPart(0x1C9, 0x172, gMenuWindowParts[0], buttonForAction(0, 5) + 0x7C, gOt + 5, 0, 0x808080);
    }
    if (gStatusShowsText) {
        menuDrawPart(0x2A, 0xB4, gMenuWindowParts[0], 0x3F, gOt + 5, 0, 0x808080);
        for (i = 0, y = 0xB4, label = (s32 *)gStatusTexts; i < 7; label++, y += 0x18, i++) {
            menuDrawText((u8 *)*label, x + 0xC, y + 0x10, 0x808080);
        }
    } else {
        menuDrawPart(partX[0], partY[1], gMenuWindowParts[0], 0x31, gOt + 5, 0, 0x808080);
        menuDrawPart(partX[0], partY[2], gMenuWindowParts[0], 0x32, gOt + 5, 0, 0x808080);
        menuDrawPart(partX[0], partY[3], gMenuWindowParts[0], 0x6F, gOt + 5, 0, 0x808080);
        menuDrawName(menuArchiveText(0, gSave.chars[gSave.party[gMenu.member]].weapon), partX[0] + 0x28, partY[1] + 0x10, 0x808080);
        menuDrawName(menuArchiveText(0, gSave.chars[gSave.party[gMenu.member]].armor), partX[0] + 0x28, partY[2] + 0x10, 0x808080);
        for (i = 0; i < 3; i++) {
            dy = i * 24 + 0x10;
            menuDrawName(menuArchiveText(0, gSave.chars[gSave.party[gMenu.member]].accessories[i]), partX[0] + 0x28, partY[3] + dy, 0x808080);
        }
    }
    if (gStatusTurns == 0) {
        menuDrawPart(0x1D6, 0x32, gMenuWindowParts[0], 1, gOt + 5, 0, 0x808080);
        menuDrawPart(0x1BE, 0x4A, gMenuWindowParts[0], buttonForAction(0, 6) + 0xB2, gOt + 5, 0, 0x808080);
        menuDrawPart(0x1BE, 0x53, gMenuWindowParts[0], buttonForAction(0, 7) + 0xB2, gOt + 5, 0, 0x808080);
    }
    r.vx = 0;
    r.vy = -(gStatusAngleY & 0xFFF);
    r.vz = 0;
    RotMatrix(&r, &viewMatrix);
    r.vx = -(gStatusAngleX & 0xFFF);
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &turnMatrix);
    CompMatrix(&turnMatrix, &viewMatrix, gCameraMatrix);
    gCameraMatrix->t[0] = gStatusCamera.vx + 0x64;
    gCameraMatrix->t[1] = gStatusCamera.vy + 0x1F4;
    gCameraMatrix->t[2] = gStatusDistance;
    gEyePlace.vx = (rsin(gStatusAngleY) * gStatusDistance) >> 12;
    gEyePlace.vy = (rcos(gStatusAngleY) * gStatusDistance) >> 12;
    gEyePlace.vz = 0;
    gActorCamera = gCameraMatrix;
    actorSetMotionSpeed(gMenuActor, gFrames * 64);
    if (gStatusMotionOn) {
        actorUpdateMotion(gMenuActor);
    }
    if (gStatusEyesShut == 0) {
        if (gStatusBlinkFrames == 0) {
            gStatusEyesShut = 1;
            gStatusBlinkFrames = 4;
        }
    } else if (gStatusBlinkFrames == 0) {
        gStatusEyesShut = 0;
        gStatusBlinkFrames = rand() % 20 + 40;
    }
    gStatusBlinkFrames--;
    menuDrawColumn(0, gOt + 5, 6, 0);
    {
        static const CVECTOR c0 = { 0x80, 0x80, 0x80 }; /* gcc must not share it: probably another source file in the original */
        CVECTOR white = c0;
        VECTOR v = { -1000, -500, 600 };
        u8 unused[8]; /* FAKE: unused stack slot */

        gVertBuffer = gStatusVertBuffer;
        allocVertexBuffer(0x320, 1);
    }
    if (gStatusEyesShut == 0) {
        actorSetTexture(gMenuActor, 1, 0, 0x240, 0);
    } else {
        actorSetTexture(gMenuActor, 1, 0, 0x280, 0);
    }
    gMenuActor->color.r = 0x80;
    gMenuActor->color.g = 0x80;
    gMenuActor->color.b = 0x80;
    shadowOfCharacter(gMenuActor, gOt);
    freeVertexBuffer();
}

/* Run the character status page for one frame; 0 = stay, 1 = left, 2 = next character. */
s32 statusPage(s32 arg) {
    s32 unused[2]; /* FAKE: unused stack slot */
    u8 buf[0x18];
    Character *character;

    gStatusArg = arg;
    __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(0x1F8003FC) : "$8", "memory");
    statusDraw();
    __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");
    if (gMenu.frames) {
        gMenu.frames--;
    }
    if (gMenu.delay) {
        gMenu.delay--;
    }
    if (gStatusTurns) {
        gStatusAngleY += 8;
    } else {
        if (PAD.held & 1) {
            gMenu.frames = 2;
            if (PAD.held & PAD_LEFT) {
                gStatusCamera.vx -= 8;
            }
            if (PAD.held & PAD_RIGHT) {
                gStatusCamera.vx += 8;
            }
            if (PAD.held & PAD_UP) {
                gStatusCamera.vy -= 8;
            }
            if (PAD.held & PAD_DOWN) {
                gStatusCamera.vy += 8;
            }
            if (gStatusCamera.vx < -170) {
                gStatusCamera.vx = -170;
            }
            if (gStatusCamera.vx > 170) {
                gStatusCamera.vx = 170;
            }
            if (gStatusCamera.vy < -170) {
                gStatusCamera.vy = -170;
            }
            if (gStatusCamera.vy > 170) {
                gStatusCamera.vy = 170;
            }
        } else if (PAD.held & 2) {
            gMenu.frames = 2;
            if (PAD.held & PAD_UP) {
                gStatusAngleX -= 0x10;
            }
            if (PAD.held & PAD_DOWN) {
                gStatusAngleX += 0x10;
            }
            if (gStatusAngleX < -0x200) {
                gStatusAngleX = -0x200;
            }
            if (gStatusAngleX > 0) {
                gStatusAngleX = 0;
            }
        } else {
            if (PAD.held & PAD_LEFT) {
                gStatusAngleY -= 0x10;
            }
            if (PAD.held & PAD_RIGHT) {
                gStatusAngleY += 0x10;
            }
            if (PAD.held & PAD_UP) {
                gStatusDistance -= 0x20;
            }
            if (PAD.held & PAD_DOWN) {
                gStatusDistance += 0x20;
            }
        }
        if (PAD.pressed & 0x80) {
            gMenu.frames = 2;
            gStatusMotion++;
            if (gStatusMotion >= 3) {
                gStatusMotion = 0;
            }
            character = &gSave.chars[gSave.party[gMenu.member]];
            if ((((s32)character->status & 0x39) || character->hp < character->maxHp / 8) && gStatusMotion == 0) {
                actorStartMotion(gMenuActor, 3, 0x18);
            } else {
                actorStartMotion(gMenuActor, gStatusMotion, 0x18);
            }
        }
    }
    if (gStatusDistance < gStatusNearest) {
        gStatusDistance = gStatusNearest;
    }
    if (gStatusDistance > 0x960) {
        gStatusDistance = 0x960;
    }
    if (PAD.pressed & 0x10) {
        statusRemoveEffects();
        gMenu.frames = 2;
        if (gStatusTurns) {
            gStatusTurns = 0;
        } else {
            gStatusTurns = 1;
        }
    }
    if (PAD.pressed & PAD_OK) {
        gMenu.frames = 2;
        if (gStatusShowsText) {
            gStatusShowsText = 0;
        } else {
            gStatusShowsText = 1;
        }
    }
    if (menuFirstMember() == -1) {
        if ((PAD.pressed & 4) && gStatusLeaves == 0) {
            gMenu.delay = 4;
            gStatusMotionOn = 0;
            gStatusLeaves = 2;
        }
        if ((PAD.pressed & 8) && gStatusLeaves == 0) {
            gMenu.delay = 4;
            gStatusMotionOn = 0;
            gStatusLeaves = 3;
        }
    }
    if ((PAD.pressed & PAD_CANCEL) && gStatusLeaves == 0) {
        gMenu.delay = 4;
        gStatusMotionOn = 0;
        gStatusLeaves = 1;
    }
    if (gStatusLeaves == 1 && gMenu.delay == 0) {
        menuPlaySound(6);
        setCasterFinder(gStatusFinderBefore);
        actorFreeWeapons(gMenuActor);
        actorFree(gMenuActor);
        memFree(gStatusTables);
        memFree(gStatusWeaponFile);
        fileClose(gStatusElementFile);
        memFree(gStatusElementFile);
        taskMemoryFree();
        menuFirstMemberBack(0);
        menuPortraitsLoad();
        gMenuLeavesPage = 1;
        gMenu.firstPage = 0;
        actorPlainOff();
        toolsNotify(1);
        menuPictureOff();
        return 1;
    }
    if (gStatusLeaves == 2 && gMenu.delay == 0) {
        menuPlaySound(1);
        setCasterFinder(gStatusFinderBefore);
        actorFreeWeapons(gMenuActor);
        actorFree(gMenuActor);
        memFree(gStatusTables);
        memFree(gStatusWeaponFile);
        fileClose(gStatusElementFile);
        memFree(gStatusElementFile);
        taskMemoryFree();
        ResetGraph(1);
        packetBuffersFree();
        packetBuffersMake(0x4650, 1);
        ClearOTagR(gDrawBuffers[0].ot, 0x1008);
        ClearOTagR(gDrawBuffers[1].ot, 0x1008);
        gMenu.member--;
        if (gMenu.member < 0) {
            gMenu.member = gPartyCount - 1;
        }
        statusBeginLoad();
        gMenuLeavesPage = 1;
        menuPictureOff();
        return 2;
    }
    if (gStatusLeaves == 3 && gMenu.delay == 0) {
        menuPlaySound(1);
        setCasterFinder(gStatusFinderBefore);
        actorFreeWeapons(gMenuActor);
        actorFree(gMenuActor);
        memFree(gStatusTables);
        memFree(gStatusWeaponFile);
        fileClose(gStatusElementFile);
        memFree(gStatusElementFile);
        taskMemoryFree();
        ResetGraph(1);
        packetBuffersFree();
        packetBuffersMake(0x4650, 1);
        ClearOTagR(gDrawBuffers[0].ot, 0x1008);
        ClearOTagR(gDrawBuffers[1].ot, 0x1008);
        gMenu.member++;
        if (gMenu.member >= gPartyCount) {
            gMenu.member = 0;
        }
        statusBeginLoad();
        gMenuLeavesPage = 1;
        menuPictureOff();
        return 2;
    }
    if (gDevMachine | gDevEndlessElements) {
        formatText(buf, "%4d", gStatusDistance);
        menuDrawDigitsWhite(0x10, 0x10, buf, gOtFront);
    }
    return 0;
}
