#include "effect.h"

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

void programStart(void) {
    effectScriptStart();
}

void programFrame(void) {
    RECT r;
    DISPENV env;
    DR_MOVE *m;
    DR_STP *p, *q;
    p = (DR_STP *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    p->tag.len = 2;
    p->code[0] = 0xE6000001;
    p->code[1] = 0;
    AddPrim(D_8007EE0C + 2, p);
    GetDispEnv(&env);
    m = (DR_MOVE *)D_1F800014;
    r = env.disp;
    D_1F800014 = (u8 *)(m + 1);
    SetDrawMove(m, &r, 0x1C0, 0x100);
    AddPrim(D_8007EE0C + 2, m);
    q = (DR_STP *)D_1F800014;
    D_1F800014 = (u8 *)(q + 1);
    q->tag.len = 2;
    q->code[0] = 0xE6000000;
    q->code[1] = 0;
    AddPrim(D_8007EE0C + 2, q);
}

void programEnd(void) {
}
