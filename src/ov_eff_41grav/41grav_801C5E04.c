#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6718, see
 * docs/effect_commands.md). */
enum {
    EFC_PUSH = 0x180,   /* s VELOCITY, s DMY */
    EFC_OHHH = 0x181,   /* s VELOCITY, s DMY */
    EFC_DROP = 0x182,
    EFC_DEAD = 0x183,
    LANDED = 0x184      /* not a command: after DROP, on the ground */
};

extern SVECTOR D_8006B214;
extern u8 D_801C6718[];
extern s32 D_801C6790;
extern s32 D_801C6794;
extern BattleChar *D_801C67A0;
extern VECTOR D_801C67AC;
extern s32 D_801C67BC;
extern VECTOR D_801C67CC;
extern SVECTOR D_801C67DC;

void commandPush(EffectMsg *a0);
void commandOhhh(EffectMsg *arg0);
void commandDrop();
void commandDead();
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_PUSH/EFC_OHHH/EFC_DROP/EFC_DEAD run the effects,
 * others go to the default handler. Modes 0, EFC_PUSH, EFC_OHHH, EFC_DROP, EFC_DEAD, 1 return `ret` unset (the
 * original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_PUSH:
        commandPush(arg1);
        break;
    case EFC_OHHH:
        commandOhhh(arg1);
        break;
    case EFC_DROP:
        commandDrop(arg1);
        break;
    case EFC_DEAD:
        commandDead(arg1);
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

void commandPush(EffectMsg *a0) {
    s32 n = a0->h[4];
    BattleChar *p, *p2;
    Actor *q, *r;
    p = lookupTarget(0);
    q = p->actor;
    D_801C67A0 = p;
    p2 = lookupCaster(0);
    r = p2->actor;
    D_801C67A0 = p2;
    D_801C67AC.vx = q->pos.vx - r->pos.vx;
    D_801C67AC.vy = q->pos.vy - r->pos.vy;
    D_801C67AC.vz = q->pos.vz - r->pos.vz;
    D_801C67AC.vx = (D_801C67AC.vx * n) >> 12;
    D_801C67AC.vy = (D_801C67AC.vy * n) >> 12;
    D_801C67AC.vz = (D_801C67AC.vz * n) >> 12;
    D_801C6794 = 0x180;
    actorStartMotion(q, 5, 1);
}

void commandOhhh(EffectMsg *arg0) {
    Actor *temp_s0;
    BattleChar *temp_v0;

    temp_v0 = lookupTarget(0);
    temp_s0 = temp_v0->actor;
    D_801C67A0 = temp_v0;
    actorClearFlags(temp_s0, ACTOR_SHADOW);
    D_801C6794 = 0x181;
    D_801C67BC = (s32) arg0->h[4];
    actorStartMotion(temp_s0, 6, 0xA);
}

void commandDrop() {
    BattleChar *p = lookupTarget(0);
    Actor *q;
    D_801C67A0 = p;
    q = p->actor;
    D_801C6794 = 0x182;
    actorStartMotion(q, 8, 0xA);
}

void commandDead() {
    BattleChar *p = lookupTarget(0);
    Actor *q = p->actor;
    D_801C67A0 = p;
    actorClearFlags(q, ACTOR_HIDDEN);
    actorSetFlags(q, ACTOR_SHADOW);
    q->pos.vy = 0xFF000000;
    q->pos.vx = D_801C67CC.vx;
    D_801C67BC = 0x190;
    D_801C6794 = 0x183;
    q->pos.vz = D_801C67CC.vz;
    q->rot = D_801C67DC;
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66D4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66DC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66F8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66FC);

void programStart(void) {
    BattleChar *p;
    Actor *q;
    D_801C6790 = 0;
    p = lookupTarget(0);
    D_801C67A0 = p;
    q = p->actor;
    D_801C67CC = q->pos;
    D_801C67DC = q->rot;
    toolsAddCommands(D_801C6718);
    effectScriptStart();
}

void programFrame(void) {
    BattleChar *p = lookupTarget(0);
    s32 t = D_801C6794;
    Actor *q;
    Resource *n;
    void *d;

    D_801C67A0 = p;
    q = p->actor;
    t -= 0x180;
    switch (t + 0x180) {
    case EFC_PUSH:
        q->pos.vx += D_801C67AC.vx * D_1F800010;
        q->pos.vy += D_801C67AC.vy * D_1F800010;
        q->pos.vz += D_801C67AC.vz * D_1F800010;
        break;
    case EFC_OHHH:
        D_801C67AC.vx = ((D_8006B214.vx << 12) - q->pos.vx) >> 12;
        D_801C67AC.vy = ((D_8006B214.vy << 12) - q->pos.vy) >> 12;
        D_801C67AC.vz = ((D_8006B214.vz << 12) - q->pos.vz) >> 12;
        VectorNormal(&D_801C67AC, &D_801C67AC);
        D_801C67AC.vx *= D_801C67BC;
        D_801C67AC.vy *= D_801C67BC;
        D_801C67AC.vz *= D_801C67BC;
        q->pos.vx += D_801C67AC.vx * D_1F800010;
        q->pos.vy += D_801C67AC.vy * D_1F800010;
        q->pos.vz += D_801C67AC.vz * D_1F800010;
        q->rot.vx += D_1F800010 * 10;
        q->rot.vy += D_1F800010 * 30;
        q->rot.vz += D_1F800010 * 40;
        break;
    case EFC_DROP:
        D_801C67AC.vx = ((D_8006B214.vx << 12) - q->pos.vx) >> 12;
        D_801C67AC.vy = ((D_8006B214.vy << 12) - q->pos.vy) >> 12;
        D_801C67AC.vz = ((D_8006B214.vz << 12) - q->pos.vz) >> 12;
        VectorNormal(&D_801C67AC, &D_801C67AC);
        D_801C67AC.vx *= D_801C67BC;
        D_801C67AC.vy *= D_801C67BC;
        D_801C67AC.vz *= D_801C67BC;
        q->pos.vx += D_801C67AC.vx * D_1F800010;
        q->pos.vy += D_801C67AC.vy * D_1F800010;
        q->pos.vz += D_801C67AC.vz * D_1F800010;
        q->rot.vx += D_1F800010 * 50;
        q->rot.vy += D_1F800010 * 100;
        q->rot.vz += D_1F800010 * 140;
        if (q->pos.vy < -10000) {
            q->pos.vy = -10000;
        }
        break;
    case EFC_DEAD:
        q->pos.vx = D_801C67CC.vx;
        q->pos.vz = D_801C67CC.vz;
        q->pos.vy += (D_801C67BC * D_1F800010) << 12;
        D_801C67BC += 30;
        if (q->pos.vy > 0) {
            q->pos.vy = 0;
            D_801C6794 = LANDED;
            n = 0;
            while ((n = resourceFindNext(n, 0x1A, 0x64616564)) != 0) {
                d = resourceData(n);
            }
            scriptSetMore(q, d);
            scriptStart(q, 0x80, 7);
        }
        actorBoneMatrices(q);
        actorWorldMatrices(q);
        actorGetBox(q, &q->min, &q->max);
        break;
    case LANDED:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6718);

s32 D_801C6790 RODATA = 0;

void programEnd(void) { BattleChar *o = lookupTarget(0); Actor *p = o->actor; D_801C67A0 = o; *(VECTOR *)((u8 *)p + 0x84) = D_801C67CC; *(SVECTOR *)((u8 *)p + 0xA4) = D_801C67DC; actorClearFlags(p, ACTOR_HIDDEN); toolsRemoveCommands(D_801C6718); }

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6794);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67A0);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67AC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67BC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67DC);
