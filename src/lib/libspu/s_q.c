#include "common.h"

extern volatile s32 D_8006AE00;
extern void (*volatile D_8006AE48)();
extern volatile s32 D_8006AE4C;
extern s32 D_8006AD98;
extern void func_80022964(void);
extern void func_80022974(void);
extern void func_80029474(s32);
extern void CloseEvent(s32);
extern void DisableEvent(s32);

/* SpuQuit: shut the sound library down. */
void func_8003FC70(void) {
    if (D_8006AE00 == 1) {
        D_8006AE00 = 0;
        func_80022964();
        D_8006AE48 = 0;
        D_8006AE4C = 0;
        func_80029474(0);
        CloseEvent(D_8006AD98);
        DisableEvent(D_8006AD98);
        func_80022974();
    }
}
