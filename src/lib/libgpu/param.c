#include "gpu.h"

void GetDrawEnv2(u8 *p) {
    u32 s = *gGpuControl2;
    p[3] = 5;
    *(u32 *)(p + 4) = gpuGetInfo(3) | 0xE3000000;
    *(u32 *)(p + 8) = gpuGetInfo(4) | 0xE4000000;
    *(u32 *)(p + 0xC) = gpuGetInfo(5) | 0xE5000000;
    *(u32 *)(p + 0x10) = 0xE1000000 | (s & 0x7FF) | ((s & 0x8000) >> 4);
    *(u32 *)(p + 0x14) = gpuGetInfo(2) | 0xE2000000;
}

void GetDrawMode(u32 *p) {
    u32 v = *gGpuControl2;
    p[1] = 0xE1000000 | (v & 0x7FF) | ((v & 0x8000) >> 4);
    p[2] = gpuGetInfo(2) | 0xE2000000;
}

void GetTexWindow(u32 *p) {
    p[1] = gpuGetInfo(2) | 0xE2000000;
}

void GetDrawArea(u32 *p) {
    p[1] = gpuGetInfo(3) | 0xE3000000;
    p[2] = gpuGetInfo(4) | 0xE4000000;
}

void GetDrawOffset(u32 *p) {
    p[1] = gpuGetInfo(5) | 0xE5000000;
}

u32 gpuGetInfo(s32 x) {
    *gGpuControl2 = x | 0x10000000;
    return *gGpuData2 & 0xFFFFFF;
}
