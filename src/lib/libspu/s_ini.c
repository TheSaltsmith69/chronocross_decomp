#include "common.h"

typedef struct { u32 mask; s32 mode; s16 l, r; s32 delay, fb; } Rat_hInit;
extern s32 ResetCallback_hInit(void) asm("ResetCallback");
extern void _spu_init_hInit(s32) asm("_spu_init");
extern u16 _spu_voice_centerNote_hInit[] asm("_spu_voice_centerNote23-46");
extern void SpuStart_hInit(void) asm("SpuStart");
extern s32 _spu_rev_flag_hInit asm("_spu_rev_flag");
extern s32 _spu_rev_reserve_wa_hInit asm("_spu_rev_reserve_wa");
extern Rat_hInit _spu_rev_attr_hInit asm("_spu_rev_attr_mode-4");
extern s32 _spu_rev_offsetaddr_hInit asm("_spu_rev_offsetaddr");
extern s32 _spu_rev_startaddr_hInit asm("_spu_rev_startaddr");
extern void _spu_FsetRXX_hInit(s32, s32, s32) asm("_spu_FsetRXX");
extern s32 _spu_AllocBlockNum_hInit asm("_spu_AllocBlockNum");
extern s32 _spu_AllocLastNum_hInit asm("_spu_AllocLastNum");
extern s32 _spu_memList_hInit asm("_spu_memList");
extern s32 _spu_trans_mode_hInit asm("_spu_trans_mode");
extern s32 _spu_transMode_hInit asm("_spu_transMode");
extern s32 _spu_keystat_hInit asm("_spu_keystat");
extern s32 _spu_RQmask_hInit asm("_spu_RQmask");
extern s32 _spu_RQvoice_hInit asm("_spu_RQvoice");
extern s32 _spu_env_hInit asm("_spu_env");
void _SpuInit(s32 hot) {
    s32 i;
    ResetCallback_hInit();
    _spu_init_hInit(hot);
    if (hot == 0) {
        for (i = 0; i < 24; i++) {
            _spu_voice_centerNote_hInit[i] = 0xC000;
        }
    }
    SpuStart_hInit();
    _spu_rev_flag_hInit = 0;
    _spu_rev_reserve_wa_hInit = 0;
    _spu_rev_attr_hInit.mode = 0;
    _spu_rev_attr_hInit.l = 0;
    _spu_rev_attr_hInit.r = 0;
    _spu_rev_attr_hInit.delay = 0;
    _spu_rev_attr_hInit.fb = 0;
    _spu_rev_offsetaddr_hInit = _spu_rev_startaddr_hInit;
    _spu_FsetRXX_hInit(0xD1, _spu_rev_startaddr_hInit, 0);
    _spu_AllocBlockNum_hInit = 0;
    _spu_AllocLastNum_hInit = 0;
    _spu_memList_hInit = 0;
    _spu_trans_mode_hInit = 0;
    _spu_transMode_hInit = 0;
    _spu_keystat_hInit = 0;
    _spu_RQmask_hInit = 0;
    _spu_RQvoice_hInit = 0;
    _spu_env_hInit = 0;
}

extern s32 _spu_isCalled_s asm("_spu_isCalled");
extern s32 _spu_EVdma_s asm("_spu_EVdma");
s32 EnterCriticalSection_s2(void) asm("EnterCriticalSection");
s32 ExitCriticalSection_s2(void) asm("ExitCriticalSection");
void _SpuDataCallback_s(void *) asm("_SpuDataCallback");
void _spu_FiDMA(void);
s32 OpenEvent_s(u32, s32, s32, s32) asm("OpenEvent");
s32 EnableEvent_s(s32) asm("EnableEvent");
void SpuStart(void) {
    s32 ev;
    if (_spu_isCalled_s == 0) {
        _spu_isCalled_s = 1;
        EnterCriticalSection_s2();
        _SpuDataCallback_s(_spu_FiDMA);
        ev = OpenEvent_s(0xF0000009, 0x20, 0x2000, 0);
        _spu_EVdma_s = ev;
        EnableEvent_s(ev);
        ExitCriticalSection_s2();
    }
}
