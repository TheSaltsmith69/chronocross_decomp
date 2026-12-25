#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6158, see
 * docs/effect_commands.md). */
enum {
    EFC_BG_CTD_READ = 0x100,   /* s file number */
    EFC_BG_PRD_READ = 0x101,   /* s file number */
    EFC_BG_PRD_OPEN = 0x102,   /* s file number */
};

extern SectorBuffer *D_801C6154;
extern u8 D_801C6158[];
extern s32 *D_801C61B8;

void programStart(void);
void programFrame(void);
void programEnd(void);

s32 programMain(s32 msg, EffectMsg *a) {
    s32 res;
    Resource *q;
    s32 *p;
    u32 n;
    Resource *c;

    switch (msg) {
    case EFC_BG_CTD_READ:
        D_801C6154 = sectorBufferAlloc(0x20, 0);
        fileSetDirectory(0xB);
        imagesLoadFile(a->h[4] * 3 + 2, D_801C6154, 0, 0, 0, 0, 0, 0, 0);
        break;
    case EFC_BG_PRD_READ:
        fileClose(gGroundFile);
        memFree(gGroundFile);
        p = (s32 *)gGroundFile;
        D_801C61B8 = p - 2;
        D_801C61B8 = (s32 *)p[-2];
        fileSetDirectory(0xB);
        memAllocAt(fileSize(a->h[4] * 3 + 3), gGroundFile);
        fileLoad(a->h[4] * 3 + 3, gGroundFile, 0);
        break;
    case EFC_BG_PRD_OPEN:
        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        fileMakeAll(gGroundFile);
        q = (Resource *)((((D_801C61B8[1] & 0x1FFFFF) << 2) | 0x80000000) + 8);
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
        if (D_801C6154 != 0) {
            memFree(D_801C6154);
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
        res = effectCommand(2, a);
        break;
    default:
        res = effectCommand(msg, a);
        break;
    }
    return res;
}

void programStart(void) {
    gPauseAllowed = 0;
    toolsAddCommands(D_801C6158);
    effectScriptStart();
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801C6158);
    gPauseAllowed = 1;
}
