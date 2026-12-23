#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/libsn/creat", PCcreat);

extern s32 _SN_write_hAE58(s32, s32, s32, u8 *) asm("_SN_write");
s32 func_8002AE58(s32 fd, u8 *buf, u32 n) {
    s32 total = 0;
    while (n != 0) {
        s32 c = n <= 0x8000 ? n : 0x8000;
        s32 r = _SN_write_hAE58(0, fd, c, buf);
        total += r;
        if (r == -1) {
            return -1;
        }
        buf += r;
        n -= r;
        if (r < c) {
            return total;
        }
    }
    return total;
}
