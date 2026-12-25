#include "common.h"

extern s32 _spu_transferCallback_p asm("_spu_transferCallback");
extern s32 _spu_inTransfer_p asm("_spu_inTransfer");
void _spu_Fr_p(void *, u32) asm("_spu_Fr");
u32 SpuRead(void *addr, u32 size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fr_p(addr, size);
    if (_spu_transferCallback_p == 0) {
        _spu_inTransfer_p = 0;
    }
    return size;
}
