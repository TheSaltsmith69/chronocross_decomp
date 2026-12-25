#include "common.h"

extern u32 gRandSeed;
s32 rand(void) {
    gRandSeed = gRandSeed * 1103515245 + 12345;
    return (gRandSeed >> 16) & 0x7FFF;
}

void srand(u32 seed) {
    gRandSeed = seed;
}
