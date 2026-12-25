#include "common.h"

extern volatile u16 *_spu_RXX;
void SpuGetVoiceEnvelope(s32 voice, u16 *env) {
    *env = _spu_RXX[voice * 8 + 6];
}
