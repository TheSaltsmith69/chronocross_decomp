#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_SLOT_ENABLE = 0x100,   /* s slot-speed */
    EFC_SLOT_EXIT = 0x101,
};

typedef struct {
    s16 time, line;
    s32 speed, pos;
    u8 *order;            /* 0x0C */
    s32 number;           /* 0x10 */
    RECT window;
} Reel;

extern s32 gReelSpeed;
extern u8 gSlotOn;
extern RECT gReelPictures[];
extern s32 gReelOrders[];
extern u8 gEffectCommands[];
extern u8 gReelResults[]; /* the picture at which each reel has stopped */
extern s32 gReelsStopped; /* 3: all */

void reelStep(Reel *reel, s32 z);
void reelSpinTask(Reel *reel);
void reelStopTask(Reel *t);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_SLOT_ENABLE sets the flag, EFC_SLOT_EXIT releases
 * the "dr@0".."dr@2" and "dra0".."dra2" resources; others go to the default handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_SLOT_EXIT:
        genStartByName(0x30407264);
        genStartByName(0x31407264);
        genStartByName(0x32407264);
        genEndByName(0x30617264);
        genEndByName(0x31617264);
        genEndByName(0x32617264);
        break;
    case EFC_SLOT_ENABLE:
        gSlotOn = 1;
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

/* Turn a reel by one line: scroll its picture and copy the next line of the symbol in. */
void reelStep(Reel *reel, s32 z) {
    DR_MOVE *moveNew;
    s16 y;
    s32 unused[2];
    RECT rect, b;
    DR_MOVE *move;
    s32 order;
    s16 k = reel->line / 64;

    k %= 21;
    order = reel->order[k];
    gReelResults[reel->number] = order;
    rect = gReelPictures[order];
    rect.h = 1;
    rect.y += reel->line % 64;
    move = (DR_MOVE *)gPacket;
    gPacket = (u8 *)(move + 1);
    SetDrawMove(move, &rect, reel->window.x, reel->window.y + 0xBF);
    AddPrim((u8 *)gOt - (z * 4 - 0x4000) - 0x400, move);
    b = reel->window;
    moveNew = (DR_MOVE *)gPacket;
    gPacket = (u8 *)(moveNew + 1);
    b.h--;
    y = b.y + 1;
    b.y = y;
    SetDrawMove(moveNew, &b, b.x, y - 1);
    AddPrim((u8 *)gOt - (z * 4 - 0x4000) - 0x400, moveNew);
    reel->line++;
}

/* A reel that spins at full speed. */
void reelSpinTask(Reel *reel) {
    s32 k;
    u32 v = reel->pos;
    u16 oldPos = v >> 16;
    reel->time++;
    v += reel->speed * gFrames;
    reel->pos = v;
    for (k = 0; oldPos != (u32)reel->pos >> 16; oldPos++, k++) {
        reelStep(reel, k);
    }
}

/* Slot reel: slow down, step the symbols and stop on one. */
void reelStopTask(Reel *t) {
    u16 i;
    u32 n;

    t->time++;
    t->speed -= gFrames * 0x600;
    if ((u32)t->speed <= 0xFFFF) {
        t->speed = 0x10000;
    }
    i = (u32)t->pos >> 16;
    t->pos += t->speed * gFrames;
    n = 0;
    while (i != ((u32)t->pos >> 16)) {
        reelStep(t, n);
        i++;
        n++;
    }
    n = (s16)(t->line % 64);
    if ((n > 0x40 - gFrames || n < gFrames) && t->speed == 0x10000) {
        taskFree(t);
    }
}

/* Start: start the three reels, one more thing to wait for: until the player has stopped them all. */
void programStart(void) {
    s32 i;
    Reel *reel;
    toolsAddCommands(gEffectCommands);
    semaphoreUp();
    timelineStartByName(0x74696E69);
    for (i = 0; i != 3; i++) {
        reel = taskAllocMust(0x1C, reelSpinTask);
        reel->line = 0;
        reel->time = 0;
        reel->order = (u8 *)gReelOrders[i];
        reel->window.x = 0x1C0 + i * 0x20;
        reel->number = i;
        reel->window.y = 0x100;
        reel->window.w = 0x20;
        reel->pos = 0;
        reel->window.h = 0xC0;
        reel->speed = gReelSpeed;
        reelSpinTask(reel);
    }
}

/* Every frame: a press of the button stops the next reel. After the third the script goes on. */
void programFrame(void) {
    Reel *reel;
    if (gSlotOn == 0) {
        return;
    }
    reel = 0;
    if (gReelsStopped < 3 && (gPadPressed & 0x20)) {
        while ((reel = taskFindNext(reel, reelSpinTask)) != 0) {
            if (reel->number == gReelsStopped) {
                taskSetFunc(reel, reelStopTask);
                gReelsStopped++;
            }
        }
        if (gReelsStopped == 3) {
            effectScriptStart();
            semaphoreDown();
        }
    }
}

/* End: stop the reels; the three signs become the damage of the caster, three bits each. */
void programEnd(void) {
    s16 signs;

    toolsRemoveCommands(gEffectCommands);
    taskEndAllOf(reelSpinTask);
    taskEndAllOf(reelStopTask);
    signs = *(u8 *)(gReelResults) | (*((u8 *)(gReelResults) + 1) * 8) | (*((u8 *)(gReelResults) + 2) << 6);
    lookupCaster(0)->damage = signs;
}
