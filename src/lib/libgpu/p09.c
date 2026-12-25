#include "common.h"

void TermPrim(void *p) {
    *(u32 *)p |= 0xffffff;
}
