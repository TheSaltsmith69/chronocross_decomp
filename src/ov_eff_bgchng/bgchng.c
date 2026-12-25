#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_BG_CTD_READ = 0x100,   /* s file number */
    EFC_BG_PRD_READ = 0x101,   /* s file number */
    EFC_BG_PRD_OPEN = 0x102,   /* s file number */
};

extern SectorBuffer *gPictureBuffer;
extern u8 gEffectCommands[];
extern s32 *gGroundBlock;

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 res;
    Resource *q;
    s32 *p;
    u32 n;
    Resource *c;

    switch (mode) {
    case EFC_BG_CTD_READ:
        gPictureBuffer = sectorBufferAlloc(0x20, 0);
        fileSetDirectory(0xB);
        imagesLoadFile(msg->h[4] * 3 + 2, gPictureBuffer, 0, 0, 0, 0, 0, 0, 0);
        break;
    case EFC_BG_PRD_READ:
        fileClose(gGroundFile);
        memFree(gGroundFile);
        p = (s32 *)gGroundFile;
        gGroundBlock = p - 2;
        gGroundBlock = (s32 *)p[-2];
        fileSetDirectory(0xB);
        memAllocAt(fileSize(msg->h[4] * 3 + 3), gGroundFile);
        fileLoad(msg->h[4] * 3 + 3, gGroundFile, 0);
        break;
    case EFC_BG_PRD_OPEN:
        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        fileMakeAll(gGroundFile);
        q = (Resource *)((((gGroundBlock[1] & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n = memSize(q);
        if (n > 0x10) {
            c = memAllocAt(n, q);
            memClear(c, 0xC);
            resourceInit(c);
            c->name = 0x6C6C6966; /* "fill" */
            c->flags = (c->flags & ~0x3F) | 7 | 0x80;
            resourceAdd(c, 0);
            c->flags = (c->flags & ~0x3F00) | ((gGroundFile->flags & 0x3F) << 8);
        }
        if (gPictureBuffer != 0) {
            memFree(gPictureBuffer);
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
        res = effectCommand(2, msg);
        break;
    default:
        res = effectCommand(mode, msg);
        break;
    }
    return res;
}

/* Start: no pause while the battle ground is changed; add the commands and start the script. */
void programStart(void) {
    gPauseAllowed = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away; pausing is allowed again. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    gPauseAllowed = 1;
}
