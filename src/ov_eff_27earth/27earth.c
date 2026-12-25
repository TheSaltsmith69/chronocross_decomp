#include "effect.h"

typedef struct {
    u16 code, x, y, z;
} PlaceCommand;
typedef struct {
    u32 a : 26;
    u32 f : 1;
} FlagWord;
typedef struct {
    u16 x, y, z, w;
} Turn;
typedef struct {
    u8 pad0[0x8];
    s32 pad8;
    u8 who;               /* 0x0C */
} LinkedResource;

extern s32 gFramesNow;
extern s16 gTurn;
extern BattleChar *gWho; /* the character being worked on */

void programStart(void);
void genTurnDirection(Resource *res);
void genTurnRotation(Resource *gen);
void particlePointSet(Resource *gen, SVECTOR *point);
void genAttachToCaster(Resource *gen);
void gensPrepare(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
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

/* Start: for a caster on the enemy side turn the particles around; start the script. */
void programStart(void) {
    gFramesNow = 0;
    gWho = lookupCaster(0);
    if (gWho->model & 0x8000) {
        gTurn = 0x800;
    }
    gensPrepare();
    effectScriptStart();
}

/* Turn vector 8 of the model by angle gTurn. */
void genTurnDirection(Resource *res) {
    SVECTOR dir, b;
    PlaceCommand *command = particleFindCommand(((ParticleGen *)resourceData(res))->script, 8);

    dir.vx = command->x;
    dir.vy = command->y;
    dir.vz = command->z;
    b.vx = (dir.vz * rsin(gTurn) + dir.vx * rcos(gTurn)) >> 12;
    b.vz = (dir.vz * rcos(gTurn) - dir.vx * rsin(gTurn)) >> 12;
    b.vy = dir.vy;
    command->x = b.vx;
    command->y = b.vy;
    command->z = b.vz;
}

/* If the particles have a turn of their own (command 0x19), turn it around too for a caster on the other side. */
void genTurnRotation(Resource *gen) {
    Turn v;
    FlagWord u;
    u8 *turnBytes;
    u8 *command = (u8 *)((u16 *)particleFindCommand(((ParticleGen *)resourceData(gen))->script, 6) + 2);
    turnBytes = (u8 *)&u;
    turnBytes[0] = command[0];
    turnBytes[1] = command[1];
    turnBytes[2] = command[2];
    turnBytes[3] = command[3];
    if (u.f) {
        u16 *turnCommand = particleFindCommand(((ParticleGen *)resourceData(gen))->script, 0x19);
        v.x = turnCommand[1];
        v.y = turnCommand[2];
        v.z = turnCommand[3];
        v.y += gTurn;
        turnCommand[1] = v.x;
        turnCommand[2] = v.y;
        turnCommand[3] = v.z;
    }
}

/* Change the point in command 0xA of the script of a particle generator. */
void particlePointSet(Resource *gen, SVECTOR *point) {
    u8 *command;
    command = particleFindCommand((u8 *)*((s32 *) ((resourceData(gen)) + 0x14)), 0xA);
    *((u16 *) (command + 2)) = (u16) ((u16)point->vx);
    *((u16 *) (command + 4)) = (u16) ((u16)point->vy);
    *((u16 *) (command + 6)) = (u16) ((u16)point->vz);
}

/* The particle generator gen moves with the caster. */
void genAttachToCaster(Resource *gen) {
    *(s8 *)((particleFindCommand((u8 *)*(s32 *)((resourceData(gen)) + 0x14), 0x39)) + 2) = 0;
}

/* Get all particles of the effect ready: attach them to the caster and turn them the way it looks. */
void gensPrepare(void) {
    Resource *res = 0;
    SVECTOR r;

    memset(&r, 0, 8);
    while ((res = fileFindNextResource(res, 0xA, 0, gEffectFile->flags & 0x3F)) != 0) {
        genAttachToCaster(res);
        genTurnDirection(res);
        genTurnRotation(res);
    }
    res = 0;
    while ((res = fileFindNextResource(res, 0xC, 0, gEffectFile->flags & 0x3F)) != 0) {
        ((LinkedResource *)resourceData(res))->who = 0xC;
    }
    res = resourceFind(0xA, 0x74656774);
    if (gTurn != 0) {
        r.vx = -1;
    } else {
        r.vx = 1;
    }
    particlePointSet(res, &r);
}

/* Every frame: note how many frames went by. */
void programFrame(void) { gFramesNow = gFrames; }

/* Nothing to clean up. */
void programEnd(void) {
}
