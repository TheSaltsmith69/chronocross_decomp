#include "common.h"

extern s32 D_8006AE48;
void SpuSetTransferCallback(s32 v) {
    if (v != D_8006AE48) {
        D_8006AE48 = v;
    }
}
