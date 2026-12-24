#include "common.h"

typedef struct { u8 p[0x2D]; u8 b2D; u8 q[0x9E]; } Pc_h3174;
typedef struct { Pc_h3174 pc[44]; u8 q[0x170]; u16 h2480[3]; u8 r[0x95E]; u8 b2DE4[4]; } Sv_h3174;
typedef struct { u8 p[0x17]; u8 dfe, isbg, r0, g0, b0; u8 q[0x40]; u8 disp[8]; s16 x, y, w, h; u8 r[0x4024]; } Dp_h3174;
typedef struct { s16 h0, h1, h2; } Tr_h3174;
extern s32 D_800A1204_h3174 asm("D_800A1204");
extern Sv_h3174 D_8006EBC8_h3174 asm("D_8006EBC8");
extern s16 D_801F4054_h3174 asm("D_801F4054");
extern s16 D_801F4056_h3174 asm("D_801F4054+2");
extern s16 D_801F4058_h3174 asm("D_801F4058");
extern s32 D_801F31A4_h3174 asm("D_801F31A4");
extern Dp_h3174 D_8007EE88_h3174[] asm("D_8007EE88");
extern u8 D_8006B43E_h3174 asm("D_8006B43E");
extern void SetDefDrawEnv_h3174(void *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_h3174(void *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_80026784_h3174(s32, s32) asm("func_80026784");
extern void func_800267A4_h3174(s32) asm("func_800267A4");
extern void func_8003CB78_h3174(s32, s32) asm("func_8003CB78");
extern s32 func_8004208C_h3174(s32, s32, s32) asm("func_8004208C");
extern s32 func_80041F6C_h3174(s32) asm("func_80041F6C");
extern s32 func_80041F0C_h3174(s32, s32) asm("func_80041F0C");
extern s32 D_801F4080_h3174 asm("D_801F4080");
extern s32 D_801F408C_h3174 asm("D_801F408C");
extern s32 D_801F4084_h3174 asm("D_801F4084");
extern s32 D_801F4000_h3174[] asm("D_801F4000");
extern s32 D_801F4070_h3174 asm("D_801F4070");
extern s32 D_801F409C_h3174 asm("D_801F409C");
extern s32 D_800E6908_h3174 asm("D_800E6908");
extern s32 D_801F4060_h3174 asm("D_801F4060");
extern s32 D_801F4050_h3174 asm("D_801F4050");
extern s32 D_800E6968_h3174 asm("D_800E6968");
extern s32 D_801F3188_h3174 asm("D_801F3188");
extern void func_801D4BE4_h3174(void) asm("func_801D4BE4");
extern void func_801D4460_h3174(void) asm("func_801D4460");
extern void func_801D8E98_h3174(void) asm("func_801D8E98");
extern void func_801D3A74_h3174(void) asm("func_801D3A74");
extern void func_801D3F7C_h3174(void) asm("func_801D3F7C");
extern s32 D_801F319C_h3174 asm("D_801F319C");
/* Set the menu up: screen, fonts, window parts, then the page that was asked for. */
void func_801D3174(s32 mode) {
    s32 s, i;
    Dp_h3174 *d;

    D_800A1204_h3174 = 1;
    if (D_8006EBC8_h3174.h2480[0]) {
        D_801F4054_h3174 = D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[0]].b2D;
        D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[0]].b2D = D_8006EBC8_h3174.h2480[0];
        D_801F4056_h3174 = D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[1]].b2D;
        D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[1]].b2D = D_8006EBC8_h3174.h2480[1];
        D_801F4058_h3174 = D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[2]].b2D;
        D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[2]].b2D = D_8006EBC8_h3174.h2480[2];
    }
    if (mode == 3) {
        D_801F31A4_h3174 = 1;
    }
    if (mode == 0x30) {
        D_801F31A4_h3174 = 2;
    }
    if (mode == 4) {
        D_801F31A4_h3174 = 3;
    }
    D_8006B43E_h3174 = 0;
    SetDefDrawEnv_h3174(&D_8007EE88_h3174[0], 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h3174(D_8007EE88_h3174[0].disp, 0, 0, 0x200, 0x1C0);
    d = &D_8007EE88_h3174[1];
    SetDefDrawEnv_h3174(d, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h3174(D_8007EE88_h3174[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88_h3174[1].w = D_8007EE88_h3174[0].w = 0x100;
    D_8007EE88_h3174[1].h = D_8007EE88_h3174[0].h = 0xD8;
    D_8007EE88_h3174[1].y = D_8007EE88_h3174[0].y = 0xA;
    D_8007EE88_h3174[1].x = D_8007EE88_h3174[0].x = 0;
    func_80026784_h3174(0x140, 0xF0);
    func_800267A4_h3174(0x200);
    D_8007EE88_h3174[0].isbg = D_8007EE88_h3174[1].isbg = 0;
    D_8007EE88_h3174[0].dfe = D_8007EE88_h3174[1].dfe = 0;
    D_8007EE88_h3174[0].r0 = 0x48;
    D_8007EE88_h3174[0].g0 = 0x40;
    D_8007EE88_h3174[0].b0 = 0x38;
    d->r0 = 0x48;
    d->g0 = 0x40;
    d->b0 = 0x38;
    func_8003CB78_h3174(0x9C40, 1);
    s = 0;
    while ((s = func_8004208C_h3174(s, 14, 0x6F636564))) {
        D_801F4080_h3174 = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 14, 0x31636564))) {
        D_801F408C_h3174 = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 14, 0x69726168))) {
        D_801F4084_h3174 = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x6E69616D))) {
        D_801F4000_h3174[0] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x65657267))) {
        D_801F4000_h3174[1] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x74696877))) {
        D_801F4000_h3174[2] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x6F72756B))) {
        D_801F4000_h3174[3] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x646572))) {
        D_801F4000_h3174[4] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x6C6C6579))) {
        D_801F4000_h3174[5] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x65756C62))) {
        D_801F4000_h3174[6] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x656A696E))) {
        D_801F4000_h3174[8] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x6C6C6F72))) {
        D_801F4000_h3174[7] = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x6E6F6369))) {
        D_801F4070_h3174 = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x696A7573))) {
        D_801F409C_h3174 = func_80041F6C_h3174(s);
    }
    while ((s = func_8004208C_h3174(s, 3, 0x6F667375))) {
        D_800E6908_h3174 = func_80041F6C_h3174(s);
    }
    D_801F4060_h3174 = func_80041F6C_h3174(func_80041F0C_h3174(7, 0x6A696167));
    D_801F4050_h3174 = func_80041F6C_h3174(func_80041F0C_h3174(7, 0x6C627473));
    D_800E6968_h3174 = func_80041F6C_h3174(func_80041F0C_h3174(7, 0x7373656D));
    switch (mode) {
    case 4:
        func_801D4BE4_h3174();
        break;
    case 3:
    case 0x30:
        func_801D4460_h3174();
        break;
    default:
        D_801F3188_h3174 = 0;
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8_h3174.b2DE4[i] < 0x2C) {
                D_801F3188_h3174++;
            }
        }
        func_801D8E98_h3174();
        func_801D3A74_h3174();
        break;
    }
    func_801D3F7C_h3174();
    D_800A1204_h3174 = 2;
    D_8006B43E_h3174 = 1;
    if (D_801F319C_h3174 == 0 && D_8006EBC8_h3174.h2480[0]) {
        D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[0]].b2D = D_801F4054_h3174;
        D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[1]].b2D = D_801F4056_h3174;
        D_8006EBC8_h3174.pc[D_8006EBC8_h3174.b2DE4[2]].b2D = D_801F4058_h3174;
    }
}

extern s32 D_801F3184_hm38CC asm("D_801F3184"); extern volatile s32 D_801F31AC_hm38CC asm("D_801F31AC"); extern s32 D_801F31B0_hm38CC asm("D_801F31B0"); extern u8 *D_801F405C_hm38CC asm("D_801F405C"); extern s32 D_801F31B8_hm38CC asm("D_801F31B8"); extern u8 D_8007EE88_hm38CC[] asm("D_8007EE88");
s32 DrawSync_hm38CC(s32) asm("DrawSync"); s32 GetODE_hm38CC(void) asm("GetODE"); void PutDispEnv_hm38CC(u8 *) asm("PutDispEnv"); void PutDrawEnv_hm38CC(u8 *) asm("PutDrawEnv"); void DrawOTag_hm38CC(u8 *) asm("DrawOTag"); s32 VSync_hm38CC(s32) asm("VSync");
void func_801D38CC(void) { s32 o; if (D_801F3184_hm38CC != 0) { D_801F31AC_hm38CC = 0; return; } if (DrawSync_hm38CC(1) != 0) return; do { o = GetODE_hm38CC(); } while (D_801F31B0_hm38CC == o); D_801F31B0_hm38CC = o; PutDispEnv_hm38CC(D_801F405C_hm38CC + 0x5C); PutDrawEnv_hm38CC(D_801F405C_hm38CC); if (D_801F31AC_hm38CC != 0) { DrawOTag_hm38CC(D_801F405C_hm38CC + 0x86C); D_801F31B8_hm38CC = VSync_hm38CC(1); D_801F31AC_hm38CC = 0; } else { DrawOTag_hm38CC(D_801F405C_hm38CC == D_8007EE88_hm38CC ? D_8007EE88_hm38CC + 0x48FC : D_8007EE88_hm38CC + 0x86C); D_801F31B8_hm38CC = VSync_hm38CC(1); } }

extern s32 D_801F4078_hm39C0 asm("D_801F4078"); extern volatile s32 D_801F31B0_hm39C0 asm("D_801F31B0"); void func_801D38CC_hm39C0(void) asm("func_801D38CC");
s32 VSync_hm39C0(s32) asm("VSync"); s32 GetODE_hm39C0(void) asm("GetODE"); void func_8003F920_hm39C0(s32 *) asm("func_8003F920");
void func_801D39C0(void) { D_801F4078_hm39C0 = (s32)func_801D38CC_hm39C0; VSync_hm39C0(0); D_801F31B0_hm39C0 = GetODE_hm39C0() == 0; func_8003F920_hm39C0(&D_801F4078_hm39C0); }

s32 VSync_b15(s32) asm("VSync");
s32 func_8003F8C4_b15(s32 *) asm("func_8003F8C4");
extern s32 D_801F4078_b15 asm("D_801F4078");

void func_801D3A18(void) {
    VSync_b15(0);
    func_8003F8C4_b15(&D_801F4078_b15);
}

s32 VSync_b16(s32) asm("VSync");
extern s32 D_801F31B4_b16 asm("D_801F31B4");
extern s32 D_801F31B8_b16 asm("D_801F31B8");

void func_801D3A44(void) {
    D_801F31B4_b16 = VSync_b16(1) - D_801F31B8_b16;
}

typedef struct { s16 h0, h2, h4, h6; u8 p[0x54]; u8 disp[0x14]; u32 ot[0x1008]; } Db_h3A74;
typedef struct { s32 m[8]; } Mx_h3A74;
typedef struct { s16 h0, h2, h4, h6; } Q4_h3A74;
typedef struct { s16 x, y, w, h; } Rc_h3A74;
typedef s32 (*Fa_h3A74)(s32);
typedef void (*Fb_h3A74)(void);
extern void func_801D3A74_h3A74(void) asm("func_801D3A74");
extern const Mx_h3A74 D_801F1B9C_h3A74 asm("D_801F1B9C");
extern s32 D_80071C78_h3A74 asm("D_80071C78");
extern s32 D_800641B4_h3A74 asm("D_800641B4");
extern s32 D_801F4108_h3A74 asm("D_801F4108");
extern Db_h3A74 *D_801F405C_h3A74 asm("D_801F405C");
extern Db_h3A74 D_8007EE88_h3A74[2] asm("D_8007EE88");
extern void func_801D79C4_h3A74(s32) asm("func_801D79C4");
extern void func_801D51A4_h3A74(void) asm("func_801D51A4");
extern void func_801D9430_h3A74(void) asm("func_801D9430");
extern void ClearOTagR_h3A74(void *, s32) asm("ClearOTagR");
extern void DrawSync_h3A74(s32) asm("DrawSync");
extern void VSync_h3A74(s32) asm("VSync");
extern void func_8003CC2C_h3A74(s32) asm("func_8003CC2C");
extern u32 *D_8007EE0C_h3A74 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h3A74 asm("D_8007EDFC");
extern void func_800307F8_h3A74(u32 *) asm("func_800307F8");
extern void func_80032FAC_h3A74(Mx_h3A74 *) asm("func_80032FAC");
extern void func_8003E444_h3A74(void) asm("func_8003E444");
extern s32 D_801F3198_h3A74 asm("D_801F3198");
extern Q4_h3A74 D_8007E9E8_h3A74 asm("D_8007E9E8");
extern s32 D_801F3190_h3A74 asm("D_801F3190");
extern s32 D_801F3194_h3A74 asm("D_801F3194");
extern volatile s32 D_801F3184_h3A74 asm("D_801F3184");
extern void func_801D8600_h3A74(u32 *) asm("func_801D8600");
extern void func_801D8784_h3A74(u32 *) asm("func_801D8784");
extern void func_801D8930_h3A74(s32, s32, s32, s32, u32 *) asm("func_801D8930");
extern s32 D_801F4080_h3A74 asm("D_801F4080");
extern s32 D_801F408C_h3A74 asm("D_801F408C");
extern Fa_h3A74 D_801F3238_h3A74[] asm("D_801F3238");
extern Fb_h3A74 D_801F3218_h3A74[] asm("D_801F3218");
extern void func_801D6740_h3A74(void) asm("func_801D6740");
extern void SetDispMask_h3A74(s32) asm("SetDispMask");
extern void func_801EAA28_h3A74(void) asm("func_801EAA28");
extern void func_801DDC00_h3A74(void) asm("func_801DDC00");
extern void MoveImage2_h3A74(Rc_h3A74 *, s32, s32) asm("MoveImage2");
extern s32 D_801F31C4_h3A74 asm("D_801F31C4");
extern void func_801D8E98_h3A74(void) asm("func_801D8E98");
extern void func_801D8D48_h3A74(s32, u32 *) asm("func_801D8D48");
extern void func_801D8F28_h3A74(void) asm("func_801D8F28");
extern void func_80030680_h3A74(void) asm("func_80030680");
extern volatile s32 D_801F31AC_h3A74 asm("D_801F31AC");
extern void PutDispEnv_h3A74(void *) asm("PutDispEnv");
extern void PutDrawEnv_h3A74(void *) asm("PutDrawEnv");
extern void DrawOTag_h3A74(void *) asm("DrawOTag");
extern void func_80044EE0_h3A74(s32) asm("func_80044EE0");
extern s32 D_801F4090_h3A74 asm("D_801F4090");
extern void func_8003D504_h3A74(s32) asm("func_8003D504");
extern void ResetGraph_h3A74(s32) asm("ResetGraph");
extern void func_8003CCB0_h3A74(void) asm("func_8003CCB0");
void func_801D3A74_h3A74(void) {
    s32 n = 0;
    s32 pad[2];
    Mx_h3A74 m = D_801F1B9C_h3A74;
    Rc_h3A74 r;
    s32 i;
    s32 mode = 0;
    s32 k;

    if (D_80071C78_h3A74 & 1) {
        D_801F4108_h3A74 = D_800641B4_h3A74;
    } else {
        D_801F4108_h3A74 = 0;
    }
    func_801D79C4_h3A74(D_801F4108_h3A74);
    func_801D51A4_h3A74();
    func_801D9430_h3A74();
    ClearOTagR_h3A74(D_8007EE88_h3A74[0].ot, 0x1008);
    ClearOTagR_h3A74(D_8007EE88_h3A74[1].ot, 0x1008);
    D_801F405C_h3A74 = &D_8007EE88_h3A74[0];
    DrawSync_h3A74(0);
    VSync_h3A74(0);
    while (1) {
        i = n & 1;
        D_801F405C_h3A74 = &D_8007EE88_h3A74[i];
        ClearOTagR_h3A74(D_801F405C_h3A74->ot, 0x200);
        func_8003CC2C_h3A74(i);
        D_8007EE0C_h3A74 = D_801F405C_h3A74->ot;
        D_8007EDFC_h3A74 = D_801F405C_h3A74->ot;
        func_800307F8_h3A74(D_801F405C_h3A74->ot + 2);
        func_80032FAC_h3A74(&m);
        func_8003E444_h3A74();
        if (D_801F3198_h3A74 == 0) {
            D_8007E9E8_h3A74.h0 = 0;
            D_8007E9E8_h3A74.h6 = 0;
            D_8007E9E8_h3A74.h2 = 0;
        }
        if (D_801F3190_h3A74 == 0) {
            if (mode != 6) {
                func_801D8600_h3A74(D_8007EE0C_h3A74 + 0x1FF);
                func_801D8930_h3A74(0x48, 0x187, 0x1000, D_801F4080_h3A74, D_8007EE0C_h3A74 + 9);
                func_801D8930_h3A74(0xD9, -0x10, 0xCCC, D_801F408C_h3A74, D_8007EE0C_h3A74 + 9);
            } else {
                func_801D8784_h3A74(D_8007EE0C_h3A74 + 0x1FF);
            }
            k = D_801F3238_h3A74[mode](i);
            if (k == -1) {
                break;
            }
            if (D_801F3190_h3A74 == 0) {
                if (k > 0) {
                    func_801D6740_h3A74();
                    mode = k - 1;
                    D_801F3184_h3A74 = 1;
                    D_801F3218_h3A74[mode]();
                    D_801F3184_h3A74 = 0;
                }
            } else {
                D_801F3194_h3A74 = 0x1E;
            }
        } else if (D_801F3194_h3A74 == 0) {
            if (mode == 6) {
                SetDispMask_h3A74(0);
                func_801EAA28_h3A74();
                {
                    Db_h3A74 *q;

                    D_8007EE88_h3A74[0].h0 = 0;
                    D_8007EE88_h3A74[0].h2 = 0;
                    D_8007EE88_h3A74[0].h4 = 0x200;
                    D_8007EE88_h3A74[0].h6 = 0x1C0;
                    q = &D_8007EE88_h3A74[1];
                    q->h0 = 0;
                    q->h2 = 0;
                    q->h4 = 0x200;
                    q->h6 = 0x1C0;
                }
                r.x = 0x280;
                r.y = 0;
                r.w = 0x40;
                r.h = 0x100;
                MoveImage2_h3A74(&r, 0x200, 0);
                DrawSync_h3A74(0);
                D_801F31C4_h3A74 = 0;
                func_801D8E98_h3A74();
            } else if (mode == 2) {
                SetDispMask_h3A74(0);
                func_801DDC00_h3A74();
            }
            mode = k - 1;
            D_801F3190_h3A74 = 0;
            func_801D6740_h3A74();
            D_801F3184_h3A74 = 1;
            D_801F3218_h3A74[mode]();
            D_801F3184_h3A74 = 0;
        } else if (D_801F3190_h3A74 < 0x1C) {
            if (mode != 6) {
                {
                    Db_h3A74 *q;

                    D_8007EE88_h3A74[0].h0 = 0;
                    D_8007EE88_h3A74[0].h2 = 0;
                    D_8007EE88_h3A74[0].h4 = 0x200;
                    D_8007EE88_h3A74[0].h6 = 0x1C0;
                    q = &D_8007EE88_h3A74[1];
                    q->h0 = 0;
                    q->h2 = 0;
                    q->h4 = 0x200;
                    q->h6 = 0x1C0;
                }
            }
            func_801D8D48_h3A74(0x10, D_8007EE0C_h3A74);
            D_801F3194_h3A74--;
        }
        if (D_801F3190_h3A74 == 0 || D_801F3194_h3A74 < 0x1C) {
            func_801D8F28_h3A74();
        }
        func_80030680_h3A74();
        if (mode != 1 || D_801F3190_h3A74 != 0) {
            VSync_h3A74(0);
            DrawSync_h3A74(0);
            PutDispEnv_h3A74(D_801F405C_h3A74->disp);
            PutDrawEnv_h3A74(D_801F405C_h3A74);
            DrawOTag_h3A74(&D_801F405C_h3A74->ot[0x1FF]);
        } else {
            D_801F31AC_h3A74 = mode;
            while (D_801F31AC_h3A74 != 0) {
            }
            VSync_h3A74(1);
        }
        n++;
    }
    func_80044EE0_h3A74(0);
    if (D_801F4090_h3A74 != 0) {
        func_8003D504_h3A74(D_801F4090_h3A74);
    }
    DrawSync_h3A74(0);
    ResetGraph_h3A74(1);
    func_8003CCB0_h3A74();
    D_800641B4_h3A74 = D_801F4108_h3A74;
}

void func_801D3F7C(void) {
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_3F84;
typedef struct { u32 tag; u32 code; } DT_3F84;
extern u8 *D_1F800014_hm3F84 asm("D_1F800014"); extern u8 *D_8007EE0C_hm3F84 asm("D_8007EE0C"); void AddPrim_hm3F84(void *, void *) asm("AddPrim"); u16 GetClut_hm3F84(s32, s32) asm("GetClut");
#define GTP(tp, abr, x, y) ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))
void func_801D3F84(void) { s32 i, j; SP_3F84 *p; DT_3F84 *t; for (j = 0; j < 2; j++) { for (i = 0; i < 5; i++) { p = (SP_3F84 *)D_1F800014_hm3F84; D_1F800014_hm3F84 = (u8 *)(p + 1); if (j <= 0) { p->x0 = i << 7; p->y0 = 0; p->w = 0x80; p->h = 0x100; p->clut = GetClut_hm3F84(0x280, 0x1FE); } else { p->x0 = i << 7; p->y0 = 0x100; p->w = 0x80; p->h = 0xC0; p->clut = GetClut_hm3F84(0x280, 0x1FF); } ((u8 *)p)[3] = 4; p->u0 = 0; p->v0 = 0; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; p->code = 0x64; AddPrim_hm3F84(D_8007EE0C_hm3F84 + 0x28, p); t = (DT_3F84 *)D_1F800014_hm3F84; D_1F800014_hm3F84 = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE1000000 | GTP(1, 0, (i << 6) + 0x280, j << 8); AddPrim_hm3F84(D_8007EE0C_hm3F84 + 0x28, t); } } }
#undef GTP

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_4108;
typedef struct { u32 tag; u32 code; } DT_4108;
typedef struct { u8 pad[0x14]; u8 *prim; } SC_4108;
extern u8 *D_8007EE0C_hm4108 asm("D_8007EE0C"); u16 GetClut_hm4108(s32, s32) asm("GetClut"); void AddPrim_hm4108(void *, void *) asm("AddPrim");
#define GTP(tp, abr, x, y) ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))
void func_801D4108(s32 x, s32 y, s32 k) { SP_4108 *p; DT_4108 *t; s32 hi = 0; if (k >= 8) { hi = 1; k -= 8; } p = (SP_4108 *)((SC_4108 *)0x1F800000)->prim; ((SC_4108 *)0x1F800000)->prim = (u8 *)(p + 1); p->w = 0x100; p->h = 0x20; p->x0 = x; p->y0 = y; p->u0 = 0; p->v0 = k << 5; p->clut = GetClut_hm4108(0, 0x1F8); p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; ((u8 *)p)[3] = 4; p->code = 0x64; AddPrim_hm4108(D_8007EE0C_hm4108 + 0x24, p); t = (DT_4108 *)((SC_4108 *)0x1F800000)->prim; ((SC_4108 *)0x1F800000)->prim = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE1000000 | 0x200 | (GTP(0, 0, 0x3C0, hi << 8) & 0x9FF); AddPrim_hm4108(D_8007EE0C_hm4108 + 0x24, t); }
#undef GTP

void func_801D4108_hm420C(s32, s32, s32) asm("func_801D4108");
void func_801D420C(s32 a0, s32 a1) { s32 i; s32 v; for (i = 0; i < 2; i++) { if (i == a0) v = i * 2 + 1; else v = i * 2; func_801D4108_hm420C(0, i * 0x20 + 0x10E, v + a1 * 4); } }

s32 func_801D4108_b17(s32, s32, s32) asm("func_801D4108");
s32 func_801D420C_b17(s32, s32) asm("func_801D420C");

void func_801D427C(s32 arg0) {
    func_801D4108_b17(0x13A, 0xC8, 8);
    func_801D4108_b17(0x23A, 0xC8, 9);
    func_801D420C_b17(arg0, 1);
}

void LoadImage_hm42C8(void *, void *) asm("LoadImage"); s32 DrawSync_hm42C8(s32) asm("DrawSync");
void func_801D42C8(s32 *t) { u8 pad[8]; u8 *p = (u8 *)(t + 2); if (t[1] & 8) { p += t[2]; LoadImage_hm42C8(t + 3, t + 5); DrawSync_hm42C8(0); } t = (s32 *)p; LoadImage_hm42C8(t + 1, t + 3); DrawSync_hm42C8(0); }

extern s32 func_80044924_h4330(s32) asm("func_80044924");
extern void *func_8003D8F4_h4330(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h4330(s32, void *, s32) asm("func_80045F14");
extern s32 func_80044EE0_h4330(s32) asm("func_80044EE0");
extern void func_8004582C_h4330(s32) asm("func_8004582C");
extern void func_801D42C8_h4330(void *) asm("func_801D42C8");
extern void func_8003D504_h4330(void *) asm("func_8003D504");
extern s32 D_801F31A4_h4330 asm("D_801F31A4");
extern s32 DrawSync_h4330(s32) asm("DrawSync");
void func_801D4330(void) {
    void *p;

    func_8004582C_h4330(9);
    p = func_8003D8F4_h4330(func_80044924_h4330(0xB9), 0, 6);
    func_80045F14_h4330(0xB9, p, 0);
    func_80044EE0_h4330(0);
    func_801D42C8_h4330(p);
    func_8003D504_h4330(p);
    p = func_8003D8F4_h4330(func_80044924_h4330(0xBA), 0, 6);
    func_80045F14_h4330(0xBA, p, 0);
    func_80044EE0_h4330(0);
    func_801D42C8_h4330(p);
    func_8003D504_h4330(p);
    if (D_801F31A4_h4330 == 2) {
        p = func_8003D8F4_h4330(func_80044924_h4330(0xC4), 0, 6);
        func_80045F14_h4330(0xC4, p, 0);
    } else {
        p = func_8003D8F4_h4330(func_80044924_h4330(0xBB), 0, 6);
        func_80045F14_h4330(0xBB, p, 0);
    }
    func_80044EE0_h4330(0);
    func_801D42C8_h4330(p);
    func_8003D504_h4330(p);
    DrawSync_h4330(0);
}

typedef struct { s16 x, y, w, h; } Rc_h4460;
typedef struct { s16 h0, h2, h4, h6; u8 p[0x54]; Rc_h4460 disp, scr; s32 pad; u32 ot[0x1008]; } Db_h4460;
typedef struct { s32 m[8]; } Mx_h4460;
typedef struct { s16 h0, h2, h4, h6; } Q4_h4460;
typedef struct { u16 h0, h2, h4, h6; } U4_h4460;
typedef struct { s32 w0, w4, w8, wC, w10; } Fz_h4460;
extern void func_801D4460_h4460(void) asm("func_801D4460");
extern const Mx_h4460 D_801F1B9C_h4460 asm("D_801F1B9C");
extern s32 D_800641B8_h4460 asm("D_800641B8");
extern void func_801D38CC_h4460(void) asm("func_801D38CC");
extern s32 D_801F317C_h4460 asm("D_801F317C");
extern Db_h4460 *D_801F405C_h4460 asm("D_801F405C");
extern Db_h4460 D_8007EE88_h4460[2] asm("D_8007EE88");
extern void func_800221E0_h4460(void) asm("func_800221E0");
extern void func_800DC324_h4460(s32) asm("func_800DC324");
extern void func_801D51A4_h4460(void) asm("func_801D51A4");
extern void SetDefDrawEnv_h4460(void *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_h4460(void *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_801EA648_h4460(void) asm("func_801EA648");
extern void ClearOTagR_h4460(void *, s32) asm("ClearOTagR");
extern void DrawSync_h4460(s32) asm("DrawSync");
extern void VSync_h4460(s32) asm("VSync");
extern void func_8003CC2C_h4460(s32) asm("func_8003CC2C");
extern u32 *D_8007EE0C_h4460 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h4460 asm("D_8007EDFC");
extern void func_800307F8_h4460(u32 *) asm("func_800307F8");
extern void func_80032FAC_h4460(Mx_h4460 *) asm("func_80032FAC");
extern void func_8003E444_h4460(void) asm("func_8003E444");
extern s32 D_801F3198_h4460 asm("D_801F3198");
extern U4_h4460 D_8007E9E8_h4460 asm("D_8007E9E8");
extern void SetDispMask_h4460(s32) asm("SetDispMask");
extern s32 func_801EC2D0_h4460(s32) asm("func_801EC2D0");
extern void func_80041C0C_h4460(void *) asm("func_80041C0C");
extern void func_8003D504_h4460(void *) asm("func_8003D504");
extern void func_801D3F84_h4460(void) asm("func_801D3F84");
extern Fz_h4460 D_801F4100_h4460 asm("D_801F4100");
extern void func_801D420C_h4460(s32, s32) asm("func_801D420C");
extern void func_801D427C_h4460(s32, s32) asm("func_801D427C");
extern void func_801D9220_h4460(s32) asm("func_801D9220");
extern s32 PadGetState_h4460(s32) asm("PadGetState");
extern s32 PadInfoAct_h4460(s32, s32, s32) asm("PadInfoAct");
extern s32 D_801F31A4_h4460 asm("D_801F31A4");
extern void func_8002BB70_h4460(s32) asm("func_8002BB70");
extern void func_8001AA04_h4460(s32) asm("func_8001AA04");
extern void func_801D4330_h4460(void) asm("func_801D4330");
extern void func_8004582C_h4460(s32) asm("func_8004582C");
extern s32 func_80044924_h4460(s32) asm("func_80044924");
extern void *func_8003D8F4_h4460(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h4460(s32, void *, s32) asm("func_80045F14");
extern s32 func_80044EE0_h4460(s32) asm("func_80044EE0");
extern void func_80041AEC_h4460(void *) asm("func_80041AEC");
extern void func_80042004_h4460(void *) asm("func_80042004");
extern void func_80030680_h4460(void) asm("func_80030680");
extern void PutDispEnv_h4460(void *) asm("PutDispEnv");
extern void PutDrawEnv_h4460(void *) asm("PutDrawEnv");
extern void DrawOTag_h4460(void *) asm("DrawOTag");
extern s32 func_8004A33C_h4460(s32) asm("func_8004A33C");
extern void func_801EFA44_h4460(void) asm("func_801EFA44");
extern void ResetGraph_h4460(s32) asm("ResetGraph");
extern void func_8003CCB0_h4460(void) asm("func_8003CCB0");
void func_801D4460_h4460(void) {
    s32 n = 0;
    s32 mode = 0;
    s32 sel = 0;
    s32 wt = 0;
    s32 lock = 0;
    s32 pad[2];
    void *cb[2];
    Mx_h4460 m = D_801F1B9C_h4460;
    s32 del = 0;
    s32 go = 0;
    void *f;
    void *p;
    s32 i, k;
    Db_h4460 *b;

    D_800641B8_h4460 = 0;
    func_800221E0_h4460();
    func_800DC324_h4460(0);
    DrawSync_h4460(0);
    b = D_8007EE88_h4460;
    SetDefDrawEnv_h4460(&b[0], 0, 0, 0x280, 0x1C0);
    SetDefDispEnv_h4460(&b[0].disp, 0, 0, 0x280, 0x1C0);
    SetDefDrawEnv_h4460(&b[1], 0, 0, 0x280, 0x1C0);
    SetDefDispEnv_h4460(&b[1].disp, 0, 0, 0x280, 0x1C0);
    b[1].scr.h = b[0].scr.h = 0xD8;
    b[1].scr.y = b[0].scr.y = 0xA;
    cb[0] = func_801D38CC_h4460;
    D_801F317C_h4460 = 0;
    func_801D51A4_h4460();
    ClearOTagR_h4460(b[0].ot, 0x1008);
    ClearOTagR_h4460(b[1].ot, 0x1008);
    D_801F405C_h4460 = &b[0];
    func_801D4330_h4460();
    D_801F4100_h4460.w10 = 0;
    DrawSync_h4460(0);
    VSync_h4460(0);
    while (1) {
        if (n >= 3) {
            SetDispMask_h4460(1);
        }
        i = n & 1;
        D_801F405C_h4460 = &D_8007EE88_h4460[i];
        ClearOTagR_h4460(D_801F405C_h4460->ot, 0x100);
        func_8003CC2C_h4460(i);
        D_8007EE0C_h4460 = D_801F405C_h4460->ot;
        D_8007EDFC_h4460 = D_801F405C_h4460->ot;
        func_800307F8_h4460(D_801F405C_h4460->ot + 2);
        func_80032FAC_h4460(&m);
        func_8003E444_h4460();
        if (D_801F3198_h4460 == 0) {
            D_8007E9E8_h4460.h0 = 0;
            D_8007E9E8_h4460.h6 = 0;
            D_8007E9E8_h4460.h2 = 0;
        }
        if (lock != 0) {
            lock--;
        }
        if (mode == 1) {
            k = func_801EC2D0_h4460(i);
            if (k != 0) {
                if (k == -1) {
                    func_80041C0C_h4460(f);
                    func_8003D504_h4460(f);
                    break;
                }
                if (k == mode) {
                    func_80041C0C_h4460(f);
                    func_8003D504_h4460(f);
                    mode = 2;
                    wt = 4;
                    {
                        Db_h4460 *q;

                        D_8007EE88_h4460[0].h0 = 0;
                        D_8007EE88_h4460[0].h2 = 0;
                        D_8007EE88_h4460[0].h4 = 0;
                        D_8007EE88_h4460[0].h6 = 0;
                        q = &D_8007EE88_h4460[1];
                        q->h0 = 0;
                        q->h2 = 0;
                        q->h4 = 0;
                        q->h6 = 0;
                    }
                }
            }
        } else if (mode == 0) {
            if (wt != 0) {
                wt--;
            }
            if (go == 0) {
                func_801D3F84_h4460();
                if (D_801F4100_h4460.w10 == 0) {
                    func_801D420C_h4460(sel, 0);
                    if ((D_8007E9E8_h4460.h6 & 0x1000) && n >= 3) {
                        sel--;
                        if (sel < 0) {
                            sel = 1;
                        }
                        func_801D9220_h4460(1);
                        lock = 4;
                    }
                    if ((D_8007E9E8_h4460.h6 & 0x4000) && n >= 3) {
                        sel++;
                        if (sel >= 2) {
                            sel = 0;
                        }
                        func_801D9220_h4460(1);
                        lock = 4;
                    }
                    if ((D_8007E9E8_h4460.h2 & 0x20) && wt == 0 && n >= 3 && lock == 0) {
                        lock = 4;
                        func_801D9220_h4460(8);
                        if (sel == 1) {
                            go = 1;
                            del = 3;
                        } else {
                            D_801F4100_h4460.w10 = 1;
                            sel = 0;
                            if (PadGetState_h4460(0) == 6 && PadInfoAct_h4460(0, -1, 1) != 0) {
                                if (D_801F31A4_h4460 == 1) {
                                    func_8001AA04_h4460(0);
                                } else {
                                    func_8001AA04_h4460(2);
                                }
                                break;
                            }
                        }
                    }
                } else {
                    func_801D427C_h4460(sel, 0);
                    if ((D_8007E9E8_h4460.h6 & 0x1000) && n >= 3) {
                        sel--;
                        if (sel < 0) {
                            sel = 1;
                        }
                        func_801D9220_h4460(1);
                    }
                    if ((D_8007E9E8_h4460.h6 & 0x4000) && n >= 3) {
                        sel++;
                        if (sel >= 2) {
                            sel = 0;
                        }
                        func_801D9220_h4460(1);
                    }
                    if ((D_8007E9E8_h4460.h2 & 0x20) && n >= 3 && lock == 0) {
                        func_801D9220_h4460(8);
                        if (sel == 0) {
                            func_8002BB70_h4460(1);
                        } else {
                            func_8002BB70_h4460(0);
                        }
                        if (D_801F31A4_h4460 == 1) {
                            func_8001AA04_h4460(0);
                        } else {
                            func_8001AA04_h4460(2);
                        }
                        break;
                    }
                    if ((D_8007E9E8_h4460.h2 & 0x40) && n >= 3) {
                        func_801D9220_h4460(6);
                        D_801F4100_h4460.w10 = 0;
                        sel = 0;
                    }
                }
            }
        } else if (mode == 2) {
            if (wt == 0) {
                func_801D4330_h4460();
                mode = 0;
                wt = 2;
                D_801F4100_h4460.w10 = 0;
                {
                    Db_h4460 *q;

                    D_8007EE88_h4460[0].h0 = 0;
                    D_8007EE88_h4460[0].h2 = 0;
                    D_8007EE88_h4460[0].h4 = 0x280;
                    D_8007EE88_h4460[0].h6 = 0x1C0;
                    q = &D_8007EE88_h4460[1];
                    q->h0 = 0;
                    q->h2 = 0;
                    q->h4 = 0x280;
                    q->h6 = 0x1C0;
                }
            } else {
                wt--;
            }
        }
        if (go != 0) {
            if (del == 0) {
                func_8004582C_h4460(9);
                p = func_8003D8F4_h4460(func_80044924_h4460(0xC5), 0, 6);
                func_80045F14_h4460(0xC5, p, 0);
                func_80044EE0_h4460(0);
                func_80041AEC_h4460(p);
                func_80042004_h4460(p);
                func_80041C0C_h4460(p);
                func_8003D504_h4460(p);
                f = func_8003D8F4_h4460(func_80044924_h4460(0xBC), 0, 6);
                func_80045F14_h4460(0xBC, f, 0);
                func_80044EE0_h4460(0);
                func_80041AEC_h4460(f);
                func_80042004_h4460(f);
                func_801D51A4_h4460();
                func_801EA648_h4460();
                mode = 1;
                go = 0;
            } else {
                del--;
            }
        }
        func_80030680_h4460();
        n++;
        DrawSync_h4460(0);
        VSync_h4460(0);
        PutDispEnv_h4460(&D_801F405C_h4460->disp);
        PutDrawEnv_h4460(D_801F405C_h4460);
        DrawOTag_h4460(&D_801F405C_h4460->ot[0x1FF]);
    }
    while (func_8004A33C_h4460(0x40) != 0) {
    }
    func_801EFA44_h4460();
    func_80044EE0_h4460(0);
    DrawSync_h4460(0);
    ResetGraph_h4460(1);
    func_8003CCB0_h4460();
    DrawSync_h4460(0);
}

typedef struct { s16 x, y, w, h; } Rc_h4BE4;
typedef struct { s16 h0, h2; u8 p[0x58]; Rc_h4BE4 disp, scr; s32 pad; u32 ot[0x1008]; } Db_h4BE4;
typedef struct { s32 m[8]; } Mx_h4BE4;
typedef struct { void (*w0_h4BE4)(void); } Cb_h4BE4;
typedef struct { s16 h0, h2, h4, h6; } Q4_h4BE4;
extern void func_801D4BE4_h4BE4(void) asm("func_801D4BE4");
extern const Mx_h4BE4 D_801F1B9C_h4BE4 asm("D_801F1B9C");
extern void func_801D38CC_h4BE4(void) asm("func_801D38CC");
extern s32 D_80071C78_h4BE4 asm("D_80071C78");
extern s32 D_800641B4_h4BE4 asm("D_800641B4");
extern s32 D_801F4108_h4BE4 asm("D_801F4108");
extern Db_h4BE4 *D_801F405C_h4BE4 asm("D_801F405C");
extern Db_h4BE4 D_8007EE88_h4BE4[2] asm("D_8007EE88");
extern void func_801D79C4_h4BE4(s32) asm("func_801D79C4");
extern void func_801D51A4_h4BE4(void) asm("func_801D51A4");
extern void SetDefDrawEnv_h4BE4(void *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_h4BE4(void *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_801EA648_h4BE4(void) asm("func_801EA648");
extern void ClearOTagR_h4BE4(void *, s32) asm("ClearOTagR");
extern void DrawSync_h4BE4(s32) asm("DrawSync");
extern void VSync_h4BE4(s32) asm("VSync");
extern void func_8003CC2C_h4BE4(s32) asm("func_8003CC2C");
extern u32 *D_8007EE0C_h4BE4 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h4BE4 asm("D_8007EDFC");
extern void func_800307F8_h4BE4(u32 *) asm("func_800307F8");
extern void func_80032FAC_h4BE4(Mx_h4BE4 *) asm("func_80032FAC");
extern void func_8003E444_h4BE4(void) asm("func_8003E444");
extern s32 D_801F3198_h4BE4 asm("D_801F3198");
extern Q4_h4BE4 D_8007E9E8_h4BE4 asm("D_8007E9E8");
extern s32 D_801F4000_h4BE4 asm("D_801F4000");
extern void func_800DDF50_h4BE4(s32, s32, s32) asm("func_800DDF50");
extern void func_801D8784_h4BE4(u32 *) asm("func_801D8784");
extern s32 func_801EC2D0_h4BE4(s32) asm("func_801EC2D0");
extern void func_80030680_h4BE4(void) asm("func_80030680");
extern void PutDispEnv_h4BE4(void *) asm("PutDispEnv");
extern void PutDrawEnv_h4BE4(void *) asm("PutDrawEnv");
extern void DrawOTag_h4BE4(void *) asm("DrawOTag");
extern void func_80044EE0_h4BE4(s32) asm("func_80044EE0");
extern void ResetGraph_h4BE4(s32) asm("ResetGraph");
extern void func_8003CCB0_h4BE4(void) asm("func_8003CCB0");
void func_801D4BE4_h4BE4(void) {
    s32 n = 0;
    s32 pad[2];
    Mx_h4BE4 m = D_801F1B9C_h4BE4;
    void *cb[2];
    s32 i;

    cb[0] = func_801D38CC_h4BE4;
    if (D_80071C78_h4BE4 & 1) {
        D_801F4108_h4BE4 = D_800641B4_h4BE4;
    } else {
        D_801F4108_h4BE4 = 0;
    }
    func_801D79C4_h4BE4(D_801F4108_h4BE4);
    func_801D51A4_h4BE4();
    SetDefDrawEnv_h4BE4(&D_8007EE88_h4BE4[0], 0, 0, 0x280, 0x1C0);
    SetDefDispEnv_h4BE4(&D_8007EE88_h4BE4[0].disp, 0, 0, 0x280, 0x1C0);
    SetDefDrawEnv_h4BE4(&D_8007EE88_h4BE4[1], 0, 0, 0x280, 0x1C0);
    SetDefDispEnv_h4BE4(&D_8007EE88_h4BE4[1].disp, 0, 0, 0x280, 0x1C0);
    D_8007EE88_h4BE4[1].scr.w = D_8007EE88_h4BE4[0].scr.w = 0x100;
    D_8007EE88_h4BE4[1].scr.h = D_8007EE88_h4BE4[0].scr.h = 0xD8;
    D_8007EE88_h4BE4[1].scr.y = D_8007EE88_h4BE4[0].scr.y = 0xA;
    D_8007EE88_h4BE4[1].scr.x = D_8007EE88_h4BE4[0].scr.x = 0;
    func_801EA648_h4BE4();
    ClearOTagR_h4BE4(D_8007EE88_h4BE4[0].ot, 0x1008);
    ClearOTagR_h4BE4(D_8007EE88_h4BE4[1].ot, 0x1008);
    D_801F405C_h4BE4 = &D_8007EE88_h4BE4[0];
    DrawSync_h4BE4(0);
    VSync_h4BE4(0);
    while (1) {
        i = n & 1;
        D_801F405C_h4BE4 = &D_8007EE88_h4BE4[i];
        ClearOTagR_h4BE4(D_801F405C_h4BE4->ot, 0x200);
        func_8003CC2C_h4BE4(i);
        D_8007EE0C_h4BE4 = D_801F405C_h4BE4->ot;
        D_8007EDFC_h4BE4 = D_801F405C_h4BE4->ot;
        func_800307F8_h4BE4(D_801F405C_h4BE4->ot + 2);
        func_80032FAC_h4BE4(&m);
        func_8003E444_h4BE4();
        if (D_801F3198_h4BE4 == 0) {
            D_8007E9E8_h4BE4.h0 = 0;
            D_8007E9E8_h4BE4.h6 = 0;
            D_8007E9E8_h4BE4.h2 = 0;
        }
        func_800DDF50_h4BE4(D_8007EE88_h4BE4[0].h0, D_8007EE88_h4BE4[0].h2, D_801F4000_h4BE4);
        func_801D8784_h4BE4(D_8007EE0C_h4BE4 + 0x1FF);
        if (func_801EC2D0_h4BE4(i) != 0) {
            break;
        }
        func_80030680_h4BE4();
        n++;
        DrawSync_h4BE4(0);
        VSync_h4BE4(0);
        PutDispEnv_h4BE4(&D_801F405C_h4BE4->disp);
        PutDrawEnv_h4BE4(D_801F405C_h4BE4);
        DrawOTag_h4BE4(&D_801F405C_h4BE4->ot[0x1FF]);
    }
    func_80044EE0_h4BE4(0);
    DrawSync_h4BE4(0);
    ResetGraph_h4BE4(1);
    func_8003CCB0_h4BE4();
    D_800641B4_h4BE4 = D_801F4108_h4BE4;
}

/* near-twin of func_801DC3CC (0 immediates changed) */
extern s32 *D_801DFE80_801DC3CC_1F4060_b734 asm("D_801F4060");
/* Copies 15 rows of 8 bytes from block `blk` of the buffer at D_801F4060 (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void func_801D4EC8(s32 col, u8 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = D_801DFE80_801DC3CC_1F4060_b734;
    d = (s32 *)(dst + col * 8);
    i = 0;
    s += 0x10;
    s = (s32 *)((u8 *)s + (blk << 7));
    do {
        *d++ = *s++;
        i++;
        *d = *s++;
        d += 15;
    } while (i < 15);
}

/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void func_801D4F1C(s32 col, u16 *buf, u16 *src) {
    u16 *d;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    s = src;
    d = buf + col * 4;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            *d++ = 0;
        }
        d += 28;
    }
    d = buf + col * 4;
    d += 32;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            k = j + 1;
            if (j == 15) {
                k = 0;
            }
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            k = j + 1;
            *d |= ((*src >> k) & 1) * 2 << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
    src = s;
    d = buf + col * 4;
    for (i = 0; i < 15; i++) {
        for (j = 7; j >= 4; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 3; j >= 0; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 15; j >= 12; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d++;
        for (j = 11; j >= 8; j--) {
            *d |= ((*src >> j) & 1) << ((3 - (j & 3)) * 4);
        }
        d += 29;
        src++;
    }
}

/* near-twin of func_801D451C (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_c;
void LoadImage_c_b0_b703(Rect_c *, u16 *) asm("LoadImage");
s32 DrawSync_c_b0_b703(s32) asm("DrawSync");
void func_801D3C94_c_b0_1D54F8_b703(void) asm("func_801D54F8");
/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void func_801D51A4(void) {
    u16 clut[64];
    Rect_c r;

    r.x = 0x310;
    r.y = 0xC8;
    r.w = 4;
    r.h = 1;
    clut[0] = 0;
    clut[1] = 0x5694;
    clut[2] = 0x2529;
    clut[3] = 0x5694;
    LoadImage_c_b0_b703(&r, clut);
    DrawSync_c_b0_b703(0);
    func_801D3C94_c_b0_1D54F8_b703();
}

typedef struct { s16 x, y, w, h; } Rc_h5210;
extern s32 func_800225A4_h5210(s32) asm("func_800225A4");
extern void func_801D4EC8_h5210(u8, u16 *, s32) asm("func_801D4EC8");
extern void func_801D4F1C_h5210(u8, u16 *, u16 *) asm("func_801D4F1C");
extern void LoadImage_h5210(Rc_h5210 *, u16 *) asm("LoadImage");
extern s32 DrawSync_h5210(s32) asm("DrawSync");
s32 func_801D5210(u8 *s, s32 pos) {
    Rc_h5210 r;
    u16 buf[0x200];
    s32 n = 0;
    s32 x, i, g;
    u16 code;
    u16 c;

    x = (pos >> 4) * 32;
    pos &= 0xF;
    for (i = 0x1FF; i >= 0; i--) {
        buf[i] = 0;
    }
    while (*s != 0) {
        if ((s8)*s < 0 || *s == ' ' || (*s >= '0' && *s <= '9')) {
            if (*s == ' ') {
                code = 0x4081;
                s++;
            } else if (*s >= '0' && *s <= '9') {
                code = ((*s++ + 0x1F) << 8) | 0x82;
            } else {
                code = s[0] | (s[1] << 8);
                s += 2;
            }
code = (code >> 8) | ((code & 0xFF) << 8);
switch (code) {
case 0x83BF:
case 0x83C0:
case 0x83C1:
case 0x83C2:
func_801D4EC8_h5210(n & 7, buf, code - 0x83BF);
break;
default:
g = func_800225A4_h5210(code);
func_801D4F1C_h5210(n & 7, buf, g);
break;
}
            n++;
            if (n == 8 || n == 16) {
                r.x = (n - 8) * 4 + (s32)((u32)x + 0x200);
                r.y = pos * 16;
                r.w = 0x20;
                r.h = 0x10;
                LoadImage_h5210(&r, buf);
                DrawSync_h5210(0);
            }
        } else {
            s++;
        }
    }
    if (n & 7) {
        i = 8;
        if (n > 8) {
            i = 0x10;
        }
        r.x = (i - 8) * 4 + (s32)((u32)x + 0x200);
        r.y = pos * 16;
        r.w = 0x20;
        r.h = 0x10;
        LoadImage_h5210(&r, buf);
        DrawSync_h5210(0);
    }
    DrawSync_h5210(0);
    return n;
}

/* near-twin of func_801DC714 (0 immediates changed) */
typedef struct { u16 ofs; u8 pad2[2]; s16 w; u8 pad6[6]; u8 adv; } Glyph_801DC714;
typedef struct { u8 pad0[0xC]; u16 tbl[1]; } Font_801DC714;
extern Font_801DC714 *D_800E6908_801DC714_b736 asm("D_800E6908");
/* Pixel width of a text string: printable characters (0x21..0xBD) and 0xDB use their glyph's
 * widths plus one; anything else (or a glyph with no data) counts 4. */
s32 func_801D5440(u8 *s) {
    s32 w;
    u8 c;
    Glyph_801DC714 *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714_b736->tbl[3] + (s32)D_800E6908_801DC714_b736);
                } else {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714_b736->tbl[*s - 0x21] + (s32)D_800E6908_801DC714_b736);
                }
                if (g->ofs != 0) {
                    w += g->w + g->adv + 1;
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
            c = *s;
        } while (c != 0);
    }
    return w;
}

typedef struct { s16 x, y, w, h; } Rect_i;
extern s32 D_800E6908_i asm("D_800E6908");
u16 *func_8003D8F4_i(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_i(void *) asm("func_8003D504");
s32 StoreImage_i(Rect_i *, u16 *) asm("StoreImage");
s32 LoadImage_i(Rect_i *, u16 *) asm("LoadImage");
s32 DrawSync_i(s32) asm("DrawSync");

/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void func_801D54F8(void) {
    Rect_i rect;
    u16 clut;
    u16 *src;
    u16 *dst;
    u16 *s;
    u16 *d;
    s32 i;
    s32 r;
    s32 g;
    s32 b;

    clut = *(u16 *)(*(u16 *)(D_800E6908_i + 0xC) + D_800E6908_i + 0xA);
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = func_8003D8F4_i(0x20, 1, 6);
    dst = func_8003D8F4_i(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage_i(&rect, src);
    DrawSync_i(0);
    i = 0;
    d = dst;
    s = src;
    for (; i < 16; i++) {
        b = (*s >> 10) & 0x1F;
        g = (*s >> 5) & 0x1F;
        r = *s & 0x1F;
        if (i >= 2) {
            b = 10;
            g = 10;
            r = 10;
        }
        *d = (b << 10) | (g << 5) | r;
        d++;
        s++;
    }
    rect.y++;
    LoadImage_i(&rect, dst);
    DrawSync_i(0);
    func_8003D504_i(src);
    func_8003D504_i(dst);
}

typedef struct { u8 p[3]; u8 len; s32 rgb; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h562C;
typedef struct { u8 p[4]; u16 h4, h6; u8 b8, b9; u16 hA; u8 bC, bD; } Gl_h562C;
typedef struct { u8 p[7]; u8 code; } Pc_h562C;
extern Ft4_h562C *D_1F800014_h562C asm("D_1F800014");
extern s32 D_801F31C4_h562C asm("D_801F31C4");
extern void AddPrim_h562C(s32, void *) asm("AddPrim");
void func_801D562C(s32 x, s32 y, Gl_h562C *g, s32 ot, s32 c, s32 rgb) {
    u32 h = g->hA;
    Ft4_h562C *p = D_1F800014_h562C;
    s32 t, h2;

    D_1F800014_h562C = p + 1;
    p->x0 = g->h4 + x;
    p->y0 = g->h6 + y;
    p->x1 = g->h4 + x + g->bC;
    p->y1 = g->h6 + y;
    p->x2 = g->h4 + x;
    p->y2 = g->h6 + y + g->bD;
    p->x3 = g->h4 + x + g->bC;
    p->y3 = g->h6 + y + g->bD;
    p->u0 = g->b8;
    p->v0 = g->b9;
    p->u1 = g->b8 + g->bC;
    p->v1 = g->b9;
    p->u2 = g->b8;
    p->v2 = g->b9 + g->bD;
    p->u3 = g->b8 + g->bC;
    p->v3 = g->b9 + g->bD;
    p->rgb = rgb;
    t = D_801F31C4_h562C;
    p->len = 9;
    ((Pc_h562C *)p)->code = 0x2C;
    h2 = ((s32)((h & 0x3F) << 4) + t) >> 4 & 0x3F;
    p->clut = (((h >> 6) + c) << 6) | h2;
    p->tpage = ((t + 0x200) & 0x3FF) >> 6;
    AddPrim_h562C(ot, p);
}

typedef struct { u8 pad[0xC]; u16 off[1]; } Font_hCA78_h57C4;
extern Font_hCA78_h57C4 *Fnt_hCA78_h57C4 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_hCA78_h57C4;
extern u8 *D_8007EE0C_h57C4 asm("D_8007EE0C");
extern s32 D_801F40D4_h57C4 asm("D_801F40D4");
void func_801D562C_h57C4(s32, s32, Gl_hCA78_h57C4 *, u8 *, s32, u32) asm("func_801D562C");
/* Draw a string with the variable-width font; returns its width. */
s32 func_801D57C4(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_hCA78_h57C4 *g;
    s32 w = 0;
    s32 flag = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        flag = 1;
    }
    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h57C4 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h57C4 / 128;
    c[2] = c[2] * D_801F40D4_h57C4 / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (Gl_hCA78_h57C4 *)(Fnt_hCA78_h57C4->off[3] + (u32)Fnt_hCA78_h57C4);
            } else {
                g = (Gl_hCA78_h57C4 *)(Fnt_hCA78_h57C4->off[*s - 0x21] + (u32)Fnt_hCA78_h57C4);
            }
            if (g->h0 != 0) {
                func_801D562C_h57C4(x + w, y, g, D_8007EE0C_h57C4 + 0x10, flag, col);
                t = w + 1;
                w = t + (g->h4 + g->bC);
            } else {
                w += 4;
            }
        } else {
            w += 4;
        }
        if (*s >= 0xF1) {
            s++;
        }
        s++;
    }
    return w;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F1B9C);

typedef struct { u16 h0, h2; s16 h4; u8 pad[6]; u8 bC; } Gl_hCC60_h59AC;
typedef struct { u8 pad[0xC]; u16 off[1]; } Fnt_hCC60_h59AC;
extern Fnt_hCC60_h59AC *D_800E6908_h59AC asm("D_800E6908");
/* Pixel width of a string, stepping over the control characters. */
s32 func_801D59AC(u8 *str) {
    u8 *s = str;
    Gl_hCC60_h59AC *p;
    s32 w = 0;
    s32 g, t;

    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else {
            if (*s != 0xD && *s != 0xA) {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0xA0;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }

            }
            if (g >= 0) {
                p = (Gl_hCC60_h59AC *)(D_800E6908_h59AC->off[g - 1] + (u32)D_800E6908_h59AC);
                if (p->h0 != 0) {
                    t = w + 1;
                    w = t + (p->h4 + p->bC);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            }
            s++;
        }
    }
    return w;
}


const s32 D_801F_pad59AC = 0; /* aligns the next jump table */

typedef struct { u8 pad[0xC]; u16 off[1]; } Font_h3F40_h5C04;
extern Font_h3F40_h5C04 *Fnt_h3F40_h5C04 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_h3F40_h5C04;
extern u8 *D_8007EE0C_h5C04 asm("D_8007EE0C");
extern s32 D_801F40D4_h5C04 asm("D_801F40D4");
void func_801D562C_h5C04(s32, s32, Gl_h3F40_h5C04 *, u8 *, s32, u32) asm("func_801D562C");
/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 func_801D5C04(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_h3F40_h5C04 *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h5C04 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h5C04 / 128;
    c[2] = c[2] * D_801F40D4_h5C04 / 128;
    while (*s != 0) {
        if (*s == 9) {
            s++;
            w = 0x80;
        } else if (*s == 0xD || *s == 0xA) {
            s++;
            w = 0;
            h += 0x12;
        } else {
            g = -1;
            if (*s == 0x81 && s[1] == 0x67) {
                g = 0x5E;
                s++;
            } else if (*s == 0x81 && s[1] == 0x68) {
                g = 0x5F;
                s++;
            } else if (*s == 0x81 && s[1] == 0x9B) {
                g = 0x9F;
                s++;
            } else if ((*s == 0x81 && s[1] == 0x7E) || (*s == 0x82 && s[1] == 0x77)) {
                g = 0x96;
                s++;
            } else if ((u8)(*s - 0x30) < 10) {
                g = *s - 0x28;
            } else if ((u8)(*s - 0x41) < 26) {
                g = *s - 0x2F;
            } else if ((u8)(*s - 0x61) < 26) {
                g = *s - 0x35;
            } else {
                switch (*s) {
                case 0x3D:
                    g = 0x46;
                    break;
                case 0x21:
                    g = 0x47;
                    break;
                case 0x22:
                    g = 0x48;
                    break;
                case 0x24:
                    g = 0x49;
                    break;
                case 0x25:
                    g = 0x4A;
                    break;
                case 0x26:
                    g = 0x4B;
                    break;
                case 0x2A:
                    g = 0x4C;
                    break;
                case 0x3A:
                    g = 0x4D;
                    break;
                case 0x3F:
                    g = 0x4E;
                    break;
                case 0x5F:
                    g = 0x4F;
                    break;
                case 0x5B:
                    g = 0x50;
                    break;
                case 0x5D:
                    g = 0x51;
                    break;
                case 0xA1:
                    g = 0x52;
                    break;
                case 0x27:
                    g = 0x53;
                    break;
                case 0x28:
                    g = 1;
                    break;
                case 0x29:
                    g = 2;
                    break;
                case 0x2D:
                    g = 3;
                    break;
                case 0x2C:
                    g = 4;
                    break;
                case 0x2B:
                    g = 5;
                    break;
                case 0x2E:
                    g = 6;
                    break;
                case 0x2F:
                    g = 7;
                    break;
                }
            }
            if (g >= 0) {
                p = (Gl_h3F40_h5C04 *)(Fnt_h3F40_h5C04->off[g - 1] + (u32)Fnt_h3F40_h5C04);
                if (p->h0 != 0) {
                    func_801D562C_h5C04(x + w, y + h, p, D_8007EE0C_h5C04 + 0x10, 0, col);
                    t = w + 1;
                    w = t + (p->h4 + p->bC);
                } else {
                    w += 4;
                }
            } else {
                w += 4;
            }
            s++;
        }
    }
    return w;
}

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp16_h5F58;
typedef struct { u8 tag[3]; u8 len; u32 code; } Mode_h5F58;
extern u8 *D_1F800014_h5F58 asm("D_1F800014");
extern u8 *D_8007EE0C_h5F58 asm("D_8007EE0C");
void AddPrim_h5F58(void *, void *) asm("AddPrim");
extern s32 D_801F40D4_h5F58 asm("D_801F40D4");
/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void func_801D5F58(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    Sp16_h5F58 *p;
    Mode_h5F58 *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h5F58 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h5F58 / 128;
    c[2] = c[2] * D_801F40D4_h5F58 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (Sp16_h5F58 *)D_1F800014_h5F58;
        D_1F800014_h5F58 = (u8 *)(p + 1);
        p->len = 3;
        p->code = 0x7C;
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tile * h;
        p->clut = 0x3231;
        p->r0 = col;
        p->g0 = col >> 8;
        p->b0 = col >> 16;
        AddPrim_h5F58(D_8007EE0C_h5F58 + 0x14, p);
    }
    m = (Mode_h5F58 *)D_1F800014_h5F58;
    D_1F800014_h5F58 = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_h5F58(D_8007EE0C_h5F58 + 0x14, m);
}

extern u8 D_801F3D34_k[] asm("D_801F3D34");

/* Convert a game-encoded string to Shift-JIS: control bytes become a full-width space, bytes
 * from 0xF8 start a two-byte code, and every code is looked up in the 2-byte glyph table. */
void func_801D6130(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = D_801F3D34_k[c * 2];
            *dst = D_801F3D34_k[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

extern s32 D_801F40D4_o3 asm("D_801F40D4");
extern s32 D_801F4000_o3 asm("D_801F4000");
void func_8004257C_o3(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");

/* Draw the digits of `str` 12 pixels apart (other characters leave a gap), in `col` dimmed by
 * the menu fade level. */
void func_801D61CC(s32 x, s32 y, u8 *str, s32 a3, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_o3 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_o3 / 128;
    c[2] = c[2] * D_801F40D4_o3 / 128;
    for (; *str != 0; str++, x += 12) {
        if (*str >= '0' && *str <= '9') {
            d = 0;
            if (*str != '0') {
                d = *str - '0';
            }
            func_8004257C_o3(x, y, D_801F4000_o3, d + 9, a3, 0, col);
        }
    }
}

s32 func_801D61CC_b9(s32, s32, s32, s32, s32) asm("func_801D61CC");
void func_801D6300(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D61CC_b9(arg0, arg1, arg2, arg3, 0x808080);
}

void func_8004257C_h6328(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
extern s32 D_801F40D4_h6328 asm("D_801F40D4");
extern s32 D_801F4000_h6328 asm("D_801F4000");
void func_801D6328(s32 x, s32 y, u8 *s, s32 col, s32 arg4) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h6328 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801F40D4_h6328 / 128;
    p[2] = p[2] * D_801F40D4_h6328 / 128;
    c = *s;
    if (c != 0) {
        do {
            if ((u32)(c - '0') < 11 || c == ',') {
                if ((u8)c == '0') {
                    glyph = 0;
                } else if ((u8)c == ':') {
                    glyph = 14;
                } else if ((u8)c == ',') {
                    glyph = 11;
                } else {
                    glyph = *s - '0';
                }
                func_8004257C_h6328(x, y, D_801F4000_h6328, glyph + 0x15, arg4, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

s32 func_801D6328_b2(s32, s32, s32, s32, s32) asm("func_801D6328");

void func_801D6490(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D6328_b2(arg0, arg1, arg2, 0x808080, arg3);
}

typedef struct { u8 r, g, b, c; } Cl_h64B8;
typedef struct { u8 p[4]; s16 h4; u8 p1[6]; u8 bC; } Gl_h64B8;
typedef struct { u8 p[0xC]; u16 hC[1]; } Fo_h64B8;
extern s32 D_801F40D4_h64B8 asm("D_801F40D4");
extern Fo_h64B8 *D_800E6908_h64B8 asm("D_800E6908");
extern s32 D_8007EE0C_h64B8 asm("D_8007EE0C");
extern void func_8004257C_h64B8(s16, s16, Fo_h64B8 *, s32, s32, s32, s32) asm("func_8004257C");
void func_801D64B8(s32 x, s32 y, u8 *s, s32 w, s32 c) {
    s32 n = 0;
    Gl_h64B8 *g;
    s32 t;

    ((Cl_h64B8 *)&c)->r = ((Cl_h64B8 *)&c)->r * D_801F40D4_h64B8 / 128;
    ((Cl_h64B8 *)&c)->g = ((Cl_h64B8 *)&c)->g * D_801F40D4_h64B8 / 128;
    ((Cl_h64B8 *)&c)->b = ((Cl_h64B8 *)&c)->b * D_801F40D4_h64B8 / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            g = (Gl_h64B8 *)(D_800E6908_h64B8->hC[*s - 0x29] + (s32)D_800E6908_h64B8);
            func_8004257C_h64B8(x + n + 4, y, D_800E6908_h64B8, *s - 0x28, D_8007EE0C_h64B8 + 0x14, 0, c);
            t = n + 2;
            n = t + (g->h4 + g->bC);
        }
        s++;
    }
}

typedef struct { s16 x, y, w, h; } Rc_h6618;
extern s32 D_801F31C8_h6618 asm("D_801F31C8");
extern s32 D_801F40B0_h6618 asm("D_801F40B0");
extern void MoveImage2_h6618(Rc_h6618 *, s32, s32) asm("MoveImage2");
void func_801D6618(s32 a) {
    Rc_h6618 r;
    s32 i;
    s32 k = (a == 0) << 6;

    D_801F31C8_h6618 = 1;
    D_801F40B0_h6618 = a;
    for (i = 0; i < 4; i++) {
        r.x = k + 0x240;
        r.y = i << 5;
        r.w = 0x40;
        r.h = 0x20;
        MoveImage2_h6618(&r, i * 0x40 + 0x100, 0x1C0);
    }
    for (i = 0; i < 4; i++) {
        r.x = k + 0x240;
        r.y = i * 0x18 + 0x80;
        r.w = 0x40;
        r.h = 0x18;
        MoveImage2_h6618(&r, i << 6, 0x1C8);
    }
    if (a == 0) {
        r.x = 0x240;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2_h6618(&r, 0x280, 0);
    }
}

typedef struct { s16 x, y, w, h; } Rc_h6740;
extern s32 D_801F31C8_h6740 asm("D_801F31C8");
extern s32 D_801F40B0_h6740 asm("D_801F40B0");
extern void MoveImage2_h6740(Rc_h6740 *, s32, s32) asm("MoveImage2");
void func_801D6740(void) {
    Rc_h6740 r;
    s32 i, k, n;

    if (D_801F31C8_h6740 != 0) {
        n = D_801F40B0_h6740;
        D_801F31C8_h6740 = 0;
        k = (n == 0) << 6;
        if (n == 0) {
            r.x = 0x280;
            r.y = 0;
            r.w = 0x40;
            r.h = 0xE0;
            MoveImage2_h6740(&r, 0x240, 0);
        }
        for (i = 0; i < 4; i++) {
            r.x = i << 6;
            r.y = 0x1C8;
            r.w = 0x40;
            r.h = 0x18;
            MoveImage2_h6740(&r, k + 0x240, i * 0x18 + 0x80);
        }
        for (i = 0; i < 4; i++) {
            r.x = i * 0x40 + 0x100;
            r.y = 0x1C0;
            r.w = 0x40;
            r.h = 0x20;
            MoveImage2_h6740(&r, k + 0x240, i << 5);
        }
    }
}

/* near-twin of func_801D5208 (0 immediates changed) */
extern u8 D_8005783C_b4_b704[] asm("D_8005783C");
extern u8 D_800719B0_b4_b704[] asm("D_800719B0");
/* Record B of table A: table 1 is 16-byte records at D_800719B0; the others are offset tables in
 * the D_8005783C archive (offset of table A at +4 + A*4, then u16 offsets of its records). */
u8 *func_801D6860(s32 a, s32 b) {
    u8 *base = D_8005783C_b4_b704;
    u8 *t;

    if (a == 1) {
        return D_800719B0_b4_b704 + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

s32 func_801D68A8(s32 arg0, s32 arg1)
{
  unsigned short new_var2;
  s32 *new_var;
  new_var = (s32 *) ((arg1 * 2) + arg0);
  new_var2 = *new_var;
  return arg0 + new_var2;
}

extern s32 D_801F40D4_h asm("D_801F40D4");
void func_8004257C_h(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");

/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (D_801F40D4 / 128). */
void func_801D68BC(s16 x, s16 y, s32 a2, s32 a3, s32 a4, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h / 128;
    c[2] = c[2] * D_801F40D4_h / 128;
    func_8004257C_h(x, y, a2, a3, a4, a5, col);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_6974;
extern PF3_6974 *D_1F800014_hm6974 asm("D_1F800014");
extern s16 D_801F31CC_hm6974 asm("D_801F31CC"); extern s16 D_801F31CE_hm6974 asm("D_801F31CE"); void AddPrim_hm6974(void *, void *) asm("AddPrim");
void func_801D6974(s32 x, s32 y, s32 flag, void *ot) { PF3_6974 *p = D_1F800014_hm6974; D_1F800014_hm6974 = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x; p->y0 = y; p->x1 = x; p->y1 = y + 0xC; p->x2 = x + 0x17; p->y2 = y + 6; if (flag != 0) { p->r0 = D_801F31CC_hm6974; p->g0 = D_801F31CC_hm6974 - 0x80; p->b0 = D_801F31CC_hm6974 - 0x80; if (D_801F31CC_hm6974 > 0xF0) { D_801F31CE_hm6974 = -1; } else if (D_801F31CC_hm6974 < 0x90) { D_801F31CE_hm6974 = 1; } D_801F31CC_hm6974 += D_801F31CE_hm6974 * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hm6974(ot, p); }

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} PolyF3_e;
extern s16 D_801F31D0_e asm("D_801F31D0");
extern s16 D_801F31D2_e asm("D_801F31D2");
extern PolyF3_e *D_1F800014_e asm("D_1F800014");
void AddPrim_e(s32, void *) asm("AddPrim");

/* Queue a small flat triangle (a cursor arrow) at (x, y); when lit, its colour pulses between
 * 0x90 and 0xF0, bouncing the shared pulse value each frame. */
void func_801D6A70(s32 x, s32 y, s32 lit, s32 ot) {
    PolyF3_e *p;

    p = D_1F800014_e;
    D_1F800014_e = p + 1;
    ((u8 *)p)[3] = 4;
    p->code = 0x20;
    p->x0 = x + 0x17;
    p->x1 = x + 0x17;
    p->y0 = y;
    p->y1 = y + 0xC;
    p->x2 = x;
    p->y2 = y + 6;
    if (lit) {
        p->r0 = D_801F31D0_e;
        p->g0 = D_801F31D0_e - 0x80;
        p->b0 = D_801F31D0_e - 0x80;
        if (D_801F31D0_e > 0xF0) {
            D_801F31D2_e = -1;
        } else if (D_801F31D0_e < 0x90) {
            D_801F31D2_e = 1;
        }
        D_801F31D0_e += D_801F31D2_e * 2;
    } else {
        p->r0 = 0x80;
        p->g0 = 0;
        p->b0 = 0;
    }
    AddPrim_e(ot, p);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_6B6C;
extern PF3_6B6C *D_1F800014_hm6B6C asm("D_1F800014");
extern s16 D_801F31D4_hm6B6C asm("D_801F31D4"); extern s16 D_801F31D6_hm6B6C asm("D_801F31D6"); void AddPrim_hm6B6C(void *, void *) asm("AddPrim"); void func_80011474_hm6B6C(void *, s32) asm("func_80011474");
void func_801D6B6C(s32 x, s32 y, s32 flag, void *ot) { PF3_6B6C *p = D_1F800014_hm6B6C; D_1F800014_hm6B6C = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x + 0x17; p->y0 = y; p->x1 = x + 0x17; p->y1 = y + 0xC; p->x2 = x; p->y2 = y + 6; func_80011474_hm6B6C(p, 1); if (flag != 0) { p->r0 = D_801F31D4_hm6B6C; p->g0 = D_801F31D4_hm6B6C - 0x80; p->b0 = D_801F31D4_hm6B6C - 0x80; if (D_801F31D4_hm6B6C > 0xF0) { D_801F31D6_hm6B6C = -1; } else if (D_801F31D4_hm6B6C < 0x90) { D_801F31D6_hm6B6C = 1; } D_801F31D4_hm6B6C += D_801F31D6_hm6B6C * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hm6B6C(ot, p); }

extern s32 D_801F4000_h6C98 asm("D_801F4000");
extern void func_801D68BC_h6C98(s16, s16, s32, s16, s32, s32, s32) asm("func_801D68BC");
void func_801D6C98(u32 *p, s32 a, s32 b, s32 c) {
    u32 n = *p++;
    u32 i, v;

    n &= 0xFFFF;
    for (i = 0; i < n; i++) {
        u32 v = *p++;
        s16 x = v;
        s16 y = v >> 16;

        v = *p++;
        func_801D68BC_h6C98(x, y, D_801F4000_h6C98, v, a, c, b);
    }
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp4_h6D60;
typedef struct { u8 p[3]; u8 len; u32 w4; } Dm_h6D60;
typedef struct { u8 r, g, b, c; } Cl_h6D60;
extern s32 D_801F40D4_h6D60 asm("D_801F40D4");
extern s32 D_801F40D8_h6D60[] asm("D_801F40D8");
extern s32 D_801F40E8_h6D60[] asm("D_801F40E8");
extern u8 *D_1F800014_h6D60 asm("D_1F800014");
extern void AddPrim_h6D60(void *, void *) asm("AddPrim");
static __inline__ u8 gb(u32 c) { return c >> 16; }
static __inline__ u8 gg(u32 c) { return c >> 8; }
void func_801D6D60(s32 i, s32 x, s32 y, void *ot, u32 c) {
    Cl_h6D60 *q;
    Sp4_h6D60 *p, *o;
    Dm_h6D60 *m;
    s32 k = i;
    u8 r, g, b;

    ((Cl_h6D60 *)&c)->r = ((Cl_h6D60 *)&c)->r * D_801F40D4_h6D60 / 128;
    q = (Cl_h6D60 *)&c;
    q->g = q->g * D_801F40D4_h6D60 / 128;
    q->b = q->b * D_801F40D4_h6D60 / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += D_801F40D8_h6D60[i];
    y += D_801F40E8_h6D60[i];
    p = (Sp4_h6D60 *)D_1F800014_h6D60;
    o = p + 1;
    D_1F800014_h6D60 = (u8 *)(p + 2);
    p->len = 4;
    p->code = 0x64;
    o->len = 4;
    o->code = 0x64;
    p->x0 = x;
    p->y0 = y;
    o->x0 = x;
    o->y0 = y + 0xE0;
    p->u0 = 0;
    p->v0 = 0;
    o->u0 = 0x40;
    o->v0 = 0;
    p->w = 0x40;
    r = gb(c);
    g = gg(c);
    b = c;
    p->h = 0xE0;
    o->w = 0x40;
    o->h = 0xE0;
    p->r = r;
    p->g = g;
    p->b = b;
    o->r = r;
    o->g = g;
    o->b = b;
    p->clut = (k + 0x1C0) << 6;
    o->clut = (k + 0x1C0) << 6;
    AddPrim_h6D60(ot, p);
    AddPrim_h6D60(ot, o);
    m = (Dm_h6D60 *)D_1F800014_h6D60;
    D_1F800014_h6D60 = (u8 *)(m + 1);
    m->len = 1;
    m->w4 = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim_h6D60(ot, m);
}

s32 func_801D8B14_b3(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801D8B14");
extern s32 D_801F4084_b3 asm("D_801F4084");

void func_801D6F44(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801D8B14_b3(arg0, arg1, 0x1000, arg2, 0, 0, D_801F4084_b3, arg3, 0x707070);
}

typedef struct { u8 b[16]; } Nm_h6F90;
typedef struct { u8 b0; u8 b1; u8 b2[0x14]; s16 h16; u8 b18, b19, b1A, b1B, b1C, b1D, b1E, b1F; u8 p2[4]; u16 h24[3]; u8 p3[0x86]; s32 wB0, wB4; s16 hB8, hBA; u8 p4[0x10]; } Cc_h6F90;
typedef struct { Cc_h6F90 c[44]; u8 p[0xAD4]; u8 b2DE4[4]; Nm_h6F90 n[44]; } Gg_h6F90;
extern Gg_h6F90 D_8006EBC8_h6F90 asm("D_8006EBC8");
extern void func_801D5C04_h6F90(char *, s32, s32, s32) asm("func_801D5C04");
extern void func_801D57C4_h6F90(Nm_h6F90 *, s32, s32, s32) asm("func_801D57C4");
extern s32 func_80029684_h6F90(u8 *, u8 *, ...) asm("func_80029684");
extern void func_801D61CC_h6F90(s32, s32, u8 *, s32, s32) asm("func_801D61CC");
extern void func_801D6300_h6F90(s32, s32, u8 *, s32) asm("func_801D6300");
extern void func_801D6490_h6F90(s32, s32, u8 *, s32) asm("func_801D6490");
extern void func_801D68BC_h6F90(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D836C_h6F90(s32, s32, s32, s32) asm("func_801D836C");
extern s32 D_801F4000_h6F90 asm("D_801F4000");
void func_801D6F90(s32 x_, s32 y_, s32 n_, s32 type, s32 ot) {
    u8 buf[16];
    s32 n = n_;
    s32 x = x_;
    s32 y = y_;
    s32 sum, i, col, hp, mhp, a, b, d, e, f, g, t;
    Cc_h6F90 *c;

    sum = 0;
    if (type != 0x10) {
        if (D_8006EBC8_h6F90.b2DE4[n] == 0 && (D_8006EBC8_h6F90.c[0].b1 & 0x10)) {
            func_801D5C04_h6F90("Lynx", x + 8, y + 8, 0x808080);
        } else {
            func_801D57C4_h6F90(&D_8006EBC8_h6F90.n[D_8006EBC8_h6F90.b2DE4[n]], x + 8, y + 8, 0x808080);
        }
    }
    c = &D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]];
    if (c->hB8 < c->h16 / 8) {
        col = 0x4E77;
    } else {
        col = 0x808080;
    }
    hp = c->hB8;
    mhp = c->h16;
    a = c->b18;
    b = c->b1A;
    d = c->b1C;
    e = c->b19;
    f = c->b1B;
    g = c->b1D;
    t = 999;
    if (hp < 1000) {
        t = hp;
    }
    hp = t;
    t = 999;
    if (mhp < 1000) {
        t = mhp;
    }
    mhp = t;
    t = 99;
    if (a < 100) {
        t = a;
    }
    a = t;
    t = 99;
    if (b < 100) {
        t = b;
    }
    b = t;
    t = 99;
    if (d < 100) {
        t = d;
    }
    d = t;
    t = 99;
    if (e < 100) {
        t = e;
    }
    e = t;
    t = 99;
    if (f < 100) {
        t = f;
    }
    f = t;
    t = 99;
    if (g < 100) {
        t = g;
    }
    g = t;
    func_80029684_h6F90(buf, "%3d", hp);
    func_801D61CC_h6F90(x + 0x24, y + 0x1D, buf, ot, col);
    func_80029684_h6F90(buf, "%3d", mhp);
    func_801D6300_h6F90(x + 0x54, y + 0x1D, buf, ot);
    col = 0;
    if (type < 3 || type == 0x10) {
        func_80029684_h6F90(buf, "%2d", a);
        func_801D6490_h6F90(x + 0x28, y + 0x2F, buf, ot);
        func_80029684_h6F90(buf, "%2d", b);
        func_801D6490_h6F90(x + 0x60, y + 0x2F, buf, ot);
        func_80029684_h6F90(buf, "%2d", d);
        func_801D6490_h6F90(x + 0x98, y + 0x2F, buf, ot);
        func_80029684_h6F90(buf, "%2d", e);
        func_801D6490_h6F90(x + 0x28, y + 0x3F, buf, ot);
        func_80029684_h6F90(buf, "%2d", f);
        func_801D6490_h6F90(x + 0x60, y + 0x3F, buf, ot);
        func_80029684_h6F90(buf, "%2d", g);
        func_801D6490_h6F90(x + 0x98, y + 0x3F, buf, ot);
    }
    switch (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].b1 >> 1) {
    case 2:
        col = 0xFF00;
        break;
    case 4:
        col = 0xFFFFFF;
        break;
    case 1:
    case 8:
        col = 0;
        break;
    case 16:
        col = 0xFF;
        break;
    case 32:
        col = 0xFFFF;
        break;
    case 64:
        col = 0xFF0000;
        break;
    }
    func_801D68BC_h6F90(x + 0xA2, y + 0x1F, D_801F4000_h6F90, 0x59, ot, 0, col);
    func_801D836C_h6F90(x + 0x83, y + 6, n, ot);
    for (i = 0; i < 3; i++) {
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].h24[i] == 0xE2) {
            sum += 1;
        } else if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].h24[i] == 0xE3) {
            sum += 2;
        }
    }
    switch (type) {
    case 0:
        func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 7, ot, 0, 0x808080);
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 1) {
            func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0xAF, ot, 0, 0x808080);
        }
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 0x10) {
            func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0xB1, ot, 0, 0x808080);
        }
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 0x20) {
            func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0xB0, ot, 0, 0x808080);
        }
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 8) {
            func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0xAE, ot, 0, 0x808080);
        }
        break;
    case 1:
    case 0x10:
        func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0x34, ot, 0, 0x808080);
        func_80029684_h6F90(buf, "%2d", D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].b1F + sum);
        func_801D6490_h6F90(x + 0x96, y + 0x4F, buf, ot);
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 1) {
            func_801D68BC_h6F90(x + 0x10, y + 0x66, D_801F4000_h6F90, 0x5B, ot, 0, 0x808080);
            func_801D68BC_h6F90(x + 0x10, y + 0x66, D_801F4000_h6F90, 0x5A, ot, 0, 0x3F1A);
        }
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 0x10) {
            func_801D68BC_h6F90(x + 0x38, y + 0x66, D_801F4000_h6F90, 0x5C, ot, 0, 0x808080);
            func_801D68BC_h6F90(x + 0x38, y + 0x66, D_801F4000_h6F90, 0x5A, ot, 0, 0x4880);
        }
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 0x20) {
            func_801D68BC_h6F90(x + 0x60, y + 0x66, D_801F4000_h6F90, 0x5D, ot, 0, 0x808080);
            func_801D68BC_h6F90(x + 0x60, y + 0x66, D_801F4000_h6F90, 0x5A, ot, 0, 0x905800);
        }
        if (D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].wB0 & 8) {
            func_801D68BC_h6F90(x + 0x88, y + 0x66, D_801F4000_h6F90, 0x5E, ot, 0, 0x808080);
            func_801D68BC_h6F90(x + 0x88, y + 0x66, D_801F4000_h6F90, 0x5A, ot, 0, 0x76);
        }
        break;
    case 2:
        func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0x2F, ot, 0, 0x808080);
        func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0x30, ot, 0, 0x808080);
        func_80029684_h6F90(buf, "%2d", D_8006EBC8_h6F90.c[D_8006EBC8_h6F90.b2DE4[n]].b1F + sum);
        func_801D6490_h6F90(x + 0x96, y + 0x4F, buf, ot);
        break;
    case 3:
        func_801D68BC_h6F90(x, y, D_801F4000_h6F90, 0x6E, ot, 0, 0x808080);
        break;
    }
}

extern s32 D_801F31DC_b18 asm("D_801F31DC");

void func_801D79C4(s32 arg0) {
    D_801F31DC_b18 = arg0;
}

typedef struct { u8 p[0x2DE0]; s32 w2DE0; u8 p1[0x2C8]; s16 h30AC, h30AE; } Sv_h79D0;
typedef struct { u8 b[12]; } T12_h79D0;
extern s32 func_80029684_h79D0(u8 *, u8 *, ...) asm("func_80029684");
extern void func_801D6F44_h79D0(s32, s32, s16, s32) asm("func_801D6F44");
extern void func_801D68BC_h79D0(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D8930_h79D0(s32, s32, s32, s32, s32) asm("func_801D8930");
extern void func_801D6300_h79D0(s32, s32, u8 *, s32) asm("func_801D6300");
extern void func_801D6490_h79D0(s32, s32, u8 *, s32) asm("func_801D6490");
extern s32 D_801F31E4_h79D0 asm("D_801F31E4");
extern s32 D_801F31D8_h79D0 asm("D_801F31D8");
extern s32 D_801F31DC_h79D0 asm("D_801F31DC");
extern s32 D_801F31E0_h79D0 asm("D_801F31E0");
extern s32 D_8007EE0C_h79D0 asm("D_8007EE0C");
extern s32 D_801F4000_h79D0 asm("D_801F4000");
extern s32 D_801F4080_h79D0 asm("D_801F4080");
extern Sv_h79D0 D_8006EBC8_h79D0 asm("D_8006EBC8");
extern u32 D_8006B488_h79D0 asm("D_8006B488");
/* Draw the menu's side column (page `page`, line `n`), its title and the status box, as selected by `fl`. */
void func_801D79D0(s32 n, s32 ot, s32 fl, s32 page) {
    s32 tbl[4][6] = {
        {-0x240, -0x300, -0x3C0, -0x450, -0x4E0, -0x59A},
        {-0x240, -0x3C0, 0, 0, 0, 0},
        {-0x450, -0x4E0, -0x59A, 0, 0, 0},
        {-0x300, -0x450, 0, 0, 0, 0},
    };
    u8 buf[16], b1[8], b2[8], b3[8];
    s32 i, v, c, a, base, cnt, h, m, s, lo, mid, hi;

    if (fl & 1) {
        if (page != D_801F31E4_h79D0) {
            D_801F31D8_h79D0 = tbl[page][0];
        }
        if (n != D_801F31DC_h79D0) {
            v = (tbl[page][n] - D_801F31D8_h79D0) / 10 * D_801F31E0_h79D0 + D_801F31D8_h79D0;
            D_801F31D8_h79D0 = v;
            if (D_801F31E0_h79D0 < 10) {
                D_801F31E0_h79D0++;
            } else {
                D_801F31E0_h79D0 = 0;
                D_801F31DC_h79D0 = n;
            }
        } else {
            D_801F31D8_h79D0 = v = tbl[page][n];
        }
        func_801D6F44_h79D0(0x1BE, 0x16F, v, D_8007EE0C_h79D0 + 0x10);
        switch (page) {
        case 0:
            a = 4;
            base = 0x5F;
            cnt = 6;
            break;
        case 1:
            a = 0x25;
            base = 0x65;
            cnt = 2;
            break;
        case 2:
            a = 0x26;
            base = 0x67;
            cnt = 3;
            break;
        case 3:
            a = 0x27;
            base = 0x7A;
            cnt = 2;
            break;
        }
        func_801D68BC_h79D0(0x1BE, 0x16F, D_801F4000_h79D0, a, ot, 0, 0x808080);
        func_801D8930_h79D0(0x1BE, 0x16F, 0x800, D_801F4080_h79D0, ot);
        for (i = 0; i < cnt; i++) {
            c = 0x808080;
            if (i == n) {
                c = 0x4E77;
            }
            func_801D68BC_h79D0(0x1BE, 0x16F, D_801F4000_h79D0, base + i, ot, 0, c);
        }
        D_801F31E4_h79D0 = page;
    }
    if (fl & 2) {
        if (page == 0) {
            func_801D68BC_h79D0(0x1EA, 0x23, D_801F4000_h79D0, n + 0x29, ot, 0, 0x808080);
        } else {
            func_801D68BC_h79D0(0x1EA, 0x23, D_801F4000_h79D0, 0x2A, ot, 0, 0x808080);
        }
    }
    if (fl & 4) {
        func_801D68BC_h79D0(0x1E, 0x186, D_801F4000_h79D0, 6, ot, 0, 0x808080);
        func_80029684_h79D0(buf, "%2d", D_8006EBC8_h79D0.h30AE < 100 ? D_8006EBC8_h79D0.h30AE : 99);
        func_801D6300_h79D0(0x2C, 0x188, buf, ot);
        func_801D68BC_h79D0(0x42, 0x188, D_801F4000_h79D0, 0x13, ot, 0, 0x808080);
        func_80029684_h79D0(buf, "%2d", D_8006EBC8_h79D0.h30AC < 100 ? D_8006EBC8_h79D0.h30AC : 99);
        func_801D6300_h79D0(0x4E, 0x188, buf, ot);
        s = D_8006B488_h79D0 / 60;
        m = s / 60;
        s = s % 60;
        h = m / 60;
        m = m % 60;
        func_801D68BC_h79D0(0x74, 0x17E, D_801F4000_h79D0, 0x24, ot, 0, 0x808080);
        func_80029684_h79D0(buf, "%03d:%02d:%02d", h, m, s);
        func_801D6490_h79D0(0x94, 0x17E, buf, ot);
        func_80029684_h79D0(buf, "%9d", D_8006EBC8_h79D0.w2DE0);
        lo = D_8006EBC8_h79D0.w2DE0 % 1000;
        mid = D_8006EBC8_h79D0.w2DE0 / 1000 % 1000;
        hi = D_8006EBC8_h79D0.w2DE0 / 1000 / 1000 % 1000;
        __builtin_strcpy(buf, "           ");
        if (mid == 0 && hi == 0) {
            func_80029684_h79D0(b1, "%3d", lo);
        } else {
            func_80029684_h79D0(b1, "%03d", lo);
        }
        if (hi == 0) {
            func_80029684_h79D0(b2, "%3d", mid);
        } else {
            func_80029684_h79D0(b2, "%03d", mid);
        }
        func_80029684_h79D0(b3, "%3d", hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[10] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
        }
        if (hi > 0) {
            buf[0] = b3[0];
            buf[1] = b3[1];
            buf[2] = b3[2];
            buf[3] = ',';
        }
        func_801D6490_h79D0(0x7C, 0x190, buf, ot);
        func_801D68BC_h79D0(0xD4, 0x190, D_801F4000_h79D0, 0x21, ot, 0, 0x808080);
    }
}

extern void func_801D8044_h8044(s32, s32, s32, s32) asm("func_801D8044");
extern s32 D_801F31F4_h8044 asm("D_801F31F4");
extern s32 D_801F31EC_h8044 asm("D_801F31EC");
extern s32 D_801F31E8_h8044 asm("D_801F31E8");
extern s32 D_801F31F0_h8044 asm("D_801F31F0");
extern s32 D_801F40D4_h8044 asm("D_801F40D4");
extern void func_801D8B14_h8044(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_801D8B14");
extern s32 D_801F4080_h8044 asm("D_801F4080");
extern s32 D_800E21F4_h8044 asm("D_800E21F4");
extern s32 D_800E21F8_h8044 asm("D_800E21F8");
extern void func_801D68BC_h8044(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 D_801F4000_h8044 asm("D_801F4000");
extern void func_801D6F44_h8044(s32, s32, s32, s32) asm("func_801D6F44");
extern s32 D_8007EE0C_h8044 asm("D_8007EE0C");
void func_801D8044_h8044(s32 sel, s32 c, s32 fl, s32 kind) {
    s32 a[][6] = {{-640, -930, -1104, 0, 0, 0}};
    s32 sv = D_801F40D4_h8044;
    s32 bx = 0x40;
    s32 x, t, m, n, i;
    u32 col;

    if (kind != D_801F31F4_h8044) {
        D_801F31EC_h8044 = a[kind][0];
    }
    if (fl & 1) {
        if (sel != D_801F31E8_h8044) {
            x = (a[kind][sel] - D_801F31EC_h8044) / 10 * D_801F31F0_h8044 + D_801F31EC_h8044;
            D_801F31EC_h8044 = x;
            if (D_801F31F0_h8044 < 10) {
                D_801F31F0_h8044++;
            } else {
                D_801F31F0_h8044 = 0;
                D_801F31E8_h8044 = sel;
            }
        } else {
            x = a[kind][sel];
        }
        func_801D8B14_h8044(bx + 0x1B4, 0x89, 0x800, 0, 0, 4, D_801F4080_h8044, c, 0x808080);
        switch (kind) {
        case 0:
            t = 3;
            m = 0x6A;
            n = 2;
            break;
        case 1:
            t = 0x29;
            m = 0x6B;
            n = 2;
            break;
        case 2:
            t = 0x2A;
            m = 0x6D;
            n = 3;
            break;
        }
        if (D_800E21F4_h8044 == 0) {
            D_801F40D4_h8044 = 0x40;
        }
        func_801D68BC_h8044(bx + 0x1B4, 0x89, D_801F4000_h8044, t, c, 0, 0x808080);
        func_801D6F44_h8044(bx + 0x1B4, 0x89, (s16)x, D_8007EE0C_h8044 + 0x10);
        for (i = 0; i < n; i++) {
            col = 0x808080;
            if (i == sel) {
                col = 0x4E77;
            }
            if (i == 0 && D_800E21F8_h8044 != 0) {
                col = 0x404040;
            }
            func_801D68BC_h8044(bx + 0x1B4, 0x86, D_801F4000_h8044, m + i, c, 0, col);
        }
        D_801F40D4_h8044 = sv;
    }
    D_801F31F4_h8044 = kind;
}

typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp_h836C;
typedef struct { u8 t0, t1, t2, len; u32 c; } Dr_h836C;
typedef struct { u8 p[0x30]; u16 h30[8]; u16 h40[0x46]; } Eq_h836C;
typedef struct { Eq_h836C e[1]; } Gs_h836C;
typedef struct { u8 p[0x14]; u8 *w14; } Sc_h836C;
extern s32 D_801F40D4_h836C asm("D_801F40D4");
extern u8 D_8006EBC8_h836C[] asm("D_8006EBC8");
extern u16 GetClut_h836C(s32, s32) asm("GetClut");
extern void AddPrim_h836C(void *, void *) asm("AddPrim");
void func_801D836C(s32 x, s32 y, s32 n, void *ot) {
    u32 c = 0x808080;
    s32 k = 0;
    s32 i, j;
    u16 *a, *b;

    ((u8 *)&c)[0] = ((u8 *)&c)[0] * D_801F40D4_h836C / 128;
    ((u8 *)&c)[1] = ((u8 *)&c)[1] * D_801F40D4_h836C / 128;
    ((u8 *)&c)[2] = ((u8 *)&c)[2] * D_801F40D4_h836C / 128;
    b = ((Eq_h836C *)D_8006EBC8_h836C)[D_8006EBC8_h836C[n + 0x2DE4]].h40;
    a = ((Eq_h836C *)D_8006EBC8_h836C)[D_8006EBC8_h836C[n + 0x2DE4]].h30;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((a[i] >> j) & 1) {
                if (!(b[k] & 0x4000)) {
                    Sp_h836C *p = (Sp_h836C *)((Sc_h836C *)0x1F800000)->w14;
                    ((Sc_h836C *)0x1F800000)->w14 = (u8 *)(p + 1);
                    p->len = 4;
                    p->code = 0x64;
                    p->u0 = 0xF0;
                    p->v0 = 0xB0;
                    p->x0 = x + i * 4;
                    p->y0 = y + j * 2;
                    p->w = 5;
                    p->h = 3;
                    p->clut = GetClut_h836C(0x360, 0xDB);
                    p->r0 = c;
                    p->g0 = c >> 8;
                    p->b0 = c >> 16;
                    AddPrim_h836C(ot, p);
                }
                k++;
            }
        }
    }
    {
        Dr_h836C *d = (Dr_h836C *)((Sc_h836C *)0x1F800000)->w14;
        ((Sc_h836C *)0x1F800000)->w14 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE100020D;
        AddPrim_h836C(ot, d);
    }
}

extern s32 D_801F40B8_hm85A8[] asm("D_801F40B8"); extern s32 D_801F40C8_hm85A8[] asm("D_801F40C8"); extern s32 D_801F40D8_hm85A8[] asm("D_801F40D8"); extern s32 D_801F40E8_hm85A8[] asm("D_801F40E8");
void func_801D85A8(void) { s32 i; for (i = 0; i < 3; i++) { D_801F40B8_hm85A8[i] = 0; D_801F40C8_hm85A8[i] = 0; D_801F40D8_hm85A8[i] = 0; D_801F40E8_hm85A8[i] = 0; } }

typedef struct {
    u32 tag;
    s32 rgbc;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt_j;
typedef struct { u32 tag; u32 code; } Mode_j;
extern s32 D_801F40D4_j asm("D_801F40D4");
extern void *D_1F800014_j asm("D_1F800014");
s32 GetClut_j(s32, s32) asm("GetClut");
void AddPrim_j(s32, void *) asm("AddPrim");

/* Tile the screen with an 8 x 7 grid of 64 x 64 sprites (the menu backdrop), tinted grey by the
 * menu fade level, then queue the texture-page setting they use. */
void func_801D8600(s32 ot) {
    s32 col;
    u8 *c;
    s32 x;
    s32 y;
    Sprt_j *p;
    Mode_j *m;

    col = 0x808080;
    *(u8 *)&col = *(u8 *)&col * D_801F40D4_j / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_j / 128;
    c[2] = c[2] * D_801F40D4_j / 128;
    for (y = 0; y < 7; y++) {
        for (x = 0; x < 8; x++) {
            p = D_1F800014_j;
            D_1F800014_j = p + 1;
            p->y0 = y << 6;
            p->x0 = x << 6;
            p->u0 = 0;
            p->v0 = 0x80;
            p->w = 0x40;
            p->h = 0x40;
            p->clut = GetClut_j(0x380, 0xC0);
            p->rgbc = col;
            ((u8 *)p)[3] = 4;
            ((u8 *)p)[7] = 0x64;
            AddPrim_j(ot, p);
        }
    }
    m = D_1F800014_j;
    D_1F800014_j = m + 1;
    ((u8 *)m)[3] = 1;
    m->code = 0xE100020E;
    AddPrim_j(ot, m);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_8784;
extern PFT4_8784 *D_1F800014_hm8784 asm("D_1F800014"); extern s32 D_801F40D4_hm8784 asm("D_801F40D4"); void AddPrim_hm8784(void *, void *) asm("AddPrim"); u16 GetClut_hm8784(s32, s32) asm("GetClut"); void SetPolyFT4_hm8784(void *) asm("func_80011574");
void func_801D8784(void *ot) { u32 col; s32 i, j; PFT4_8784 *p; col = 0x808080; ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801F40D4_hm8784 / 128; ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801F40D4_hm8784 / 128; ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801F40D4_hm8784 / 128; for (j = 0; j < 7; j++) { for (i = 0; i < 8; i++) { p = D_1F800014_hm8784; D_1F800014_hm8784 = p + 1; p->x0 = i * 0x50; p->y0 = j << 6; p->x1 = i * 0x50 + 0x50; p->y1 = j << 6; p->x2 = i * 0x50; p->y2 = (j + 1) << 6; p->x3 = i * 0x50 + 0x50; p->y3 = (j + 1) << 6; p->u0 = 0; p->v0 = 0x80; p->u1 = 0x40; p->v1 = 0x80; p->u2 = 0; p->u3 = 0x40; p->v2 = 0xC0; p->v3 = 0xC0; p->tpage = 0xE; p->clut = GetClut_hm8784(0x380, 0xC0); *(u32 *)&p->r0 = col; SetPolyFT4_hm8784(p); AddPrim_hm8784(ot, p); } } }

typedef struct { s16 vx, vy, vz, pad; } SV_h597C_h8930;
typedef struct { s32 vx, vy, vz, pad; } VV_h597C_h8930;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h597C_h8930;
typedef struct { u8 r, g, b, cd; } Co_h597C_h8930;
extern s32 D_801F40D4_h8930 asm("D_801F40D4");
extern s32 D_801D6410_h8930 asm("D_801D6410");
void RotMatrix_h597C_h8930() asm("RotMatrix");
void ScaleMatrix_h597C_h8930() asm("ScaleMatrix");
void func_80026404_h8930() asm("func_80026404");
void SetRotMatrix_h597C_h8930() asm("SetRotMatrix");
void SetTransMatrix_h597C_h8930() asm("SetTransMatrix");
void func_8008EF24_h8930() asm("func_8008EF24");
void func_8008EF68_h8930() asm("func_8008EF68");
void func_8008EF78_h8930() asm("func_8008EF78");
void func_8008EF4C_h8930() asm("func_8008EF4C");
void func_80090E44_h8930() asm("func_80090E44");
void func_801D8930(s32 x, s32 y, s32 size, s32 model, void *ot) {
    VV_h597C_h8930 t;
    SV_h597C_h8930 rot = {0};
    VV_h597C_h8930 sc = {0xD99, 0x1000, 0x1000};
    Co_h597C_h8930 col = {0x80, 0x80, 0x80};
    Mx_h597C_h8930 m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix_h597C_h8930(&rot, &m);
    ScaleMatrix_h597C_h8930(&m, &sc);
    func_80026404_h8930(&m, &t);
    SetRotMatrix_h597C_h8930(&m);
    SetTransMatrix_h597C_h8930(&m);
    func_8008EF24_h8930(model, 2);
    func_8008EF68_h8930(model, 3);
    func_8008EF78_h8930(model, 0xFE00);
    col.r = col.r * D_801F40D4_h8930 / 128;
    col.g = col.g * D_801F40D4_h8930 / 128;
    col.b = col.b * D_801F40D4_h8930 / 128;
    func_8008EF4C_h8930(model, &col);
    func_80090E44_h8930(model, ot);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5B64_h8B14;
typedef struct { s32 vx, vy, vz, pad; } VV_h5B64_h8B14;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h5B64_h8B14;
typedef struct { u8 r, g, b, cd; } Co_h5B64_h8B14;
extern u8 *D_8007EE0C_h8B14 asm("D_8007EE0C");
extern s32 D_801F40D4_h8B14 asm("D_801F40D4");
void RotMatrix_h5B64_h8B14() asm("RotMatrix");
void ScaleMatrix_h5B64_h8B14() asm("ScaleMatrix");
void func_80026404_h8B14() asm("func_80026404");
void SetRotMatrix_h5B64_h8B14() asm("SetRotMatrix");
void SetTransMatrix_h5B64_h8B14() asm("SetTransMatrix");
void func_8008EF24_h8B14() asm("func_8008EF24");
void func_8008EF68_h8B14() asm("func_8008EF68");
void func_8008EF78_h8B14() asm("func_8008EF78");
void func_8008EF4C_h8B14() asm("func_8008EF4C");
void func_80090E44_h8B14() asm("func_80090E44");
void func_801D8B14(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, s32 model, s32 unused, u32 rgb) {
    VV_h5B64_h8B14 t;
    SV_h5B64_h8B14 rot = {0};
    VV_h5B64_h8B14 sc = {0x1000, 0x1000, 0x1000};
    Co_h5B64_h8B14 col = *(Co_h5B64_h8B14 *)&rgb;
    Mx_h5B64_h8B14 m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    if (narrow) {
        sc.vx = 0xCCC;
    }
    rot.vz = rz;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix_h5B64_h8B14(&rot, &m);
    ScaleMatrix_h5B64_h8B14(&m, &sc);
    func_80026404_h8B14(&m, &t);
    SetRotMatrix_h5B64_h8B14(&m);
    SetTransMatrix_h5B64_h8B14(&m);
    if (anim) {
        func_8008EF24_h8B14(model, 2);
    }
    func_8008EF68_h8B14(model, anim - 1);
    func_8008EF78_h8B14(model, 0xFE00);
    col.r = col.r * D_801F40D4_h8B14 / 128;
    col.g = col.g * D_801F40D4_h8B14 / 128;
    col.b = col.b * D_801F40D4_h8B14 / 128;
    func_8008EF4C_h8B14(model, &col);
    func_80090E44_h8B14(model, D_8007EE0C_h8B14 + 0x14);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4_8D48;
typedef struct { u32 tag; u32 code; } DM_8D48;
extern u8 *D_1F800014_hm8D48 asm("D_1F800014");
void AddPrim_hm8D48(void *, void *) asm("AddPrim"); void func_80011474_hm8D48(void *, s32) asm("func_80011474");
void func_801D8D48(s32 c, void *ot) { PF4_8D48 *p = (PF4_8D48 *)D_1F800014_hm8D48; DM_8D48 *d; D_1F800014_hm8D48 = (u8 *)(p + 1); ((u8 *)p)[3] = 5; p->code = 0x28; p->x0 = 0; p->y0 = 0; p->x1 = 0x280; p->y1 = 0; p->x2 = 0; p->y2 = 0x1C0; p->x3 = 0x280; p->y3 = 0x1C0; p->r0 = c; p->g0 = c; p->b0 = c; func_80011474_hm8D48(p, 1); AddPrim_hm8D48(ot, p); d = (DM_8D48 *)D_1F800014_hm8D48; D_1F800014_hm8D48 = (u8 *)(d + 1); ((u8 *)d)[3] = 1; d->code = 0xE1000240; AddPrim_hm8D48(ot, d); }

typedef struct { u8 pad[0x2D]; u8 link; u8 pad2[0x9E]; } Char_h;
extern Char_h D_8006EBC8_h[] asm("D_8006EBC8");

/* The character slot `i` stands for: its link field when that names a real slot (< 50),
 * otherwise `i` itself. */
s32 func_801D8E10(s32 i) {
    s32 link;

    link = D_8006EBC8_h[i].link;
    if (link >= 0x32) {
        link = i;
    }
    return link;
}

extern u8 D_8006EBC8_hm8E54[] asm("D_8006EBC8");
s32 func_801D8E54(s32 a0) { s32 v = D_8006EBC8_hm8E54[a0 * 0xCC + 0x2D]; if (v >= 0x33) v = a0; return v; }

typedef struct { u8 pad[0x2DE4]; u8 v; } S8E98;
extern S8E98 D_8006EBC8_hm8E98 asm("D_8006EBC8"); extern s32 D_801F4090_hm8E98 asm("D_801F4090"); extern s32 D_801F3180_hm8E98 asm("D_801F3180"); extern s32 D_801F31A0_hm8E98 asm("D_801F31A0");
void func_8004582C_hm8E98(s32) asm("func_8004582C"); s32 func_8003D8F4_hm8E98(s32, s32, s32) asm("func_8003D8F4"); s32 func_801D8E10_hm8E98(s32) asm("func_801D8E10"); void func_80045F14_hm8E98(s32, s32, s32) asm("func_80045F14");
void func_801D8E98(void) { func_8004582C_hm8E98(9); D_801F4090_hm8E98 = func_8003D8F4_hm8E98(0x7220, 0, 6); if (func_801D8E10_hm8E98(D_8006EBC8_hm8E98.v) != 0 || D_801F3180_hm8E98 != 0) { func_80045F14_hm8E98(func_801D8E10_hm8E98(D_8006EBC8_hm8E98.v) + 0xD, D_801F4090_hm8E98, 0); } D_801F31A0_hm8E98 = 0; }

typedef struct { u8 p[0x2DE4]; u8 b2DE4[4]; u8 n[8][16]; } Sg_h8F28;
extern s32 D_801F31A0_h8F28 asm("D_801F31A0");
extern s32 D_801F3188_h8F28 asm("D_801F3188");
extern s32 func_80044DD4_h8F28() asm("func_80044DD4");
extern Sg_h8F28 D_8006EBC8_h8F28 asm("D_8006EBC8");
extern s32 func_801D8E10_h8F28(u8) asm("func_801D8E10");
extern s32 D_801F4090_h8F28 asm("D_801F4090");
extern s32 D_801F3180_h8F28 asm("D_801F3180");
extern void func_800DC7EC_h8F28(s32, s32, s32, s32, s32) asm("func_800DC7EC");
extern void func_80045F14_h8F28(s32, s32, s32) asm("func_80045F14");
extern void func_8003D504_h8F28(s32) asm("func_8003D504");
s32 func_801D8F28(void) {
    if (D_801F31A0_h8F28 < D_801F3188_h8F28) {
        if (func_80044DD4_h8F28() == 0) {
            if (func_801D8E10_h8F28(D_8006EBC8_h8F28.b2DE4[D_801F31A0_h8F28]) != 0 || D_801F3180_h8F28 != 0) {
                func_800DC7EC_h8F28(D_801F4090_h8F28, 0, D_801F31A0_h8F28 + 0x1C0, D_801F31A0_h8F28 * 64 + 0x240, 0);
            }
            D_801F31A0_h8F28++;
            if (D_801F31A0_h8F28 < D_801F3188_h8F28) {
                if (func_801D8E10_h8F28(D_8006EBC8_h8F28.b2DE4[D_801F31A0_h8F28]) != 0 || D_801F3180_h8F28 != 0) {
                    func_80045F14_h8F28(func_801D8E10_h8F28(D_8006EBC8_h8F28.b2DE4[D_801F31A0_h8F28]) + 0xD, D_801F4090_h8F28, 0);
                }
            } else {
                func_8003D504_h8F28(D_801F4090_h8F28);
                D_801F4090_h8F28 = 0;
                D_801F3180_h8F28 = 1;
            }
        }
    } else {
        return 1;
    }
    return 0;
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; u32 term; } LF4_9080;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1; } LF2_9080;
extern u8 *D_1F800014_hm9080 asm("D_1F800014"); void AddPrim_hm9080(void *, void *) asm("AddPrim"); void SetLineF4_hm9080(void *) asm("SetLineF4"); void SetLineF2_hm9080(void *) asm("func_800116B4");
void func_801D9080(s32 x, s32 y, void *ot) { LF4_9080 *p; LF2_9080 *q; p = (LF4_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(p + 1); SetLineF4_hm9080(p); p->x0 = x + 4; p->y0 = y; p->x1 = x + 0xB1; p->y1 = y; p->x2 = x + 0xB1; p->y2 = y + 0x18; p->x3 = x + 4; p->y3 = y + 0x18; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; AddPrim_hm9080(ot, p); q = (LF2_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(q + 1); SetLineF2_hm9080(q); q->x0 = x + 4; q->y0 = y; q->x1 = x + 4; q->y1 = y + 0x18; q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80; AddPrim_hm9080(ot, q); p = (LF4_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(p + 1); SetLineF4_hm9080(p); p->x0 = x + 5; p->y0 = y + 1; p->x1 = x + 0xB0; p->y1 = y + 1; p->x2 = x + 0xB0; p->y2 = y + 0x17; p->x3 = x + 5; p->y3 = y + 0x17; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; AddPrim_hm9080(ot, p); q = (LF2_9080 *)D_1F800014_hm9080; D_1F800014_hm9080 = (u8 *)(q + 1); SetLineF2_hm9080(q); q->x0 = x + 5; q->y0 = y + 1; q->x1 = x + 5; q->y1 = y + 0x17; q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80; AddPrim_hm9080(ot, q); }

s32 func_8004A18C_b10(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D9220(s32 arg0) {
    func_8004A18C_b10(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b11(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D9248(s32 arg0, s32 arg1) {
    func_8004A18C_b11(arg0, arg1, 0x80, 0x7F);
}

typedef struct { u8 p[3]; u8 len; s32 rgb; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h926C;
typedef struct { u8 p[7]; u8 code; } Pc_h926C;
extern u8 *D_1F800014_h926C asm("D_1F800014");
extern u16 GetTPage_h926C(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h926C(s32, s32) asm("GetClut");
extern void AddPrim_h926C(s32, void *) asm("AddPrim");
/* Queue 32x32 icon n at x,y. */
void func_801D926C(s32 x, s32 y, s32 n, s32 ot, s32 rgb) {
    s32 u;
    s32 v = 0;
    Ft4_h926C *p;

    if (n >= 8) {
        v = 0x10;
        u = (n - 8) * 16;
    } else {
        u = n * 16;
    }
    p = (Ft4_h926C *)D_1F800014_h926C;
    D_1F800014_h926C += 0x28;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 0x20;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 0x20;
    p->x3 = x + 0x20;
    p->y3 = y + 0x20;
    p->u0 = u + 0x7C;
    p->v0 = v + 0xDF;
    p->u1 = u + 0x8B;
    p->v1 = v + 0xDF;
    p->u2 = u + 0x7C;
    p->v2 = v + 0xEE;
    p->u3 = u + 0x8B;
    p->v3 = v + 0xEE;
    p->tpage = GetTPage_h926C(0, 0, 0x340, 0);
    p->clut = GetClut_h926C(0x370, n + 0xCF);
    p->rgb = rgb;
    p->len = 9;
    ((Pc_h926C *)p)->code = 0x2C;
    AddPrim_h926C(ot, p);
}

typedef struct { s16 x, y, w, h; } R937C;
void StoreImage2_hm937C(R937C *, s32) asm("StoreImage2");
void func_801D937C(s32 a0, s32 a1, s32 a2) { R937C r; s32 y = 0; s32 x; a0++; if (a0 >= 8) { y = 0x10; x = (a0 - 8) * 16; } else { x = a0 * 16; } r.x = (x + 0x7C) / 4 + 0x340; r.y = y + 0xDF; r.w = 4; r.h = 16; StoreImage2_hm937C(&r, a1); r.x = 0x370; r.y = a0 + 0xCF; r.w = 16; r.h = 1; StoreImage2_hm937C(&r, a2); }

typedef struct { u8 p[0x16]; u8 dtd, dfe, isbg, r, g, b; u8 p1[0x40]; } De_h9430;
typedef struct { s16 dx, dy, dw, dh, sx, sy, sw, sh; u8 p[4]; } Di_h9430;
typedef struct { De_h9430 draw; Di_h9430 disp; u32 ot[0x1008]; } Db_h9430;
typedef struct { s32 p30[12]; s32 a30[3]; s32 p3C[13]; s32 a70[3]; } M7_h9430;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64; u8 p[0x14]; M7_h9430 s7C; u8 p1[0x88]; s32 w180; } Me_h9430;
extern Db_h9430 D_8007EE88_h9430[] asm("D_8007EE88");
extern Me_h9430 D_801F4100_h9430 asm("D_801F4100");
extern s32 D_801F40D4_h9430 asm("D_801F40D4");
extern s16 D_801F40FC_h9430 asm("D_801F40FC");
extern s16 D_801F40FE_h9430 asm("D_801F40FE");
extern void func_801D9630_h9430(s32) asm("func_801D9630");
extern void func_801D85A8_h9430() asm("func_801D85A8");
extern void SetDefDispEnv_h9430(Di_h9430 *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void SetDefDrawEnv_h9430(De_h9430 *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void ResetGraph_h9430(s32) asm("ResetGraph");
extern void func_8003CCB0_h9430() asm("func_8003CCB0");
extern void func_8003CB78_h9430(s32, s32) asm("func_8003CB78");
extern void ClearOTagR_h9430(u32 *, s32) asm("ClearOTagR");
void func_801D9430(void) {
    s32 unused[14];

    func_801D9630_h9430(1);
    func_801D85A8_h9430();
    D_801F4100_h9430.w10 = D_801F4100_h9430.w64;
    if (D_801F4100_h9430.w64 == 3) {
        D_801F4100_h9430.w8 = 6;
    }
    D_801F4100_h9430.wC = 5;
    D_801F4100_h9430.w64 = 0;
    D_801F40D4_h9430 = 0x80;
    SetDefDrawEnv_h9430(&D_8007EE88_h9430[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h9430(&D_8007EE88_h9430[0].disp, 0, 0, 0x200, 0x1C0);
    SetDefDrawEnv_h9430(&D_8007EE88_h9430[1].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h9430(&D_8007EE88_h9430[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88_h9430[0].disp.sw = 0x100;
    D_8007EE88_h9430[1].disp.sw = 0x100;
    D_8007EE88_h9430[0].disp.sh = 0xD8;
    D_8007EE88_h9430[1].disp.sh = 0xD8;
    D_8007EE88_h9430[0].disp.sy = 0xA;
    D_8007EE88_h9430[1].disp.sy = 0xA;
    D_8007EE88_h9430[0].disp.sx = 0;
    D_8007EE88_h9430[1].disp.sx = 0;
    D_801F40FC_h9430 = 0;
    D_801F4100_h9430.w4C = 3;
    D_801F40FE_h9430 = 0;
    ResetGraph_h9430(1);
    func_8003CCB0_h9430();
    func_8003CB78_h9430(0x6D60, 1);
    ClearOTagR_h9430(D_8007EE88_h9430[0].ot, 0x1008);
    ClearOTagR_h9430(D_8007EE88_h9430[1].ot, 0x1008);
}

extern s32 D_801F3258_hm958C asm("D_801F3258"); extern u8 D_800719AC_hm958C asm("D_800719AC");
void func_8004582C_hm958C(s32) asm("func_8004582C"); s32 func_8003D8F4_hm958C(s32, s32, s32) asm("func_8003D8F4"); s32 func_801D8E10_hm958C(s32) asm("func_801D8E10"); void func_80045F14_hm958C(s32, s32, s32) asm("func_80045F14");
void func_80044EE0_hm958C(s32) asm("func_80044EE0"); void func_800DC7EC_hm958C(s32, s32, s32, s32, s32) asm("func_800DC7EC"); void func_8003D504_hm958C(s32) asm("func_8003D504");
void func_801D958C(s32 a0) { s32 h; u8 pad[0x18]; if (D_801F3258_hm958C != -1 && a0 != 0) { func_8004582C_hm958C(9); h = func_8003D8F4_hm958C(0x7220, 0, 6); func_80045F14_hm958C(func_801D8E10_hm958C(D_800719AC_hm958C) + 0xD, h, 0); func_80044EE0_hm958C(0); func_800DC7EC_hm958C(h, 0, 0x1C0, 0x240, 0); func_8003D504_hm958C(h); } }

extern s32 D_801F3258_b19 asm("D_801F3258");

s32 func_801D9620(void) {
    return D_801F3258_b19;
}

typedef struct { u8 pad[0x2DE4]; u8 v; } S9630;
extern S9630 D_8006EBC8_hm9630 asm("D_8006EBC8"); extern s32 D_801F3258_hm9630 asm("D_801F3258");
void func_8004582C_hm9630(s32) asm("func_8004582C"); s32 func_8003D8F4_hm9630(s32, s32, s32) asm("func_8003D8F4"); s32 func_801D8E10_hm9630(s32) asm("func_801D8E10"); void func_80045F14_hm9630(s32, s32, s32) asm("func_80045F14");
void func_80044EE0_hm9630(s32) asm("func_80044EE0"); void func_800DC7EC_hm9630(s32, s32, s32, s32, s32) asm("func_800DC7EC"); void func_8003D504_hm9630(s32) asm("func_8003D504");
void func_801D9630(s32 a0) { s32 h; if (D_801F3258_hm9630 != -1) { D_8006EBC8_hm9630.v = D_801F3258_hm9630; D_801F3258_hm9630 = -1; if (a0 != 0) { func_8004582C_hm9630(9); h = func_8003D8F4_hm9630(0x7220, 0, 6); func_80045F14_hm9630(func_801D8E10_hm9630(D_8006EBC8_hm9630.v) + 0xD, h, 0); func_80044EE0_hm9630(0); func_800DC7EC_hm9630(h, 0, 0x1C0, 0x240, 0); func_8003D504_hm9630(h); } } }

s32 func_800DC498_b20(s32, s32) asm("func_800DC498");
s32 func_800DC624_b20() asm("func_800DC624");
extern s32 D_801F4120_b20 asm("D_801F4120");

void func_801D96D0(void) {
    func_800DC498_b20(5, 0x11);
    func_800DC624_b20();
    D_801F4120_b20 = 0;
}

typedef struct { s32 w0; u8 p[0x18]; s32 w1C; } Tx_h9700;
typedef struct { u8 p[0x20]; s32 w20; } Ty_h9700;
typedef struct { u8 b0, b1; u8 p[0x14]; s16 h16; u8 p1[0xA0]; s16 hB8; u8 p2[0x12]; } Pc_h9700;
typedef struct { u8 c[16]; } Nm_h9700;
extern void func_801D9700_h9700(s32, s32) asm("func_801D9700");
extern Tx_h9700 D_801F4000_h9700 asm("D_801F4000");
extern s32 D_8007EE0C_h9700 asm("D_8007EE0C");
extern void func_801D68BC_h9700(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D6974_h9700(s32, s32, s32, s32) asm("func_801D6974");
extern s32 D_801F4138_h9700 asm("D_801F4138");
extern s32 D_801F3260_h9700 asm("D_801F3260");
extern void func_800DDE50_h9700(s32, s32, s32, s32, s32) asm("func_800DDE50");
extern s32 func_800DCA30_h9700(s32) asm("func_800DCA30");
extern Pc_h9700 D_8006EBC8_h9700[] asm("D_8006EBC8");
extern void func_801D5C04_h9700(char *, s32, s32, s32) asm("func_801D5C04");
extern Nm_h9700 D_800719B0_h9700[] asm("D_800719B0");
extern void func_801D57C4_h9700(Nm_h9700 *, s32, s32, s32) asm("func_801D57C4");
extern void func_80029684_h9700(char *, char *, s32) asm("func_80029684");
extern void func_801D6300_h9700(s32, s32, char *, s32) asm("func_801D6300");
extern s32 D_801F4384_h9700 asm("D_801F4384");
extern Ty_h9700 D_801F4100_h9700 asm("D_801F4100");
extern s32 D_801F3268_h9700 asm("D_801F3268");
extern void func_800DC63C_h9700(void) asm("func_800DC63C");
extern s32 func_800DC684_h9700(char *) asm("func_800DC684");
/* Not literals: gcc would share them with func_801D6F90's copies (probably another source file in the original). */
static const char str_801D9700[] = "Lynx";
static const char fmt_801D9700[] = "%3d";
void func_801D9700_h9700(s32 a, s32 b) {
    char buf[16];
    s32 i, z, t, y;

    func_801D68BC_h9700(a, b, D_801F4000_h9700.w0, 0x8D, D_8007EE0C_h9700 + 0x14, 0, 0x808080);
    func_801D68BC_h9700((D_801F3268_h9700 >> 16) + 0xF0, b + 0xAA, D_801F4000_h9700.w1C, 1, D_8007EE0C_h9700 + 0x10, 0, 0x808080);
    if (D_801F3268_h9700 > 0x40000) {
        D_801F3268_h9700 = 0;
    } else {
        D_801F3268_h9700 += 0x3000;
    }
    if (D_801F3260_h9700 + 17 < 0x2C) {
        func_800DDE50_h9700(a + 0xE5, b + 0x142, 0, 1, D_801F4000_h9700.w1C);
    }
    if (D_801F3260_h9700 > 0) {
        func_800DDE50_h9700(a + 0xE5, b + 0x12, 1, 0, D_801F4000_h9700.w1C);
    }
    for (i = 0; i < 17; i++) {
        if (func_800DCA30_h9700(i + D_801F3260_h9700) != 0) {
            if (i + D_801F3260_h9700 == 0 && (D_8006EBC8_h9700[0].b1 & 0x10)) {
                s32 y = i * 20 + 8;
                func_801D5C04_h9700(str_801D9700, a + 0x10, b + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;
                func_801D57C4_h9700(&D_800719B0_h9700[i + D_801F3260_h9700], a + 0x10, b + y, 0x808080);
            }
            z = i * 20 + 10;
            func_801D68BC_h9700(a + 0x74, b + z, D_801F4000_h9700.w0, 0x8E, D_8007EE0C_h9700 + 0x14, 0, 0x808080);
            func_80029684_h9700(buf, fmt_801D9700, D_8006EBC8_h9700[i + D_801F3260_h9700].hB8);
            func_801D6300_h9700(a + 0x90, b + z, buf, D_8007EE0C_h9700);
            func_80029684_h9700(buf, fmt_801D9700, D_8006EBC8_h9700[i + D_801F3260_h9700].h16);
            func_801D6300_h9700(a + 0xC0, b + z, buf, D_8007EE0C_h9700);
        }
    }
    if (D_801F4100_h9700.w20 < 17) {
        func_800DC63C_h9700();
        func_800DC63C_h9700();
        if (func_800DC684_h9700(buf) == 0) {
            D_801F4100_h9700.w20 = 17;
        } else {
            D_801F4100_h9700.w20 = D_801F4100_h9700.w20 + 1;
        }
    }
}

typedef struct { u8 p[0x24]; u16 h24, h26, h28; u8 q[0xA2]; } Pc_h9A1C;
typedef union { Pc_h9A1C c[44]; struct { u8 p[0x2DE4]; u8 b2DE4[4]; } s; } Sv_h9A1C;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C; u8 q[0x1C]; s32 w4C; } Mu_h9A1C;
typedef struct { s16 h0, h2, h4, h6; u8 p[0x4088]; } Db_h9A1C;
typedef struct { u16 h0, h2, h4, h6; } Q4_h9A1C;
extern Mu_h9A1C D_801F4100_h9A1C asm("D_801F4100");
extern s32 D_801F4000_h9A1C[] asm("D_801F4000");
extern s32 D_801F401C_h9A1C asm("D_801F401C");
extern s32 D_801F40B8_h9A1C[] asm("D_801F40B8");
extern s32 D_801F40C8_h9A1C[] asm("D_801F40C8");
extern s32 D_801F40D4_h9A1C asm("D_801F40D4");
extern s32 D_801F40D8_h9A1C[] asm("D_801F40D8");
extern s32 D_801F40E8_h9A1C[] asm("D_801F40E8");
extern s32 D_801F40F8_h9A1C asm("D_801F40F8");
extern s16 D_801F40FC_h9A1C asm("D_801F40FC");
extern s16 D_801F40FE_h9A1C asm("D_801F40FE");
extern s32 D_8007EE0C_h9A1C asm("D_8007EE0C");
extern s32 D_801F3188_h9A1C asm("D_801F3188");
extern s32 D_801F3190_h9A1C asm("D_801F3190");
extern s32 D_801F3198_h9A1C asm("D_801F3198");
extern s32 D_801F31A0_h9A1C asm("D_801F31A0");
extern void (*D_801F31F8_h9A1C[])(void) asm("D_801F31F8");
extern s32 D_801F3258_h9A1C asm("D_801F3258");
extern s32 D_801F325C_h9A1C asm("D_801F325C");
extern s32 D_801F3260_h9A1C asm("D_801F3260");
extern s32 D_801F3264_h9A1C asm("D_801F3264");
extern s32 D_801F326C_h9A1C asm("D_801F326C");
extern s32 D_801F3270_h9A1C asm("D_801F3270");
extern Db_h9A1C D_8007EE88_h9A1C[] asm("D_8007EE88");
extern Q4_h9A1C D_8007E9E8_h9A1C asm("D_8007E9E8");
extern Sv_h9A1C D_8006EBC8_h9A1C asm("D_8006EBC8");
extern s32 D_800E6968_h9A1C asm("D_800E6968");
extern void SetDispMask_h9A1C(s32) asm("SetDispMask");
extern void func_801D96D0_h9A1C(void) asm("func_801D96D0");
extern void func_801D85A8_h9A1C(void) asm("func_801D85A8");
extern void func_801D79D0_h9A1C(s32, s32, s32, s32) asm("func_801D79D0");
extern void func_801D9700_h9A1C(s32, s32) asm("func_801D9700");
extern void func_800DDDA8_h9A1C(s32) asm("func_800DDDA8");
extern void func_801DFE34_h9A1C(s32) asm("func_801DFE34");
extern s32 func_80022238_h9A1C(s32, s32) asm("func_80022238");
extern void func_801D9220_h9A1C(s32) asm("func_801D9220");
extern void func_800DC5B0_h9A1C(void) asm("func_800DC5B0");
extern void func_800DC4FC_h9A1C(void) asm("func_800DC4FC");
extern s32 func_800DCA30_h9A1C(s32) asm("func_800DCA30");
extern void func_801D6F90_h9A1C(s32, s32, s32, s32, s32) asm("func_801D6F90");
extern void func_801D6D60_h9A1C(s32, s32, s32, s32, s32) asm("func_801D6D60");
extern void func_801D79C4_h9A1C(s32) asm("func_801D79C4");
extern void func_801D68BC_h9A1C(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D5C04_h9A1C(char *, s32, s32, s32) asm("func_801D5C04");
extern char *func_801D68A8_h9A1C(s32, s32) asm("func_801D68A8");
extern void func_801D6974_h9A1C(s32, s32, s32, s32) asm("func_801D6974");
/* Main menu page: slide animations, drawing, pad input and picking a sub page. */
s32 func_801D9A1C(void) {
    s32 xa = -0xF6, xb = 4;
    s32 dir[2] = { 1, -1 };
    s32 i, k, x, xm, ym, c, t, o;

    x = 0xFA;
    xm = 8;
    ym = 0x20;
    if (D_801F4100_h9A1C.w4C == 1 && D_801F325C_h9A1C == 4) {
        D_801F4100_h9A1C.w10 = 4;
        func_801D96D0_h9A1C();
        {
            Db_h9A1C *q;

            D_8007EE88_h9A1C[0].h0 = 0;
            D_8007EE88_h9A1C[0].h2 = 0;
            D_8007EE88_h9A1C[0].h4 = 0xFA;
            D_8007EE88_h9A1C[0].h6 = 0x1C0;
            q = &D_8007EE88_h9A1C[1];
            q->h0 = 0;
            q->h2 = 0;
            q->h4 = 0xFA;
            q->h6 = 0x1C0;
        }
    }
    if (D_801F4100_h9A1C.w4C == 0) {
        SetDispMask_h9A1C(1);
    } else {
        D_801F4100_h9A1C.w4C--;
    }
    switch (D_801F4100_h9A1C.w10) {
    case 0x10:
    case 0x12:
        if (D_801F4100_h9A1C.w1C != 0) {
            k = 0;
            for (i = 0; i < D_801F3188_h9A1C; i++) {
                D_801F40B8_h9A1C[i] = (30 - D_801F4100_h9A1C.w1C) * 256 / 30;
                if (i != D_801F4100_h9A1C.w0) {
                    {
                        s32 *p = &dir[k];
                        s32 a = (30 - D_801F4100_h9A1C.w1C) * 480;
                        s32 b = *p;
                        D_801F40E8_h9A1C[i] = b * a / 30;
                    }
                    k++;
                }
            }
            D_801F40D8_h9A1C[D_801F4100_h9A1C.w0] = -(D_801F4100_h9A1C.w0 * 72) * (30 - D_801F4100_h9A1C.w1C) / 30;
            t = D_801F4100_h9A1C.w1C - 1;
            if (t < 0) {
                t = 0;
            }
            D_801F40D4_h9A1C = t * 128 / 30;
            D_801F4100_h9A1C.w1C--;
            D_801F3198_h9A1C = 0;
        } else {
            D_801F3198_h9A1C = 1;
            return D_801F4100_h9A1C.w8 + 2;
        }
        break;
    case 0x11:
    case 0x13:
    case 0x14:
        if (D_801F4100_h9A1C.w1C != 0) {
            for (i = 0; i < D_801F3188_h9A1C; i++) {
                D_801F40B8_h9A1C[i] = (30 - D_801F4100_h9A1C.w1C) * 256 / 30;
            }
            t = D_801F4100_h9A1C.w1C - 1;
            if (t < 0) {
                t = 0;
            }
            D_801F40D4_h9A1C = t * 128 / 30;
            D_801F4100_h9A1C.w1C--;
            D_801F3198_h9A1C = 0;
        } else {
            D_801F3198_h9A1C = 1;
            return D_801F4100_h9A1C.w8 + 2;
        }
        break;
    case 0x20:
        if (D_801F4100_h9A1C.w1C != 0) {
            xa = (20 - D_801F4100_h9A1C.w1C) * 250 / 20 - 0xFA;
            D_801F4100_h9A1C.w1C--;
            D_801F3198_h9A1C = 0;
        } else {
            D_801F3198_h9A1C = 1;
            D_801F4100_h9A1C.w10 = 4;
            func_801D96D0_h9A1C();
        }
        break;
    case 0x21:
        if (D_801F4100_h9A1C.w1C != 0) {
            xb = -((20 - D_801F4100_h9A1C.w1C) * 250) / 20;
            D_801F4100_h9A1C.w1C--;
            D_801F3198_h9A1C = 0;
        } else {
            D_801F3198_h9A1C = 1;
            D_801F4100_h9A1C.w10 = D_801F40F8_h9A1C;
            func_801D85A8_h9A1C();
            {
                Db_h9A1C *q;

                D_8007EE88_h9A1C[0].h0 = 0;
                D_8007EE88_h9A1C[0].h2 = 0;
                D_8007EE88_h9A1C[0].h4 = 0x200;
                D_8007EE88_h9A1C[0].h6 = 0x1C0;
                q = &D_8007EE88_h9A1C[1];
                q->h0 = 0;
                q->h2 = 0;
                q->h4 = 0x200;
                q->h6 = 0x1C0;
            }
        }
        break;
    }
    if (D_801F4100_h9A1C.w10 != 4) {
        s32 y0 = 0x2A;

        for (i = 0; i < D_801F3188_h9A1C; i++) {
            func_801D6F90_h9A1C(x + i * 16 + D_801F40B8_h9A1C[i], i * 0x54 + y0 + D_801F40C8_h9A1C[i], i, 0, D_8007EE0C_h9A1C + 0x14);
        }
    }
    switch (D_801F4100_h9A1C.w10) {
    case 0:
    case 0x14:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, 0x404040);
            }
        }
        func_801D79D0_h9A1C(D_801F4100_h9A1C.w8, D_8007EE0C_h9A1C + 0x14, 7, 0);
        break;
    case 1:
        func_801D68BC_h9A1C(8 - (D_801F326C_h9A1C >> 16), 0xE0, D_801F401C_h9A1C, 3, D_8007EE0C_h9A1C + 0x10, 0, 0x808080);
        if (D_801F326C_h9A1C > 0x40000) {
            D_801F326C_h9A1C = 0;
        } else {
            D_801F326C_h9A1C += 0x3000;
        }
    case 0x10:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            s32 col = 0x404040;

            if (i == D_801F4100_h9A1C.w0 && D_801F325C_h9A1C != 4) {
                col = 0x808080;
            }
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, col);
            }
        }
        func_801D79D0_h9A1C(D_801F4100_h9A1C.w8, D_8007EE0C_h9A1C + 0x14, 7, 0);
        break;
    case 2:
    case 0x11:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, 0x404040);
            }
        }
        func_801D79D0_h9A1C(D_801F4100_h9A1C.w4, D_8007EE0C_h9A1C + 0x14, 7, 1);
        break;
    case 3:
        func_801D68BC_h9A1C(8 - (D_801F3270_h9A1C >> 16), 0xE0, D_801F401C_h9A1C, 3, D_8007EE0C_h9A1C + 0x10, 0, 0x808080);
        if (D_801F3270_h9A1C > 0x40000) {
            D_801F3270_h9A1C = 0;
        } else {
            D_801F3270_h9A1C += 0x3000;
        }
    case 0x12:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            s32 col = 0x404040;

            if (i == D_801F4100_h9A1C.w0 && D_801F325C_h9A1C != 4) {
                col = 0x808080;
            }
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, col);
            }
        }
        func_801D79D0_h9A1C(D_801F4100_h9A1C.w4, D_8007EE0C_h9A1C + 0x14, 7, 1);
        break;
    case 0x13:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, 0x404040);
            }
        }
        func_801D79D0_h9A1C(D_801F4100_h9A1C.w8, D_8007EE0C_h9A1C + 0x14, 7, 0);
        break;
    case 0x20:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, 0x404040);
            }
        }
        func_801D68BC_h9A1C(xa, ym, D_801F4000_h9A1C[0], 0x8D, D_8007EE0C_h9A1C + 0x14, 0, 0x808080);
        break;
    case 0x21:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, 0x404040);
            }
        }
        func_801D68BC_h9A1C(xb, ym, D_801F4000_h9A1C[0], 0x8D, D_8007EE0C_h9A1C + 0x14, 0, 0x808080);
        break;
    case 4:
        for (i = 0; i < D_801F3188_h9A1C; i++) {
            if (i < D_801F31A0_h9A1C) {
                func_801D6D60_h9A1C(i, i * 72 + 16, 0, D_8007EE0C_h9A1C + 0x28, 0x404040);
            }
        }
        func_801D9700_h9A1C(xm, ym);
        if (D_801F4100_h9A1C.w8 != 0) {
            if (D_801F40FC_h9A1C == 0) {
                func_801D68BC_h9A1C(xm + 8, ym + 0x162, D_801F4000_h9A1C[0], func_80022238_h9A1C(0, 0) + 0x7C, D_8007EE0C_h9A1C + 0x14, 0, 0x808080);
                func_801D5C04_h9A1C(func_801D68A8_h9A1C(D_800E6968_h9A1C, 0x81), xm + 0x20, ym + 0x164, 0x808080);
                func_801D6974_h9A1C(xm - 8, ym + D_801F3264_h9A1C * 20 + 0xA, 1, D_8007EE0C_h9A1C + 0x10);
                func_801D68BC_h9A1C(xm + 8, ym + 0x17A, D_801F4000_h9A1C[0], func_80022238_h9A1C(0, 3) + 0x7C, D_8007EE0C_h9A1C + 0x14, 0, 0x808080);
                if (D_801F4100_h9A1C.w8 == 2) {
                    func_801D5C04_h9A1C(func_801D68A8_h9A1C(D_800E6968_h9A1C, 0x83), xm + 0x20, ym + 0x17C, 0x808080);
                } else {
                    func_801D5C04_h9A1C(func_801D68A8_h9A1C(D_800E6968_h9A1C, 0x82), xm + 0x20, ym + 0x17C, 0x808080);
                }
            } else {
                func_801D6974_h9A1C(xm - 8, ym + D_801F3264_h9A1C * 20 + 0xA, 0, D_8007EE0C_h9A1C + 0x10);
                o = D_801F40FE_h9A1C * 80 + 0x30;
                func_801D6974_h9A1C(xm + o, ym + 0x17C, 1, D_8007EE0C_h9A1C + 0x10);
                func_801D5C04_h9A1C("Alright to proceed?", xm + 0x10, ym + 0x164, 0x808080);
                func_801D5C04_h9A1C("Yes", xm + 0x50, ym + 0x17C, 0x808080);
                func_801D5C04_h9A1C("No", xm + 0xA0, ym + 0x17C, 0x808080);
            }
        } else {
            func_801D6974_h9A1C(xm - 8, ym + D_801F3264_h9A1C * 20 + 0xA, 1, D_8007EE0C_h9A1C + 0x10);
            func_801D68BC_h9A1C(xm + 8, ym + 0x162, D_801F4000_h9A1C[0], func_80022238_h9A1C(0, 0) + 0x7C, D_8007EE0C_h9A1C + 0x14, 0, 0x808080);
            func_801D5C04_h9A1C(func_801D68A8_h9A1C(D_800E6968_h9A1C, 0x81), xm + 0x20, ym + 0x164, 0x808080);
        }
        break;
    }
    if ((D_8007E9E8_h9A1C.h2 & 0x40) && D_801F31A0_h9A1C > D_801F3188_h9A1C - 1 && D_801F4100_h9A1C.w1C == 0 && D_801F4100_h9A1C.w4C == 0) {
        func_801D9220_h9A1C(6);
        if (D_801F4100_h9A1C.w10 == 4) {
            if (D_801F40FC_h9A1C == 0) {
                D_801F325C_h9A1C = 0;
                D_801F4100_h9A1C.w10 = 0x21;
                D_801F4100_h9A1C.w1C = 0x14;
                D_801F4100_h9A1C.w0 = 0;
            }
        } else if (D_801F4100_h9A1C.w10 == 1 || D_801F4100_h9A1C.w10 == 2) {
            D_801F4100_h9A1C.w10 = 0;
            D_801F4100_h9A1C.wC = 5;
            func_801D79C4_h9A1C(D_801F4100_h9A1C.w8);
        } else if (D_801F4100_h9A1C.w10 == 3) {
            D_801F4100_h9A1C.w10 = 2;
            D_801F4100_h9A1C.w8 = 1;
            D_801F4100_h9A1C.wC = 2;
        } else {
            return -1;
        }
    }
    switch (D_801F4100_h9A1C.w10) {
    case 0:
        if (D_801F4100_h9A1C.w4C == 0 && !(D_8007E9E8_h9A1C.h0 & 0x20)) {
            if (D_8007E9E8_h9A1C.h6 & 0x1000) {
                D_801F4100_h9A1C.w8--;
                func_801D9220_h9A1C(1);
            }
            if (D_8007E9E8_h9A1C.h6 & 0x4000) {
                D_801F4100_h9A1C.w8++;
                func_801D9220_h9A1C(1);
            }
            if (D_801F4100_h9A1C.w8 < 0) {
                D_801F4100_h9A1C.w8 = D_801F4100_h9A1C.wC;
            } else if (D_801F4100_h9A1C.w8 > D_801F4100_h9A1C.wC) {
                D_801F4100_h9A1C.w8 = 0;
            }
        }
        break;
    case 1:
    case 3:
        if (D_8007E9E8_h9A1C.h6 & 0x8000) {
            D_801F4100_h9A1C.w0--;
            func_801D9220_h9A1C(1);
        }
        if (D_8007E9E8_h9A1C.h6 & 0x2000) {
            D_801F4100_h9A1C.w0++;
            func_801D9220_h9A1C(1);
        }
        if (D_801F4100_h9A1C.w0 < 0) {
            if (D_801F4100_h9A1C.w4C == 0) {
                D_801F40F8_h9A1C = D_801F4100_h9A1C.w10;
                D_801F4100_h9A1C.w10 = 0x20;
                D_801F4100_h9A1C.w1C = 0x14;
                {
                    Db_h9A1C *q;

                    D_8007EE88_h9A1C[0].h0 = 0;
                    D_8007EE88_h9A1C[0].h2 = 0;
                    D_8007EE88_h9A1C[0].h4 = 0xFA;
                    D_8007EE88_h9A1C[0].h6 = 0x1C0;
                    q = &D_8007EE88_h9A1C[1];
                    q->h0 = 0;
                    q->h2 = 0;
                    q->h4 = 0xFA;
                    q->h6 = 0x1C0;
                }
            } else {
                D_801F4100_h9A1C.w0 = 0;
            }
        }
        if (D_801F4100_h9A1C.w0 > D_801F3188_h9A1C - 1) {
            D_801F4100_h9A1C.w0 = 0;
        }
        break;
    case 2:
        if (D_8007E9E8_h9A1C.h6 & 0x1000) {
            D_801F4100_h9A1C.w4--;
            func_801D9220_h9A1C(1);
        }
        if (D_8007E9E8_h9A1C.h6 & 0x4000) {
            D_801F4100_h9A1C.w4++;
            func_801D9220_h9A1C(1);
        }
        if (D_801F4100_h9A1C.w4 < 0) {
            D_801F4100_h9A1C.w4 = 1;
        } else if (D_801F4100_h9A1C.w4 >= 2) {
            D_801F4100_h9A1C.w4 = 0;
        }
        break;
    case 4:
        if ((D_8007E9E8_h9A1C.h2 & 0x10) && D_801F4100_h9A1C.w20 >= 0x11 && func_800DCA30_h9A1C(D_801F3260_h9A1C + D_801F3264_h9A1C) != 0 && D_801F4100_h9A1C.w8 != 0) {
            func_801D9220_h9A1C(1);
            D_801F40FC_h9A1C = 1;
        }
        if (D_801F40FC_h9A1C != 0) {
            if (D_8007E9E8_h9A1C.h6 & 0xA000) {
                D_801F40FE_h9A1C = (D_801F40FE_h9A1C + 1) & 1;
                func_801D9220_h9A1C(1);
            }
        } else {
            if ((D_8007E9E8_h9A1C.h6 & 0x1000) && D_801F4100_h9A1C.w20 >= 0x11) {
                D_801F3264_h9A1C--;
                func_801D9220_h9A1C(1);
            }
            if ((D_8007E9E8_h9A1C.h6 & 0x4000) && D_801F4100_h9A1C.w20 >= 0x11) {
                D_801F3264_h9A1C++;
                func_801D9220_h9A1C(1);
            }
            if (D_801F3264_h9A1C < 0) {
                D_801F3260_h9A1C--;
                if (D_801F3260_h9A1C < 0) {
                    D_801F3260_h9A1C = 0;
                } else {
                    D_801F4100_h9A1C.w20 = 0;
                    func_800DC5B0_h9A1C();
                }
                D_801F3264_h9A1C = 0;
            }
            if (D_801F3264_h9A1C >= 0x11) {
                D_801F3260_h9A1C++;
                if (D_801F3260_h9A1C >= 0x1C) {
                    D_801F3260_h9A1C = 0x1B;
                } else {
                    D_801F4100_h9A1C.w20 = 0;
                    func_800DC4FC_h9A1C();
                }
                D_801F3264_h9A1C = 0x10;
            }
            if (D_8007E9E8_h9A1C.h6 & 0x2000) {
                func_801D9220_h9A1C(1);
                if (D_801F4100_h9A1C.w10 == 4) {
                    D_801F325C_h9A1C = 0;
                    D_801F4100_h9A1C.w10 = 0x21;
                    D_801F4100_h9A1C.w1C = 0x14;
                    D_801F4100_h9A1C.w0 = 0;
                }
            }
        }
        break;
    }
    if ((D_8007E9E8_h9A1C.h2 & 0x20) && D_801F31A0_h9A1C > D_801F3188_h9A1C - 1 && D_801F4100_h9A1C.w4C == 0) {
        D_801F325C_h9A1C = D_801F4100_h9A1C.w10;
        func_801D9220_h9A1C(8);
        switch (D_801F4100_h9A1C.w10) {
        case 0:
            switch (D_801F4100_h9A1C.w8) {
            case 0:
            case 2:
                D_801F4100_h9A1C.w10 = 1;
                break;
            case 1:
                D_801F4100_h9A1C.w10 = 2;
                break;
            case 3:
            case 4:
                D_801F4100_h9A1C.w10 = 0x14;
                D_801F4100_h9A1C.w1C = 0x1E;
                break;
            case 5:
                D_801F4100_h9A1C.w10 = 0x13;
                D_801F4100_h9A1C.w1C = 0x1E;
                break;
            }
            break;
        case 1:
            D_801F4100_h9A1C.w10 = 0x10;
            D_801F4100_h9A1C.w1C = 0x1E;
            D_801F4100_h9A1C.w14 = D_801F4100_h9A1C.w0;
            D_801F31F8_h9A1C[D_801F4100_h9A1C.w8 + 1]();
            break;
        case 2:
            D_801F4100_h9A1C.w18 = D_801F4100_h9A1C.w4;
            if (D_801F4100_h9A1C.w4 != 0) {
                D_801F4100_h9A1C.w8 = 6;
                D_801F4100_h9A1C.w10 = 3;
            } else {
                D_801F4100_h9A1C.w10 = 0x11;
                D_801F4100_h9A1C.w1C = 0x1E;
                D_801F31F8_h9A1C[D_801F4100_h9A1C.w8 + 1]();
            }
            break;
        case 3:
            D_801F4100_h9A1C.w8 = 6;
            D_801F4100_h9A1C.w10 = 0x12;
            D_801F4100_h9A1C.w1C = 0x1E;
            D_801F4100_h9A1C.w14 = D_801F4100_h9A1C.w0;
            D_801F31F8_h9A1C[D_801F4100_h9A1C.w8 + 1]();
            break;
        case 4:
            if (func_800DCA30_h9A1C(D_801F3260_h9A1C + D_801F3264_h9A1C) != 0) {
                c = D_801F3260_h9A1C + D_801F3264_h9A1C;
                if (D_801F40FC_h9A1C != 0) {
                    if (D_801F40FE_h9A1C != 0) {
                        func_801D9220_h9A1C(1);
                    } else if (D_801F4100_h9A1C.w8 == 2) {
                        func_801D9220_h9A1C(0x48);
                        func_800DDDA8_h9A1C(D_8006EBC8_h9A1C.c[c].h24);
                        func_800DDDA8_h9A1C(D_8006EBC8_h9A1C.c[c].h26);
                        func_800DDDA8_h9A1C(D_8006EBC8_h9A1C.c[c].h28);
                        D_8006EBC8_h9A1C.c[c].h24 = 0;
                        D_8006EBC8_h9A1C.c[c].h26 = 0;
                        D_8006EBC8_h9A1C.c[c].h28 = 0;
                    } else {
                        func_801D9220_h9A1C(0x17);
                        func_801DFE34_h9A1C(c);
                    }
                    D_801F40FC_h9A1C = 0;
                } else {
                    D_801F4100_h9A1C.w0 = 0;
                    D_801F4100_h9A1C.w14 = 0;
                    D_801F3190_h9A1C = 1;
                    D_801F3258_h9A1C = D_8006EBC8_h9A1C.s.b2DE4[0];
                    D_8006EBC8_h9A1C.s.b2DE4[0] = D_801F3260_h9A1C + D_801F3264_h9A1C;
                    D_801F31F8_h9A1C[D_801F4100_h9A1C.w8 + 1]();
                    return D_801F4100_h9A1C.w8 + 2;
                }
            } else {
                func_801D9220_h9A1C(0x18);
            }
            break;
        }
    }
    return 0;
}

s32 SetRotMatrix_b21(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b21(s32) asm("SetTransMatrix");
s32 func_80094140_b21() asm("func_80094140");
s32 func_80094318_b21(s32) asm("func_80094318");
s32 func_80098BFC_b21(s32, s32 *) asm("func_80098BFC");
s32 func_8009950C_b21(s32, s32) asm("func_8009950C");
s32 func_8009CDDC_b21(s32, s32) asm("func_8009CDDC");
s32 func_801DB154_b21(s32, s32) asm("func_801DB154");
s32 func_801DB34C_b21(s32, s32) asm("func_801DB34C");
s32 func_801DB9B0_b21(s32, s32, s32) asm("func_801DB9B0");
extern s32 D_800A123C_b21 asm("D_800A123C");
extern s32 D_800A1274_b21 asm("D_800A1274");

void func_801DB088(s32 arg0, s32 arg1) {
    s32 sp10;
    s32 temp_s0;

    func_80094140_b21();
    func_80094318_b21(arg0);
    sp10 = D_800A123C_b21;
    func_80098BFC_b21(arg0, &sp10);
    SetRotMatrix_b21(D_800A1274_b21);
    temp_s0 = arg1 + 0x190;
    SetTransMatrix_b21(D_800A1274_b21);
    func_8009CDDC_b21(arg0, arg1);
    func_801DB154_b21(arg0, D_800A123C_b21);
    func_801DB34C_b21(arg0, temp_s0);
    func_8009950C_b21(arg0, arg1);
    func_801DB9B0_b21(arg0, 0, temp_s0);
    func_801DB9B0_b21(arg0, 1, temp_s0);
}

typedef struct { s16 x, y, z, w; } Sv; typedef struct { s32 x, y, z, w; } V4; typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hB154;
typedef struct { s32 p[3]; s32 wC, w10; s32 w14[1]; } Gd_hB154;
typedef struct { s32 w0; s32 *w4; } Oh_hB154; typedef struct { u32 n : 16, t : 16; } Bf_hB154;
extern V4 D_801F3274_hB154 asm("D_801F3274");
extern s32 RotMatrix_hB154(Sv *, Mt_hB154 *) asm("RotMatrix");
void func_801DB154(Oh_hB154 **o, s16 *p) {
    s32 nw0;
    Gd_hB154 *e;
    Sv r;
    Mt_hB154 m;
    V4 v;
    s32 unused[4];
    s32 n, c, k, a;
    s32 *q, *g;
    s32 z;

    v = D_801F3274_hB154;
    v.y = 0x1000 / D_801F3274_hB154.y;
    r.x = 0;
    r.y = 0;
    r.z = 0;
    RotMatrix_hB154(&r, &m);
    q = (*o)->w4;
    n = *q++;
    while (n--) {
e = (Gd_hB154 *)*q++;
nw0 = e->wC;
g = e->w14;
        while (nw0--) {
k = *g++;
k &= 0xFFFF;
            do {
                a = p[1] * v.y;
                p[0] += a * v.x >> 12;
                p[2] += a * v.z >> 12;
                p[1] = 0;
                p += 4;
            } while (--k);
        }
do {
do {
        c = *g;
do {
do {
do {
do {
        g += 2;
} while (0);
} while (0);
} while (0);
} while (0);

} while (0);
} while (0);
        while (c--) {
do {
do {
do {
do {
            k = *g;
} while (0);
} while (0);
} while (0);
} while (0);

do {
do {
do {
do {
            g += 3;
} while (0);
} while (0);
} while (0);
} while (0);

            do {
                a = p[1] * v.y;
                p[0] += a * v.x >> 12;
                p[2] += a * v.z >> 12;
                p[1] = 0;
                p += 4;
            } while (--k);
        }
    }
}

typedef struct { s16 h0, h2; s32 w4; } Pk_hB34C;
typedef struct { s32 w0; s32 *w4; } Hd_hB34C;
typedef struct { Hd_hB34C *w0; } Ob_hB34C;
extern s32 D_801F3284_hB34C asm("D_801F3284");
extern s32 D_800A123C_hB34C asm("D_800A123C");
extern void func_8009583C_hB34C(Ob_hB34C *, s32, Pk_hB34C **) asm("func_8009583C");
extern void func_801DB470_hB34C(s32, s32, s32, s32) asm("func_801DB470");
extern void func_801DB6C0_hB34C(s32, s32, s32, s32) asm("func_801DB6C0");
void func_801DB34C(Ob_hB34C *a, s32 b) {
    Pk_hB34C *p;
    s32 *h = a->w0->w4;
    s32 i, j, n, m;

    D_801F3284_hB34C = 0;
    n = *h;
    for (i = 0; i < n; i++) {
        func_8009583C_hB34C(a, i, &p);
        m = *(s32 *)p;
        p = (Pk_hB34C *)((s32 *)p + 1);
        for (j = 0; j < m; j++) {
            switch (p->h0) {
            case 0x24:
                func_801DB470_hB34C(D_800A123C_hB34C, p->h2, p->w4, b);
                break;
            case 0x2C:
                func_801DB6C0_hB34C(D_800A123C_hB34C, p->h2, p->w4, b);
                break;
            }
            p++;
        }
    }
}

#define gte_ldv0_hB470(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv1_hB470(r0) __asm__ volatile ("lwc2 $2, 0(%0); lwc2 $3, 4(%0)" : : "r"(r0))
#define gte_ldv2_hB470(r0) __asm__ volatile ("lwc2 $4, 0(%0); lwc2 $5, 4(%0)" : : "r"(r0))
#define gte_rtpt_hB470() __asm__ volatile ("nop; nop; rtpt")
#define gte_stv012c_hB470(r0) __asm__ volatile ("swc2 $0, 0(%0); swc2 $1, 4(%0); swc2 $2, 8(%0); swc2 $3, 12(%0); swc2 $4, 16(%0); swc2 $5, 20(%0)" : : "r"(r0) : "memory")
#define gte_nclip_hB470() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hB470(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg_hB470(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_avsz3_hB470() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hB470(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_hB470(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hB470;
extern u8 *D_1F800014_hB470 asm("D_1F800014");
extern u8 *D_1F80000C_hB470 asm("D_1F80000C");
extern s16 D_801F4288_hB470 asm("D_801F4288");
extern s32 D_800A1204_hB470 asm("D_800A1204");
extern void *D_800A1274_hB470 asm("D_800A1274");
extern s32 D_800A3300_hB470 asm("D_800A3300");
extern void AddPrim_hB470(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_hB470(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hB470(void *) asm("SetTransMatrix");
#define SLOT_hB470(x) __asm__ ("" : "=m"(x))
typedef struct { u8 p[6]; s16 h6; s32 w8; } Fc_hB470;
typedef struct { u8 r, g, b, c; } Cl_hB470;
typedef struct { u32 tag; Cl_hB470 col; s32 x0, x1, x2; } Pk_hB470;
void func_801DB470(u8 *v, s16 n, Fc_hB470 *f, u32 *ot) {
    s32 pad[6];
    u8 buf[0x100];
    s32 otz, flg, x;
    Pk_hB470 *p = (Pk_hB470 *)D_1F800014_hB470;
    s32 i, k = 0, w, t;
    s16 a, b, c;

    SetRotMatrix_hB470(D_800A1274_hB470);
    SetTransMatrix_hB470(D_800A1274_hB470);
    for (i = n; i != 0; i--, f++) {
        w = f->w8;
        a = (s16)w >> 1;
        b = w >> 17;
        c = f->h6;
        if (a < 0) {
            gte_ldv0_hB470(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0_hB470(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1_hB470(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1_hB470(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2_hB470(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2_hB470(v + c);
        }
        gte_rtpt_hB470();
        gte_stv012c_hB470(buf + (k & 0xF8));
        k += 0x20;
        gte_nclip_hB470();
        gte_stopz_hB470(&otz);
        if (otz <= 0) continue;
        gte_stflg_hB470(&flg);
        if (flg < 0) continue;
        gte_avsz3_hB470();
        gte_stotz_hB470(&otz);
        otz >>= D_800A1204_hB470;
        SLOT_hB470(x); /* FAKE: unused stack slot */
        gte_stsxy3_hB470(&p->x0, &p->x1, &p->x2);
        *(u32 *)&p->col = 0x20202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);
            p->tag = (*q & 0xFFFFFF) | 0x4000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    D_1F800014_hB470 = (u8 *)p;
}

#define gte_ldv0_hB6C0(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv1_hB6C0(r0) __asm__ volatile ("lwc2 $2, 0(%0); lwc2 $3, 4(%0)" : : "r"(r0))
#define gte_ldv2_hB6C0(r0) __asm__ volatile ("lwc2 $4, 0(%0); lwc2 $5, 4(%0)" : : "r"(r0))
#define gte_rtpt_hB6C0() __asm__ volatile ("nop; nop; rtpt")
#define gte_stv012c_hB6C0(r0) __asm__ volatile ("swc2 $0, 0(%0); swc2 $1, 4(%0); swc2 $2, 8(%0); swc2 $3, 12(%0); swc2 $4, 16(%0); swc2 $5, 20(%0)" : : "r"(r0) : "memory")
#define gte_nclip_hB6C0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hB6C0(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_hB6C0(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_rtps_hB6C0() __asm__ volatile ("nop; nop; rtps")
#define gte_stv0_hB6C0(r0) __asm__ volatile ("swc2 $0, 0(%0); swc2 $1, 4(%0)" : : "r"(r0) : "memory")
#define gte_stflg_hB6C0(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_avsz3_hB6C0() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hB6C0(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy_hB6C0(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hB6C0;
extern u8 *D_1F800014_hB6C0 asm("D_1F800014");
extern u8 *D_1F80000C_hB6C0 asm("D_1F80000C");
extern s16 D_801F4288_hB6C0 asm("D_801F4288");
extern s32 D_800A1204_hB6C0 asm("D_800A1204");
extern void *D_800A1274_hB6C0 asm("D_800A1274");
extern s32 D_800A3300_hB6C0 asm("D_800A3300");
extern void AddPrim_hB6C0(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_hB6C0(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hB6C0(void *) asm("SetTransMatrix");
#define SLOT_hB6C0(x) __asm__ ("" : "=m"(x))
typedef struct { s16 x, y; } Xy_hB6C0;
typedef struct { u8 p[8]; s32 w8, wC; } Fc_hB6C0;
typedef struct { u8 r, g, b, c; } Cl_hB6C0;
typedef struct { u32 tag; Cl_hB6C0 col; Xy_hB6C0 x0, x1, x2, x3; } Pk_hB6C0;
void func_801DB6C0(u8 *v, s16 n, Fc_hB6C0 *f, u32 *ot) {
    s32 pad[8];
    Xy_hB6C0 sxy[3];
    u8 buf[0x100];
    s32 otz, flg, x;
    Pk_hB6C0 *p = (Pk_hB6C0 *)D_1F800014_hB6C0;
    s32 i, k = 0, w, t;
    u32 w2;
    s16 a, b, c, d;

    SetRotMatrix_hB6C0(D_800A1274_hB6C0);
    SetTransMatrix_hB6C0(D_800A1274_hB6C0);
    for (i = n; i != 0; i--, f++) {
        w = f->w8;
        w2 = f->wC;
        c = w2;
        a = (s16)w >> 1;
        b = w >> 17;
        if (a < 0) {
            gte_ldv0_hB6C0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0_hB6C0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1_hB6C0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1_hB6C0(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2_hB6C0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2_hB6C0(v + c);
        }
        gte_rtpt_hB6C0();
        gte_stv012c_hB6C0(buf + (k & 0xF8));
        d = w2 >> 16;
        gte_nclip_hB6C0();
        gte_stopz_hB6C0(&otz);
        gte_stsxy3c_hB6C0(sxy);
        if (d < 0) {
            t = d + 0x18;
            gte_ldv0_hB6C0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv0_hB6C0(v + d);
        }
        gte_rtps_hB6C0();
        gte_stv0_hB6C0(buf + ((k + 0x18) & 0xF8));
        k += 0x20;
        gte_nclip_hB6C0();
        if (otz <= 0) {
            gte_stopz_hB6C0(&otz);
            if (otz > 0) continue;
        }
        gte_stflg_hB6C0(&flg);
        if (flg < 0) continue;
        gte_avsz3_hB6C0();
        gte_stotz_hB6C0(&otz);
        otz >>= D_800A1204_hB6C0;
        SLOT_hB6C0(x); /* FAKE: unused stack slot */
        *(u32 *)&p->x0 = *(u32 *)&sxy[0];
        *(u32 *)&p->x1 = *(u32 *)&sxy[1];
        *(u32 *)&p->x2 = *(u32 *)&sxy[2];
        gte_stsxy_hB6C0(&p->x3);
        *(u32 *)&p->col = 0x28202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);
            p->tag = (*q & 0xFFFFFF) | 0x5000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    D_1F800014_hB6C0 = (u8 *)p;
}

typedef struct { s16 x, y, z, w; } S4_hB9B0;
typedef struct { s32 x, y, z, w; } V4_hB9B0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hB9B0;
typedef struct { s32 w0; S4_hB9B0 *w4; u8 p[0xC]; u16 h14; } Oj_hB9B0;
typedef struct { s32 w0; Oj_hB9B0 *w4; s32 w8, wC, w10, w14; S4_hB9B0 v18; s16 h20, h22; } El_hB9B0;
typedef struct { u8 p[0xB8]; El_hB9B0 e[1]; } Ob_hB9B0;
extern V4_hB9B0 D_801F3274_hB9B0 asm("D_801F3274");
extern s32 RotMatrixZYX_gte_hB9B0(S4_hB9B0 *, Mt_hB9B0 *) asm("RotMatrixZYX_gte");
extern S4_hB9B0 *D_800A123C_hB9B0 asm("D_800A123C");
extern s32 func_80097854_hB9B0(Ob_hB9B0 *, s32, S4_hB9B0 **, Mt_hB9B0 **) asm("func_80097854");
extern void CompMatrix_hB9B0(Mt_hB9B0 *, Mt_hB9B0 *, Mt_hB9B0 *) asm("CompMatrix");
extern void SetRotMatrix_hB9B0(Mt_hB9B0 *) asm("SetRotMatrix");
extern void SetTransMatrix_hB9B0(Mt_hB9B0 *) asm("SetTransMatrix");
extern void RotTrans_hB9B0(S4_hB9B0 *, V4_hB9B0 *, s32 *) asm("RotTrans");
extern Mt_hB9B0 *D_8007ED6C_hB9B0 asm("D_8007ED6C");
extern void func_801DBBD0_hB9B0(Oj_hB9B0 *, s32) asm("func_801DBBD0");
void func_801DB9B0(Ob_hB9B0 *o, s32 n, s32 f) {
    Mt_hB9B0 m, k;
    V4_hB9B0 v = D_801F3274_hB9B0;
    V4_hB9B0 r;
    S4_hB9B0 *a;
    Mt_hB9B0 *b;
    s32 g;
    s32 i;
    S4_hB9B0 *s, *d, *sv;
    El_hB9B0 *e;
    Oj_hB9B0 *q;
    s32 t, p, i2, q2;

    v.y = 0x1000 / D_801F3274_hB9B0.y;
    q = o->e[n].w4;
    if (q != 0) {
        e = &o->e[n];
        d = D_800A123C_hB9B0;
        i = q->h14;
        sv = s = q->w4;
        RotMatrixZYX_gte_hB9B0(&e->v18, &m);
        func_80097854_hB9B0(o, e->h20, &a, &b);
        m.t[0] = a->x + (e->w8 >> 12);
        m.t[1] = a->y + (e->wC >> 12);
        m.t[2] = a->z + (e->w10 >> 12);
        CompMatrix_hB9B0(b, &m, &k);
        SetRotMatrix_hB9B0(&k);
        SetTransMatrix_hB9B0(&k);
        while (--i != -1) {
            RotTrans_hB9B0(s, &r, &g);
t = r.y * v.y;
p = t * v.x >> 12;
d->x = p + r.x;
q2 = t * v.z >> 12;
d->z = r.z + q2;
d->y = 0;
            s++;
            d++;
        }
        q->w4 = D_800A123C_hB9B0;
        SetRotMatrix_hB9B0(D_8007ED6C_hB9B0);
        SetTransMatrix_hB9B0(D_8007ED6C_hB9B0);
        func_801DBBD0_hB9B0(q, f);
        q->w4 = sv;
    }
}

typedef struct { u16 h0, h2; s32 w4; } Pk_hBBD0;
typedef struct { s32 *w0; s32 w4; u8 p[0x12]; u16 h1A; u8 p1[0xA]; s16 h26; } Pt_hBBD0;
extern s32 D_801F4288_hBBD0 asm("D_801F4288");
extern void func_801DBCB4_hBBD0(s32, s32, s32, s32) asm("func_801DBCB4");
extern void func_801DBEE4_hBBD0(s32, s32, s32, s32) asm("func_801DBEE4");
void func_801DBBD0(Pt_hBBD0 *a, s32 b) {
    Pk_hBBD0 *s;
    s32 n, t;
    s32 unused[2];

    if (a->h1A == 0) {
        s = (Pk_hBBD0 *)a->w0;
        t = a->w4;
        D_801F4288_hBBD0 = a->h26;
        n = *(s32 *)s;
        s = (Pk_hBBD0 *)((s32 *)s + 1);
        while (n != 0) {
            switch (s->h0) {
            case 0x34:
                func_801DBCB4_hBBD0(t, s->h2, s->w4, b);
                break;
            case 0x3C:
                func_801DBEE4_hBBD0(t, s->h2, s->w4, b);
                break;
            }
            s++;
            n--;
        }
    }
}

#define gte_ldv3_hBCB4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hBCB4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hBCB4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hBCB4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hBCB4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_f3_hBCB4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 12(%0); swc2 $14, 16(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hBCB4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hBCB4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hBCB4;
extern u8 *D_1F800014_hBCB4 asm("D_1F800014");
extern u8 *D_1F80000C_hBCB4 asm("D_1F80000C");
extern s16 D_801F4288_hBCB4 asm("D_801F4288");
extern s32 D_800A1204_hBCB4 asm("D_800A1204");
extern void *D_800A1274_hBCB4 asm("D_800A1274");
extern s32 D_800A3300_hBCB4 asm("D_800A3300");
extern void AddPrim_hBCB4(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_hBCB4(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hBCB4(void *) asm("SetTransMatrix");
#define SLOT_hBCB4(x) __asm__ ("" : "=m"(x))
typedef struct { u8 p[0x16]; u16 v0, v1, v2; } Fc_hBCB4;
typedef struct { u8 p[3]; u8 len, r, g, b, code; s32 x0, x1, x2; } Pk_hBCB4;
void func_801DBCB4(Sv_hBCB4 *v, u16 n, Fc_hBCB4 *f, s32 *ot) {
    Sv_hBCB4 a[3];
    s32 pad[12];
    s32 flg, otz, x;
    s32 i;
    Pk_hBCB4 *p;
    s16 d = D_801F4288_hBCB4;

    if (D_1F800014_hBCB4 + n * 0x20 > D_1F80000C_hBCB4) return;
    p = (Pk_hBCB4 *)D_1F800014_hBCB4;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->v1];
        a[1] = v[f->v2];
        a[2] = v[f->v0];
        gte_ldv3_hBCB4(&a[0], &a[1], &a[2]);
        gte_rtpt_hBCB4();
        gte_stflg_hBCB4(&flg);
        gte_nclip_hBCB4();
        gte_stopz_hBCB4(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_f3_hBCB4(p);
        gte_avsz3_hBCB4();
        gte_stotz_hBCB4(&otz);
        otz >>= D_800A1204_hBCB4;
        SLOT_hBCB4(x); /* FAKE: unused stack slot */
        p->len = 4;
        p->code = 0x20;
        p->r = 0x20;
        p->g = 0x20;
        p->b = 0x20;
        AddPrim_hBCB4(&ot[otz] + d, p);
        p++;
    }
    D_1F800014_hBCB4 = (u8 *)p;
}

#define gte_ldv3_hBEE4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hBEE4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hBEE4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hBEE4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hBEE4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_f3_hBEE4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 12(%0); swc2 $14, 16(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hBEE4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hBEE4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_hBEE4(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_hBEE4() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_hBEE4(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hBEE4;
extern u8 *D_1F800014_hBEE4 asm("D_1F800014");
extern u8 *D_1F80000C_hBEE4 asm("D_1F80000C");
extern s16 D_801F4288_hBEE4 asm("D_801F4288");
extern s32 D_800A1204_hBEE4 asm("D_800A1204");
extern void *D_800A1274_hBEE4 asm("D_800A1274");
extern s32 D_800A3300_hBEE4 asm("D_800A3300");
extern void AddPrim_hBEE4(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_hBEE4(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hBEE4(void *) asm("SetTransMatrix");
#define SLOT_hBEE4(x) __asm__ ("" : "=m"(x))
typedef struct { u8 p[0x1C]; u16 v0, v1, v2, v3; } Fc_hBEE4;
typedef struct { u8 p[3]; u8 len, r, g, b, code; s32 x0, x1, x2, x3; } Pk_hBEE4;
void func_801DBEE4(Sv_hBEE4 *v, u16 n, Fc_hBEE4 *f, s32 *ot) {
    Sv_hBEE4 a[4];
    s32 pad[12];
    s32 flg, otz, x;
    s32 i;
    Pk_hBEE4 *p;
    s16 d = D_801F4288_hBEE4;

    if (D_1F800014_hBEE4 + n * 0x24 > D_1F80000C_hBEE4) return;
    p = (Pk_hBEE4 *)D_1F800014_hBEE4;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->v0];
        a[1] = v[f->v1];
        a[2] = v[f->v2];
        a[3] = v[f->v3];
        gte_ldv3_hBEE4(&a[0], &a[1], &a[2]);
        gte_rtpt_hBEE4();
        gte_stflg_hBEE4(&flg);
        gte_nclip_hBEE4();
        gte_stopz_hBEE4(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_f3_hBEE4(p);
        gte_avsz3_hBEE4();
        gte_stotz_hBEE4(&otz);
        otz >>= D_800A1204_hBEE4;
        SLOT_hBEE4(x); /* FAKE: unused stack slot */
        gte_ldv0_hBEE4(&a[3]);
        gte_rtps_hBEE4();
        gte_stsxy_hBEE4(&p->x3);
        p->len = 5;
        p->code = 0x28;
        p->r = 0x20;
        p->g = 0x20;
        p->b = 0x20;
        AddPrim_hBEE4(&ot[otz] + d, p);
        p++;
    }
    D_1F800014_hBEE4 = (u8 *)p;
}

extern s32 D_801F42C8_b22 asm("D_801F42C8");

s32 *func_801DC170(void) {
    return &D_801F42C8_b22;
}

extern u8 D_8006EBC8_hmC17C[] asm("D_8006EBC8"); extern s32 D_801F4100_hmC17C[] asm("D_801F4100"); extern s32 D_801F42BC_hmC17C asm("D_801F42BC"); extern s32 D_801F4290_hmC17C asm("D_801F4290"); extern s32 D_801F4308_hmC17C[8] asm("D_801F4308");
void func_801D958C_hmC17C(s32) asm("func_801D958C"); void func_8004582C_hmC17C(s32) asm("func_8004582C"); s32 func_801D8E54_hmC17C(s32) asm("func_801D8E54"); s32 func_80044924_hmC17C(s32) asm("func_80044924"); void func_8003DB78_hmC17C(char *) asm("func_8003DB78"); s32 func_8003D8F4_hmC17C(s32, s32, s32) asm("func_8003D8F4"); void func_80046698_hmC17C(s32 *, s32) asm("func_80046698");
void func_801DC17C(void) { s32 a, b; func_801D958C_hmC17C(0); func_8004582C_hmC17C(9); a = func_801D8E54_hmC17C(D_8006EBC8_hmC17C[D_801F4100_hmC17C[5] + 0x2DE4]); b = func_80044924_hmC17C(8); func_8003DB78_hmC17C("WAA DATA"); D_801F4100_hmC17C[0x60] = func_8003D8F4_hmC17C(b, 1, 6); D_801F42BC_hmC17C = 0x12C00; func_8003DB78_hmC17C("MODEL PACK"); D_801F4290_hmC17C = func_8003D8F4_hmC17C(D_801F42BC_hmC17C, 0, 6); D_801F4308_hmC17C[0] = 8; D_801F4308_hmC17C[1] = D_801F4100_hmC17C[0x60]; D_801F4308_hmC17C[2] = a + 0x40; D_801F4308_hmC17C[3] = D_801F4290_hmC17C; D_801F4308_hmC17C[5] = 0; func_80046698_hmC17C(D_801F4308_hmC17C, 0); }

s32 func_8003B610_b23(s32) asm("func_8003B610");
s32 func_80041F0C_b23(s32, s32) asm("func_80041F0C");

void func_801DC270(void) {
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x313064));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x323064));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x657A616B));
    func_8003B610_b23(func_80041F0C_b23(0xA, 0x656B6179));
}

typedef struct { s16 x, y, w, h; } Rc_hC2E8;
typedef struct { s16 x, y, z, w; } Sv_hC2E8;
typedef struct { u8 p[0x1A]; s16 h1A; } Mt_hC2E8;
typedef struct { u8 p[0xAC]; s16 hAC; u8 p1[0xE]; Mt_hC2E8 *wBC; } Ob_hC2E8;
typedef struct { u8 b0; u8 p[0x1B]; } It_hC2E8;
typedef struct { u8 p[0x14]; s32 w14; u8 p1[0x34]; s32 w4C; s32 w50; u8 p2[0x128]; s32 w17C; It_hC2E8 *w180; } Gt_hC2E8;
typedef struct { u8 p[0x16]; s16 h16; u8 p1[8]; u16 h20; u8 p2[0x8E]; s32 wB0; u8 p3[4]; s16 hB8; u8 p4[0x12]; } Ch_hC2E8;
typedef struct { Ch_hC2E8 c[41]; u8 p0[0x20D0 - 41 * 0xCC]; u16 h20D0[3]; u8 p[0x2DE4 - 0x20D6]; u8 b2DE4[3]; } Gs_hC2E8;
typedef struct { Ob_hC2E8 *w0; u8 p[0x10]; s32 w14; } Tk_hC2E8;
extern s32 func_80044EE0_hC2E8(s32) asm("func_80044EE0");
extern void ResetGraph_hC2E8(s32) asm("ResetGraph");
extern void func_8003CCB0_hC2E8(void) asm("func_8003CCB0");
extern s32 func_801D8E10_hC2E8(s32) asm("func_801D8E10");
extern s32 func_801D8E54_hC2E8(s32) asm("func_801D8E54");
extern s32 func_8004582C_hC2E8(s32) asm("func_8004582C");
extern void func_8003D504_hC2E8(void *) asm("func_8003D504");
extern void func_8003332C_hC2E8(s32, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
extern s32 strtoul_hC2E8(u8 *, s32 *, s32) asm("strtoul");
extern void MoveImage2_hC2E8(Rc_hC2E8 *, s32, s32) asm("MoveImage2");
extern void func_800DC7EC_hC2E8(s32, s32, s32, s32, s32) asm("func_800DC7EC");
extern void func_8003D370_hC2E8(s32 *, s32) asm("func_8003D370");
extern void func_8003B13C_hC2E8(s32, s32) asm("func_8003B13C");
extern s32 func_80044924_hC2E8(s32) asm("func_80044924");
extern void func_8003DB78_hC2E8(char *) asm("func_8003DB78");
extern void *func_8003D8F4_hC2E8(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hC2E8(s32, void *, s32) asm("func_80045F14");
extern void func_80041AEC_hC2E8(void *) asm("func_80041AEC");
extern void func_80042004_hC2E8(void *) asm("func_80042004");
extern void func_80041FD4_hC2E8(void *) asm("func_80041FD4");
extern void *memcpy_hC2E8(void *, void *, u32) asm("memcpy");
extern void func_80094C38_hC2E8(s32) asm("func_80094C38");
extern Ob_hC2E8 *func_800954BC_hC2E8(s32, s32) asm("func_800954BC");
extern void func_800961E4_hC2E8(Ob_hC2E8 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_hC2E8(Ob_hC2E8 *, s32, s32) asm("func_80096238");
extern void func_80096354_hC2E8(Ob_hC2E8 *, s16) asm("func_80096354");
extern void func_80096120_hC2E8(Ob_hC2E8 *) asm("func_80096120");
extern void func_800961A4_hC2E8(Ob_hC2E8 *, s32) asm("func_800961A4");
extern void func_80096190_hC2E8(Ob_hC2E8 *, s32) asm("func_80096190");
extern void func_8009635C_hC2E8(Ob_hC2E8 *, s32, s32) asm("func_8009635C");
extern void func_80096888_hC2E8(Ob_hC2E8 *) asm("func_80096888");
extern void func_80094140_hC2E8(Ob_hC2E8 *) asm("func_80094140");
extern void func_80094318_hC2E8(Ob_hC2E8 *) asm("func_80094318");
extern void func_80099100_hC2E8(Ob_hC2E8 *, void *, s32) asm("func_80099100");
extern void func_800992F8_hC2E8(Ob_hC2E8 *, s32) asm("func_800992F8");
extern void func_8008F0AC_hC2E8(Mt_hC2E8 *, s32, s32) asm("func_8008F0AC");
extern void func_8008F378_hC2E8(Mt_hC2E8 *, s32, s32) asm("func_8008F378");
extern void VectorNormalSS_hC2E8(Sv_hC2E8 *, Sv_hC2E8 *) asm("VectorNormalSS");
extern u8 *strtok_hC2E8(u8 *, char *) asm("strtok");
extern void func_801D85A8_hC2E8(void) asm("func_801D85A8");
extern void func_80020478_hC2E8(void) asm("func_80020478");
extern void func_80029D70_hC2E8(s32) asm("func_80029D70");
extern void func_8003F884_hC2E8(void *, s32) asm("func_8003F884");
extern void func_80030904_hC2E8(void *) asm("func_80030904");
extern s32 *func_801DC170_hC2E8(void) asm("func_801DC170");
extern s32 func_80041F0C_hC2E8(s32, s32) asm("func_80041F0C");
extern void func_8003B610_hC2E8(s32) asm("func_8003B610");
extern void func_8009594C_hC2E8(Ob_hC2E8 *, s32 *) asm("func_8009594C");
extern void func_8008EF98_hC2E8(Mt_hC2E8 *, s32 *) asm("func_8008EF98");
extern void func_8003CB78_hC2E8(s32, s32) asm("func_8003CB78");
extern void ClearOTagR_hC2E8(u8 *, s32) asm("ClearOTagR");
extern void func_800962C4_hC2E8(Ob_hC2E8 *, s32, s32) asm("func_800962C4");
extern void func_800962E0_hC2E8(Ob_hC2E8 *, s32, s32) asm("func_800962E0");
extern void func_801D39C0_hC2E8(void) asm("func_801D39C0");
extern Gs_hC2E8 D_8006EBC8_hC2E8 asm("D_8006EBC8");
extern Gt_hC2E8 D_801F4100_hC2E8 asm("D_801F4100");
extern s32 *D_801F4290_hC2E8 asm("D_801F4290");
extern Ob_hC2E8 *D_801F4298_hC2E8 asm("D_801F4298");
extern s32 *D_801F42C0_hC2E8 asm("D_801F42C0");
extern u32 *D_801F42B8_hC2E8 asm("D_801F42B8");
extern s32 D_801F3288_hC2E8 asm("D_801F3288");
extern s32 D_801F328C_hC2E8 asm("D_801F328C");
extern s32 D_801F3290_hC2E8 asm("D_801F3290");
extern s32 D_801F3294_hC2E8 asm("D_801F3294");
extern s32 D_801F3298_hC2E8 asm("D_801F3298");
extern s32 D_801F329C_hC2E8 asm("D_801F329C");
extern s32 D_801F40D4_hC2E8 asm("D_801F40D4");
extern s32 D_801F42A0_hC2E8 asm("D_801F42A0");
extern s32 D_801F42A4_hC2E8 asm("D_801F42A4");
extern s32 D_801F42B0_hC2E8 asm("D_801F42B0");
extern s32 D_801F42B4_hC2E8 asm("D_801F42B4");
extern s32 D_801F42F8_hC2E8 asm("D_801F42F8");
extern s32 D_8006B1FC_hC2E8 asm("D_8006B1FC");
extern s32 D_800A1258_hC2E8 asm("D_800A1258");
extern Sv_hC2E8 D_800A1210_hC2E8 asm("D_800A1210");
extern Sv_hC2E8 D_801F42A8_hC2E8 asm("D_801F42A8");
extern Tk_hC2E8 D_801F42C8_hC2E8 asm("D_801F42C8");
extern u8 *D_801F4328_hC2E8[] asm("D_801F4328");
extern u8 D_8007EEF8_hC2E8[] asm("D_8007EEF8");
void func_801DC2E8(void) {
    s32 pad[2];
    s32 sa;
    s32 sb;
    s32 sc;
    s32 txt;
    u8 *clut;
    u8 *end;
    s32 mdl;
    s32 tim;
    s32 sx;
    s32 kind;
    s32 nn;
    s32 n;
    s32 m;
    s32 size;
    s32 i;
    u8 *anim;
    void *p;
    u8 *s;

    func_80044EE0_hC2E8(0);
    ResetGraph_hC2E8(1);
    func_8003CCB0_hC2E8();
    nn = func_801D8E10_hC2E8(D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]);
    func_8004582C_hC2E8(9);
    kind = D_801F4100_hC2E8.w180[D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].h20].b0 & 0xF;
    func_8003D504_hC2E8(D_801F4100_hC2E8.w180);
    txt = D_801F4290_hC2E8[1];
    clut = (u8 *)D_801F4290_hC2E8[2];
    end = (u8 *)D_801F4290_hC2E8[3];
    mdl = D_801F4290_hC2E8[4];
    tim = D_801F4290_hC2E8[5];
    txt += (s32)D_801F4290_hC2E8;
    clut += (s32)D_801F4290_hC2E8;
    end += (s32)D_801F4290_hC2E8;
    mdl += (s32)D_801F4290_hC2E8;
    tim += (s32)D_801F4290_hC2E8;
    func_8003332C_hC2E8(D_801F4290_hC2E8[6] + (s32)D_801F4290_hC2E8, 1, 0x240, 0, 1, 0, 0x1C3);
    D_801F328C_hC2E8 = strtoul_hC2E8(end, &D_801F4100_hC2E8.w17C, 0);
    {
        Rc_hC2E8 r = {0x240, 0, 0x40, 0x100};

        MoveImage2_hC2E8(&r, 0x280, 0);
        func_800DC7EC_hC2E8(tim, 0, 0x1C4, 0x2C0, 0);
        r.x = 0x2E0;
        r.y = 0;
        r.w = 0x10;
        r.h = 0x20;
        MoveImage2_hC2E8(&r, clut[0] + 0x280, clut[1]);
        r.x = 0x2F0;
        r.y = 0;
        r.w = 0x10;
        r.h = 0x20;
        MoveImage2_hC2E8(&r, clut[2] + 0x280, clut[3]);
    }
    func_8003D370_hC2E8(D_801F4290_hC2E8, 0xA000);
    func_8003B13C_hC2E8(0x700, 0);
    size = func_80044924_hC2E8(0xC1);
    func_8003DB78_hC2E8("ELEM RESOURCE");
    D_801F42C0_hC2E8 = func_8003D8F4_hC2E8(size, 0, 6);
    func_80045F14_hC2E8(0xC1, D_801F42C0_hC2E8, 0);
    func_80044EE0_hC2E8(0);
    func_80041AEC_hC2E8(D_801F42C0_hC2E8);
    func_80042004_hC2E8(D_801F42C0_hC2E8);
    func_80041FD4_hC2E8(D_801F42C0_hC2E8);
    func_8004582C_hC2E8(0xE);
    m = nn * 3 + 4;
    size = func_80044924_hC2E8(m);
    func_8003DB78_hC2E8("WEP PACK");
    D_801F42B8_hC2E8 = func_8003D8F4_hC2E8(size, 1, 6);
    func_80045F14_hC2E8(m, D_801F42B8_hC2E8, 0);
    func_80044EE0_hC2E8(0);
    sx = D_801F42B8_hC2E8[kind * 2 + 1];
    anim = (u8 *)D_801F42B8_hC2E8[kind * 2 + 2];
    sx += (s32)D_801F42B8_hC2E8;
    anim += (s32)D_801F42B8_hC2E8;
    func_800DC7EC_hC2E8(sx, 0x300, 0xFF, 0x2C0, 0);
    if ((kind + 1) * 2 >= D_801F42B8_hC2E8[0]) {
        n = size - D_801F42B8_hC2E8[kind * 2 + 2];
    } else {
        n = D_801F42B8_hC2E8[kind * 2 + 3] - D_801F42B8_hC2E8[kind * 2 + 2];
    }
    func_8003DB78_hC2E8("WEP KMD DATA");
    p = func_8003D8F4_hC2E8(0x1400, 0, 6);
    memcpy_hC2E8(p, anim, n);
    func_8003D504_hC2E8(D_801F42B8_hC2E8);
    D_801F42B8_hC2E8 = p;
    anim = p;
    func_80094C38_hC2E8(mdl);
    D_801F4298_hC2E8 = func_800954BC_hC2E8(mdl, 0);
    func_800961E4_hC2E8(D_801F4298_hC2E8, 1, 0, 0x240, 0);
    func_80096238_hC2E8(D_801F4298_hC2E8, 0, 0x1C3);
    func_80096354_hC2E8(D_801F4298_hC2E8, 0x40);
    func_80096120_hC2E8(D_801F4298_hC2E8);
    func_800961A4_hC2E8(D_801F4298_hC2E8, 0x200);
    if (kind == 5) {
        func_80096190_hC2E8(D_801F4298_hC2E8, 0x1000);
    }
    if ((D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].wB0 & 0x39) || D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].hB8 < D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].h16 / 8) {
        func_8009635C_hC2E8(D_801F4298_hC2E8, 3, 0);
    } else {
        func_8009635C_hC2E8(D_801F4298_hC2E8, 0, 0);
    }
    func_80096888_hC2E8(D_801F4298_hC2E8);
    func_80094140_hC2E8(D_801F4298_hC2E8);
    func_80094318_hC2E8(D_801F4298_hC2E8);
    func_80099100_hC2E8(D_801F4298_hC2E8, anim, 0);
    if (func_801D8E54_hC2E8(D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]) == 0x32) {
        func_80099100_hC2E8(D_801F4298_hC2E8, anim, 1);
    }
    func_800992F8_hC2E8(D_801F4298_hC2E8, 0);
    D_801F4298_hC2E8->wBC->h1A = 0;
    func_8008F0AC_hC2E8(D_801F4298_hC2E8->wBC, 0x140, -0x100);
    func_8008F378_hC2E8(D_801F4298_hC2E8->wBC, 0x300, 0xFF);
    if (D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14] == 0x19 || D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14] == 0x16 || D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14] == 0xB || D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14] == 0x25) {
        D_801F4298_hC2E8->wBC->h1A = 1;
    }
    D_800A1210_hC2E8.x = 1000;
    D_800A1210_hC2E8.y = -700;
    D_800A1210_hC2E8.z = 300;
    VectorNormalSS_hC2E8(&D_800A1210_hC2E8, &D_800A1210_hC2E8);
    s = strtok_hC2E8((u8 *)txt, "\n");
    D_801F329C_hC2E8 = 0;
    for (; s != 0; s = strtok_hC2E8(0, "\n")) {
        if (end < s) {
            break;
        }
        D_801F4328_hC2E8[D_801F329C_hC2E8] = s;
        D_801F329C_hC2E8++;
        if (D_801F329C_hC2E8 >= 7) {
            break;
        }
    }
    D_800A1258_hC2E8 = 0;
    func_801D85A8_hC2E8();
    D_801F40D4_hC2E8 = 0x80;
    D_801F3290_hC2E8 = 1;
    D_801F42A0_hC2E8 = 0;
    D_801F42A4_hC2E8 = 0;
    D_801F3288_hC2E8 = 2000;
    D_801F42B0_hC2E8 = 0;
    D_801F42B4_hC2E8 = 1;
    D_801F4298_hC2E8->hAC = 0xCCC;
    D_801F42A8_hC2E8.x = 0;
    D_801F42A8_hC2E8.y = 0;
    D_801F42A8_hC2E8.z = 0;
    D_801F4100_hC2E8.w4C = 0;
    D_801F4100_hC2E8.w50 = 0;
    func_80020478_hC2E8();
    func_80029D70_hC2E8(1);
    D_801F42F8_hC2E8 = D_8006B1FC_hC2E8;
    func_8003F884_hC2E8(&D_801F42C8_hC2E8, 0x30);
    D_801F42C8_hC2E8.w0 = D_801F4298_hC2E8;
    D_801F42C8_hC2E8.w14 &= ~0x80;
    func_80030904_hC2E8(func_801DC170_hC2E8);
    if (!(D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].wB0 & 1)) {
        func_8003B610_hC2E8(func_80041F0C_hC2E8(0xA, 0x313064));
        func_8003B610_hC2E8(func_80041F0C_hC2E8(0xA, 0x323064));
    }
    if (!(D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].wB0 & 0x20)) {
        func_8003B610_hC2E8(func_80041F0C_hC2E8(0xA, 0x657A616B));
    }
    if (!(D_8006EBC8_hC2E8.c[D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14]].wB0 & 8)) {
        func_8003B610_hC2E8(func_80041F0C_hC2E8(0xA, 0x656B6179));
    }
    func_8009594C_hC2E8(D_801F4298_hC2E8, &sa);
    func_8008EF98_hC2E8(D_801F4298_hC2E8->wBC, &sb);
    func_8008EF98_hC2E8(D_801F4298_hC2E8->wBC, &sc);
    func_8003CB78_hC2E8(0x9C40, 1);
    ClearOTagR_hC2E8(D_8007EEF8_hC2E8, 0x1008);
    ClearOTagR_hC2E8(D_8007EEF8_hC2E8 + 0x4090, 0x1008);
    D_801F3294_hC2E8 = 1;
    D_801F3298_hC2E8 = 0;
    if (D_801F3288_hC2E8 < D_801F328C_hC2E8) {
        D_801F3288_hC2E8 = D_801F328C_hC2E8;
    }
    if (D_801F3288_hC2E8 > 0x960) {
        D_801F3288_hC2E8 = 0x960;
    }
    if (D_8006EBC8_hC2E8.b2DE4[D_801F4100_hC2E8.w14] == 0x29) {
        func_800962C4_hC2E8(D_801F4298_hC2E8, 3, 1);
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8_hC2E8.h20D0[i] == 0xC1) {
                func_800962E0_hC2E8(D_801F4298_hC2E8, 3, 1);
            }
        }
    }
    func_801D39C0_hC2E8();
}

typedef struct { s16 vx, vy, vz, pad; } Sv_hCC20;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_hCC20;
typedef struct { u8 p[0x2C]; u8 b2C, b2D, b2E; } Ob_hCC20;
typedef struct { u8 p[0x14]; s32 w14; } Mu_hCC20;
typedef struct { u8 p[0x20]; u16 h20, h22, h24[3]; u8 q[0xA2]; } Pc_hCC20;
typedef struct { Pc_hCC20 pc[0x39]; u8 q[0x78]; u8 b2DE4[8]; } Gm_hCC20;
typedef struct { u8 r, g, b, c; } Cv_hCC20;
typedef struct { s32 v[4]; } Vc_hCC20;
extern void func_801D6F90_hCC20(s32, s32, s32, s32, s32) asm("func_801D6F90");
extern s32 func_801D9620_hCC20(void) asm("func_801D9620");
extern s32 func_80022238_hCC20(s32, s32) asm("func_80022238");
extern void func_801D68BC_hCC20(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D5C04_hCC20(s32, s32, s32, s32) asm("func_801D5C04");
extern s32 func_801D6860_hCC20(s32, s32) asm("func_801D6860");
extern void func_801D57C4_hCC20(s32, s32, s32, s32) asm("func_801D57C4");
extern void RotMatrix_hCC20(Sv_hCC20 *, Mx_hCC20 *) asm("RotMatrix");
extern void CompMatrix_hCC20(Mx_hCC20 *, Mx_hCC20 *, Mx_hCC20 *) asm("CompMatrix");
extern s32 func_80025044_hCC20(s32) asm("func_80025044");
extern s32 func_80025114_hCC20(s32) asm("func_80025114");
extern void func_80096354_hCC20(Ob_hCC20 *, s16) asm("func_80096354");
extern void func_80096888_hCC20(Ob_hCC20 *) asm("func_80096888");
extern s32 rand_hCC20(void) asm("rand");
extern void func_801D79D0_hCC20(s32, s32, s32, s32) asm("func_801D79D0");
extern void func_80098694_hCC20(s32, s32) asm("func_80098694");
extern void func_800961E4_hCC20(Ob_hCC20 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_801DB088_hCC20(Ob_hCC20 *, s32) asm("func_801DB088");
extern void func_80098720_hCC20(void) asm("func_80098720");
extern Mu_hCC20 D_801F4100_hCC20 asm("D_801F4100");
extern s32 D_801F4000_hCC20 asm("D_801F4000");
extern s32 D_8007EE0C_hCC20 asm("D_8007EE0C");
extern s32 D_801F42B4_hCC20 asm("D_801F42B4");
extern s32 D_801F4328_hCC20[] asm("D_801F4328");
extern Gm_hCC20 D_8006EBC8_hCC20 asm("D_8006EBC8");
extern s32 D_801F3290_hCC20 asm("D_801F3290");
extern s32 D_801F42A0_hCC20 asm("D_801F42A0");
extern s32 D_801F42A4_hCC20 asm("D_801F42A4");
extern Sv_hCC20 D_801F42A8_hCC20 asm("D_801F42A8");
extern Mx_hCC20 *D_8007ED6C_hCC20 asm("D_8007ED6C");
extern s32 D_801F3288_hCC20 asm("D_801F3288");
extern Sv_hCC20 D_800A1218_hCC20 asm("D_800A1218");
extern Mx_hCC20 *D_800A1274_hCC20 asm("D_800A1274");
extern Ob_hCC20 *D_801F4298_hCC20 asm("D_801F4298");
extern s16 D_1F800010_hCC20 asm("D_1F800010");
extern s32 D_801F3294_hCC20 asm("D_801F3294");
extern s32 D_801F32A4_hCC20 asm("D_801F32A4");
extern s32 D_801F32A0_hCC20 asm("D_801F32A0");
extern s32 D_801F3FFC_hCC20 asm("D_801F3FFC");
extern s32 D_800A123C_hCC20 asm("D_800A123C");
/* Draw the status page of one character. */
void func_801DCC20(void) {
    s32 x = 0x2A;
    s32 xs[2] = { x, 0xFD };
    s32 ys[6] = { 0x2A, 0xB4, 0xE4, 0x114, 0x12C, 0x144 };
    Sv_hCC20 r;
    Mx_hCC20 m1, m2;
    s32 i, y, dy;
    s32 *p;

    func_801D6F90_hCC20(0x2A, 0x2A, D_801F4100_hCC20.w14, 1, D_8007EE0C_hCC20 + 0x14);
    if (func_801D9620_hCC20() == -1) {
        func_801D68BC_hCC20(0xE1, 0x172, D_801F4000_hCC20, func_80022238_hCC20(0, 4) + 0x7C, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        func_801D68BC_hCC20(0x1C9, 0x172, D_801F4000_hCC20, func_80022238_hCC20(0, 5) + 0x7C, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
    }
    if (D_801F42B4_hCC20) {
        func_801D68BC_hCC20(0x2A, 0xB4, D_801F4000_hCC20, 0x3F, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        for (i = 0, y = 0xB4, p = D_801F4328_hCC20; i < 7; p++, y += 0x18, i++) {
            func_801D5C04_hCC20(*p, x + 0xC, y + 0x10, 0x808080);
        }
    } else {
        func_801D68BC_hCC20(xs[0], ys[1], D_801F4000_hCC20, 0x31, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        func_801D68BC_hCC20(xs[0], ys[2], D_801F4000_hCC20, 0x32, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        func_801D68BC_hCC20(xs[0], ys[3], D_801F4000_hCC20, 0x6F, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        func_801D57C4_hCC20(func_801D6860_hCC20(0, D_8006EBC8_hCC20.pc[D_8006EBC8_hCC20.b2DE4[D_801F4100_hCC20.w14]].h20), xs[0] + 0x28, ys[1] + 0x10, 0x808080);
        func_801D57C4_hCC20(func_801D6860_hCC20(0, D_8006EBC8_hCC20.pc[D_8006EBC8_hCC20.b2DE4[D_801F4100_hCC20.w14]].h22), xs[0] + 0x28, ys[2] + 0x10, 0x808080);
        for (i = 0; i < 3; i++) {
            dy = i * 24 + 0x10;
            func_801D57C4_hCC20(func_801D6860_hCC20(0, D_8006EBC8_hCC20.pc[D_8006EBC8_hCC20.b2DE4[D_801F4100_hCC20.w14]].h24[i]), xs[0] + 0x28, ys[3] + dy, 0x808080);
        }
    }
    if (D_801F3290_hCC20 == 0) {
        func_801D68BC_hCC20(0x1D6, 0x32, D_801F4000_hCC20, 1, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        func_801D68BC_hCC20(0x1BE, 0x4A, D_801F4000_hCC20, func_80022238_hCC20(0, 6) + 0xB2, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
        func_801D68BC_hCC20(0x1BE, 0x53, D_801F4000_hCC20, func_80022238_hCC20(0, 7) + 0xB2, D_8007EE0C_hCC20 + 0x14, 0, 0x808080);
    }
    r.vx = 0;
    r.vy = -(D_801F42A0_hCC20 & 0xFFF);
    r.vz = 0;
    RotMatrix_hCC20(&r, &m1);
    r.vx = -(D_801F42A4_hCC20 & 0xFFF);
    r.vy = 0;
    r.vz = 0;
    RotMatrix_hCC20(&r, &m2);
    CompMatrix_hCC20(&m2, &m1, D_8007ED6C_hCC20);
    D_8007ED6C_hCC20->t[0] = D_801F42A8_hCC20.vx + 0x64;
    D_8007ED6C_hCC20->t[1] = D_801F42A8_hCC20.vy + 0x1F4;
    D_8007ED6C_hCC20->t[2] = D_801F3288_hCC20;
    D_800A1218_hCC20.vx = (func_80025044_hCC20(D_801F42A0_hCC20) * D_801F3288_hCC20) >> 12;
    D_800A1218_hCC20.vy = (func_80025114_hCC20(D_801F42A0_hCC20) * D_801F3288_hCC20) >> 12;
    D_800A1218_hCC20.vz = 0;
    D_800A1274_hCC20 = D_8007ED6C_hCC20;
    func_80096354_hCC20(D_801F4298_hCC20, D_1F800010_hCC20 * 64);
    if (D_801F3294_hCC20) {
        func_80096888_hCC20(D_801F4298_hCC20);
    }
    if (D_801F32A4_hCC20 == 0) {
        if (D_801F32A0_hCC20 == 0) {
            D_801F32A4_hCC20 = 1;
            D_801F32A0_hCC20 = 4;
        }
    } else if (D_801F32A0_hCC20 == 0) {
        D_801F32A4_hCC20 = 0;
        D_801F32A0_hCC20 = rand_hCC20() % 20 + 40;
    }
    D_801F32A0_hCC20--;
    func_801D79D0_hCC20(0, D_8007EE0C_hCC20 + 0x14, 6, 0);
    {
        Cv_hCC20 c = { 0x80, 0x80, 0x80 };
        Vc_hCC20 v = { { -1000, -500, 600 } };
        u8 pad[8]; /* FAKE: unused, fills the stack space the original has */

        D_800A123C_hCC20 = D_801F3FFC_hCC20;
        func_80098694_hCC20(0x320, 1);
    }
    if (D_801F32A4_hCC20 == 0) {
        func_800961E4_hCC20(D_801F4298_hCC20, 1, 0, 0x240, 0);
    } else {
        func_800961E4_hCC20(D_801F4298_hCC20, 1, 0, 0x280, 0);
    }
    D_801F4298_hCC20->b2C = 0x80;
    D_801F4298_hCC20->b2D = 0x80;
    D_801F4298_hCC20->b2E = 0x80;
    func_801DB088_hCC20(D_801F4298_hCC20, D_8007EE0C_hCC20);
    func_80098720_hCC20();
}

typedef struct { u8 p[0x16]; s16 h16; u8 q[0x98]; s32 wB0; s32 pB4; s16 hB8; u8 r[0x12]; } Pc_hD30C;
typedef struct { Pc_hD30C pc[0x39]; u8 q[0x78]; u8 b2DE4[8]; } Sv_hD30C;
typedef struct { u8 p[0x14]; s32 w14; u8 q[0x34]; s32 w4C, w50; u8 r[0x10]; s32 w64; } Mu_hD30C;
typedef struct { s16 x, y; } Ps_hD30C;
typedef struct { u16 h0, h2; } Pw_hD30C;
extern s32 D_801F429C_hD30C asm("D_801F429C");
extern void func_801DCC20_hD30C(void) asm("func_801DCC20");
extern Mu_hD30C D_801F4100_hD30C asm("D_801F4100");
extern s32 D_801F3290_hD30C asm("D_801F3290");
extern s32 D_801F42A0_hD30C asm("D_801F42A0");
extern u16 D_8007E9E8_hD30C asm("D_8007E9E8");
extern u16 D_8007E9EA_hD30C asm("D_8007E9EA");
extern Ps_hD30C D_801F42A8_hD30C asm("D_801F42A8");
extern s32 D_801F42A4_hD30C asm("D_801F42A4");
extern s32 D_801F3288_hD30C asm("D_801F3288");
extern s32 D_801F328C_hD30C asm("D_801F328C");
extern s32 D_801F42B0_hD30C asm("D_801F42B0");
extern s32 D_801F42B4_hD30C asm("D_801F42B4");
extern Sv_hD30C D_8006EBC8_hD30C asm("D_8006EBC8");
extern s32 D_801F4298_hD30C asm("D_801F4298");
extern void func_8009635C_hD30C(s32, s32, s32) asm("func_8009635C");
extern void func_801DC270_hD30C(void) asm("func_801DC270");
extern s32 D_801F414C_hD30C asm("D_801F414C");
extern s32 func_801D9620_hD30C(void) asm("func_801D9620");
extern s32 D_801F3298_hD30C asm("D_801F3298");
extern s32 D_801F4150_hD30C asm("D_801F4150");
extern s32 D_801F3294_hD30C asm("D_801F3294");
extern void func_801D9220_hD30C(s32) asm("func_801D9220");
extern s32 D_801F42F8_hD30C asm("D_801F42F8");
extern void func_80030904_hD30C(s32) asm("func_80030904");
extern void func_800994B4_hD30C(s32) asm("func_800994B4");
extern void func_80095578_hD30C(s32) asm("func_80095578");
extern s32 D_801F4290_hD30C asm("D_801F4290");
extern s32 D_801F42B8_hD30C asm("D_801F42B8");
extern s32 D_801F42C0_hD30C asm("D_801F42C0");
extern void func_8003D504_hD30C(s32) asm("func_8003D504");
extern void func_80041C0C_hD30C(s32) asm("func_80041C0C");
extern void func_8003B2E8_hD30C(void) asm("func_8003B2E8");
extern void func_801D9630_hD30C(s32) asm("func_801D9630");
extern void func_801D8E98_hD30C(void) asm("func_801D8E98");
extern s32 D_801F3190_hD30C asm("D_801F3190");
extern void func_80020488_hD30C(void) asm("func_80020488");
extern void func_80029D70_hD30C(s32) asm("func_80029D70");
extern void func_801D3A18_hD30C(void) asm("func_801D3A18");
extern u8 D_8007EEF8_hD30C[] asm("D_8007EEF8");
extern void ResetGraph_hD30C(s32) asm("ResetGraph");
extern void func_8003CCB0_hD30C(void) asm("func_8003CCB0");
extern void func_8003CB78_hD30C(s32, s32) asm("func_8003CB78");
extern void ClearOTagR_hD30C(void *, s32) asm("ClearOTagR");
extern s32 D_801F3188_hD30C asm("D_801F3188");
extern void func_801DC17C_hD30C(void) asm("func_801DC17C");
extern u8 D_8006B3F4_hD30C asm("D_8006B3F4");
extern u8 D_8006B456_hD30C asm("D_8006B456");
extern s32 func_80029684_hD30C(u8 *, u8 *, ...) asm("func_80029684");
extern void func_801D6300_hD30C(s32, s32, u8 *, s32) asm("func_801D6300");
extern s32 D_8007EDFC_hD30C asm("D_8007EDFC");
/* Run the character status page for one frame; 0 = stay, 1 = left, 2 = next character. */
s32 func_801DD30C(s32 arg) {
    s32 pad[2]; /* FAKE: unused, fills the stack space the original has */
    u8 buf[0x18];
    Pc_hD30C *p;

    D_801F429C_hD30C = arg;
    __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(0x1F8003FC) : "$8", "memory");
    func_801DCC20_hD30C();
    __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");
    if (D_801F4100_hD30C.w4C) {
        D_801F4100_hD30C.w4C--;
    }
    if (D_801F4100_hD30C.w50) {
        D_801F4100_hD30C.w50--;
    }
    if (D_801F3290_hD30C) {
        D_801F42A0_hD30C += 8;
    } else {
        if (D_8007E9E8_hD30C & 1) {
            D_801F4100_hD30C.w4C = 2;
            if (D_8007E9E8_hD30C & 0x8000) {
                D_801F42A8_hD30C.x -= 8;
            }
            if (D_8007E9E8_hD30C & 0x2000) {
                D_801F42A8_hD30C.x += 8;
            }
            if (D_8007E9E8_hD30C & 0x1000) {
                D_801F42A8_hD30C.y -= 8;
            }
            if (D_8007E9E8_hD30C & 0x4000) {
                D_801F42A8_hD30C.y += 8;
            }
            if (D_801F42A8_hD30C.x < -170) {
                D_801F42A8_hD30C.x = -170;
            }
            if (D_801F42A8_hD30C.x > 170) {
                D_801F42A8_hD30C.x = 170;
            }
            if (D_801F42A8_hD30C.y < -170) {
                D_801F42A8_hD30C.y = -170;
            }
            if (D_801F42A8_hD30C.y > 170) {
                D_801F42A8_hD30C.y = 170;
            }
        } else if (D_8007E9E8_hD30C & 2) {
            D_801F4100_hD30C.w4C = 2;
            if (D_8007E9E8_hD30C & 0x1000) {
                D_801F42A4_hD30C -= 0x10;
            }
            if (D_8007E9E8_hD30C & 0x4000) {
                D_801F42A4_hD30C += 0x10;
            }
            if (D_801F42A4_hD30C < -0x200) {
                D_801F42A4_hD30C = -0x200;
            }
            if (D_801F42A4_hD30C > 0) {
                D_801F42A4_hD30C = 0;
            }
        } else {
            if (D_8007E9E8_hD30C & 0x8000) {
                D_801F42A0_hD30C -= 0x10;
            }
            if (D_8007E9E8_hD30C & 0x2000) {
                D_801F42A0_hD30C += 0x10;
            }
            if (D_8007E9E8_hD30C & 0x1000) {
                D_801F3288_hD30C -= 0x20;
            }
            if (D_8007E9E8_hD30C & 0x4000) {
                D_801F3288_hD30C += 0x20;
            }
        }
        if (D_8007E9EA_hD30C & 0x80) {
            D_801F4100_hD30C.w4C = 2;
            D_801F42B0_hD30C++;
            if (D_801F42B0_hD30C >= 3) {
                D_801F42B0_hD30C = 0;
            }
            p = &D_8006EBC8_hD30C.pc[D_8006EBC8_hD30C.b2DE4[D_801F4100_hD30C.w14]];
            if (((p->wB0 & 0x39) || p->hB8 < p->h16 / 8) && D_801F42B0_hD30C == 0) {
                func_8009635C_hD30C(D_801F4298_hD30C, 3, 0x18);
            } else {
                func_8009635C_hD30C(D_801F4298_hD30C, D_801F42B0_hD30C, 0x18);
            }
        }
    }
    if (D_801F3288_hD30C < D_801F328C_hD30C) {
        D_801F3288_hD30C = D_801F328C_hD30C;
    }
    if (D_801F3288_hD30C > 0x960) {
        D_801F3288_hD30C = 0x960;
    }
    if (D_8007E9EA_hD30C & 0x10) {
        func_801DC270_hD30C();
        D_801F414C_hD30C = 2;
        if (D_801F3290_hD30C) {
            D_801F3290_hD30C = 0;
        } else {
            D_801F3290_hD30C = 1;
        }
    }
    if (D_8007E9EA_hD30C & 0x20) {
        D_801F414C_hD30C = 2;
        if (D_801F42B4_hD30C) {
            D_801F42B4_hD30C = 0;
        } else {
            D_801F42B4_hD30C = 1;
        }
    }
    if (func_801D9620_hD30C() == -1) {
        if ((D_8007E9EA_hD30C & 4) && D_801F3298_hD30C == 0) {
            D_801F4150_hD30C = 4;
            D_801F3294_hD30C = 0;
            D_801F3298_hD30C = 2;
        }
        if ((D_8007E9EA_hD30C & 8) && D_801F3298_hD30C == 0) {
            D_801F4150_hD30C = 4;
            D_801F3294_hD30C = 0;
            D_801F3298_hD30C = 3;
        }
    }
    if ((D_8007E9EA_hD30C & 0x40) && D_801F3298_hD30C == 0) {
        D_801F4150_hD30C = 4;
        D_801F3294_hD30C = 0;
        D_801F3298_hD30C = 1;
    }
    if (D_801F3298_hD30C == 1 && D_801F4100_hD30C.w50 == 0) {
        func_801D9220_hD30C(6);
        func_80030904_hD30C(D_801F42F8_hD30C);
        func_800994B4_hD30C(D_801F4298_hD30C);
        func_80095578_hD30C(D_801F4298_hD30C);
        func_8003D504_hD30C(D_801F4290_hD30C);
        func_8003D504_hD30C(D_801F42B8_hD30C);
        func_80041C0C_hD30C(D_801F42C0_hD30C);
        func_8003D504_hD30C(D_801F42C0_hD30C);
        func_8003B2E8_hD30C();
        func_801D9630_hD30C(0);
        func_801D8E98_hD30C();
        D_801F3190_hD30C = 1;
        D_801F4100_hD30C.w64 = 0;
        func_80020488_hD30C();
        func_80029D70_hD30C(1);
        func_801D3A18_hD30C();
        return 1;
    }
    if (D_801F3298_hD30C == 2 && D_801F4100_hD30C.w50 == 0) {
        func_801D9220_hD30C(1);
        func_80030904_hD30C(D_801F42F8_hD30C);
        func_800994B4_hD30C(D_801F4298_hD30C);
        func_80095578_hD30C(D_801F4298_hD30C);
        func_8003D504_hD30C(D_801F4290_hD30C);
        func_8003D504_hD30C(D_801F42B8_hD30C);
        func_80041C0C_hD30C(D_801F42C0_hD30C);
        func_8003D504_hD30C(D_801F42C0_hD30C);
        func_8003B2E8_hD30C();
        ResetGraph_hD30C(1);
        func_8003CCB0_hD30C();
        func_8003CB78_hD30C(0x4650, 1);
        ClearOTagR_hD30C(D_8007EEF8_hD30C, 0x1008);
        ClearOTagR_hD30C(D_8007EEF8_hD30C + 0x4090, 0x1008);
        D_801F4100_hD30C.w14--;
        if (D_801F4100_hD30C.w14 < 0) {
            D_801F4100_hD30C.w14 = D_801F3188_hD30C - 1;
        }
        func_801DC17C_hD30C();
        D_801F3190_hD30C = 1;
        func_801D3A18_hD30C();
        return 2;
    }
    if (D_801F3298_hD30C == 3 && D_801F4100_hD30C.w50 == 0) {
        func_801D9220_hD30C(1);
        func_80030904_hD30C(D_801F42F8_hD30C);
        func_800994B4_hD30C(D_801F4298_hD30C);
        func_80095578_hD30C(D_801F4298_hD30C);
        func_8003D504_hD30C(D_801F4290_hD30C);
        func_8003D504_hD30C(D_801F42B8_hD30C);
        func_80041C0C_hD30C(D_801F42C0_hD30C);
        func_8003D504_hD30C(D_801F42C0_hD30C);
        func_8003B2E8_hD30C();
        ResetGraph_hD30C(1);
        func_8003CCB0_hD30C();
        func_8003CB78_hD30C(0x4650, 1);
        ClearOTagR_hD30C(D_8007EEF8_hD30C, 0x1008);
        ClearOTagR_hD30C(D_8007EEF8_hD30C + 0x4090, 0x1008);
        D_801F4100_hD30C.w14++;
        if (D_801F4100_hD30C.w14 >= D_801F3188_hD30C) {
            D_801F4100_hD30C.w14 = 0;
        }
        func_801DC17C_hD30C();
        D_801F3190_hD30C = 1;
        func_801D3A18_hD30C();
        return 2;
    }
    if (D_8006B3F4_hD30C | D_8006B456_hD30C) {
        func_80029684_hD30C(buf, "%4d", D_801F3288_hD30C);
        func_801D6300_hD30C(0x10, 0x10, buf, D_8007EDFC_hD30C);
    }
    return 0;
}

s32 func_8003D8F4_b24(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b24(s32) asm("func_80044924");
s32 func_8004582C_b24(s32) asm("func_8004582C");
s32 func_80046698_b24(s32 *, s32, s32) asm("func_80046698");
extern s32 D_801F4350_b24 asm("D_801F4350");
extern s32 D_801F4354_b24 asm("D_801F4354");
extern s32 D_801F4360_b24 asm("D_801F4360");

void func_801DDB6C(void) {
    s32 temp_v0;

    func_8004582C_b24(9);
    D_801F4350_b24 = func_8003D8F4_b24(func_80044924_b24(6), 0, 6);
    temp_v0 = func_8003D8F4_b24(func_80044924_b24(7), 0, 6);
    D_801F4354_b24 = temp_v0;
    *(s32 *)(u8 *)(&D_801F4360_b24) = 6;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 8) = 7;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 0xC) = temp_v0;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 0x14) = 0;
    *(s32 *)((u8 *)(&D_801F4360_b24) + 4) = (s32) D_801F4350_b24;
    func_80046698_b24(&D_801F4360_b24, 0, D_801F4350_b24);
}

typedef struct { s16 x, y, w, h; } RDC00;
extern s32 D_801F435C_hmDC00 asm("D_801F435C"); void LoadImage_hmDC00(RDC00 *, s32) asm("LoadImage"); s32 DrawSync_hmDC00(s32) asm("DrawSync"); void func_8003D504_hmDC00(s32) asm("func_8003D504");
void func_801DDC00(void) { RDC00 r = { 0x3C0, 0, 0x20, 0xE0 }; LoadImage_hmDC00(&r, D_801F435C_hmDC00); DrawSync_hmDC00(0); func_8003D504_hmDC00(D_801F435C_hmDC00); }

typedef struct { s16 x, y, w, h; } Rc_hDC68;
typedef struct { u8 p[0x2DE4]; u8 b2DE4[4]; u8 n[8][16]; } Sg_hDC68;
typedef struct { s32 p30[12]; s32 a30[3]; s32 p3C[13]; s32 a70[3]; } M7_hDC68;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64; u8 p[0x14]; M7_hDC68 s7C; u8 p1[0x88]; s32 w180; } Me_hDC68;
extern Rc_hDC68 D_801F23AC_hDC68 asm("D_801F23AC");
extern s32 func_80044924_hDC68(s32) asm("func_80044924");
extern void *func_8003D8F4_hDC68(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hDC68(s32, void *, s32) asm("func_80045F14");
extern s32 func_80044EE0_hDC68(s32) asm("func_80044EE0");
extern void func_8004582C_hDC68(s32) asm("func_8004582C");
extern Me_hDC68 D_801F4100_hDC68 asm("D_801F4100");
extern Sg_hDC68 D_8006EBC8_hDC68 asm("D_8006EBC8");
extern void *D_801F4358_hDC68 asm("D_801F4358");
extern void *D_801F435C_hDC68 asm("D_801F435C");
extern s32 D_801F4354_hDC68 asm("D_801F4354");
extern s32 D_801F4350_hDC68 asm("D_801F4350");
extern s32 D_801F40D4_hDC68 asm("D_801F40D4");
extern s32 D_801F3188_hDC68 asm("D_801F3188");
extern void func_801D85A8_hDC68() asm("func_801D85A8");
extern s32 StoreImage_hDC68(Rc_hDC68 *, void *) asm("StoreImage");
extern s32 DrawSync_hDC68(s32) asm("DrawSync");
extern s32 func_800DD534_hDC68(s32, s32, s32, s32, void *) asm("func_800DD534");
void func_801DDC68(void) {
    s32 unused[8];
    Rc_hDC68 r = D_801F23AC_hDC68;

    D_801F4358_hDC68 = func_8003D8F4_hDC68(0x180, 0, 6);
    func_8004582C_hDC68(9);
    func_80044EE0_hDC68(0);
    func_801D85A8_hDC68();
    D_801F435C_hDC68 = func_8003D8F4_hDC68(0x3800, 0, 6);
    r.x = 0x3C0;
    r.y = 0;
    r.w = 0x20;
    r.h = 0xE0;
    StoreImage_hDC68(&r, D_801F435C_hDC68);
    DrawSync_hDC68(0);
    D_801F4100_hDC68.w40 = 0xA;
    D_801F40D4_hDC68 = 0x80;
    D_801F4100_hDC68.w50 = 2;
    D_801F4100_hDC68.w44 = D_801F3188_hDC68 - 1;
    D_801F4100_hDC68.w8 = 0;
    D_801F4100_hDC68.w28 = 0;
    D_801F4100_hDC68.w2C = 0;
    D_801F4100_hDC68.w20 = 0;
    D_801F4100_hDC68.w10 = 0;
    D_801F4100_hDC68.w34 = 0;
    D_801F4100_hDC68.w30 = 0;
    D_801F4100_hDC68.w4C = 0;
    D_801F4100_hDC68.w58 = 0;
    D_801F4100_hDC68.w5C = 0;
    D_801F4100_hDC68.w48 = func_800DD534_hDC68(0, D_8006EBC8_hDC68.b2DE4[D_801F4100_hDC68.w14], D_801F4354_hDC68, D_801F4350_hDC68, D_801F4358_hDC68);
}

s32 func_800DC498_b25(s32, s32) asm("func_800DC498");
s32 func_800DC624_b25() asm("func_800DC624");
extern s32 D_801F4138_b25 asm("D_801F4138");
extern s32 D_801F4380_b25 asm("D_801F4380");
extern s32 D_801F4384_b25 asm("D_801F4384");

void func_801DDDBC(void) {
    func_800DC498_b25(0xE0, 0xC);
    func_800DC624_b25();
    D_801F4384_b25 = 0;
    D_801F4138_b25 = 0;
    D_801F4380_b25 = 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23AC);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23B4);

typedef struct { s32 w0; u8 p[0x18]; s32 w1C; } Tx_hDDFC;
typedef struct { u8 p[0x20]; s32 w20; } Ty_hDDFC;
typedef struct { u8 b0, b1; u8 p[0x14]; s16 h16; u8 p1[0xA0]; s16 hB8; u8 p2[0x12]; } Pc_hDDFC;
typedef struct { u8 c[16]; } Nm_hDDFC;
extern void func_801DDDFC_hDDFC(s32, s32) asm("func_801DDDFC");
extern void func_801DDDFC_hDDFC(s32, s32) asm("func_801DDDFC");
extern char D_801F23B4_hDDFC[] asm("D_801F23B4");
extern Tx_hDDFC D_801F4000_hDDFC asm("D_801F4000");
extern s32 D_8007EE0C_hDDFC asm("D_8007EE0C");
extern void func_801D68BC_hDDFC(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D6974_hDDFC(s32, s32, s32, s32) asm("func_801D6974");
extern s32 D_801F4138_hDDFC asm("D_801F4138");
extern s32 D_801F4380_hDDFC asm("D_801F4380");
extern void func_800DDE50_hDDFC(s32, s32, s32, s32, s32) asm("func_800DDE50");
extern s32 func_800DCA30_hDDFC(s32) asm("func_800DCA30");
extern Pc_hDDFC D_8006EBC8_hDDFC[] asm("D_8006EBC8");
extern void func_801D5C04_hDDFC(char *, s32, s32, s32) asm("func_801D5C04");
extern Nm_hDDFC D_800719B0_hDDFC[] asm("D_800719B0");
extern void func_801D57C4_hDDFC(Nm_hDDFC *, s32, s32, s32) asm("func_801D57C4");
extern void func_80029684_hDDFC(char *, char *, s32) asm("func_80029684");
extern void func_801D6300_hDDFC(s32, s32, char *, s32) asm("func_801D6300");
extern s32 D_801F4384_hDDFC asm("D_801F4384");
extern Ty_hDDFC D_801F4100_hDDFC asm("D_801F4100");
extern s32 D_801F3268_hDDFC asm("D_801F3268");
extern void func_800DC63C_hDDFC(void) asm("func_800DC63C");
extern s32 func_800DC684_hDDFC(char *) asm("func_800DC684");
static const char fmt_801F23BC[] = "%3d";
void func_801DDDFC_hDDFC(s32 a, s32 b) {
    char buf[16];
    s32 i, z, t, y;

    func_801D68BC_hDDFC(a, b, D_801F4000_hDDFC.w0, 0x8F, D_8007EE0C_hDDFC + 0x14, 0, 0x808080);
    func_801D6974_hDDFC(a - 8, b + D_801F4138_hDDFC * 20 + 10, 1, D_8007EE0C_hDDFC + 0x10);
    if (D_801F4380_hDDFC + 12 < 0x2C) {
        func_800DDE50_hDDFC(a + 0xE5, b + 0xE3, 0, 1, D_801F4000_hDDFC.w1C);
    }
    if (D_801F4380_hDDFC > 0) {
        func_800DDE50_hDDFC(a + 0xE5, b + 0x12, 1, 0, D_801F4000_hDDFC.w1C);
    }
    for (i = 0; i < 12; i++) {
        if (func_800DCA30_hDDFC(i + D_801F4380_hDDFC) != 0) {
            if (i + D_801F4380_hDDFC == 0 && (D_8006EBC8_hDDFC[0].b1 & 0x10)) {
                s32 y = i * 20 + 8;
                func_801D5C04_hDDFC(D_801F23B4_hDDFC, a + 0x10, b + y, 0x808080);
            } else {
                s32 y = i * 20 + 8;
                func_801D57C4_hDDFC(&D_800719B0_hDDFC[i + D_801F4380_hDDFC], a + 0x10, b + y, 0x808080);
            }
            z = i * 20 + 10;
            func_801D68BC_hDDFC(a + 0x74, b + z, D_801F4000_hDDFC.w0, 0x8E, D_8007EE0C_hDDFC + 0x14, 0, 0x808080);
            func_80029684_hDDFC(buf, fmt_801F23BC, D_8006EBC8_hDDFC[i + D_801F4380_hDDFC].hB8);
            func_801D6300_hDDFC(a + 0x90, b + z, buf, D_8007EE0C_hDDFC);
            func_80029684_hDDFC(buf, fmt_801F23BC, D_8006EBC8_hDDFC[i + D_801F4380_hDDFC].h16);
            func_801D6300_hDDFC(a + 0xC0, b + z, buf, D_8007EE0C_hDDFC);
        }
    }
    if (D_801F4384_hDDFC < 12) {
        func_800DC63C_hDDFC();
        func_800DC63C_hDDFC();
        if (func_800DC684_hDDFC(buf) == 0) {
            D_801F4384_hDDFC = 12;
        } else {
            D_801F4384_hDDFC = D_801F4384_hDDFC + 1;
        }
    }
}

typedef struct { u8 p[0x16]; s16 h16; u8 q[0x98]; s32 wB0; u8 r[4]; s16 hB8; u8 t[0x12]; } Pc_hE0E8;
typedef union { Pc_hE0E8 c[44]; struct { u8 b0, b1; u8 p[0x2B96]; u16 h2B98[0xC0]; u8 b2D18[0xCC]; u8 b2DE4[4]; char nm[4][16]; } s; } Sv_hE0E8;
typedef struct { s32 w0, w4, w8, wC, w10, w14; u8 q[8]; s32 w20, w24, w28, w2C; s32 w30[4]; s32 w40[2], w48, w4C, w50, w54, w58, w5C, w60, w64; } Mu_hE0E8;
typedef struct { s32 w0; u8 b4, b5, b6; u8 p[0xB]; u8 b12; u8 q[5]; s32 w18; u8 r[0x10]; } It_hE0E8;
typedef struct { u8 p[0xA]; u8 bA, bB; u8 q[4]; } Us_hE0E8;
typedef struct { s16 h0, h2, h4, h6; u8 p[0x4088]; } Db_hE0E8;
typedef struct { u16 h0, h2, h4, h6; } Q4_hE0E8;
extern Mu_hE0E8 D_801F4100_hE0E8 asm("D_801F4100");
extern s32 D_801F4000_hE0E8[] asm("D_801F4000");
extern s32 D_801F401C_hE0E8 asm("D_801F401C");
extern s32 D_801F409C_hE0E8 asm("D_801F409C");
extern s32 D_8007EE0C_hE0E8 asm("D_8007EE0C");
extern s32 D_801F3188_hE0E8 asm("D_801F3188");
extern s32 D_801F3190_hE0E8 asm("D_801F3190");
extern s32 D_801F32B0_hE0E8 asm("D_801F32B0");
extern s32 D_801F32B4_hE0E8 asm("D_801F32B4");
extern s32 D_801F32B8_hE0E8 asm("D_801F32B8");
extern s32 D_801F4380_hE0E8 asm("D_801F4380");
extern s32 D_801F4384_hE0E8 asm("D_801F4384");
extern s32 D_801F4388_hE0E8 asm("D_801F4388");
extern u8 D_800719AC_hE0E8 asm("D_800719AC");
extern Db_hE0E8 D_8007EE88_hE0E8[] asm("D_8007EE88");
extern Q4_hE0E8 D_8007E9E8_hE0E8 asm("D_8007E9E8");
extern Sv_hE0E8 D_8006EBC8_hE0E8 asm("D_8006EBC8");
extern It_hE0E8 *D_801F4350_hE0E8 asm("D_801F4350");
extern Us_hE0E8 *D_801F4354_hE0E8 asm("D_801F4354");
extern s16 *D_801F4358_hE0E8 asm("D_801F4358");
extern s32 D_800E6968_hE0E8 asm("D_800E6968");
extern char S0_hE0E8[] asm("D_801F23B4"), S1_hE0E8[] asm("D_801F23C0"), S2_hE0E8[] asm("D_801F23C4"), S3_hE0E8[] asm("D_801F23C8");
extern void func_801D9220_hE0E8(s32) asm("func_801D9220");
extern void func_801D9248_hE0E8(s32, s32) asm("func_801D9248");
extern void func_801DDDBC_hE0E8(void) asm("func_801DDDBC");
extern void func_801DDDFC_hE0E8(s32, s32) asm("func_801DDDFC");
extern void func_800DC5B0_hE0E8(void) asm("func_800DC5B0");
extern void func_800DC4FC_hE0E8(void) asm("func_800DC4FC");
extern s32 func_801DFBDC_hE0E8(void) asm("func_801DFBDC");
extern s32 func_800DCA30_hE0E8(s32) asm("func_800DCA30");
extern s32 func_800DD534_hE0E8(s32, s32, void *, void *, void *) asm("func_800DD534");
extern void func_801D6F90_hE0E8(s32, s32, s32, s32, s32) asm("func_801D6F90");
extern void func_801D6D60_hE0E8(s32, s32, s32, s32, s32) asm("func_801D6D60");
extern void func_8003D504_hE0E8(void *) asm("func_8003D504");
extern void func_801D79C4_hE0E8(s32) asm("func_801D79C4");
extern void func_801D68BC_hE0E8(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D5C04_hE0E8(char *, s32, s32, s32) asm("func_801D5C04");
extern s32 func_80029684_hE0E8(char *, char *, ...) asm("func_80029684");
extern void func_801D64B8_hE0E8(s32, s32, char *, s32, s32) asm("func_801D64B8");
extern char *func_801D6860_hE0E8(s32, s32) asm("func_801D6860");
extern s32 func_801D5440_hE0E8(char *) asm("func_801D5440");
extern void func_801D57C4_hE0E8(char *, s32, s32, s32) asm("func_801D57C4");
extern char *func_801D68A8_hE0E8(s32, s32) asm("func_801D68A8");
extern void func_801D6974_hE0E8(s32, s32, s32, s32) asm("func_801D6974");
/* Item page: list input, using an item on a character, drawing. */
s32 func_801DE0E8(void) {
    char buf[8];
    char num[8];
    s32 i, j, n, m, d, idx, item, who, x0, y0, x1, y1, px, py, fl, f3, v1, v2, a;

    x0 = 0xFD;
    y0 = 0x1B;
    x1 = 0xFD;
    y1 = 0x14C;
    D_801F4100_hE0E8.w4C++;
    if (D_801F4100_hE0E8.w50 != 0) {
        D_801F4100_hE0E8.w50--;
    }
    if ((D_801F4100_hE0E8.w10 == 0) & (D_801F4100_hE0E8.w4C >= 3)) {
        Db_hE0E8 *q;

        D_8007EE88_hE0E8[0].h0 = 0xFA;
        D_8007EE88_hE0E8[0].h2 = 0;
        D_8007EE88_hE0E8[0].h4 = 0x106;
        D_8007EE88_hE0E8[0].h6 = 0x1C0;
        q = &D_8007EE88_hE0E8[1];
        q->h0 = 0xFA;
        q->h2 = 0;
        q->h4 = 0x106;
        q->h6 = 0x1C0;
    }
    switch (D_801F4100_hE0E8.w10) {
    case 0:
        if (D_801F4100_hE0E8.w58 == 0) {
            n = D_801F4100_hE0E8.w48;
            if (n < 11) {
                n = 11;
            }
            if ((D_8007E9E8_hE0E8.h6 & 0x1000) && D_801F4100_hE0E8.w20 >= 13) {
                D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]--;
                D_801F4100_hE0E8.w20 = 10;
                func_801D9220_hE0E8(1);
            }
            if ((D_8007E9E8_hE0E8.h6 & 0x4000) && D_801F4100_hE0E8.w20 >= 13) {
                D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]++;
                D_801F4100_hE0E8.w20 = 10;
                func_801D9220_hE0E8(1);
            }
            if (D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] < 0) {
                D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] = 0;
                if (D_801F4100_hE0E8.w20 >= 10) {
                    D_801F4100_hE0E8.w20 = 0;
                    D_801F4100_hE0E8.w28--;
                }
            } else if (D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] > D_801F4100_hE0E8.w40[D_801F4100_hE0E8.w10]) {
                D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] = D_801F4100_hE0E8.w40[D_801F4100_hE0E8.w10];
                if (D_801F4100_hE0E8.w20 >= 10) {
                    D_801F4100_hE0E8.w20 = 0;
                    D_801F4100_hE0E8.w28++;
                }
            }
            if (D_801F4100_hE0E8.w28 < 0) {
                D_801F4100_hE0E8.w28 = 0;
            } else if (D_801F4100_hE0E8.w28 > n - 11) {
                D_801F4100_hE0E8.w28 = n - 11;
            }
        }
        break;
    case 1:
        if (D_8007E9E8_hE0E8.h6 & 0x1000) {
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]--;
            func_801D9220_hE0E8(1);
        }
        if (D_8007E9E8_hE0E8.h6 & 0x4000) {
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]++;
            func_801D9220_hE0E8(1);
        }
        if (D_8007E9E8_hE0E8.h6 & 0x8000) {
            D_801F4100_hE0E8.w10 = 2;
            func_801DDDBC_hE0E8();
            D_801F4388_hE0E8 = D_8006EBC8_hE0E8.s.b2DE4[0];
            func_801D9220_hE0E8(1);
        }
        if (D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] < 0) {
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] = 0;
        } else if (D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] > D_801F4100_hE0E8.w40[D_801F4100_hE0E8.w10]) {
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] = D_801F4100_hE0E8.w40[D_801F4100_hE0E8.w10];
        }
        break;
    case 2:
        if (D_8007E9E8_hE0E8.h6 & 0x1000) {
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]--;
            func_801D9220_hE0E8(1);
        }
        if (D_8007E9E8_hE0E8.h6 & 0x4000) {
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]++;
            func_801D9220_hE0E8(1);
        }
        if (D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] < 0) {
            D_801F4380_hE0E8--;
            if (D_801F4380_hE0E8 < 0) {
                D_801F4380_hE0E8 = 0;
            } else {
                D_801F4384_hE0E8 = 0;
                func_800DC5B0_hE0E8();
            }
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] = 0;
        }
        if (D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] >= 12) {
            D_801F4380_hE0E8++;
            if (D_801F4380_hE0E8 > 0x20) {
                D_801F4380_hE0E8 = 0x20;
            } else {
                D_801F4384_hE0E8 = 0;
                func_800DC4FC_hE0E8();
            }
            D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] = 11;
        }
        D_8006EBC8_hE0E8.s.b2DE4[0] = D_801F4380_hE0E8 + D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10];
        if (D_8007E9E8_hE0E8.h6 & 0x2000) {
            D_801F4100_hE0E8.w10 = 1;
            D_8006EBC8_hE0E8.s.b2DE4[0] = D_801F4388_hE0E8;
            func_801D9220_hE0E8(1);
        }
        break;
    }
    if (D_801F4100_hE0E8.w58 != 0) {
        if (D_801F4100_hE0E8.w60 == 0) {
            Db_hE0E8 *q;

            D_8007EE88_hE0E8[0].h0 = 0;
            D_8007EE88_hE0E8[0].h2 = 0;
            D_8007EE88_hE0E8[0].h4 = 0xFA;
            D_8007EE88_hE0E8[0].h6 = 0x1C0;
            q = &D_8007EE88_hE0E8[1];
            q->h0 = 0;
            q->h2 = 0;
            q->h4 = 0xFA;
            q->h6 = 0x1C0;
            a = D_801F4100_hE0E8.w5C;
            D_801F4100_hE0E8.w58 = 0;
            D_801F4100_hE0E8.w5C = 0;
            D_801F4100_hE0E8.w10 = a;
        } else {
            D_801F4100_hE0E8.w60--;
        }
    }
    if ((D_8007E9E8_hE0E8.h2 & 0x20) && D_801F4100_hE0E8.w58 == 0 && D_801F4100_hE0E8.w4C >= 3 && D_801F4100_hE0E8.w20 >= 13) {
        if (D_801F4100_hE0E8.w10 == 0) {
            if (func_801DFBDC_hE0E8() != 0) {
                func_801D9220_hE0E8(1);
                D_801F4100_hE0E8.w58 = 1;
                D_801F4100_hE0E8.w5C = 1;
                D_801F4100_hE0E8.w60 = 2;
            }
        } else {
            idx = (u16)D_801F4358_hE0E8[D_801F4100_hE0E8.w28 + D_801F4100_hE0E8.w30[0]] & 0x3FFF;
            item = D_8006EBC8_hE0E8.s.h2B98[idx];
            if (D_801F4100_hE0E8.w10 == 1) {
                who = D_8006EBC8_hE0E8.s.b2DE4[D_801F4100_hE0E8.w30[1]];
            } else {
                who = D_8006EBC8_hE0E8.s.b2DE4[0];
            }
            if (func_800DCA30_hE0E8(who) != 0) {
                if (D_801F4354_hE0E8[item].bB & 0x40) {
                    if (D_8006EBC8_hE0E8.c[who].hB8 < D_8006EBC8_hE0E8.c[who].h16) {
                        func_801D9248_hE0E8(0x12, 0x40);
                        func_801D9248_hE0E8(0x13, 0x80);
                        switch (D_801F4354_hE0E8[item].bA & 3) {
                        case 0:
                            D_8006EBC8_hE0E8.c[who].hB8 += 0x32;
                            break;
                        case 1:
                            D_8006EBC8_hE0E8.c[who].hB8 += 0x64;
                            break;
                        case 2:
                            D_8006EBC8_hE0E8.c[who].hB8 += 0xC8;
                            break;
                        }
                        if (D_8006EBC8_hE0E8.c[who].hB8 > D_8006EBC8_hE0E8.c[who].h16) {
                            D_8006EBC8_hE0E8.c[who].hB8 = D_8006EBC8_hE0E8.c[who].h16;
                        }
                        if (--D_8006EBC8_hE0E8.s.b2D18[idx] == 0) {
                            D_8006EBC8_hE0E8.s.h2B98[idx] = 0;
                            D_801F4100_hE0E8.w48 = func_800DD534_hE0E8(0, D_8006EBC8_hE0E8.s.b2DE4[D_801F4100_hE0E8.w14], D_801F4354_hE0E8, D_801F4350_hE0E8, D_801F4358_hE0E8);
                            D_801F4100_hE0E8.w20 = 0;
                            if (D_801F4100_hE0E8.w10 == 2) {
                                D_8006EBC8_hE0E8.s.b2DE4[0] = D_801F4388_hE0E8;
                            }
                        } else {
                            D_801F4100_hE0E8.w58 = 1;
                            D_801F4100_hE0E8.w60 = 5;
                            D_801F4100_hE0E8.w5C = D_801F4100_hE0E8.w10;
                        }
                        D_801F4100_hE0E8.w4C = 0;
                        D_801F4100_hE0E8.w10 = 0;
                    } else {
                        func_801D9220_hE0E8(0x18);
                    }
                } else {
                    if (D_8006EBC8_hE0E8.c[who].wB0 & D_801F4350_hE0E8[item].w18) {
                        func_801D9248_hE0E8(0xBE, 0x40);
                        D_8006EBC8_hE0E8.c[who].wB0 &= ~D_801F4350_hE0E8[item].w18;
                        if (--D_8006EBC8_hE0E8.s.b2D18[idx] == 0) {
                            D_8006EBC8_hE0E8.s.h2B98[idx] = 0;
                            D_801F4100_hE0E8.w48 = func_800DD534_hE0E8(0, D_8006EBC8_hE0E8.s.b2DE4[D_801F4100_hE0E8.w14], D_801F4354_hE0E8, D_801F4350_hE0E8, D_801F4358_hE0E8);
                            D_801F4100_hE0E8.w20 = 0;
                            if (D_801F4100_hE0E8.w10 == 2) {
                                D_8006EBC8_hE0E8.s.b2DE4[0] = D_801F4388_hE0E8;
                            }
                        } else {
                            D_801F4100_hE0E8.w58 = 1;
                            D_801F4100_hE0E8.w60 = 5;
                            D_801F4100_hE0E8.w5C = D_801F4100_hE0E8.w10;
                        }
                        D_801F4100_hE0E8.w4C = 0;
                        D_801F4100_hE0E8.w10 = 0;
                    } else {
                        func_801D9220_hE0E8(0x18);
                    }
                }
            } else {
                func_801D9220_hE0E8(0x18);
            }
        }
    }

    switch (D_801F4100_hE0E8.w10) {
    case 0:
        if (D_801F4100_hE0E8.w4C < 3) {
            if (D_801F4100_hE0E8.w5C != 2) {
                for (i = 0; i < D_801F3188_hE0E8; i++) {
                    func_801D6F90_hE0E8(0x2F, i * 0x84 + 0x1B, i, 1, D_8007EE0C_hE0E8 + 0x14);
                    func_801D6D60_hE0E8(i, i * 72 + 16, 0, D_8007EE0C_hE0E8 + 0x28, 0x404040);
                }
                if (D_801F4100_hE0E8.w58 != 0) {
                    func_801D6974_hE0E8(0x1E, D_801F4100_hE0E8.w30[1] * 0x84 + 0x25, 1, D_8007EE0C_hE0E8 + 0x10);
                }
            } else {
                for (i = 0; i < D_801F3188_hE0E8; i++) {
                    func_801D6D60_hE0E8(i, i * 72 + 16, 0, D_8007EE0C_hE0E8 + 0x28, 0x404040);
                }
                if (D_801F4100_hE0E8.w30[2] + D_801F4380_hE0E8 == 0 && (D_8006EBC8_hE0E8.s.b1 & 0x10)) {
                    func_801D5C04_hE0E8(S0_hE0E8, 0x37, 0x23, 0x808080);
                } else {
                    func_801D57C4_hE0E8(D_8006EBC8_hE0E8.s.nm[D_801F4100_hE0E8.w30[2] + D_801F4380_hE0E8], 0x37, 0x23, 0x808080);
                }
                func_801D6F90_hE0E8(0x2F, 0x1B, 0, 0x10, D_8007EE0C_hE0E8 + 0x14);
                func_801DDDFC_hE0E8(8, 0xA7);
            }
        }

        func_801D68BC_hE0E8(x0, y0, D_801F4000_hE0E8[0], 0xBA, D_8007EE0C_hE0E8 + 0x14, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            s32 kind = 0;
            s32 col = 0x909090;
            s32 x = x0 + 0x30;
            s32 y = y0 + i * 24 + 0x14;
            s32 yo = i * 24 + 0xF;

            if (D_801F4100_hE0E8.w28 + i >= D_801F4100_hE0E8.w48) {
                break;
            }
            if (D_801F4100_hE0E8.w4C < 3) {
                break;
            }
            if (i == D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]) {
                col = 0x7A6AA5;
            }
            v1 = D_801F4358_hE0E8[D_801F4100_hE0E8.w28 + i];
            if (v1 != -1) {
                s32 id = v1 & 0x3FFF;
                s32 cnt = D_8006EBC8_hE0E8.s.b2D18[id];
                s32 it = D_8006EBC8_hE0E8.s.h2B98[id];

                if (it != 0) {
                    func_801D57C4_hE0E8(func_801D6860_hE0E8(4, it), x + (0x80 - func_801D5440_hE0E8(func_801D6860_hE0E8(4, it))) / 2, y, col);
                    func_80029684_hE0E8(buf, S1_hE0E8, cnt);
                    func_801D64B8_hE0E8(x + 0x98, y, buf, D_8007EE0C_hE0E8 + 0x14, col);
                    fl = D_801F4350_hE0E8[it].b5;
                    for (j = 2; j < 8; j++) {
                        if ((fl >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    func_801D68BC_hE0E8(x0 + 0x16, y0 + yo, D_801F4000_hE0E8[kind + 1], 3, D_8007EE0C_hE0E8 + 0x14, 0, 0x707070);
                }
            }
        }
        if (D_801F4100_hE0E8.w4C >= 3) {
            px = x1 + 8;
            py = y1 + 8;
            if (D_801F4100_hE0E8.w28 + D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10] < D_801F4100_hE0E8.w48) {
                v2 = D_801F4358_hE0E8[D_801F4100_hE0E8.w28 + D_801F4100_hE0E8.w30[D_801F4100_hE0E8.w10]];
                if (v2 != -1) {
                    s32 it = D_8006EBC8_hE0E8.s.h2B98[v2 & 0x3FFF];

                    func_801D57C4_hE0E8(func_801D6860_hE0E8(2, it * 3 + 1), px, py + 0x24, 0x808080);
                    func_801D57C4_hE0E8(func_801D6860_hE0E8(2, it * 3 + 2), px, py + 0x36, 0x808080);
                    if (D_801F4350_hE0E8[it].w0 & 0x10) {
                        func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0xA3), px, py + 0x12, 0x808080);
                    }
                    func_801D5C04_hE0E8(S2_hE0E8, px, py, 0x808080);
                    func_80029684_hE0E8(num, S3_hE0E8, D_801F4350_hE0E8[it].b6);
                    func_801D64B8_hE0E8(px + 0x20, py, num, D_8007EE0C_hE0E8 + 0x14, 0x808080);
                    func_801D68BC_hE0E8(px + 0x34, py - 2, D_801F409C_hE0E8, 1, D_8007EE0C_hE0E8 + 0x14, 0, 0x808080);
                    func_801D68BC_hE0E8(px + 0x34, py + 4, D_801F409C_hE0E8, 2, D_8007EE0C_hE0E8 + 0x14, 0, 0x808080);
                    func_80029684_hE0E8(num, S3_hE0E8, D_801F4350_hE0E8[it].b12 & 0xF);
                    func_801D64B8_hE0E8(px + 0x3C, py, num, D_8007EE0C_hE0E8 + 0x14, 0x808080);
                    px = x1 + 0x5C;
                    f3 = D_801F4350_hE0E8[it].b4;
                    if ((f3 & 0xC0) == 0xC0) {
                        if (f3 & 0x10) {
                            func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0x9F), px, py, 0x808080);
                        } else {
                            func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0xA0), px, py, 0x808080);
                        }
                    } else if (f3 & 0x80) {
                        if (f3 & 0x10) {
                            func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0x9B), px, py, 0x808080);
                        } else {
                            func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0x9D), px, py, 0x808080);
                        }
                    } else {
                        if (f3 & 0x10) {
                            func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0x9C), px, py, 0x808080);
                        } else {
                            func_801D5C04_hE0E8(func_801D68A8_hE0E8(D_800E6968_hE0E8, 0x9E), px, py, 0x808080);
                        }
                    }
                }
            }
            m = D_801F4100_hE0E8.w48;
            if (m < 11) {
                m = 11;
            }
            d = D_801F32B0_hE0E8 >> 16;
            if (D_801F4100_hE0E8.w28 > 0) {
                s32 o = d - 8;

                func_801D68BC_hE0E8(x0 + 0xE8, y0 - o, D_801F401C_hE0E8, 5, D_8007EE0C_hE0E8 + 0x10, 0, 0x808080);
            }
            if (D_801F4100_hE0E8.w28 < m - 11) {
                s32 o = d + 0x11C;

                func_801D68BC_hE0E8(x0 + 0xE8, y0 + o, D_801F401C_hE0E8, 7, D_8007EE0C_hE0E8 + 0x10, 0, 0x808080);
            }
            if (D_801F32B0_hE0E8 > 0x40000) {
                D_801F32B0_hE0E8 = 0;
            } else {
                D_801F32B0_hE0E8 += 0x3000;
            }
        }
        if (D_801F4100_hE0E8.w4C >= 5) {
            if (D_801F4100_hE0E8.w20 < 11) {
                D_801F4100_hE0E8.w20++;
            } else if (D_801F4100_hE0E8.w20 < 13) {
                D_801F4100_hE0E8.w20++;
            }
        }
        func_801D68BC_hE0E8(x1, y1, D_801F4000_hE0E8[0], 0x36, D_8007EE0C_hE0E8 + 0x14, 0, 0x808080);
        func_801D6974_hE0E8(x0 - 2, y0 + D_801F4100_hE0E8.w30[0] * 24 + 0x14, 1, D_8007EE0C_hE0E8 + 0x10);
        break;
    case 1:
        for (i = 0; i < D_801F3188_hE0E8; i++) {
            func_801D6F90_hE0E8(0x2F, i * 0x84 + 0x1B, i, 1, D_8007EE0C_hE0E8 + 0x14);
            func_801D6D60_hE0E8(i, i * 72 + 16, 0, D_8007EE0C_hE0E8 + 0x28, 0x404040);
        }
        func_801D6974_hE0E8(0x1E, D_801F4100_hE0E8.w30[1] * 0x84 + 0x25, 1, D_8007EE0C_hE0E8 + 0x10);
        func_801D68BC_hE0E8(0x26 - (D_801F32B4_hE0E8 >> 16), 0xE0, D_801F401C_hE0E8, 3, D_8007EE0C_hE0E8 + 0x10, 0, 0x808080);
        if (D_801F32B4_hE0E8 > 0x40000) {
            D_801F32B4_hE0E8 = 0;
        } else {
            D_801F32B4_hE0E8 += 0x3000;
        }
        break;
    case 2:
        for (i = 0; i < D_801F3188_hE0E8; i++) {
            func_801D6D60_hE0E8(i, i * 72 + 16, 0, D_8007EE0C_hE0E8 + 0x28, 0x404040);
        }
        if (func_800DCA30_hE0E8(D_8006EBC8_hE0E8.s.b2DE4[0]) != 0) {
            if (D_8006EBC8_hE0E8.s.b2DE4[0] == 0 && (D_8006EBC8_hE0E8.s.b1 & 0x10)) {
                func_801D5C04_hE0E8(S0_hE0E8, 0x37, 0x23, 0x808080);
            } else {
                func_801D57C4_hE0E8(D_8006EBC8_hE0E8.s.nm[D_8006EBC8_hE0E8.s.b2DE4[0]], 0x37, 0x23, 0x808080);
            }
            func_801D6F90_hE0E8(0x2F, 0x1B, 0, 0x10, D_8007EE0C_hE0E8 + 0x14);
        } else {
            func_801D68BC_hE0E8(0x2F, 0x1B, D_801F4000_hE0E8[0], 0x34, D_8007EE0C_hE0E8 + 0x14, 0, 0x808080);
        }
        func_801DDDFC_hE0E8(8, 0xA7);
        func_801D68BC_hE0E8((D_801F32B8_hE0E8 >> 16) + 0xF0, 0xE0, D_801F401C_hE0E8, 1, D_8007EE0C_hE0E8 + 0x10, 0, 0x808080);
        if (D_801F32B8_hE0E8 > 0x40000) {
            D_801F32B8_hE0E8 = 0;
        } else {
            D_801F32B8_hE0E8 += 0x3000;
        }
        break;
    }
    if ((D_8007E9E8_hE0E8.h2 & 0x40) && D_801F4100_hE0E8.w50 == 0) {
        func_801D9220_hE0E8(6);
        if (D_801F4100_hE0E8.w10 == 0) {
            func_8003D504_hE0E8(D_801F4350_hE0E8);
            func_8003D504_hE0E8(D_801F4354_hE0E8);
            func_8003D504_hE0E8(D_801F4358_hE0E8);
            D_801F4100_hE0E8.w8 = 1;
            func_801D79C4_hE0E8(1);
            D_801F3190_hE0E8 = 1;
            D_801F4100_hE0E8.w64 = 0;
            return 1;
        }
        if (D_801F4100_hE0E8.w10 == 2) {
            D_8006EBC8_hE0E8.s.b2DE4[0] = D_801F4388_hE0E8;
        }
        D_801F4100_hE0E8.w10--;
        D_801F4100_hE0E8.w4C = 0;
    }
    return 0;
}

extern s32 D_801F4350_hmF710 asm("D_801F4350"); extern s32 D_801F4354_hmF710 asm("D_801F4354"); extern s32 D_801F438C_hmF710 asm("D_801F438C"); extern s32 D_801F4360_hmF710[8] asm("D_801F4360");
void func_8004582C_hmF710(s32) asm("func_8004582C"); s32 func_80044924_hmF710(s32) asm("func_80044924"); s32 func_8003D8F4_hmF710(s32, s32, s32) asm("func_8003D8F4"); void func_80046698_hmF710(s32 *, s32) asm("func_80046698");
void func_801DF710(void) { func_8004582C_hmF710(9); D_801F4350_hmF710 = func_8003D8F4_hmF710(func_80044924_hmF710(6), 0, 6); D_801F4354_hmF710 = func_8003D8F4_hmF710(func_80044924_hmF710(7), 0, 6); D_801F438C_hmF710 = func_8003D8F4_hmF710(func_80044924_hmF710(2), 0, 6); D_801F4360_hmF710[0] = 2; D_801F4360_hmF710[1] = D_801F438C_hmF710; D_801F4360_hmF710[2] = 6; D_801F4360_hmF710[3] = D_801F4350_hmF710; D_801F4360_hmF710[4] = 7; D_801F4360_hmF710[5] = D_801F4354_hmF710; D_801F4360_hmF710[7] = 0; func_80046698_hmF710(D_801F4360_hmF710, 0); }

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_hF7DC;
typedef struct { Ow_hF7DC o[60]; u8 p[180]; u16 k[7][8]; } Al_hF7DC;
extern Al_hF7DC D_8006EBF8_hF7DC asm("D_8006EBF8");
s32 func_801DF7DC(s32 c) {
    s32 n = 0;
    s32 i, k;
    Ow_hF7DC *o = &D_8006EBF8_hF7DC.o[c];
    u16 *b = &D_8006EBF8_hF7DC.o[c].b[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((o->a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    return i;
                }
                n++;
            }
        }
    }
}

typedef struct { s16 x, y, w, h; } Rc_hF874;
typedef struct { u8 p[0x2DE4]; u8 b; } Rr_hF874;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50, w54, w58; } Ty_hF874;
typedef struct { s16 h0, h2, h4, h6; } Q4_hF874;
extern void func_801DF874_hF874(void) asm("func_801DF874");
extern const Rc_hF874 D_801F23AC_hF874 asm("D_801F23AC");
extern void func_801D958C_hF874(s32) asm("func_801D958C");
extern void func_801D85A8_hF874(void) asm("func_801D85A8");
extern s32 D_801F4114_hF874 asm("D_801F4114");
extern void func_801D6618_hF874(s32) asm("func_801D6618");
extern const Rc_hF874 D_801F23CC_hF874 asm("D_801F23CC");
extern s32 func_8003D8F4_hF874(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_801F43D4_hF874 asm("D_801F43D4");
extern void StoreImage2_hF874(Rc_hF874 *, s32) asm("StoreImage2");
extern s32 func_80044DD4_hF874(void) asm("func_80044DD4");
extern s32 D_801F438C_hF874 asm("D_801F438C");
extern void func_80041AEC_hF874(s32) asm("func_80041AEC");
extern void func_80042004_hF874(s32) asm("func_80042004");
extern void func_80041FD4_hF874(s32) asm("func_80041FD4");
extern s32 func_8004208C_hF874(s32, s32, s32) asm("func_8004208C");
extern s32 func_80041F6C_hF874(s32) asm("func_80041F6C");
extern s32 D_801F43C8_hF874 asm("D_801F43C8");
extern s32 D_801F43CC_hF874 asm("D_801F43CC");
extern s32 D_801F4354_hF874 asm("D_801F4354");
extern s32 D_801F4358_hF874 asm("D_801F4358");
extern Ty_hF874 D_801F4100_hF874 asm("D_801F4100");
extern s32 D_801F40D4_hF874 asm("D_801F40D4");
extern u8 D_8006EBC8_hF874[] asm("D_8006EBC8");
extern s32 D_801F4350_hF874 asm("D_801F4350");
extern s32 func_800DD534_hF874(s32, s32, s32, s32, s32) asm("func_800DD534");
extern s32 func_801DF7DC_hF874(s32) asm("func_801DF7DC");
extern s32 D_801F43D0_hF874 asm("D_801F43D0");
extern void func_800DD798_hF874(s32, s32, void *) asm("func_800DD798");
extern u8 D_801F4390_hF874[] asm("D_801F4390");
extern u8 D_801F43B0_hF874[] asm("D_801F43B0");
extern s32 D_801F32A8_hF874 asm("D_801F32A8");
extern s32 D_801F32AC_hF874 asm("D_801F32AC");
extern s32 D_801F32D0_hF874 asm("D_801F32D0");
extern s32 D_801F32CC_hF874 asm("D_801F32CC");
extern s32 D_801F32C8_hF874 asm("D_801F32C8");
extern s32 D_801F32C4_hF874 asm("D_801F32C4");
extern s32 D_801F32C0_hF874 asm("D_801F32C0");
extern s32 D_801F32BC_hF874 asm("D_801F32BC");
extern s32 D_801F32E4_hF874 asm("D_801F32E4");
extern s32 D_801F32E0_hF874 asm("D_801F32E0");
extern Q4_hF874 D_8007E9E8_hF874 asm("D_8007E9E8");
extern void func_800DC498_hF874(s32, s32) asm("func_800DC498");
extern void func_800DC624_hF874(void) asm("func_800DC624");
extern s32 D_801F330C_hF874 asm("D_801F330C");
extern s32 D_801F3308_hF874 asm("D_801F3308");
extern s32 D_801F3318_hF874 asm("D_801F3318");
extern void SetDispMask_hF874(s32) asm("SetDispMask");
void func_801DF874_hF874(void) {
    s32 pad[8];
    Rc_hF874 a = D_801F23AC_hF874;
    Rc_hF874 b;
    s32 r;

    func_801D958C_hF874(1);
    func_801D85A8_hF874();
    r = 0;
    func_801D6618_hF874(D_801F4114_hF874);
    b = D_801F23CC_hF874;
    D_801F43D4_hF874 = func_8003D8F4_hF874(0x8000, 1, 6);
    StoreImage2_hF874(&b, D_801F43D4_hF874);
    while (func_80044DD4_hF874() != 0) {
    }
    func_80041AEC_hF874(D_801F438C_hF874);
    func_80042004_hF874(D_801F438C_hF874);
    func_80041FD4_hF874(D_801F438C_hF874);
    while ((r = func_8004208C_hF874(r, 3, 0x69626C65)) != 0) {
        D_801F43C8_hF874 = func_80041F6C_hF874(r);
    }
    while ((r = func_8004208C_hF874(r, 3, 0x6C706C65)) != 0) {
        D_801F43CC_hF874 = func_80041F6C_hF874(r);
    }
    D_801F4358_hF874 = func_8003D8F4_hF874(0x182, 0, 6);
    D_801F4100_hF874.w40 = 10;
    D_801F40D4_hF874 = 0x80;
    D_801F4100_hF874.w8 = 0;
    D_801F4100_hF874.w28 = 0;
    D_801F4100_hF874.w2C = 0;
    D_801F4100_hF874.w20 = 0;
    D_801F4100_hF874.w24 = 0;
    D_801F4100_hF874.w34 = 0;
    D_801F4100_hF874.w30 = 0;
    D_801F4100_hF874.w4C = 0;
    D_801F4100_hF874.w48 = func_800DD534_hF874(1, ((Rr_hF874 *)(D_801F4100_hF874.w14 + (s32)D_8006EBC8_hF874))->b, D_801F4354_hF874, D_801F4350_hF874, D_801F4358_hF874);
    D_801F43D0_hF874 = func_801DF7DC_hF874(((Rr_hF874 *)(D_801F4100_hF874.w14 + (s32)D_8006EBC8_hF874))->b);
    func_800DD798_hF874(D_801F4100_hF874.w14, D_801F43D0_hF874, D_801F4390_hF874);
    func_800DD798_hF874(D_801F4100_hF874.w14, D_801F43D0_hF874, D_801F43B0_hF874);
    D_801F32A8_hF874 = 1;
    D_801F32AC_hF874 = 1;
    D_801F32D0_hF874 = 0;
    D_801F32CC_hF874 = 0;
    D_801F32C8_hF874 = 0;
    D_801F32C4_hF874 = 0;
    D_801F32C0_hF874 = 0;
    D_801F32BC_hF874 = 0;
    D_801F32E4_hF874 = 0;
    D_801F32E0_hF874 = 0;
    D_801F4100_hF874.w58 = 0;
    D_8007E9E8_hF874.h0 = 0;
    D_8007E9E8_hF874.h2 = 0;
    D_8007E9E8_hF874.h6 = 0;
    func_800DC498_hF874(0x10, 0xB);
    func_800DC624_hF874();
    D_801F330C_hF874 = 0;
    D_801F3308_hF874 = 0;
    D_801F4100_hF874.w10 = 0;
    D_801F3318_hF874 = 0;
    SetDispMask_hF874(0);
}

typedef struct { s16 x, y, w, h; } RFB2C;
extern RFB2C D_801F23CC_hmFB2C asm("D_801F23CC"); extern s32 D_801F43D4_hmFB2C asm("D_801F43D4"); extern s32 D_801F4350_hmFB2C asm("D_801F4350"); extern s32 D_801F4354_hmFB2C asm("D_801F4354"); extern s32 D_801F4358_hmFB2C asm("D_801F4358"); extern s32 D_801F438C_hmFB2C asm("D_801F438C");
void LoadImage_hmFB2C(RFB2C *, s32) asm("LoadImage"); s32 DrawSync_hmFB2C(s32) asm("DrawSync"); void func_8003D504_hmFB2C(s32) asm("func_8003D504"); void func_80041C0C_hmFB2C(s32) asm("func_80041C0C");
void func_801DFB2C(void) { RFB2C r = D_801F23CC_hmFB2C; LoadImage_hmFB2C(&r, D_801F43D4_hmFB2C); DrawSync_hmFB2C(0); func_8003D504_hmFB2C(D_801F43D4_hmFB2C); func_8003D504_hmFB2C(D_801F4350_hmFB2C); func_8003D504_hmFB2C(D_801F4354_hmFB2C); func_8003D504_hmFB2C(D_801F4358_hmFB2C); func_80041C0C_hmFB2C(D_801F438C_hmFB2C); func_8003D504_hmFB2C(D_801F438C_hmFB2C); }

typedef struct { u8 pad[0x28]; s32 a; s32 p2; s32 b; } SFBDC;
typedef struct { u8 pad[0x2B98]; u16 t[1]; } SFBDC2;
extern SFBDC D_801F4100_hmFBDC asm("D_801F4100"); extern s16 *D_801F4358_hmFBDC asm("D_801F4358"); extern SFBDC2 D_8006EBC8_hmFBDC asm("D_8006EBC8");
u16 func_801DFBDC(void) { s32 a0 = D_801F4358_hmFBDC[D_801F4100_hmFBDC.a + D_801F4100_hmFBDC.b]; if (a0 != -1) return D_8006EBC8_hmFBDC.t[a0 & 0x3FFF]; return 0; }

typedef struct { u8 pad[0x28]; s32 a; s32 p2; s32 b; } SFC38;
typedef struct { u8 pad[0x2B98]; u16 t[1]; } SFC38b;
extern SFC38 D_801F4100_hmFC38 asm("D_801F4100"); extern s16 *D_801F4358_hmFC38 asm("D_801F4358"); extern SFC38b D_8006EBC8_hmFC38 asm("D_8006EBC8");
extern s32 D_801F32C4_hmFC38 asm("D_801F32C4"); extern s32 D_801F32C8_hmFC38 asm("D_801F32C8"); extern s32 D_801F330C_hmFC38 asm("D_801F330C"); extern s32 D_801F3314_hmFC38 asm("D_801F3314"); extern s32 D_801F4134_hmFC38 asm("D_801F4134"); extern s16 D_801F4390_hmFC38[] asm("D_801F4390");
s32 func_801DFC38(void) { if (D_801F32C4_hmFC38 != 0) { s32 a0 = D_801F4358_hmFC38[D_801F4100_hmFC38.a + D_801F4100_hmFC38.b]; if (a0 == -1) return 0; return D_8006EBC8_hmFC38.t[a0 & 0x3FFF]; } if (D_801F32C8_hmFC38 != 0) { if (D_801F330C_hmFC38 != 0) return D_801F3314_hmFC38; return D_801F4390_hmFC38[D_801F4134_hmFC38]; } return 0; }

typedef struct { u8 pad[0x28]; s32 a; s32 p2; s32 b; } SFD00;
extern SFD00 D_801F4100_hmFD00 asm("D_801F4100"); extern s16 *D_801F4358_hmFD00 asm("D_801F4358"); extern u8 D_8006EBC8_hmFD00[] asm("D_8006EBC8");
u8 func_801DFD00(void) { s32 a0 = D_801F4358_hmFD00[D_801F4100_hmFD00.a + D_801F4100_hmFD00.b]; if (a0 != -1) return D_8006EBC8_hmFD00[(a0 & 0x3FFF) + 0x2D18]; return 0; }

typedef struct { u8 pad[0x2B98]; u16 t[1]; } S5D58;
extern s16 *D_801F4358_hmFD58 asm("D_801F4358"); extern S5D58 D_8006EBC8_hmFD58 asm("D_8006EBC8");
u16 func_801DFD58(s32 a0) { a0 = D_801F4358_hmFD58[a0]; if (a0 != -1) return D_8006EBC8_hmFD58.t[a0 & 0x3FFF]; return 0; }

extern s16 *D_801F4358_hmFD9C asm("D_801F4358"); extern u8 D_8006EBC8_hmFD9C[] asm("D_8006EBC8");
u8 func_801DFD9C(s32 a0) { a0 = D_801F4358_hmFD9C[a0]; if (a0 != -1) return D_8006EBC8_hmFD9C[(a0 & 0x3FFF) + 0x2D18]; return 0; }

extern s32 D_801F4350_b26 asm("D_801F4350");

s32 func_801DFDDC(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x2C) + D_801F4350_b26)) + 0x12) & 0xF;
}

extern s32 D_801F4350_b27 asm("D_801F4350");

s32 func_801DFE08(s32 arg0) {
    return *(u8 *)((u8 *)(((arg0 * 0x2C) + D_801F4350_b27)) + 6) - 1;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23C0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23C4);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23C8);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F23CC);

typedef struct { u8 p[0x20]; u16 h20, h22, h24, h26, h28; u8 p1[6]; u16 h30[8]; u16 h40[0x34]; s32 wA8, wAC; u8 p2[0x1C]; } Ch_hFE34;
typedef struct { u8 p[0x37A4]; u8 b37A4[0x10]; } Fl_hFE34;
extern Ch_hFE34 D_8006EBC8_hFE34[] asm("D_8006EBC8");
extern void func_800DD6F0_hFE34(s32) asm("func_800DD6F0");
extern s32 func_800DCA94_hFE34(s32, s32) asm("func_800DCA94");
extern void func_800DCADC_hFE34(s32, s32, s32) asm("func_800DCADC");
void func_801DFE34(s32 a) {
    s32 k = 0;
    s32 t[6] = { 3, 6, 7, 2, 5, 4 };
    s32 i, j, n, id;
    u16 v;
    u16 *f = D_8006EBC8_hFE34[a].h30;
    u16 *h = D_8006EBC8_hFE34[a].h40;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((f[i] >> j) & 1) {
                v = h[k];
                if (!(v & 0x4000)) {
                    id = v & 0x3FFF;
                    if (id != 0 && id < 0x80) {
                        h[k] = v & 0xC000;
                        if (!((((Fl_hFE34 *)D_8006EBC8_hFE34)->b37A4[id >> 3] >> (id & 7)) & 1)) {
                            func_800DD6F0_hFE34(id);
                        } else {
                            n = 0;
                            while (n < func_800DCA94_hFE34(a, k)) {
                                func_800DD6F0_hFE34(id);
                                n++;
                            }
                            func_800DCADC_hFE34(a, k, 0);
                        }
                    }
                }
                k++;
            }
        }
    }
}

typedef struct { u8 b0, b1; u8 p[0x2E]; u16 h30[8]; u16 h40[0x46]; } Pc_hFFE0;
typedef struct { u8 p[0x2DE4]; u8 b; } Rr_hFFE0;
typedef struct { s32 w0; u8 b4, b5; u8 p[0x26]; } El_hFFE0;
extern void func_801DFFE0_hFFE0(s32, s32, s32, s32, s32) asm("func_801DFFE0");
extern const s32 D_801F23EC_hFFE0[7] asm("D_801F23EC");
extern s32 D_801F4114_hFFE0 asm("D_801F4114");
extern Pc_hFFE0 D_8006EBC8_hFFE0[] asm("D_8006EBC8");
extern s32 func_801DFC38_hFFE0(void) asm("func_801DFC38");
extern s32 func_801DFE08_hFFE0(s32) asm("func_801DFE08");
extern s32 func_801DFDDC_hFFE0(s32) asm("func_801DFDDC");
extern El_hFFE0 *D_801F4350_hFFE0 asm("D_801F4350");
extern void func_801D68BC_hFFE0(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
void func_801DFFE0_hFFE0(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 t[7] = {3, 6, 7, 2, 5, 4, 9};
    u16 *p, *q;
    s32 n = 0;
    s32 u, v;
    s32 i, j, k, m, f, id, col, w;

    p = D_8006EBC8_hFFE0[((Rr_hFFE0 *)(D_801F4114_hFFE0 + (s32)D_8006EBC8_hFFE0))->b].h30;
    q = D_8006EBC8_hFFE0[((Rr_hFFE0 *)(D_801F4114_hFFE0 + (s32)D_8006EBC8_hFFE0))->b].h40;
    u = func_801DFE08_hFFE0(func_801DFC38_hFFE0());
    v = func_801DFDDC_hFFE0(func_801DFC38_hFFE0());
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((p[i] >> j) & 1) {
                w = q[n];
                if (!(w & 0x4000)) {
                    col = 0x303030;
                    id = w & 0x3FFF;
                    if (func_801DFC38_hFFE0() != 0 && i >= u - v && i <= u + v) {
                        col = 0x4040A0;
                    }
                    if (i == c) {
                        col = 0xA0A0A0;
                    }
                    if (id != 0) {
                        if (D_801F4350_hFFE0[id].w0 & 0x200) {
                            m = D_8006EBC8_hFFE0[((Rr_hFFE0 *)(D_801F4114_hFFE0 + (s32)D_8006EBC8_hFFE0))->b].b1;
                        } else {
                            m = D_801F4350_hFFE0[id].b5;
                        }
                        for (k = 2; k < 8; k++) {
                            if ((m >> k) & 1) {
                                f = k - 2;
                            }
                        }
                        if ((m & 0xFC) == 0xFC) {
                            f = 6;
                        }
                        func_801D68BC_hFFE0(i * 18 + a, b + j * 9, d, t[f], e, 0, col);
                    } else {
                        func_801D68BC_hFFE0(i * 18 + a, b + j * 9, d, 8, e, 0, col);
                    }
                }
                n++;
            }
        }
    }
}

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_h02F4;
typedef struct { Ow_h02F4 o[60]; u8 p[180]; u16 k[7][8]; } Al_h02F4;
extern Al_h02F4 D_8006EBF8_h02F4 asm("D_8006EBF8");
/* Flag every element slot of character c that is no longer unlocked. */
void func_801E02F4(s32 c) {
    s32 n = 0;
    s32 i, k;
    s32 z = c * 204;
    Al_h02F4 *p = &D_8006EBF8_h02F4;
    u16 *b = (u16 *)(z + (s32)&D_8006EBF8_h02F4.o[0].b[0]);
    u16 *k0;
    u16 *a;

    for (i = 0, k0 = &D_8006EBF8_h02F4.k[c][0], a = (u16 *)(z + (s32)p); i < 8; k0++, i++, a++) {
        for (k = 0; k < 11; k++) {
            if ((*a >> k) & 1) {
                if (!((*k0 >> k) & 1)) {
                    b[n] |= 0x4000;
                }
                n++;
            }
        }
    }
}

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_h03B0;
typedef struct { Ow_h03B0 o[60]; u8 p[180]; u16 k[7][8]; } Al_h03B0;
extern Al_h03B0 D_8006EBF8_h03B0 asm("D_8006EBF8");
s32 func_801E03B0(s32 c) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &D_8006EBF8_h03B0.o[c].a[0];
    u16 *b = &D_8006EBF8_h03B0.o[c].b[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000)) {
                    r = i;
                }
                n++;
            }
        }
    }
    return r;
}

typedef struct { u32 w[4]; } T044C;
typedef struct { s32 x0; u8 p[1]; u8 b5; u8 pad[0x2C - 6]; } U044C;
typedef struct { u8 p; u8 b1; u8 pad[0xCA]; } V044C;
extern T044C *D_801F4354_hm044C asm("D_801F4354"); extern U044C *D_801F4350_hm044C asm("D_801F4350"); extern V044C D_8006EBC8_hm044C[] asm("D_8006EBC8");
s32 func_801E044C(s32 a0, s32 a1) { s32 r = 0; U044C *p; if (a0 < 32) { r = (D_801F4354_hm044C[a1].w[0] >> a0) & 1; } else if ((D_801F4354_hm044C[a1].w[1] >> (a0 - 32)) & 1) { r = 1; } if (D_801F4350_hm044C[a1].x0 < 0 && D_801F4350_hm044C[a1].b5 != D_8006EBC8_hm044C[a0].b1) r = 0; return r; }

typedef struct { u8 p[6]; u8 b6; u8 p2[11]; u8 b12; u8 p3[25]; } Ch_h0518;
extern Ch_h0518 *D_801F4350_h0518 asm("D_801F4350");
s32 func_801E0518(s32 i, s32 n) {
if (i != 0) {
s32 m = D_801F4350_h0518[i].b6;
u8 v = D_801F4350_h0518[i].b12;
if ((n + 1) < m - (v >> 4) || m + (v & 0xF) < (n + 1)) {
return 0;
}
}
return 1;
}

typedef struct { u16 a[8]; u16 b[0x5E]; } Ow_h057C;
typedef struct { Ow_h057C o[60]; u8 p[180]; u16 k[7][8]; } Al_h057C;
extern Al_h057C D_8006EBF8_h057C asm("D_8006EBF8");
s32 func_801E057C(s16 c, s16 id) {
    s32 n = 0;
    s32 r = 0;
    s32 i, k;
    u16 *a = &D_8006EBF8_h057C.o[c].a[0];
    u16 *b = &D_8006EBF8_h057C.o[c].b[0];

    for (i = 0; i < 8; i++) {
        for (k = 0; k < 11; k++) {
            if ((a[i] >> k) & 1) {
                if (!(b[n] & 0x4000) && (b[n] & 0x3FFF) == id) {
                    r++;
                }
                n++;
            }
        }
    }
    return r;
}

typedef struct { u8 p[5]; u8 b5; u8 p1[38]; } En_h0630;
typedef struct { u8 p[0xC]; u8 bC, bD, bE, bF; } Em_h0630;
typedef struct { u8 b0, b1; u8 p[0xCA]; } Eq_h0630;
extern Eq_h0630 D_8006EBC8_h0630[] asm("D_8006EBC8");
extern En_h0630 *D_801F4350_h0630 asm("D_801F4350");
extern Em_h0630 *D_801F4354_h0630 asm("D_801F4354");
extern s32 func_801E057C_h0630(s32, s32) asm("func_801E057C");
s32 func_801E0630(s16 a, s16 b)
{
  s32 n = 0;
  unsigned int r;
  s32 t;
  if (b == 0)
  {
    return -200;
  }
  r = func_801E057C_h0630(a, b);
  switch (D_8006EBC8_h0630[a].b1 & 0xFC)
  {
    case 0x4:
      t = D_801F4350_h0630[b].b5;
      if (t & 0x4)
    {
      n = 10;
    }
      if (t & 0x40)
    {
      n = -10;
    }
      break;

    case 0x8:
      t = D_801F4350_h0630[b].b5;
      if (t & 0x8)
    {
      n = 10;
    }
      if (t & 0x10)
    {
      n = -10;
    }
      break;

    case 0x10:
      t = D_801F4350_h0630[b].b5;
      if (t & 0x10)
    {
      n = 10;
    }
      if (t & 0x8)
    {
      n = -10;
    }
      break;

    case 0x20:
      t = D_801F4350_h0630[b].b5;
      if (t & 0x20)
    {
      n = 10;
    }
      if (t & 0x80)
    {
      n = -10;
    }
      break;

    case 0x40:
      t = D_801F4350_h0630[b].b5;
      if (t & 0x40)
    {
      n = 10;
    }
      if (t & 0x4)
    {
      n = -10;
    }
      break;

    case 0x80:
      t = D_801F4350_h0630[b].b5;
      if (t & 0x80)
    {
      n = 10;
    }
      if (t & 0x20)
    {
      n = -10;
    }
      break;

  }

  if (r == 0)
  {
    return D_801F4354_h0630[b].bC + n;
  }
  if (r == 1)
  {
    if (D_801F4350_h0630 || r)
    {
      return D_801F4354_h0630[b].bD + n;
    }
    else
    {
      return D_801F4354_h0630[b].bD + n;
    }
  }
  return -100;
}

extern u8 D_801F4400_h08D8[] asm("D_801F4400");
extern s16 *D_801F43E0_h08D8[] asm("D_801F43E0");
extern s16 func_801DFD58_h08D8(s16) asm("func_801DFD58");
extern s32 func_801E0630_h08D8(s16, s16) asm("func_801E0630");
/* Sort list b by value, largest first. */
void func_801E08D8(s16 a, s16 b) {
    s32 i, j;
    s16 u, v;
    s32 x, y;
    s16 t;

    for (i = 0; i < D_801F4400_h08D8[b] - 1; i++) {
        for (j = i; j < D_801F4400_h08D8[b]; j++) {
            u = func_801DFD58_h08D8(D_801F43E0_h08D8[b][i]);
            v = func_801DFD58_h08D8(D_801F43E0_h08D8[b][j]);
            x = func_801E0630_h08D8(a, u);
            y = func_801E0630_h08D8(a, v);
            if (x < y) {
                t = D_801F43E0_h08D8[b][i];
                D_801F43E0_h08D8[b][i] = D_801F43E0_h08D8[b][j];
                D_801F43E0_h08D8[b][j] = t;
            }
        }
    }
}

typedef struct { u8 p[6]; u8 b6; u8 pad[0x2C - 7]; } S0A54;
extern S0A54 *D_801F4350_hm0A54 asm("D_801F4350"); extern u16 *D_801F43E0_hm0A54[] asm("D_801F43E0"); extern u8 D_801F4400_hm0A54[] asm("D_801F4400"); u16 func_801DFD58_hm0A54(s32) asm("func_801DFD58");
void func_801E0A54(void) { s32 i; for (i = 0; i < 0xC0; i++) { u16 v = func_801DFD58_hm0A54(i); if ((u16)(v - 1) < 0x7F) { s32 k = D_801F4350_hm0A54[(s16)v].b6 - 1; if (k >= 0) { D_801F43E0_hm0A54[k][D_801F4400_hm0A54[k]] = i; D_801F4400_hm0A54[k]++; } } } }

typedef struct { s32 w0; u8 p[0x28]; } Im_h0B28;
extern u8 D_801F4400_h0B28[] asm("D_801F4400");
extern s16 *D_801F43E0_h0B28[] asm("D_801F43E0");
extern Im_h0B28 *D_801F4350_h0B28 asm("D_801F4350");
extern s16 func_801DFD58_h0B28(s16) asm("func_801DFD58");
extern s32 func_801E044C_h0B28(s16, s16) asm("func_801E044C");
extern s32 func_801E0518_h0B28(s16, s16) asm("func_801E0518");
extern s32 func_801DFD9C_h0B28(s16) asm("func_801DFD9C");
extern s32 func_801E057C_h0B28(s16, s16) asm("func_801E057C");
/* Find an element that fits slot level b, searching neighbouring levels if c is set. */
s16 func_801E0B28(s16 a, s16 b, s16 c) {
    s32 d = 0;
    s32 n = d;
    s32 idx = b;
    s32 i, k;
    s16 v;

    do {
    for (i = 0; i < D_801F4400_h0B28[idx]; i++) {
        v = func_801DFD58_h0B28(D_801F43E0_h0B28[idx][i]);
        if (func_801E044C_h0B28(a, v) != 0 && func_801E0518_h0B28(v, b) != 0) {
            k = 5;
            if (!(D_801F4350_h0B28[v].w0 & 0x30)) {
                k = 1;
            }
            if (func_801DFD9C_h0B28(D_801F43E0_h0B28[idx][i]) >= k && func_801E057C_h0B28(a, v) < 2) {
                return v;
            }
        }
    }
        if (c == 0) {
            break;
        }
        do {
        if (d == 0) {
            d = 1;
            n += d;
        } else if (d == 1) {
            d = -1;
        } else if (d == -1) {
            d = 1;
            n += d;
        }


            idx = b + d * n;
            if (idx >= 0 && idx < 8) {
                break;
            }
            if (n >= 9) {
                return 0;
            }
        } while (1);
    } while (1);
    return 0;
}

typedef struct { u8 p[0x30]; u16 h30[8]; u16 h40[0x46]; } Ch_h0D34;
typedef struct { s32 w0; u8 p[0x28]; } Im_h0D34;
extern Ch_h0D34 D_8006EBC8_h0D34[] asm("D_8006EBC8");
extern Im_h0D34 *D_801F4350_h0D34 asm("D_801F4350");
extern void func_801DFE08_h0D34(s16) asm("func_801DFE08");
extern void func_801DFDDC_h0D34(s16) asm("func_801DFDDC");
extern void func_801E08D8_h0D34(s32, s32) asm("func_801E08D8");
extern s16 func_801E0B28_h0D34(s32, s32, s16) asm("func_801E0B28");
extern s32 func_800DD68C_h0D34(s16) asm("func_800DD68C");
extern s32 func_800DCADC_h0D34(s16, s32, s32) asm("func_800DCADC");
s32 func_801E0D34(s16 a, s16 lv, s16 f) {
    s32 n = 0;
    s32 i, j, k;
    s16 r;
    u16 *p, *q;

    func_801DFE08_h0D34(r);
    func_801DFDDC_h0D34(r);

    p = D_8006EBC8_h0D34[a].h30;
    q = D_8006EBC8_h0D34[a].h40;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((p[i] >> j) & 1) {
                if (!(q[n] & 0x4000) && i == lv && !(q[n] & 0x3FFF)) {
                    func_801E08D8_h0D34(a, i);
                    r = func_801E0B28_h0D34(a, i, f);
                    if (r != 0) {
                        q[n] |= r;
                        if (!(D_801F4350_h0D34[r].w0 & 0x30)) {
                            func_800DD68C_h0D34(r);
                        } else {
                            for (k = 0; k < 5; k++) {
                                if (func_800DD68C_h0D34(r) == 0) {
                                    break;
                                }
                            }
                            func_800DCADC_h0D34(a, n, k);
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

typedef struct { u8 p[0x2DE4]; u8 b2DE4[4]; u8 n[8][16]; } Sg_h0F34;
typedef struct { u8 p[0x14]; s32 w14; u8 p1[0x30]; s32 w48; } Me_h0F34;
extern u8 D_801F4400_h0F34[] asm("D_801F4400");
extern void *D_801F43E0_h0F34[] asm("D_801F43E0");
extern void *func_8003D8F4_h0F34(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h0F34(void *) asm("func_8003D504");
extern Sg_h0F34 D_8006EBC8_h0F34 asm("D_8006EBC8");
extern Me_h0F34 D_801F4100_h0F34 asm("D_801F4100");
extern void func_801DFE34_h0F34(s32) asm("func_801DFE34");
extern s32 func_800DD534_h0F34(s32, s32, s32, s32, s32) asm("func_800DD534");
extern s32 D_801F4354_h0F34 asm("D_801F4354");
extern s32 D_801F4350_h0F34 asm("D_801F4350");
extern s32 D_801F4358_h0F34 asm("D_801F4358");
extern void func_801E0A54_h0F34() asm("func_801E0A54");
extern void func_801E0D34_h0F34(s16, s16, s32) asm("func_801E0D34");
extern void func_801D9220_h0F34(s32) asm("func_801D9220");
void func_801E0F34(s32 a) {
    s32 i, n;

    for (i = 0; i < 8; i++) {
        D_801F43E0_h0F34[i] = func_8003D8F4_h0F34(0x100, 0, 6);
        D_801F4400_h0F34[i] = 0;
    }
    n = D_8006EBC8_h0F34.b2DE4[D_801F4100_h0F34.w14];
    if (a == 0) {
        func_801DFE34_h0F34(n);
        D_801F4100_h0F34.w48 = func_800DD534_h0F34(1, n, D_801F4354_h0F34, D_801F4350_h0F34, D_801F4358_h0F34);
    }
    func_801E0A54_h0F34();
    for (i = 7; i >= 0; i--) {
        func_801E0D34_h0F34(n, i, 0);
    }
    for (i = 7; i >= 0; i--) {
        func_801E0D34_h0F34(n, i, 1);
    }
    for (i = 0; i < 8; i++) {
        func_8003D504_h0F34(D_801F43E0_h0F34[i]);
    }
    func_801D9220_h0F34(0x17);
}

typedef struct { u8 p[0x2DE4]; u8 b2DE4[3]; } Sv7_h1088;
extern void *D_801F43E0_h1088[] asm("D_801F43E0");
extern u8 D_801F4400_h1088[] asm("D_801F4400");
extern void *func_8003D8F4_h1088(s32, s32, s32) asm("func_8003D8F4");
extern Sv7_h1088 D_8006EBC8_h1088 asm("D_8006EBC8");
extern void func_801DFE34_h1088(s32) asm("func_801DFE34");
extern s32 func_800DD534_h1088(s32, s32, s32, s32, s32) asm("func_800DD534");
extern s32 D_801F4354_h1088 asm("D_801F4354");
extern s32 D_801F4350_h1088 asm("D_801F4350");
extern s32 D_801F4358_h1088 asm("D_801F4358");
extern s32 D_801F4148_h1088 asm("D_801F4148");
extern void func_801E0A54_h1088() asm("func_801E0A54");
extern void func_801E0D34_h1088(s32, s16, s32) asm("func_801E0D34");
extern void func_8003D504_h1088(void *) asm("func_8003D504");
extern void func_801D9220_h1088(s32) asm("func_801D9220");
void func_801E1088(s32 a) {
    s32 i, j;
    s32 c;

    for (i = 0; i < 8; i++) {
        D_801F43E0_h1088[i] = func_8003D8F4_h1088(0x100, 0, 6);
        D_801F4400_h1088[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        c = D_8006EBC8_h1088.b2DE4[i];
        if (a == 0 && c != 0xFF) {
            func_801DFE34_h1088(c);
        }
    }
    c = D_8006EBC8_h1088.b2DE4[0];
    D_801F4148_h1088 = func_800DD534_h1088(1, c, D_801F4354_h1088, D_801F4350_h1088, D_801F4358_h1088);
    func_801E0A54_h1088();
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            c = D_8006EBC8_h1088.b2DE4[j];
            if (c != 0xFF) {
                func_801E0D34_h1088(c, i, 0);
            }
        }
    }
    for (i = 7; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            c = D_8006EBC8_h1088.b2DE4[j];
            if (c != 0xFF) {
                func_801E0D34_h1088(c, i, 1);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        func_8003D504_h1088(D_801F43E0_h1088[i]);
    }
    func_801D9220_h1088(0x17);
}

extern char D_80071A80_h1254[] asm("D_80071A80");
void strcpy_h1254(char *, char *) asm("strcpy");
void strcat_h1254(char *, char *) asm("strcat");
void func_801E1254(char *s) {
    char a[8];
    char b[0x18];
    char c[0x20];

do {
    a[0] = 0x81;
    a[1] = 0;
    strcpy_h1254(b, D_80071A80_h1254);
    b[3] = 0;
    strcpy_h1254(c, a);
} while (0);
    strcat_h1254(c, b);
    strcat_h1254(c, s);
    strcpy_h1254(s, c);
}

typedef struct { s16 x, y, w, h; } R12DC;
typedef struct { R12DC r; u8 pad[0x4090 - 8]; } S12DC;
extern s32 D_801F4100_hm12DC[] asm("D_801F4100"); extern s32 D_801F32AC_hm12DC asm("D_801F32AC"); extern s32 D_801F32A8_hm12DC asm("D_801F32A8"); extern S12DC D_8007EE88_hm12DC[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E12DC(void) { D_801F4100_hm12DC[8] = 0xB; D_801F32AC_hm12DC = 1; D_801F32A8_hm12DC = 0; SETR(&D_8007EE88_hm12DC[0].r, 0xFA, 0, 0x106, 0x1C0); SETR(&D_8007EE88_hm12DC[1].r, 0xFA, 0, 0x106, 0x1C0); D_801F4100_hm12DC[0x16] = 1; D_801F4100_hm12DC[0x17] = 1; D_801F4100_hm12DC[0x18] = 5; }
#undef SETR

extern s32 D_801F32E0_b28 asm("D_801F32E0");
extern s32 D_801F32E4_b28 asm("D_801F32E4");

void func_801E134C(void) {
    D_801F32E4_b28 = 3;
    D_801F32E0_b28 = 1;
}

extern s32 D_801F32E0_hm1368 asm("D_801F32E0"); extern s32 D_801F32E4_hm1368 asm("D_801F32E4"); void func_801E12DC_hm1368(void) asm("func_801E12DC");
void func_801E1368(void) { if (D_801F32E0_hm1368 != 0) { if (D_801F32E4_hm1368 == 0) { D_801F32E0_hm1368 = 0; func_801E12DC_hm1368(); } else { D_801F32E4_hm1368--; } } }

extern s32 D_801F4100_hm13B4[] asm("D_801F4100"); extern s32 D_801F43B0_hm13B4 asm("D_801F43B0"); s32 func_800DD798_hm13B4(s32, s32, s32 *) asm("func_800DD798");
s32 func_801E13B4(s32 a0, s32 a1) { switch (a1) { case 0: while (1) { if (func_800DD798_hm13B4(D_801F4100_hm13B4[5], a0, &D_801F43B0_hm13B4) != 0) return a0; if (--a0 < 0) a0 = 7; } case 1: while (1) { if (func_800DD798_hm13B4(D_801F4100_hm13B4[5], a0, &D_801F43B0_hm13B4) != 0) return a0; if (++a0 >= 8) a0 = 0; } } return a0; }

extern s32 D_801F43D0_hm1470 asm("D_801F43D0"); extern s32 D_801F32D0_hm1470 asm("D_801F32D0"); extern s32 D_801F32D4_hm1470 asm("D_801F32D4"); extern s32 D_801F32E8_hm1470 asm("D_801F32E8"); extern s32 D_801F4114_hm1470 asm("D_801F4114"); extern s32 D_801F4390_hm1470 asm("D_801F4390"); extern s32 D_801F4100_hm1470[] asm("D_801F4100");
void func_801D9220_hm1470(s32) asm("func_801D9220"); void func_800DD798_hm1470(s32, s32, s32 *) asm("func_800DD798");
void func_801E1470(s32 a0, s32 a1) { s32 old = D_801F43D0_hm1470; D_801F43D0_hm1470 = a0; if (a0 != old) { D_801F32D0_hm1470 = 1; D_801F32D4_hm1470 = a1; func_801D9220_hm1470(0xC); } else { func_800DD798_hm1470(D_801F4114_hm1470, a0, &D_801F4390_hm1470); func_801D9220_hm1470(1); D_801F32E8_hm1470 = 1; } D_801F4100_hm1470[0x16] = 1; D_801F4100_hm1470[0x17] = 1; D_801F4100_hm1470[0x18] = 2; D_801F4100_hm1470[9] = 0; }

typedef struct { u8 b0, b1; u8 p[0x3E]; u16 h40[0x46]; } Pc_h150C;
typedef struct { Pc_h150C pc[0x39]; u8 q[0x78]; u8 b2DE4[8]; } Sv_h150C;
typedef struct { u8 p[0x10]; s32 w10, w14; u8 q[0xC]; s32 w24; u8 r[8]; s32 w30[3]; } Mu_h150C;
typedef struct { s32 w0; u8 b4, b5, b6; u8 p[0x25]; } It_h150C;
extern s32 D_801F32A8_h150C asm("D_801F32A8");
extern s32 func_801D9620_h150C(void) asm("func_801D9620");
extern s32 func_80022238_h150C(s32, s32) asm("func_80022238");
extern void func_801D68BC_h150C(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern Mu_h150C D_801F4100_h150C asm("D_801F4100");
extern s32 D_801F4000_h150C[] asm("D_801F4000");
extern s32 D_8007EE0C_h150C asm("D_8007EE0C");
extern void func_801D6D60_h150C(s32, s32, s32, s32, s32) asm("func_801D6D60");
extern s32 func_80029684_h150C(char *, const char *, ...) asm("func_80029684");
const char D_801F2408_h150C[4] asm("D_801F2408") = "%d\0\n"; /* text goes on after the terminator */
extern s32 D_801F43D0_h150C asm("D_801F43D0");
extern s32 D_801F43C8_h150C asm("D_801F43C8");
extern s32 D_801F32F4_h150C asm("D_801F32F4");
extern s32 D_801F32F8_h150C asm("D_801F32F8");
extern void func_801D6300_h150C(s32, s32, char *, s32) asm("func_801D6300");
extern void func_801DFFE0_h150C(s32, s32, s32, s32, s32) asm("func_801DFFE0");
extern s32 func_800DD878_h150C(s32, s32, s32) asm("func_800DD878");
extern s32 D_801F32CC_h150C asm("D_801F32CC");
extern s32 D_801F32BC_h150C asm("D_801F32BC");
extern s16 D_801F4390_h150C[] asm("D_801F4390");
extern void func_801D9080_h150C(s32, s32, s32) asm("func_801D9080");
extern s32 D_801F32C4_h150C asm("D_801F32C4");
extern s32 func_801DFBDC_h150C(void) asm("func_801DFBDC");
extern s32 func_801E0518_h150C(s32, s32) asm("func_801E0518");
extern s32 D_801F330C_h150C asm("D_801F330C");
extern s32 D_801F3310_h150C asm("D_801F3310");
extern Sv_h150C D_8006EBC8_h150C asm("D_8006EBC8");
extern It_h150C *D_801F4350_h150C asm("D_801F4350");
extern s32 D_801F32D0_h150C asm("D_801F32D0");
extern char *func_801D6860_h150C(s32, s32) asm("func_801D6860");
extern char *strcpy_h150C(char *, char *) asm("strcpy");
extern void func_801E1254_h150C(char *) asm("func_801E1254");
extern s32 func_801D5440_h150C(char *) asm("func_801D5440");
extern s32 D_801F409C_h150C asm("D_801F409C");
extern s32 func_800DCA94_h150C(s32, s32) asm("func_800DCA94");
extern void func_801D57C4_h150C(char *, s32, s32, s32) asm("func_801D57C4");
extern s32 D_801F32EC_h150C asm("D_801F32EC");
extern s32 D_801F32F0_h150C asm("D_801F32F0");
extern void func_801D6A70_h150C(s32, s32, s32, s32) asm("func_801D6A70");
extern void func_801D6B6C_h150C(s32, s32, s32, s32) asm("func_801D6B6C");
/* Draw the element list of the open character's grid column. */
void func_801E150C(void) {
    char lv[0x10];
    char name[0x70];
    s32 i, j, kind, x, y, pos, x2, y2, col, id, w, diff, cx, n, tens, ones, flags, k, yo, lvl, c, r, kk;
    Mu_h150C *p;

    if (D_801F32A8_h150C == 0) {
        return;
    }
    if (func_801D9620_h150C() == -1) {
        func_801D68BC_h150C(0x14, 0x195, D_801F4000_h150C[0], func_80022238_h150C(0, 4) + 0x7C, D_8007EE0C_h150C + 0x14, 0, 0x808080);
        func_801D68BC_h150C(0xC6, 0x195, D_801F4000_h150C[0], func_80022238_h150C(0, 5) + 0x7C, D_8007EE0C_h150C + 0x14, 0, 0x808080);
    }
    if (D_801F4100_h150C.w14 == 0) {
        func_801D6D60_h150C(3, 0x10, 0, D_8007EE0C_h150C + 0x28, 0x404040);
    } else if (D_801F4100_h150C.w14 >= 0) {
        if (D_801F4100_h150C.w14 < 3) {
            func_801D6D60_h150C(D_801F4100_h150C.w14, 0x10, 0, D_8007EE0C_h150C + 0x28, 0x404040);
        }
    }
    func_80029684_h150C(lv, D_801F2408_h150C, D_801F43D0_h150C + 1);
    func_801D68BC_h150C(D_801F32F4_h150C, D_801F32F8_h150C, D_801F4000_h150C[0], 0x38, D_8007EE0C_h150C + 0x14, 0, 0x808080);
    func_801D6300_h150C(D_801F32F4_h150C + 0x5C, D_801F32F8_h150C - 2, lv, D_8007EE0C_h150C + 0x14);
    func_801DFFE0_h150C(D_801F32F4_h150C + 0x28, D_801F32F8_h150C + 0x12, D_801F43D0_h150C, D_801F43C8_h150C, D_8007EE0C_h150C + 0x14);
    for (i = 0; i < 11; i++) {
        kind = 0;
        yo = i * 24 + 0xF;
        x = (D_801F32F4_h150C + 0xC) + D_801F32CC_h150C;
        y = D_801F32F8_h150C + yo + 0x6E;
        y2 = D_801F32F8_h150C + yo + 0x73;
        r = func_800DD878_h150C(D_801F4100_h150C.w14, D_801F43D0_h150C, i);
        do { /* FAKE: scheduling barrier */
        } while (0);
        kk = D_801F4100_h150C.w10;
        x2 = x + 0x18;
        col = 0x909090;
        pos = r;
        if (i == D_801F4100_h150C.w30[kk] && D_801F32BC_h150C == 0) {
            col = 0x7A6AA5;
        }
        id = D_801F4390_h150C[i];
        if (id == 0) {
            func_801D9080_h150C(x, y, D_8007EE0C_h150C + 0x14);
        }
        if (id > 0) {
            if (D_801F32C4_h150C && func_801E0518_h150C(func_801DFBDC_h150C(), D_801F43D0_h150C) == 0) {
                col = 0x404041;
            }
            if (D_801F330C_h150C && func_801E0518_h150C(id, D_801F3310_h150C) == 0) {
                col = 0x404041;
            }
            if (D_801F4350_h150C[D_8006EBC8_h150C.pc[D_8006EBC8_h150C.b2DE4[D_801F4100_h150C.w14]].h40[pos] & 0x3FFF].w0 & 0x200) {
                col = 0x404041;
            }
            if (D_801F32D0_h150C == 0 && D_801F4100_h150C.w24 >= i) {
                strcpy_h150C(name, func_801D6860_h150C(4, id));
                if (id >= 0xC7 && id <= 0xC9) {
                    func_801E1254_h150C(name);
                }
                w = func_801D5440_h150C(name);
                lvl = D_801F4350_h150C[id].b6 - 1;
                diff = D_801F43D0_h150C - lvl;
                if (id == 0xEE) {
                    diff = 0;
                }
                if (diff) {
                    k = 1;
                    if (diff < 0) {
                        k = 2;
                    }
                    w += 0x10;
                    cx = x2 + (0x80 - w) / 2;
                    cx += w;
                    func_801D68BC_h150C(cx - 0x10, y2, D_801F409C_h150C, k, D_8007EE0C_h150C + 0x14, 0, col);
                    func_801D68BC_h150C(cx - 8, y2, D_801F409C_h150C, (diff >= 0 ? diff + 2 : -diff + 2), D_8007EE0C_h150C + 0x14, 0, col);
                }
                if ((D_801F4350_h150C[id].w0 & 0x30) == 0x10) {
                    n = func_800DCA94_h150C(D_8006EBC8_h150C.b2DE4[D_801F4100_h150C.w14], pos);
                    tens = n / 10;
                    ones = n - tens * 10;
                    func_801D68BC_h150C(x2 + 0x80, y2, D_801F409C_h150C, 0xA, D_8007EE0C_h150C + 0x10, 0, col);
                    if (tens) {
                        func_801D68BC_h150C(x2 + 0x88, y2, D_801F409C_h150C, tens + 0xB, D_8007EE0C_h150C + 0x10, 0, col);
                    }
                    func_801D68BC_h150C(x2 + 0x90, y2, D_801F409C_h150C, ones + 0xB, D_8007EE0C_h150C + 0x10, 0, col);
                }
                func_801D57C4_h150C(name, x2 + (0x80 - w) / 2, y2, col);
            }
            if (D_801F4350_h150C[id].w0 & 0x200) {
                flags = D_8006EBC8_h150C.pc[D_8006EBC8_h150C.b2DE4[D_801F4100_h150C.w14]].b1;
            } else {
                flags = D_801F4350_h150C[id].b5;
            }
            for (j = 2; j < 8; j++) {
                if ((flags >> j) & 1) {
                    kind = j - 2;
                }
            }
            if ((flags & 0xFC) == 0xFC) {
                kind = 7;
            }
            c = col;
            if (c == 0x7A6AA5) { /* both arms are the same in the original */
                c = 0x808080;
            } else {
                c = 0x808080;
            }
            func_801D68BC_h150C(x, y, D_801F4000_h150C[kind + 1], 3, D_8007EE0C_h150C + 0x14, 0, c);
        }
    }
    if (D_801F4100_h150C.w24 < 11) {
        D_801F4100_h150C.w24++;
    }
    p = &D_801F4100_h150C;
    do { /* FAKE: scheduling barrier */
    } while (0);
    if (p->w10 && D_801F32BC_h150C == 0 && D_801F32D0_h150C == 0) {
        if (D_801F330C_h150C) {
            func_801D6A70_h150C(D_801F32EC_h150C - 0x2A, D_801F32F0_h150C + p->w30[1] * 24 + 0x7C, 1, D_8007EE0C_h150C + 0x10);
            if (D_801F43D0_h150C == D_801F3310_h150C) {
                func_801D6B6C_h150C(D_801F32EC_h150C - 0x30, D_801F32F0_h150C + p->w30[2] * 24 + 0x82, 1, D_8007EE0C_h150C + 0x10);
            }
        } else {
            func_801D6A70_h150C(D_801F32EC_h150C - 0x30, D_801F32F0_h150C + p->w30[1] * 24 + 0x82, 1, D_8007EE0C_h150C + 0x10);
        }
    }
}

typedef struct { u8 b0, b1; u8 p[0x2DE2]; u8 b2DE4[4]; char nm[4][16]; } Sv_h1DC8;
typedef struct { u8 p[0x10]; s32 w10, w14; u8 q[8]; s32 w20, w24, w28, w2C; s32 w30[3]; s32 w3C; u8 r[8]; s32 w48, w4C; u8 t[8]; s32 w58; } Mu_h1DC8;
typedef struct { s32 w0; u8 b4, b5, b6; u8 p[0xB]; u8 b12; u8 q[0x19]; } It_h1DC8;
typedef char Nm_h1DC8[20];
extern Mu_h1DC8 D_801F4100_h1DC8 asm("D_801F4100");
extern s32 D_801F4000_h1DC8[] asm("D_801F4000");
extern s32 D_801F409C_h1DC8 asm("D_801F409C");
extern s32 D_8007EE0C_h1DC8 asm("D_8007EE0C");
extern s32 D_801F36C8_h1DC8 asm("D_801F36C8");
extern Nm_h1DC8 D_801F36A0_h1DC8[] asm("D_801F36A0"), D_801F3678_h1DC8[] asm("D_801F3678");
extern s16 D_801F4390_h1DC8[] asm("D_801F4390");
extern Sv_h1DC8 D_8006EBC8_h1DC8 asm("D_8006EBC8");
extern It_h1DC8 *D_801F4350_h1DC8 asm("D_801F4350");
extern s32 D_800E6968_h1DC8 asm("D_800E6968");
extern char S0_h1DC8[] asm("D_801F23B4"), S1_h1DC8[] asm("D_801F23C0"), S2_h1DC8[] asm("D_801F23C4"), S3_h1DC8[] asm("D_801F23C8");
extern void func_801D68BC_h1DC8(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D9080_h1DC8(s32, s32, s32) asm("func_801D9080");
extern s32 func_801D59AC_h1DC8(char *) asm("func_801D59AC");
extern void func_801D5C04_h1DC8(char *, s32, s32, s32) asm("func_801D5C04");
extern s32 func_801DFD58_h1DC8(s32) asm("func_801DFD58");
extern s32 func_801E044C_h1DC8(s32, s32) asm("func_801E044C");
extern s32 func_801E0518_h1DC8(s32, s32) asm("func_801E0518");
extern s32 func_801E03B0_h1DC8(s32) asm("func_801E03B0");
extern s32 func_801DFE08_h1DC8(s32) asm("func_801DFE08");
extern s32 func_801DFDDC_h1DC8(s32) asm("func_801DFDDC");
extern s32 func_801DF7DC_h1DC8(s32) asm("func_801DF7DC");
extern s32 func_801DFD9C_h1DC8(s32) asm("func_801DFD9C");
extern s32 func_80029684_h1DC8(char *, char *, ...) asm("func_80029684");
extern void func_801D64B8_h1DC8(s32, s32, char *, s32, s32) asm("func_801D64B8");
extern char *func_801D6860_h1DC8(s32, s32) asm("func_801D6860");
extern char *strcpy_h1DC8(char *, char *) asm("strcpy");
extern void func_801E1254_h1DC8(char *) asm("func_801E1254");
extern s32 func_801D5440_h1DC8(char *) asm("func_801D5440");
extern void func_801D57C4_h1DC8(char *, s32, s32, s32) asm("func_801D57C4");
extern s32 func_801DFBDC_h1DC8(void) asm("func_801DFBDC");
extern char *func_801D68A8_h1DC8(s32, s32) asm("func_801D68A8");
extern s32 func_801D9620_h1DC8(void) asm("func_801D9620");
extern s32 func_800DC63C_h1DC8(void) asm("func_800DC63C");
extern s32 func_800DC684_h1DC8(char *) asm("func_800DC684");
extern void func_801D6974_h1DC8(s32, s32, s32, s32) asm("func_801D6974");
extern s32 func_80022238_h1DC8(s32, s32) asm("func_80022238");
extern s32 D_801F32AC_h1DC8 asm("D_801F32AC");
extern s32 D_801F32EC_h1DC8 asm("D_801F32EC");
extern s32 D_801F32F0_h1DC8 asm("D_801F32F0");
extern s32 D_801F32C0_h1DC8 asm("D_801F32C0");
extern s32 D_801F3318_h1DC8 asm("D_801F3318");
extern s32 D_801F32C8_h1DC8 asm("D_801F32C8");
extern s32 D_801F330C_h1DC8 asm("D_801F330C");
extern s32 D_801F43D0_h1DC8 asm("D_801F43D0");
extern s32 D_801F32FC_h1DC8 asm("D_801F32FC");
extern s32 D_801F3300_h1DC8 asm("D_801F3300");
extern s32 D_801F3304_h1DC8 asm("D_801F3304");
extern s32 D_801F3308_h1DC8 asm("D_801F3308");
extern s32 D_801F32C4_h1DC8 asm("D_801F32C4");
extern s32 D_801F32D0_h1DC8 asm("D_801F32D0");
extern s32 D_801F36CC_h1DC8 asm("D_801F36CC");
static __inline__ s32 wd_h1DC8(s32 w) {
    return w + 0x10;
}
void func_801E1DC8(void) {
    char buf[8];
    char name[0x20];
    char num[0x20];
    char tmp[0x90];
    s32 j2, c2, w2, w4, lvl, f2, f3, k2, i, j, kind, x, y, col, c, idx, y2, px, py, eid, id, n, lv, flags, k, d;
    char *s3;

    if (D_801F36C8_h1DC8 > 0x40000) {
        D_801F36C8_h1DC8 = 0;
    } else {
        D_801F36C8_h1DC8 += 0x3000;
    }
    if (D_801F32AC_h1DC8 != 0) {
        func_801D68BC_h1DC8(D_801F32EC_h1DC8, D_801F32F0_h1DC8, D_801F4000_h1DC8[0], 0x35, D_8007EE0C_h1DC8 + 0x14, 0, 0x808080);
        for (i = 0; i < 11; i++) {
            kind = 0;
            x = D_801F32EC_h1DC8 + 0x30;
            y2 = i * 24 + 0x16;
            y = D_801F32F0_h1DC8 + i * 24 + 0x14;
            col = 0x909090;
            if (D_801F4100_h1DC8.w28 + i >= D_801F4100_h1DC8.w48) {
                break;
            }
            if (i == D_801F4100_h1DC8.w30[0] && D_801F32C0_h1DC8 == 0) {
                col = 0x7A6AA5;
            }
            if (D_801F4100_h1DC8.w28 + i < 2) {
                s32 ya = i * 24 + 0xF;

                idx = D_801F4100_h1DC8.w28 + i;
                func_801D9080_h1DC8(D_801F32EC_h1DC8 + 0x16, D_801F32F0_h1DC8 + ya, D_8007EE0C_h1DC8 + 0x14);
                if (D_801F4100_h1DC8.w28 + i == 0 || D_801F3318_h1DC8 != 0) {
                    if (D_801F32C0_h1DC8 != 0 || D_801F32C8_h1DC8 != 0) {
                        col = 0x404040;
                    }
                }
                if (D_801F3318_h1DC8 != 0) {
                    func_801D5C04_h1DC8(D_801F36A0_h1DC8[idx], x + (0x80 - func_801D59AC_h1DC8(D_801F36A0_h1DC8[idx])) / 2, y, col);
                } else {
                    func_801D5C04_h1DC8(D_801F3678_h1DC8[idx], x + (0x80 - func_801D59AC_h1DC8(D_801F3678_h1DC8[idx])) / 2, y, col);
                }
                if (D_801F32C0_h1DC8 == 0) {
                    s32 h = D_801F36C8_h1DC8 >> 16;

                    if (D_801F3318_h1DC8 != 0) {
                        s32 o = h - 0x22;

                        func_801D68BC_h1DC8(D_801F32EC_h1DC8 - o, D_801F32F0_h1DC8 + y2, D_801F4000_h1DC8[7], 3, D_8007EE0C_h1DC8 + 0x10, 0, 0x808080);
                    } else {
                        s32 o = h + 0xBE;

                        func_801D68BC_h1DC8(D_801F32EC_h1DC8 + o, D_801F32F0_h1DC8 + y2, D_801F4000_h1DC8[7], 1, D_8007EE0C_h1DC8 + 0x10, 0, 0x808080);
                    }
                }
            } else {
                id = func_801DFD58_h1DC8(D_801F4100_h1DC8.w28 + i);
                if (id > 0) {
                    if (func_801E044C_h1DC8(D_8006EBC8_h1DC8.b2DE4[D_801F4100_h1DC8.w14], id) == 0) {
                        col = 0x404041;
                    }
                    if (D_801F32C8_h1DC8 != 0 && D_801F330C_h1DC8 == 0 && func_801E0518_h1DC8(id, D_801F43D0_h1DC8) == 0) {
                        col = 0x404041;
                    }
                    if (func_801E03B0_h1DC8(D_8006EBC8_h1DC8.b2DE4[D_801F4100_h1DC8.w14]) < func_801DFE08_h1DC8(id) - func_801DFDDC_h1DC8(id)) {
                        col = 0x404041;
                    }
                    if (func_801DF7DC_h1DC8(D_8006EBC8_h1DC8.b2DE4[D_801F4100_h1DC8.w14]) > func_801DFE08_h1DC8(id) + func_801DFDDC_h1DC8(id)) {
                        col = 0x404041;
                    }
                    func_80029684_h1DC8(buf, S1_h1DC8, func_801DFD9C_h1DC8(D_801F4100_h1DC8.w28 + i));
                    func_801D64B8_h1DC8(x + 0x98, y, buf, D_8007EE0C_h1DC8 + 0x14, col);
                    strcpy_h1DC8(name, func_801D6860_h1DC8(4, id));
                    if (id >= 0xC7 && id <= 0xC9) {
                        func_801E1254_h1DC8(name);
                    }
                    w2 = func_801D5440_h1DC8(name);
                    func_801D57C4_h1DC8(name, x + (0x80 - w2) / 2, y, col);
                    flags = D_801F4350_h1DC8[id].b5;
                    for (j = 2; j < 8; j++) {
                        if ((flags >> j) & 1) {
                            kind = j - 2;
                        }
                    }
                    if ((flags & 0xFC) == 0xFC) {
                        kind = 7;
                    }
                    c = col;
                    if (c == 0x7A6AA5) { /* FAKE: both arms give the same colour */
                        c = 0x808080;
                    } else {
                        c = 0x808080;
                    }
                    {
                        s32 yb = i * 24 + 0xF;

                        func_801D68BC_h1DC8(D_801F32EC_h1DC8 + 0x16, D_801F32F0_h1DC8 + yb, D_801F4000_h1DC8[kind + 1], 3, D_8007EE0C_h1DC8 + 0x14, 0, c);
                    }
                }
            }
        }
        px = D_801F32FC_h1DC8 + 8;
        py = D_801F3300_h1DC8 + 8;
        if (D_801F4100_h1DC8.w10 == 0) {
            eid = func_801DFBDC_h1DC8();
        } else {
            eid = D_801F4390_h1DC8[D_801F4100_h1DC8.w30[D_801F4100_h1DC8.w10]];
        }
        if (D_801F3304_h1DC8 != 0) {
            eid = D_801F4390_h1DC8[D_801F4100_h1DC8.w30[1]];
        }
        if (D_801F4100_h1DC8.w4C >= 0x1A && D_801F4100_h1DC8.w58 == 0 && D_801F4100_h1DC8.w10 == 0 && (D_801F3308_h1DC8 != 0 || D_801F4100_h1DC8.w28 + D_801F4100_h1DC8.w30[0] < 2)) {
            if (D_801F4100_h1DC8.w20 >= 0xF) {
                if (D_801F3308_h1DC8 == 0) {
                    k = D_801F3318_h1DC8 * 2 + D_801F4100_h1DC8.w28 + D_801F4100_h1DC8.w30[0];
                } else {
                    k = D_801F3308_h1DC8 + 3;
                }
                if (D_801F3308_h1DC8 == 1) {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x86), px, py, 0x808080);
                } else if (D_801F3308_h1DC8 == 4) {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x4D), px, py, 0x808080);
                } else if (D_801F3308_h1DC8 == 2 || D_801F3308_h1DC8 == 3) {
                    if (D_8006EBC8_h1DC8.b2DE4[D_801F4100_h1DC8.w14] == 0 && (D_8006EBC8_h1DC8.b1 & 0x10)) {
                        func_801D5C04_h1DC8(S0_h1DC8, px + 0x14, py, 0x808080);
                        func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x4B), px + wd_h1DC8(func_801D59AC_h1DC8(S0_h1DC8)), py, 0x808080);
                    } else {
                        char *nm = D_8006EBC8_h1DC8.nm[D_8006EBC8_h1DC8.b2DE4[D_801F4100_h1DC8.w14]];

                        func_801D57C4_h1DC8(nm, px + 0x14, py, 0x808080);
                        func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x4B), px + wd_h1DC8(func_801D5440_h1DC8(nm)), py, 0x808080);
                    }
                    if (func_801D9620_h1DC8() != -1) {
                        func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x4C), px + 0x14, py + 0x24, 0x404040);
                    } else {
                        func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x4C), px + 0x14, py + 0x24, 0x808080);
                    }
                } else {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, k + 0x47), px, py, 0x808080);
                }
            }
        } else if (eid > 0) {
            func_801D57C4_h1DC8(func_801D6860_h1DC8(2, eid * 3 + 1), px, py + 0x24, 0x808080);
            func_801D57C4_h1DC8(func_801D6860_h1DC8(2, eid * 3 + 2), px, py + 0x36, 0x808080);
            if (D_801F4350_h1DC8[eid].w0 < 0) {
                f2 = D_801F4350_h1DC8[eid].b5;
                for (j2 = 2; j2 < 8; j2++) {
                    if ((f2 >> j2) & 1) {
                        lv = j2 - 2;
                    }
                }
                if ((f2 & 0xFC) == 0xFC) {
                    lv = 7;
                }
                func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0xA4), px, py + 0x12, 0x808080);
                s3 = func_801D68A8_h1DC8(D_800E6968_h1DC8, lv + 0xA5);
                w4 = func_801D59AC_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0xA4));
                func_801D5C04_h1DC8(s3, px + w4, py + 0x12, 0x808080);
            } else if (D_801F4350_h1DC8[eid].w0 & 0x10) {
                func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0xA3), px, py + 0x12, 0x808080);
            }
            if (eid == 0xEE) {
                lvl = 5;
            } else {
                lvl = D_801F4350_h1DC8[eid].b6;
            }
            func_801D5C04_h1DC8(S2_h1DC8, px, py, 0x808080);
            func_80029684_h1DC8(num, S3_h1DC8, lvl);
            func_801D64B8_h1DC8(px + 0x20, py, num, D_8007EE0C_h1DC8 + 0x14, 0x808080);
            func_801D68BC_h1DC8(px + 0x34, py - 2, D_801F409C_h1DC8, 1, D_8007EE0C_h1DC8 + 0x14, 0, 0x808080);
            func_801D68BC_h1DC8(px + 0x34, py + 4, D_801F409C_h1DC8, 2, D_8007EE0C_h1DC8 + 0x14, 0, 0x808080);
            func_80029684_h1DC8(num, S3_h1DC8, D_801F4350_h1DC8[eid].b12 & 0xF);
            func_801D64B8_h1DC8(px + 0x3C, py, num, D_8007EE0C_h1DC8 + 0x14, 0x808080);
            px = D_801F32FC_h1DC8 + 0x5C;
            f3 = D_801F4350_h1DC8[eid].b4;
            if (f3 & 4) {
                func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0xA1), px, py, 0x808080);
            } else if ((f3 & 0xC0) == 0xC0) {
                if (f3 & 0x10) {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x9F), px, py, 0x808080);
                } else {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0xA0), px, py, 0x808080);
                }
            } else if (f3 & 0x80) {
                if (f3 & 0x10) {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x9B), px, py, 0x808080);
                } else {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x9D), px, py, 0x808080);
                }
            } else {
                if (f3 & 0x10) {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x9C), px, py, 0x808080);
                } else {
                    func_801D5C04_h1DC8(func_801D68A8_h1DC8(D_800E6968_h1DC8, 0x9E), px, py, 0x808080);
                }
            }
        }
        n = D_801F4100_h1DC8.w48;
        if (n < 11) {
            n = 11;
        }
        d = D_801F36CC_h1DC8 >> 16;
        if (D_801F4100_h1DC8.w28 > 0) {
            s32 yb = D_801F32F0_h1DC8;
            s32 o = d - 8;

            func_801D68BC_h1DC8(D_801F32EC_h1DC8 + 0xE8, yb - o, D_801F4000_h1DC8[7], 5, D_8007EE0C_h1DC8 + 0x10, 0, 0x808080);
        }
        if (D_801F4100_h1DC8.w28 < n - 11) {
            s32 yb = D_801F32F0_h1DC8;
            s32 o = d + 0x11C;

            func_801D68BC_h1DC8(D_801F32EC_h1DC8 + 0xE8, yb + o, D_801F4000_h1DC8[7], 7, D_8007EE0C_h1DC8 + 0x10, 0, 0x808080);
        }
        if (D_801F36CC_h1DC8 > 0x40000) {
            D_801F36CC_h1DC8 = 0;
        } else {
            D_801F36CC_h1DC8 += 0x3000;
        }
        if (D_801F4100_h1DC8.w20 < 11) {
            k2 = D_801F4100_h1DC8.w20;
            if (func_800DC63C_h1DC8() == 1) {
                k2 = 0;
            }
            if (func_800DC63C_h1DC8() == 2) {
                k2 = 10;
            }
            func_801DFD58_h1DC8(D_801F4100_h1DC8.w28 + k2);
            if (func_800DC684_h1DC8(tmp) == 0) {
                D_801F4100_h1DC8.w20 = 11;
            } else {
                D_801F4100_h1DC8.w20++;
            }
        } else if (D_801F4100_h1DC8.w20 < 0xF) {
            if (D_801F4100_h1DC8.w58 != 0 && D_801F4100_h1DC8.w10 == 0) {
            } else if (D_801F4100_h1DC8.w4C >= 0x1A && D_801F4100_h1DC8.w58 == 0 && D_801F4100_h1DC8.w10 == 0 && (D_801F3308_h1DC8 != 0 || D_801F4100_h1DC8.w28 + D_801F4100_h1DC8.w30[0] < 2)) {
            } else if (D_801F4100_h1DC8.w10 == 0) {
                func_801DFBDC_h1DC8();
            }
            D_801F4100_h1DC8.w20++;
        }
        if (D_801F3308_h1DC8 != 0) {
            switch (D_801F3308_h1DC8) {
            case 1:
                func_801D6974_h1DC8(D_801F32FC_h1DC8 + 0x10, D_801F3300_h1DC8 + D_801F4100_h1DC8.w3C * 18 + 0x1E, 1, D_8007EE0C_h1DC8 + 0x10);
                func_801D6974_h1DC8(D_801F32EC_h1DC8 - 2, D_801F32F0_h1DC8 + D_801F4100_h1DC8.w30[0] * 24 + 0x14, 0, D_8007EE0C_h1DC8 + 0x10);
                break;
            case 2:
            case 3:
                func_801D6974_h1DC8(D_801F32FC_h1DC8 + 4, D_801F3300_h1DC8 + D_801F4100_h1DC8.w3C * 36 + 8, 1, D_8007EE0C_h1DC8 + 0x10);
                func_801D6974_h1DC8(D_801F32EC_h1DC8 - 2, D_801F32F0_h1DC8 + D_801F4100_h1DC8.w30[0] * 24 + 0x14, 0, D_8007EE0C_h1DC8 + 0x10);
                break;
            case 4:
                func_801D6974_h1DC8(D_801F32FC_h1DC8 + 4, D_801F3300_h1DC8 + D_801F4100_h1DC8.w3C * 18 + 0x1E, 1, D_8007EE0C_h1DC8 + 0x10);
                func_801D6974_h1DC8(D_801F32EC_h1DC8 - 2, D_801F32F0_h1DC8 + D_801F4100_h1DC8.w30[0] * 24 + 0x14, 0, D_8007EE0C_h1DC8 + 0x10);
                break;
            }
        } else if ((D_801F4100_h1DC8.w10 == 0 && D_801F32C0_h1DC8 == 0) || D_801F32C4_h1DC8 != 0) {
            func_801D6974_h1DC8(D_801F32EC_h1DC8 - 2, D_801F32F0_h1DC8 + D_801F4100_h1DC8.w30[0] * 24 + 0x14, 1, D_8007EE0C_h1DC8 + 0x10);
        }
        func_801D68BC_h1DC8(D_801F32FC_h1DC8, D_801F3300_h1DC8, D_801F4000_h1DC8[0], 0x36, D_8007EE0C_h1DC8 + 0x14, 0, 0x808080);
    }
    c2 = 0x808080;
    if (D_801F4100_h1DC8.w10 != 0 || D_801F32C0_h1DC8 != 0 || D_801F32D0_h1DC8 != 0 || D_801F4100_h1DC8.w58 != 0) {
        c2 = 0x404040;
    }
    func_801D68BC_h1DC8(D_801F32EC_h1DC8 + 0x84, D_801F32F0_h1DC8 + 0x11C, D_801F4000_h1DC8[0], func_80022238_h1DC8(0, 3) + 0x7C, D_8007EE0C_h1DC8 + 0x14, 0, c2);
    func_801D68BC_h1DC8(D_801F32EC_h1DC8, D_801F32F0_h1DC8, D_801F4000_h1DC8[0], 0x68, D_8007EE0C_h1DC8 + 0x14, 0, c2);
}

s32 func_801D79D0_b29(s32, s32, s32, s32) asm("func_801D79D0");
extern s32 D_8007EE0C_b29 asm("D_8007EE0C");

void func_801E2F24(void) {
    func_801D79D0_b29(0, D_8007EE0C_b29 + 0x14, 1, 3);
}

typedef struct { u8 p[0x40]; u16 h40[8]; u8 r[0x7C]; } Pc_h2F58;
typedef union { Pc_h2F58 c[44]; struct { u8 p[0x2DE4]; u8 b2DE4[4]; } s; } Sv_h2F58;
typedef struct { s32 w0; u8 p[2]; u8 b6; u8 q[0xB]; u8 b12; u8 r[0x19]; } It_h2F58;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C; s32 w30[4]; s32 w40[2]; s32 w48, w4C, w50, w54, w58, w5C, w60, w64; } Mu_h2F58;
typedef struct { u16 h0, h2, h4, h6; } Q4_h2F58;
typedef struct { s16 x, y, w, h; u8 p[0x4088]; } Dr_h2F58;
extern Mu_h2F58 D_801F4100_h2F58 asm("D_801F4100");
extern Q4_h2F58 D_8007E9E8_h2F58 asm("D_8007E9E8");
extern Sv_h2F58 D_8006EBC8_h2F58 asm("D_8006EBC8");
extern Dr_h2F58 D_8007EE88_h2F58[2] asm("D_8007EE88");
extern s16 D_801F4390_h2F58[] asm("D_801F4390");
extern s16 D_801F43B0_h2F58[] asm("D_801F43B0");
extern It_h2F58 *D_801F4350_h2F58 asm("D_801F4350");
extern void *D_801F4354_h2F58 asm("D_801F4354");
extern void *D_801F4358_h2F58 asm("D_801F4358");
extern s32 D_801F32A8_h2F58 asm("D_801F32A8");
extern s32 D_801F32AC_h2F58 asm("D_801F32AC");
extern s32 D_801F32BC_h2F58 asm("D_801F32BC");
extern s32 D_801F32C0_h2F58 asm("D_801F32C0");
extern s32 D_801F32C4_h2F58 asm("D_801F32C4");
extern s32 D_801F32C8_h2F58 asm("D_801F32C8");
extern s32 D_801F32CC_h2F58 asm("D_801F32CC");
extern s32 D_801F32D0_h2F58 asm("D_801F32D0");
extern s32 D_801F32D4_h2F58 asm("D_801F32D4");
extern s32 D_801F32D8_h2F58 asm("D_801F32D8");
extern s32 D_801F32DC_h2F58 asm("D_801F32DC");
extern s32 D_801F32E0_h2F58 asm("D_801F32E0");
extern s32 D_801F32E8_h2F58 asm("D_801F32E8");
extern s32 D_801F32EC_h2F58 asm("D_801F32EC");
extern s32 D_801F32F4_h2F58 asm("D_801F32F4");
extern s32 D_801F3188_h2F58 asm("D_801F3188");
extern s32 D_801F3190_h2F58 asm("D_801F3190");
extern s32 D_801F3304_h2F58 asm("D_801F3304");
extern s32 D_801F3308_h2F58 asm("D_801F3308");
extern s32 D_801F330C_h2F58 asm("D_801F330C");
extern s32 D_801F3310_h2F58 asm("D_801F3310");
extern s32 D_801F3314_h2F58 asm("D_801F3314");
extern s32 D_801F3318_h2F58 asm("D_801F3318");
extern s32 D_801F331C_h2F58 asm("D_801F331C");
extern s32 D_801F3320_h2F58 asm("D_801F3320");
extern s32 D_801F43D0_h2F58 asm("D_801F43D0");
extern void func_801E1368_h2F58(void) asm("func_801E1368");
extern void func_801E134C_h2F58(void) asm("func_801E134C");
extern void func_801E0F34_h2F58(s32) asm("func_801E0F34");
extern void func_801E1088_h2F58(s32) asm("func_801E1088");
extern void func_801DFE34_h2F58(s32) asm("func_801DFE34");
extern void func_801E1470_h2F58(s32, s32) asm("func_801E1470");
extern void func_801DFB2C_h2F58(void) asm("func_801DFB2C");
extern void func_801DF710_h2F58(void) asm("func_801DF710");
extern void func_801E150C_h2F58(void) asm("func_801E150C");
extern void func_801E1DC8_h2F58(void) asm("func_801E1DC8");
extern void func_801D9220_h2F58(s32) asm("func_801D9220");
extern void func_800DC624_h2F58(void) asm("func_800DC624");
extern void func_800DC5B0_h2F58(void) asm("func_800DC5B0");
extern void func_800DC4FC_h2F58(void) asm("func_800DC4FC");
extern void func_800DCADC_h2F58(s32, s32, s32) asm("func_800DCADC");
extern s32 func_801DFC38_h2F58(void) asm("func_801DFC38");
extern s32 func_801E13B4_h2F58(s32, s32) asm("func_801E13B4");
extern s32 func_801E0518_h2F58(s32, s32) asm("func_801E0518");
extern s32 func_801DFBDC_h2F58(void) asm("func_801DFBDC");
extern s32 func_801E03B0_h2F58(s32) asm("func_801E03B0");
extern s32 func_801DF7DC_h2F58(s32) asm("func_801DF7DC");
extern s32 func_801E044C_h2F58(s32, s32) asm("func_801E044C");
extern s32 func_801DFE08_h2F58(s32) asm("func_801DFE08");
extern s32 func_801DFDDC_h2F58(s32) asm("func_801DFDDC");
extern s32 func_801D9620_h2F58(void) asm("func_801D9620");
extern s32 func_800DD798_h2F58(s32, s32, s16 *) asm("func_800DD798");
extern s32 func_800DD534_h2F58(s32, s32, void *, void *, void *) asm("func_800DD534");
extern s32 func_800DCF40_h2F58(s32, s32, void *) asm("func_800DCF40");
extern s32 func_800DD878_h2F58(s32, s32, s32) asm("func_800DD878");
extern s32 func_800DCA94_h2F58(s32, s32) asm("func_800DCA94");
extern s32 func_800DD6F0_h2F58(s32) asm("func_800DD6F0");
extern s32 func_800DD68C_h2F58(s32) asm("func_800DD68C");
extern void SetDispMask_h2F58(s32) asm("SetDispMask");
/* Element allocation page: grid and list cursors, page turning, placing, swapping and removing Elements. */
s32 func_801E2F58(void) {
    s32 i, j, n, k, a, b, item, id, lo, hi, tmp, cnt;
    u16 *p;

    D_801F4100_h2F58.w4C++;
    func_801E1368_h2F58();
    if (D_801F32D0_h2F58 != 0) {
        D_8007E9E8_h2F58.h2 = D_8007E9E8_h2F58.h0 = D_8007E9E8_h2F58.h6 = 0;
        if (D_801F4100_h2F58.w10 != 0) {
            switch (D_801F32D4_h2F58) {
            case 1:
                if (D_801F32CC_h2F58 < -D_801F32DC_h2F58) {
                    D_801F32CC_h2F58 = D_801F32DC_h2F58;
                    for (j = 0; j < 11; j++) {
                        D_801F4390_h2F58[j] = D_801F43B0_h2F58[j];
                    }
                    D_801F32D4_h2F58 = 2;
                } else {
                    D_801F32CC_h2F58 -= D_801F32D8_h2F58;
                }
                break;
            case 0:
                if (D_801F32CC_h2F58 > D_801F32DC_h2F58) {
                    D_801F32CC_h2F58 = -D_801F32DC_h2F58;
                    for (j = 0; j < 11; j++) {
                        D_801F4390_h2F58[j] = D_801F43B0_h2F58[j];
                    }
                    D_801F32D4_h2F58 = 3;
                } else {
                    D_801F32CC_h2F58 += D_801F32D8_h2F58;
                }
                break;
            case 2:
                if (D_801F32CC_h2F58 <= 0) {
                    D_801F32CC_h2F58 = 0;
                    D_801F32D0_h2F58 = 0;
                    for (j = 0; j < 11; j++) {
                        D_801F4390_h2F58[j] = D_801F43B0_h2F58[j];
                    }
                } else {
                    D_801F32CC_h2F58 -= D_801F32D8_h2F58;
                }
                func_801E134C_h2F58();
                break;
            case 3:
                if (D_801F32CC_h2F58 >= 0) {
                    D_801F32CC_h2F58 = 0;
                    D_801F32D0_h2F58 = 0;
                    for (j = 0; j < 11; j++) {
                        D_801F4390_h2F58[j] = D_801F43B0_h2F58[j];
                    }
                } else {
                    D_801F32CC_h2F58 += D_801F32D8_h2F58;
                }
                func_801E134C_h2F58();
                break;
            }
        }
    }
    if (D_801F4100_h2F58.w4C >= 4) {
        SetDispMask_h2F58(1);
    }
    if (D_801F4100_h2F58.w4C == 3 || D_801F4100_h2F58.w4C == 26) {
        if (D_801F4100_h2F58.w4C == 26) {
            D_801F4100_h2F58.w20 = 11;
        }
        D_801F32AC_h2F58 = 1;
        D_801F32A8_h2F58 = 0;
        {
            Dr_h2F58 *r0 = &D_8007EE88_h2F58[0];
            Dr_h2F58 *r1 = &D_8007EE88_h2F58[1];

            r0->x = 0xFA;
            r0->y = 0;
            r0->w = 0x106;
            r0->h = 0x1C0;
            r1->x = 0xFA;
            r1->y = 0;
            r1->w = 0x106;
            r1->h = 0x1C0;
        }
    }
    if (D_801F4100_h2F58.w4C == 14) {
        D_801F32AC_h2F58 = 0;
        D_801F32A8_h2F58 = 1;
        {
            Dr_h2F58 *r0 = &D_8007EE88_h2F58[0];
            Dr_h2F58 *r1 = &D_8007EE88_h2F58[1];

            r0->x = 0;
            r0->y = 0;
            r0->w = D_801F32EC_h2F58;
            r0->h = 0x1C0;
            r1->x = 0;
            r1->y = 0;
            r1->w = D_801F32EC_h2F58;
            r1->h = 0x1C0;
        }
    }
    if (D_801F4100_h2F58.w58 != 0) {
        if (D_801F4100_h2F58.w60 == 0) {
            D_801F4100_h2F58.w58 = 0;
            D_801F4100_h2F58.w10 = D_801F4100_h2F58.w5C;
            D_801F3304_h2F58 = 0;
            switch (D_801F4100_h2F58.w10) {
            case 0:
                D_801F32AC_h2F58 = 1;
                D_801F32A8_h2F58 = 0;
                D_801F32C0_h2F58 = 0;
                {
                    Dr_h2F58 *r0 = &D_8007EE88_h2F58[0];
                    Dr_h2F58 *r1 = &D_8007EE88_h2F58[1];

                    r0->x = 0xFA;
                    r0->y = 0;
                    r0->w = 0x106;
                    r0->h = 0x1C0;
                    r1->x = 0xFA;
                    r1->y = 0;
                    r1->w = 0x106;
                    r1->h = 0x1C0;
                }
                if (D_801F4100_h2F58.w20 != 0) {
                    D_801F4100_h2F58.w20 = 11;
                }
                break;
            case 1:
                D_801F32AC_h2F58 = 0;
                D_801F32A8_h2F58 = 1;
                D_801F32BC_h2F58 = 0;
                {
                    Dr_h2F58 *r0 = &D_8007EE88_h2F58[0];
                    Dr_h2F58 *r1 = &D_8007EE88_h2F58[1];

                    r0->x = D_801F32F4_h2F58 + 3;
                    r0->y = D_801F32F4_h2F58 + 8;
                    r0->w = 0xDA;
                    r0->h = 0x185;
                    r1->x = D_801F32F4_h2F58 + 3;
                    r1->y = D_801F32F4_h2F58 + 8;
                    r1->w = 0xDA;
                    r1->h = 0x185;
                }
                if (D_801F32E8_h2F58 != 0) {
                    D_801F32E8_h2F58 = 0;
                    func_801E134C_h2F58();
                }
                if (D_801F32D0_h2F58 != 0) {
                    while (D_801F43B0_h2F58[D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]] < 0) {
                        D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]++;
                        if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] >= 11) {
                            D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                        }
                    }
                } else {
                    while (D_801F4390_h2F58[D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]] < 0) {
                        D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]++;
                        if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] >= 11) {
                            D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                        }
                    }
                }
                break;
            }
        } else {
            D_801F4100_h2F58.w60--;
        }
    }
    if (D_801F3320_h2F58 != 0) {
        if (D_801F331C_h2F58 == 0) {
            if (D_801F32A8_h2F58 != 0) {
                D_801F32AC_h2F58 = 1;
                D_801F32A8_h2F58 = 0;
                {
                    Dr_h2F58 *r0 = &D_8007EE88_h2F58[0];
                    Dr_h2F58 *r1 = &D_8007EE88_h2F58[1];

                    r0->x = 0xFA;
                    r0->y = 0;
                    r0->w = 0x106;
                    r0->h = 0x1C0;
                    r1->x = 0xFA;
                    r1->y = 0;
                    r1->w = 0x106;
                    r1->h = 0x1C0;
                }
            } else {
                D_801F32AC_h2F58 = 0;
                D_801F32A8_h2F58 = 1;
                {
                    Dr_h2F58 *r0 = &D_8007EE88_h2F58[0];
                    Dr_h2F58 *r1 = &D_8007EE88_h2F58[1];

                    r0->x = 0;
                    r0->y = 0;
                    r0->w = 0xFA;
                    r0->h = 0x1C0;
                    r1->x = 0;
                    r1->y = 0;
                    r1->w = 0xFA;
                    r1->h = 0x1C0;
                }
            }
            D_801F331C_h2F58 = 1;
        } else {
            D_801F331C_h2F58--;
        }
    }
    switch (D_801F4100_h2F58.w10) {
    case 0:
        switch (D_801F3308_h2F58) {
        case 1:
            if (D_8007E9E8_h2F58.h6 & 0x5000) {
                func_801D9220_h2F58(1);
                D_801F4100_h2F58.w30[3] = (D_801F4100_h2F58.w30[3] + 1) & 1;
            }
            if (D_8007E9E8_h2F58.h2 & 0x20) {
                D_801F3308_h2F58 = 0;
                if (D_801F4100_h2F58.w30[3] == 0) {
                    func_801DFE34_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]);
                    D_801F32C8_h2F58 = 0;
                    D_801F32C4_h2F58 = 0;
                    func_800DC624_h2F58();
                    D_801F4100_h2F58.w20 = 0;
                    D_801F4100_h2F58.w24 = 0;
                    D_801F4100_h2F58.w28 = 0;
                    func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F43B0_h2F58);
                    func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4390_h2F58);
                    D_801F4100_h2F58.w48 = func_800DD534_h2F58(1, D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], D_801F4354_h2F58, D_801F4350_h2F58, D_801F4358_h2F58);
                    D_801F4100_h2F58.w4C = 0;
                    func_801D9220_h2F58(23);
                } else {
                    D_801F4100_h2F58.w20 = 11;
                }
                goto draw;
            }
            break;
        case 2:
        case 3:
            if (D_8007E9E8_h2F58.h6 & 0x1000) {
                func_801D9220_h2F58(1);
                D_801F4100_h2F58.w30[3]--;
                if (D_801F4100_h2F58.w30[3] < 0) {
                    D_801F4100_h2F58.w30[3] = 1;
                }
            }
            if (D_8007E9E8_h2F58.h6 & 0x4000) {
                func_801D9220_h2F58(1);
                D_801F4100_h2F58.w30[3]++;
                if (D_801F4100_h2F58.w30[3] >= 2) {
                    D_801F4100_h2F58.w30[3] = 0;
                }
            }
            if (D_8007E9E8_h2F58.h2 & 0x20) {
                if (func_801D9620_h2F58() != -1 && D_801F4100_h2F58.w30[3] == 1) {
                    func_801D9220_h2F58(24);
                    D_8007E9E8_h2F58.h2 = 0;
                } else {
                    func_801D9220_h2F58(1);
                    if (D_801F4100_h2F58.w30[3] == 0 || D_801F4100_h2F58.w30[3] == 1) {
                        if (D_801F4100_h2F58.w30[3] == 0) {
                            func_801E0F34_h2F58(D_801F3308_h2F58 - 2);
                        }
                        if (D_801F4100_h2F58.w30[3] == 1) {
                            func_801E1088_h2F58(D_801F3308_h2F58 - 2);
                        }
                        D_801F32C8_h2F58 = 0;
                        D_801F32C4_h2F58 = 0;
                        func_800DC624_h2F58();
                        D_801F4100_h2F58.w20 = 0;
                        D_801F4100_h2F58.w24 = 0;
                        D_801F4100_h2F58.w28 = 0;
                        func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F43B0_h2F58);
                        func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4390_h2F58);
                        D_801F4100_h2F58.w48 = func_800DD534_h2F58(1, D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], D_801F4354_h2F58, D_801F4350_h2F58, D_801F4358_h2F58);
                        D_801F4100_h2F58.w4C = 0;
                    } else {
                        D_801F4100_h2F58.w20 = 11;
                    }
                    D_801F3308_h2F58 = 0;
                    goto draw;
                }
            }
            break;
        case 4:
            if (D_8007E9E8_h2F58.h6 & 0x1000) {
                func_801D9220_h2F58(1);
                D_801F4100_h2F58.w30[3]--;
                if (D_801F4100_h2F58.w30[3] < 0) {
                    D_801F4100_h2F58.w30[3] = 2;
                }
            }
            if (D_8007E9E8_h2F58.h6 & 0x4000) {
                func_801D9220_h2F58(1);
                D_801F4100_h2F58.w30[3]++;
                if (D_801F4100_h2F58.w30[3] >= 3) {
                    D_801F4100_h2F58.w30[3] = 0;
                }
            }
            if (D_8007E9E8_h2F58.h2 & 0x40) {
                func_801D9220_h2F58(6);
                D_801F3308_h2F58 = 0;
                D_8007E9E8_h2F58.h2 = 0;
                D_801F4100_h2F58.w20 = 11;
                goto draw;
            } else if (D_8007E9E8_h2F58.h2 & 0x20) {
                func_801D9220_h2F58(1);
                func_800DCF40_h2F58(D_801F4100_h2F58.w30[3], D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], D_801F4350_h2F58);
                D_801F32C8_h2F58 = 0;
                D_801F32C4_h2F58 = 0;
                func_800DC624_h2F58();
                D_801F4100_h2F58.w20 = 0;
                D_801F4100_h2F58.w24 = 0;
                D_801F4100_h2F58.w28 = 0;
                func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F43B0_h2F58);
                func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4390_h2F58);
                D_801F4100_h2F58.w48 = func_800DD534_h2F58(1, D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], D_801F4354_h2F58, D_801F4350_h2F58, D_801F4358_h2F58);
                D_801F4100_h2F58.w4C = 0;
                D_801F3308_h2F58 = 0;
                func_801D9220_h2F58(8);
                goto draw;
            }
            break;
        }
        if (D_801F3308_h2F58 == 0 && D_801F32D0_h2F58 == 0 && D_801F4100_h2F58.w58 == 0 && D_801F4100_h2F58.w4C >= 27) {
            n = D_801F4100_h2F58.w48;
            if (n < 11) {
                D_801F4100_h2F58.w40[D_801F4100_h2F58.w10] = n - 1;
                n = 11;
            } else {
                D_801F4100_h2F58.w40[D_801F4100_h2F58.w10] = 10;
            }
            if ((D_8007E9E8_h2F58.h6 & 0x1000) && D_801F4100_h2F58.w20 >= 13) {
                D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]--;
                D_801F4100_h2F58.w20 = 11;
                func_801D9220_h2F58(1);
            }
            if ((D_8007E9E8_h2F58.h6 & 0x4000) && D_801F4100_h2F58.w20 >= 13) {
                D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]++;
                D_801F4100_h2F58.w20 = 11;
                func_801D9220_h2F58(1);
            }
            if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] < 0) {
                D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                if (D_801F4100_h2F58.w20 >= 10) {
                    D_801F4100_h2F58.w28--;
                    if (D_801F4100_h2F58.w28 >= 0) {
                        D_801F4100_h2F58.w20 = 0;
                        func_800DC5B0_h2F58();
                    } else {
                        D_801F4100_h2F58.w28 = 0;
                    }
                }
            } else if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] > D_801F4100_h2F58.w40[D_801F4100_h2F58.w10]) {
                D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = D_801F4100_h2F58.w40[D_801F4100_h2F58.w10];
                if (D_801F4100_h2F58.w20 >= 10) {
                    D_801F4100_h2F58.w28++;
                    if (D_801F4100_h2F58.w28 <= n - 11) {
                        D_801F4100_h2F58.w20 = 0;
                        func_800DC4FC_h2F58();
                    } else {
                        D_801F4100_h2F58.w28 = n - 11;
                    }
                }
            }
            if (D_801F4100_h2F58.w28 < 0) {
                D_801F4100_h2F58.w28 = 0;
            } else if (D_801F4100_h2F58.w28 > n - 11) {
                D_801F4100_h2F58.w28 = n - 11;
            }
            if ((D_8007E9E8_h2F58.h6 & 0x8000) && D_801F4100_h2F58.w20 >= 13) {
                if (D_801F3318_h2F58 == 0) {
                    if (D_801F32C4_h2F58 == 0) {
                        D_801F32C0_h2F58 = 1;
                    } else {
                        D_801F32C0_h2F58 = 0;
                    }
                    if (D_801F32C8_h2F58 != 0) {
                        D_801F3314_h2F58 = func_801DFC38_h2F58();
                        D_801F4100_h2F58.w30[2] = D_801F4100_h2F58.w30[1];
                        D_801F330C_h2F58 = 1;
                        D_801F3310_h2F58 = D_801F43D0_h2F58;
                    }
                    func_801E1470_h2F58(D_801F43D0_h2F58, 0);
                } else {
                    D_801F3318_h2F58 = 0;
                    D_801F4100_h2F58.w20 = 11;
                    func_801D9220_h2F58(1);
                }
            }
            if ((D_8007E9E8_h2F58.h6 & 0x2000) && D_801F32C8_h2F58 == 0 && D_801F4100_h2F58.w20 >= 13) {
                if (D_801F3318_h2F58 != 0) {
                    if (D_801F32C4_h2F58 == 0) {
                        D_801F32C0_h2F58 = 1;
                    } else {
                        D_801F32C0_h2F58 = 0;
                    }
                    if (D_801F32C8_h2F58 != 0) {
                        D_801F3314_h2F58 = func_801DFC38_h2F58();
                        D_801F4100_h2F58.w30[2] = D_801F4100_h2F58.w30[1];
                        D_801F330C_h2F58 = 1;
                        D_801F3310_h2F58 = D_801F43D0_h2F58;
                    }
                    func_801E1470_h2F58(D_801F43D0_h2F58, 0);
                    D_801F3318_h2F58 = 0;
                } else {
                    D_801F3318_h2F58 = 1;
                    D_801F4100_h2F58.w20 = 11;
                    func_801D9220_h2F58(1);
                }
            }
        }
        break;
    case 1:
        if (D_801F4100_h2F58.w4C >= 27 && D_801F4100_h2F58.w58 == 0) {
            if ((D_8007E9E8_h2F58.h6 & 0x1000) && D_801F4100_h2F58.w24 >= 11) {
                do { /* FAKE: only steers register allocation */
                    D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]--;
                    if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] < 0) {
                        D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 10;
                    }
                } while (D_801F4390_h2F58[D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]] < 0);
                func_801D9220_h2F58(1);
                func_801E134C_h2F58();
            }
            if ((D_8007E9E8_h2F58.h6 & 0x4000) && D_801F4100_h2F58.w24 >= 11) {
                do { /* FAKE: only steers register allocation */
                    D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]++;
                    if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] >= 11) {
                        D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                    }
                } while (D_801F4390_h2F58[D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]] < 0);
                func_801D9220_h2F58(1);
                func_801E134C_h2F58();
            }
            if ((D_8007E9E8_h2F58.h6 & 0x8000) && D_801F32D0_h2F58 == 0 && D_801F4100_h2F58.w24 >= 11) {
                n = func_801E13B4_h2F58(D_801F43D0_h2F58 - 1, 0);
                if ((D_801F32C4_h2F58 != 0 || D_801F32C8_h2F58 != 0) && func_801E0518_h2F58(func_801DFC38_h2F58(), n) == 0) {
                    break;
                }
                if (D_801F43D0_h2F58 < n && D_801F32C4_h2F58 == 0) {
                    if (D_801F330C_h2F58 == 0) {
                        D_801F4100_h2F58.w58 = 1;
                        D_801F4100_h2F58.w5C = 0;
                        D_801F4100_h2F58.w60 = 2;
                        D_801F4100_h2F58.w20 = 11;
                        func_801D9220_h2F58(1);
                        if (D_801F32C8_h2F58 == 0) {
                            D_801F32BC_h2F58 = 1;
                        } else {
                            D_801F32BC_h2F58 = 0;
                        }
                        break;
                    }
                } else {
                    D_801F43D0_h2F58 = n;
                }
                func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F43B0_h2F58);
                D_801F32D0_h2F58 = 1;
                D_801F32CC_h2F58 = 0;
                D_801F32D4_h2F58 = 0;
                D_801F4100_h2F58.w24 = 0;
                D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                do { /* FAKE: only steers register allocation */
                    D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]++;
                    if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] >= 11) {
                        D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                    }
                } while (D_801F43B0_h2F58[D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]] < 0);
                func_801D9220_h2F58(12);
            }
            if ((D_8007E9E8_h2F58.h6 & 0x2000) && D_801F32D0_h2F58 == 0 && D_801F4100_h2F58.w24 >= 11) {
                n = func_801E13B4_h2F58(D_801F43D0_h2F58 + 1, 1);
                if ((D_801F32C4_h2F58 != 0 || D_801F32C8_h2F58 != 0) && func_801E0518_h2F58(func_801DFC38_h2F58(), n) == 0) {
                    break;
                }
                if (D_801F43D0_h2F58 > n && D_801F32C4_h2F58 == 0) {
                    if (D_801F330C_h2F58 == 0) {
                        D_801F4100_h2F58.w58 = 1;
                        D_801F4100_h2F58.w5C = 0;
                        D_801F4100_h2F58.w60 = 2;
                        D_801F4100_h2F58.w20 = 11;
                        func_801D9220_h2F58(1);
                        if (D_801F32C8_h2F58 == 0) {
                            D_801F32BC_h2F58 = 1;
                        } else {
                            D_801F32BC_h2F58 = 0;
                        }
                        break;
                    }
                } else {
                    D_801F43D0_h2F58 = n;
                }
                func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F43B0_h2F58);
                D_801F32D0_h2F58 = 1;
                D_801F32CC_h2F58 = 0;
                D_801F32D4_h2F58 = 1;
                D_801F4100_h2F58.w24 = 0;
                D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                do { /* FAKE: only steers register allocation */
                    D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]++;
                    if (D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] >= 11) {
                        D_801F4100_h2F58.w30[D_801F4100_h2F58.w10] = 0;
                    }
                } while (D_801F43B0_h2F58[D_801F4100_h2F58.w30[D_801F4100_h2F58.w10]] < 0);
                func_801D9220_h2F58(12);
            }
        }
        break;
    }
    if ((D_8007E9E8_h2F58.h2 & 0x10) && D_801F4100_h2F58.w10 == 0 && (D_8007E9E8_h2F58.h0 & 0xFFEF) == 0 && D_801F4100_h2F58.w4C >= 27 && D_801F3308_h2F58 == 0) {
        func_801D9220_h2F58(1);
        D_801F3308_h2F58 = 4;
        D_801F4100_h2F58.w30[3] = 0;
        D_801F4100_h2F58.w20 = 11;
    }
    if ((D_8007E9E8_h2F58.h2 & 0x20) && D_801F4100_h2F58.w58 == 0 && D_801F32E0_h2F58 == 0 && D_801F32D0_h2F58 == 0 && D_801F4100_h2F58.w4C >= 27) {
        switch (D_801F4100_h2F58.w10) {
        case 0:
            if (D_801F4100_h2F58.w20 < 11) {
                break;
            }
            if (D_801F32C8_h2F58 != 0) {
                k = D_801F4100_h2F58.w28 + D_801F4100_h2F58.w30[0];
                if (k == 0 || (D_801F3318_h2F58 != 0 && k < 2)) {
                    goto deny;
                }
                goto put;
            }
            if (func_801DFBDC_h2F58() != 0) {
                hi = func_801E03B0_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]);
                lo = func_801DF7DC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]);
                id = func_801DFBDC_h2F58();
                if (func_801E044C_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], id) == 0) {
                    break;
                }
                if (hi < func_801DFE08_h2F58(id) - func_801DFDDC_h2F58(id)) {
                    break;
                }
                if (func_801DFE08_h2F58(id) + func_801DFDDC_h2F58(id) < lo) {
                    break;
                }
                n = func_801DFE08_h2F58(id);
                if (n > hi) {
                    n = hi;
                }
                if (n < lo) {
                    n = lo;
                }
                func_800DD798_h2F58(D_801F4100_h2F58.w14, n, D_801F43B0_h2F58);
                func_801E1470_h2F58(n, 0);
                D_801F32C4_h2F58 = 1;
            } else {
                k = D_801F4100_h2F58.w28 + D_801F4100_h2F58.w30[0];
                if (k == 0) {
                    if (D_801F3318_h2F58 != 0) {
                        D_801F3308_h2F58 = 2;
                        D_801F4100_h2F58.w30[3] = 0;
                        D_801F4100_h2F58.w20 = 11;
                    } else {
                        D_801F3308_h2F58 = 1;
                        D_801F4100_h2F58.w30[3] = 1;
                        D_801F4100_h2F58.w20 = 11;
                    }
                } else if (k == 1 && D_801F3318_h2F58 != 0) {
                    D_801F3308_h2F58 = 3;
                    D_801F4100_h2F58.w30[3] = 0;
                    D_801F4100_h2F58.w20 = 11;
                } else {
                    D_801F4100_h2F58.w58 = 1;
                    D_801F4100_h2F58.w5C = 1;
                    D_801F4100_h2F58.w60 = 2;
                    D_801F32E8_h2F58 = 1;
                    D_801F32C4_h2F58 = 1;
                }
            }
            break;
        case 1:
            if (D_801F4100_h2F58.w24 < 11) {
                break;
            }
            {
                s32 e = func_800DD878_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4100_h2F58.w30[1]);

                func_800DD878_h2F58(D_801F4100_h2F58.w14, D_801F3310_h2F58, D_801F4100_h2F58.w30[2]);
                if (D_801F4350_h2F58[D_8006EBC8_h2F58.c[D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]].h40[e] & 0x3FFF].w0 & 0x200) {
                    goto deny;
                }
            }
            if (D_801F330C_h2F58 == 0) {
                D_801F32C8_h2F58 = 1;
                if (D_801F32C4_h2F58 == 0) {
                    D_801F4100_h2F58.w58 = 1;
                    D_801F4100_h2F58.w5C = 0;
                    D_801F4100_h2F58.w60 = 2;
                    break;
                }
            }
            goto put;
        }
        func_801D9220_h2F58(1);
        goto draw;
put:
        func_801D9220_h2F58(23);
        a = func_800DD878_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4100_h2F58.w30[1]);
        if (D_801F330C_h2F58 != 0) {
            b = func_800DD878_h2F58(D_801F4100_h2F58.w14, D_801F3310_h2F58, D_801F4100_h2F58.w30[2]);
            p = D_8006EBC8_h2F58.c[D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]].h40;
            if (func_801E0518_h2F58(p[a] & 0x3FFF, D_801F3310_h2F58) == 0) {
                goto deny;
            }
            item = p[a];
            tmp = func_800DCA94_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a);
            cnt = func_800DCA94_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], b);
            p[a] = p[b];
            func_800DCADC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a, cnt);
            p[b] = item;
            func_800DCADC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], b, tmp);
            func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4390_h2F58);
            D_801F4100_h2F58.w24 = 0;
            D_801F330C_h2F58 = 0;
            D_801F32C8_h2F58 = 0;
            D_801F32C4_h2F58 = 0;
        } else if (D_801F4100_h2F58.w28 + D_801F4100_h2F58.w30[0] == 1) {
            p = D_8006EBC8_h2F58.c[D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]].h40;
            item = p[a];
            if (D_801F4350_h2F58[item & 0x3FFF].w0 & 0x200) {
                D_801F32C8_h2F58 = 0;
                goto deny;
            }
            p[a] = item & 0xC000;
            item &= 0x3FFF;
            if (!(D_801F4350_h2F58[item].w0 & 0x30)) {
                func_800DD6F0_h2F58(item);
            } else {
                for (i = 0; i < func_800DCA94_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a); i++) {
                    func_800DD6F0_h2F58(item);
                }
                func_800DCADC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a, 0);
            }
            D_801F32C8_h2F58 = 0;
            D_801F32C4_h2F58 = 0;
            func_800DC624_h2F58();
            D_801F4100_h2F58.w20 = 0;
            D_801F4100_h2F58.w28 = 0;
            func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4390_h2F58);
            D_801F4100_h2F58.w48 = func_800DD534_h2F58(1, D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], D_801F4354_h2F58, D_801F4350_h2F58, D_801F4358_h2F58);
            if (D_801F4100_h2F58.w10 != 0) {
                D_801F4100_h2F58.w58 = 1;
                D_801F4100_h2F58.w5C = 0;
                D_801F4100_h2F58.w60 = 2;
                D_801F32BC_h2F58 = 1;
            } else {
                D_801F4100_h2F58.w58 = 1;
                D_801F4100_h2F58.w5C = 1;
                D_801F4100_h2F58.w60 = 16;
                D_801F32C0_h2F58 = 1;
            }
        } else {
            n = func_801DFBDC_h2F58();
            if (n == 0) {
                goto draw;
            }
            if (D_801F4350_h2F58[n].b6 - (D_801F4350_h2F58[n].b12 >> 4) <= D_801F43D0_h2F58 + 1 && D_801F4350_h2F58[n].b6 + (D_801F4350_h2F58[n].b12 & 0xF) >= D_801F43D0_h2F58 + 1 && func_801E044C_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], n) != 0) {
                p = D_8006EBC8_h2F58.c[D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14]].h40;
                item = p[a];
                if (D_801F4350_h2F58[item & 0x3FFF].w0 & 0x200) {
                    D_801F32C8_h2F58 = 0;
deny:
                    func_801D9220_h2F58(24);
                    goto draw;
                }
                p[a] = (item & 0xC000) | (n & 0x3FFF);
                item &= 0x3FFF;
                if (!(D_801F4350_h2F58[n].w0 & 0x30)) {
                    func_800DD68C_h2F58(n);
                    if (!(D_801F4350_h2F58[item].w0 & 0x30)) {
                        if (item != 0) {
                            func_800DD6F0_h2F58(item);
                        }
                    } else {
                        if (item != 0) {
                            for (i = 0; i < func_800DCA94_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a); i++) {
                                func_800DD6F0_h2F58(item);
                            }
                        }
                        func_800DCADC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a, 0);
                    }
                } else {
                    for (cnt = 0; cnt < 5; cnt++) {
                        if (func_800DD68C_h2F58(n) == 0) {
                            break;
                        }
                    }
                    if (!(D_801F4350_h2F58[item].w0 & 0x30)) {
                        if (item != 0) {
                            func_800DD6F0_h2F58(item);
                        }
                        func_800DCADC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a, cnt);
                    } else {
                        if (item != 0) {
                            for (i = 0; i < func_800DCA94_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a); i++) {
                                func_800DD6F0_h2F58(item);
                            }
                        }
                        func_800DCADC_h2F58(D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], a, cnt);
                    }
                }
                D_801F32C8_h2F58 = 0;
                D_801F32C4_h2F58 = 0;
                func_800DD798_h2F58(D_801F4100_h2F58.w14, D_801F43D0_h2F58, D_801F4390_h2F58);
                D_801F4100_h2F58.w48 = func_800DD534_h2F58(1, D_8006EBC8_h2F58.s.b2DE4[D_801F4100_h2F58.w14], D_801F4354_h2F58, D_801F4350_h2F58, D_801F4358_h2F58);
                if (D_801F4100_h2F58.w28 + D_801F4100_h2F58.w30[0] > D_801F4100_h2F58.w48) {
                    D_801F4100_h2F58.w30[0]--;
                    if (D_801F4100_h2F58.w30[0] < 0) {
                        D_801F4100_h2F58.w28--;
                        D_801F4100_h2F58.w30[0] = 0;
                    }
                    if (D_801F4100_h2F58.w28 < 0) {
                        D_801F4100_h2F58.w28 = 0;
                    }
                }
                if (D_801F4100_h2F58.w28 + 11 > D_801F4100_h2F58.w48 && D_801F4100_h2F58.w28 != 0) {
                    D_801F4100_h2F58.w28--;
                }
                func_800DC624_h2F58();
                D_801F4100_h2F58.w20 = 0;
                if (D_801F4100_h2F58.w10 != 0) {
                    D_801F4100_h2F58.w58 = 1;
                    D_801F4100_h2F58.w5C = 0;
                    D_801F4100_h2F58.w60 = 2;
                    D_801F32BC_h2F58 = 1;
                    D_801F3304_h2F58 = 0;
                } else {
                    D_801F4100_h2F58.w58 = 1;
                    D_801F4100_h2F58.w5C = 1;
                    D_801F4100_h2F58.w60 = 16;
                    D_801F32C0_h2F58 = 1;
                    D_801F3304_h2F58 = 1;
                }
            } else {
                func_801D9220_h2F58(24);
                if (D_801F4100_h2F58.w10 != 0) {
                    D_801F32C8_h2F58 = 0;
                } else {
                    D_801F32C4_h2F58 = 0;
                }
            }
        }
    }
draw:
    func_801E150C_h2F58();
    func_801E1DC8_h2F58();
    if ((D_8007E9E8_h2F58.h2 & 0x40) && D_801F32D0_h2F58 == 0) {
        func_801D9220_h2F58(6);
        if (D_801F32C8_h2F58 != 0) {
            D_801F4100_h2F58.w58 = 1;
            D_801F4100_h2F58.w5C = 1;
            D_801F4100_h2F58.w60 = 2;
            D_801F32C0_h2F58 = 1;
            D_801F32C8_h2F58 = 0;
            D_801F330C_h2F58 = 0;
            func_801E134C_h2F58();
        } else if (D_801F32C4_h2F58 != 0 || D_801F4100_h2F58.w10 == 1) {
            if (D_801F32C4_h2F58 != 0 || D_801F4100_h2F58.w24 >= 11) {
                D_801F4100_h2F58.w58 = 1;
                D_801F4100_h2F58.w5C = 0;
                D_801F4100_h2F58.w60 = 2;
                D_801F32BC_h2F58 = 1;
                D_801F330C_h2F58 = 0;
                D_801F32C4_h2F58 = 0;
                D_801F4100_h2F58.w20 = 11;
            }
        } else if (D_801F3308_h2F58 == 0) {
            func_801DFB2C_h2F58();
            D_801F3190_h2F58 = 1;
            D_801F4100_h2F58.w8 = 1;
            D_801F4100_h2F58.w64 = 3;
            return 1;
        } else {
            D_801F3308_h2F58 = 0;
            D_801F4100_h2F58.w20 = 11;
        }
    }
    if (func_801D9620_h2F58() == -1) {
        if ((D_8007E9E8_h2F58.h2 & 4) && D_801F4100_h2F58.w4C >= 27 && D_801F32D0_h2F58 == 0 && D_801F32E0_h2F58 == 0) {
            func_801D9220_h2F58(1);
            func_801DFB2C_h2F58();
            func_801DF710_h2F58();
            D_801F4100_h2F58.w8 = 1;
            D_801F3190_h2F58 = 1;
            D_801F4100_h2F58.w14--;
            if (D_801F4100_h2F58.w14 < 0) {
                D_801F4100_h2F58.w14 = D_801F3188_h2F58 - 1;
            }
            return 8;
        }
        if ((D_8007E9E8_h2F58.h2 & 8) && D_801F4100_h2F58.w4C >= 27 && D_801F32D0_h2F58 == 0 && D_801F32E0_h2F58 == 0) {
            func_801D9220_h2F58(1);
            func_801DFB2C_h2F58();
            func_801DF710_h2F58();
            D_801F4100_h2F58.w8 = 1;
            D_801F3190_h2F58 = 1;
            D_801F4100_h2F58.w14++;
            if (D_801F4100_h2F58.w14 >= D_801F3188_h2F58) {
                D_801F4100_h2F58.w14 = 0;
            }
            return 8;
        }
    }
    return 0;
}

extern s32 D_801F4100_hm5318[] asm("D_801F4100"); extern s32 D_801F4408_hm5318 asm("D_801F4408"); extern s32 D_801F4410_hm5318 asm("D_801F4410"); extern s32 D_801F4418_hm5318[8] asm("D_801F4418");
void func_8004582C_hm5318(s32) asm("func_8004582C"); s32 func_80044924_hm5318(s32) asm("func_80044924"); s32 func_8003D8F4_hm5318(s32, s32, s32) asm("func_8003D8F4"); void func_80046698_hm5318(s32 *, s32) asm("func_80046698");
void func_801E5318(void) { func_8004582C_hm5318(9); D_801F4100_hm5318[0x60] = func_8003D8F4_hm5318(func_80044924_hm5318(8), 0, 6); D_801F4408_hm5318 = func_8003D8F4_hm5318(func_80044924_hm5318(0xA), 0, 6); D_801F4410_hm5318 = func_8003D8F4_hm5318(func_80044924_hm5318(0xB), 0, 6); D_801F4418_hm5318[0] = 8; D_801F4418_hm5318[1] = D_801F4100_hm5318[0x60]; D_801F4418_hm5318[2] = 0xA; D_801F4418_hm5318[3] = D_801F4408_hm5318; D_801F4418_hm5318[4] = 0xB; D_801F4418_hm5318[5] = D_801F4410_hm5318; D_801F4418_hm5318[7] = 0; func_80046698_hm5318(D_801F4418_hm5318, 0); }

typedef struct { s16 x, y, w, h; } Rc_h53E8;
typedef struct { u8 p[0x2DE4]; u8 b2DE4[4]; u8 n[8][16]; } Sg_h53E8;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64; u8 p[0x14]; s32 a7C[31]; u8 p1[0x88]; s32 w180; } Me_h53E8;
extern s32 func_80044924_h53E8(s32) asm("func_80044924");
extern void *func_8003D8F4_h53E8(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h53E8(s32, void *, s32) asm("func_80045F14");
extern s32 func_80044EE0_h53E8(s32) asm("func_80044EE0");
extern void func_8004582C_h53E8(s32) asm("func_8004582C");
extern Me_h53E8 D_801F4100_h53E8 asm("D_801F4100");
extern Sg_h53E8 D_8006EBC8_h53E8 asm("D_8006EBC8");
extern void *D_801F440C_h53E8 asm("D_801F440C");
extern s32 D_801F4408_h53E8 asm("D_801F4408");
extern s32 D_801F40D4_h53E8 asm("D_801F40D4");
extern void func_801D958C_h53E8(s32) asm("func_801D958C");
extern void func_801D85A8_h53E8() asm("func_801D85A8");
extern void func_801D6618_h53E8(s32) asm("func_801D6618");
extern void func_800DC498_h53E8(s32, s32) asm("func_800DC498");
extern void func_800DC624_h53E8() asm("func_800DC624");
extern s32 func_800DDA88_h53E8(s32, s32, s32, s32, s32, void *, s32) asm("func_800DDA88");
extern void func_801E55E8_h53E8() asm("func_801E55E8");
extern void func_801E5630_h53E8(s32, s32) asm("func_801E5630");
void func_801E53E8(void) {
    s32 unused[8];
    Rc_h53E8 r = { 0x220, 0, 0x20, 0x100 };
    s32 i;

    func_801D958C_h53E8(1);
    D_801F440C_h53E8 = func_8003D8F4_h53E8(0x300, 0, 6);
    func_80044EE0_h53E8(0);
    func_801D85A8_h53E8();
    func_801D6618_h53E8(D_801F4100_h53E8.w14);
    D_801F4100_h53E8.w28 = 0;
    D_801F4100_h53E8.w20 = 0;
    func_800DC498_h53E8(0x10, 0xB);
    func_800DC624_h53E8();
    D_801F4100_h53E8.w40 = 4;
    D_801F4100_h53E8.w44 = 0xA;
    D_801F4100_h53E8.w50 = 2;
    D_801F40D4_h53E8 = 0x80;
    D_801F4100_h53E8.w20 = 0;
    D_801F4100_h53E8.w10 = 0;
    D_801F4100_h53E8.w34 = 0;
    D_801F4100_h53E8.w30 = 0;
    D_801F4100_h53E8.w4C = 0;
    D_801F4100_h53E8.w48 = func_800DDA88_h53E8(0, 0, D_8006EBC8_h53E8.b2DE4[D_801F4100_h53E8.w14], D_801F4408_h53E8, D_801F4100_h53E8.w180, D_801F440C_h53E8, 0);
    for (i = 0; i < 3; i++) {
        D_801F4100_h53E8.a7C[i + 12] = 0;
        D_801F4100_h53E8.a7C[i + 28] = 0;
    }
    func_801E55E8_h53E8();
    func_801E5630_h53E8(2, 2);
}

typedef struct { s16 x, y, w, h; } R554C;
typedef struct { R554C r; u8 pad[0x4090 - 8]; } S554C;
extern s32 D_801F36DC_hm554C asm("D_801F36DC"); extern s32 D_801F414C_hm554C asm("D_801F414C"); extern S554C D_8007EE88_hm554C[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E554C(void) { D_801F36DC_hm554C = 1; D_801F414C_hm554C = 2; SETR(&D_8007EE88_hm554C[0].r, 0, 0, 0x100, 0x1C0); SETR(&D_8007EE88_hm554C[1].r, 0, 0, 0x100, 0x1C0); }
#undef SETR

typedef struct { s16 x, y, w, h; } R559C;
typedef struct { R559C r; u8 pad[0x4090 - 8]; } S559C;
extern s32 D_801F36E0_hm559C asm("D_801F36E0"); extern s32 D_801F414C_hm559C asm("D_801F414C"); extern S559C D_8007EE88_hm559C[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E559C(void) { D_801F36E0_hm559C = 1; D_801F414C_hm559C = 0; SETR(&D_8007EE88_hm559C[0].r, 0x100, 0, 0x100, 0x1C0); SETR(&D_8007EE88_hm559C[1].r, 0x100, 0, 0x100, 0x1C0); }
#undef SETR

typedef struct { s16 x, y, w, h; } R55E8;
typedef struct { R55E8 r; u8 pad[0x4090 - 8]; } S55E8;
extern s32 D_801F36E0_hm55E8 asm("D_801F36E0"); extern s32 D_801F36DC_hm55E8 asm("D_801F36DC"); extern S55E8 D_8007EE88_hm55E8[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E55E8(void) { D_801F36E0_hm55E8 = 0; D_801F36DC_hm55E8 = 0; SETR(&D_8007EE88_hm55E8[0].r, 0, 0, 0x200, 0x1C0); SETR(&D_8007EE88_hm55E8[1].r, 0, 0, 0x200, 0x1C0); }
#undef SETR

extern s32 D_801F4438_b30 asm("D_801F4438");
extern s32 D_801F443C_b30 asm("D_801F443C");

void func_801E5630(s32 arg0, s32 arg1) {
    D_801F4438_b30 = arg0;
    D_801F443C_b30 = arg1;
}

extern s32 D_801F4438_hm5644 asm("D_801F4438"); extern s32 D_801F443C_hm5644 asm("D_801F443C"); void func_801E554C_hm5644(void) asm("func_801E554C"); void func_801E559C_hm5644(void) asm("func_801E559C");
void func_801E5644(void) { s32 v = D_801F4438_hm5644; if (v != 0) { if (D_801F443C_hm5644 == 0) { switch (v) { case 1: func_801E554C_hm5644(); break; case 2: func_801E559C_hm5644(); break; } D_801F4438_hm5644 = 0; } else { D_801F443C_hm5644--; } } }

typedef struct { s16 x, y, w, h; } R56C0;
typedef struct { R56C0 r; u8 pad[0x4090 - 8]; } S56C0;
extern s32 D_801F4100_hm56C0[] asm("D_801F4100"); extern s32 D_801F36DC_hm56C0 asm("D_801F36DC"); extern S56C0 D_8007EE88_hm56C0[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E56C0(void) { if (D_801F36DC_hm56C0 != 0) { if (D_801F4100_hm56C0[0x13] == 0) { D_801F36DC_hm56C0 = 0; SETR(&D_8007EE88_hm56C0[0].r, 0, 0, 0x200, 0x1C0); SETR(&D_8007EE88_hm56C0[1].r, 0, 0, 0x200, 0x1C0); } else { D_801F4100_hm56C0[0x13]--; } } }
#undef SETR

typedef struct { s16 x, y, w, h; } R5730;
typedef struct { R5730 r; u8 pad[0x4090 - 8]; } S5730;
extern s32 D_801F36E0_hm5730 asm("D_801F36E0"); extern s32 D_801F4120_hm5730 asm("D_801F4120"); extern S5730 D_8007EE88_hm5730[] asm("D_8007EE88");
#define SETR(r, a, b, c, d) (r)->x = a, (r)->y = b, (r)->w = c, (r)->h = d
void func_801E5730(void) { if (D_801F36E0_hm5730 != 0 && D_801F4120_hm5730 >= 0x11) { D_801F36E0_hm5730 = 0; SETR(&D_8007EE88_hm5730[0].r, 0, 0, 0x200, 0x1C0); SETR(&D_8007EE88_hm5730[1].r, 0, 0, 0x200, 0x1C0); } }
#undef SETR

typedef struct { u8 pad[0xF44]; u16 m; u8 pad2[0xF51 - 0xF46]; u8 b; u8 pad3[0xF64 - 0xF52]; u16 a[0x30]; } S5794;
extern S5794 D_8006EBC8_hm5794 asm("D_8006EBC8");
void func_801E5794(s32 a0) { u16 *p = D_8006EBC8_hm5794.a; s32 i; if (a0 != 0x13) return; if (D_8006EBC8_hm5794.m == 0x40) { D_8006EBC8_hm5794.b = 0x32; for (i = 0; i < 0x30; i++) { if ((p[i] & 0x3FFF) == 0xDA) p[i] = (p[i] & 0x4000) | 0x9A; if ((p[i] & 0x3FFF) == 0xDB) p[i] = (p[i] & 0x4000) | 0x9B; } } else { D_8006EBC8_hm5794.b = a0; for (i = 0; i < 0x30; i++) { if ((p[i] & 0x3FFF) == 0x9A) p[i] = (p[i] & 0x4000) | 0xDA; if ((p[i] & 0x3FFF) == 0x9B) p[i] = (p[i] & 0x4000) | 0xDB; } } }

typedef struct { u8 p[0x20]; u16 h20, h22, h24, h26, h28; u8 p1[6]; u16 h30[8]; u16 h40[0x34]; s32 wA8, wAC; u8 p2[0x1C]; } Ch_h5888;
typedef struct { u8 p[0x14]; s32 w14, w18; } Eq_h5888;
typedef struct { u8 p[0x180]; Eq_h5888 *w180; } Gl_h5888;
extern Ch_h5888 D_8006EBC8_h5888[] asm("D_8006EBC8");
extern Gl_h5888 D_801F4100_h5888 asm("D_801F4100");
void func_801E5888(s32 a) {
    s32 t[3];
    s32 i;
    u32 n, m;
    s32 h, l;

    n = D_8006EBC8_h5888[a].h20;
    m = D_8006EBC8_h5888[a].h22;
    t[0] = D_8006EBC8_h5888[a].h24;
    t[1] = D_8006EBC8_h5888[a].h26;
    t[2] = D_8006EBC8_h5888[a].h28;
    h = 0;
    l = 0;
    if (n != 0) {
        h = D_801F4100_h5888.w180[n].w14;
        l = D_801F4100_h5888.w180[n].w18;
    }
    if (m != 0) {
        h |= D_801F4100_h5888.w180[m].w14;
        l |= D_801F4100_h5888.w180[m].w18;
    }
    for (i = 0; i < 3; i++) {
        if (t[i] != 0) {
            h |= D_801F4100_h5888.w180[t[i]].w14;
            l |= D_801F4100_h5888.w180[t[i]].w18;
        }
    }
    D_8006EBC8_h5888[a].wA8 = (D_8006EBC8_h5888[a].wA8 & 0x400400) | h;
    D_8006EBC8_h5888[a].wAC = l;
}

typedef struct { u8 p[0x18]; u8 b18, b19, b1A, b1B, b1C, b1D; u8 q[2]; u16 h20, h22, h24[3]; u8 r[0xA2]; } Pc_h59BC;
typedef union { Pc_h59BC c[44]; struct { u8 p[0x2718]; u16 h2718[0x180]; u8 b2A18[0x3CC]; u8 b2DE4[4]; } s; } Sv_h59BC;
typedef struct { u8 p[4]; u8 b4, b5, b6, b7; u16 h8; u8 q[0x12]; } Eq_h59BC;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C; s32 w30[4]; s32 w40[2]; s32 w48, w4C, w50, w54, w58, w5C, w60, w64; s32 w68[5]; u8 q[0x104]; Eq_h59BC *w180; } Mu_h59BC;
typedef struct { u16 h0, h2, h4, h6; } Q4_h59BC;
extern Mu_h59BC D_801F4100_h59BC asm("D_801F4100");
extern s32 D_801F4000_h59BC[] asm("D_801F4000");
extern s32 D_8007EE0C_h59BC asm("D_8007EE0C");
extern s32 D_801F3188_h59BC asm("D_801F3188");
extern s32 D_801F3190_h59BC asm("D_801F3190");
extern s32 D_801F36D0_h59BC asm("D_801F36D0");
extern s32 D_801F36D4_h59BC asm("D_801F36D4");
extern s32 D_801F36D8_h59BC asm("D_801F36D8");
extern s32 D_801F36DC_h59BC asm("D_801F36DC");
extern s32 D_801F36E0_h59BC asm("D_801F36E0");
extern s32 D_801F36E8_h59BC asm("D_801F36E8");
extern void *D_801F4408_h59BC asm("D_801F4408");
extern s16 *D_801F440C_h59BC asm("D_801F440C");
extern s32 D_801F4410_h59BC asm("D_801F4410");
extern Q4_h59BC D_8007E9E8_h59BC asm("D_8007E9E8");
extern Sv_h59BC D_8006EBC8_h59BC asm("D_8006EBC8");
extern void func_801E5644_h59BC(void) asm("func_801E5644");
extern void func_801E56C0_h59BC(void) asm("func_801E56C0");
extern void func_801E5730_h59BC(void) asm("func_801E5730");
extern void func_801E55E8_h59BC(void) asm("func_801E55E8");
extern void func_801E5318_h59BC(void) asm("func_801E5318");
extern void func_801E5630_h59BC(s32, s32) asm("func_801E5630");
extern void func_801E5794_h59BC(s32) asm("func_801E5794");
extern void func_801E5888_h59BC(s32) asm("func_801E5888");
extern void func_800DDD44_h59BC(s32) asm("func_800DDD44");
extern void func_800DDDA8_h59BC(s32) asm("func_800DDDA8");
extern void func_800DC624_h59BC(void) asm("func_800DC624");
extern s32 func_800DC63C_h59BC(void) asm("func_800DC63C");
extern s32 func_800DC684_h59BC(char *) asm("func_800DC684");
extern s32 func_800DDA88_h59BC(s32, s32, s32, void *, void *, void *, s32) asm("func_800DDA88");
extern s32 func_801D9620_h59BC(void) asm("func_801D9620");
extern void func_8003D504_h59BC() asm("func_8003D504");
extern void func_801D6490_h59BC(s32, s32, char *, s32) asm("func_801D6490");
extern void func_801D6328_h59BC(s32, s32, char *, s32, s32) asm("func_801D6328");
extern void func_801D79D0_h59BC(s32, s32, s32, s32) asm("func_801D79D0");
extern s32 func_80022238_h59BC(s32, s32) asm("func_80022238");
extern void func_801D9220_h59BC(s32) asm("func_801D9220");
extern void func_800DC5B0_h59BC(void) asm("func_800DC5B0");
extern void func_800DC4FC_h59BC(void) asm("func_800DC4FC");
extern void func_801D6F90_h59BC(s32, s32, s32, s32, s32) asm("func_801D6F90");
extern void func_801D6D60_h59BC(s32, s32, s32, s32, s32) asm("func_801D6D60");
extern void func_801D68BC_h59BC(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern char *func_801D68A8_h59BC(s32, s32) asm("func_801D68A8");
extern void func_801D6974_h59BC(s32, s32, s32, s32) asm("func_801D6974");
extern s32 func_80029684_h59BC(char *, const char *, ...) asm("func_80029684");
extern void func_801D64B8_h59BC(s32, s32, char *, s32, s32) asm("func_801D64B8");
extern char *func_801D6860_h59BC(s32, s32) asm("func_801D6860");
extern void func_801D57C4_h59BC(char *, s32, s32, s32) asm("func_801D57C4");
/* Equip page: stats before and after, item list, pad input. */
/* Equip page: stats before and after, item list, pad input. */
s32 func_801E59BC(void) {
    s32 px[2] = { 0x2A, 0xFD };
    s32 py[6] = { 0x2A, 0xC4, 0xF4, 0x124, 0x13C, 0x154 };
    static const char fmt3[] = "%3d"; /* own copy: this was a separate object file */
    s32 old[3];
    s32 nw[3];
    char buf[16];
    char buf2[16];
    s32 i, a0, b0, a1, b1, os18, os19, os1C, os1D, os1A, os1B, c1, c2, ns18, ns19, ns1A, ns1B, ns1C, ns1D, k, n, d, t, it, item, y, *p, t1, t2, col, e, m, q;

    func_801E5644_h59BC();
    func_801E56C0_h59BC();
    func_801E5730_h59BC();
    if (D_801F4100_h59BC.w50 != 0) {
        D_801F4100_h59BC.w50--;
    }
    a0 = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h20;
    b0 = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h22;
    old[0] = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h24[0];
    old[1] = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h24[1];
    old[2] = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h24[2];
    os18 = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b18;
    os19 = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b19;
    os1A = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1A;
    os1B = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1B;
    os1C = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1C;
    os1D = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1D;
    for (i = 0; i < 3; i++) {
        s32 e = old[i];
        Eq_h59BC *p = (Eq_h59BC *)(e * 28 + (s32)D_801F4100_h59BC.w180);
        s32 f = p->h8;

        if (e != 0) {
            if (f & 0x20) {
                os18 += p->b4;
                os1C += p->b5;
                os1A += p->b6 / 3;
            } else if (f & 0x40) {
                os19 += p->b4;
                os1D += p->b5;
                os1B += p->b6;
            }
        }
    }
    os18 += D_801F4100_h59BC.w180[a0].b4;
    os19 += D_801F4100_h59BC.w180[b0].b4;
    os1C += D_801F4100_h59BC.w180[a0].b5;
    os1D += D_801F4100_h59BC.w180[b0].b5;
    os1A = os1A * 2 / 3 + D_801F4100_h59BC.w180[a0].b6 / 3;
    os1B += D_801F4100_h59BC.w180[b0].b6;
    D_801F36D4_h59BC = 0;
    D_801F36D8_h59BC = 0;
    it = D_801F440C_h59BC[D_801F4100_h59BC.w28 + D_801F4100_h59BC.w30[1]];
    item = D_8006EBC8_h59BC.s.h2718[it & 0x3FFF];
    if (it & 0x8000) {
        D_801F36D4_h59BC = 1;
        D_801F36D8_h59BC = 1;
    } else if (it & 0x4000) {
        item = 0;
    }
    a1 = a0;
    b1 = b0;
    nw[0] = old[0];
    nw[1] = old[1];
    nw[2] = old[2];
    switch (D_801F4100_h59BC.w30[0]) {
    case 0:
        a1 = item;
        break;
    case 1:
        b1 = item;
        break;
    case 2:
    case 3:
    case 4:
        nw[D_801F4100_h59BC.w30[0] - 2] = item;
        if (item == 0 && old[D_801F4100_h59BC.w30[0] - 2] != 0) {
            D_801F36D4_h59BC = 1;
            D_801F36D8_h59BC = 1;
        }
        break;
    }
    ns18 = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b18;
    ns19 = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b19;
    ns1A = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1A;
    ns1B = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1B;
    ns1C = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1C;
    ns1D = D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].b1D;
    for (i = 0; i < 3; i++) {
        s32 e = nw[i];
        Eq_h59BC *p = (Eq_h59BC *)(e * 28 + (s32)D_801F4100_h59BC.w180);
        s32 f = p->h8;

        if (e != 0) {
            if (f & 0x20) {
                ns18 += p->b4;
                ns1C += p->b5;
                ns1A += p->b6 / 3;
            } else if (f & 0x40) {
                ns19 += p->b4;
                ns1D += p->b5;
                ns1B += p->b6;
            }
        }
    }
    ns18 += D_801F4100_h59BC.w180[a1].b4;
    ns19 += D_801F4100_h59BC.w180[b1].b4;
    ns1C += D_801F4100_h59BC.w180[a1].b5;
    ns1D += D_801F4100_h59BC.w180[b1].b5;
    ns1A = ns1A * 2 / 3 + D_801F4100_h59BC.w180[a1].b6 / 3;
    ns1B += D_801F4100_h59BC.w180[b1].b6;
    if ((D_8007E9E8_h59BC.h6 & 0x1000) && D_801F4100_h59BC.w20 >= 11) {
        D_801F4100_h59BC.w30[D_801F4100_h59BC.w10]--;
        if (D_801F4100_h59BC.w10 == 0) {
            D_801F36D0_h59BC = 1;
        } else {
            D_801F4100_h59BC.w20 = 11;
            func_801E5630_h59BC(2, 0);
        }
        func_801D9220_h59BC(1);
    }
    if ((D_8007E9E8_h59BC.h6 & 0x4000) && D_801F4100_h59BC.w20 >= 11) {
        D_801F4100_h59BC.w30[D_801F4100_h59BC.w10]++;
        if (D_801F4100_h59BC.w10 == 0) {
            D_801F36D0_h59BC = 1;
        } else {
            D_801F4100_h59BC.w20 = 11;
            func_801E5630_h59BC(2, 0);
        }
        func_801D9220_h59BC(1);
    }
    if (D_801F36D0_h59BC != 0) {
        func_801E55E8_h59BC();
        func_801E5630_h59BC(2, 2);
        D_801F4100_h59BC.w20 = 0;
        func_800DC624_h59BC();
    }
    if (D_801F4100_h59BC.w10 != 0) {
        n = D_801F4100_h59BC.w48;
        if (n < 11) {
            n = 11;
        }
        if (D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] < 0) {
            D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] = 0;
            if (D_801F4100_h59BC.w20 >= 11 && D_801F4100_h59BC.w28 > 0) {
                D_801F4100_h59BC.w28--;
                D_801F4100_h59BC.w20 = 0;
                func_800DC5B0_h59BC();
            }
        } else if (D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] > D_801F4100_h59BC.w40[D_801F4100_h59BC.w10]) {
            D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] = D_801F4100_h59BC.w40[D_801F4100_h59BC.w10];
            if (D_801F4100_h59BC.w20 >= 11 && D_801F4100_h59BC.w28 < n - 11) {
                D_801F4100_h59BC.w28++;
                D_801F4100_h59BC.w20 = 0;
                func_800DC4FC_h59BC();
            }
        }
    } else {
        if (D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] < 0) {
            D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] = D_801F4100_h59BC.w40[D_801F4100_h59BC.w10];
        } else if (D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] > D_801F4100_h59BC.w40[D_801F4100_h59BC.w10]) {
            D_801F4100_h59BC.w30[D_801F4100_h59BC.w10] = 0;
        }
    }
    if (D_801F36E0_h59BC == 0) {
        c1 = 99;
        if (os1A < 100) {
            c1 = os1A;
        }
        c2 = 99;
        if (os1B < 100) {
            c2 = os1B;
        }
        func_80029684_h59BC(buf, fmt3, os18);
        func_801D6490_h59BC(px[0] + 0x3A, py[0] + 0x5F, buf, D_8007EE0C_h59BC + 0x14);
        func_80029684_h59BC(buf, fmt3, os19);
        func_801D6490_h59BC(px[0] + 0x3A, py[0] + 0x6F, buf, D_8007EE0C_h59BC + 0x14);
        func_80029684_h59BC(buf, fmt3, os1C);
        func_801D6490_h59BC(px[0] + 0x3A, py[0] + 0x7F, buf, D_8007EE0C_h59BC + 0x14);
        func_80029684_h59BC(buf, fmt3, os1D);
        func_801D6490_h59BC(px[0] + 0x88, py[0] + 0x7F, buf, D_8007EE0C_h59BC + 0x14);
        func_80029684_h59BC(buf, fmt3, c1);
        func_801D6490_h59BC(px[0] + 0x88, py[0] + 0x5F, buf, D_8007EE0C_h59BC + 0x14);
        func_80029684_h59BC(buf, fmt3, c2);
        func_801D6490_h59BC(px[0] + 0x88, py[0] + 0x6F, buf, D_8007EE0C_h59BC + 0x14);
        if (D_801F4100_h59BC.w10 != 0 && D_801F36D4_h59BC != 0) {
            s32 cl[6] = { 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080 };
            u8 unused[0x18]; /* FAKE: unused stack slot */ /* FAKE: unused stack slot */

            if (os18 < ns18) {
                cl[0] = 0x4E77;
            } else if (ns18 < os18) {
                cl[0] = 0x9F6D00;
            }
            if (os19 < ns19) {
                cl[1] = 0x4E77;
            } else if (ns19 < os19) {
                cl[1] = 0x9F6D00;
            }
            if (os1C < ns1C) {
                cl[2] = 0x4E77;
            } else if (ns1C < os1C) {
                cl[2] = 0x9F6D00;
            }
            if (os1D < ns1D) {
                cl[3] = 0x4E77;
            } else if (ns1D < os1D) {
                cl[3] = 0x9F6D00;
            }
            if (os1A < ns1A) {
                cl[4] = 0x4E77;
            } else if (ns1A < os1A) {
                cl[4] = 0x9F6D00;
            }
            if (os1B < ns1B) {
                cl[5] = 0x4E77;
            } else if (ns1B < os1B) {
                cl[5] = 0x9F6D00;
            }
            t1 = 99;
            if (ns1A < 100) {
                t1 = ns1A;
            }
            ns1A = t1;
            t2 = 99;
            if (ns1B < 100) {
                t2 = ns1B;
            }
            ns1B = t2;
            func_80029684_h59BC(buf2, fmt3, ns18);
            func_801D6328_h59BC(px[0] + 0x3A, py[0] + 0x2F, buf2, cl[0], D_8007EE0C_h59BC + 0x14);
            func_80029684_h59BC(buf2, fmt3, ns19);
            func_801D6328_h59BC(px[0] + 0x3A, py[0] + 0x3F, buf2, cl[1], D_8007EE0C_h59BC + 0x14);
            func_80029684_h59BC(buf2, fmt3, ns1C);
            func_801D6328_h59BC(px[0] + 0x3A, py[0] + 0x4F, buf2, cl[2], D_8007EE0C_h59BC + 0x14);
            func_80029684_h59BC(buf2, fmt3, ns1D);
            func_801D6328_h59BC(px[0] + 0x88, py[0] + 0x4F, buf2, cl[3], D_8007EE0C_h59BC + 0x14);
            func_80029684_h59BC(buf2, fmt3, ns1A);
            func_801D6328_h59BC(px[0] + 0x88, py[0] + 0x2F, buf2, cl[4], D_8007EE0C_h59BC + 0x14);
            func_80029684_h59BC(buf2, fmt3, ns1B);
            func_801D6328_h59BC(px[0] + 0x88, py[0] + 0x3F, buf2, cl[5], D_8007EE0C_h59BC + 0x14);
        }
        i = 0;
        y = 0x10;
        p = old;
        func_801D6F90_h59BC(px[0], py[0], D_801F4100_h59BC.w14, D_801F4100_h59BC.w10 + 2, D_8007EE0C_h59BC + 0x14);
        func_801D57C4_h59BC(func_801D6860_h59BC(0, a0), px[0] + 0x28, py[1] + y, 0x808080);
        func_801D57C4_h59BC(func_801D6860_h59BC(0, b0), px[0] + 0x28, py[2] + y, 0x808080);
        for (; i < 3; i++) {
            func_801D57C4_h59BC(func_801D6860_h59BC(0, *p), px[0] + 0x28, py[3] + y, 0x808080);
            p++;
            y += 0x18;
        }
        func_801D6974_h59BC(px[0] + 0xA, py[D_801F4100_h59BC.w30[0] + 1] + 0x10, D_801F4100_h59BC.w10 == 0, D_8007EE0C_h59BC + 0x10);
        func_801D68BC_h59BC(px[0], py[1], D_801F4000_h59BC[0], 0x31, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
        func_801D68BC_h59BC(px[0], py[2], D_801F4000_h59BC[0], 0x32, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
        func_801D68BC_h59BC(px[0], py[3], D_801F4000_h59BC[0], 0x33, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
        switch (D_801F4100_h59BC.w14) {
        case 0:
            func_801D6D60_h59BC(3, 0x10, 0, D_8007EE0C_h59BC + 0x28, 0x404040);
            break;
        case 1:
        case 2:
            func_801D6D60_h59BC(D_801F4100_h59BC.w14, 0x10, 0, D_8007EE0C_h59BC + 0x28, 0x404040);
            break;
        }
    }
    if (D_801F4100_h59BC.w10 == 1) {
        func_801D6974_h59BC(px[1] + 0x14, D_801F4100_h59BC.w30[1] * 24 + 0x2B, 1, D_8007EE0C_h59BC + 0x10);
    }
    k = D_801F4100_h59BC.w30[0];
    if (k >= 3) {
        k = 2;
    }
    if (D_801F36D0_h59BC != 0) {
        s32 u = D_801F4100_h59BC.w30[0] - 2;

        t = D_801F4100_h59BC.w48 = func_800DDA88_h59BC(k, 0, D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14], D_801F4408_h59BC, D_801F4100_h59BC.w180, D_801F440C_h59BC, u);
        D_801F36D0_h59BC = 0;
        if (D_801F4100_h59BC.w10 != 0) {
            if (D_801F4100_h59BC.w28 + D_801F4100_h59BC.w30[1] > t) {
                D_801F4100_h59BC.w30[1]--;
                if (D_801F4100_h59BC.w30[1] < 0) {
                    D_801F4100_h59BC.w28--;
                    D_801F4100_h59BC.w30[1] = 0;
                }
                if (D_801F4100_h59BC.w28 < 0) {
                    D_801F4100_h59BC.w28 = 0;
                }
            }
        } else if (D_801F4100_h59BC.w28 + D_801F4100_h59BC.w30[1] > t) {
            if (t < 11) {
                D_801F4100_h59BC.w28 = 0;
                D_801F4100_h59BC.w30[1] = t;
            } else {
                D_801F4100_h59BC.w30[1] = 10;
                D_801F4100_h59BC.w28 = t - 10;
            }
        }
    }
    func_801D68BC_h59BC(px[1], 0x1B, D_801F4000_h59BC[0], k + 0x3A, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
    func_801D68BC_h59BC(0xFD, 0x14C, D_801F4000_h59BC[0], 0x36, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
    if (func_801D9620_h59BC() == -1) {
        func_801D68BC_h59BC(0x32, 0x182, D_801F4000_h59BC[0], func_80022238_h59BC(0, 4) + 0x7C, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
        func_801D68BC_h59BC(0xB9, 0x182, D_801F4000_h59BC[0], func_80022238_h59BC(0, 5) + 0x7C, D_8007EE0C_h59BC + 0x14, 0, 0x808080);
    }
    func_801D79D0_h59BC(D_801F4100_h59BC.w8, D_8007EE0C_h59BC + 0x14, 0, 0);
    m = D_801F4100_h59BC.w48;
    if (m < 11) {
        m = 11;
    }
    d = D_801F36E8_h59BC >> 16;
    if (D_801F4100_h59BC.w28 > 0) {
        func_801D68BC_h59BC(px[1] + 0xE8, 0x23 - d, D_801F4000_h59BC[7], 5, D_8007EE0C_h59BC + 0x10, 0, 0x808080);
    }
    if (D_801F4100_h59BC.w28 + 11 < m) {
        func_801D68BC_h59BC(px[1] + 0xE8, d + 0x137, D_801F4000_h59BC[7], 7, D_8007EE0C_h59BC + 0x10, 0, 0x808080);
    }
    if (D_801F36E8_h59BC > 0x40000) {
        D_801F36E8_h59BC = 0;
    } else {
        D_801F36E8_h59BC += 0x3000;
    }
    if ((D_8007E9E8_h59BC.h2 & 0x20) && D_801F4100_h59BC.w50 == 0) {
        switch (D_801F4100_h59BC.w10) {
        case 0:
            func_801D9220_h59BC(1);
            D_801F4100_h59BC.w10++;
            if (D_801F4100_h59BC.w20 >= 12) {
                D_801F4100_h59BC.w20 = 11;
            }
            func_801E5630_h59BC(2, 0);
            break;
        case 1:
            if (D_801F36D8_h59BC != 0) {
                if (D_801F4100_h59BC.w20 >= 17) {
                    switch (D_801F4100_h59BC.w30[0]) {
                    case 0:
                        D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h20 = a1;
                        func_801E5794_h59BC(D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]);
                        func_800DDD44_h59BC(a1);
                        func_800DDDA8_h59BC(a0);
                        func_801D9220_h59BC(0x48);
                        break;
                    case 1:
                        D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h22 = b1;
                        func_800DDD44_h59BC(b1);
                        func_800DDDA8_h59BC(b0);
                        func_801D9220_h59BC(0x48);
                        break;
                    case 2:
                    case 3:
                    case 4:
                        q = D_801F4100_h59BC.w30[0] - 2;
                        D_8006EBC8_h59BC.c[D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]].h24[q] = nw[q];
                        if (nw[q] != 0) {
                            func_800DDD44_h59BC(nw[q]);
                        } else {
                            D_801F4100_h59BC.w68[D_801F4100_h59BC.w30[0]] = 0;
                        }
                        if (old[q] != 0) {
                            func_800DDDA8_h59BC(old[q]);
                        }
                        func_801D9220_h59BC(0x48);
                        break;
                    }
                    func_801E5888_h59BC(D_8006EBC8_h59BC.s.b2DE4[D_801F4100_h59BC.w14]);
                    D_801F36D0_h59BC = 1;
                    D_801F4100_h59BC.w10--;
                }
            } else if (D_801F4100_h59BC.w20 >= 17) {
                func_801D9220_h59BC(0x18);
            }
            break;
        }
    }
    if (D_801F36DC_h59BC == 0) {
        char buf3[0x18];
        static const char fmt2[] = "%2d"; /* own copy, as fmt3 */
        char tmp[0x70];

        for (i = 0; i < 11; i++) {
            col = 0x808080;
            if (D_801F4100_h59BC.w28 + i >= D_801F4100_h59BC.w48) {
                break;
            }
            m = D_801F440C_h59BC[D_801F4100_h59BC.w28 + i];
            if (!(m & 0x4000)) {
                s32 id = m & 0x7FFF;

                if (!(m & 0x8000)) {
                    col = 0x404040;
                }
                func_801D57C4_h59BC(func_801D6860_h59BC(0, D_8006EBC8_h59BC.s.h2718[id]), px[1] + 0x34, i * 24 + 0x2B, col);
                if (D_8006EBC8_h59BC.s.h2718[id] == 0x40) {
                    func_80029684_h59BC(buf3, fmt2, 2);
                } else {
                    func_80029684_h59BC(buf3, fmt2, D_8006EBC8_h59BC.s.b2A18[id]);
                }
                func_801D64B8_h59BC(px[1] + 0xC4, i * 24 + 0x2B, buf3, D_8007EE0C_h59BC + 0x14, col);
            }
        }
        e = 0;
        if (D_801F4100_h59BC.w10 == 0) {
            switch (D_801F4100_h59BC.w30[0]) {
            case 0:
                e = a0;
                break;
            case 1:
                e = b0;
                break;
            case 2:
            case 3:
            case 4:
                e = old[D_801F4100_h59BC.w30[0] - 2];
                break;
            }
        } else {
            e = D_801F440C_h59BC[D_801F4100_h59BC.w28 + D_801F4100_h59BC.w30[1]];
            if (e & 0x4000) {
                e = 0;
            } else {
                e = D_8006EBC8_h59BC.s.h2718[e & 0x3FFF];
            }
        }
        if (e != 0) {
            func_801D57C4_h59BC(func_801D68A8_h59BC(D_801F4410_h59BC, e * 3), 0x120, 0x154, 0x808080);
            func_801D57C4_h59BC(func_801D68A8_h59BC(D_801F4410_h59BC, e * 3 + 1), 0x120, 0x164, 0x808080);
            func_801D57C4_h59BC(func_801D68A8_h59BC(D_801F4410_h59BC, e * 3 + 2), 0x120, 0x174, 0x808080);
        }
        if (D_801F36E0_h59BC != 0) {
            if (D_801F4100_h59BC.w20 < 11) {
                func_800DC63C_h59BC();
                func_800DC63C_h59BC();
                tmp[0] = 0;
                if (func_800DC684_h59BC(tmp) == 0) {
                    D_801F4100_h59BC.w20 = 11;
                } else {
                    D_801F4100_h59BC.w20++;
                }
            } else if (D_801F4100_h59BC.w20 < 17) {
                D_801F4100_h59BC.w20++;
            }
        }
    }
    if (D_801F4100_h59BC.w4C == 0 && D_801F4100_h59BC.w50 == 0 && D_801F4100_h59BC.w20 == 17) {
        if (D_8007E9E8_h59BC.h2 & 0x40) {
            func_801D9220_h59BC(6);
            if (D_801F4100_h59BC.w10 == 0) {
                func_8003D504_h59BC(D_801F4408_h59BC);
                func_8003D504_h59BC(D_801F4100_h59BC.w180);
                func_8003D504_h59BC(D_801F440C_h59BC);
                func_8003D504_h59BC(D_801F4410_h59BC);
                D_801F4100_h59BC.w8 = 2;
                D_801F3190_h59BC = 1;
                D_801F4100_h59BC.w64 = 1;
                return 1;
            }
            D_801F4100_h59BC.w10 = 0;
            D_801F4100_h59BC.w20 = 11;
            func_801E5630_h59BC(2, 2);
        }
        if (func_801D9620_h59BC() == -1) {
            if (D_8007E9E8_h59BC.h2 & 4) {
                func_801D9220_h59BC(1);
                func_8003D504_h59BC(D_801F4408_h59BC);
                func_8003D504_h59BC(D_801F4100_h59BC.w180);
                func_8003D504_h59BC(D_801F440C_h59BC);
                func_8003D504_h59BC(D_801F4410_h59BC);
                func_801E5318_h59BC();
                D_801F3190_h59BC = 1;
                D_801F4100_h59BC.w14--;
                if (D_801F4100_h59BC.w14 < 0) {
                    D_801F4100_h59BC.w14 = D_801F3188_h59BC - 1;
                }
                return 4;
            }
            if (D_8007E9E8_h59BC.h2 & 8) {
                func_801D9220_h59BC(1);
                func_8003D504_h59BC(D_801F4408_h59BC);
                func_8003D504_h59BC(D_801F4100_h59BC.w180);
                func_8003D504_h59BC(D_801F440C_h59BC);
                func_8003D504_h59BC(D_801F4410_h59BC);
                func_801E5318_h59BC();
                D_801F3190_h59BC = 1;
                D_801F4100_h59BC.w14++;
                if (D_801F4100_h59BC.w14 >= D_801F3188_h59BC) {
                    D_801F4100_h59BC.w14 = 0;
                }
                return 4;
            }
        }
    }
    return 0;
}

typedef struct { u8 pad[0x2710]; u32 w[2]; } S7318;
typedef struct { u8 pad[0x48]; s32 n; } T7318;
extern S7318 D_8006EBC8_hm7318 asm("D_8006EBC8"); extern T7318 D_801F4100_hm7318 asm("D_801F4100"); extern s16 *D_801F4444_hm7318 asm("D_801F4444");
void func_801E7318(void) { s32 i; D_801F4100_hm7318.n = 0; for (i = 0x3F; i >= 0; i--) D_801F4444_hm7318[i] = 0; for (i = 0; i < 0x40; i++) { s32 w, b; if (i < 32) { w = 0; b = i; } else { w = 1; b = i - 32; } if (D_8006EBC8_hm7318.w[w] & (1 << b)) { D_801F4444_hm7318[D_801F4100_hm7318.n] = i + 1; D_801F4100_hm7318.n++; } } if (D_801F4100_hm7318.n < 0xF) D_801F4100_hm7318.n = 0xF; }

extern s32 D_801F4148_hm73F4 asm("D_801F4148"); extern s16 *D_801F4444_hm73F4 asm("D_801F4444");
s32 func_801E73F4(s32 a0) { if (a0 < D_801F4148_hm73F4) return D_801F4444_hm73F4[a0]; return 0; }

typedef struct { s16 x, y, w, h; } Rc_h742C;
typedef struct { u8 p[0x10]; s32 w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50; } Mn_h742C;
extern s32 func_8003D8F4_h742C(s32, s32, s32) asm("func_8003D8F4");
extern void func_8004582C_h742C(s32) asm("func_8004582C");
extern s32 func_80044924_h742C(s32) asm("func_80044924");
extern void func_80045F14_h742C(s32, s32, s32) asm("func_80045F14");
extern void func_80044EE0_h742C(s32) asm("func_80044EE0");
extern void func_801D85A8_h742C() asm("func_801D85A8");
extern void func_801E7318_h742C() asm("func_801E7318");
extern s32 D_801F4444_h742C asm("D_801F4444");
extern s32 D_801F4440_h742C asm("D_801F4440");
extern Mn_h742C D_801F4100_h742C asm("D_801F4100");
extern s32 D_801F4448_h742C asm("D_801F4448");
extern s32 D_801F444C_h742C asm("D_801F444C");
extern s32 D_801F4450_h742C asm("D_801F4450");
extern s32 D_801F4460_h742C asm("D_801F4460");
extern s32 D_801F40D4_h742C asm("D_801F40D4");
void func_801E742C(void) {
    u8 unused[0x20];
    Rc_h742C r = { 0x220, 0, 0x20, 0x100 };
    s32 b;

    D_801F4444_h742C = func_8003D8F4_h742C(0x80, 0, 6);
    func_8004582C_h742C(9);
    b = func_8003D8F4_h742C(func_80044924_h742C(0xB5), 0, 6);
    D_801F4440_h742C = b;
    func_80045F14_h742C(0xB5, b, 0);
    func_80044EE0_h742C(0);
    func_801D85A8_h742C();
    D_801F4100_h742C.w4C = 0;
    D_801F4100_h742C.w28 = 0;
    D_801F4100_h742C.w20 = 0;
    D_801F4448_h742C = 1;
    D_801F444C_h742C = 0;
    D_801F4450_h742C = 0;
    D_801F4100_h742C.w50 = 4;
    func_801E7318_h742C();
    D_801F4100_h742C.w10 = 0;
    D_801F4100_h742C.w34 = 0;
    D_801F4100_h742C.w30 = 0;
    D_801F4450_h742C = 0;
    D_801F4460_h742C = 0;
    D_801F40D4_h742C = 0x80;
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_7534;
extern PFT4_7534 *D_1F800014_hm7534 asm("D_1F800014");
void AddPrim_hm7534(void *, void *) asm("AddPrim");
void func_801E7534(s32 x, s32 y, void *ot, s32 col) { PFT4_7534 *p = D_1F800014_hm7534; D_1F800014_hm7534 = p + 1; p->x0 = x; p->y0 = y; p->x1 = x + 0xFF; p->y1 = y; p->x2 = x; p->y2 = y + 0xFF; p->x3 = x + 0xFF; p->y3 = y + 0xFF; p->u0 = 0; p->v0 = 0; p->u1 = 0xFF; p->v1 = 0; p->u2 = 0; p->v2 = 0xFF; p->u3 = 0xFF; p->v3 = 0xFF; p->tpage = 0x89; p->clut = 0x7000; *(s32 *)&p->r0 = col; ((u8 *)p)[3] = 9; p->code = 0x2C; AddPrim_hm7534(ot, p); }

typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50; } Mu_h75D8;
extern s32 func_801E73F4_h75D8(s32) asm("func_801E73F4");
extern char *func_801D6860_h75D8(s32, s32) asm("func_801D6860");
extern char *func_801D68A8_h75D8(s32, s32) asm("func_801D68A8");
extern void func_801D57C4_h75D8(char *, s32, s32, s32) asm("func_801D57C4");
extern void func_801D68BC_h75D8(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern void func_801D6974_h75D8(s32, s32, s32, s32) asm("func_801D6974");
extern s32 func_80022238_h75D8(s32, s32) asm("func_80022238");
extern void func_801D9220_h75D8(s32) asm("func_801D9220");
extern void func_800DC5B0_h75D8(void) asm("func_800DC5B0");
extern void func_800DC4FC_h75D8(void) asm("func_800DC4FC");
extern s32 func_80044EE0_h75D8(s32) asm("func_80044EE0");
extern void func_800458F4_h75D8(void) asm("func_800458F4");
extern void func_8004582C_h75D8(s32) asm("func_8004582C");
extern void func_8003D504_h75D8(s32) asm("func_8003D504");
extern s32 func_80044924_h75D8(s32) asm("func_80044924");
extern s32 func_8003D8F4_h75D8(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h75D8(s32, s32, s32) asm("func_80045F14");
extern void func_801E7534_h75D8(s32, s32, s32, s32) asm("func_801E7534");
extern void func_800DC7EC_h75D8(s32, s32, s32, s32, s32) asm("func_800DC7EC");
extern s32 func_800DC63C_h75D8(void) asm("func_800DC63C");
extern s32 func_800DC684_h75D8(char *) asm("func_800DC684");
extern void func_801D8E98_h75D8(void) asm("func_801D8E98");
extern Mu_h75D8 D_801F4100_h75D8 asm("D_801F4100");
extern s32 D_801F4150_h75D8 asm("D_801F4150");
extern s32 D_801F4000_h75D8 asm("D_801F4000");
extern s32 D_8007EE0C_h75D8 asm("D_8007EE0C");
extern u16 D_8007E9EE_h75D8 asm("D_8007E9EE");
extern u16 D_8007E9EA_h75D8 asm("D_8007E9EA");
extern s32 D_801F4440_h75D8 asm("D_801F4440");
extern s32 D_801F4444_h75D8 asm("D_801F4444");
extern s32 D_801F4448_h75D8 asm("D_801F4448");
extern s32 D_801F444C_h75D8 asm("D_801F444C");
extern s32 D_801F4450_h75D8 asm("D_801F4450");
extern u32 D_801F445C_h75D8 asm("D_801F445C");
extern s32 D_801F4460_h75D8 asm("D_801F4460");
extern s32 D_801F3190_h75D8 asm("D_801F3190");
/* Run the monster/item gallery list for one frame. */
s32 func_801E75D8(void) {
    s32 ids[6] = { 13, 29, 14, 30, 15, 31 };
    s32 pad[6]; /* FAKE: unused, fills the stack space the original has */
    char name[0x90];
    s32 x1 = 0x23;
    s32 y1 = 0x1E;
    s32 x2 = 0xEE;
    s32 y2 = 0x13E;
    s32 i, n, dy, dy2;

    if (D_801F4100_h75D8.w4C) {
        D_801F4100_h75D8.w4C--;
    }
    func_801D68BC_h75D8(x1, y1, D_801F4000_h75D8, 0x3D, D_8007EE0C_h75D8 + 0x10, 0, 0x808080);
    func_801D68BC_h75D8(x2, y2, D_801F4000_h75D8, 0x3E, D_8007EE0C_h75D8 + 0x10, 0, 0x808080);
    func_801D6974_h75D8(0x33, D_801F4100_h75D8.w30 * 24 + 0x2E, 1, D_8007EE0C_h75D8 + 4);
    for (i = 0; i < 15; i++) {
        s32 no;

        if (D_801F4100_h75D8.w28 + i >= D_801F4100_h75D8.w48) {
            break;
        }
        no = func_801E73F4_h75D8(D_801F4100_h75D8.w28 + i);
        if (no) {
            dy = i * 24 + 0x10;
            func_801D57C4_h75D8(func_801D6860_h75D8(5, no), x1 + 0x28, y1 + dy, 0x808080);
        }
    }
    if (D_801F4100_h75D8.w20 >= 21) {
        s32 id;

        id = func_801E73F4_h75D8(D_801F4100_h75D8.w28 + D_801F4100_h75D8.w30);
        if (id) {
            for (i = 0; i < 3; i++) {
                dy2 = i * 24 + 0x10;
                func_801D57C4_h75D8(func_801D68A8_h75D8(D_801F4440_h75D8, id * 3 + i), x2 + 8, y2 + dy2, 0x808080);
            }
        }
        if (id == 0x3E) {
            func_801D68BC_h75D8(x2 + 0x20, y2 + 0x24, D_801F4000_h75D8, func_80022238_h75D8(0, 7) + 0x7C, D_8007EE0C_h75D8 + 0x14, 0, 0x808080);
            func_801D68BC_h75D8(x2 + 0x20, y2 + 0x3C, D_801F4000_h75D8, func_80022238_h75D8(0, 6) + 0x7C, D_8007EE0C_h75D8 + 0x14, 0, 0x808080);
        }
    }
    if (D_8007E9EE_h75D8 & 0x1000) {
        func_801D9220_h75D8(1);
        D_801F4100_h75D8.w20 = 15;
        D_801F4448_h75D8 = 1;
        D_801F4100_h75D8.w30--;
        if (D_801F4100_h75D8.w30 < 0) {
            D_801F4100_h75D8.w30 = 0;
            D_801F4100_h75D8.w28--;
            if (D_801F4100_h75D8.w28 < 0) {
                D_801F4100_h75D8.w28 = 0;
            } else {
                D_801F4100_h75D8.w20 = 0;
                func_800DC5B0_h75D8();
            }
        }
    }
    if (D_8007E9EE_h75D8 & 0x4000) {
        func_801D9220_h75D8(1);
        D_801F4100_h75D8.w20 = 15;
        D_801F4448_h75D8 = 1;
        D_801F4100_h75D8.w30++;
        if (D_801F4100_h75D8.w30 >= 15) {
            D_801F4100_h75D8.w30 = 14;
            D_801F4100_h75D8.w28++;
            if (D_801F4100_h75D8.w28 > D_801F4100_h75D8.w48 - 15) {
                D_801F4100_h75D8.w28 = D_801F4100_h75D8.w48 - 15;
            } else {
                D_801F4100_h75D8.w20 = 0;
                func_800DC4FC_h75D8();
            }
        }
    }
    if (D_801F4448_h75D8) {
        s32 id;

        id = func_801E73F4_h75D8(D_801F4100_h75D8.w28 + D_801F4100_h75D8.w30);
        if (id) {
            if (D_801F444C_h75D8 == 1) {
                if (D_801F4460_h75D8) {
                    if (func_80044EE0_h75D8(1) == 0) {
                        D_801F4460_h75D8 = 0;
                        D_801F444C_h75D8 = 0;
                    }
                } else {
                    if (func_80044EE0_h75D8(1)) {
                        func_800458F4_h75D8();
                    }
                    D_801F4460_h75D8 = 1;
                }
            } else {
                func_8004582C_h75D8(9);
                if (D_801F4450_h75D8) {
                    func_8003D504_h75D8(D_801F4450_h75D8);
                    D_801F4450_h75D8 = 0;
                }
                D_801F445C_h75D8 = func_80044924_h75D8(id + 0x73);
                D_801F4450_h75D8 = func_8003D8F4_h75D8(D_801F445C_h75D8, 0, 6);
                func_80045F14_h75D8(id + 0x73, D_801F4450_h75D8, 0);
                D_801F444C_h75D8 = 1;
                D_801F4448_h75D8 = 0;
            }
        }
    }
    if (D_801F4448_h75D8 == 0 && D_801F444C_h75D8 == 2 && func_801E73F4_h75D8(D_801F4100_h75D8.w28 + D_801F4100_h75D8.w30) && D_801F4100_h75D8.w4C == 0 && D_801F4100_h75D8.w20 >= 21) {
        func_801E7534_h75D8(0xEA, 0x24, D_8007EE0C_h75D8 + 0x10, 0x808080);
    }
    if (D_801F444C_h75D8 == 1 && D_801F4460_h75D8 == 0 && func_80044EE0_h75D8(1) == 0 && D_801F4100_h75D8.w20 >= 21) {
        D_801F4100_h75D8.w4C = 2;
        D_801F444C_h75D8 = 2;
        if (D_801F445C_h75D8 >= 0x33) {
            func_800DC7EC_h75D8(D_801F4450_h75D8, 0, 0x1C0, 0x240, 0);
        }
    }
    if (D_801F4100_h75D8.w20 < 15) {
        n = D_801F4100_h75D8.w20;
        if (func_800DC63C_h75D8() == 1) {
            n = 0;
        }
        if (func_800DC63C_h75D8() == 2) {
            n = 14;
        }
        func_801E73F4_h75D8(D_801F4100_h75D8.w28 + n);
        name[0] = 0;
        if (func_800DC684_h75D8(name) == 0) {
            D_801F4100_h75D8.w20 = 15;
        } else {
            D_801F4100_h75D8.w20++;
        }
    } else if (D_801F4100_h75D8.w20 < 21) {
        D_801F4100_h75D8.w20++;
    }
    if (D_8007E9EA_h75D8 & 0x40) {
        if (D_801F4100_h75D8.w50 == 0) {
            func_801D9220_h75D8(6);
            if (func_80044EE0_h75D8(1)) {
                func_800458F4_h75D8();
            }
            func_80044EE0_h75D8(0);
            func_8003D504_h75D8(D_801F4444_h75D8);
            func_8003D504_h75D8(D_801F4440_h75D8);
            if (D_801F4450_h75D8) {
                func_8003D504_h75D8(D_801F4450_h75D8);
                D_801F4450_h75D8 = 0;
            }
            func_801D8E98_h75D8();
            D_801F4100_h75D8.w8 = 3;
            return D_801F3190_h75D8 = 1;
        }
        goto count;
    }
    if (D_801F4150_h75D8) {
    count:
        D_801F4100_h75D8.w50--;
    }
    return 0;
}

typedef struct { u8 pad[0x7C]; s32 a[0x40]; } S7D00;
extern S7D00 D_801F4100_hm7D00 asm("D_801F4100"); extern u8 D_801F3700_hm7D00[][0x12] asm("D_801F3700"); extern u8 D_801F391C_hm7D00[][0x12] asm("D_801F391C"); s32 func_801D5210_hm7D00(u8 *, s32) asm("func_801D5210");
void func_801E7D00(s32 a0) { s32 i; switch (a0) { case 0: for (i = 0; i < 0x1E; i++) D_801F4100_hm7D00.a[i + 5] = func_801D5210_hm7D00(D_801F3700_hm7D00[i], i + 5); break; case 1: for (i = 0; i < 0x1D; i++) D_801F4100_hm7D00.a[i + 5] = func_801D5210_hm7D00(D_801F391C_hm7D00[i], i + 5); break; } }

s32 PadInfoAct_b31(s32, s32, s32) asm("PadInfoAct");

s32 func_801E7DD0(void) {
    return PadInfoAct_b31(0, -1, 1) != 0;
}

extern u8 D_8007E9FC_b32 asm("D_8007E9FC");

s32 func_801E7DF8(void) {
    return D_8007E9FC_b32 != 0;
}

typedef struct { s32 a[8]; } T7E08;
extern T7E08 D_801F246C_hm7E08 asm("D_801F246C"); extern s32 D_80071C78_hm7E08 asm("D_80071C78");
s32 func_801E7E08(s32 a0) { T7E08 t = D_801F246C_hm7E08; return D_80071C78_hm7E08 & t.a[a0]; }

typedef struct { s32 a[8]; } T7E78;
typedef struct { u8 pad[0x30B0]; s32 v; } S7E78;
extern T7E78 D_801F246C_hm7E78 asm("D_801F246C"); extern S7E78 D_8006EBC8_hm7E78 asm("D_8006EBC8");
void func_801E7E78(s32 a0) { T7E78 t = D_801F246C_hm7E78; D_8006EBC8_hm7E78.v ^= t.a[a0]; }

extern u32 D_800641A4_hm7EF0 asm("D_800641A4"); extern u32 D_800641A8_hm7EF0 asm("D_800641A8"); extern u32 D_800641AC_hm7EF0 asm("D_800641AC"); extern u32 D_800641B0_hm7EF0 asm("D_800641B0");
void func_801E7EF0(s32 a0, s32 a1, s32 a2) { u32 *p; switch (a0) { case 0: p = &D_800641A4_hm7EF0; break; case 1: p = &D_800641AC_hm7EF0; break; case 2: p = &D_800641A8_hm7EF0; break; case 3: p = &D_800641B0_hm7EF0; break; } *p = (*p & ~(0xF << (a1 * 4))) | ((a2 & 0xF) << (a1 * 4)); }

s32 func_80022238_hm7F84(s32, s32) asm("func_80022238"); void func_801E7EF0_hm7F84(s32, s32, s32) asm("func_801E7EF0");
void func_801E7F84(s32 a0, s32 a1, s32 a2) { s32 t = func_80022238_hm7F84(a0, a1); func_801E7EF0_hm7F84(a0, a1, func_80022238_hm7F84(a0, a2)); func_801E7EF0_hm7F84(a0, a2, t); }

extern s32 D_800641A4_b33 asm("D_800641A4");
extern s32 D_800641A8_b33 asm("D_800641A8");
extern s32 D_800641AC_b33 asm("D_800641AC");
extern s32 D_800641B0_b33 asm("D_800641B0");

void func_801E7FF8(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0:
        D_800641A4_b33 = 0x76543201;
        D_800641AC_b33 = 0x3210;
        return;
    case 1:
        D_800641A8_b33 = 0x76543201;
        D_800641B0_b33 = 0x3210;
        return;
    }
}

typedef struct { u8 pad[0x30B0]; s32 v; } S804C;
extern s32 D_8007E7A4_hm804C asm("D_8007E7A4"); extern u8 D_801F3B28_hm804C[][20] asm("D_801F3B28"); extern s32 D_801F4100_hm804C[] asm("D_801F4100"); extern s32 D_801F40D4_hm804C asm("D_801F40D4"); extern u8 D_8006B43D_hm804C asm("D_8006B43D"); extern S804C D_8006EBC8_hm804C asm("D_8006EBC8"); extern s32 D_801F4150_hm804C asm("D_801F4150");
void func_801D85A8_hm804C(void) asm("func_801D85A8"); void func_801D6618_hm804C(s32) asm("func_801D6618"); s32 func_801D5210_hm804C(u8 *, s32) asm("func_801D5210");
void func_801E804C(void) { func_801D85A8_hm804C(); func_801D6618_hm804C(0); D_801F4100_hm804C[0x43] = func_801D5210_hm804C(D_801F3B28_hm804C[D_8007E7A4_hm804C], 0x24); D_801F4100_hm804C[0x13] = 0; D_801F4100_hm804C[0xA] = 0; D_801F4100_hm804C[8] = 0; D_801F4100_hm804C[0xC] = 0; D_801F40D4_hm804C = 0x80; D_801F4100_hm804C[4] = 0; if (D_8006B43D_hm804C) D_8006EBC8_hm804C.v |= 0x400; else D_8006EBC8_hm804C.v &= ~0x400; D_801F4150_hm804C = 4; }

typedef struct { u8 r, g, b, c; } Cv_h8110;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft_h8110;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h8110;
typedef struct { u32 tag; u32 c; } Tp_h8110;
extern u8 *D_1F800014_h8110 asm("D_1F800014");
extern s32 D_8007EE0C_h8110 asm("D_8007EE0C");
extern s32 D_8007E7A4_h8110 asm("D_8007E7A4");
extern void AddPrim_h8110(s32, void *) asm("AddPrim");
extern void func_8001B7D4_h8110(s32, u8 *, u8 *, u8 *) asm("func_8001B7D4");
extern void func_80011474_h8110(void *, s32) asm("func_80011474");
/* Draw a window: four corners, the edges, then the see-through middle. */
void func_801E8110(s32 x, s32 y, s32 w, s32 h) {
    Cv_h8110 c, d;
    Ft_h8110 *p;
    F4_h8110 *q;
    s32 k, m;
    Tp_h8110 *t;
    s32 tp = 0xAE, cl = 0x7F50;
    s32 i, j, dx, dy, u, v;

    for (i = 0; i < 4; i++) {
        v = u = dy = dx = 0;
        p = (Ft_h8110 *)D_1F800014_h8110;
        D_1F800014_h8110 = (u8 *)(p + 1);
        switch (i) {
        case 0:
            dx = -0x28;
            dy = -0x28;
            u = 0;
            v = 0;
            break;
        case 1:
            dx = w - 0x28;
            dy = -0x28;
            u = 0x28;
            v = 0;
            break;
        case 2:
            dx = -0x28;
            dy = h - 0x28;
            u = 0;
            v = 0x28;
            break;
        case 3:
            dx = w - 0x28;
            dy = h - 0x28;
            u = 0x28;
            v = 0x28;
            break;
        }
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        p->x0 = x + dx;
        p->y0 = y + dy;
        p->x1 = x + dx + 0x50;
        p->y1 = y + dy;
        p->x2 = x + dx;
        p->y2 = y + dy + 0x50;
        p->x3 = x + dx + 0x50;
        p->y3 = y + dy + 0x50;
        p->u0 = u + 0x28;
        p->v0 = v;
        p->u1 = u + 0x4F;
        p->v1 = v;
        p->u2 = u + 0x28;
        p->v2 = v + 0x27;
        p->u3 = u + 0x4F;
        p->v3 = v + 0x27;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->tpage = tp;
        p->clut = cl;
        AddPrim_h8110(D_8007EE0C_h8110 + 0x1C, p);
    }
    for (i = 0; i < (w - 0x40) / 32; i++) {
        p = (Ft_h8110 *)D_1F800014_h8110;
        D_1F800014_h8110 = (u8 *)(p + 1);
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        p->x0 = x + i * 0x20 + 0x28;
        p->y0 = y - 0x18;
        p->x1 = x + i * 0x20 + 0x48;
        p->y1 = y - 0x18;
        p->x2 = x + i * 0x20 + 0x28;
        p->y2 = y + 8;
        p->x3 = x + i * 0x20 + 0x48;
        p->y3 = y + 8;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xF;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xF;
        p->u3 = 0xF;
        p->v3 = 0xF;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->tpage = tp;
        p->clut = cl;
        AddPrim_h8110(D_8007EE0C_h8110 + 0x1C, p);
        p = (Ft_h8110 *)D_1F800014_h8110;
        D_1F800014_h8110 = (u8 *)(p + 1);
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        p->x0 = x + i * 0x20 + 0x28;
        p->y0 = y + h - 8;
        p->x1 = x + i * 0x20 + 0x48;
        p->y1 = y + h - 8;
        p->x2 = x + i * 0x20 + 0x28;
        p->y2 = y + h + 0x18;
        p->x3 = x + i * 0x20 + 0x48;
        p->y3 = y + h + 0x18;
        p->u0 = 0;
        p->v0 = 0x10;
        p->u1 = 0xF;
        p->v1 = 0x10;
        p->u2 = 0;
        p->v2 = 0x1F;
        p->u3 = 0xF;
        p->v3 = 0x1F;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->tpage = tp;
        p->clut = cl;
        AddPrim_h8110(D_8007EE0C_h8110 + 0x1C, p);
    }
    for (i = 0; i < (h - 0x40) / 32; i++) {
        p = (Ft_h8110 *)D_1F800014_h8110;
        D_1F800014_h8110 = (u8 *)(p + 1);
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        p->x0 = x - 0x18;
        p->y0 = y + i * 0x20 + 0x20;
        p->x1 = x + 8;
        p->y1 = y + i * 0x20 + 0x20;
        p->x2 = x - 0x18;
        p->y2 = y + i * 0x20 + 0x40;
        p->x3 = x + 8;
        p->y3 = y + i * 0x20 + 0x40;
        p->u0 = 0x10;
        p->v0 = 0;
        p->u1 = 0x1F;
        p->v1 = 0;
        p->u2 = 0x10;
        p->v2 = 0xF;
        p->u3 = 0x1F;
        p->v3 = 0xF;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->tpage = tp;
        p->clut = cl;
        AddPrim_h8110(D_8007EE0C_h8110 + 0x1C, p);
        p = (Ft_h8110 *)D_1F800014_h8110;
        D_1F800014_h8110 = (u8 *)(p + 1);
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        p->x0 = x + w - 8;
        p->y0 = y + i * 0x20 + 0x20;
        p->x1 = x + w + 0x18;
        p->y1 = y + i * 0x20 + 0x20;
        p->x2 = x + w - 8;
        p->y2 = y + i * 0x20 + 0x40;
        p->x3 = x + w + 0x18;
        p->y3 = y + i * 0x20 + 0x40;
        p->u0 = 0x10;
        p->v0 = 0x10;
        p->u1 = 0x1F;
        p->v1 = 0x10;
        p->u2 = 0x10;
        p->v2 = 0x1F;
        p->u3 = 0x1F;
        p->v3 = 0x1F;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->tpage = tp;
        p->clut = cl;
        AddPrim_h8110(D_8007EE0C_h8110 + 0x1C, p);
    }
    c.r = 0x80;
    c.g = 0x80;
    c.b = 0x80;
    func_8001B7D4_h8110(D_8007E7A4_h8110, &c.r, &c.g, &c.b);
    d.r = c.r * 255 / 128;
    d.g = c.g * 255 / 128;
    d.b = c.b * 255 / 128;
    for (k = 0; k < h / 64; k++) {
        for (m = 0; m < w / 64;) {
            p = (Ft_h8110 *)D_1F800014_h8110;
            D_1F800014_h8110 = (u8 *)(p + 1);
            p->x0 = x + m * 0x40;
            p->y0 = y + k * 0x40;
            p->x1 = x + m * 0x40 + 0x40;
            p->y1 = y + k * 0x40;
            p->x2 = x + m * 0x40;
            p->y2 = y + k * 0x40 + 0x40;
            p->x3 = x + m * 0x40 + 0x40;
            p->y3 = y + k * 0x40 + 0x40;
            p->u0 = 0;
            p->v0 = 0x20;
            p->u1 = 0x1F;
            p->v1 = 0x20;
            p->u2 = 0;
            p->v2 = 0x3F;
            p->u3 = 0x1F;
            p->v3 = 0x3F;
            p->tpage = tp;
            p->clut = cl;
            *(u32 *)&p->r0 = *(u32 *)&c;
            ((u8 *)p)[3] = 9;
            p->code = 0x2C;
            func_80011474_h8110(p, 1);
            AddPrim_h8110(D_8007EE0C_h8110 + 0x1C, p);
            q = (F4_h8110 *)D_1F800014_h8110;
            {
                register F4_h8110 *r __asm__("$4") = q; /* FAKE: the original copies the pointer to a0 before the corners */
                q->x0 = x + m * 0x40;
                q->x2 = x + m * 0x40;
                m++;
                q->y0 = y + k * 0x40;
                q->x1 = x + m * 0x40;
                q->y1 = y + k * 0x40;
                q->y2 = y + k * 0x40 + 0x40;
                q->x3 = x + m * 0x40;
                q->y3 = y + k * 0x40 + 0x40;
                D_1F800014_h8110 = (u8 *)(q + 1);
                *(u32 *)&q->r0 = *(u32 *)&d;
                ((u8 *)q)[3] = 5;
                q->code = 0x28;
                func_80011474_h8110(r, 1);
            }
            AddPrim_h8110(D_8007EE0C_h8110 + 0x20, q);
        }
    }
    t = (Tp_h8110 *)D_1F800014_h8110;
    D_1F800014_h8110 = (u8 *)(t + 1);
    ((u8 *)t)[3] = 1;
    t->c = 0xE1000240;
    AddPrim_h8110(D_8007EE0C_h8110 + 0x20, t);
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h8878;
extern Ft4_h8878 *D_1F800014_h8878 asm("D_1F800014");
extern s32 D_801F3C54_h8878 asm("D_801F3C54");
extern s32 D_801F3C58_h8878 asm("D_801F3C58");
extern s32 D_8007EE0C_h8878 asm("D_8007EE0C");
extern void AddPrim_h8878(s32, void *) asm("AddPrim");
void func_801E8878(s32 x, s32 y) {
    Ft4_h8878 *p = D_1F800014_h8878;

    D_1F800014_h8878 = p + 1;
    p->len = 9;
    p->code = 0x2C;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 0x20;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 0x20;
    p->x3 = x + 0x20;
    p->y3 = y + 0x20;
    p->u0 = (D_801F3C54_h8878 + 4) * 16;
    p->v0 = 0x50;
    p->u1 = (D_801F3C54_h8878 + 4) * 16 + 0xF;
    p->v1 = 0x50;
    p->u2 = (D_801F3C54_h8878 + 4) * 16;
    p->v2 = 0x5F;
    p->u3 = (D_801F3C54_h8878 + 4) * 16 + 0xF;
    p->v3 = 0x5F;
    p->tpage = 0x8E;
    p->clut = 0x7F50;
    p->r = 0x80;
    p->g = 0x80;
    p->b = 0x80;
    AddPrim_h8878(D_8007EE0C_h8878, p);
    D_801F3C58_h8878++;
    if (D_801F3C58_h8878 >= 9) {
        D_801F3C58_h8878 = 0;
        D_801F3C54_h8878 = (D_801F3C54_h8878 + 1) & 3;
    }
}

extern s32 D_801F36F0_h89A4 asm("D_801F36F0");
extern s32 D_800E6968_h89A4 asm("D_800E6968");
extern s32 D_8007E7A4_h89A4 asm("D_8007E7A4");
extern char *func_801D68A8_h89A4(s32, s32) asm("func_801D68A8");
extern s32 func_801D59AC_h89A4(char *) asm("func_801D59AC");
extern void func_801D5C04_h89A4(char *, s32, s32, s32) asm("func_801D5C04");
extern void func_801E8878_h89A4(s32, s32) asm("func_801E8878");
extern void func_801E8110_h89A4(s32, s32, s32, s32) asm("func_801E8110");
static inline s32 ctr_h89A4(s32 w) {
    return (0xB0 - w) / 2 + 0x36;
}
void func_801E89A4(s32 x) {
    s32 w;
    s32 unused[2];
    s32 q = x + 0x82;

    if (D_801F36F0_h89A4 == 0) {
        w = func_801D59AC_h89A4(func_801D68A8_h89A4(D_800E6968_h89A4, 0x5B));
        func_801D5C04_h89A4(func_801D68A8_h89A4(D_800E6968_h89A4, 0x5B), q + ctr_h89A4(w), 0x14A, 0x808080);
        w = func_801D59AC_h89A4(func_801D68A8_h89A4(D_800E6968_h89A4, D_8007E7A4_h89A4 + 0x5C));
        func_801D5C04_h89A4(func_801D68A8_h89A4(D_800E6968_h89A4, D_8007E7A4_h89A4 + 0x5C), q + ctr_h89A4(w), 0x162, 0x808080);
    }
    func_801E8878_h89A4(x + 0x14A, 0x172);
    func_801E8110_h89A4(x + 0xB2, 0x11A, 0xC0, 0x80);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4_8AD0;
extern PF4_8AD0 *D_1F800014_hm8AD0 asm("D_1F800014");
void AddPrim_hm8AD0(void *, void *) asm("AddPrim");
void func_801E8AD0(s32 x, s32 y, void *ot) { PF4_8AD0 *p = D_1F800014_hm8AD0; D_1F800014_hm8AD0 = p + 1; ((u8 *)p)[3] = 5; p->code = 0x28; p->x0 = x; p->y0 = y; p->x1 = x + 0x52; p->y1 = y; p->x2 = x; p->y2 = y + 0x14; p->x3 = x + 0x52; p->y3 = y + 0x14; p->r0 = 0xA0; p->g0 = 0x60; p->b0 = 0; AddPrim_hm8AD0(ot, p); }

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F246C);

extern char D_801F248C_h8B50[3] asm("D_801F248C");
extern s32 D_800E6968_h8B50 asm("D_800E6968");
extern char *func_801D68A8_h8B50(s32, s32) asm("func_801D68A8");
extern char *strcpy_h8B50(char *, char *) asm("strcpy");
extern char *strtok_h8B50(char *, char *) asm("strtok");
extern void func_801D5C04_h8B50(char *, s32, s32, s32) asm("func_801D5C04");
void func_801E8B50(s32 a, s32 x, s32 y, s32 w, s32 c0, s32 c1, s32 c2) {
    char buf[0x68];
    char sep[] = "\t\n";
    s32 i = 0;
    char *p;

    strcpy_h8B50(buf, func_801D68A8_h8B50(D_800E6968_h8B50, a));
    p = strtok_h8B50(buf, sep);
    while (p != 0) {
        s32 c = 0x808080;

        if (i == 0) {
            c = c0;
        }
        if (i == 1) {
            c = c1;
            x = w + 0xCE;
        }
        if (i == 2) {
            c = c2;
            x += 0x62;
        }
        func_801D5C04_h8B50(p, x, y, c);
        i++;
        p = strtok_h8B50(0, sep);
        if (i >= 3) {
            break;
        }
    }
}

extern void func_801E8C84_h8C84(s32, s32) asm("func_801E8C84");
extern s32 D_801F4000_h8C84 asm("D_801F4000");
extern s32 D_8007EE0C_h8C84 asm("D_8007EE0C");
extern void func_801D68BC_h8C84(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 func_801E7E08_h8C84(s32) asm("func_801E7E08");
extern void func_801E8AD0_h8C84(s32, s32, s32) asm("func_801E8AD0");
extern void func_801E8B50_h8C84(s32, s32, s32, s32, s32, s32, s32) asm("func_801E8B50");
extern s32 func_80022238_h8C84(s32, s32) asm("func_80022238");
extern s32 func_801E7DD0_h8C84(void) asm("func_801E7DD0");
extern s32 func_801E7DF8_h8C84(void) asm("func_801E7DF8");
extern void func_801D5C04_h8C84(char *, s32, s32, s32) asm("func_801D5C04");
extern s32 func_801D59AC_h8C84(char *) asm("func_801D59AC");
void func_801E8C84_h8C84(s32 x, s32 y) {
    s32 i, d, c0, c1, c2, dx, yy, e;
    s32 oy;
    char buf[20];

    func_801D68BC_h8C84(x, y, D_801F4000_h8C84, 0x40, D_8007EE0C_h8C84 + 0x30, 0, 0x808080);
    for (i = 0, oy = 0x10; i < 5; i++) {
        d = 0;
        c1 = 0x808080;
        c2 = 0x808080;
        if (func_801E7E08_h8C84(i) != 0) {
            c1 = 0x707070;
            d = 0x62;
        } else {
            c2 = 0x707070;
        }
        { s32 e1 = d + 0xE5; s32 X1 = x + e1; 
        yy = y + oy;
        func_801E8AD0_h8C84(X1, yy - 2, D_8007EE0C_h8C84 + 0x2C); }
        func_801E8B50_h8C84(i + 0x53, x + 0x18, yy, x + 0x18, 0x808080, c2, c1);
        oy += 24;
    }
    d = 0;
    c1 = 0x808080;
    c2 = 0x808080;
    if (func_801E7E08_h8C84(5) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    { s32 e2 = d + 0xE5; s32 X2 = x + e2; 
    func_801E8AD0_h8C84(X2, y + 0x86, D_8007EE0C_h8C84 + 0x2C); }
    func_801D68BC_h8C84(x + 0x18, y + 0x84, D_801F4000_h8C84, func_80022238_h8C84(0, 1) + 0x7C, D_8007EE0C_h8C84 + 0x10, 0, 0x808080);
    func_801E8B50_h8C84(0x58, x + 0x30, y + 0x88, x + 0x18, 0x808080, c2, c1);
    d = 0;
    c0 = 0x808080;
    c1 = 0x808080;
    c2 = 0x808080;
    if (func_801E7E08_h8C84(6) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    if (func_801E7DD0_h8C84() == 0) {
        c1 = 0x404040;
        c2 = 0x404040;
        c0 = 0x404040;
    }
    if (c0 != 0x404040) {
        { s32 e3 = d + 0xE5; s32 X3 = x + e3; 
        func_801E8AD0_h8C84(X3, y + 0x9E, D_8007EE0C_h8C84 + 0x2C); }
    }
    func_801E8B50_h8C84(0x59, x + 0x18, y + 0xA0, x + 0x18, c0, c2, c1);
    d = 0;
    c0 = 0x808080;
    c1 = 0x808080;
    c2 = 0x808080;
    if (func_801E7E08_h8C84(7) != 0) {
        c1 = 0x707070;
        d = 0x62;
    } else {
        c2 = 0x707070;
    }
    if (func_801E7DF8_h8C84() == 0) {
        c1 = 0x404040;
        c2 = 0x404040;
        c0 = 0x404040;
    }
    if (func_80022238_h8C84(1, 0) == 0) {
        __builtin_strcpy(buf, "Left ");
    } else {
        __builtin_strcpy(buf, "Right ");
    }
    if (c0 != 0x404040) {
        { s32 e4 = d + 0xE5; s32 X4 = x + e4; 
        func_801E8AD0_h8C84(X4, y + 0xB6, D_8007EE0C_h8C84 + 0x2C); }
    }
    func_801D5C04_h8C84(buf, x + 0x18, y + 0xB8, c0);
    { s32 e5 = func_801D59AC_h8C84(buf) + 0x18;
    func_801E8B50_h8C84(0x5A, x + e5, y + 0xB8, x + 0x18, c0, c2, c1); }
}

typedef struct { s32 w0; u8 p[0x18]; s32 w1C; } Sp_h904C;
extern Sp_h904C D_801F4000_h904C asm("D_801F4000");
extern s32 D_8007EE0C_h904C asm("D_8007EE0C");
extern s32 D_800E6968_h904C asm("D_800E6968");
extern s32 D_801F3C5C_h904C asm("D_801F3C5C");
extern void func_801D68BC_h904C(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern char *func_801D68A8_h904C(s32, s32) asm("func_801D68A8");
extern void func_801D5C04_h904C(char *, s32, s32, s32) asm("func_801D5C04");
void func_801E904C(s32 n, s32 x, s32 y) {
    s32 t[2] = { 0x6B, 0x76 };
    s32 k, k2;
    s32 c = 0x808080;

    func_801D68BC_h904C(x, y, D_801F4000_h904C.w0, 0x43, D_8007EE0C_h904C + 0x10, 0, c);
    func_801D5C04_h904C(func_801D68A8_h904C(D_800E6968_h904C, t[n]), x + 0x20, y + 0x12, 0x808080);
    y += 0x16;
    k = D_801F3C5C_h904C >> 16;
    k2 = k - 0x10;
    func_801D68BC_h904C(x - k2, y, D_801F4000_h904C.w1C, 3, D_8007EE0C_h904C + 0x10, 0, c);
    k += 0x130;
    func_801D68BC_h904C(x + k, y, D_801F4000_h904C.w1C, 1, D_8007EE0C_h904C + 0x10, 0, c);
    if (D_801F3C5C_h904C > 0x40000) {
        D_801F3C5C_h904C = 0;
    } else {
        D_801F3C5C_h904C += 0x3000;
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F24A0);

typedef struct { s32 w[8]; } A8_h91A8;
extern s32 D_801F4000_h91A8 asm("D_801F4000");
extern s32 D_8007EE0C_h91A8 asm("D_8007EE0C");
extern s32 D_800E6968_h91A8 asm("D_800E6968");
extern char *func_801D68A8_h91A8(s32, s32) asm("func_801D68A8");
extern s32 func_801D5C04_h91A8(char *, s32, s32, s32) asm("func_801D5C04");
extern s32 func_801D68BC_h91A8(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 func_80022238_h91A8(s32, s32) asm("func_80022238");
extern A8_h91A8 D_801F24A0_h91A8 asm("D_801F24A0");
extern s32 D_800712DC_h91A8 asm("D_800712DC");
extern s32 func_801E7E08_h91A8(s32) asm("func_801E7E08");
extern s32 D_800E6968_h91A8 asm("D_800E6968");
static __inline__ char *msg(s32 n) {
    return func_801D68A8_h91A8(D_800E6968_h91A8, n);
}
void func_801E91A8(s32 x, s32 y) {
    A8_h91A8 a = D_801F24A0_h91A8;
    s32 b[8] = { 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x7E, 0x7E };
    s32 p0 = 0x10, q0 = 0x14;
    s32 i;
    s32 p, q;

    func_801D68BC_h91A8(x, y, D_801F4000_h91A8, 0x41, D_8007EE0C_h91A8 + 0x10, 0, 0x808080);
    if (D_800712DC_h91A8 & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    if (func_801E7E08_h91A8(5) != 0) {
        b[1] = 0xB1;
    }
    for (i = 0; i < 8; i++) {
        q = i * 0x18 + 0x14;
        p = i * 0x18 + 0x10;
        func_801D5C04_h91A8(msg(b[i]), x + 0x54, y + q, 0x808080);
        func_801D68BC_h91A8(x + 0x10, y + p, D_801F4000_h91A8, a.w[func_80022238_h91A8(0, i)], D_8007EE0C_h91A8 + 0x10, 0, 0x808080);
    }
}

typedef struct { s32 w[8]; } A8_h9390;
extern s32 D_801F4000_h9390 asm("D_801F4000");
extern s32 D_8007EE0C_h9390 asm("D_8007EE0C");
extern s32 D_800E6968_h9390 asm("D_800E6968");
extern char *func_801D68A8_h9390(s32, s32) asm("func_801D68A8");
extern void func_801D5C04_h9390(char *, s32, s32, s32) asm("func_801D5C04");
extern void func_801D68BC_h9390(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 func_80022238_h9390(s32, s32) asm("func_80022238");
extern A8_h9390 D_801F24A0_h9390 asm("D_801F24A0");
extern s32 D_800712DC_h9390 asm("D_800712DC");
extern s32 func_801E7E08_h9390(s32) asm("func_801E7E08");
extern char D_801F24F0_h9390[] asm("D_801F24F0");
extern char D_801F24FC_h9390[] asm("D_801F24FC");
void func_801E9390(s32 x, s32 y, s32 c) {
    s32 t[4] = { 0x74, 0x75, 0x6C, 0x6D };
    s32 i, h, h2, k, id, yy;
    char *s;

    func_801D68BC_h9390(x, y, D_801F4000_h9390, 0x42, D_8007EE0C_h9390 + 0x10, 0, c);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            func_801D5C04_h9390(func_801D68A8_h9390(D_800E6968_h9390, id), x + 0x64, y + h, c);
            func_801D68BC_h9390(x + 0x10, y + k, D_801F4000_h9390, func_80022238_h9390(1, i) + 0x4C, D_8007EE0C_h9390 + 0x10, 0, c);
        } else {
            id = t[i];
            h2 = i * 0x18 + 0x14;
            func_801D5C04_h9390(func_801D68A8_h9390(D_800E6968_h9390, id), x + 0x64, y + h2, c);
            if (func_80022238_h9390(1, i)) {
                func_801D5C04_h9390(D_801F24F0_h9390, x + 0x10, y + h2, c);
            } else {
                func_801D5C04_h9390(D_801F24FC_h9390, x + 0x10, y + h2, c);
            }
        }
    }
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F24F0);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801D3174", D_801F24FC);

typedef struct { s32 w[8]; } A8_h9544;
extern s32 D_801F4000_h9544 asm("D_801F4000");
extern s32 D_8007EE0C_h9544 asm("D_8007EE0C");
extern s32 D_800E6968_h9544 asm("D_800E6968");
extern char *func_801D68A8_h9544(s32, s32) asm("func_801D68A8");
extern void func_801D5C04_h9544(char *, s32, s32, s32) asm("func_801D5C04");
extern void func_801D68BC_h9544(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 func_80022238_h9544(s32, s32) asm("func_80022238");
extern A8_h9544 D_801F24A0_h9544 asm("D_801F24A0");
extern s32 D_800712DC_h9544 asm("D_800712DC");
extern s32 func_801E7E08_h9544(s32) asm("func_801E7E08");
void func_801E9544(s32 x, s32 y) {
    A8_h9544 a = D_801F24A0_h9544;
    s32 b[8] = { 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7E, 0x7E };
    s32 p0 = 0x10, q0 = 0x14;
    s32 i, id;
    s32 p, q;

    func_801D68BC_h9544(x, y, D_801F4000_h9544, 0x41, D_8007EE0C_h9544 + 0x10, 0, 0x808080);
    if (D_800712DC_h9544 & 0x20000000) {
        b[6] = 0x72;
        b[7] = 0x73;
    }
    for (i = 0; i < 8; i++) {
        q = i * 0x18 + 0x14;
        p = i * 0x18 + 0x10;
        id = b[i];
        func_801D5C04_h9544(func_801D68A8_h9544(D_800E6968_h9544, id), x + 0x54, y + q, 0x808080);
        func_801D68BC_h9544(x + 0x10, y + p, D_801F4000_h9544, a.w[func_80022238_h9544(2, i)], D_8007EE0C_h9544 + 0x10, 0, 0x808080);
    }
}

typedef struct { s32 w[8]; } A8_h9718;
extern s32 D_801F4000_h9718 asm("D_801F4000");
extern s32 D_8007EE0C_h9718 asm("D_8007EE0C");
extern s32 D_800E6968_h9718 asm("D_800E6968");
extern char *func_801D68A8_h9718(s32, s32) asm("func_801D68A8");
extern void func_801D5C04_h9718(char *, s32, s32, s32) asm("func_801D5C04");
extern void func_801D68BC_h9718(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 func_80022238_h9718(s32, s32) asm("func_80022238");
extern A8_h9718 D_801F24A0_h9718 asm("D_801F24A0");
extern s32 D_800712DC_h9718 asm("D_800712DC");
extern s32 func_801E7E08_h9718(s32) asm("func_801E7E08");
extern char D_801F24F0_h9718[] asm("D_801F24F0");
extern char D_801F24FC_h9718[] asm("D_801F24FC");
void func_801E9718(s32 x, s32 y, s32 c) {
    s32 t[4] = { 0x7D, 0x7E, 0x77, 0x78 };
    s32 i, h, h2, k, id, yy;
    char *s;

    func_801D68BC_h9718(x, y, D_801F4000_h9718, 0x42, D_8007EE0C_h9718 + 0x10, 0, c);
    for (i = 0; i < 4; i++) {
        k = i * 0x18 + 0x10;
        h = i * 0x18 + 0x14;
        if (i >= 2) {
            id = t[i];
            h = i * 0x18 + 0x14;
            func_801D5C04_h9718(func_801D68A8_h9718(D_800E6968_h9718, id), x + 0x64, y + h, c);
            func_801D68BC_h9718(x + 0x10, y + k, D_801F4000_h9718, func_80022238_h9718(3, i) + 0x4C, D_8007EE0C_h9718 + 0x10, 0, c);
        } else {
            id = t[i];
            h2 = i * 0x18 + 0x14;
            func_801D5C04_h9718(func_801D68A8_h9718(D_800E6968_h9718, id), x + 0x64, y + h2, c);
            if (func_80022238_h9718(3, i)) {
                func_801D5C04_h9718(D_801F24F0_h9718, x + 0x10, y + h2, c);
            } else {
                func_801D5C04_h9718(D_801F24FC_h9718, x + 0x10, y + h2, c);
            }
        }
    }
}

extern s32 D_8007EE0C_m2c_b2 asm("D_8007EE0C");
s32 func_801D68BC_b2(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
s32 func_801D68A8_b2(s32, s32) asm("func_801D68A8");
s32 func_801D5C04_b2(s32, s32, s32, s32) asm("func_801D5C04");
extern s32 D_800E6968_b2 asm("D_800E6968");
extern s32 D_801F4000_b2 asm("D_801F4000");
void func_801E98CC(s32 arg0, s32 arg1)
{
  s32 temp_s0;
  s32 temp_s6;
  func_801D68BC_b2(arg0, arg1, D_801F4000_b2, 0x50, D_8007EE0C_m2c_b2 + 0x10, 0, 0x808080);
  temp_s6 = arg0 + 0xC;
  func_801D68BC_b2(temp_s6, arg1 + 8, D_801F4000_b2, 0x48, D_8007EE0C_m2c_b2 + 0x10, 0, 0x808080);
  func_801D5C04_b2(func_801D68A8_b2(D_800E6968_b2, 0x7F), (temp_s0 = arg0 + 0x18), arg1 + 0x28, 0x808080);
  func_801D68BC_b2(temp_s6, arg1 + 0x38, D_801F4000_b2, 0x49, D_8007EE0C_m2c_b2 + 0x10, 0, 0x808080);
  func_801D5C04_b2(func_801D68A8_b2(D_800E6968_b2, 0x80), temp_s0, arg1 + 0x58, 0x808080);
}

extern s32 func_801E7DF8_h99F4(s32) asm("func_801E7DF8");
extern void func_801E904C_h99F4(s32, s32, s32) asm("func_801E904C");
extern void func_801E91A8_h99F4(s32, s32) asm("func_801E91A8");
extern void func_801E9390_h99F4(s32, s32, s32) asm("func_801E9390");
extern void func_801E9544_h99F4(s32, s32) asm("func_801E9544");
extern void func_801E9718_h99F4(s32, s32, s32) asm("func_801E9718");
extern void func_801E98CC_h99F4(s32, s32) asm("func_801E98CC");
extern s32 D_801F4134_h99F4 asm("D_801F4134");
extern u32 *D_8007EE0C_h99F4 asm("D_8007EE0C");
extern void func_801D6974_h99F4(s32, s32, s32, u32 *) asm("func_801D6974");
void func_801E99F4(s32 a) {
    s32 col;
    s32 x, y, n, m;

    col = func_801E7DF8_h99F4(a) == 0 ? 0x404040 : 0x808080;
    func_801E904C_h99F4(a, 0x20, 0x18);
    if (a == 0) {
        func_801E91A8_h99F4(0x20, 0x50);
        func_801E9390_h99F4(0x20, 0x132, col);
    } else {
        func_801E9544_h99F4(0x20, 0x50);
        func_801E9718_h99F4(0x20, 0x132, col);
    }
    func_801E98CC_h99F4(0x178, 0x132);
    if (D_801F4134_h99F4 >= 8) {
        x = 0x20;
        y = 0x132;
        n = D_801F4134_h99F4 - 8;
    } else {
        x = 0x20;
        y = 0x50;
        n = D_801F4134_h99F4;
    }
    m = n * 24 + 0x14;
    y += m;
    func_801D6974_h99F4(x - 0x10, y, 1, D_8007EE0C_h99F4 + 1);
}

extern s32 D_801F4468_hm9AE8 asm("D_801F4468"); extern s32 D_801F36EC_hm9AE8 asm("D_801F36EC"); extern s32 D_801F420C_hm9AE8 asm("D_801F420C"); extern u8 D_801F3B28_hm9AE8[][20] asm("D_801F3B28");
void func_8004582C_hm9AE8(s32) asm("func_8004582C"); s32 func_80044924_hm9AE8(s32) asm("func_80044924"); s32 func_8003D8F4_hm9AE8(s32, s32, s32) asm("func_8003D8F4"); void func_80045F14_hm9AE8(s32, s32, s32) asm("func_80045F14"); s32 func_801D5210_hm9AE8(u8 *, s32) asm("func_801D5210");
void func_801E9AE8(s32 a0) { s32 h; func_8004582C_hm9AE8(5); h = func_8003D8F4_hm9AE8(func_80044924_hm9AE8(a0 + 0x725), 0, 6); D_801F4468_hm9AE8 = h; func_80045F14_hm9AE8(a0 + 0x725, h, 0); D_801F36EC_hm9AE8 = 1; D_801F420C_hm9AE8 = func_801D5210_hm9AE8(D_801F3B28_hm9AE8[a0], 0x24); }

void func_8003D504_b34(s32) asm("func_8003D504");
s32 func_80044EE0_b34(s32) asm("func_80044EE0");
s32 func_800DC7EC_b34(s32, s32, s32, s32, s32) asm("func_800DC7EC");
extern s32 D_801F36EC_b34 asm("D_801F36EC");
extern s32 D_801F36FC_b34 asm("D_801F36FC");
extern s32 D_801F4468_b34 asm("D_801F4468");

void func_801E9B80(void) {
    if ((func_80044EE0_b34(1) == 0) && (D_801F36EC_b34 != 0)) {
        D_801F36EC_b34 = 0;
        func_800DC7EC_b34(D_801F4468_b34, 0x100, 0x1FD, 0x380, 0);
        D_801F36FC_b34 = 1;
        func_8003D504_b34(D_801F4468_b34);
    }
}

extern s32 D_801F36F0_h9BEC asm("D_801F36F0");
extern s32 D_801F36F4_h9BEC asm("D_801F36F4");
extern s32 D_801F36F8_h9BEC asm("D_801F36F8");
extern s32 D_801F36EC_h9BEC asm("D_801F36EC");
extern void func_801E9B80_h9BEC() asm("func_801E9B80");
void func_801E9BEC(void) {
    if (D_801F36F0_h9BEC != 0) {
        switch (D_801F36F4_h9BEC) {
        case 0:
            if (D_801F36F8_h9BEC < -0x190) {
                func_801E9B80_h9BEC();
                if (D_801F36EC_h9BEC == 0) {
                    D_801F36F8_h9BEC = 0x190;
                    D_801F36F4_h9BEC++;
                }
            } else {
                D_801F36F8_h9BEC -= 0x1E;
            }
            break;
        case 1:
            if (D_801F36F8_h9BEC < 0) {
                D_801F36F8_h9BEC = 0;
                D_801F36F4_h9BEC = 0;
                D_801F36F0_h9BEC = 0;
            } else {
                D_801F36F8_h9BEC -= 0x1E;
            }
            break;
        case 2:
            if (D_801F36F8_h9BEC > 0x190) {
                func_801E9B80_h9BEC();
                if (D_801F36EC_h9BEC == 0) {
                    D_801F36F8_h9BEC = -0x190;
                    D_801F36F4_h9BEC++;
                }
            } else {
                D_801F36F8_h9BEC += 0x1E;
            }
            break;
        case 3:
            if (D_801F36F8_h9BEC > 0) {
                D_801F36F8_h9BEC = 0;
                D_801F36F4_h9BEC = 0;
                D_801F36F0_h9BEC = 0;
            } else {
                D_801F36F8_h9BEC += 0x1E;
            }
            break;
        }
    }
}

typedef struct { s32 w0, w4, w8, wC, w10; s32 p[7]; s32 w30, w34; s32 p1[3]; s32 w44, w48, w4C, w50; } Mm_h9D38;
typedef struct { u16 h0, h2, h4, h6; } Pd_h9D38;
typedef struct { s32 p[7]; s32 w1C; } Mf_h9D38;
typedef struct { u8 p[0x37C4]; u16 h37C4; } Gg_h9D38;
extern Mm_h9D38 D_801F4100_h9D38 asm("D_801F4100");
extern s32 D_801F4110_h9D38 asm("D_801F4110");
extern s32 D_801F4150_h9D38 asm("D_801F4150");
extern s32 D_801F4144_h9D38 asm("D_801F4144");
extern s32 func_801E7E08_h9D38(s32) asm("func_801E7E08");
extern s32 D_800641C4_h9D38 asm("D_800641C4");
extern void func_8004A428_h9D38(s32) asm("func_8004A428");
extern void func_801E8C84_h9D38(s32, s32) asm("func_801E8C84");
extern void func_801D6974_h9D38(s32, s32, s32, s32) asm("func_801D6974");
extern s32 D_8007EE0C_h9D38 asm("D_8007EE0C");
extern u16 D_8007E9EA_h9D38 asm("D_8007E9EA");
extern u16 D_8007E9EE_h9D38 asm("D_8007E9EE");
extern Pd_h9D38 D_8007E9E8_h9D38 asm("D_8007E9E8");
extern void func_801D9220_h9D38(s32) asm("func_801D9220");
extern s32 D_800641C0_h9D38 asm("D_800641C0");
extern s32 func_801E7DD0_h9D38(void) asm("func_801E7DD0");
extern s32 func_801E7DF8_h9D38(void) asm("func_801E7DF8");
extern void func_801E7E78_h9D38(s32) asm("func_801E7E78");
extern void func_800DC324_h9D38(s32) asm("func_800DC324");
extern s32 D_801F3190_h9D38 asm("D_801F3190");
extern Mf_h9D38 D_801F4000_h9D38 asm("D_801F4000");
extern void func_801D68BC_h9D38(s32, s32, s32, s32, s32, s32, s32) asm("func_801D68BC");
extern s32 D_801F3C60_h9D38 asm("D_801F3C60");
extern s32 D_801F36F0_h9D38 asm("D_801F36F0");
extern s32 D_801F36F4_h9D38 asm("D_801F36F4");
extern s32 D_801F36F8_h9D38 asm("D_801F36F8");
extern s32 D_801F36FC_h9D38 asm("D_801F36FC");
extern s32 D_8007E7A4_h9D38 asm("D_8007E7A4");
extern Gg_h9D38 D_8006EBC8_h9D38 asm("D_8006EBC8");
extern void func_801E9AE8_h9D38(s32) asm("func_801E9AE8");
extern void func_801E89A4_h9D38(s32) asm("func_801E89A4");
extern void func_801E9BEC_h9D38(void) asm("func_801E9BEC");
extern void func_801E99F4_h9D38(s32) asm("func_801E99F4");
extern void func_801E7FF8_h9D38(s32) asm("func_801E7FF8");
extern s32 func_80022238_h9D38(s32, s32) asm("func_80022238");
extern void func_801E7F84_h9D38(s32, s32, s32) asm("func_801E7F84");
s32 func_801E9D38(void) {
    s32 x = 0x30, y = 0x2C;
    s32 i, k, t;

    switch (D_801F4110_h9D38) {
    case 0:
        if (func_801E7E08_h9D38(4)) {
            D_800641C4_h9D38 = 0;
        } else {
            D_800641C4_h9D38 = 1;
        }
        if (func_801E7E08_h9D38(0)) {
            func_8004A428_h9D38(1);
        } else {
            func_8004A428_h9D38(0);
        }
        func_801E8C84_h9D38(x, y);
        {
            s32 h = D_801F4100_h9D38.w30 * 24 + 0x10;
            func_801D6974_h9D38(x - 8, y + h, 1, D_8007EE0C_h9D38 + 4);
        }
        if (D_8007E9EA_h9D38 & 0x20) {
            if (D_801F4100_h9D38.w30 == 1 && func_801E7E08_h9D38(1)) {
                func_801D9220_h9D38(8);
                D_801F4100_h9D38.w10 = 1;
            }
            if (D_801F4100_h9D38.w30 == 4 && func_801E7E08_h9D38(4)) {
                func_801D9220_h9D38(8);
                D_801F4100_h9D38.w10 = 2;
                D_800641C0_h9D38 = 1;
            }
        }
        if (D_801F4100_h9D38.w30 == 6 && !func_801E7DD0_h9D38()) {
            D_801F4100_h9D38.w30++;
        }
        if (D_801F4100_h9D38.w30 == 7 && !func_801E7DF8_h9D38()) {
            D_801F4100_h9D38.w30 = 0;
        }
        if (D_8007E9EE_h9D38 & 0x1000) {
            func_801D9220_h9D38(1);
            D_801F4100_h9D38.w30--;
            if (D_801F4100_h9D38.w30 < 0) {
                D_801F4100_h9D38.w30 = 7;
            }
            if (D_801F4100_h9D38.w30 == 7 && !func_801E7DF8_h9D38()) {
                D_801F4100_h9D38.w30--;
            }
            if (D_801F4100_h9D38.w30 == 6 && !func_801E7DD0_h9D38()) {
                D_801F4100_h9D38.w30--;
            }
            D_801F4150_h9D38 = 3;
        }
        if (D_8007E9EE_h9D38 & 0x4000) {
            func_801D9220_h9D38(1);
            D_801F4100_h9D38.w30++;
            if (D_801F4100_h9D38.w30 == 6 && !func_801E7DD0_h9D38()) {
                D_801F4100_h9D38.w30++;
            }
            if (D_801F4100_h9D38.w30 == 7 && !func_801E7DF8_h9D38()) {
                D_801F4100_h9D38.w30++;
            }
            if (D_801F4100_h9D38.w30 >= 8) {
                D_801F4100_h9D38.w30 = 0;
            }
            D_801F4100_h9D38.w50 = 3;
        }
        if (*(s32 *)&D_8007E9E8_h9D38 & 0xA0000000) {
            func_801D9220_h9D38(1);
            func_801E7E78_h9D38(D_801F4100_h9D38.w30);
            D_801F4100_h9D38.w50 = 3;
        }
        if (D_8007E9E8_h9D38.h2 & 0x40) {
            if (D_801F4100_h9D38.w50 == 0) {
                func_801D9220_h9D38(6);
                func_800DC324_h9D38(1);
                D_801F3190_h9D38 = 1;
                D_801F4100_h9D38.w8 = 4;
                D_800641C0_h9D38 = 0;
                return 1;
            }
            goto dec;
        }
        break;
    case 1:
        func_801E8C84_h9D38(0x30, 0x2C);
        t = D_801F3C60_h9D38 >> 16;
        func_801D68BC_h9D38(0x5E - t, 0x152, D_801F4000_h9D38.w1C, 3, D_8007EE0C_h9D38 + 0x10, 0, 0x808080);
        func_801D68BC_h9D38(t + 0x1AE, 0x152, D_801F4000_h9D38.w1C, 1, D_8007EE0C_h9D38 + 0x10, 0, 0x808080);
        if (D_801F3C60_h9D38 > 0x40000) {
            D_801F3C60_h9D38 = 0;
        } else {
            D_801F3C60_h9D38 += 0x3000;
        }
        if ((D_8007E9EA_h9D38 & 0x20) && D_801F36F0_h9D38 == 0) {
            D_801F4110_h9D38 = 0;
            func_801D9220_h9D38(8);
        }
        if ((D_8007E9EE_h9D38 & 0x8000) && D_801F36F0_h9D38 == 0) {
            func_801D9220_h9D38(1);
            do {
                if (D_8007E7A4_h9D38 == 0) {
                    D_8007E7A4_h9D38 = 14;
                } else {
                    D_8007E7A4_h9D38--;
                }
            } while (!((D_8006EBC8_h9D38.h37C4 >> D_8007E7A4_h9D38) & 1));
            func_801E9AE8_h9D38(D_8007E7A4_h9D38);
            D_801F36F0_h9D38 = 1;
            D_801F36F4_h9D38 = 2;
        }
        if ((D_8007E9EE_h9D38 & 0x2000) && D_801F36F0_h9D38 == 0) {
            func_801D9220_h9D38(1);
            do {
                if (D_8007E7A4_h9D38 == 14) {
                    D_8007E7A4_h9D38 = 0;
                } else {
                    D_8007E7A4_h9D38++;
                }
            } while (!((D_8006EBC8_h9D38.h37C4 >> D_8007E7A4_h9D38) & 1));
            func_801E9AE8_h9D38(D_8007E7A4_h9D38);
            D_801F36F0_h9D38 = 1;
            D_801F36F4_h9D38 = 0;
        }
        if (D_801F36FC_h9D38 == 0) {
            func_801E89A4_h9D38(D_801F36F8_h9D38);
        }
        D_801F36FC_h9D38 = 0;
        func_801E9BEC_h9D38();
        break;
    case 2:
    case 3:
        func_801E99F4_h9D38(D_801F4100_h9D38.w10 - 2);
        if (D_8007E9EA_h9D38 & 0xA000) {
            if (D_801F4100_h9D38.w10 == 2) {
                D_801F4100_h9D38.w10 = 3;
            } else {
                D_801F4100_h9D38.w10 = 2;
            }
        }
        if ((D_8007E9E8_h9D38.h2 & 0x800) && !(D_8007E9E8_h9D38.h0 & 0xF7FF)) {
            func_801D9220_h9D38(8);
            D_801F4110_h9D38 = 0;
            D_800641C0_h9D38 = 0;
            break;
        }
        if (D_8007E9EA_h9D38 & 0x100) {
            func_801D9220_h9D38(1);
            func_801E7FF8_h9D38(D_801F4110_h9D38 - 2);
        }
        if (func_801E7DF8_h9D38()) {
            D_801F4144_h9D38 = 11;
        } else {
            D_801F4144_h9D38 = 7;
        }
        if (D_801F4100_h9D38.w34 > D_801F4100_h9D38.w44) {
            D_801F4100_h9D38.w34 = D_801F4100_h9D38.w44;
        }
        if (D_8007E9EE_h9D38 & 0x1000) {
            func_801D9220_h9D38(1);
            D_801F4100_h9D38.w34--;
            if (D_801F4100_h9D38.w34 < 0) {
                D_801F4100_h9D38.w34 = D_801F4100_h9D38.w44;
            }
        }
        if (D_8007E9EE_h9D38 & 0x4000) {
            func_801D9220_h9D38(1);
            D_801F4100_h9D38.w34++;
            if (D_801F4100_h9D38.w34 > D_801F4100_h9D38.w44) {
                D_801F4100_h9D38.w34 = 0;
            }
        }
        if (D_801F4100_h9D38.w34 < 8) {
            k = -1;
            if (D_8007E9EE_h9D38 & 0x20) {
                k = 0;
            }
            if (D_8007E9EE_h9D38 & 0x40) {
                k = 1;
            }
            if (D_8007E9EE_h9D38 & 0x80) {
                k = 2;
            }
            if (D_8007E9EE_h9D38 & 0x10) {
                k = 3;
            }
            if (D_8007E9EE_h9D38 & 4) {
                k = 4;
            }
            if (D_8007E9EE_h9D38 & 8) {
                k = 5;
            }
            if (D_8007E9EE_h9D38 & 1) {
                k = 6;
            }
            if (D_8007E9EE_h9D38 & 2) {
                k = 7;
            }
            if (k >= 0) {
                func_801D9220_h9D38(1);
                for (i = 0; func_80022238_h9D38((D_801F4100_h9D38.w10 - 2) * 2, i) != k; i++) {
                }
                func_801E7F84_h9D38((D_801F4100_h9D38.w10 - 2) * 2, i, D_801F4100_h9D38.w34);
            }
        } else if (D_8007E9EE_h9D38 & 0x20) {
            func_801D9220_h9D38(1);
            if (D_801F4100_h9D38.w34 < 10) {
                func_801E7F84_h9D38((D_801F4100_h9D38.w10 - 2) * 2 | 1, 0, 1);
            } else {
                func_801E7F84_h9D38((D_801F4100_h9D38.w10 - 2) * 2 | 1, 2, 3);
            }
        }
        break;
    }
    if (D_801F4150_h9D38 != 0) {
    dec:
        D_801F4100_h9D38.w50--;
    }
    return 0;
}

typedef struct { s16 x, y, w, h; } RC_hA648;
typedef struct { RC_hA648 clip; s16 ofs[2]; RC_hA648 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr[16]; } DR_hA648;
typedef struct { RC_hA648 disp, screen; u8 a, b, c, d; } DI_hA648;
typedef struct { DR_hA648 d; DI_hA648 s; u32 ot[0x1008]; } Cx_hA648;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50; } Mn_hA648;
extern void func_801EA648_hA648(void) asm("func_801EA648");
extern Cx_hA648 D_8007EE88_hA648[2] asm("D_8007EE88");
extern Mn_hA648 D_801F4100_hA648 asm("D_801F4100");
extern s32 D_801F40D4_hA648 asm("D_801F40D4");
extern s32 D_801F31A4_hA648 asm("D_801F31A4");
extern s32 D_801F44B8_hA648 asm("D_801F44B8");
extern s32 D_801F3C8C_hA648 asm("D_801F3C8C");
extern s32 D_801F44B4_hA648 asm("D_801F44B4");
extern s32 D_801F31C4_hA648 asm("D_801F31C4");
extern s32 D_801F44E4_hA648 asm("D_801F44E4");
extern s32 D_801F4480_hA648[] asm("D_801F4480");
extern s32 D_80071C78_hA648 asm("D_80071C78");
extern s32 D_800641B8_hA648 asm("D_800641B8");
extern s32 D_800641BC_hA648 asm("D_800641BC");
extern s32 D_801F3C68_hA648 asm("D_801F3C68");
extern s32 D_801F3CB0_hA648 asm("D_801F3CB0");
extern s32 D_801F3C6C_hA648 asm("D_801F3C6C");
extern s32 D_801F3C70_hA648 asm("D_801F3C70");
extern s32 D_801F3C74_hA648 asm("D_801F3C74");
extern s32 D_801F3C7C_hA648 asm("D_801F3C7C");
extern s32 D_801F3C80_hA648 asm("D_801F3C80");
extern s32 D_801F3C84_hA648 asm("D_801F3C84");
extern s32 D_801F4474_hA648 asm("D_801F4474");
extern s32 D_801F3C88_hA648 asm("D_801F3C88");
extern void func_8003CCB0_hA648(void) asm("func_8003CCB0");
extern void func_8003CB78_hA648(s32, s32) asm("func_8003CB78");
extern void func_801EF820_hA648(void) asm("func_801EF820");
extern void func_801D85A8_hA648(void) asm("func_801D85A8");
extern void func_801D6618_hA648(s32) asm("func_801D6618");
extern void func_801EAABC_hA648(s32) asm("func_801EAABC");
extern s32 func_8003D8F4_hA648(s32, s32, s32) asm("func_8003D8F4");
extern s32 func_80041F0C_hA648(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_hA648(s32) asm("func_80041F6C");
extern void StoreImage2_hA648(RC_hA648 *, s32) asm("StoreImage2");
extern void ClearImage2_hA648(RC_hA648 *, s32, s32, s32) asm("ClearImage2");
extern void MoveImage2_hA648(RC_hA648 *, s32, s32) asm("MoveImage2");
extern void SetDefDrawEnv_hA648(DR_hA648 *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_hA648(DI_hA648 *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void ClearOTagR_hA648(u32 *, s32) asm("ClearOTagR");
void func_801EA648_hA648(void) {
    u8 un[32];
    RC_hA648 r = { 0x220, 0, 0x20, 0x100 };
    DR_hA648 *d;

    ResetGraph(1);
    func_8003CCB0_hA648();
    func_8003CB78_hA648(0x3E80, 1);
    ClearOTagR_hA648(D_8007EE88_hA648[0].ot, 0x1008);
    ClearOTagR_hA648(D_8007EE88_hA648[1].ot, 0x1008);
    func_801EF820_hA648();
    func_801D85A8_hA648();
    func_801D6618_hA648(D_801F4100_hA648.w14);
    D_801F4100_hA648.w40 = 4;
    D_801F4100_hA648.w28 = 0;
    D_801F4100_hA648.w20 = 0;
    D_801F4100_hA648.w8 = 0;
    D_801F4100_hA648.w10 = 0;
    D_801F4100_hA648.w34 = 0;
    D_801F4100_hA648.w30 = 0;
    D_801F4100_hA648.w44 = 10;
    D_801F40D4_hA648 = 0x80;
    if (D_801F31A4_hA648 == 0) {
        SetDispMask(0);
        D_801F44B8_hA648 = func_8003D8F4_hA648(0xE000, 0, 6);
        r.x = 0x200;
        r.y = 0xE0;
        r.w = 0x80;
        r.h = 0xE0;
        StoreImage2_hA648(&r, D_801F44B8_hA648);
        DrawSync(0);
        ClearImage2_hA648(&r, 0, 0, 0);
        func_801EAABC_hA648(0);
        SetDefDrawEnv_hA648(&D_8007EE88_hA648[0].d, 0, 0, 0x280, 0x1C0);
        SetDefDispEnv_hA648(&D_8007EE88_hA648[0].s, 0, 0, 0x280, 0x1C0);
        d = &D_8007EE88_hA648[1].d;
        SetDefDrawEnv_hA648(d, 0, 0, 0x280, 0x1C0);
        SetDefDispEnv_hA648(&D_8007EE88_hA648[1].s, 0, 0, 0x280, 0x1C0);
        D_8007EE88_hA648[1].s.screen.w = D_8007EE88_hA648[0].s.screen.w = 0x100;
        D_8007EE88_hA648[1].s.screen.h = D_8007EE88_hA648[0].s.screen.h = 0xD8;
        D_8007EE88_hA648[1].s.screen.y = D_8007EE88_hA648[0].s.screen.y = 10;
        D_8007EE88_hA648[1].s.screen.x = D_8007EE88_hA648[0].s.screen.x = 0;
        D_8007EE88_hA648[0].d.isbg = D_8007EE88_hA648[1].d.isbg = 0;
        D_8007EE88_hA648[0].d.dfe = D_8007EE88_hA648[1].d.dfe = 0;
        D_8007EE88_hA648[0].d.r0 = 0;
        D_8007EE88_hA648[0].d.g0 = 0;
        D_8007EE88_hA648[0].d.b0 = 0;
        d->r0 = 0;
        d->g0 = 0;
        d->b0 = 0;
        D_801F3C8C_hA648 = 0;
    } else {
        if (D_801F31A4_hA648 == 3) {
            D_801F4100_hA648.w8 = 0;
        } else {
            D_801F44B4_hA648 = func_80041F6C_hA648(func_80041F0C_hA648(3, 0x6C746974));
            D_801F4100_hA648.w8 = 1;
        }
        D_801F4100_hA648.w10 = 1;
        func_801EAABC_hA648(1);
        D_801F3C8C_hA648 = 1;
    }
    if (D_801F31A4_hA648 != 1 && D_801F31A4_hA648 != 2) {
        r.x = 0x200;
        r.w = 0x40;
        r.y = 0;
        r.h = 0x100;
        MoveImage2_hA648(&r, 0x280, 0);
        DrawSync(0);
        D_801F31C4_hA648 = 0x80;
    } else {
        D_801F31C4_hA648 = 0x1C0;
    }
    D_801F44E4_hA648 = func_8003D8F4_hA648(0x1680, 0, 6);
    D_801F4480_hA648[0] = func_8003D8F4_hA648(0x1220, 0, 6);
    D_801F4480_hA648[1] = func_8003D8F4_hA648(0x1220, 0, 6);
    D_801F4480_hA648[2] = func_8003D8F4_hA648(0x1220, 0, 6);
    if (D_80071C78_hA648 & 1) {
        D_801F3C68_hA648 = D_800641B8_hA648;
        D_801F3CB0_hA648 = D_800641BC_hA648;
    } else {
        D_801F3C68_hA648 = 0;
        D_801F3CB0_hA648 = 0;
    }
    D_801F3C6C_hA648 = 0;
    D_801F3C70_hA648 = 0;
    D_801F3C74_hA648 = 0;
    D_801F3C7C_hA648 = 0;
    D_801F3C80_hA648 = 0;
    D_801F3C84_hA648 = 0;
    D_801F4474_hA648 = 0;
    D_801F3C88_hA648 = 0;
    D_801F4100_hA648.w4C = 0;
    D_801F4100_hA648.w50 = 10;
}

typedef struct { s16 x, y, w, h; } RAA28;
extern s32 D_801F31A4_hmAA28 asm("D_801F31A4"); extern s32 D_801F44B8_hmAA28 asm("D_801F44B8"); void LoadImage_hmAA28(RAA28 *, s32) asm("LoadImage"); s32 DrawSync_hmAA28(s32) asm("DrawSync"); void func_8003D504_hmAA28(s32) asm("func_8003D504");
void func_801EAA28(void) { RAA28 r; if (D_801F31A4_hmAA28 == 0) { r.x = 0x200; r.y = 0xE0; r.w = 0x80; r.h = 0xE0; LoadImage_hmAA28(&r, D_801F44B8_hmAA28); DrawSync_hmAA28(0); func_8003D504_hmAA28(D_801F44B8_hmAA28); } }

extern s8 D_8006B458_b35 asm("D_8006B458");
extern s8 D_8007E9FD_b35 asm("D_8007E9FD");
extern s16 D_8007EE08_b35 asm("D_8007EE08");

void func_801EAA90(void) {
    D_8006B458_b35 = 1;
    D_8007E9FD_b35 = 0;
    D_8007EE08_b35 = 0;
}

extern s8 D_8006B458_b36 asm("D_8006B458");

void func_801EAAB0(void) {
    D_8006B458_b36 = 0;
}
