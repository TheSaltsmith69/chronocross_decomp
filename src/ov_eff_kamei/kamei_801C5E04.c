#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CTD_READ = 0x100,
    EFC_PRD_READ = 0x101,
    EFC_PRD_OPEN = 0x102,
    EFC_MON_READ = 0x103,
    EFC_MON_INIT = 0x104,
};

extern u8 gFogOn;
extern MATRIX *gReflectMatrix;
extern s32 gPictureBuffer;
extern u8 gEffectCommands[];
extern s32 gStepTime; /* frames in this step */
extern u32 gStep;
extern s32 gMonsterLoaded;
extern s32 gTextureShift;
extern Model *gBody0;
extern Model *gBody1;
extern Model *gBody2;
extern BattleChar *gWho; /* the character being worked on */
extern Actor *gMonsterActor;
extern s32 gMonsterFile;
void RotMatrixXZY(SVECTOR *, MATRIX *);
void actorTextureSet(s32, s32);
void actorTextureReset();
void lightsApplyTurned(SVECTOR *, MATRIX *, s32);
void actorSetMoreMotions(Actor *, void *);
void actorClearMoreMotions(Actor *);
s32 waitScriptMotion(Actor *, s32);

void commandMonRead(s32 arg0);
void commandMonInit();
void newFormFree(void);
void programStart(void);
void programFrame(void);
void programEnd(void);

s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_CTD_READ:
        gPictureBuffer = (s32)sectorBufferAlloc(0x20, 0);
        fileSetDirectory(0xB);
        imagesLoadFile(0x53, (SectorBuffer *)gPictureBuffer, 0, 0, 0, 0, 0, 0, 0);
        break;
    case EFC_PRD_READ:
        fileClose(gGroundFile);
        memFree(gGroundFile);
        fileSetDirectory(0xB);
        memAllocAt(fileSize(0x54), gGroundFile);
        fileLoad(0x54, gGroundFile, 0);
        break;
    case EFC_PRD_OPEN:
        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        fileMakeAll(gGroundFile);
        break;
    case EFC_MON_READ:
        commandMonRead(0x5B);
        break;
    case EFC_MON_INIT:
        commandMonInit(0x5B);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

void commandMonRead(s32 arg0) {
    s32 temp_s0;
    s32 temp_v0;

    fileSetDirectory(0xE);
    temp_s0 = (arg0 * 3) + 0xC3;
    temp_v0 = (s32)memAlloc(fileSize(temp_s0), 1, 6);
    gMonsterFile = temp_v0;
    fileLoad(temp_s0, (void *)temp_v0, 0);
    gMonsterLoaded = 1;
}

void commandMonInit() {
    Actor *temp_v0;

    actorFileToPointers((void *)gMonsterFile);
    temp_v0 = actorCreate((void *)gMonsterFile, 0);
    gMonsterActor = temp_v0;
    actorSetTexture(temp_v0, 1, 0, 0x200, 0x100);
    actorSetClut(gMonsterActor, 0x100, 0xEC);
    actorSetMotionSpeed(gMonsterActor, 0x40);
    actorMoveUvDown(gMonsterActor);
    actorClearFlags(gMonsterActor, ACTOR_SHADOW);
    actorStartMotion(gMonsterActor, 0xD, 0);
    actorBoneMatrices(gMonsterActor);
    actorWorldMatrices(gMonsterActor);
    actorUpdateMotion(gMonsterActor);
    gMonsterLoaded = 1;
    gMonsterActor->scriptSpeed = 0x40;
}

/* Never used. */
void newFormFree(void) {
    if (gMonsterLoaded != 0) {
        actorFree(gMonsterActor);
        memFree((void *)gMonsterFile);
    }
    gMonsterLoaded = 0;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gNameMonInit);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gNameMonRead);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gNamePrdOpen);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gNamePrdRead);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gNameCtdRead);

