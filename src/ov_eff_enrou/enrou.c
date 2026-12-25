#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ZETUEN_KILL_GENERATER = 0x100,   /* g target */
};

extern Resource *gOpenFile;
extern u8 gEffectCommands[];

void programStart(void);
void programEnd(void);
void programFrame(void);
void genParticlesEnd(void *gen);
void genParticlesEndFree(void *gen);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    Resource *res;

    switch (mode) {
    case 0x6A:
        if (gOpenFile != 0) {
            fileClose(gOpenFile);
            memFree(gOpenFile);
            gOpenFile = 0;
        }
        ret = effectCommand(0x6A, msg);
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

/* Start: add the commands, unpack and open the file inside the effect's file and start the script. */
void programStart(void) {
    Resource *res;
    Resource *copy;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    res = resourceFind(0x25, 0x65726874);
    if (res != 0) {
        copy = unpackNew(resourceData(res), 0);
        gOpenFile = copy;
        fileOpen(copy);
        fileUseAll(gOpenFile);
        fileDropAfterDraw(gOpenFile);
        fileMakeAll(gOpenFile);
    }
}

/* End: take the commands away and close the unpacked file. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    if (gOpenFile != 0) {
        fileClose(gOpenFile);
        memFree(gOpenFile);
        gOpenFile = 0;
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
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
