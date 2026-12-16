#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5E9C();
        break;
    case 1:
        func_801C5EBC();
        break;
    case 2:
        func_801C5EDC();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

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
