#include "spu.h"

void _spu_setReverbAttr(SpuReverbParam *param) {
    s32 mask;
    s32 all;

    mask = param->mask;
    all = mask == 0;
    if ((all != 0) || (mask & 1)) {
        ((SpuRegs *)_spu_RXX)->reverb.dAPF1 = param->regs.dAPF1;
    }
    if ((all != 0) || (mask & 2)) {
        ((SpuRegs *)_spu_RXX)->reverb.dAPF2 = param->regs.dAPF2;
    }
    if ((all != 0) || (mask & 4)) {
        ((SpuRegs *)_spu_RXX)->reverb.vIIR = param->regs.vIIR;
    }
    if ((all != 0) || (mask & 8)) {
        ((SpuRegs *)_spu_RXX)->reverb.vCOMB1 = param->regs.vCOMB1;
    }
    if ((all != 0) || (mask & 0x10)) {
        ((SpuRegs *)_spu_RXX)->reverb.vCOMB2 = param->regs.vCOMB2;
    }
    if ((all != 0) || (mask & 0x20)) {
        ((SpuRegs *)_spu_RXX)->reverb.vCOMB3 = param->regs.vCOMB3;
    }
    if ((all != 0) || (mask & 0x40)) {
        ((SpuRegs *)_spu_RXX)->reverb.vCOMB4 = param->regs.vCOMB4;
    }
    if ((all != 0) || (mask & 0x80)) {
        ((SpuRegs *)_spu_RXX)->reverb.vWALL = param->regs.vWALL;
    }
    if ((all != 0) || (mask & 0x100)) {
        ((SpuRegs *)_spu_RXX)->reverb.vAPF1 = param->regs.vAPF1;
    }
    if ((all != 0) || (mask & 0x200)) {
        ((SpuRegs *)_spu_RXX)->reverb.vAPF2 = param->regs.vAPF2;
    }
    if ((all != 0) || (mask & 0x400)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLSAME = param->regs.mLSAME;
    }
    if ((all != 0) || (mask & 0x800)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRSAME = param->regs.mRSAME;
    }
    if ((all != 0) || (mask & 0x1000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLCOMB1 = param->regs.mLCOMB1;
    }
    if ((all != 0) || (mask & 0x2000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRCOMB1 = param->regs.mRCOMB1;
    }
    if ((all != 0) || (mask & 0x4000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLCOMB2 = param->regs.mLCOMB2;
    }
    if ((all != 0) || (mask & 0x8000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRCOMB2 = param->regs.mRCOMB2;
    }
    if ((all != 0) || (mask & 0x10000)) {
        ((SpuRegs *)_spu_RXX)->reverb.dLSAME = param->regs.dLSAME;
    }
    if ((all != 0) || (mask & 0x20000)) {
        ((SpuRegs *)_spu_RXX)->reverb.dRSAME = param->regs.dRSAME;
    }
    if ((all != 0) || (mask & 0x40000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLDIFF = param->regs.mLDIFF;
    }
    if ((all != 0) || (mask & 0x80000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRDIFF = param->regs.mRDIFF;
    }
    if ((all != 0) || (mask & 0x100000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLCOMB3 = param->regs.mLCOMB3;
    }
    if ((all != 0) || (mask & 0x200000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRCOMB3 = param->regs.mRCOMB3;
    }
    if ((all != 0) || (mask & 0x400000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLCOMB4 = param->regs.mLCOMB4;
    }
    if ((all != 0) || (mask & 0x800000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRCOMB4 = param->regs.mRCOMB4;
    }
    if ((all != 0) || (mask & 0x01000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.dLDIFF = param->regs.dLDIFF;
    }
    if ((all != 0) || (mask & 0x02000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.dRDIFF = param->regs.dRDIFF;
    }
    if ((all != 0) || (mask & 0x04000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLAPF1 = param->regs.mLAPF1;
    }
    if ((all != 0) || (mask & 0x08000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRAPF1 = param->regs.mRAPF1;
    }
    if ((all != 0) || (mask & 0x10000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mLAPF2 = param->regs.mLAPF2;
    }
    if ((all != 0) || (mask & 0x20000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.mRAPF2 = param->regs.mRAPF2;
    }
    if ((all != 0) || (mask & 0x40000000)) {
        ((SpuRegs *)_spu_RXX)->reverb.vLIN = param->regs.vLIN;
    }
    if ((all != 0) || (mask < 0)) {
        ((SpuRegs *)_spu_RXX)->reverb.vRIN = param->regs.vRIN;
    }
}
