#include "common.h"

void PCinit(void) {
    asm volatile("break 257");
}
