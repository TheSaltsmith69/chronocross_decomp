#include "common.h"

INCLUDE_ASM("asm/ov_eff_magtest/nonmatchings/magtest_801C5E04", func_801C5E04);

/* twin of func_8003DD14 */
void f_3D504_t_02E5B8(void) asm("func_8002E5B8");
void func_801C5E9C(void) {
    f_3D504_t_02E5B8();
}

s32 GetDispEnv_b0(s32 *) asm("GetDispEnv");
void func_801C5EBC(void) {
    s32 env[5];
    GetDispEnv_b0(env);
}

void func_801C5EDC(void) {
}
