#include "common.h"

extern u8 D_8006428C;
s32 CdStatus(void) {
    return D_8006428C;
}

extern u8 D_8006429C;
s32 CdMode(void) {
    return D_8006429C;
}

extern u8 D_8006429D;
s32 CdLastCom(void) {
    return D_8006429D;
}

extern u8 D_80064298[];
u8 *CdLastPos(void) {
    return D_80064298;
}

extern void CD_initintr_heset(void) asm("CD_initintr");
extern s32 CD_init_heset(void) asm("CD_init");
extern s32 CD_initvol_heset(void) asm("CD_initvol");
s32 CdReset(s32 mode) {
    if (mode == 2) {
        CD_initintr_heset();
        return 1;
    }
    if (CD_init_heset() != 0) {
        return 0;
    }
    if (mode == 1) {
        if (CD_initvol_heset() != 0) {
            return 0;
        }
    }
    return 1;
}

void CD_flush(void);
void CdFlush(void) {
    CD_flush();
}

extern s32 D_80064288;
s32 CdSetDebug(s32 level) {
    s32 old = D_80064288;
    D_80064288 = level;
    return old;
}

extern char *D_800642A4[];
extern char D_8006251C[];
char *CdComstr(u8 com) {
    if (com >= 0x1C) {
        return D_8006251C;
    }
    return D_800642A4[com];
}

extern char *D_80064324[];
char *CdIntstr(u8 intr) {
    if (intr >= 7) {
        return D_8006251C;
    }
    return D_80064324[intr];
}

s32 CD_sync(s32, u8 *);
s32 CdSync(s32 mode, u8 *result) {
    return CD_sync(mode, result);
}

s32 CD_ready(s32, u8 *);
s32 CdReady(s32 mode, u8 *result) {
    return CD_ready(mode, result);
}

extern s32 D_80064280;
s32 CdSyncCallback(s32 func) {
    s32 old = D_80064280;
    D_80064280 = func;
    return old;
}

extern s32 D_80064284;
s32 CdReadyCallback(s32 func) {
    s32 old = D_80064284;
    D_80064284 = func;
    return old;
}

INCLUDE_ASM("asm/nonmatchings/lib/libcd/sys", CdControl);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/sys", CdControlF);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/sys", CdControlB);

void CD_vol(void *);
s32 CdMix(void *vol) {
    CD_vol(vol);
    return 1;
}

s32 CD_getsector(void *, s32);
s32 CdGetSector(void *madr, s32 size) {
    return CD_getsector(madr, size) == 0;
}

s32 CD_getsector2(void *, s32);
s32 CdGetSector2(void *madr, s32 size) {
    return CD_getsector2(madr, size) == 0;
}

void DMACallback(s32, void (*)(void));
void CdDataCallback(void (*func)(void)) {
    DMACallback(3, func);
}

s32 CD_datasync(s32);
s32 CdDataSync(s32 mode) {
    return CD_datasync(mode);
}
