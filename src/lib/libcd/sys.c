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

extern void (*D_80064280_htrol)() asm("D_80064280");
extern s32 D_800641F8_htrol[] asm("D_800641F8");
extern u8 D_8006428C_htrol asm("D_8006428C");
extern s32 CD_cw_htrol(u8, u8 *, u8 *, s32) asm("CD_cw");
extern s32 CD_sync_htrol(s32, u8 *) asm("CD_sync");
static __inline__ s32 ctl_CdControl(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = D_80064280_htrol;
    s32 i;
    for (i = 3; i != -1; i--) {
        D_80064280_htrol = 0;
        if (com != 1 && (D_8006428C_htrol & 0x10)) {
            CD_cw_htrol(1, 0, 0, 0);
        }
        if (param && D_800641F8_htrol[com]) {
            if (CD_cw_htrol(2, param, result, 0)) {
                continue;
            }
        }
        D_80064280_htrol = old;
        if (CD_cw_htrol(com, param, result, 0) == 0) {
            return 0;
        }
    }
    D_80064280_htrol = old;
    return -1;
}
s32 CdControl(u8 com, u8 *param, u8 *result) {
    return ctl_CdControl(com, param, result, 0) + 1;
}

extern void (*D_80064280_hrolF)() asm("D_80064280");
extern s32 D_800641F8_hrolF[] asm("D_800641F8");
extern u8 D_8006428C_hrolF asm("D_8006428C");
extern s32 CD_cw_hrolF(u8, u8 *, u8 *, s32) asm("CD_cw");
extern s32 CD_sync_hrolF(s32, u8 *) asm("CD_sync");
static __inline__ s32 ctl_CdControlF(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = D_80064280_hrolF;
    s32 i;
    for (i = 3; i != -1; i--) {
        D_80064280_hrolF = 0;
        if (com != 1 && (D_8006428C_hrolF & 0x10)) {
            CD_cw_hrolF(1, 0, 0, 0);
        }
        if (param && D_800641F8_hrolF[com]) {
            if (CD_cw_hrolF(2, param, 0, 0)) {
                continue;
            }
        }
        D_80064280_hrolF = old;
        if (CD_cw_hrolF(com, param, 0, 1) == 0) {
            return 0;
        }
    }
    D_80064280_hrolF = old;
    return -1;
}
s32 CdControlF(u8 com, u8 *param, u8 *result) {
    return ctl_CdControlF(com, param, result, 1) + 1;
}

extern void (*D_80064280_hrolB)() asm("D_80064280");
extern s32 D_800641F8_hrolB[] asm("D_800641F8");
extern u8 D_8006428C_hrolB asm("D_8006428C");
extern s32 CD_cw_hrolB(u8, u8 *, u8 *, s32) asm("CD_cw");
extern s32 CD_sync_hrolB(s32, u8 *) asm("CD_sync");
static __inline__ s32 ctl_CdControlB(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = D_80064280_hrolB;
    s32 i;
    for (i = 3; i != -1; i--) {
        D_80064280_hrolB = 0;
        if (com != 1 && (D_8006428C_hrolB & 0x10)) {
            CD_cw_hrolB(1, 0, 0, 0);
        }
        if (param && D_800641F8_hrolB[com]) {
            if (CD_cw_hrolB(2, param, result, 0)) {
                continue;
            }
        }
        D_80064280_hrolB = old;
        if (CD_cw_hrolB(com, param, result, 0) == 0) {
            return 0;
        }
    }
    D_80064280_hrolB = old;
    return -1;
}
s32 CdControlB(u8 com, u8 *param, u8 *result) {
    return ctl_CdControlB(com, param, result, 0) == 0 ? CD_sync_hrolB(0, result) == 2 : 0;
}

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
