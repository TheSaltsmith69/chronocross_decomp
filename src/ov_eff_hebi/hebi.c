#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ZETUEN_KILL_GENERATER = 0x100,   /* g target */
    EFC_RELOAD_ALL = 0x101,
};

extern void *gSoundFile;
extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void genParticlesEnd(void *gen);
void genParticlesEndFree(void *gen);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    Resource *res;

    switch (mode) {
    case EFC_RELOAD_ALL:
        effectEnd();
        partyLoadAgain();
        break;
    case EFC_ZETUEN_KILL_GENERATER:
        if (msg->w[2] != 0) {
            s32 k = msg->w[2];

            res = 0;
            while ((res = resourceFindNext(res, 0xA, k)) != 0) {
                genParticlesEndFree(resourceData(res));
            }
        }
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

/* Start: take the last of the party out of the memory, load the sounds there and start the timeline "init". */
void programStart(void) {
    void *buf;

    partyTakeAway(1);
    fileSetDirectory(0xB);
    buf = memAlloc(fileSize(8), 1, 1);
    gSoundFile = buf;
    fileLoad(8, buf, 0);
    toolsAddCommands(gEffectCommands);
    timelineStartByName(0x74696E69);
}

/* Every frame: once the sounds are loaded, give them to the sound driver and start the script. */
void programFrame(void) {
    if ((gSoundFile != 0) && (filesLoading() == 0)) {
        instrumentsLoad(gSoundFile, 1);
        effectScriptStart();
        memFree(gSoundFile);
        gSoundFile = 0;
    }
}

/* Remove the particles of the particle generator `gen` that have a life time. */
void genParticlesEnd(void *gen) {
    Task *task;
    Particle *particle;

    genSetOff(gen, 1);
retry:
    task = (Task *)(gTaskMemory + 1);
    while (task->next != 0) {
        if (task->used && task->func == particleTask) {
            particle = (Particle *)task->data;
            if (particle->gen == gen && particle->life != 0) {
                particle->life = 1;
                task->data[0] = 0;
                particle->y = 0;
                particle->z = 0;
                particleEnd(particle);
                goto retry;
            }
        }
        task = (Task *)(task->next * 4 + (s32)gTaskMemory);
    }
}

/* End the particles of the particle generator `gen` that have a life time; what follows them starts where its own script
 * says (PF_CHILD_FREE). */
void genParticlesEndFree(void *gen) {
    Task *task;
    Particle *particle;
    u32 *base;

    genSetOff(gen, 1);
    base = gTaskMemory;
    task = (Task *)(base + 1);
    if (task->next != 0) {
        /* FAKE: values kept in variables, set in this order, to get the original registers */
        void *func = particleTask;
        s16 one = 1;
        s32 flag = 0x40000;   /* PF_CHILD_FREE */
        u32 start = (u32)base;

        do {
            if (task->used) {
                particle = (Particle *)task->data;
                if (task->func == func && particle->gen == gen && particle->life != 0) {
                    particle->life = one;
                    particle->flags |= flag;
                }
            }
            task = (Task *)(task->next * 4 + start);
        } while (task->next != 0);
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
