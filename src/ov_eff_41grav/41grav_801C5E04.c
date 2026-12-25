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

void commandPush(EffectMsg *msg);
void commandOhhh(EffectMsg *msg);
void commandDrop();
void commandDead();
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_PUSH/EFC_OHHH/EFC_DROP/EFC_DEAD run the effects,
 * others go to the default handler. Modes 0, EFC_PUSH, EFC_OHHH, EFC_DROP, EFC_DEAD, 1 return `ret` unset (the
 * original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_PUSH:
        commandPush(msg);
        break;
    case EFC_OHHH:
        commandOhhh(msg);
        break;
    case EFC_DROP:
        commandDrop(msg);
        break;
    case EFC_DEAD:
        commandDead(msg);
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

/* Command PUSH: the target is pushed away from the caster. */
void commandPush(EffectMsg *msg) {
    s32 n = msg->h[4];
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

/* Command OHHH: the target loses its shadow and is pulled to the camera. */
void commandOhhh(EffectMsg *msg) {
    Actor *actor;
    BattleChar *target;

    target = lookupTarget(0);
    actor = target->actor;
    gWho = target;
    actorClearFlags(actor, ACTOR_SHADOW);
    gCommandNow = 0x181;
    gPullStrength = (s32) msg->h[4];
    actorStartMotion(actor, 6, 0xA);
}

/* Command DROP: the target is pulled to the camera while it tumbles. */
void commandDrop() {
    BattleChar *target = lookupTarget(0);
    Actor *actor;
    gWho = target;
    actor = target->actor;
    gCommandNow = 0x182;
    actorStartMotion(actor, 8, 0xA);
}

/* Command DEAD: put the target high above its old place, from where it falls. */
void commandDead() {
    BattleChar *target = lookupTarget(0);
    Actor *actor = target->actor;
    gWho = target;
    actorClearFlags(actor, ACTOR_HIDDEN);
    actorSetFlags(actor, ACTOR_SHADOW);
    actor->pos.vy = 0xFF000000;
    actor->pos.vx = gTargetPlaceBefore.vx;
    gPullStrength = 0x190;
    gCommandNow = 0x183;
    actor->pos.vz = gTargetPlaceBefore.vz;
    actor->rot = gTargetTurnBefore;
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNameDead);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNameDrop);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNameOhhh);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gLabelsPush);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTypesPush);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gNamePush);

/* Start: remember the place and turn of the target, add the commands and start the script. */
void programStart(void) {
    BattleChar *target;
    Actor *actor;
    gUnused6790 = 0;
    target = lookupTarget(0);
    gWho = target;
    actor = target->actor;
    gTargetPlaceBefore = actor->pos;
    gTargetTurnBefore = actor->rot;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: move the target as the command says: pushed away, pulled to the camera, tumbling, or falling until it
 * lands. */
void programFrame(void) {
    BattleChar *target = lookupTarget(0);
    s32 t = gCommandNow;
    Actor *actor;
    Resource *res;
    void *d;

    gWho = target;
    actor = target->actor;
    t -= 0x180;
    switch (t + 0x180) {
    case EFC_PUSH:
        actor->pos.vx += gTargetSpeed.vx * gFrames;
        actor->pos.vy += gTargetSpeed.vy * gFrames;
        actor->pos.vz += gTargetSpeed.vz * gFrames;
        break;
    case EFC_OHHH:
        gTargetSpeed.vx = ((gCameraPos.vx << 12) - actor->pos.vx) >> 12;
        gTargetSpeed.vy = ((gCameraPos.vy << 12) - actor->pos.vy) >> 12;
        gTargetSpeed.vz = ((gCameraPos.vz << 12) - actor->pos.vz) >> 12;
        VectorNormal(&gTargetSpeed, &gTargetSpeed);
        gTargetSpeed.vx *= gPullStrength;
        gTargetSpeed.vy *= gPullStrength;
        gTargetSpeed.vz *= gPullStrength;
        actor->pos.vx += gTargetSpeed.vx * gFrames;
        actor->pos.vy += gTargetSpeed.vy * gFrames;
        actor->pos.vz += gTargetSpeed.vz * gFrames;
        actor->rot.vx += gFrames * 10;
        actor->rot.vy += gFrames * 30;
        actor->rot.vz += gFrames * 40;
        break;
    case EFC_DROP:
        gTargetSpeed.vx = ((gCameraPos.vx << 12) - actor->pos.vx) >> 12;
        gTargetSpeed.vy = ((gCameraPos.vy << 12) - actor->pos.vy) >> 12;
        gTargetSpeed.vz = ((gCameraPos.vz << 12) - actor->pos.vz) >> 12;
        VectorNormal(&gTargetSpeed, &gTargetSpeed);
        gTargetSpeed.vx *= gPullStrength;
        gTargetSpeed.vy *= gPullStrength;
        gTargetSpeed.vz *= gPullStrength;
        actor->pos.vx += gTargetSpeed.vx * gFrames;
        actor->pos.vy += gTargetSpeed.vy * gFrames;
        actor->pos.vz += gTargetSpeed.vz * gFrames;
        actor->rot.vx += gFrames * 50;
        actor->rot.vy += gFrames * 100;
        actor->rot.vz += gFrames * 140;
        if (actor->pos.vy < -10000) {
            actor->pos.vy = -10000;
        }
        break;
    case EFC_DEAD:
        actor->pos.vx = gTargetPlaceBefore.vx;
        actor->pos.vz = gTargetPlaceBefore.vz;
        actor->pos.vy += (gPullStrength * gFrames) << 12;
        gPullStrength += 30;
        if (actor->pos.vy > 0) {
            actor->pos.vy = 0;
            gCommandNow = LANDED;
            res = 0;
            while ((res = resourceFindNext(res, 0x1A, 0x64616564)) != 0) {
                d = resourceData(res);
            }
            scriptSetMore(actor, d);
            scriptStart(actor, 0x80, 7);
        }
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        actorGetBox(actor, &actor->min, &actor->max);
        break;
    case LANDED:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gEffectCommands);

s32 gUnused6790 RODATA = 0;

/* End: put the target back in its place and show it. */
void programEnd(void) {
    BattleChar *target = lookupTarget(0);
    Actor *actor = target->actor;
    gWho = target;
    *(VECTOR *)((u8 *)actor + 0x84) = gTargetPlaceBefore;
    *(SVECTOR *)((u8 *)actor + 0xA4) = gTargetTurnBefore;
    actorClearFlags(actor, ACTOR_HIDDEN);
    toolsRemoveCommands(gEffectCommands);
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gCommandNow);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gWho);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTargetSpeed);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gPullStrength);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTargetPlaceBefore);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", gTargetTurnBefore);
