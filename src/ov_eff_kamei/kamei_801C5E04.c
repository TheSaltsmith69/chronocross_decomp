#include "effect.h"

extern u8 D_8006B30C;
extern MATRIX *D_8007E86C;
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

void func_801C5FD0(s32 arg0);
void func_801C6048();
void func_801C6124(void);
void func_801C6174(void);
void func_801C6328(void);
void func_801C67E0(void);

s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        D_801C68D8 = (s32)func_80048B44(0x20, 0);
        func_8004582C(0xB);
        func_80048E6C(0x53, (SectorBuffer *)D_801C68D8, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0x101:
        func_80041C0C(D_800DDEE8);
        func_8003D504(D_800DDEE8);
        func_8004582C(0xB);
        func_8003D070(func_80044924(0x54), D_800DDEE8);
        func_80045F14(0x54, D_800DDEE8, 0);
        break;
    case 0x102:
        func_80041AEC(D_800DDEE8);
        func_80042004(D_800DDEE8);
        func_80041FD4(D_800DDEE8);
        func_80042214(D_800DDEE8);
        break;
    case 0x103:
        func_801C5FD0(0x5B);
        break;
    case 0x104:
        func_801C6048(0x5B);
        break;
    case 0:
        func_801C6174();
        break;
    case 1:
        func_801C6328();
        break;
    case 2:
        func_801C67E0();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5FD0(s32 arg0) {
    s32 temp_s0;
    s32 temp_v0;

    func_8004582C(0xE);
    temp_s0 = (arg0 * 3) + 0xC3;
    temp_v0 = (s32)func_8003D8F4(func_80044924(temp_s0), 1, 6);
    D_801C6994 = temp_v0;
    func_80045F14(temp_s0, (void *)temp_v0, 0);
    D_801C6974 = 1;
}

void func_801C6048() {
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

void func_801C6124(void) {
    if (D_801C6974 != 0) {
        actorFree(D_801C6990);
        func_8003D504((void *)D_801C6994);
    }
    D_801C6974 = 0;
}

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C687C);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6888);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C6894);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68A0);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68AC);

INCLUDE_RODATA("asm/ov_eff_kamei/nonmatchings/kamei_801C5E04", D_801C68B0);

void func_801C6174(void) {
    BattleChar *ac;
    Actor *k;
    void *t;

    D_8006B43E = 0;
    ac = lookupCaster(0);
    k = ac->actor;
    D_801C698C = ac;
    D_801C696C = 0;
    D_801C697C = func_80041F6C(func_80041F0C(0xE, 0x30646F62));
    D_801C6980 = func_80041F6C(func_80041F0C(0xE, 0x31646F62));
    D_801C6984 = func_80041F6C(func_80041F0C(0xE, 0x32646F62));
    t = func_80041F6C(func_80041F0C(0x19, 0x30307865));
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
    func_80029C68(D_801C68DC);
    effectScriptStart();
}

void func_801C6328(void) {
    u8 buf[8];
    SVECTOR r;
    MATRIX m2;
    MATRIX m1;
    SVECTOR v;
    RECT rc;
    Actor *k;
    s32 s;
    void *t;

    D_801C696C += D_1F800010;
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
        D_8007E86C = &m1;
        CompMatrix(D_8007ED6C, &m1, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        if (s > 0x1000) {
            s = 0x1000;
            D_801C696C = 0;
            D_801C6970 = 2;
        }
        lightsApplyTurned(&v, D_8007E86C, 1);
        modelDrawFlags(0xE, D_801C697C, D_801C6980, (s16)s, D_8007EE0C, 0, 0, (s32)buf, 0, 0x808080);
        break;
    case 2:
        r = k->rot;
        RotMatrixXZY(&r, &m1);
        m1.t[0] = k->pos.vx >> 12;
        m1.t[1] = k->pos.vy >> 12;
        m1.t[2] = k->pos.vz >> 12;
        D_8007E86C = &m1;
        CompMatrix(D_8007ED6C, &m1, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        if (s > 0x1000) {
            s = 0x1000;
            D_801C696C = 0;
            D_801C6970 = 3;
            D_801C698C = lookupChar(1);
            D_801C6990 = D_801C698C->actor;
            t = func_80041F6C(func_80041F0C(0x19, 0x31307865));
            actorClearMoreMotions(D_801C6990);
            actorSetMoreMotions(D_801C6990, t);
            actorStartMotion(D_801C6990, 0x80, 1);
            actorUpdateMotion(D_801C6990);
        }
        lightsApplyTurned(&v, D_8007E86C, 1);
        modelDrawFlags(0xE, D_801C6980, D_801C6984, (s16)s, D_8007EE0C, 0, 0, (s32)buf, 0, 0x808080);
        break;
    case 3:
        actorTextureReset();
        D_8006B30C = 0;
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
    if (D_1F800010 != 0) {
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

void func_801C67E0(void) {
    Actor *temp_s1;
    BattleChar *temp_v0;

    if (D_801C68D8 != 0) {
        func_8003D504((void *)D_801C68D8);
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
    func_80029C94(D_801C68DC);
    D_8006B43E = 1;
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
