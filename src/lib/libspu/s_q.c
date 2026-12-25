#include "common.h"

extern volatile s32 _spu_isCalled;
extern void (*volatile _spu_transferCallback)();
extern volatile s32 _spu_IRQCallback;
extern s32 _spu_EVdma;
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void _SpuDataCallback(s32);
extern void CloseEvent(s32);
extern void DisableEvent(s32);

/* SpuQuit: shut the sound library down. */
void SpuQuit(void) {
    if (_spu_isCalled == 1) {
        _spu_isCalled = 0;
        EnterCriticalSection();
        _spu_transferCallback = 0;
        _spu_IRQCallback = 0;
        _SpuDataCallback(0);
        CloseEvent(_spu_EVdma);
        DisableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}
