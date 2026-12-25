#include "spu.h"

void SpuGetVoiceEnvelope(s32 voice, u16 *env) {
    /* voice[voice].envelope */
    *env = ((volatile u16 *)_spu_RXX)[voice * 8 + 6];
}
