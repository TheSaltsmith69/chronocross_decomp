#include "gpu.h"

void SetSprt(SPRT *p) {
    p->tag.len = 4;
    p->code = 0x64;
}
