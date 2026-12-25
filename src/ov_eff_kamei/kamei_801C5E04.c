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

void commandMonRead(s32 number);
void commandMonInit();
void newFormFree(void);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Command MON_READ: load the actor of a monster. */
void commandMonRead(s32 number) {
    s32 file;
    s32 data;

    fileSetDirectory(0xE);
    file = (number * 3) + 0xC3;
    data = (s32)memAlloc(fileSize(file), 1, 6);
    gMonsterFile = data;
    fileLoad(file, (void *)data, 0);
    gMonsterLoaded = 1;
}

/* Command MON_INIT: make the actor of the loaded monster. */
void commandMonInit() {
    Actor *actor;

    actorFileToPointers((void *)gMonsterFile);
    actor = actorCreate((void *)gMonsterFile, 0);
    gMonsterActor = actor;
    actorSetTexture(actor, 1, 0, 0x200, 0x100);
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

/* Start: find the three shapes of the body, let the caster play the motions "ex00" and set up the picture that moves
 * over the body. No pause meanwhile. */
void programStart(void) {
    BattleChar *caster;
    Actor *actor;
    void *t;

    gPauseAllowed = 0;
    caster = lookupCaster(0);
    actor = caster->actor;
    gWho = caster;
    gStepTime = 0;
    gBody0 = resourceData(resourceFind(0xE, 0x30646F62));
    gBody1 = resourceData(resourceFind(0xE, 0x31646F62));
    gBody2 = resourceData(resourceFind(0xE, 0x32646F62));
    t = resourceData(resourceFind(0x19, 0x30307865));
    actorClearMoreMotions(actor);
    actorStartMotion(actor, 1, 1);
    actorUpdateMotion(actor);
    actorClearMoreMotions(actor);
    actorSetMoreMotions(actor, t);
    actorStartMotion(actor, 0x80, 1);
    actorClearMeshFlags(actor, 3, 1);
    actor->loop = 0;
    {
        RECT rect = { 0x240, 0x180, 0x40, 0x80 };

        MoveImage(&rect, 0x140, 0x180);
        DrawSync(0);
        rect.x = 0x100;
        rect.y = 0xED;
        rect.w = 0x100;
        rect.h = 1;
        MoveImage(&rect, 0, 0xEF);
        DrawSync(0);
    }
    actorTextureSet(0x95, 0x3BC0);
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: change the caster in two steps from one shape of the body to the next, then show the monster in its
 * place. The picture on the body moves all the time. */
void programFrame(void) {
    u8 buf[8];
    SVECTOR r;
    MATRIX m2;
    MATRIX m1;
    SVECTOR v;
    RECT rect;
    Actor *actor;
    s32 s;
    void *t;

    gStepTime += gFrames;
    s = gStepTime << 5;
    gWho = lookupCaster(0);
    actor = gWho->actor;
    v.vx = actor->pos.vx >> 12;
    v.vy = actor->pos.vy >> 12;
    v.vz = actor->pos.vz >> 12;
    switch (gStep) {
    case 0:
        if (waitScriptMotion(actor, 0) != 0) {
            gStep = 1;
            gStepTime = 0;
        }
        break;
    case 1:
        actorSetMeshFlags(actor, 3, 1);
        r = actor->rot;
        RotMatrixXZY(&r, &m1);
        m1.t[0] = actor->pos.vx >> 12;
        m1.t[1] = actor->pos.vy >> 12;
        m1.t[2] = actor->pos.vz >> 12;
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
        r = actor->rot;
        RotMatrixXZY(&r, &m1);
        m1.t[0] = actor->pos.vx >> 12;
        m1.t[1] = actor->pos.vy >> 12;
        m1.t[2] = actor->pos.vz >> 12;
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
        actorSetFlags(actor, ACTOR_HIDDEN);
        actorClearFlags(gMonsterActor, ACTOR_HIDDEN);
        gMonsterActor->pos = actor->pos;
        gMonsterActor->rot = actor->rot;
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
        rect.x = gTextureShift + 0x240;
        rect.y = 0x180;
        rect.w = 0x40 - gTextureShift;
        rect.h = 0x80;
        MoveImage(&rect, 0x140, 0x180);
        DrawSync(0);
        if (gTextureShift != 0) {
            rect.x = 0x240;
            rect.y = 0x180;
            rect.w = gTextureShift;
            rect.h = 0x80;
            MoveImage(&rect, 0x180 - gTextureShift, 0x180);
            DrawSync(0);
        }
    }
}

/* End: the caster goes back to motion 1 and its own texture; pausing is allowed again. */
void programEnd(void) {
    Actor *actor;
    BattleChar *caster;

    if (gPictureBuffer != 0) {
        memFree((void *)gPictureBuffer);
    }
    caster = lookupCaster(0);
    actor = caster->actor;
    gWho = caster;
    actorClearMoreMotions(actor);
    actorStartMotion(actor, 1, 0x14);
    actorUpdateMotion(actor);
    actorSetMeshFlags(actor, 3, 1);
    actorTextureReset();
    actor->loop = 1;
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
