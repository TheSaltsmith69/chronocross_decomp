#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b1_b701(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1_1C6150_b701(void) asm("func_801C6150");
void func_801CB178_b0_b1_1C5F10_b701(s32) asm("func_801C5F10");
void func_801CB19C_b0_b1_1C5FF4_b701(s32) asm("func_801C5FF4");
void func_801CB1C0_b0_b1_1C6064_b701(s32) asm("func_801C6064");
void func_801CB1E0_b0_b1_1C60A8_b701(s32) asm("func_801C60A8");
void func_801CB624_b0_b1_1C61EC_b701(void) asm("func_801C61EC");
void func_801CB8A0_b0_b1_1C6638_b701(void) asm("func_801C6638");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1_1C6150_b701();
        break;
    case 0x180:
        func_801CB178_b0_b1_1C5F10_b701(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1_1C5FF4_b701(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1_1C6064_b701(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1_1C60A8_b701(arg1);
        break;
    case 1:
        func_801CB624_b0_b1_1C61EC_b701();
        break;
    case 2:
        func_801CB8A0_b0_b1_1C6638_b701();
        ret = func_8002CEB4_b0_b1_b701(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1_b701(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 x, y, z, w; } V5F10_h5F10;
typedef struct { u8 pad[0x84]; V5F10_h5F10 v; } S5F10_h5F10;
extern S5F10_h5F10 **D_801C67A0_h5F10 asm("D_801C67A0");
extern S5F10_h5F10 **func_800309D0_h5F10() asm("func_800309D0");
extern S5F10_h5F10 **func_8003099C_h5F10() asm("func_8003099C");
extern V5F10_h5F10 D_801C67AC_h5F10 asm("D_801C67AC");
extern s32 D_801C6794_h5F10 asm("D_801C6794");
extern void func_8009635C_h5F10() asm("func_8009635C");
void func_801C5F10(s16 *a0) {
    s32 n = a0[4];
    S5F10_h5F10 **p, **p2, *q, *r;
    p = func_800309D0_h5F10(0);
    q = *p;
    D_801C67A0_h5F10 = p;
    p2 = func_8003099C_h5F10(0);
    r = *p2;
    D_801C67A0_h5F10 = p2;
    D_801C67AC_h5F10.x = q->v.x - r->v.x;
    D_801C67AC_h5F10.y = q->v.y - r->v.y;
    D_801C67AC_h5F10.z = q->v.z - r->v.z;
    D_801C67AC_h5F10.x = (D_801C67AC_h5F10.x * n) >> 12;
    D_801C67AC_h5F10.y = (D_801C67AC_h5F10.y * n) >> 12;
    D_801C67AC_h5F10.z = (D_801C67AC_h5F10.z * n) >> 12;
    D_801C6794_h5F10 = 0x180;
    func_8009635C_h5F10(q, 5, 1);
}

s32 *func_800309D0_b89(s32) asm("func_800309D0");
s32 func_800961A4_b89(s32, s32) asm("func_800961A4");
s32 func_8009635C_b89(s32, s32, s32) asm("func_8009635C");
extern s32 D_801C6794_b89 asm("D_801C6794");
extern s32 *D_801C67A0_b89 asm("D_801C67A0");
extern s32 D_801C67BC_b89 asm("D_801C67BC");

void func_801C5FF4(u8 *arg0) {
    s32 temp_s0;
    s32 *temp_v0;

    temp_v0 = func_800309D0_b89(0);
    temp_s0 = *temp_v0;
    D_801C67A0_b89 = temp_v0;
    func_800961A4_b89(temp_s0, 0x200);
    D_801C6794_b89 = 0x181;
    D_801C67BC_b89 = (s32) *(s16 *)(arg0 + 8);
    func_8009635C_b89(temp_s0, 6, 0xA);
}

extern s32 *D_801C67A0_h6064 asm("D_801C67A0");
extern s32 D_801C6794_h6064 asm("D_801C6794");
extern s32 *func_800309D0_h6064() asm("func_800309D0");
extern void func_8009635C_h6064() asm("func_8009635C");
void func_801C6064(void) {
    s32 *p = func_800309D0_h6064(0);
    s32 q;
    D_801C67A0_h6064 = p;
    q = *p;
    D_801C6794_h6064 = 0x182;
    func_8009635C_h6064(q, 8, 0xA);
}

typedef struct { s32 x, y, z, w; } V60A8_h60A8;
typedef struct { s16 x, y, z, w; } H60A8_h60A8;
typedef struct { u8 pad[0x84]; V60A8_h60A8 v; u8 pad2[0x10]; H60A8_h60A8 h; } S60A8_h60A8;
extern S60A8_h60A8 **D_801C67A0_h60A8 asm("D_801C67A0");
extern S60A8_h60A8 **func_800309D0_h60A8() asm("func_800309D0");
extern V60A8_h60A8 D_801C67CC_h60A8 asm("D_801C67CC");
extern H60A8_h60A8 D_801C67DC_h60A8 asm("D_801C67DC");
extern s32 D_801C67BC_h60A8 asm("D_801C67BC");
extern s32 D_801C6794_h60A8 asm("D_801C6794");
extern void func_800961A4_h60A8() asm("func_800961A4");
extern void func_80096190_h60A8() asm("func_80096190");
void func_801C60A8(void) {
    S60A8_h60A8 **p = func_800309D0_h60A8(0);
    S60A8_h60A8 *q = *p;
    D_801C67A0_h60A8 = p;
    func_800961A4_h60A8(q, 1);
    func_80096190_h60A8(q, 0x200);
    q->v.y = 0xFF000000;
    q->v.x = D_801C67CC_h60A8.x;
    D_801C67BC_h60A8 = 0x190;
    D_801C6794_h60A8 = 0x183;
    q->v.z = D_801C67CC_h60A8.z;
    q->h = D_801C67DC_h60A8;
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66D4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66DC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66F8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66FC);

typedef struct { s32 x, y, z, w; } V6150_h6150;
typedef struct { s16 x, y, z, w; } H6150_h6150;
typedef struct { u8 pad[0x84]; V6150_h6150 v; u8 pad2[0x10]; H6150_h6150 h; } S6150_h6150;
extern S6150_h6150 **D_801C67A0_h6150 asm("D_801C67A0");
extern S6150_h6150 **func_800309D0_h6150() asm("func_800309D0");
extern V6150_h6150 D_801C67CC_h6150 asm("D_801C67CC");
extern H6150_h6150 D_801C67DC_h6150 asm("D_801C67DC");
extern s32 D_801C6790_h6150 asm("D_801C6790");
extern u8 D_801C6718_h6150[] asm("D_801C6718");
extern void func_80029C68_h6150() asm("func_80029C68");
extern void func_8002E5B8_h6150() asm("func_8002E5B8");
void func_801C6150(void) {
    S6150_h6150 **p;
    S6150_h6150 *q;
    D_801C6790_h6150 = 0;
    p = func_800309D0_h6150(0);
    D_801C67A0_h6150 = p;
    q = *p;
    D_801C67CC_h6150 = q->v;
    D_801C67DC_h6150 = q->h;
    func_80029C68_h6150(D_801C6718_h6150);
    func_8002E5B8_h6150();
}

typedef struct { s32 x, y, z, w; } V_h61EC;
typedef struct { s16 x, y, z, w; } H_h61EC;
typedef struct { u8 pad[0x84]; V_h61EC v; u8 pad2[0x10]; H_h61EC h; u8 pad3[0x138]; u8 u1E4[8]; u8 u1EC[8]; } S_h61EC;
typedef struct { S_h61EC *q; } P_h61EC;
extern P_h61EC *D_801C67A0_h61EC asm("D_801C67A0");
extern P_h61EC *func_800309D0_h61EC(s32) asm("func_800309D0");
extern V_h61EC D_801C67AC_h61EC asm("D_801C67AC");
extern V_h61EC D_801C67CC_h61EC asm("D_801C67CC");
extern s32 D_801C67BC_h61EC asm("D_801C67BC");
extern s32 D_801C6794_h61EC asm("D_801C6794");
extern s16 D_1F800010_h61EC asm("D_1F800010");
extern H_h61EC D_8006B214_h61EC asm("D_8006B214");
extern s32 VectorNormal_h61EC(V_h61EC *, V_h61EC *) asm("VectorNormal");
extern s32 func_8004208C_h61EC(s32, s32, s32) asm("func_8004208C");
extern s32 func_80041F6C_h61EC(s32) asm("func_80041F6C");
extern void func_8009B098_h61EC(S_h61EC *, s32) asm("func_8009B098");
extern void func_8009B0D8_h61EC(S_h61EC *, s32, s32) asm("func_8009B0D8");
extern void func_80094140_h61EC(S_h61EC *) asm("func_80094140");
extern void func_80094318_h61EC(S_h61EC *) asm("func_80094318");
extern void func_80097918_h61EC(S_h61EC *, void *, void *) asm("func_80097918");
void func_801C61EC(void) {
    P_h61EC *p = func_800309D0_h61EC(0);
    s32 t = D_801C6794_h61EC;
    S_h61EC *q;
    s32 n, d;

    D_801C67A0_h61EC = p;
    q = p->q;
    t -= 0x180;
    switch (t + 0x180) {
    case 0x180:
        q->v.x += D_801C67AC_h61EC.x * D_1F800010_h61EC;
        q->v.y += D_801C67AC_h61EC.y * D_1F800010_h61EC;
        q->v.z += D_801C67AC_h61EC.z * D_1F800010_h61EC;
        break;
    case 0x181:
        D_801C67AC_h61EC.x = ((D_8006B214_h61EC.x << 12) - q->v.x) >> 12;
        D_801C67AC_h61EC.y = ((D_8006B214_h61EC.y << 12) - q->v.y) >> 12;
        D_801C67AC_h61EC.z = ((D_8006B214_h61EC.z << 12) - q->v.z) >> 12;
        VectorNormal_h61EC(&D_801C67AC_h61EC, &D_801C67AC_h61EC);
        D_801C67AC_h61EC.x *= D_801C67BC_h61EC;
        D_801C67AC_h61EC.y *= D_801C67BC_h61EC;
        D_801C67AC_h61EC.z *= D_801C67BC_h61EC;
        q->v.x += D_801C67AC_h61EC.x * D_1F800010_h61EC;
        q->v.y += D_801C67AC_h61EC.y * D_1F800010_h61EC;
        q->v.z += D_801C67AC_h61EC.z * D_1F800010_h61EC;
        q->h.x += D_1F800010_h61EC * 10;
        q->h.y += D_1F800010_h61EC * 30;
        q->h.z += D_1F800010_h61EC * 40;
        break;
    case 0x182:
        D_801C67AC_h61EC.x = ((D_8006B214_h61EC.x << 12) - q->v.x) >> 12;
        D_801C67AC_h61EC.y = ((D_8006B214_h61EC.y << 12) - q->v.y) >> 12;
        D_801C67AC_h61EC.z = ((D_8006B214_h61EC.z << 12) - q->v.z) >> 12;
        VectorNormal_h61EC(&D_801C67AC_h61EC, &D_801C67AC_h61EC);
        D_801C67AC_h61EC.x *= D_801C67BC_h61EC;
        D_801C67AC_h61EC.y *= D_801C67BC_h61EC;
        D_801C67AC_h61EC.z *= D_801C67BC_h61EC;
        q->v.x += D_801C67AC_h61EC.x * D_1F800010_h61EC;
        q->v.y += D_801C67AC_h61EC.y * D_1F800010_h61EC;
        q->v.z += D_801C67AC_h61EC.z * D_1F800010_h61EC;
        q->h.x += D_1F800010_h61EC * 50;
        q->h.y += D_1F800010_h61EC * 100;
        q->h.z += D_1F800010_h61EC * 140;
        if (q->v.y < -10000) {
            q->v.y = -10000;
        }
        break;
    case 0x183:
        q->v.x = D_801C67CC_h61EC.x;
        q->v.z = D_801C67CC_h61EC.z;
        q->v.y += (D_801C67BC_h61EC * D_1F800010_h61EC) << 12;
        D_801C67BC_h61EC += 30;
        if (q->v.y > 0) {
            q->v.y = 0;
            D_801C6794_h61EC = 0x184;
            n = 0;
            while ((n = func_8004208C_h61EC(n, 0x1A, 0x64616564)) != 0) {
                d = func_80041F6C_h61EC(n);
            }
            func_8009B098_h61EC(q, d);
            func_8009B0D8_h61EC(q, 0x80, 7);
        }
        func_80094140_h61EC(q);
        func_80094318_h61EC(q);
        func_80097918_h61EC(q, q->u1E4, q->u1EC);
        break;
    case 0x184:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6718);

const s32 D_801C6790 = 0;

typedef struct { s32 a, b, c, d; } V16_g;
typedef struct { s16 x, y, z, w; } SV_g;
extern void *D_801C67A0_g asm("D_801C67A0");
extern V16_g D_801C67CC_g asm("D_801C67CC");
extern SV_g D_801C67DC_g asm("D_801C67DC");
extern u8 D_801C6718_g asm("D_801C6718");
u8 **func_800309D0_g(s32) asm("func_800309D0");
void func_800961A4_g(u8 *, s32) asm("func_800961A4");
void func_80029C94_g(void *) asm("func_80029C94");
void func_801C6638(void) { u8 **o = func_800309D0_g(0); u8 *p = *o; D_801C67A0_g = o; *(V16_g *)(p + 0x84) = D_801C67CC_g; *(SV_g *)(p + 0xA4) = D_801C67DC_g; func_800961A4_g(p, 1); func_80029C94_g(&D_801C6718_g); }

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6794);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67A0);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67AC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67BC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67DC);
