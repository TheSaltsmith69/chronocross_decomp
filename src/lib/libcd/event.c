#include "common.h"

extern s32 cdInitTry_hInit(void) asm("cdInitTry");
extern s32 def_cbsync_hInit(void) asm("def_cbsync");
extern s32 def_cbready_hInit(void) asm("def_cbready");
extern s32 def_cbread_hInit(void) asm("def_cbread");
extern void *CD_cbsync_hInit asm("CD_cbsync");
extern void *CD_cbready_hInit asm("CD_cbready");
extern void *CD_cbread_hInit asm("CD_cbread");
extern s32 CD_read_dma_mode_hInit asm("CD_read_dma_mode");
extern s32 func_80043B28_hInit(char *) asm("printfStub");
extern char gCdInitFailedText_hInit[] asm("gCdInitFailedText");
s32 CdInit(void) {
    s32 i = 4;
    do {
loop:
    if (cdInitTry_hInit() == 1) {
        CD_cbsync_hInit = def_cbsync_hInit;
        CD_cbready_hInit = def_cbready_hInit;
        CD_cbread_hInit = def_cbread_hInit;
        CD_read_dma_mode_hInit = 0;
        return 1;
    }
    } while (0);
    switch (--i) {
    default:
        goto loop;
    case -1:
        break;
    }
    func_80043B28_hInit(gCdInitFailedText_hInit);
    return 0;
}

s32 CD_init(void);
s32 CD_initvol(void);
s32 cdInitTry(void) {
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}

void DeliverEvent(u32, s32);
void def_cbsync(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void DeliverEvent(u32, s32);
void def_cbready(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void DeliverEvent(u32, s32);
void def_cbread(void) {
    DeliverEvent(0xF0000003, 0x40);
}