void programStart(void) {
    BattleChar *ac;
    Actor *k;
    void *t;

    gPauseAllowed = 0;
    ac = lookupCaster(0);
    k = ac->actor;
    gWho = ac;
    gStepTime = 0;
    gBody0 = resourceData(resourceFind(0xE, 0x30646F62));
    gBody1 = resourceData(resourceFind(0xE, 0x31646F62));
    gBody2 = resourceData(resourceFind(0xE, 0x32646F62));
    t = resourceData(resourceFind(0x19, 0x30307865));
    actorClearMoreMotions(k);
    actorStartMotion(k, 1, 1);
    actorUpdateMotion(k);
    actorClearMoreMotions(k);
    actorSetMoreMotions(k, t);
    actorStartMotion(k, 0x80, 1);
    actorClearMeshFlags(k, 3, 1);
    k->loop = 0;
    {
        RECT r = { 0x240, 0x180, 0x40, 0x80 };

        MoveImage(&r, 0x140, 0x180);
        DrawSync(0);
        r.x = 0x100;
        r.y = 0xED;
        r.w = 0x100;
        r.h = 1;
        MoveImage(&r, 0, 0xEF);
        DrawSync(0);
    }
    actorTextureSet(0x95, 0x3BC0);
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
    u8 buf[8];
    SVECTOR r;
    MATRIX m2;
    MATRIX m1;
    SVECTOR v;
    RECT rc;
    Actor *k;
    s32 s;
    void *t;

    gStepTime += gFrames;
    s = gStepTime << 5;
    gWho = lookupCaster(0);
    k = gWho->actor;
    v.vx = k->pos.vx >> 12;
    v.vy = k->pos.vy >> 12;
    v.vz = k->pos.vz >> 12;
    switch (gStep) {
    case 0:
        if (waitScriptMotion(k, 0) != 0) {
            gStep = 1;
            gStepTime = 0;
        }
        break;
    case 1:
        actorSetMeshFlags(k, 3, 1);
        r = k->rot;
        RotMatrixXZY(&r, &m1);
        m1.t[0] = k->pos.vx >> 12;
        m1.t[1] = k->pos.vy >> 12;
        m1.t[2] = k->pos.vz >> 12;
        gReflectMatrix = &m1;
        CompMatrix(gCameraMatrix, &m1, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        if (s > 0x1000) {
            s = 0x1000;
            gStepTime = 0;
            gStep = 2;
        }
        lightsApplyTurned(&v, gReflectMatrix, 1);
        modelDrawFlags(0xE, gBody0, gBody1, (s16)s, gOt, 0, 0, (s32)buf, 0, 0x808080);
        break;
    case 2:
        r = k->rot;
        RotMatrixXZY(&r, &m1);
        m1.t[0] = k->pos.vx >> 12;
        m1.t[1] = k->pos.vy >> 12;
        m1.t[2] = k->pos.vz >> 12;
        gReflectMatrix = &m1;
        CompMatrix(gCameraMatrix, &m1, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        if (s > 0x1000) {
            s = 0x1000;
            gStepTime = 0;
            gStep = 3;
            gWho = lookupChar(1);
            gMonsterActor = gWho->actor;
            t = resourceData(resourceFind(0x19, 0x31307865));
            actorClearMoreMotions(gMonsterActor);
            actorSetMoreMotions(gMonsterActor, t);
            actorStartMotion(gMonsterActor, 0x80, 1);
            actorUpdateMotion(gMonsterActor);
        }
        lightsApplyTurned(&v, gReflectMatrix, 1);
        modelDrawFlags(0xE, gBody1, gBody2, (s16)s, gOt, 0, 0, (s32)buf, 0, 0x808080);
        break;
    case 3:
        actorTextureReset();
        gFogOn = 0;
        actorSetFlags(k, ACTOR_HIDDEN);
        actorClearFlags(gMonsterActor, ACTOR_HIDDEN);
        gMonsterActor->pos = k->pos;
        gMonsterActor->rot = k->rot;
        gMonsterActor->loop = 0;
        if (waitScriptMotion(gMonsterActor, 0) != 0) {
            actorClearMoreMotions(gMonsterActor);
            actorStartMotion(gMonsterActor, 1, 0x1E);
            actorUpdateMotion(gMonsterActor);
            gStep = 4;
            gStepTime = 0;
        }
        break;
    case 4:
        gMonsterActor->loop = 1;
        break;
    }
    if (gFrames != 0) {
        gTextureShift = (gTextureShift + 1) & 0x3F;
        rc.x = gTextureShift + 0x240;
        rc.y = 0x180;
        rc.w = 0x40 - gTextureShift;
        rc.h = 0x80;
        MoveImage(&rc, 0x140, 0x180);
        DrawSync(0);
        if (gTextureShift != 0) {
            rc.x = 0x240;
            rc.y = 0x180;
            rc.w = gTextureShift;
            rc.h = 0x80;
            MoveImage(&rc, 0x180 - gTextureShift, 0x180);
            DrawSync(0);
        }
    }
}

void programEnd(void) {
    Actor *temp_s1;
    BattleChar *temp_v0;

    if (gPictureBuffer != 0) {
        memFree((void *)gPictureBuffer);
    }
    temp_v0 = lookupCaster(0);
    temp_s1 = temp_v0->actor;
    gWho = temp_v0;
    actorClearMoreMotions(temp_s1);
    actorStartMotion(temp_s1, 1, 0x14);
    actorUpdateMotion(temp_s1);
    actorSetMeshFlags(temp_s1, 3, 1);
    actorTextureReset();
    temp_s1->loop = 1;
    toolsRemoveCommands(gEffectCommands);
    gPauseAllowed = 1;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gPictureBuffer);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gEffectCommands);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gStepTime);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gStep);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gMonsterLoaded);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gTextureShift);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gBody0);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gBody1);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gBody2);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gWho);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gMonsterActor);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", gMonsterFile);
