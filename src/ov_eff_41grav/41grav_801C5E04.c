#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_PUSH = 0x180,   /* s VELOCITY, s DMY */
    EFC_OHHH = 0x181,   /* s VELOCITY, s DMY */
    EFC_DROP = 0x182,
    EFC_DEAD = 0x183,
    LANDED = 0x184      /* not a command: after DROP, on the ground */
};

extern SVECTOR gCameraPos;
extern u8 gEffectCommands[];
extern s32 gUnused6790;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern BattleChar *gWho; /* the character being worked on */
extern VECTOR gTargetSpeed;
extern s32 gPullStrength;
extern VECTOR gTargetPlaceBefore;
extern SVECTOR gTargetTurnBefore;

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
    gWho = p;
    p2 = lookupCaster(0);
    r = p2->actor;
    gWho = p2;
    gTargetSpeed.vx = q->pos.vx - r->pos.vx;
    gTargetSpeed.vy = q->pos.vy - r->pos.vy;
    gTargetSpeed.vz = q->pos.vz - r->pos.vz;
    gTargetSpeed.vx = (gTargetSpeed.vx * n) >> 12;
    gTargetSpeed.vy = (gTargetSpeed.vy * n) >> 12;
    gTargetSpeed.vz = (gTargetSpeed.vz * n) >> 12;
    gCommandNow = 0x180;
    actorStartMotion(q, 5, 1);
}

void commandOhhh(EffectMsg *arg0) {
    Actor *temp_s0;
    BattleChar *temp_v0;

    temp_v0 = lookupTarget(0);
    temp_s0 = temp_v0->actor;
    gWho = temp_v0;
    actorClearFlags(temp_s0, ACTOR_SHADOW);
    gCommandNow = 0x181;
    gPullStrength = (s32) arg0->h[4];
    actorStartMotion(temp_s0, 6, 0xA);
}

void commandDrop() {
    BattleChar *p = lookupTarget(0);
    Actor *q;
    gWho = p;
    q = p->actor;
    gCommandNow = 0x182;
    actorStartMotion(q, 8, 0xA);
}

void commandDead() {
    BattleChar *p = lookupTarget(0);
    Actor *q = p->actor;
    gWho = p;
    actorClearFlags(q, ACTOR_HIDDEN);
    actorSetFlags(q, ACTOR_SHADOW);
    q->pos.vy = 0xFF000000;
    q->pos.vx = gTargetPlaceBefore.vx;
    gPullStrength = 0x190;
    gCommandNow = 0x183;
    q->pos.vz = gTargetPlaceBefore.vz;
    q->rot = gTargetTurnBefore;
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNameDead);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNameDrop);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNameOhhh);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gLabelsPush);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTypesPush);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNamePush);

void programStart(void) {
    BattleChar *p;
    Actor *q;
    gUnused6790 = 0;
    p = lookupTarget(0);
    gWho = p;
    q = p->actor;
    gTargetPlaceBefore = q->pos;
    gTargetTurnBefore = q->rot;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
    BattleChar *p = lookupTarget(0);
    s32 t = gCommandNow;
    Actor *q;
    Resource *n;
    void *d;

    gWho = p;
    q = p->actor;
    t -= 0x180;
    switch (t + 0x180) {
    case EFC_PUSH:
        q->pos.vx += gTargetSpeed.vx * gFrames;
        q->pos.vy += gTargetSpeed.vy * gFrames;
        q->pos.vz += gTargetSpeed.vz * gFrames;
        break;
    case EFC_OHHH:
        gTargetSpeed.vx = ((gCameraPos.vx << 12) - q->pos.vx) >> 12;
        gTargetSpeed.vy = ((gCameraPos.vy << 12) - q->pos.vy) >> 12;
        gTargetSpeed.vz = ((gCameraPos.vz << 12) - q->pos.vz) >> 12;
        VectorNormal(&gTargetSpeed, &gTargetSpeed);
        gTargetSpeed.vx *= gPullStrength;
        gTargetSpeed.vy *= gPullStrength;
        gTargetSpeed.vz *= gPullStrength;
        q->pos.vx += gTargetSpeed.vx * gFrames;
        q->pos.vy += gTargetSpeed.vy * gFrames;
        q->pos.vz += gTargetSpeed.vz * gFrames;
        q->rot.vx += gFrames * 10;
        q->rot.vy += gFrames * 30;
        q->rot.vz += gFrames * 40;
        break;
    case EFC_DROP:
        gTargetSpeed.vx = ((gCameraPos.vx << 12) - q->pos.vx) >> 12;
        gTargetSpeed.vy = ((gCameraPos.vy << 12) - q->pos.vy) >> 12;
        gTargetSpeed.vz = ((gCameraPos.vz << 12) - q->pos.vz) >> 12;
        VectorNormal(&gTargetSpeed, &gTargetSpeed);
        gTargetSpeed.vx *= gPullStrength;
        gTargetSpeed.vy *= gPullStrength;
        gTargetSpeed.vz *= gPullStrength;
        q->pos.vx += gTargetSpeed.vx * gFrames;
        q->pos.vy += gTargetSpeed.vy * gFrames;
        q->pos.vz += gTargetSpeed.vz * gFrames;
        q->rot.vx += gFrames * 50;
        q->rot.vy += gFrames * 100;
        q->rot.vz += gFrames * 140;
        if (q->pos.vy < -10000) {
            q->pos.vy = -10000;
        }
        break;
    case EFC_DEAD:
        q->pos.vx = gTargetPlaceBefore.vx;
        q->pos.vz = gTargetPlaceBefore.vz;
        q->pos.vy += (gPullStrength * gFrames) << 12;
        gPullStrength += 30;
        if (q->pos.vy > 0) {
            q->pos.vy = 0;
            gCommandNow = LANDED;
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

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gEffectCommands);

s32 gUnused6790 RODATA = 0;

void programEnd(void) { BattleChar *o = lookupTarget(0); Actor *p = o->actor; gWho = o; *(VECTOR *)((u8 *)p + 0x84) = gTargetPlaceBefore; *(SVECTOR *)((u8 *)p + 0xA4) = gTargetTurnBefore; actorClearFlags(p, ACTOR_HIDDEN); toolsRemoveCommands(gEffectCommands); }

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gCommandNow);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gWho);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTargetSpeed);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gPullStrength);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTargetPlaceBefore);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTargetTurnBefore);
