#include "effect.h"

extern s32 D_801C620C;
extern s32 D_801C6210;
extern u8 D_801C6214[];
extern BattleChar D_801C625C[];
extern BattleChar D_801C655C[];
extern BattleCharFunc D_801C685C;
extern BattleCharFunc D_801C6860;

BattleChar *func_801C5EAC(s32 index);
BattleChar *func_801C5F18(s32 index);
void func_801C5F84(void);
void func_801C6198(void);
void func_801C61A0(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5F84();
        break;
    case 1:
        func_801C6198();
        break;
    case 2:
        func_801C61A0();
        ret = func_8002CEB4(2, msg);
        break;
    case 0x100:
    case 0x101:
        break;
    default:
        ret = func_8002CEB4(mode, msg);
        break;
    }
    return ret;
}

BattleChar *func_801C5EAC(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return func_800A9E48();
    }
    if (index >= D_801C620C) {
        return 0;
    }
    return &D_801C625C[index];
}

BattleChar *func_801C5F18(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return func_800A9E24();
    }
    if (index >= D_801C6210) {
        return 0;
    }
    return &D_801C655C[index];
}

void func_801C5F84(void) {
    SVECTOR v;
    s32 unused[6];
    VECTOR d, q;
    MATRIX m;
    s32 b = 0x7FFF;
    s32 i, r;
    BattleChar *c, *bc;

    func_80031AC0(&m, 0x19, 0);
    D_801C6210 = 0;
    v.vx = m.t[0];
    v.vy = m.t[1];
    v.vz = m.t[2];
    D_801C6860 = D_8006B1F8;
    D_801C685C = D_8006B1FC;
    while (func_800309D0(D_801C6210) != 0) {
        D_801C655C[D_801C6210] = *func_800309D0(D_801C6210);
        D_801C6210++;
    }
    i = 0;
    while ((c = func_80030934(i++)) != 0) {
        d.vx = v.vx - c->pos.vx;
        d.vy = v.vy - c->pos.vy;
        d.vz = v.vz - c->pos.vz;
        Square0(&d, &q);
        r = SquareRoot0(q.vx + q.vy + q.vz);
        if (r < b) {
            b = r;
            bc = c;
        }
    }
    D_801C620C = 1;
    D_801C625C[0] = *bc;
    func_800308F8(func_801C5F18);
    func_80030904(func_801C5EAC);
    func_80029C68(D_801C6214);
    func_8002E5B8();
}

void func_801C6198(void) {
}

void func_801C61A0(void) {
    func_80029C94(D_801C6214);
    func_800308F8(D_801C6860);
    func_80030904(D_801C685C);
}
