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
        func_801C5FAC();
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

typedef struct { s16 x, y, w, h; } R5EBC_h5EBC;
typedef struct { R5EBC_h5EBC disp, screen; u8 pad[4]; } E5EBC_h5EBC;
typedef struct { u8 t[3]; u8 len; u32 c[2]; } P5EBC_h5EBC;
extern u8 *D_1F800014_h5EBC asm("D_1F800014");
extern u32 *D_8007EE0C_h5EBC asm("D_8007EE0C");
extern void GetDispEnv_h5EBC() asm("GetDispEnv");
extern void SetDrawMove_h5EBC() asm("SetDrawMove");
extern void AddPrim_h5EBC() asm("AddPrim");
void func_801C5EBC(void) {
    R5EBC_h5EBC r;
    E5EBC_h5EBC env;
    u8 *m;
    P5EBC_h5EBC *p, *q;
    p = (P5EBC_h5EBC *)D_1F800014_h5EBC;
    D_1F800014_h5EBC = (u8 *)(p + 1);
    p->len = 2;
    p->c[0] = 0xE6000001;
    p->c[1] = 0;
    AddPrim_h5EBC(D_8007EE0C_h5EBC + 2, p);
    GetDispEnv_h5EBC(&env);
    m = D_1F800014_h5EBC;
    r = env.disp;
    D_1F800014_h5EBC = m + 0x18;
    SetDrawMove_h5EBC(m, &r, 0x1C0, 0x100);
    AddPrim_h5EBC(D_8007EE0C_h5EBC + 2, m);
    q = (P5EBC_h5EBC *)D_1F800014_h5EBC;
    D_1F800014_h5EBC = (u8 *)(q + 1);
    q->len = 2;
    q->c[0] = 0xE6000000;
    q->c[1] = 0;
    AddPrim_h5EBC(D_8007EE0C_h5EBC + 2, q);
}

void func_801C5FAC(void) {
}
