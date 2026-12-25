#include "gpu.h"

void SetLineG4(LINE_G4 *p) {
    p->tag.len = 9;
    p->code = 0x5C;
    p->pad = 0x55555555;
    p->p2 = 0;
    p->p3 = 0;
}
