#include "spu.h"

extern u16 _spu_voice_centerNote[] asm("_spu_voice_centerNote23-46");

void _SpuInit(s32 hot) {
    s32 i;
    ResetCallback();
    _spu_init(hot);
    if (hot == 0) {
        for (i = 0; i < 24; i++) {
            _spu_voice_centerNote[i] = 0xC000;
        }
    }
    SpuStart();
    _spu_rev_flag = 0;
    _spu_rev_reserve_wa = 0;
    _spu_rev_attr.mode = 0;
    _spu_rev_attr.depthL = 0;
    _spu_rev_attr.depthR = 0;
    _spu_rev_attr.delay = 0;
    _spu_rev_attr.feedback = 0;
    _spu_rev_offsetaddr = _spu_rev_startaddr[0];
    _spu_FsetRXX(SPU_REG_REVERB_ADDR, _spu_rev_startaddr[0], 0);
    _spu_AllocBlockNum = 0;
    _spu_AllocLastNum = 0;
    _spu_memList = 0;
    _spu_trans_mode = 0;
    _spu_transMode = 0;
    _spu_keystat = 0;
    _spu_RQmask = 0;
    _spu_RQvoice = 0;
    _spu_env = 0;
}

void SpuStart(void) {
    s32 ev;
    if (_spu_isCalled == 0) {
        _spu_isCalled = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        ev = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        _spu_EVdma = ev;
        EnableEvent(ev);
        ExitCriticalSection();
    }
}
