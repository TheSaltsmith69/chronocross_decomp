#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_RESET_TARGET_POS = 0x100,    /* the program has no code for it */
};

extern u8 gEffectCommands[];

void particleFlyBack(Particle *particle);
void programStart(void);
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

/* A particle that flies against its speed. */
void particleFlyBack(Particle *particle) {
    s32 stepX = (particle->vx << gGteShift) * gFrames;
    s32 b = (particle->vy << gGteShift) * gFrames;
    s32 stepZ = (particle->vz << gGteShift) * gFrames;

    particle->x -= stepX;
    particle->y -= b;
    particle->z -= stepZ;
    particleDrawModel(particle);
}

/* Start: add the commands, start the script and let the particles "1" fly back. */
void programStart(void) {
    u32 back;
    u16 *r;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    back = (u32)particleFlyBack;
    r = particleFindCommand(((ParticleGen *)resourceData(resourceFind(0xA, 0x31)))->script, 0x48);
    if (r != 0) {
        r[2] = back;
        r[3] = back >> 16;
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
