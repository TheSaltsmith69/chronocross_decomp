#include "gpu.h"

void AddPrim(OT_TAG *ot, OT_TAG *p) {
    p->addr = ot->addr;
    ot->addr = (u32)p;
}
