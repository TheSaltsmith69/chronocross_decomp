#include "common.h"

extern volatile s32 D_8006AE00;
extern void (*volatile D_8006AE48)();
extern volatile s32 D_8006AE4C;
extern s32 D_8006AD98;
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void _SpuDataCallback(s32);
extern void CloseEvent(s32);
extern void DisableEvent(s32);

/* SpuQuit: shut the sound library down. */
void SpuQuit(void) {
    if (D_8006AE00 == 1) {
        D_8006AE00 = 0;
        EnterCriticalSection();
        D_8006AE48 = 0;
        D_8006AE4C = 0;
        _SpuDataCallback(0);
        CloseEvent(D_8006AD98);
        DisableEvent(D_8006AD98);
        ExitCriticalSection();
    }
}
