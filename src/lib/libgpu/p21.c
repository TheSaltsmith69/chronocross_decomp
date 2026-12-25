#include "common.h"

void SetSprt16(u8 *p) {
    p[3] = 3;
    p[7] = 0x7C;
}
