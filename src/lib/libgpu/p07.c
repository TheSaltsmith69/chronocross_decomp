#include "gpu.h"

void AddPrims(OT_TAG *ot, OT_TAG *p0, OT_TAG *p1) {
    p1->addr = ot->addr;
    ot->addr = (u32)p0;
}
