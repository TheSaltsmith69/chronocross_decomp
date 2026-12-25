#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C68DC, see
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
extern s32 D_801C68D8;
extern u8 D_801C68DC[];
extern s32 D_801C696C;
extern u32 D_801C6970;
extern s32 D_801C6974;
extern s32 D_801C6978;
extern Model *D_801C697C;
extern Model *D_801C6980;
extern Model *D_801C6984;
extern BattleChar *D_801C698C;
extern Actor *D_801C6990;
extern s32 D_801C6994;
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
        D_801C68D8 = (s32)sectorBufferAlloc(0x20, 0);
        fileSetDirectory(0xB);
        imagesLoadFile(0x53, (SectorBuffer *)D_801C68D8, 0, 0, 0, 0, 0, 0, 0);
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
    D_801C6994 = temp_v0;
    fileLoad(temp_s0, (void *)temp_v0, 0);
    D_801C6974 = 1;
}

void commandMonInit() {
    Actor *temp_v0;

    actorFileToPointers((void *)D_801C6994);
    temp_v0 = actorCreate((void *)D_801C6994, 0);
    D_801C6990 = temp_v0;
    actorSetTexture(temp_v0, 1, 0, 0x200, 0x100);
    actorSetClut(D_801C6990, 0x100, 0xEC);
    actorSetMotionSpeed(D_801C6990, 0x40);
    actorMoveUvDown(D_801C6990);
    actorClearFlags(D_801C6990, ACTOR_SHADOW);
    actorStartMotion(D_801C6990, 0xD, 0);
    actorBoneMatrices(D_801C6990);
    actorWorldMatrices(D_801C6990);
    actorUpdateMotion(D_801C6990);
    D_801C6974 = 1;
    D_801C6990->h2A = 0x40;
}

/* Never used. */
void newFormFree(void) {
    if (D_801C6974 != 0) {
        actorFree(D_801C6990);
        memFree((void *)D_801C6994);
    }
    D_801C6974 = 0;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C687C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6888);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6894);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68A0);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68AC);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68B0);

void programStart(void) {
    BattleChar *ac;
    Actor *k;
    void *t;

    gPauseAllowed = 0;
    ac = lookupCaster(0);
    k = ac->actor;
    D_801C698C = ac;
    D_801C696C = 0;
    D_801C697C = resourceData(resourceFind(0xE, 0x30646F62));
    D_801C6980 = resourceData(resourceFind(0xE, 0x31646F62));
    D_801C6984 = resourceData(resourceFind(0xE, 0x32646F62));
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
    toolsAddCommands(D_801C68DC);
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

    D_801C696C += gFrames;
    s = D_801C696C << 5;
    D_801C698C = lookupCaster(0);
    k = D_801C698C->actor;
    v.vx = k->pos.vx >> 12;
    v.vy = k->pos.vy >> 12;
    v.vz = k->pos.vz >> 12;
    switch (D_801C6970) {
    case 0:
        if (waitScriptMotion(k, 0) != 0) {
            D_801C6970 = 1;
            D_801C696C = 0;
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
            D_801C696C = 0;
            D_801C6970 = 2;
        }
        lightsApplyTurned(&v, gReflectMatrix, 1);
        modelDrawFlags(0xE, D_801C697C, D_801C6980, (s16)s, gOt, 0, 0, (s32)buf, 0, 0x808080);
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
            D_801C696C = 0;
            D_801C6970 = 3;
            D_801C698C = lookupChar(1);
            D_801C6990 = D_801C698C->actor;
            t = resourceData(resourceFind(0x19, 0x31307865));
            actorClearMoreMotions(D_801C6990);
            actorSetMoreMotions(D_801C6990, t);
            actorStartMotion(D_801C6990, 0x80, 1);
            actorUpdateMotion(D_801C6990);
        }
        lightsApplyTurned(&v, gReflectMatrix, 1);
        modelDrawFlags(0xE, D_801C6980, D_801C6984, (s16)s, gOt, 0, 0, (s32)buf, 0, 0x808080);
        break;
    case 3:
        actorTextureReset();
        gFogOn = 0;
        actorSetFlags(k, ACTOR_HIDDEN);
        actorClearFlags(D_801C6990, ACTOR_HIDDEN);
        D_801C6990->pos = k->pos;
        D_801C6990->rot = k->rot;
        D_801C6990->loop = 0;
        if (waitScriptMotion(D_801C6990, 0) != 0) {
            actorClearMoreMotions(D_801C6990);
            actorStartMotion(D_801C6990, 1, 0x1E);
            actorUpdateMotion(D_801C6990);
            D_801C6970 = 4;
            D_801C696C = 0;
        }
        break;
    case 4:
        D_801C6990->loop = 1;
        break;
    }
    if (gFrames != 0) {
        D_801C6978 = (D_801C6978 + 1) & 0x3F;
        rc.x = D_801C6978 + 0x240;
        rc.y = 0x180;
        rc.w = 0x40 - D_801C6978;
        rc.h = 0x80;
        MoveImage(&rc, 0x140, 0x180);
        DrawSync(0);
        if (D_801C6978 != 0) {
            rc.x = 0x240;
            rc.y = 0x180;
            rc.w = D_801C6978;
            rc.h = 0x80;
            MoveImage(&rc, 0x180 - D_801C6978, 0x180);
            DrawSync(0);
        }
    }
}

void programEnd(void) {
    Actor *temp_s1;
    BattleChar *temp_v0;

    if (D_801C68D8 != 0) {
        memFree((void *)D_801C68D8);
    }
    temp_v0 = lookupCaster(0);
    temp_s1 = temp_v0->actor;
    D_801C698C = temp_v0;
    actorClearMoreMotions(temp_s1);
    actorStartMotion(temp_s1, 1, 0x14);
    actorUpdateMotion(temp_s1);
    actorSetMeshFlags(temp_s1, 3, 1);
    actorTextureReset();
    temp_s1->loop = 1;
    toolsRemoveCommands(D_801C68DC);
    gPauseAllowed = 1;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68D8);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68DC);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C696C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6970);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6974);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6978);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C697C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6980);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6984);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C698C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6990);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6994);
