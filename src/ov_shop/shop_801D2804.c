#include "common.h"

typedef struct { s16 x, y, w, h; } Rc_h2804;
typedef struct { Rc_h2804 clip; s16 ofs[2]; Rc_h2804 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr[16]; } Draw_h2804;
typedef struct { Rc_h2804 disp, screen; u8 f[4]; } Disp_h2804;
typedef struct { Draw_h2804 draw; Disp_h2804 disp; u8 rest[0x4090 - 0x70]; } Db_h2804;
typedef struct { s32 x; } Res_h2804;
extern Db_h2804 D_8007EE88_h2804[2] asm("D_8007EE88");
extern u8 D_8006B43E_h2804 asm("D_8006B43E");
extern void *D_801DFE30_h2804[8] asm("D_801DFE30");
extern s32 D_800E21EC_h2804 asm("D_800E21EC");
extern void *D_801DFE88_h2804 asm("D_801DFE88");
extern void *D_801DFE8C_h2804 asm("D_801DFE8C");
extern void *D_801DFE90_h2804 asm("D_801DFE90");
extern void *D_801DFE80_h2804 asm("D_801DFE80");
extern void *D_800E6908_h2804 asm("D_800E6908");
extern void *D_800E6968_h2804 asm("D_800E6968");
void SetDefDrawEnv_h2804(Draw_h2804 *, s32, s32, s32, s32) asm("SetDefDrawEnv");
void SetDefDispEnv_h2804(Disp_h2804 *, s32, s32, s32, s32) asm("SetDefDispEnv");
void func_80026784_h2804(s32, s32) asm("func_80026784");
void func_800267A4_h2804(s32) asm("func_800267A4");
void func_8003CB78_h2804(s32, s32) asm("func_8003CB78");
Res_h2804 *func_8004208C_h2804(Res_h2804 *, s32, s32) asm("func_8004208C");
void *func_80041F6C_h2804(Res_h2804 *) asm("func_80041F6C");
Res_h2804 *func_80041F0C_h2804(s32, s32) asm("func_80041F0C");
void func_801D37F0_h2804(s32) asm("func_801D37F0");
void func_801D3570_h2804(s32) asm("func_801D3570");
/* Set up the menu's double buffer and find its resources by four-character name. */
void func_801D2804(s32 mode) {
    Res_h2804 *p;
    Draw_h2804 *d1;

    D_800E21EC_h2804 = mode;
    D_8006B43E_h2804 = 0;
    SetDefDrawEnv_h2804(&D_8007EE88_h2804[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h2804(&D_8007EE88_h2804[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &D_8007EE88_h2804[1].draw;
    SetDefDrawEnv_h2804(d1, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h2804(&D_8007EE88_h2804[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88_h2804[1].disp.screen.w = D_8007EE88_h2804[0].disp.screen.w = 0x100;
    D_8007EE88_h2804[1].disp.screen.h = D_8007EE88_h2804[0].disp.screen.h = 0xD8;
    D_8007EE88_h2804[1].disp.screen.y = D_8007EE88_h2804[0].disp.screen.y = 0xA;
    D_8007EE88_h2804[1].disp.screen.x = D_8007EE88_h2804[0].disp.screen.x = 0;
    func_80026784_h2804(0x140, 0xF0);
    func_800267A4_h2804(0x200);
    D_8007EE88_h2804[0].draw.isbg = D_8007EE88_h2804[1].draw.isbg = 0;
    D_8007EE88_h2804[0].draw.dfe = D_8007EE88_h2804[1].draw.dfe = 0;
    D_8007EE88_h2804[0].draw.r0 = 0x48;
    D_8007EE88_h2804[0].draw.g0 = 0x40;
    D_8007EE88_h2804[0].draw.b0 = 0x38;
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    func_8003CB78_h2804(0xBB80, 0);
    p = 0;
    while ((p = func_8004208C_h2804(p, 0xE, 0x6F636564)) != 0) {
        D_801DFE88_h2804 = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 0xE, 0x69726168)) != 0) {
        D_801DFE8C_h2804 = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x6E69616D)) != 0) {
        D_801DFE30_h2804[0] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x65657267)) != 0) {
        D_801DFE30_h2804[1] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x74696877)) != 0) {
        D_801DFE30_h2804[2] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x6F72756B)) != 0) {
        D_801DFE30_h2804[3] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x646572)) != 0) {
        D_801DFE30_h2804[4] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x6C6C6579)) != 0) {
        D_801DFE30_h2804[5] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x65756C62)) != 0) {
        D_801DFE30_h2804[6] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x6C6C6F72)) != 0) {
        D_801DFE30_h2804[7] = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x696A7573)) != 0) {
        D_801DFE90_h2804 = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 7, 0x6A696167)) != 0) {
        D_801DFE80_h2804 = func_80041F6C_h2804(p);
    }
    while ((p = func_8004208C_h2804(p, 3, 0x6F667375)) != 0) {
        D_800E6908_h2804 = func_80041F6C_h2804(p);
    }
    D_800E6968_h2804 = func_80041F6C_h2804(func_80041F0C_h2804(7, 0x7373656D));
    func_801D37F0_h2804(mode);
    func_801D3570_h2804(mode);
    D_8006B43E_h2804 = 1;
}

typedef struct { s16 x, y, w, h; } Rc_h2C1C;
typedef struct { Rc_h2C1C clip; s16 ofs[2]; Rc_h2C1C tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr[16]; } Draw_h2C1C;
typedef struct { Rc_h2C1C disp, screen; u8 f[4]; } Disp_h2C1C;
typedef struct { Draw_h2C1C draw; Disp_h2C1C disp; u8 rest[0x4090 - 0x70]; } Db_h2C1C;
typedef struct { s32 x; } Res_h2C1C;
extern Db_h2C1C D_8007EE88_h2C1C[2] asm("D_8007EE88");
extern u8 D_8006B43E_h2C1C asm("D_8006B43E");
extern void *D_801DFE30_h2C1C[8] asm("D_801DFE30");
extern s32 D_800E21EC_h2C1C asm("D_800E21EC");
extern void *D_801DFE88_h2C1C asm("D_801DFE88");
extern void *D_801DFE8C_h2C1C asm("D_801DFE8C");
extern void *D_801DFE90_h2C1C asm("D_801DFE90");
extern void *D_801DFE80_h2C1C asm("D_801DFE80");
extern void *D_800E6908_h2C1C asm("D_800E6908");
extern void *D_800E6968_h2C1C asm("D_800E6968");
void SetDefDrawEnv_h2C1C(Draw_h2C1C *, s32, s32, s32, s32) asm("SetDefDrawEnv");
void SetDefDispEnv_h2C1C(Disp_h2C1C *, s32, s32, s32, s32) asm("SetDefDispEnv");
void func_80026784_h2C1C(s32, s32) asm("func_80026784");
void func_800267A4_h2C1C(s32) asm("func_800267A4");
void func_8003CB78_h2C1C(s32, s32) asm("func_8003CB78");
Res_h2C1C *func_8004208C_h2C1C(Res_h2C1C *, s32, s32) asm("func_8004208C");
void *func_80041F6C_h2C1C(Res_h2C1C *) asm("func_80041F6C");
Res_h2C1C *func_80041F0C_h2C1C(s32, s32) asm("func_80041F0C");
void func_801D69A8_h2C1C(s32) asm("func_801D69A8");
void func_801D66E8_h2C1C(s32) asm("func_801D66E8");
/* Set up the menu's double buffer and find its resources by four-character name. */
void func_801D2C1C(s32 mode) {
    Res_h2C1C *p;
    Draw_h2C1C *d1;

    D_800E21EC_h2C1C = mode;
    D_8006B43E_h2C1C = 0;
    SetDefDrawEnv_h2C1C(&D_8007EE88_h2C1C[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h2C1C(&D_8007EE88_h2C1C[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &D_8007EE88_h2C1C[1].draw;
    SetDefDrawEnv_h2C1C(d1, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h2C1C(&D_8007EE88_h2C1C[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88_h2C1C[1].disp.screen.w = D_8007EE88_h2C1C[0].disp.screen.w = 0x100;
    D_8007EE88_h2C1C[1].disp.screen.h = D_8007EE88_h2C1C[0].disp.screen.h = 0xD8;
    D_8007EE88_h2C1C[1].disp.screen.y = D_8007EE88_h2C1C[0].disp.screen.y = 0xA;
    D_8007EE88_h2C1C[1].disp.screen.x = D_8007EE88_h2C1C[0].disp.screen.x = 0;
    func_80026784_h2C1C(0x140, 0xF0);
    func_800267A4_h2C1C(0x200);
    D_8007EE88_h2C1C[0].draw.isbg = D_8007EE88_h2C1C[1].draw.isbg = 0;
    D_8007EE88_h2C1C[0].draw.dfe = D_8007EE88_h2C1C[1].draw.dfe = 0;
    D_8007EE88_h2C1C[0].draw.r0 = 0x48;
    D_8007EE88_h2C1C[0].draw.g0 = 0x40;
    D_8007EE88_h2C1C[0].draw.b0 = 0x38;
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    func_8003CB78_h2C1C(0xBB80, 0);
    p = 0;
    while ((p = func_8004208C_h2C1C(p, 0xE, 0x6F636564)) != 0) {
        D_801DFE88_h2C1C = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 0xE, 0x69726168)) != 0) {
        D_801DFE8C_h2C1C = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x6E69616D)) != 0) {
        D_801DFE30_h2C1C[0] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x65657267)) != 0) {
        D_801DFE30_h2C1C[1] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x74696877)) != 0) {
        D_801DFE30_h2C1C[2] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x6F72756B)) != 0) {
        D_801DFE30_h2C1C[3] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x646572)) != 0) {
        D_801DFE30_h2C1C[4] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x6C6C6579)) != 0) {
        D_801DFE30_h2C1C[5] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x65756C62)) != 0) {
        D_801DFE30_h2C1C[6] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x6C6C6F72)) != 0) {
        D_801DFE30_h2C1C[7] = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x696A7573)) != 0) {
        D_801DFE90_h2C1C = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 7, 0x6A696167)) != 0) {
        D_801DFE80_h2C1C = func_80041F6C_h2C1C(p);
    }
    while ((p = func_8004208C_h2C1C(p, 3, 0x6F667375)) != 0) {
        D_800E6908_h2C1C = func_80041F6C_h2C1C(p);
    }
    D_800E6968_h2C1C = func_80041F6C_h2C1C(func_80041F0C_h2C1C(7, 0x7373656D));
    func_801D69A8_h2C1C(mode);
    func_801D66E8_h2C1C(mode);
    D_8006B43E_h2C1C = 1;
}

typedef struct { s16 x, y, w, h; } Rc_h3034;
typedef struct { Rc_h3034 clip; s16 ofs[2]; Rc_h3034 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr[16]; } Draw_h3034;
typedef struct { Rc_h3034 disp, screen; u8 f[4]; } Disp_h3034;
typedef struct { Draw_h3034 draw; Disp_h3034 disp; u8 rest[0x4090 - 0x70]; } Db_h3034;
typedef struct { s32 x; } Res_h3034;
extern Db_h3034 D_8007EE88_h3034[2] asm("D_8007EE88");
extern u8 D_8006B43E_h3034 asm("D_8006B43E");
extern void *D_801DFE30_h3034[8] asm("D_801DFE30");
extern s32 D_800E21EC_h3034 asm("D_800E21EC");
extern void *D_801DFE88_h3034 asm("D_801DFE88");
extern void *D_801DFE8C_h3034 asm("D_801DFE8C");
extern void *D_801DFE90_h3034 asm("D_801DFE90");
extern void *D_801DFE80_h3034 asm("D_801DFE80");
extern void *D_800E6908_h3034 asm("D_800E6908");
extern void *D_800E6968_h3034 asm("D_800E6968");
void SetDefDrawEnv_h3034(Draw_h3034 *, s32, s32, s32, s32) asm("SetDefDrawEnv");
void SetDefDispEnv_h3034(Disp_h3034 *, s32, s32, s32, s32) asm("SetDefDispEnv");
void func_80026784_h3034(s32, s32) asm("func_80026784");
void func_800267A4_h3034(s32) asm("func_800267A4");
void func_8003CB78_h3034(s32, s32) asm("func_8003CB78");
Res_h3034 *func_8004208C_h3034(Res_h3034 *, s32, s32) asm("func_8004208C");
void *func_80041F6C_h3034(Res_h3034 *) asm("func_80041F6C");
Res_h3034 *func_80041F0C_h3034(s32, s32) asm("func_80041F0C");
void func_801D8F48_h3034(s32) asm("func_801D8F48");
void func_801D8844_h3034(s32) asm("func_801D8844");
/* Set up the menu's double buffer and find its resources by four-character name. */
void func_801D3034(s32 mode) {
    Res_h3034 *p;
    Draw_h3034 *d1;

    D_800E21EC_h3034 = mode;
    D_8006B43E_h3034 = 0;
    SetDefDrawEnv_h3034(&D_8007EE88_h3034[0].draw, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h3034(&D_8007EE88_h3034[0].disp, 0, 0, 0x200, 0x1C0);
    d1 = &D_8007EE88_h3034[1].draw;
    SetDefDrawEnv_h3034(d1, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h3034(&D_8007EE88_h3034[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88_h3034[1].disp.screen.w = D_8007EE88_h3034[0].disp.screen.w = 0x100;
    D_8007EE88_h3034[1].disp.screen.h = D_8007EE88_h3034[0].disp.screen.h = 0xD8;
    D_8007EE88_h3034[1].disp.screen.y = D_8007EE88_h3034[0].disp.screen.y = 0xA;
    D_8007EE88_h3034[1].disp.screen.x = D_8007EE88_h3034[0].disp.screen.x = 0;
    func_80026784_h3034(0x140, 0xF0);
    func_800267A4_h3034(0x200);
    D_8007EE88_h3034[0].draw.isbg = D_8007EE88_h3034[1].draw.isbg = 0;
    D_8007EE88_h3034[0].draw.dfe = D_8007EE88_h3034[1].draw.dfe = 0;
    D_8007EE88_h3034[0].draw.r0 = 0x48;
    D_8007EE88_h3034[0].draw.g0 = 0x40;
    D_8007EE88_h3034[0].draw.b0 = 0x38;
    d1->r0 = 0x48;
    d1->g0 = 0x40;
    d1->b0 = 0x38;
    func_8003CB78_h3034(0xBB80, 0);
    p = 0;
    while ((p = func_8004208C_h3034(p, 0xE, 0x6F636564)) != 0) {
        D_801DFE88_h3034 = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 0xE, 0x69726168)) != 0) {
        D_801DFE8C_h3034 = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x6E69616D)) != 0) {
        D_801DFE30_h3034[0] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x65657267)) != 0) {
        D_801DFE30_h3034[1] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x74696877)) != 0) {
        D_801DFE30_h3034[2] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x6F72756B)) != 0) {
        D_801DFE30_h3034[3] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x646572)) != 0) {
        D_801DFE30_h3034[4] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x6C6C6579)) != 0) {
        D_801DFE30_h3034[5] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x65756C62)) != 0) {
        D_801DFE30_h3034[6] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x6C6C6F72)) != 0) {
        D_801DFE30_h3034[7] = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x696A7573)) != 0) {
        D_801DFE90_h3034 = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 7, 0x6A696167)) != 0) {
        D_801DFE80_h3034 = func_80041F6C_h3034(p);
    }
    while ((p = func_8004208C_h3034(p, 3, 0x6F667375)) != 0) {
        D_800E6908_h3034 = func_80041F6C_h3034(p);
    }
    D_800E6968_h3034 = func_80041F6C_h3034(func_80041F0C_h3034(7, 0x7373656D));
    func_801D8F48_h3034(mode);
    func_801D8844_h3034(mode);
    D_8006B43E_h3034 = 1;
}

/* near-twin of func_801D2C74 (0 immediates changed) */
s32 DrawOTag_801D2C74_b728(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74_b728(s32) asm("DrawSync");
s32 GetODE_801D2C74_b728(void) asm("GetODE");
s32 PutDispEnv_801D2C74_b728(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74_b728(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74_b728(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74_b728[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74_1DFD04_b728 asm("D_801DFD04");
extern volatile s32 D_801D6208_801D2C74_1DFD0C_b728 asm("D_801DFD0C");
extern s32 D_801D620C_801D2C74_1DFD10_b728 asm("D_801DFD10");
extern s32 D_801D6214_801D2C74_1DFD18_b728 asm("D_801DFD18");
extern u8 *D_801D63D4_801D2C74_1DFE98_b728 asm("D_801DFE98");
/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D344C(void) {
    s32 field;

    if (D_801D61B0_801D2C74_1DFD04_b728 != 0 || DrawSync_801D2C74_b728(1) != 0) {
        D_801D6208_801D2C74_1DFD0C_b728 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74_b728();
    } while (D_801D620C_801D2C74_1DFD10_b728 == field);
    D_801D620C_801D2C74_1DFD10_b728 = field;
    PutDispEnv_801D2C74_b728(D_801D63D4_801D2C74_1DFE98_b728 + 0x5C);
    PutDrawEnv_801D2C74_b728(D_801D63D4_801D2C74_1DFE98_b728);
    if (D_801D6208_801D2C74_1DFD0C_b728 != 0) {
        DrawOTag_801D2C74_b728(D_801D63D4_801D2C74_1DFE98_b728 + 0x46C);
        D_801D6214_801D2C74_1DFD18_b728 = VSync_801D2C74_b728(1);
        D_801D6208_801D2C74_1DFD0C_b728 = 0;
        return;
    }
    if (D_801D63D4_801D2C74_1DFE98_b728 == D_8007EE88_801D2C74_b728) {
        DrawOTag_801D2C74_b728(D_8007EE88_801D2C74_b728 + 0x44FC);
    } else {
        DrawOTag_801D2C74_b728(D_8007EE88_801D2C74_b728 + 0x46C);
    }
    D_801D6214_801D2C74_1DFD18_b728 = VSync_801D2C74_b728(1);
}

s32 VSync_b58(s32) asm("VSync");
extern s32 D_801DFD14_b58 asm("D_801DFD14");
extern s32 D_801DFD18_b58 asm("D_801DFD18");

void func_801D3540(void) {
    D_801DFD14_b58 = VSync_b58(1) - D_801DFD18_b58;
}

typedef struct { s16 x, y, w, h; } Rc_h3570;
typedef struct { s16 h0, h2; u8 p[0x58]; Rc_h3570 disp, scr; s32 pad; u32 ot[0x1008]; } Db_h3570;
typedef struct { s32 m[8]; } Mx_h3570;
typedef struct { void (*w0_h3570)(void); } Cb_h3570;
extern void func_801D3570_h3570(void) asm("func_801D3570");
extern void func_801D344C_h3570(void) asm("func_801D344C");
extern s32 func_8004582C_h3570(s32) asm("func_8004582C");
extern s32 func_80044924_h3570(s32) asm("func_80044924");
extern s32 func_8003D8F4_h3570(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_801E009C_h3570 asm("D_801E009C");
extern void func_80045F14_h3570(s32, s32, s32) asm("func_80045F14");
extern void func_80044EE0_h3570(s32) asm("func_80044EE0");
extern s32 D_801DFD08_h3570 asm("D_801DFD08");
extern void func_801DC6A8_h3570(void) asm("func_801DC6A8");
extern Db_h3570 D_8007EE88_h3570[2] asm("D_8007EE88");
extern void ClearOTagR_h3570(void *, s32) asm("ClearOTagR");
extern Db_h3570 *D_801DFE98_h3570 asm("D_801DFE98");
extern void DrawSync_h3570(s32) asm("DrawSync");
extern void func_801D3540_h3570(void) asm("func_801D3540");
extern volatile s32 D_801DFD04_h3570 asm("D_801DFD04");
extern s32 DrawSyncCallback_h3570(void *) asm("DrawSyncCallback");
extern void VSync_h3570(s32) asm("VSync");
extern s32 GetODE_h3570(void) asm("GetODE");
extern volatile s32 D_801DFD10_h3570 asm("D_801DFD10");
extern void func_8003F920_h3570(Cb_h3570 *) asm("func_8003F920");
extern void SetDispMask_h3570(s32) asm("SetDispMask");
extern void func_8003CC2C_h3570(s32) asm("func_8003CC2C");
extern u32 *D_8007EE0C_h3570 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h3570 asm("D_8007EDFC");
extern void func_800307F8_h3570(u32 *) asm("func_800307F8");
extern void func_80032FAC_h3570(Mx_h3570 *) asm("func_80032FAC");
extern void func_8003E444_h3570(void) asm("func_8003E444");
extern void func_801DED8C_h3570(u32 *) asm("func_801DED8C");
extern void func_801DEF10_h3570(s32, s32, s32, u32 *) asm("func_801DEF10");
extern s32 func_801D6230_h3570(s32) asm("func_801D6230");
extern void func_800DDF50_h3570(s32, s32, s32) asm("func_800DDF50");
extern s32 D_801DFE30_h3570 asm("D_801DFE30");
extern void func_80030680_h3570(void) asm("func_80030680");
extern volatile s32 D_801DFD0C_h3570 asm("D_801DFD0C");
extern void func_8003F8C4_h3570(Cb_h3570 *) asm("func_8003F8C4");
extern void ResetGraph_h3570(s32) asm("ResetGraph");
extern void func_8003CCB0_h3570(void) asm("func_8003CCB0");
void func_801D3570_h3570(void) {
    s32 pad[2];
    Mx_h3570 m = {{0x1000, 0, 0x1000, 0, 0x1000, 0, 0x1F4, 0x200}};
    Cb_h3570 cb;
    s32 n = 0;
    s32 k = 0;
    s32 old, i;

    cb.w0_h3570 = func_801D344C_h3570;
    D_801DFD08_h3570 = 0;
    func_801DC6A8_h3570();
    ClearOTagR_h3570(D_8007EE88_h3570[0].ot, 0x1008);
    ClearOTagR_h3570(D_8007EE88_h3570[1].ot, 0x1008);
    D_801DFE98_h3570 = &D_8007EE88_h3570[0];
    DrawSync_h3570(0);
    D_801DFD04_h3570 = 0;
    old = DrawSyncCallback_h3570(func_801D3540_h3570);
    VSync_h3570(0);
    D_801DFD10_h3570 = GetODE_h3570() == 0;
    func_8003F920_h3570(&cb);
    while (1) {
        if (n >= 3) {
            SetDispMask_h3570(1);
        }
        i = n & 1;
        D_801DFE98_h3570 = &D_8007EE88_h3570[i];
        ClearOTagR_h3570(D_801DFE98_h3570->ot, 0x100);
        func_8003CC2C_h3570(i);
        D_8007EE0C_h3570 = D_801DFE98_h3570->ot;
        D_8007EDFC_h3570 = D_801DFE98_h3570->ot;
        func_800307F8_h3570(D_801DFE98_h3570->ot + 2);
        func_80032FAC_h3570(&m);
        func_8003E444_h3570();
        func_801DED8C_h3570(D_8007EE0C_h3570 + 0xFF);
        if (k != 6) {
            func_801DEF10_h3570(0x48, 0x187, 0x1000, D_8007EE0C_h3570 + 9);
            func_801DEF10_h3570(0xD9, -0x10, 0xCCC, D_8007EE0C_h3570 + 9);
        }
        if (func_801D6230_h3570(0) != 0) {
            break;
        }
        func_800DDF50_h3570(D_8007EE88_h3570[0].h0, D_8007EE88_h3570[0].h2, D_801DFE30_h3570);
        func_80030680_h3570();
        D_801DFD0C_h3570 = 1;
        while (D_801DFD0C_h3570 != 0) {
        }
        VSync_h3570(1);
        n++;
    }
    DrawSync_h3570(0);
    func_8003F8C4_h3570(&cb);
    DrawSyncCallback_h3570((void *)old);
    DrawSync_h3570(0);
    ResetGraph_h3570(1);
    func_8003CCB0_h3570();
}

extern s32 func_80044924_h37F0(s32) asm("func_80044924");
extern void *func_8003D8F4_h37F0(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h37F0(s32, void *, s32) asm("func_80045F14");
extern s32 func_80044EE0_h37F0(s32) asm("func_80044EE0");
extern void func_8004582C_h37F0(s32) asm("func_8004582C");
extern void *D_801DFFB8_h37F0 asm("D_801DFFB8");
extern void *D_801DFFBC_h37F0 asm("D_801DFFBC");
extern void *D_801DFFC0_h37F0 asm("D_801DFFC0");
extern s32 D_801DFE9C_h37F0 asm("D_801DFE9C");
extern s32 D_801DFD1C_h37F0 asm("D_801DFD1C");
extern s32 D_801DFEA4_h37F0 asm("D_801DFEA4");
extern s32 D_801DFEAC_h37F0 asm("D_801DFEAC");
extern s32 D_801E0088_h37F0 asm("D_801E0088");
extern s32 D_801E008C_h37F0 asm("D_801E008C");
extern s32 D_801DFEA0_h37F0 asm("D_801DFEA0");
extern s32 D_800E21EC_h37F0 asm("D_800E21EC");
extern void func_800DC498_h37F0(s32, s32) asm("func_800DC498");
extern void func_800DC624_h37F0() asm("func_800DC624");
void func_801D37F0(void) {
    D_801DFFB8_h37F0 = func_8003D8F4_h37F0(0x180, 0, 6);
    func_8004582C_h37F0(9);
    D_801DFFBC_h37F0 = func_8003D8F4_h37F0(func_80044924_h37F0(6), 0, 6);
    func_80045F14_h37F0(6, D_801DFFBC_h37F0, 0);
    D_801DFFC0_h37F0 = func_8003D8F4_h37F0(func_80044924_h37F0(7), 0, 6);
    func_80045F14_h37F0(7, D_801DFFC0_h37F0, 0);
    D_801DFE9C_h37F0 = (s32) func_8003D8F4_h37F0(func_80044924_h37F0(0xBE), 0, 6);
    func_80045F14_h37F0(0xBE, (void *)D_801DFE9C_h37F0, 0);
    func_80044EE0_h37F0(0);
    D_801DFD1C_h37F0 = 0;
    D_801DFEA4_h37F0 = 0;
    D_801DFEAC_h37F0 = 0;
    D_801E0088_h37F0 = 0;
    D_801E008C_h37F0 = 0;
    D_801DFEA0_h37F0 = D_801DFE9C_h37F0 + (D_800E21EC_h37F0 << 6);
    func_800DC498_h37F0(0x20, 0xB);
    func_800DC624_h37F0();
}

typedef struct { u16 mask[8]; u16 item[0x5E]; } Chr_h391C;
typedef struct { s32 x0; u8 pad[40]; } Item_h391C;
extern Chr_h391C D_8006EBF8_h391C[] asm("D_8006EBF8");
s32 func_800DCA94_h391C(s32, s32) asm("func_800DCA94");
/* Count how many of `item` character `ch` has equipped or slotted. */
s32 func_801D391C(s32 ch, s32 item, Item_h391C *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = D_8006EBF8_h391C[ch].mask;
    u16 *list = D_8006EBF8_h391C[ch].item;

    if (item == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((mask[i] >> j) & 1) {
                v = list[k];
                if (!(v & 0x4000)) {
                    v &= 0x3FFF;
                    if (v == item) {
                        if ((tab[v].x0 & 0x30) == 0x10) {
                            n += func_800DCA94_h391C(ch, k);
                        } else {
                            n++;
                        }
                    }
                }
                k++;
            }
        }
    }
    return n;
}

s32 func_800DCA30_b59(s32) asm("func_800DCA30");
s32 func_801D391C_b59(s32, s32, s32) asm("func_801D391C");

s32 func_801D3A78(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        if (func_800DCA30_b59(var_s0) != 0) {
            var_s1 += func_801D391C_b59(var_s0, arg0, arg1);
        }
        var_s0 += 1;
    } while (var_s0 < 0x2C);
    return var_s1;
}

typedef struct { u8 pad[0x2B98]; u16 ids[0xC0]; u8 vals[0xC0]; } Tbl_f;
extern Tbl_f D_8006EBC8_b3 asm("D_8006EBC8");

/* The value of the last of the 192 ids equal to ID; 0 if none. */
s32 func_801D3AEC(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_b3.ids[i] == id) {
            r = D_8006EBC8_b3.vals[i];
        }
    }
    return r;
}

extern s32 D_801DFEAC_b2 asm("D_801DFEAC");
extern s32 D_801DFD28_b2 asm("D_801DFD28");
extern s16 *D_801DFFB8_b2 asm("D_801DFFB8");

/* Entry base+offset of the s16 table, with -1 (unused) read as 0. */
s32 func_801D3B2C(void) {
    s32 v = D_801DFFB8_b2[D_801DFEAC_b2 + D_801DFD28_b2];

    if (v == -1) {
        v = 0;
    }
    return v;
}

/* near-twin of func_801D6DA8 (0 immediates changed) */
extern s16 *D_801E01C0_b1_1DFFB8_b703 asm("D_801DFFB8");
/* Entry I of the s16 table, with -1 (unused) read as 0. */
s32 func_801D3B70(s32 i) {
    s32 v = D_801E01C0_b1_1DFFB8_b703[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

s32 func_801D3B2C_b60() asm("func_801D3B2C");
extern s32 D_801DFFC0_b60 asm("D_801DFFC0");

s32 func_801D3B9C(s32 arg0) {
    return *(s16 *)((u8 *)(((func_801D3B2C_b60() * 0x10) + D_801DFFC0_b60)) + 8) * arg0;
}

/* near-twin of func_801D6E18 (0 immediates changed) */
extern s32 D_801E01E8_801D6E18_1DFFD8_b729[] asm("D_801DFFD8");
s32 func_801D6AE0_801D6E18_1D391C_b729(s32, s32, s32) asm("func_801D391C");
/* Fills the 44-entry table at D_801DFFD8 with func_801D391C(i, a, b). */
void func_801D3BE0(s32 a, s32 b) {
    s32 i;
    s32 *p;

    i = 0;
    p = D_801E01E8_801D6E18_1DFFD8_b729;
    do {
        *p++ = func_801D6AE0_801D6E18_1D391C_b729(i, a, b);
        i++;
    } while (i < 0x2C);
}

/* near-twin of func_801D6EBC (0 immediates changed) */
extern s32 D_801E01E8_801D6EBC_1DFFD8_b730[] asm("D_801DFFD8");
extern s32 D_801E01D8_801D6EBC_1DFFCC_b730 asm("D_801DFFCC");
s32 func_800DCA30_801D6EBC_b730(s32) asm("func_800DCA30");
/* Sums the D_801DFFD8 entries whose func_800DCA30 check passes; stores and returns the total. */
s32 func_801D3C4C(void) {
    s32 i;
    s32 sum;
    s32 *p;

    sum = 0;
    i = 0;
    p = D_801E01E8_801D6EBC_1DFFD8_b730;
    do {
        if (func_800DCA30_801D6EBC_b730(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    D_801E01D8_801D6EBC_1DFFCC_b730 = sum;
    return sum;
}

typedef struct { u8 p[0x30]; u16 h30[8]; u16 h40[0x46]; } S7_h3CC0;
typedef struct { s32 w0; u8 p[0x28]; } Im_h3CC0;
extern S7_h3CC0 D_8006EBC8_h3CC0[] asm("D_8006EBC8");
extern s32 func_800DCA94_h3CC0(s32, s32) asm("func_800DCA94");
extern void func_800DCADC_h3CC0(s32, s32, s32) asm("func_800DCADC");
/* Remove cnt copies of an item from character a's element grid. */
void func_801D3CC0(s32 a, s32 item, Im_h3CC0 *tbl, s32 cnt) {
    s32 n = 0;
    s32 i, j, c;
    u16 *p = D_8006EBC8_h3CC0[a].h30;
    u16 *q = D_8006EBC8_h3CC0[a].h40;

    if (item != 0) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 11; j++) {
                if (cnt > 0 && ((p[i] >> j) & 1)) {
                    if (!(q[n] & 0x4000) && (q[n] & 0x3FFF) == item) {
                        if ((tbl[q[n] & 0x3FFF].w0 & 0x30) == 0x10) {
                            c = func_800DCA94_h3CC0(a, n);
                            if (c >= cnt) {
                                c -= cnt;
                                cnt = 0;
                            } else {
                                cnt -= c;
                                c = 0;
                            }
                            func_800DCADC_h3CC0(a, n, c);
                        } else {
                            c = 0;
                            cnt--;
                        }
                        if (c <= 0) {
                            q[n] &= 0xC000;
                        }
                    }
                    n++;
                }
            }
        }
    }
}

extern s32 D_801DFFBC_hm3E6C asm("D_801DFFBC"); extern s32 D_801DFFD8_hm3E6C[] asm("D_801DFFD8");
s32 func_801D3B2C_hm3E6C(void) asm("func_801D3B2C"); s32 func_801D391C_hm3E6C(s32, s32, s32) asm("func_801D391C"); void func_801D3CC0_hm3E6C(s32, s32, s32, s32) asm("func_801D3CC0");
void func_801D3E6C(void) { s32 i; s32 d; for (i = 0; i < 0x2C; i++) { d = func_801D391C_hm3E6C(i, func_801D3B2C_hm3E6C(), D_801DFFBC_hm3E6C) - D_801DFFD8_hm3E6C[i]; func_801D3CC0_hm3E6C(i, func_801D3B2C_hm3E6C(), D_801DFFBC_hm3E6C, d); } }

extern s16 D_801DFFC4_hm3EFC asm("D_801DFFC4");
void func_801D3EFC(s16 *a0, s16 *a1) { s32 i; s32 m; D_801DFFC4_hm3EFC = 0; m = -1; for (i = 0xBF; i >= 0; i--) a1[i] = m; for (i = 0; i < 0x20; i++) { if (*a0 == 0) break; *a1++ = *a0; D_801DFFC4_hm3EFC++; a0++; } if (D_801DFFC4_hm3EFC < 0xB) D_801DFFC4_hm3EFC = 0xB; }

typedef struct { u16 h30[8]; u16 h40[0x5E]; } Eq_h3F80;
typedef struct { u8 p[10]; u8 bA; u8 p1[5]; } It_h3F80;
typedef struct { s32 w0; u8 p[40]; } Wp_h3F80;
typedef struct { u8 p[0x2B98]; u16 h2B98[0xC0]; } Gs_h3F80;
extern s16 D_801DFFC4_h3F80 asm("D_801DFFC4");
extern It_h3F80 *D_801DFFC0_h3F80 asm("D_801DFFC0");
extern Wp_h3F80 *D_801DFFBC_h3F80 asm("D_801DFFBC");
extern Gs_h3F80 D_8006EBC8_h3F80 asm("D_8006EBC8");
extern Eq_h3F80 D_8006EBF8_h3F80[] asm("D_8006EBF8");
extern s32 func_800DCA30_h3F80(s32) asm("func_800DCA30");
s32 func_801D3F80(s16 *o) {
    s32 i, j, b, n, q;
    s32 k, m;
    u16 v;

    D_801DFFC4_h3F80 = 0;
    for (m = -1, i = 0xBF; i >= 0; i--) {
        o[i] = m;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_h3F80.h2B98[i] != 0) {
            k = D_8006EBC8_h3F80.h2B98[i];
            if (!(D_801DFFC0_h3F80[k].bA & 0x20)) {
                o[D_801DFFC4_h3F80] = k;
                D_801DFFC4_h3F80++;
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        n = 0;
        if (func_800DCA30_h3F80(i)) {
            u16 *a = D_8006EBF8_h3F80[i].h30;
            u16 *h = D_8006EBF8_h3F80[i].h40;
            for (j = 0; j < 8; j++) {
                for (b = 0; b < 11; b++) {
                    if ((a[j] >> b) & 1) {
                        v = h[n];
                        if (!(v & 0x4000)) {
                            k = v & 0x3FFF;
                            if (!(D_801DFFC0_h3F80[k].bA & 0x20) && !(D_801DFFBC_h3F80[k].w0 & 0x200) && k != 0) {
                                for (q = 0; q < D_801DFFC4_h3F80; q++) {
                                    if (o[q] == k) {
                                        break;
                                    }
                                }
                                if (q >= D_801DFFC4_h3F80) {
                                    o[D_801DFFC4_h3F80] = k;
 D_801DFFC4_h3F80++;
                                }
                            }
                        }
                        n++;
                    }
                }
            }
        }
    }
    if (D_801DFFC4_h3F80 < 11) {
        D_801DFFC4_h3F80 = 11;
    }
}

typedef struct { char c[3]; } C3_h4200;
typedef struct { s32 w[3]; } Buf_h4200;
extern u8 *D_8007EE0C_h4200 asm("D_8007EE0C");
extern s32 D_801DFE30_h4200 asm("D_801DFE30");
void func_80029684_h4200(char *, char *, s32) asm("func_80029684");
void func_801DDCC8_h4200(s32, s32, char *, u8 *) asm("func_801DDCC8");
void func_801DDEA4_h4200(s32, s32, s32, s32, u8 *, s32, s32) asm("func_801DDEA4");
/* Draw a number of up to nine digits with thousands separators, then the currency label. */
void func_801D4200(s32 x, s32 y, s32 n) {
    char s0[8], s1[8], s2[8];
    Buf_h4200 u = {0x20202020, 0x20202020, 0x202020};
    s32 lo, mid, hi;
    s32 unused[2];

    lo = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    hi = n % 1000;
    if (mid == 0 && hi == 0) {
        func_80029684_h4200(s0, "%3d", lo);
    } else {
        func_80029684_h4200(s0, "%03d", lo);
    }
    if (hi == 0) {
        func_80029684_h4200(s1, "%3d", mid);
    } else {
        func_80029684_h4200(s1, "%03d", mid);
    }
    func_80029684_h4200(s2, "%3d", hi);
    ((char *)&u)[8] = s0[0]; ((char *)&u)[8+1] = s0[1]; ((char *)&u)[8+2] = s0[2];
    if (mid > 0 || hi > 0) {
        ((char *)&u)[7] = ',';
        ((char *)&u)[4] = s1[0]; ((char *)&u)[4+1] = s1[1]; ((char *)&u)[4+2] = s1[2];
    }
    if (hi > 0) {
        ((char *)&u)[3] = ',';
        ((char *)&u)[0] = s2[0]; ((char *)&u)[0+1] = s2[1]; ((char *)&u)[0+2] = s2[2];
    }
    func_801DDCC8_h4200(x, y, ((char *)&u), D_8007EE0C_h4200 + 0x10);
    func_801DDEA4_h4200(x + 0x58, y, D_801DFE30_h4200, 0x21, D_8007EE0C_h4200 + 0x10, 0, 0x808080);
}

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF448);

typedef struct { s32 w0; u8 b4, b5, b6; u8 p[0xB]; u8 b12; u8 p1[0x19]; } Wp_h4408;
extern s32 D_801DFE30_h4408 asm("D_801DFE30");
extern s32 D_8007EE0C_h4408 asm("D_8007EE0C");
extern s32 D_800E6968_h4408 asm("D_800E6968");
extern s32 D_801DFFCC_h4408 asm("D_801DFFCC");
extern s32 D_801DFFC8_h4408 asm("D_801DFFC8");
extern s32 D_801DFE90_h4408 asm("D_801DFE90");
extern Wp_h4408 *D_801DFFBC_h4408 asm("D_801DFFBC");
extern char D_801DF448_h4408[] asm("D_801DF448");
extern void func_801DDEA4_h4408(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern char *func_801DDE90_h4408(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h4408(char *, s32, s32, s32) asm("func_801DCEB8");
extern s32 func_801D3B2C_h4408(void) asm("func_801D3B2C");
extern void func_80029684_h4408(char *, char *, s32) asm("func_80029684");
extern void func_801DDCC8_h4408(s32, s32, char *, s32) asm("func_801DDCC8");
extern char *func_801DDE48_h4408(s32, s32) asm("func_801DDE48");
extern void func_801DCA78_h4408(char *, s32, s32, s32) asm("func_801DCA78");
extern s32 func_801DCC60_h4408(char *) asm("func_801DCC60");
extern void func_801DDCF0_h4408(s32, s32, char *, s32, s32) asm("func_801DDCF0");
void func_801D4408(void) {
    char a[8], b[8];
    s32 id, i, k, x, y;
    char *s;

    func_801DDEA4_h4408(0x126, 0x46, D_801DFE30_h4408, 0x85, D_8007EE0C_h4408 + 0x14, 0, 0x808080);
    func_801DCEB8_h4408(func_801DDE90_h4408(D_800E6968_h4408, 0x95), 0x12E, 0x9E, 0x808080);
    y = 0x4E;
    x = 0x12A;
    func_801DCEB8_h4408(func_801DDE90_h4408(D_800E6968_h4408, 0x96), 0x12E, 0xB0, 0x808080);
    func_801D3B2C_h4408();
    func_80029684_h4408(a, D_801DF448_h4408, D_801DFFCC_h4408);
    func_801DDCC8_h4408(0x1A2, 0xA0, a, D_8007EE0C_h4408 + 0x14);
    func_80029684_h4408(a, D_801DF448_h4408, D_801DFFC8_h4408);
    func_801DDCC8_h4408(0x1A2, 0xB2, a, D_8007EE0C_h4408 + 0x14);
    id = func_801D3B2C_h4408();
    if (id > 0) {
        func_801DCA78_h4408(func_801DDE48_h4408(2, id * 3 + 1), x, 0x72, 0x808080);
        func_801DCA78_h4408(func_801DDE48_h4408(2, id * 3 + 2), x, 0x84, 0x808080);
        if (D_801DFFBC_h4408[id].w0 < 0) {
            s32 f = D_801DFFBC_h4408[id].b5;
            for (i = 2; i < 8; i++) {
                if ((f >> i) & 1) {
                    k = i - 2;
                }
            }
            if ((f & 0xFC) == 0xFC) {
                k = 7;
            }
            func_801DCEB8_h4408(func_801DDE90_h4408(D_800E6968_h4408, 0xA4), x, y + 0x12, 0x808080);
            func_801DCEB8_h4408(func_801DDE90_h4408(D_800E6968_h4408, k + 0xA5), x + func_801DCC60_h4408(func_801DDE90_h4408(D_800E6968_h4408, 0xA4)), y + 0x12, 0x808080);
        } else if (D_801DFFBC_h4408[id].w0 & 0x10) {
            func_801DCEB8_h4408(func_801DDE90_h4408(D_800E6968_h4408, 0xA3), 0x12A, 0x60, 0x808080);
        }
        func_801DCEB8_h4408("Lv", x, y, 0x808080);
        func_80029684_h4408(b, "%1d", D_801DFFBC_h4408[id].b6);
        func_801DDCF0_h4408(x + 0x20, y, b, D_8007EE0C_h4408 + 0x14, 0x808080);
        func_801DDEA4_h4408(x + 0x34, y - 2, D_801DFE90_h4408, 1, D_8007EE0C_h4408 + 0x14, 0, 0x808080);
        func_801DDEA4_h4408(x + 0x34, y + 4, D_801DFE90_h4408, 2, D_8007EE0C_h4408 + 0x14, 0, 0x808080);
        func_80029684_h4408(b, "%1d", D_801DFFBC_h4408[id].b12 & 0xF);
        func_801DDCF0_h4408(x + 0x3C, y, b, D_8007EE0C_h4408 + 0x14, 0x808080);
        x = 0x17A;
        if (D_801DFFBC_h4408[id].b4 & 4) {
            s = func_801DDE90_h4408(D_800E6968_h4408, 0xA1);
        } else if ((D_801DFFBC_h4408[id].b4 & 0xC0) == 0xC0) {
            if (D_801DFFBC_h4408[id].b4 & 0x10) {
                s = func_801DDE90_h4408(D_800E6968_h4408, 0x9F);
            } else {
                s = func_801DDE90_h4408(D_800E6968_h4408, 0xA0);
            }
        } else if (D_801DFFBC_h4408[id].b4 & 0x80) {
            if (D_801DFFBC_h4408[id].b4 & 0x10) {
                s = func_801DDE90_h4408(D_800E6968_h4408, 0x9B);
            } else {
                s = func_801DDE90_h4408(D_800E6968_h4408, 0x9D);
            }
        } else if (D_801DFFBC_h4408[id].b4 & 0x10) {
            s = func_801DDE90_h4408(D_800E6968_h4408, 0x9C);
        } else {
            s = func_801DDE90_h4408(D_800E6968_h4408, 0x9E);
        }
        func_801DCEB8_h4408(s, x, y, 0x808080);
    }
}

typedef struct { u8 p[8]; s16 h8; u8 p1[6]; } Ei_h4884;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } Es_h4884;
extern s32 func_801D4884_h4884(s32, s32) asm("func_801D4884");
extern s32 D_801DFE30_h4884[8] asm("D_801DFE30");
extern s32 D_8007EE0C_h4884 asm("D_8007EE0C");
extern void func_801DDEA4_h4884(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern void func_801D4408_h4884(void) asm("func_801D4408");
extern s32 D_801DFEAC_h4884 asm("D_801DFEAC");
extern s16 D_801DFFC4_h4884 asm("D_801DFFC4");
extern void func_800DDE50_h4884(s32, s32, s32, s32, s32) asm("func_800DDE50");
extern s32 D_801E0088_h4884 asm("D_801E0088");
extern s32 func_801D3B70_h4884(s32) asm("func_801D3B70");
extern s32 func_801DDE48_h4884(s32, s32) asm("func_801DDE48");
extern s32 func_801DC714_h4884(s32) asm("func_801DC714");
extern void func_801DCA78_h4884(s32, s32, s32, s32) asm("func_801DCA78");
extern Ei_h4884 *D_801DFFC0_h4884 asm("D_801DFFC0");
extern Es_h4884 *D_801DFFBC_h4884 asm("D_801DFFBC");
extern void func_80029684_h4884(char *, char *, s32) asm("func_80029684");
extern void func_801DDB38_h4884(s32, s32, char *, s32) asm("func_801DDB38");
extern s32 D_801DFEA8_h4884 asm("D_801DFEA8");
extern void func_800DC63C_h4884(void) asm("func_800DC63C");
extern s32 func_800DC738_h4884(u8 *) asm("func_800DC738");
s32 func_801D4884_h4884(s32 sel, s32 md) {
    s32 pad[2];
    char s[0x28];
    u8 w[0x70];
    s32 x = 0x14, y = 0x20;
    s32 i, j, k, c, n, q, x2, y2, z, m;

    func_801DDEA4_h4884(x, y, D_801DFE30_h4884[0], 0x84, D_8007EE0C_h4884 + 0x14, 0, 0x808080);
    func_801D4408_h4884();
    if (D_801DFEAC_h4884 + 0xB < D_801DFFC4_h4884) func_800DDE50_h4884(0x11D, 0x133, 0, 1, D_801DFE30_h4884[7]);
    if (D_801DFEAC_h4884 > 0) func_800DDE50_h4884(0x11D, 0x32, 1, 0, D_801DFE30_h4884[7]);
    if (D_801E0088_h4884 == 0) {
        for (i = 0; i < 0xB; i++) {
            x2 = x + 0x30;
            y2 = y + i * 0x18 + 0x14;
            k = 0;
            c = 0x909090;
            if (D_801DFEAC_h4884 + i >= D_801DFFC4_h4884) break;
            if (i == sel) c = 0x7A6AA5;
            n = func_801D3B70_h4884(D_801DFEAC_h4884 + i);
            if (n > 0) {
                q = func_801DDE48_h4884(4, n);
                func_801DCA78_h4884(q, x2 + (0x80 - func_801DC714_h4884(func_801DDE48_h4884(4, n))) / 2, y2, c);
                if (md == 0) func_80029684_h4884(s, "%5d", D_801DFFC0_h4884[n].h8);
                else func_80029684_h4884(s, "%5d", D_801DFFC0_h4884[n].h8 / 4);
                func_801DDB38_h4884(x2 + 0x98, y2, s, D_8007EE0C_h4884 + 0x14);
                m = D_801DFFBC_h4884[n].b5;
                for (j = 2; j < 8; j++) {
                    if ((m >> j) & 1) k = j - 2;
                }
                z = i * 0x18 + 0xF;
                func_801DDEA4_h4884(x + 0x16, y + z, D_801DFE30_h4884[k + 1], 3, D_8007EE0C_h4884 + 0x14, 0, 0x707070);
            }
        }
    }
    if (D_801DFEA8_h4884 < 0xB) {
        func_800DC63C_h4884();
        func_800DC63C_h4884();
        w[0] = 0;
        if (func_800DC738_h4884(w) == 0) D_801DFEA8_h4884 = 0xB;
        else D_801DFEA8_h4884++;
    } else if (D_801DFEA8_h4884 < 0xF) D_801DFEA8_h4884++;
}

/* near-twin of func_801D9884 (0 immediates changed) */
s32 func_801DDEA4_801D9884_b733(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9884_b733 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9884_b733 asm("D_801DFE90");
/* Draws glyph 10 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D4BEC(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9884_b733(x, y, D_801DFE90_801D9884_b733, 10, D_8007EE0C_801D9884_b733 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9884_b733(x + 8, y, D_801DFE90_801D9884_b733, tens + 11, D_8007EE0C_801D9884_b733 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9884_b733(x + 0x10, y, D_801DFE90_801D9884_b733, ones + 11, D_8007EE0C_801D9884_b733 + 0x14, 0, arg3);
}

typedef struct { u16 h0, h2, h4, h6; } Pw_h4CF0;
typedef struct { u8 p[0x2DE0]; s32 w2DE0; } Sv_h4CF0;
extern s32 func_801D3B2C_h4CF0(void) asm("func_801D3B2C");
extern s32 func_801D3AEC_h4CF0(s32) asm("func_801D3AEC");
extern s32 func_801D3A78_h4CF0(s32, s32) asm("func_801D3A78");
extern s32 func_801D3B9C_h4CF0(s32) asm("func_801D3B9C");
extern void func_801D4884_h4CF0(s32, s32) asm("func_801D4884");
extern void func_801D4200_h4CF0(s32, s32, s32) asm("func_801D4200");
extern void func_800DD6F0_h4CF0(s32) asm("func_800DD6F0");
extern s32 func_801DDE90_h4CF0(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h4CF0(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DDF5C_h4CF0(s32, s32, s32, s32) asm("func_801DDF5C");
extern void func_801DDEA4_h4CF0(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_80029684_h4CF0(u8 *, u8 *, ...) asm("func_80029684");
extern void func_801DDB38_h4CF0(s32, s32, u8 *, s32) asm("func_801DDB38");
extern void func_801DF3C4_h4CF0(s32) asm("func_801DF3C4");
extern void func_800DC5B0_h4CF0(void) asm("func_800DC5B0");
extern void func_800DC4FC_h4CF0(void) asm("func_800DC4FC");
extern s32 D_801DFEA4_h4CF0 asm("D_801DFEA4");
extern s32 D_801DFEA8_h4CF0 asm("D_801DFEA8");
extern s32 D_801DFEAC_h4CF0 asm("D_801DFEAC");
extern s32 D_801DFD1C_h4CF0 asm("D_801DFD1C");
extern s32 D_801DFD20_h4CF0 asm("D_801DFD20");
extern s32 D_801DFD24_h4CF0 asm("D_801DFD24");
extern s32 D_801DFD28_h4CF0 asm("D_801DFD28");
extern s32 D_801DFD34_h4CF0 asm("D_801DFD34");
extern s32 D_801DFFC8_h4CF0 asm("D_801DFFC8");
extern s32 D_801DFFCC_h4CF0 asm("D_801DFFCC");
extern s32 D_801DFFBC_h4CF0 asm("D_801DFFBC");
extern s16 D_801DFFC4_h4CF0 asm("D_801DFFC4");
extern s32 D_801DFE30_h4CF0 asm("D_801DFE30");
extern s32 D_800719A8_h4CF0 asm("D_800719A8");
extern s32 D_800E6968_h4CF0 asm("D_800E6968");
extern s32 D_8007EE0C_h4CF0 asm("D_8007EE0C");
extern u16 D_8007E9EE_h4CF0 asm("D_8007E9EE");
extern u16 D_8007E9EA_h4CF0 asm("D_8007E9EA");
extern Pw_h4CF0 D_8007E9E8_h4CF0 asm("D_8007E9E8");
extern Sv_h4CF0 D_8006EBC8_h4CF0 asm("D_8006EBC8");
extern u8 D_801DF458_h4CF0[] asm("D_801DF458");
/* Run the shop's buy screen for one frame: pick an item, then how many. */
void func_801D4CF0(void) {
    u8 buf[8];

    switch (D_801DFEA4_h4CF0) {
    case 0:
        func_801DDF5C_h4CF0(0x14, D_801DFD28_h4CF0 * 24 + 0x34, 1, D_8007EE0C_h4CF0 + 0x10);
        func_801DCEB8_h4CF0(func_801DDE90_h4CF0(D_800E6968_h4CF0, 1), D_801DFD20_h4CF0, D_801DFD24_h4CF0, 0x808080);
        if ((D_8007E9EE_h4CF0 & 0x1000) && D_801DFEA8_h4CF0 >= 11 && D_801DFEAC_h4CF0 + D_801DFD28_h4CF0 > 0) {
            func_801DF3C4_h4CF0(1);
            D_801DFEA8_h4CF0 = 11;
            D_801DFD28_h4CF0--;
            if (D_801DFD28_h4CF0 < 0) {
                D_801DFEAC_h4CF0--;
                if (D_801DFEAC_h4CF0 >= 0) {
                    D_801DFEA8_h4CF0 = 0;
                    func_800DC5B0_h4CF0();
                } else {
                    D_801DFEAC_h4CF0 = 0;
                }
                D_801DFD28_h4CF0 = 0;
            }
            D_801DFFC8_h4CF0 = func_801D3AEC_h4CF0(func_801D3B2C_h4CF0());
            D_801DFFCC_h4CF0 = func_801D3A78_h4CF0(func_801D3B2C_h4CF0(), D_801DFFBC_h4CF0);
        }
        if ((D_8007E9EE_h4CF0 & 0x4000) && D_801DFEA8_h4CF0 >= 11 && D_801DFEAC_h4CF0 + D_801DFD28_h4CF0 < D_801DFFC4_h4CF0 - 1) {
            D_801DFD28_h4CF0++;
            if (func_801D3B2C_h4CF0()) {
                func_801DF3C4_h4CF0(1);
                D_801DFEA8_h4CF0 = 11;
            }
            if (D_801DFD28_h4CF0 >= 11) {
                D_801DFEAC_h4CF0++;
                if (D_801DFEAC_h4CF0 <= D_801DFFC4_h4CF0 - 11) {
                    D_801DFEA8_h4CF0 = 0;
                    func_800DC4FC_h4CF0();
                } else {
                    D_801DFEAC_h4CF0 = D_801DFFC4_h4CF0 - 11;
                }
                D_801DFD28_h4CF0 = 10;
            } else if (func_801D3B2C_h4CF0() == 0) {
                D_801DFD28_h4CF0--;
            }
            D_801DFFC8_h4CF0 = func_801D3AEC_h4CF0(func_801D3B2C_h4CF0());
            D_801DFFCC_h4CF0 = func_801D3A78_h4CF0(func_801D3B2C_h4CF0(), D_801DFFBC_h4CF0);
        }
        if ((D_8007E9EA_h4CF0 & 0x20) && D_801DFEA8_h4CF0 >= 13) {
            if (func_801D3B9C_h4CF0(1) > D_800719A8_h4CF0) {
                func_801DF3C4_h4CF0(0x18);
            } else {
                func_801DF3C4_h4CF0(8);
                D_801DFEA4_h4CF0++;
            }
        }
        if ((D_8007E9EA_h4CF0 & 0x40) && D_801DFEA8_h4CF0 >= 13) {
            func_801DF3C4_h4CF0(6);
            D_801DFD1C_h4CF0 = 0;
            D_801DFEA4_h4CF0 = 0;
        }
        func_801D4884_h4CF0(D_801DFD28_h4CF0, 0);
        break;
    case 1:
        func_801D4884_h4CF0(D_801DFD28_h4CF0, 0);
        func_801DDF5C_h4CF0(0x14, D_801DFD28_h4CF0 * 24 + 0x34, 0, D_8007EE0C_h4CF0 + 0x10);
        func_801DDEA4_h4CF0(0x156, 0xC8, D_801DFE30_h4CF0, 0x86, D_8007EE0C_h4CF0 + 0x14, 0, 0x808080);
        func_801DCEB8_h4CF0(func_801DDE90_h4CF0(D_800E6968_h4CF0, 0x9A), 0x15E, 0xD4, 0x808080);
        func_801DCEB8_h4CF0(func_801DDE90_h4CF0(D_800E6968_h4CF0, 0x97), 0x15E, 0xE8, 0x808080);
        func_80029684_h4CF0(buf, D_801DF458_h4CF0, D_801DFD34_h4CF0);
        func_801DDB38_h4CF0(0x19E, 0xD6, buf, D_8007EE0C_h4CF0 + 0x14);
        func_801D4200_h4CF0(0x16E, 0xED, func_801D3B9C_h4CF0(D_801DFD34_h4CF0));
        func_801DCEB8_h4CF0(func_801DDE90_h4CF0(D_800E6968_h4CF0, 3), D_801DFD20_h4CF0, D_801DFD24_h4CF0, 0x808080);
        if (D_8007E9EA_h4CF0 & 0x20) {
            D_8006EBC8_h4CF0.w2DE0 -= func_801D3B9C_h4CF0(D_801DFD34_h4CF0);
            while (--D_801DFD34_h4CF0 != -1) {
                func_800DD6F0_h4CF0(func_801D3B2C_h4CF0());
            }
            D_801DFEA4_h4CF0 = 0;
            D_801DFFC8_h4CF0 = func_801D3AEC_h4CF0(func_801D3B2C_h4CF0());
            D_801DFFCC_h4CF0 = func_801D3A78_h4CF0(func_801D3B2C_h4CF0(), D_801DFFBC_h4CF0);
            func_801DF3C4_h4CF0(5);
        }
        if (D_8007E9E8_h4CF0.h2 & 0x40) {
            D_801DFEA4_h4CF0 = 0;
            D_801DFFC8_h4CF0 = func_801D3AEC_h4CF0(func_801D3B2C_h4CF0());
            D_801DFFCC_h4CF0 = func_801D3A78_h4CF0(func_801D3B2C_h4CF0(), D_801DFFBC_h4CF0);
            func_801DF3C4_h4CF0(6);
        }
        if (D_8007E9E8_h4CF0.h6 & 0x1000) {
            D_801DFD34_h4CF0 += 10;
            func_801DF3C4_h4CF0(1);
        }
        if (D_8007E9E8_h4CF0.h6 & 0x4000) {
            D_801DFD34_h4CF0 -= 10;
            func_801DF3C4_h4CF0(1);
        }
        if (D_8007E9E8_h4CF0.h6 & 0x8000) {
            D_801DFD34_h4CF0 -= 1;
            func_801DF3C4_h4CF0(1);
        }
        if (D_8007E9E8_h4CF0.h6 & 0x2000) {
            D_801DFD34_h4CF0 += 1;
            func_801DF3C4_h4CF0(1);
        }
        if (D_801DFD34_h4CF0 <= 0) {
            D_801DFD34_h4CF0 = 1;
        }
        if (func_801D3AEC_h4CF0(func_801D3B2C_h4CF0()) + D_801DFD34_h4CF0 >= 100) {
            D_801DFD34_h4CF0 = 99 - func_801D3AEC_h4CF0(func_801D3B2C_h4CF0());
        }
        while (D_8006EBC8_h4CF0.w2DE0 < func_801D3B9C_h4CF0(D_801DFD34_h4CF0)) {
            D_801DFD34_h4CF0--;
        }
        break;
    }
}

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF458);

typedef struct { u16 h0, h2, h4, h6; } Pw_h53DC;
typedef struct { u8 b0, b1; u8 p[0x2DDE]; s32 w2DE0; s32 w2DE4; u8 nm[44][16]; } Sv_h53DC;
extern s32 func_801D3B2C_h53DC(void) asm("func_801D3B2C");
extern s32 func_801D3AEC_h53DC(s32) asm("func_801D3AEC");
extern s32 func_801D3A78_h53DC(s32, s32) asm("func_801D3A78");
extern s32 func_801D3B9C_h53DC(s32) asm("func_801D3B9C");
extern s32 func_801DDE90_h53DC(s32, s32) asm("func_801DDE90");
extern s32 func_800DCA30_h53DC(s32) asm("func_800DCA30");
extern void func_801D4884_h53DC(s32, s32) asm("func_801D4884");
extern void func_801D4200_h53DC(s32, s32, s32) asm("func_801D4200");
extern void func_800DD68C_h53DC(s32) asm("func_800DD68C");
extern void func_801DDF5C_h53DC(s32, s32, s32, s32) asm("func_801DDF5C");
extern void func_801DDEA4_h53DC(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern void func_801DDB38_h53DC(s32, s32, u8 *, s32) asm("func_801DDB38");
extern void func_801DF3C4_h53DC(s32) asm("func_801DF3C4");
extern void func_800DC5B0_h53DC(void) asm("func_800DC5B0");
extern void func_800DC4FC_h53DC(void) asm("func_800DC4FC");
extern void func_801DCEB8_h53DC(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DCA78_h53DC(u8 *, s32, s32, s32) asm("func_801DCA78");
extern void func_801D3F80_h53DC(s32) asm("func_801D3F80");
extern void func_800DC498_h53DC(s32, s32) asm("func_800DC498");
extern void func_800DC624_h53DC(void) asm("func_800DC624");
extern void func_801D3BE0_h53DC(s32, s32) asm("func_801D3BE0");
extern void func_801D3C4C_h53DC(void) asm("func_801D3C4C");
extern void func_801D4408_h53DC(void) asm("func_801D4408");
extern void func_801D4BEC_h53DC(s32, s32, s32, s32) asm("func_801D4BEC");
extern void func_801D3E6C_h53DC(void) asm("func_801D3E6C");
extern s32 func_80029684_h53DC(u8 *, u8 *, ...) asm("func_80029684");
extern s32 D_801DFEA4_h53DC asm("D_801DFEA4");
extern s32 D_801DFEA8_h53DC asm("D_801DFEA8");
extern s32 D_801DFEAC_h53DC asm("D_801DFEAC");
extern s32 D_801DFD1C_h53DC asm("D_801DFD1C");
extern s32 D_801DFD20_h53DC asm("D_801DFD20");
extern s32 D_801DFD24_h53DC asm("D_801DFD24");
extern s32 D_801DFD28_h53DC asm("D_801DFD28");
extern s32 D_801DFD2C_h53DC asm("D_801DFD2C");
extern s32 D_801DFD30_h53DC asm("D_801DFD30");
extern s32 D_801DFD38_h53DC asm("D_801DFD38");
extern s32 D_801DFD3C_h53DC asm("D_801DFD3C");
extern s32 D_801DFD40_h53DC asm("D_801DFD40");
extern s32 D_801DFFC8_h53DC asm("D_801DFFC8");
extern s32 D_801DFFCC_h53DC asm("D_801DFFCC");
extern s32 D_801DFFBC_h53DC asm("D_801DFFBC");
extern s32 D_801DFFB8_h53DC asm("D_801DFFB8");
extern s32 D_801DFE30_h53DC asm("D_801DFE30");
extern s32 D_800E6968_h53DC asm("D_800E6968");
extern s32 D_8007EE0C_h53DC asm("D_8007EE0C");
extern s16 D_801DFFC4_h53DC asm("D_801DFFC4");
extern s32 D_801DFFD8_h53DC[] asm("D_801DFFD8");
extern u16 D_8007E9EE_h53DC asm("D_8007E9EE");
extern u16 D_8007E9EA_h53DC asm("D_8007E9EA");
extern Pw_h53DC D_8007E9E8_h53DC asm("D_8007E9E8");
extern Sv_h53DC D_8006EBC8_h53DC asm("D_8006EBC8");
extern u8 D_801DF448_h53DC[] asm("D_801DF448");
extern u8 D_801DF458_h53DC[] asm("D_801DF458");
void func_801D53DC(void) {
    u8 buf[8];
    u8 buf2[8];
    s32 i, x, y, col;
    s32 x0 = 0x14;
    s32 y0 = 0x10;
    s32 x1 = 0xC8;
    s32 y1 = 0x188;
    s32 x2 = 0x156;
    s32 y2 = 0xC8;

    switch (D_801DFEA4_h53DC) {
    case 0:
        func_801DDF5C_h53DC(0x14, D_801DFD28_h53DC * 24 + 0x34, 1, D_8007EE0C_h53DC + 0x10);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 2), D_801DFD20_h53DC, D_801DFD24_h53DC, 0x808080);
        if ((D_8007E9EE_h53DC & 0x1000) && D_801DFEA8_h53DC >= 11 && D_801DFEAC_h53DC + D_801DFD28_h53DC > 0) {
            D_801DFD28_h53DC--;
            D_801DFEA8_h53DC = 11;
            if (D_801DFD28_h53DC < 0) {
                D_801DFEAC_h53DC--;
                if (D_801DFEAC_h53DC >= 0) {
                    D_801DFEA8_h53DC = 0;
                    func_800DC5B0_h53DC();
                } else {
                    D_801DFEAC_h53DC = 0;
                }
                D_801DFD28_h53DC = 0;
            }
            D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC());
            D_801DFFCC_h53DC = func_801D3A78_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC);
            func_801DF3C4_h53DC(1);
        }
        if ((D_8007E9EE_h53DC & 0x4000) && D_801DFEA8_h53DC >= 11) {
            D_801DFD28_h53DC++;
            if (func_801D3B2C_h53DC()) {
                func_801DF3C4_h53DC(1);
                D_801DFEA8_h53DC = 11;
            }
            if (D_801DFD28_h53DC >= 11) {
                D_801DFEAC_h53DC++;
                if (D_801DFEAC_h53DC <= D_801DFFC4_h53DC - 11) {
                    D_801DFEA8_h53DC = 0;
                    func_800DC4FC_h53DC();
                } else {
                    D_801DFEAC_h53DC = D_801DFFC4_h53DC - 11;
                }
                D_801DFD28_h53DC = 10;
            } else if (func_801D3B2C_h53DC() == 0) {
                D_801DFD28_h53DC--;
            }
            D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC());
            D_801DFFCC_h53DC = func_801D3A78_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC);
        }
        if ((D_8007E9EA_h53DC & 0x20) && D_801DFEA8_h53DC >= 13) {
            D_801DFD3C_h53DC = 0;
            D_801DFD38_h53DC = 0;
            D_801DFEA4_h53DC++;
            func_801DF3C4_h53DC(8);
        }
        if ((D_8007E9EA_h53DC & 0x40) && D_801DFEA8_h53DC >= 13) {
            D_801DFD1C_h53DC = 0;
            func_801DF3C4_h53DC(6);
            D_801DFEA4_h53DC = 0;
        }
        func_801D4884_h53DC(D_801DFD28_h53DC, 1);
        break;
    case 1:
        D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC()) - D_801DFD38_h53DC;
        func_801D4884_h53DC(D_801DFD28_h53DC, 1);
        func_801DDF5C_h53DC(0x14, D_801DFD28_h53DC * 24 + 0x34, 0, D_8007EE0C_h53DC + 0x10);
        func_801DDEA4_h53DC(0x156, 0xC8, D_801DFE30_h53DC, 0x86, D_8007EE0C_h53DC + 0x14, 0, 0x808080);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 0x9A), 0x15E, 0xD4, 0x808080);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 0x97), 0x15E, 0xE8, 0x808080);
        func_80029684_h53DC(buf, D_801DF458_h53DC, D_801DFD38_h53DC);
        func_801DDB38_h53DC(0x19E, 0xD6, buf, D_8007EE0C_h53DC + 0x14);
        func_801D4200_h53DC(0x16E, 0xED, func_801D3B9C_h53DC(D_801DFD38_h53DC) / 4);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 4), D_801DFD20_h53DC, D_801DFD24_h53DC, 0x808080);
        if (D_8007E9EA_h53DC & 0x20) {
            D_8006EBC8_h53DC.w2DE0 += func_801D3B9C_h53DC(D_801DFD38_h53DC) / 4;
            while (--D_801DFD38_h53DC != -1) {
                func_800DD68C_h53DC(func_801D3B2C_h53DC());
            }
            func_801D3F80_h53DC(D_801DFFB8_h53DC);
            func_800DC498_h53DC(0x20, 0xB);
            func_800DC624_h53DC();
            D_801DFEA8_h53DC = 0;
            D_801DFEAC_h53DC = 0;
            D_801DFD28_h53DC = 0;
            D_801DFD38_h53DC = 0;
            D_801DFEA4_h53DC = 0;
            D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC());
            D_801DFFCC_h53DC = func_801D3A78_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC);
            func_801DF3C4_h53DC(5);
        }
        if (D_8007E9E8_h53DC.h2 & 0x40) {
            D_801DFEA4_h53DC = 0;
            D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC());
            D_801DFFCC_h53DC = func_801D3A78_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC);
            func_801DF3C4_h53DC(6);
        }
        if (D_8007E9E8_h53DC.h6 & 0x1000) {
            D_801DFD38_h53DC += 10;
            func_801DF3C4_h53DC(1);
        }
        if (D_8007E9E8_h53DC.h6 & 0x4000) {
            D_801DFD38_h53DC -= 10;
            func_801DF3C4_h53DC(1);
        }
        if (D_8007E9E8_h53DC.h6 & 0x8000) {
            D_801DFD38_h53DC -= 1;
            func_801DF3C4_h53DC(1);
        }
        if (D_8007E9E8_h53DC.h6 & 0x2000) {
            D_801DFD38_h53DC += 1;
            func_801DF3C4_h53DC(1);
        }
        if (D_801DFD38_h53DC <= 0) {
            D_801DFD38_h53DC = 1;
        }
        if (func_801D3AEC_h53DC(func_801D3B2C_h53DC()) < D_801DFD38_h53DC) {
            D_801DFD38_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC());
            if (func_801D3A78_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC) > 0) {
                func_801D3BE0_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC);
                D_801DFD3C_h53DC = 0;
                D_801DFD40_h53DC = 0;
                D_801DFD30_h53DC = 0;
                D_801DFD2C_h53DC = 0;
                D_801DFEA4_h53DC++;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC()) - D_801DFD38_h53DC;
        func_801D3C4C_h53DC();
        func_801D4408_h53DC();
        func_801DDEA4_h53DC(x0, y0, D_801DFE30_h53DC, 0x87, D_8007EE0C_h53DC + 0x14, 0, 0x808080);
        func_801DDEA4_h53DC(x1, y1, D_801DFE30_h53DC, 0x8C, D_8007EE0C_h53DC + 0x14, 0, 0x808080);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 0x98), x1 + 0x18, y1 + 0xC, 0x808080);
        func_801DDEA4_h53DC(x2, y2, D_801DFE30_h53DC, 0x86, D_8007EE0C_h53DC + 0x14, 0, 0x808080);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 0x9A), x2 + 8, y2 + 0xC, 0x808080);
        func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 0x97), x2 + 8, y2 + 0x20, 0x808080);
        func_80029684_h53DC(buf2, D_801DF448_h53DC, D_801DFD38_h53DC + D_801DFD3C_h53DC);
        func_801DDB38_h53DC(x2 + 0x30, y2 + 0xE, buf2, D_8007EE0C_h53DC + 0x14);
        func_801D4200_h53DC(x2 + 0x18, y2 + 0x25, func_801D3B9C_h53DC(D_801DFD38_h53DC + D_801DFD3C_h53DC) / 4);
        for (i = 0; i < 44; i++) {
            col = 0x808080;
            if (func_800DCA30_h53DC(i)) {
                x = x0 + 0x14;
                y = y0 + i * 16 + 0xC;
                if (i >= 22) {
                    x = x0 + 0x94;
                    y = y0 + (i - 22) * 16 + 0xC;
                }
                if (D_801DFFD8_h53DC[i] != 0) {
                    col = 0x4E77;
                    func_801D4BEC_h53DC(x + 0x60, y, D_801DFFD8_h53DC[i], 0x808080);
                }
                if (i == 0 && (D_8006EBC8_h53DC.b1 & 0x10)) {
                    func_801DCEB8_h53DC((s32)"Lynx", x, y, col);
                } else {
                    func_801DCA78_h53DC(D_8006EBC8_h53DC.nm[i], x, y, col);
                }
            }
        }
        if (D_801DFEA4_h53DC == 3) {
            if (D_801DFD30_h53DC == 0) {
                if (D_801DFD2C_h53DC < 22) {
                    func_801DDF5C_h53DC(x0 - 4, y0 + D_801DFD2C_h53DC * 16 + 0xD, 1, D_8007EE0C_h53DC + 0x10);
                } else {
                    func_801DDF5C_h53DC(x0 + 0x7C, y0 + (D_801DFD2C_h53DC - 22) * 16 + 0xD, 1, D_8007EE0C_h53DC + 0x10);
                }
            } else {
                func_801DDF5C_h53DC(x1 + 2, y1 + 0xD, 1, D_8007EE0C_h53DC + 0x10);
            }
            func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 6), D_801DFD20_h53DC, D_801DFD24_h53DC, 0x808080);
            if (D_801DFD30_h53DC == 0) {
                if ((D_8007E9EE_h53DC & 0x20) && func_800DCA30_h53DC(D_801DFD2C_h53DC) && D_801DFFD8_h53DC[D_801DFD2C_h53DC] > 0) {
                    D_801DFFD8_h53DC[D_801DFD2C_h53DC]--;
                    D_801DFD3C_h53DC++;
                    func_801DF3C4_h53DC(1);
                }
                if (D_8007E9EE_h53DC & 0x1000) {
                    D_801DFD2C_h53DC--;
                    if (D_801DFD2C_h53DC < 0) D_801DFD30_h53DC = 1;
                    if (D_801DFD2C_h53DC == 21) D_801DFD30_h53DC = 1;
                    func_801DF3C4_h53DC(1);
                }
                if (D_8007E9EE_h53DC & 0x4000) {
                    D_801DFD2C_h53DC++;
                    if (D_801DFD2C_h53DC >= 44) D_801DFD30_h53DC = 1;
                    if (D_801DFD2C_h53DC == 22) D_801DFD30_h53DC = 1;
                    func_801DF3C4_h53DC(1);
                }
                if (D_8007E9EE_h53DC & 0xA000) {
                    if (D_801DFD2C_h53DC < 22) D_801DFD2C_h53DC += 22;
                    else D_801DFD2C_h53DC -= 22;
                    func_801DF3C4_h53DC(1);
                }
            } else {
                if (D_8007E9EA_h53DC & 0x20) {
                    func_801D3E6C_h53DC();
                    D_801DFD38_h53DC += D_801DFD3C_h53DC;
                    D_8006EBC8_h53DC.w2DE0 += func_801D3B9C_h53DC(D_801DFD38_h53DC) / 4;
            while (--D_801DFD38_h53DC != -1) {
                func_800DD68C_h53DC(func_801D3B2C_h53DC());
            }
            func_801D3F80_h53DC(D_801DFFB8_h53DC);
            func_800DC498_h53DC(0x20, 0xB);
            func_800DC624_h53DC();
            D_801DFEA8_h53DC = 0;
            D_801DFEAC_h53DC = 0;
            D_801DFD28_h53DC = 0;
            D_801DFD38_h53DC = 0;
            D_801DFEA4_h53DC = 0;
            func_801DF3C4_h53DC(5);
                }
                if (D_8007E9E8_h53DC.h6 & 0x1000) {
                    D_801DFD2C_h53DC = 43;
                    D_801DFD30_h53DC = 0;
                    func_801DF3C4_h53DC(1);
                }
                if (D_8007E9E8_h53DC.h6 & 0x4000) {
                    D_801DFD2C_h53DC = 0;
                    D_801DFD30_h53DC = 0;
                    func_801DF3C4_h53DC(1);
                }
            }
        } else {
            func_801DCEB8_h53DC(func_801DDE90_h53DC(D_800E6968_h53DC, 5), D_801DFD20_h53DC, D_801DFD24_h53DC, 0x808080);
            if (++D_801DFD40_h53DC > 120) {
                D_801DFEA4_h53DC++;
            }
        }
        if (D_8007E9EA_h53DC & 0x40) {
            D_801DFEA4_h53DC = 0;
            D_801DFFC8_h53DC = func_801D3AEC_h53DC(func_801D3B2C_h53DC());
            D_801DFFCC_h53DC = func_801D3A78_h53DC(func_801D3B2C_h53DC(), D_801DFFBC_h53DC);
            func_801DF3C4_h53DC(6);
        }
        break;
    }
}

extern s32 func_801D6230_h6230(void) asm("func_801D6230");
extern s32 D_801DFD1C_h6230 asm("D_801DFD1C");
extern s32 D_801DFE30_h6230 asm("D_801DFE30");
extern s32 D_8007EE0C_h6230 asm("D_8007EE0C");
extern s32 D_800E6968_h6230 asm("D_800E6968");
extern s32 D_801DFD20_h6230 asm("D_801DFD20");
extern s32 D_801DFD24_h6230 asm("D_801DFD24");
extern u16 D_8007E9EE_h6230 asm("D_8007E9EE");
extern u16 D_8007E9EA_h6230 asm("D_8007E9EA");
extern s32 D_801DFD08_h6230 asm("D_801DFD08");
extern s32 D_801DFEA0_h6230 asm("D_801DFEA0");
extern s32 D_801DFFB8_h6230 asm("D_801DFFB8");
extern s32 D_801DFEA8_h6230 asm("D_801DFEA8");
extern s32 D_801DFD28_h6230 asm("D_801DFD28");
extern s32 D_801DFEAC_h6230 asm("D_801DFEAC");
extern s32 D_801DFD34_h6230 asm("D_801DFD34");
extern s32 D_801DFD38_h6230 asm("D_801DFD38");
extern s32 D_801DFFC8_h6230 asm("D_801DFFC8");
extern s32 D_801DFFCC_h6230 asm("D_801DFFCC");
extern s32 D_801DFFBC_h6230 asm("D_801DFFBC");
extern s32 D_801DFFC0_h6230 asm("D_801DFFC0");
extern s32 D_801DFE9C_h6230 asm("D_801DFE9C");
extern s32 D_801DFEA4_h6230 asm("D_801DFEA4");
extern void func_801D4CF0_h6230(void) asm("func_801D4CF0");
extern void func_801D53DC_h6230(void) asm("func_801D53DC");
extern void func_801DDEA4_h6230(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_801DCC60_h6230(char *) asm("func_801DCC60");
extern void func_801DCEB8_h6230(char *, s32, s32, s32) asm("func_801DCEB8");
extern char *func_801DDE90_h6230(s32, s32) asm("func_801DDE90");
extern void func_801DF3C4_h6230(s32) asm("func_801DF3C4");
extern void func_801D3EFC_h6230(s32, s32) asm("func_801D3EFC");
extern void func_801D3F80_h6230(s32) asm("func_801D3F80");
extern void func_800DC498_h6230(s32, s32) asm("func_800DC498");
extern void func_800DC624_h6230(void) asm("func_800DC624");
extern s32 func_801D3B2C_h6230(void) asm("func_801D3B2C");
extern s32 func_801D3AEC_h6230(s32) asm("func_801D3AEC");
extern s32 func_801D3A78_h6230(s32, s32) asm("func_801D3A78");
extern void func_8003D504_h6230(s32) asm("func_8003D504");
extern void func_800DC318_h6230(void) asm("func_800DC318");
extern void func_800DC308_h6230(void) asm("func_800DC308");
extern void func_801DE288_h6230(s32, s32, s32) asm("func_801DE288");
static const char ttl[16] = "ELEMENT SHOP\0\314\320h";
s32 func_801D6230_h6230(void) {
    s32 k, v;

    switch (D_801DFD1C_h6230) {
    case 1:
        func_801D4CF0_h6230();
        break;
    case 2:
        func_801D53DC_h6230();
        break;
    case 0:
        func_801DDEA4_h6230(0x114, 0x84, D_801DFE30_h6230, 0x77, D_8007EE0C_h6230 + 0x14, 0, 0x808080);
        func_801DCEB8_h6230((char *)ttl, (0xB8 - func_801DCC60_h6230((char *)ttl)) / 2 + 0x114, 0x92, 0x808080);
        func_801DCEB8_h6230(func_801DDE90_h6230(D_800E6968_h6230, 0), D_801DFD20_h6230, D_801DFD24_h6230, 0x808080);
        if (D_8007E9EE_h6230 & 0x1000) {
            if (--D_801DFD08_h6230 < 0) {
                D_801DFD08_h6230 = 1;
            }
            func_801DF3C4_h6230(1);
        }
        if (D_8007E9EE_h6230 & 0x4000) {
            if (++D_801DFD08_h6230 >= 2) {
                D_801DFD08_h6230 = 0;
            }
            func_801DF3C4_h6230(1);
        }
        if (D_8007E9EA_h6230 & 0x20) {
            func_801DF3C4_h6230(8);
            switch (D_801DFD08_h6230) {
            case 0:
                func_801D3EFC_h6230(D_801DFEA0_h6230, D_801DFFB8_h6230);
                func_800DC498_h6230(0x20, 0xB);
                func_800DC624_h6230();
                D_801DFEA8_h6230 = 0;
                D_801DFD1C_h6230 = 1;
                D_801DFD28_h6230 = 0;
                D_801DFEAC_h6230 = 0;
                D_801DFD34_h6230 = 0;
                D_801DFFC8_h6230 = func_801D3AEC_h6230(func_801D3B2C_h6230());
                D_801DFFCC_h6230 = func_801D3A78_h6230(func_801D3B2C_h6230(), D_801DFFBC_h6230);
                break;
            case 1:
                func_801D3F80_h6230(D_801DFFB8_h6230);
                func_800DC498_h6230(0x20, 0xB);
                func_800DC624_h6230();
                D_801DFEA8_h6230 = 0;
                D_801DFD28_h6230 = 0;
                D_801DFEAC_h6230 = 0;
                D_801DFD38_h6230 = 0;
                D_801DFD1C_h6230 = 2;
                D_801DFFC8_h6230 = func_801D3AEC_h6230(func_801D3B2C_h6230());
                D_801DFFCC_h6230 = func_801D3A78_h6230(func_801D3B2C_h6230(), D_801DFFBC_h6230);
                break;
            }
        }
        if (D_8007E9EA_h6230 & 0x40) {
            func_8003D504_h6230(D_801DFFB8_h6230);
            func_8003D504_h6230(D_801DFFBC_h6230);
            func_8003D504_h6230(D_801DFFC0_h6230);
            func_8003D504_h6230(D_801DFE9C_h6230);
            return 1;
        }
        break;
    }
    if (D_801DFD1C_h6230 > 0) {
        func_800DC318_h6230();
    } else {
        func_800DC308_h6230();
    }
    if (D_801DFD1C_h6230 == 2) {
        k = 5;
        if (D_801DFEA4_h6230 >= 2) {
            k = 1;
        }
    } else {
        k = 5;
    }
    func_801DE288_h6230(D_801DFD08_h6230, D_8007EE0C_h6230 + 0x18, k);
    return 0;
}

/* near-twin of func_801D2C74 (0 immediates changed) */
s32 DrawOTag_801D2C74_b737(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74_b737(s32) asm("DrawSync");
s32 GetODE_801D2C74_b737(void) asm("GetODE");
s32 PutDispEnv_801D2C74_b737(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74_b737(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74_b737(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74_b737[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74_1DFD04_b737 asm("D_801DFD04");
extern volatile s32 D_801D6208_801D2C74_1DFD48_b737 asm("D_801DFD48");
extern s32 D_801D620C_801D2C74_1DFD4C_b737 asm("D_801DFD4C");
extern s32 D_801D6214_801D2C74_1DFD54_b737 asm("D_801DFD54");
extern u8 *D_801D63D4_801D2C74_1E0098_b737 asm("D_801E0098");
/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D65C4(void) {
    s32 field;

    if (D_801D61B0_801D2C74_1DFD04_b737 != 0 || DrawSync_801D2C74_b737(1) != 0) {
        D_801D6208_801D2C74_1DFD48_b737 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74_b737();
    } while (D_801D620C_801D2C74_1DFD4C_b737 == field);
    D_801D620C_801D2C74_1DFD4C_b737 = field;
    PutDispEnv_801D2C74_b737(D_801D63D4_801D2C74_1E0098_b737 + 0x5C);
    PutDrawEnv_801D2C74_b737(D_801D63D4_801D2C74_1E0098_b737);
    if (D_801D6208_801D2C74_1DFD48_b737 != 0) {
        DrawOTag_801D2C74_b737(D_801D63D4_801D2C74_1E0098_b737 + 0x46C);
        D_801D6214_801D2C74_1DFD54_b737 = VSync_801D2C74_b737(1);
        D_801D6208_801D2C74_1DFD48_b737 = 0;
        return;
    }
    if (D_801D63D4_801D2C74_1E0098_b737 == D_8007EE88_801D2C74_b737) {
        DrawOTag_801D2C74_b737(D_8007EE88_801D2C74_b737 + 0x44FC);
    } else {
        DrawOTag_801D2C74_b737(D_8007EE88_801D2C74_b737 + 0x46C);
    }
    D_801D6214_801D2C74_1DFD54_b737 = VSync_801D2C74_b737(1);
}

s32 VSync_b61(s32) asm("VSync");
extern s32 D_801DFD50_b61 asm("D_801DFD50");
extern s32 D_801DFD54_b61 asm("D_801DFD54");

void func_801D66B8(void) {
    D_801DFD50_b61 = VSync_b61(1) - D_801DFD54_b61;
}

typedef struct { s16 x, y, w, h; } Rc_h66E8;
typedef struct { s16 h0, h2; u8 p[0x58]; Rc_h66E8 disp, scr; s32 pad; u32 ot[0x1008]; } Db_h66E8;
typedef struct { s32 m[8]; } Mx_h66E8;
typedef struct { void (*w0_h66E8)(void); } Cb_h66E8;
extern void func_801D66E8_h66E8(void) asm("func_801D66E8");
extern void func_801D65C4_h66E8(void) asm("func_801D65C4");
extern s32 func_8004582C_h66E8(s32) asm("func_8004582C");
extern s32 func_80044924_h66E8(s32) asm("func_80044924");
extern s32 func_8003D8F4_h66E8(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_801E009C_h66E8 asm("D_801E009C");
extern void func_80045F14_h66E8(s32, s32, s32) asm("func_80045F14");
extern void func_80044EE0_h66E8(s32) asm("func_80044EE0");
extern s32 D_801DFD44_h66E8 asm("D_801DFD44");
extern void func_801DC6A8_h66E8(void) asm("func_801DC6A8");
extern Db_h66E8 D_8007EE88_h66E8[2] asm("D_8007EE88");
extern void ClearOTagR_h66E8(void *, s32) asm("ClearOTagR");
extern Db_h66E8 *D_801E0098_h66E8 asm("D_801E0098");
extern void DrawSync_h66E8(s32) asm("DrawSync");
extern void func_801D66B8_h66E8(void) asm("func_801D66B8");
extern volatile s32 D_801DFD04_h66E8 asm("D_801DFD04");
extern s32 DrawSyncCallback_h66E8(void *) asm("DrawSyncCallback");
extern void VSync_h66E8(s32) asm("VSync");
extern s32 GetODE_h66E8(void) asm("GetODE");
extern volatile s32 D_801DFD4C_h66E8 asm("D_801DFD4C");
extern void func_8003F920_h66E8(Cb_h66E8 *) asm("func_8003F920");
extern void SetDispMask_h66E8(s32) asm("SetDispMask");
extern void func_8003CC2C_h66E8(s32) asm("func_8003CC2C");
extern u32 *D_8007EE0C_h66E8 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h66E8 asm("D_8007EDFC");
extern void func_800307F8_h66E8(u32 *) asm("func_800307F8");
extern void func_80032FAC_h66E8(Mx_h66E8 *) asm("func_80032FAC");
extern void func_8003E444_h66E8(void) asm("func_8003E444");
extern void func_801DED8C_h66E8(u32 *) asm("func_801DED8C");
extern void func_801DEF10_h66E8(s32, s32, s32, u32 *) asm("func_801DEF10");
extern s32 func_801D84CC_h66E8(s32) asm("func_801D84CC");
extern void func_800DDF50_h66E8(s32, s32, s32) asm("func_800DDF50");
extern s32 D_801DFE30_h66E8 asm("D_801DFE30");
extern void func_80030680_h66E8(void) asm("func_80030680");
extern volatile s32 D_801DFD48_h66E8 asm("D_801DFD48");
extern void func_8003F8C4_h66E8(Cb_h66E8 *) asm("func_8003F8C4");
extern void ResetGraph_h66E8(s32) asm("ResetGraph");
extern void func_8003CCB0_h66E8(void) asm("func_8003CCB0");
void func_801D66E8_h66E8(void) {
    s32 pad[2];
    Mx_h66E8 m = {{0x1000, 0, 0x1000, 0, 0x1000, 0, 0x1F4, 0x200}};
    Cb_h66E8 cb;
    s32 n = 0;
    s32 k = 0;
    s32 old, i;

    func_8004582C_h66E8(9);
    D_801E009C_h66E8 = func_8003D8F4_h66E8(func_80044924_h66E8(0xB), 0, 6);
    func_80045F14_h66E8(0xB, D_801E009C_h66E8, 0);
    func_80044EE0_h66E8(0);
    cb.w0_h66E8 = func_801D65C4_h66E8;
    D_801DFD44_h66E8 = 0;
    func_801DC6A8_h66E8();
    ClearOTagR_h66E8(D_8007EE88_h66E8[0].ot, 0x1008);
    ClearOTagR_h66E8(D_8007EE88_h66E8[1].ot, 0x1008);
    D_801E0098_h66E8 = &D_8007EE88_h66E8[0];
    DrawSync_h66E8(0);
    D_801DFD04_h66E8 = 0;
    old = DrawSyncCallback_h66E8(func_801D66B8_h66E8);
    VSync_h66E8(0);
    D_801DFD4C_h66E8 = GetODE_h66E8() == 0;
    func_8003F920_h66E8(&cb);
    while (1) {
        if (n >= 3) {
            SetDispMask_h66E8(1);
        }
        i = n & 1;
        D_801E0098_h66E8 = &D_8007EE88_h66E8[i];
        ClearOTagR_h66E8(D_801E0098_h66E8->ot, 0x100);
        func_8003CC2C_h66E8(i);
        D_8007EE0C_h66E8 = D_801E0098_h66E8->ot;
        D_8007EDFC_h66E8 = D_801E0098_h66E8->ot;
        func_800307F8_h66E8(D_801E0098_h66E8->ot + 2);
        func_80032FAC_h66E8(&m);
        func_8003E444_h66E8();
        func_801DED8C_h66E8(D_8007EE0C_h66E8 + 0xFF);
        if (k != 6) {
            func_801DEF10_h66E8(0x48, 0x187, 0x1000, D_8007EE0C_h66E8 + 9);
            func_801DEF10_h66E8(0xD9, -0x10, 0xCCC, D_8007EE0C_h66E8 + 9);
        }
        if (func_801D84CC_h66E8(0) != 0) {
            break;
        }
        func_800DDF50_h66E8(D_8007EE88_h66E8[0].h0, D_8007EE88_h66E8[0].h2, D_801DFE30_h66E8);
        func_80030680_h66E8();
        D_801DFD48_h66E8 = 1;
        while (D_801DFD48_h66E8 != 0) {
        }
        VSync_h66E8(1);
        n++;
    }
    DrawSync_h66E8(0);
    func_8003F8C4_h66E8(&cb);
    DrawSyncCallback_h66E8((void *)old);
    DrawSync_h66E8(0);
    ResetGraph_h66E8(1);
    func_8003CCB0_h66E8();
}

s32 func_8003D8F4_b62(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b62(s32) asm("func_80044924");
s32 func_80044EE0_b62(s32) asm("func_80044EE0");
s32 func_8004582C_b62(s32) asm("func_8004582C");
s32 func_80045F14_b62(s32, s32, s32) asm("func_80045F14");
extern s32 D_800E21EC_b62 asm("D_800E21EC");
extern s32 D_801DFD70_b62 asm("D_801DFD70");
extern s32 D_801E00A0_b62 asm("D_801E00A0");
extern s32 D_801E00A4_b62 asm("D_801E00A4");
extern s32 D_801E00A8_b62 asm("D_801E00A8");
extern s32 D_801E00B0_b62 asm("D_801E00B0");
extern s32 D_801E01BC_b62 asm("D_801E01BC");
extern s32 D_801E01C0_b62 asm("D_801E01C0");
extern s32 D_801E01C4_b62 asm("D_801E01C4");
extern s32 D_801E01C8_b62 asm("D_801E01C8");
extern s32 D_801E01CC_b62 asm("D_801E01CC");

void func_801D69A8(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    D_801E01C4_b62 = func_8003D8F4_b62(0x180, 0, 6);
    D_801E01C0_b62 = func_8003D8F4_b62(0x180, 0, 6);
    D_801E01BC_b62 = func_8003D8F4_b62(0xC0, 0, 6);
    func_8004582C_b62(9);
    temp_v0 = func_8003D8F4_b62(func_80044924_b62(6), 0, 6);
    D_801E01C8_b62 = temp_v0;
    func_80045F14_b62(6, temp_v0, 0);
    temp_v0_2 = func_8003D8F4_b62(func_80044924_b62(7), 0, 6);
    D_801E01CC_b62 = temp_v0_2;
    func_80045F14_b62(7, temp_v0_2, 0);
    temp_v0_3 = func_8003D8F4_b62(func_80044924_b62(0xC2), 0, 6);
    D_801E00A0_b62 = temp_v0_3;
    func_80045F14_b62(0xC2, temp_v0_3, 0);
    func_80044EE0_b62(0);
    D_801DFD70_b62 = 0;
    D_801E00A8_b62 = 0;
    D_801E00B0_b62 = 0;
    D_801E00A4_b62 = D_801E00A0_b62 + (D_800E21EC_b62 << 6);
}

typedef struct { u16 mask[8]; u16 item[0x5E]; } Chr_h391C_h6AE0;
typedef struct { s32 x0; u8 pad[40]; } Item_h391C_h6AE0;
extern Chr_h391C_h6AE0 D_8006EBF8_h6AE0[] asm("D_8006EBF8");
s32 func_800DCA94_h6AE0(s32, s32) asm("func_800DCA94");
/* Count how many of `item` character `ch` has equipped or slotted. */
s32 func_801D6AE0(s32 ch, s32 item, Item_h391C_h6AE0 *tab) {
    s32 k = 0;
    s32 n = 0;
    s32 i, j, v;
    u16 *mask = D_8006EBF8_h6AE0[ch].mask;
    u16 *list = D_8006EBF8_h6AE0[ch].item;

    if (item == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((mask[i] >> j) & 1) {
                v = list[k];
                if (!(v & 0x4000)) {
                    v &= 0x3FFF;
                    if (v == item) {
                        if ((tab[v].x0 & 0x30) == 0x10) {
                            n += func_800DCA94_h6AE0(ch, k);
                        } else {
                            n++;
                        }
                    }
                }
                k++;
            }
        }
    }
    return n;
}

s32 func_800DCA30_b63(s32) asm("func_800DCA30");
s32 func_801D6AE0_b63(s32, s32, s32) asm("func_801D6AE0");

s32 func_801D6C3C(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        if (func_800DCA30_b63(var_s0) != 0) {
            var_s1 += func_801D6AE0_b63(var_s0, arg0, arg1);
        }
        var_s0 += 1;
    } while (var_s0 < 0x2C);
    return var_s1;
}

typedef struct { u8 pad[0x2B98]; u16 ids[0xC0]; u8 vals[0xC0]; } Tbl_801D6CB0;
extern Tbl_801D6CB0 D_8006EBC8_801D6CB0_b0 asm("D_8006EBC8");

/* The value of the last of the 192 ids equal to ID; 0 if none. */
s32 func_801D6CB0(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_801D6CB0_b0.ids[i] == id) {
            r = D_8006EBC8_801D6CB0_b0.vals[i];
        }
    }
    return r;
}

typedef struct { u8 pad[0x2718]; u16 ids[0x180]; u8 vals[0x180]; } Tbl_801D6CF0;
extern Tbl_801D6CF0 D_8006EBC8_801D6CF0_b1 asm("D_8006EBC8");

/* The value of the last of the 384 ids equal to ID; 0 if none. */
s32 func_801D6CF0(s32 id) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8_801D6CF0_b1.ids[i] == id) {
            r = D_8006EBC8_801D6CF0_b1.vals[i];
        }
    }
    return r;
}

/* near-twin of func_801D3B2C (0 immediates changed) */
extern s32 D_801DFEAC_b2_1E00B0_b705 asm("D_801E00B0");
extern s32 D_801DFD28_b2_1DFD80_b705 asm("D_801DFD80");
extern s16 *D_801DFFB8_b2_1E01C0_b705 asm("D_801E01C0");
/* Entry base+offset of the s16 table, with -1 (unused) read as 0. */
s32 func_801D6D30(void) {
    s32 v = D_801DFFB8_b2_1E01C0_b705[D_801DFEAC_b2_1E00B0_b705 + D_801DFD28_b2_1DFD80_b705];

    if (v == -1) {
        v = 0;
    }
    return v;
}

extern s32 D_801DFD7C_b5 asm("D_801DFD7C");
extern s32 D_801E01C4_b5 asm("D_801E01C4");
s16 func_801D6D74(void)
{
  s32 *new_var;
  short new_var2;
  unsigned int var_v1;
  new_var = (s32 *) ((D_801DFD7C_b5 * 2) + D_801E01C4_b5);
  new_var2 = *new_var;
  var_v1 = new_var2;
  if (var_v1 == (-1))
  {
    var_v1 = 0;
  }
  return var_v1;
}

extern s16 *D_801E01C0_b1 asm("D_801E01C0");

/* Entry I of the s16 table, with -1 (unused) read as 0. */
s32 func_801D6DA8(s32 i) {
    s32 v = D_801E01C0_b1[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

s32 func_801D6D30_b64() asm("func_801D6D30");
extern s32 D_801E01CC_b64 asm("D_801E01CC");

s32 func_801D6DD4(s32 arg0) {
    return *(s16 *)((u8 *)(((func_801D6D30_b64() * 0x10) + D_801E01CC_b64)) + 8) * arg0;
}

extern s32 D_801E01E8_801D6E18[] asm("D_801E01E8");
s32 func_801D6AE0_801D6E18(s32, s32, s32) asm("func_801D6AE0");

/* Fills the 44-entry table at D_801E01E8 with func_801D6AE0(i, a, b). */
void func_801D6E18(s32 a, s32 b) {
    s32 i;
    s32 *p;

    i = 0;
    p = D_801E01E8_801D6E18;
    do {
        *p++ = func_801D6AE0_801D6E18(i, a, b);
        i++;
    } while (i < 0x2C);
}

s32 func_801D6E84(u8 a0) { s32 r = 0; s32 i; for (i = 2; i < 8; i++) { if ((a0 >> i) & 1) r = i - 1; } return r; }

extern s32 D_801E01E8_801D6EBC[] asm("D_801E01E8");
extern s32 D_801E01D8_801D6EBC asm("D_801E01D8");
s32 func_800DCA30_801D6EBC(s32) asm("func_800DCA30");

/* Sums the D_801E01E8 entries whose func_800DCA30 check passes; stores and returns the total. */
s32 func_801D6EBC(void) {
    s32 i;
    s32 sum;
    s32 *p;

    sum = 0;
    i = 0;
    p = D_801E01E8_801D6EBC;
    do {
        if (func_800DCA30_801D6EBC(i) != 0) {
            sum += *p;
        }
        i++;
        p++;
    } while (i < 0x2C);
    D_801E01D8_801D6EBC = sum;
    return sum;
}

s32 func_801D6DA8_hm6F30(s32) asm("func_801D6DA8"); void func_800DD68C_hm6F30(s32) asm("func_800DD68C");
void func_801D6F30(u8 *a0) { s32 i, j, h; for (i = 0; i < 0xC0; i++) { h = func_801D6DA8_hm6F30(i); if (h != 0) { for (j = 0; j < a0[i]; j++) func_800DD68C_hm6F30(h); } } }

typedef struct { u8 id; u8 p; u16 n; } E6FC8;
extern u16 D_801E01D0_hm6FC8 asm("D_801E01D0");
void func_801D6FC8(E6FC8 *a0, s16 *a1) { s32 i; s32 m; D_801E01D0_hm6FC8 = 0; m = -1; for (i = 0xBF; i >= 0; i--) a1[i] = m; for (i = 0; i < 0x10; i++) { if (a0->id == 0) return; if (a0->n != 0) { u16 n = D_801E01D0_hm6FC8; *a1 = a0->id; D_801E01D0_hm6FC8 = n + 1; } a1++; a0++; } }

typedef struct { u8 pad[0x2B98]; u16 a[0xC0]; } S7044;
typedef struct { u8 pad[0xA]; u8 b; u8 pad2[5]; } T7044;
extern S7044 D_8006EBC8_hm7044 asm("D_8006EBC8"); extern s16 D_801E01D0_hm7044 asm("D_801E01D0"); extern T7044 *D_801E01CC_hm7044 asm("D_801E01CC");
void func_801D7044(s16 *a0) { s32 i; s32 m; D_801E01D0_hm7044 = 0; m = -1; for (i = 0xBF; i >= 0; i--) a0[i] = m; for (i = 0; i < 0xC0; i++) { if (D_8006EBC8_hm7044.a[i] != 0) { s32 v = D_8006EBC8_hm7044.a[i]; if (!(D_801E01CC_hm7044[v].b & 0x20)) { a0[D_801E01D0_hm7044] = v; D_801E01D0_hm7044++; } } } if (D_801E01D0_hm7044 < 0xB) D_801E01D0_hm7044 = 0xB; }

void func_801D70FC(s32 arg0) {
    s32 var_v0;
    s8 *var_a0;

    var_v0 = 0xBF;
    var_a0 = arg0 + 0xBF;
    do {
        *var_a0 = 0;
        var_v0 -= 1;
        var_a0 -= 1;
    } while (var_v0 >= 0);
}

s32 func_801D6DA8_b66(s32) asm("func_801D6DA8");
extern s32 D_801E01C8_b66 asm("D_801E01C8");

s32 func_801D711C(s32 arg0) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    u8 *temp_a0;

    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_v0 = func_801D6DA8_b66(var_s0);
        temp_a0 = arg0 + var_s0;
        if ((temp_v0 != 0) && (*temp_a0 != 0)) {
            var_s1 += *(u8 *)((u8 *)(((temp_v0 * 0x2C) + D_801E01C8_b66)) + 6) * *temp_a0;
        }
        var_s0 += 1;
    } while (var_s0 < 0xC0);
    return var_s1;
}

/* near-twin of func_801D9884 (0 immediates changed) */
s32 func_801DDEA4_801D9884_b738(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9884_b738 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9884_b738 asm("D_801DFE90");
/* Draws glyph 10 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D71C4(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9884_b738(x, y, D_801DFE90_801D9884_b738, 10, D_8007EE0C_801D9884_b738 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9884_b738(x + 8, y, D_801DFE90_801D9884_b738, tens + 11, D_8007EE0C_801D9884_b738 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9884_b738(x + 0x10, y, D_801DFE90_801D9884_b738, ones + 11, D_8007EE0C_801D9884_b738 + 0x14, 0, arg3);
}

/* near-twin of func_801D9988 (0 immediates changed) */
s32 func_801DDEA4_801D9988_b739(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9988_b739 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9988_b739 asm("D_801DFE90");
/* Draws glyph 2 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D72C8(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9988_b739(x, y, D_801DFE90_801D9988_b739, 2, D_8007EE0C_801D9988_b739 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9988_b739(x + 8, y, D_801DFE90_801D9988_b739, tens + 11, D_8007EE0C_801D9988_b739 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9988_b739(x + 0x10, y, D_801DFE90_801D9988_b739, ones + 11, D_8007EE0C_801D9988_b739 + 0x14, 0, arg3);
}

typedef struct { u8 b0, b1; u16 h2; } Et_h73CC;
extern s32 D_801DFE30_h73CC asm("D_801DFE30");
extern s32 D_8007EE0C_h73CC asm("D_8007EE0C");
extern s32 D_800E6968_h73CC asm("D_800E6968");
extern s32 D_801E009C_h73CC asm("D_801E009C");
extern s32 D_801DFD7C_h73CC asm("D_801DFD7C");
extern char D_801DF49C_h73CC[] asm("D_801DF49C");
extern char D_801DF498_h73CC[] asm("D_801DF498");
extern s32 D_801DFD58_h73CC[] asm("D_801DFD58");
extern s16 D_801E01D0_h73CC asm("D_801E01D0");
extern s16 *D_801E01C4_h73CC asm("D_801E01C4");
extern Et_h73CC *D_801E00A4_h73CC asm("D_801E00A4");
extern s32 D_801E00AC_h73CC asm("D_801E00AC");
extern void func_801DDEA4_h73CC(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_801DDE90_h73CC(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h73CC(s32, s32, s32, s32) asm("func_801DCEB8");
extern s32 func_801DDE48_h73CC(s32, s32) asm("func_801DDE48");
extern void strcpy_h73CC(u8 *, s32) asm("strcpy");
extern s32 func_801DC714_h73CC(u8 *) asm("func_801DC714");
extern void func_801DCA78_h73CC(s32, s32, s32, s32) asm("func_801DCA78");
extern s32 func_801D6E84_h73CC(s32) asm("func_801D6E84");
extern void func_80029684_h73CC(u8 *, char *, s32) asm("func_80029684");
extern void func_801DDCF0_h73CC(s32, s32, u8 *, s32, s32) asm("func_801DDCF0");
extern s32 func_800DC738_h73CC(u8 *) asm("func_800DC738");
extern s32 func_801D6D74_h73CC(void) asm("func_801D6D74");
extern s32 func_801D6CF0_h73CC(s32) asm("func_801D6CF0");
extern s32 func_801DCC60_h73CC(s32) asm("func_801DCC60");
void func_801D73CC(void) {
    u8 num[0x10];
    u8 num2[8];
    s32 x1, y1, x2, y2, r, k, a;
    Et_h73CC *p;

    x1 = 0x12C; y1 = 0x46;
    x2 = 0x146; y2 = 0xC8;
    func_801DDEA4_h73CC(0x12C, 0x46, D_801DFE30_h73CC, 0x85, D_8007EE0C_h73CC + 0x14, 0, 0x808080);
    func_801DDEA4_h73CC(0x146, 0xC8, D_801DFE30_h73CC, 0x91, D_8007EE0C_h73CC + 0x14, 0, 0x808080);
    func_801DCEB8_h73CC(func_801DDE90_h73CC(D_800E6968_h73CC, 0x88), 0x134, 0xA6, 0x808080);
    func_80029684_h73CC(num, "%9d", func_801D6CF0_h73CC(func_801D6D74_h73CC()));
    func_801DDCF0_h73CC(0x17C, 0xA7, num, D_8007EE0C_h73CC + 0x14, 0x808080);
    p = D_801E00A4_h73CC;
    p += D_801DFD7C_h73CC;
    r = func_801D6E84_h73CC(p->b1);
    if (r != 0) {
        func_801DCEB8_h73CC(func_801DDE90_h73CC(D_800E6968_h73CC, r + 0xAA), 0x14E, 0xD2, 0x808080);
        a = func_801DDE90_h73CC(D_800E6968_h73CC, 0x89);
        func_801DCEB8_h73CC(a, func_801DCC60_h73CC(func_801DDE90_h73CC(D_800E6968_h73CC, r + 0xAA)) + 0x14E, 0xD2, 0x808080);
    } else {
        func_801DCEB8_h73CC(func_801DDE90_h73CC(D_800E6968_h73CC, 0x8A), 0x14E, 0xD2, 0x808080);
    }
    func_801DCEB8_h73CC(func_801DDE90_h73CC(D_800E6968_h73CC, 0x8B), x2 + 0x30, y2 + 0x1C, 0x808080);
    p = D_801E00A4_h73CC;
    p += D_801DFD7C_h73CC;
    func_80029684_h73CC(num2, D_801DF498_h73CC, p->h2);
    func_801DDCF0_h73CC(x2, y2 + 0x1C, num2, D_8007EE0C_h73CC + 0x14, 0x808080);
    k = func_801D6D74_h73CC() * 3;
    func_801DCA78_h73CC(func_801DDE90_h73CC(D_801E009C_h73CC, k), x1 + 8, y1 + 0x18, 0x808080);
    func_801DCA78_h73CC(func_801DDE90_h73CC(D_801E009C_h73CC, k + 1), x1 + 8, y1 + 0x28, 0x808080);
    func_801DCA78_h73CC(func_801DDE90_h73CC(D_801E009C_h73CC, k + 2), x1 + 8, y1 + 0x38, 0x808080);
}

typedef struct { u8 b0, b1; u16 h2; } Et_h7678;
extern s32 D_8007EE0C_h7678 asm("D_8007EE0C");
extern s32 D_800E6968_h7678 asm("D_800E6968");
extern s32 D_801E009C_h7678 asm("D_801E009C");
extern s32 D_801DFD7C_h7678 asm("D_801DFD7C");
extern char D_801DF49C_h7678[] asm("D_801DF49C");
extern char D_801DF498_h7678[] asm("D_801DF498");
extern s32 D_801DFD58_h7678[] asm("D_801DFD58");
extern s16 D_801E01D0_h7678 asm("D_801E01D0");
extern s16 *D_801E01C4_h7678 asm("D_801E01C4");
extern Et_h7678 *D_801E00A4_h7678 asm("D_801E00A4");
extern s32 D_801E00AC_h7678 asm("D_801E00AC");
extern s32 func_801DDEA4_h7678(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern char *func_801DDE90_h7678(s32, s32) asm("func_801DDE90");
extern s32 func_801DCEB8_h7678(char *, s32, s32, s32) asm("func_801DCEB8");
extern u8 *func_801DDE48_h7678(s32, s32) asm("func_801DDE48");
extern s32 strcpy_h7678(u8 *, u8 *) asm("strcpy");
extern s32 func_801DC714_h7678(u8 *) asm("func_801DC714");
extern s32 func_801DCA78_h7678(u8 *, s32, s32, s32) asm("func_801DCA78");
extern s32 func_801D6E84_h7678(s32) asm("func_801D6E84");
extern s32 func_80029684_h7678(u8 *, char *, s32) asm("func_80029684");
extern s32 func_801DDCF0_h7678(s32, s32, u8 *, s32, s32) asm("func_801DDCF0");
extern s32 func_800DC738_h7678(u8 *) asm("func_800DC738");
extern s32 func_801D6D74_h7678(void) asm("func_801D6D74");
extern s32 func_801D6CF0_h7678(s32) asm("func_801D6CF0");
extern s32 func_801DCC60_h7678(s32) asm("func_801DCC60");
extern char D_801DF4A0_h7678[] asm("D_801DF4A0");
typedef struct { u8 p[5]; u8 b5, b6; u8 p1[0x25]; } It_h7678;
extern It_h7678 *D_801E01C8_h7678 asm("D_801E01C8");
extern s32 D_801E00B0_h7678 asm("D_801E00B0");
extern u8 *D_801E01BC_h7678 asm("D_801E01BC");
extern s32 D_801DFE30a_h7678[] asm("D_801DFE30");
extern s32 func_800DDE50_h7678(s32, s32, s32, s32, s32) asm("func_800DDE50");
extern s32 func_801D6DA8_h7678(s32) asm("func_801D6DA8");
extern s32 func_801D6CB0_h7678(s32) asm("func_801D6CB0");
extern s32 func_801D71C4_h7678(s32, s32, s32, s32) asm("func_801D71C4");
extern s32 func_801D72C8_h7678(s32, s32, s32, s32) asm("func_801D72C8");
extern s32 func_801DDB60_h7678(s32, s32, u8 *, s32, s32) asm("func_801DDB60");
extern s32 func_800DC63C_h7678(void) asm("func_800DC63C");
s32 func_801D7678(void) {
    u8 pad[0x18];
    u8 buf[0x20];
    u8 s[0x38];
    s32 i, k2, j, k, y, t, id, col;
    u8 *nm;
    Et_h7678 *q;
    s32 n;
    u16 x = 0xA;
    u16 x2 = 0x5A;
    u16 y0 = 0x20;

    func_801DDEA4_h7678(x, 0x20, D_801DFE30a_h7678[0], 0x93, D_8007EE0C_h7678 + 0x14, 0, 0x808080);
    if (D_801E00B0_h7678 + 0xB < D_801E01D0_h7678) {
        func_800DDE50_h7678(0x128, 0x133, 0, 1, D_801DFE30a_h7678[7]);
    }
    if (D_801E00B0_h7678 > 0) {
        func_800DDE50_h7678(0x128, 0x32, 1, 0, D_801DFE30a_h7678[7]);
    }
    for (i = 0; i < 0xB; i++) {
        y = y0 + i * 0x18;
        k2 = i * 0x18 + 0xF;
        t = y + 0x18;
        k = 0;
        if (D_801E00B0_h7678 + i >= D_801E01D0_h7678) {
            break;
        }
        id = func_801D6DA8_h7678(D_801E00B0_h7678 + i);
        if (id > 0) {
            if ((({ Et_h7678 *q_ = D_801E00A4_h7678; q_ + D_801DFD7C_h7678; })[0]).b1 == 0 || ((({ Et_h7678 *q_ = D_801E00A4_h7678; q_ + D_801DFD7C_h7678; })[0]).b1 & D_801E01C8_h7678[id].b5)) {
                col = 0x808080;
            } else {
                col = 0x404040;
            }
            func_801DDEA4_h7678(x + 0x1E, t, D_801DFE30a_h7678[0], 0x92, D_8007EE0C_h7678 + 0x14, 0, col);
            func_80029684_h7678(buf, D_801DF49C_h7678, D_801E01C8_h7678[id].b6);
            func_801DDB60_h7678(x + 0x2E, t, buf, col, D_8007EE0C_h7678 + 0x14);
            func_801D71C4_h7678(x2 + 0x9C, t, func_801D6CB0_h7678(id) - D_801E01BC_h7678[D_801E00B0_h7678 + i], col);
            if (D_801E01BC_h7678[D_801E00B0_h7678 + i] != 0) {
                func_801D72C8_h7678(x2 + 0xB4, t, D_801E01BC_h7678[D_801E00B0_h7678 + i], 0x7A6AA5);
            }
            func_801DCA78_h7678(func_801DDE48_h7678(4, id), x2 + (0x80 - func_801DC714_h7678(func_801DDE48_h7678(4, id))) / 2, t, col);
            for (j = 2; j < 8; j++) {
                if ((D_801E01C8_h7678[id].b5 >> j) & 1) {
                    k = j - 2;
                }
            }
            func_801DDEA4_h7678(x + 0x36, y0 + k2 + 4, D_801DFE30a_h7678[k + 1], 3, D_8007EE0C_h7678 + 0x14, 0, col);
        }
    }
    if (D_801E00AC_h7678 < 0xB) {
        func_800DC63C_h7678();
        func_800DC63C_h7678();
        s[0] = 0;
        if (func_800DC738_h7678(s) == 0) {
            D_801E00AC_h7678 = 0xB;
        } else {
            D_801E00AC_h7678 = D_801E00AC_h7678 + 1;
        }
    }
}

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF498);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF49C);

typedef struct { u8 b0, b1; u16 h2; } Et_h7A64;
extern s32 D_801DFE30_h7A64 asm("D_801DFE30");
extern s32 D_8007EE0C_h7A64 asm("D_8007EE0C");
extern s32 D_800E6968_h7A64 asm("D_800E6968");
extern s32 D_801E009C_h7A64 asm("D_801E009C");
extern s32 D_801DFD7C_h7A64 asm("D_801DFD7C");
extern char D_801DF49C_h7A64[] asm("D_801DF49C");
extern char D_801DF498_h7A64[] asm("D_801DF498");
extern s32 D_801DFD58_h7A64[] asm("D_801DFD58");
extern s16 D_801E01D0_h7A64 asm("D_801E01D0");
extern s16 *D_801E01C4_h7A64 asm("D_801E01C4");
extern Et_h7A64 *D_801E00A4_h7A64 asm("D_801E00A4");
extern s32 D_801E00AC_h7A64 asm("D_801E00AC");
extern s32 func_801DDEA4_h7A64(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern char *func_801DDE90_h7A64(s32, s32) asm("func_801DDE90");
extern s32 func_801DCEB8_h7A64(char *, s32, s32, s32) asm("func_801DCEB8");
extern u8 *func_801DDE48_h7A64(s32, s32) asm("func_801DDE48");
extern s32 strcpy_h7A64(u8 *, u8 *) asm("strcpy");
extern s32 func_801DC714_h7A64(u8 *) asm("func_801DC714");
extern s32 func_801DCA78_h7A64(u8 *, s32, s32, s32) asm("func_801DCA78");
extern s32 func_801D6E84_h7A64(s32) asm("func_801D6E84");
extern s32 func_80029684_h7A64(u8 *, char *, s32) asm("func_80029684");
extern s32 func_801DDCF0_h7A64(s32, s32, u8 *, s32, s32) asm("func_801DDCF0");
extern s32 func_800DC738_h7A64(u8 *) asm("func_800DC738");
extern s32 func_801D6D74_h7A64(void) asm("func_801D6D74");
extern s32 func_801D6CF0_h7A64(s32) asm("func_801D6CF0");
extern s32 func_801DCC60_h7A64(s32) asm("func_801DCC60");
const char D_801DF4A0_h7A64[4] asm("D_801DF4A0") = ":\0\xAD\xD9";
s32 func_801D7A64(void) {
    u8 num[0x10];
    u8 buf[0x38];
    u8 s[0x70];
    s32 x;
    s32 y0 = 0x20;
    s32 y;
    s32 t;
    s32 i, id, r, w;
    s32 col;
    s16 k;

    x = 0x14;
    k = x + 0x20;
    func_801DDEA4_h7A64(x, 0x20, D_801DFE30_h7A64, 0x90, D_8007EE0C_h7A64 + 0x14, 0, 0x808080);
    func_801DCEB8_h7A64(func_801DDE90_h7A64(D_800E6968_h7A64, 0x87), 0x24, 0x2C, 0x808080);
    i = 0;
    col = 0x808080;
    for (; i < 0x10; i++) {
        y = y0 + i * 0x12;
        t = y + 0x24;
        if (i >= D_801E01D0_h7A64) {
            break;
        }
        id = D_801E01C4_h7A64[i];
        if (id == -1) {
            id = 0;
        }
        strcpy_h7A64(buf, func_801DDE48_h7A64(0, id) + 1);
        w = func_801DC714_h7A64(buf) - 0x5C;
        func_801DCA78_h7A64(buf, k - w, t, 0x808080);
        func_801DCEB8_h7A64(D_801DF4A0_h7A64, x + 0x7C, t, 0x808080);
        r = func_801D6E84_h7A64((({ Et_h7A64 *q_ = D_801E00A4_h7A64; q_ + i; })[0]).b1);
        if (r != 0) {
            func_801DDEA4_h7A64(x + 0x80, t, D_801DFE30_h7A64, 0x5A, D_8007EE0C_h7A64 + 0x14, 0, D_801DFD58_h7A64[r - 1]);
        }
        func_80029684_h7A64(num, D_801DF49C_h7A64, (({ Et_h7A64 *q_ = D_801E00A4_h7A64; q_ + i; })[0]).h2);
        func_801DDCF0_h7A64(x + 0x90, t, num, D_8007EE0C_h7A64 + 0x14, col);
    }
    if (D_801E00AC_h7A64 < 0x10) {
        s[0] = 0;
        if (func_800DC738_h7A64(s) == 0) {
            D_801E00AC_h7A64 = 0x10;
        } else {
            D_801E00AC_h7A64 = D_801E00AC_h7A64 + 1;
        }
    } else if (D_801E00AC_h7A64 < 0x13) {
        D_801E00AC_h7A64 = D_801E00AC_h7A64 + 1;
    }
}

typedef struct { u16 h0, h2, h4, h6; } Pad_h7CD8;
typedef struct { u8 b0, b1; u16 h2; } Tr_h7CD8;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } It_h7CD8;
extern s32 func_801DDE90_h7CD8(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h7CD8(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DF3C4_h7CD8(s32) asm("func_801DF3C4");
extern s32 D_800E6968_h7CD8 asm("D_800E6968");
extern s32 D_8007EE0C_h7CD8 asm("D_8007EE0C");
extern Pad_h7CD8 D_8007E9E8_h7CD8 asm("D_8007E9E8");
extern void func_800DC498_h7CD8(s32, s32) asm("func_800DC498");
extern void func_800DC624_h7CD8(void) asm("func_800DC624");
extern void func_801D7678_h7CD8(s32, s32) asm("func_801D7678");
extern void func_801D73CC_h7CD8(void) asm("func_801D73CC");
extern s32 func_801D711C_h7CD8(u8 *) asm("func_801D711C");
extern s32 func_80029684_h7CD8(char *, char *, s32) asm("func_80029684");
extern void func_801DDCF0_h7CD8(s32, s32, char *, s32, s32) asm("func_801DDCF0");
extern void func_801DDF5C_h7CD8(s32, s32, s32, s32) asm("func_801DDF5C");
extern void func_800DC5B0_h7CD8(void) asm("func_800DC5B0");
extern void func_800DC4FC_h7CD8(void) asm("func_800DC4FC");
extern s32 func_801D6D30_h7CD8(void) asm("func_801D6D30");
extern s32 func_801D6CB0_h7CD8(s32) asm("func_801D6CB0");
extern void func_801D6FC8_h7CD8(Tr_h7CD8 *, s32) asm("func_801D6FC8");
extern void func_801D6F30_h7CD8(u8 *) asm("func_801D6F30");
extern s32 func_801D6D74_h7CD8(void) asm("func_801D6D74");
extern void func_800DDDA8_h7CD8(s32) asm("func_800DDDA8");
extern void func_801D70FC_h7CD8(u8 *) asm("func_801D70FC");
extern char D_801DF498_h7CD8[] asm("D_801DF498");
extern s32 D_801DFD80_h7CD8 asm("D_801DFD80");
extern u8 *D_801E01BC_h7CD8 asm("D_801E01BC");
extern s32 D_801DFD7C_h7CD8 asm("D_801DFD7C");
extern Tr_h7CD8 *D_801E00A4_h7CD8 asm("D_801E00A4");
extern s32 D_801E00A8_h7CD8 asm("D_801E00A8");
extern s32 D_801DFD74_h7CD8 asm("D_801DFD74");
extern s32 D_801DFD78_h7CD8 asm("D_801DFD78");
extern s32 D_801E00AC_h7CD8 asm("D_801E00AC");
extern s32 D_801E00B0_h7CD8 asm("D_801E00B0");
extern s16 D_801E01D0_h7CD8 asm("D_801E01D0");
extern It_h7CD8 *D_801E01C8_h7CD8 asm("D_801E01C8");
extern s32 D_801DFD98_h7CD8 asm("D_801DFD98");
extern s32 D_801E01B8_h7CD8 asm("D_801E01B8");
extern s32 D_801E01C4_h7CD8 asm("D_801E01C4");
extern s32 D_801DFD70_h7CD8 asm("D_801DFD70");
#define CUR_h7CD8 (({ Tr_h7CD8 *t = D_801E00A4_h7CD8; t + D_801DFD7C_h7CD8; })[0]) /* FAKE: base before index */
/* One frame of the element trading screen. */
void func_801D7CD8(void) {
    char buf[8];
    s32 n, id, v;
    u8 *p;
    s32 x = 0x14;
    s32 y = 0x20;

    func_801D7678_h7CD8(D_801DFD80_h7CD8, 0);
    func_801D73CC_h7CD8();
    n = func_801D711C_h7CD8(D_801E01BC_h7CD8);
    if (n < CUR_h7CD8.h2) {
        func_801DCEB8_h7CD8(func_801DDE90_h7CD8(D_800E6968_h7CD8, 0x8C), 0x53, 0x14E, 0x808080);
        func_80029684_h7CD8(buf, D_801DF498_h7CD8, CUR_h7CD8.h2 - n);
        func_801DDCF0_h7CD8(0x26, 0x14E, buf, D_8007EE0C_h7CD8 + 0x14, 0x808080);
    } else {
        func_801DCEB8_h7CD8(func_801DDE90_h7CD8(D_800E6968_h7CD8, 0x8D), 0x26, 0x14E, 0x808080);
    }
    switch (D_801E00A8_h7CD8) {
    case 0:
        func_801DDF5C_h7CD8(x, y + D_801DFD80_h7CD8 * 24 + 0x18, 1, D_8007EE0C_h7CD8 + 0x10);
        func_801DCEB8_h7CD8(func_801DDE90_h7CD8(D_800E6968_h7CD8, 0xA), D_801DFD74_h7CD8, D_801DFD78_h7CD8, 0x808080);
        if ((D_8007E9E8_h7CD8.h6 & 0x1000) && D_801E00AC_h7CD8 >= 0xB) {
            func_801DF3C4_h7CD8(1);
            D_801E00AC_h7CD8 = 0xB;
            if (--D_801DFD80_h7CD8 < 0) {
                if (--D_801E00B0_h7CD8 >= 0) {
                    D_801E00AC_h7CD8 = 0;
                    func_800DC5B0_h7CD8();
                } else {
                    D_801E00B0_h7CD8 = 0;
                }
                D_801DFD80_h7CD8 = 0;
            }
        }
        if ((D_8007E9E8_h7CD8.h6 & 0x4000) && D_801E00AC_h7CD8 >= 0xB) {
            func_801DF3C4_h7CD8(1);
            D_801E00AC_h7CD8 = 0xB;
            if (++D_801DFD80_h7CD8 >= 0xB) {
                D_801E00B0_h7CD8++;
                v = D_801E01D0_h7CD8 - 0xB;
                if (D_801E00B0_h7CD8 <= v) {
                    D_801E00AC_h7CD8 = 0;
                    func_800DC4FC_h7CD8();
                } else {
                    D_801E00B0_h7CD8 = v;
                }
                D_801DFD80_h7CD8 = 0xA;
            } else if (func_801D6D30_h7CD8() == 0) {
                D_801DFD80_h7CD8--;
            }
        }
        if ((D_8007E9E8_h7CD8.h6 & 0x20) && D_801E00AC_h7CD8 >= 0xB) {
            func_801DF3C4_h7CD8(8);
            if (CUR_h7CD8.b1 == 0 || (CUR_h7CD8.b1 & D_801E01C8_h7CD8[func_801D6D30_h7CD8()].b5)) {
                if (n < CUR_h7CD8.h2) {
                    id = func_801D6CB0_h7CD8(func_801D6D30_h7CD8());
                    p = &D_801E01BC_h7CD8[D_801E00B0_h7CD8 + D_801DFD80_h7CD8];
                    if (id != *p) {
                        (*p)++;
                    }
                    if (func_801D711C_h7CD8(D_801E01BC_h7CD8) >= CUR_h7CD8.h2) {
                        D_801DFD98_h7CD8 = 0;
                        D_801E00A8_h7CD8 = 1;
                        D_801E01B8_h7CD8 = 0;
                    }
                }
            }
        }
        if (D_8007E9E8_h7CD8.h2 & 0x40) {
            func_801DF3C4_h7CD8(6);
            func_801D6FC8_h7CD8(D_801E00A4_h7CD8, D_801E01C4_h7CD8);
            func_800DC498_h7CD8(0x20, 0x10);
            func_800DC624_h7CD8();
            D_801E00AC_h7CD8 = 0;
            D_801DFD70_h7CD8 = 1;
        }
        break;
    case 1:
        D_801DFD98_h7CD8++;
        func_801DDF5C_h7CD8(D_801DFD74_h7CD8, D_801DFD78_h7CD8 + ({ s32 t = D_801E01B8_h7CD8 * 16; t + 0x16; } /* FAKE: load order */), 1, D_8007EE0C_h7CD8 + 0x10);
        func_801DCEB8_h7CD8(func_801DDE90_h7CD8(D_800E6968_h7CD8, 0xB), D_801DFD74_h7CD8, D_801DFD78_h7CD8, 0x808080);
        if (D_8007E9E8_h7CD8.h6 & 0x5000) {
            func_801DF3C4_h7CD8(1);
            D_801E01B8_h7CD8 = (D_801E01B8_h7CD8 + 1) & 1;
        }
        if ((D_8007E9E8_h7CD8.h2 & 0x20) && D_801DFD98_h7CD8 >= 0x1F) {
            if (D_801E01B8_h7CD8 == 0) {
                func_801D6F30_h7CD8(D_801E01BC_h7CD8);
                func_800DDDA8_h7CD8(func_801D6D74_h7CD8());
                func_801DF3C4_h7CD8(0x1B);
            } else {
                func_801DF3C4_h7CD8(8);
            }
            func_801D70FC_h7CD8(D_801E01BC_h7CD8);
            D_801E00A8_h7CD8 = 0;
        }
        if (D_8007E9E8_h7CD8.h2 & 0x40) {
            func_801D70FC_h7CD8(D_801E01BC_h7CD8);
            func_801DF3C4_h7CD8(6);
            D_801E00A8_h7CD8 = 0;
        }
        break;
    }
}

extern s32 D_801DFE30_h82D8 asm("D_801DFE30");
extern s32 D_8007EE0C_h82D8 asm("D_8007EE0C");
extern void func_801DDEA4_h82D8(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_800E6968_h82D8 asm("D_800E6968");
extern char *func_801DDE90_h82D8(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h82D8(char *, s32, s32, s32) asm("func_801DCEB8");
extern s32 D_801DFD7C_h82D8 asm("D_801DFD7C");
extern void func_801D7A64_h82D8(s32, s32) asm("func_801D7A64");
extern void func_801D73CC_h82D8() asm("func_801D73CC");
extern s32 D_801DFD74_h82D8 asm("D_801DFD74");
extern s32 D_801DFD78_h82D8 asm("D_801DFD78");
extern void func_801DDF5C_h82D8(s32, s32, s32, s32) asm("func_801DDF5C");
extern u16 D_8007E9EE_h82D8 asm("D_8007E9EE");
extern u16 D_8007E9EA_h82D8 asm("D_8007E9EA");
extern s32 D_801E00AC_h82D8 asm("D_801E00AC");
extern void func_801DF3C4_h82D8(s32) asm("func_801DF3C4");
extern s16 D_801E01D0_h82D8 asm("D_801E01D0");
extern void func_801D7044_h82D8(s32) asm("func_801D7044");
extern s32 D_801E01C0_h82D8 asm("D_801E01C0");
extern void func_800DC498_h82D8(s32, s32) asm("func_800DC498");
extern void func_800DC624_h82D8() asm("func_800DC624");
extern s32 D_801DFD70_h82D8 asm("D_801DFD70");
extern s32 D_801E00A8_h82D8 asm("D_801E00A8");
extern s32 D_801E00B0_h82D8 asm("D_801E00B0");
extern s32 D_801E01BC_h82D8 asm("D_801E01BC");
extern void func_801D70FC_h82D8(s32) asm("func_801D70FC");
void func_801D82D8(void) {
    func_801D7A64_h82D8(D_801DFD7C_h82D8, 0);
    func_801D73CC_h82D8();
    func_801DCEB8_h82D8(func_801DDE90_h82D8(D_800E6968_h82D8, 9), D_801DFD74_h82D8, D_801DFD78_h82D8, 0x808080);
    func_801DDF5C_h82D8(0x1E, D_801DFD7C_h82D8 * 18 + 0x46, 1, D_8007EE0C_h82D8 + 0x10);
    if ((D_8007E9EE_h82D8 & 0x1000) && D_801E00AC_h82D8 >= 0x10) {
        D_801DFD7C_h82D8--;
        if (D_801DFD7C_h82D8 < 0) {
            D_801DFD7C_h82D8 = 0;
        }
        D_801E00AC_h82D8 = 0x10;
        func_801DF3C4_h82D8(1);
    }
    if ((D_8007E9EE_h82D8 & 0x4000) && D_801E00AC_h82D8 >= 0x10) {
        D_801DFD7C_h82D8++;
        if (D_801E01D0_h82D8 - 1 < D_801DFD7C_h82D8) {
            D_801DFD7C_h82D8 = D_801E01D0_h82D8 - 1;
        }
        D_801E00AC_h82D8 = 0x10;
        func_801DF3C4_h82D8(1);
    }
    if ((D_8007E9EA_h82D8 & 0x20) && D_801E00AC_h82D8 >= 0x10) {
        func_801DF3C4_h82D8(8);
        func_801D7044_h82D8(D_801E01C0_h82D8);
        func_800DC498_h82D8(0x20, 0xB);
        func_800DC624_h82D8();
        D_801DFD70_h82D8 = 2;
        D_801E00A8_h82D8 = 0;
        D_801E00AC_h82D8 = 0;
        D_801E00B0_h82D8 = 0;
        func_801D70FC_h82D8(D_801E01BC_h82D8);
    }
    if (D_8007E9EA_h82D8 & 0x40) {
        D_801DFD70_h82D8 = 0;
        func_801DF3C4_h82D8(6);
    }
}

typedef struct { u16 h0, h2; } Pd_h84CC;
extern s32 D_801DFE30_h84CC asm("D_801DFE30");
extern s32 D_8007EE0C_h84CC asm("D_8007EE0C");
extern void func_801DDEA4_h84CC(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_800E6968_h84CC asm("D_800E6968");
extern char *func_801DDE90_h84CC(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h84CC(char *, s32, s32, s32) asm("func_801DCEB8");
extern s32 D_801DFD70_h84CC asm("D_801DFD70");
extern void func_801D7CD8_h84CC() asm("func_801D7CD8");
extern void func_801D82D8_h84CC() asm("func_801D82D8");
extern s32 func_801DCC60_h84CC(char *) asm("func_801DCC60");
extern s32 D_801DFD74_h84CC asm("D_801DFD74");
extern s32 D_801DFD78_h84CC asm("D_801DFD78");
extern Pd_h84CC D_8007E9E8_h84CC asm("D_8007E9E8");
extern void func_801DF3C4_h84CC(s32) asm("func_801DF3C4");
extern void func_801D6FC8_h84CC(s32, s32) asm("func_801D6FC8");
extern s32 D_801E00A4_h84CC asm("D_801E00A4");
extern void func_800DC498_h84CC(s32, s32) asm("func_800DC498");
extern void func_800DC624_h84CC() asm("func_800DC624");
extern s32 D_801E00AC_h84CC asm("D_801E00AC");
extern s32 D_801DFD7C_h84CC asm("D_801DFD7C");
extern void func_8003D504_h84CC(s32) asm("func_8003D504");
extern s32 D_801E009C_h84CC asm("D_801E009C");
extern s32 D_801E01BC_h84CC asm("D_801E01BC");
extern s32 D_801E01C4_h84CC asm("D_801E01C4");
extern s32 D_801E01C0_h84CC asm("D_801E01C0");
extern s32 D_801E01C8_h84CC asm("D_801E01C8");
extern s32 D_801E01CC_h84CC asm("D_801E01CC");
extern s32 D_801E00A0_h84CC asm("D_801E00A0");
extern s32 D_801DFD44_h84CC asm("D_801DFD44");
extern void func_801DE288_h84CC(s32, s32, s32) asm("func_801DE288");
s32 func_801D84CC(void) {
    char *s;

    switch (D_801DFD70_h84CC) {
    case 2:
        func_801D7CD8_h84CC();
        break;
    case 1:
        func_801D82D8_h84CC();
        break;
    case 0:
        func_801DDEA4_h84CC(0x114, 0x84, D_801DFE30_h84CC, 0x77, D_8007EE0C_h84CC + 0x14, 0, 0x808080);
        s = func_801DDE90_h84CC(D_800E6968_h84CC, 0x99);
        func_801DCEB8_h84CC(s, (0xB8 - func_801DCC60_h84CC(func_801DDE90_h84CC(D_800E6968_h84CC, 0x92))) / 2 + 0x114, 0x92, 0x808080);
        func_801DCEB8_h84CC(func_801DDE90_h84CC(D_800E6968_h84CC, 8), D_801DFD74_h84CC, D_801DFD78_h84CC, 0x808080);
        if (D_8007E9E8_h84CC.h2 & 0x20) {
            func_801DF3C4_h84CC(8);
            func_801D6FC8_h84CC(D_801E00A4_h84CC, D_801E01C4_h84CC);
            func_800DC498_h84CC(0x20, 0x10);
            func_800DC624_h84CC();
            D_801E00AC_h84CC = 0;
            D_801DFD70_h84CC = 1;
            D_801DFD7C_h84CC = 0;
        }
        if (D_8007E9E8_h84CC.h2 & 0x40) {
            func_801DF3C4_h84CC(6);
            func_8003D504_h84CC(D_801E009C_h84CC);
            func_8003D504_h84CC(D_801E01BC_h84CC);
            func_8003D504_h84CC(D_801E01C4_h84CC);
            func_8003D504_h84CC(D_801E01C0_h84CC);
            func_8003D504_h84CC(D_801E01C8_h84CC);
            func_8003D504_h84CC(D_801E01CC_h84CC);
            func_8003D504_h84CC(D_801E00A0_h84CC);
            return 1;
        }
        break;
    }
    func_801DE288_h84CC(D_801DFD44_h84CC, D_8007EE0C_h84CC + 0x18, 4);
    return 0;
}

/* near-twin of func_801D2C74 (0 immediates changed) */
s32 DrawOTag_801D2C74_b740(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74_b740(s32) asm("DrawSync");
s32 GetODE_801D2C74_b740(void) asm("GetODE");
s32 PutDispEnv_801D2C74_b740(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74_b740(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74_b740(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74_b740[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74_1DFD04_b740 asm("D_801DFD04");
extern volatile s32 D_801D6208_801D2C74_1DFDA0_b740 asm("D_801DFDA0");
extern s32 D_801D620C_801D2C74_1DFDA4_b740 asm("D_801DFDA4");
extern s32 D_801D6214_801D2C74_1DFDAC_b740 asm("D_801DFDAC");
extern u8 *D_801D63D4_801D2C74_1E0298_b740 asm("D_801E0298");
/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D8720(void) {
    s32 field;

    if (D_801D61B0_801D2C74_1DFD04_b740 != 0 || DrawSync_801D2C74_b740(1) != 0) {
        D_801D6208_801D2C74_1DFDA0_b740 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74_b740();
    } while (D_801D620C_801D2C74_1DFDA4_b740 == field);
    D_801D620C_801D2C74_1DFDA4_b740 = field;
    PutDispEnv_801D2C74_b740(D_801D63D4_801D2C74_1E0298_b740 + 0x5C);
    PutDrawEnv_801D2C74_b740(D_801D63D4_801D2C74_1E0298_b740);
    if (D_801D6208_801D2C74_1DFDA0_b740 != 0) {
        DrawOTag_801D2C74_b740(D_801D63D4_801D2C74_1E0298_b740 + 0x46C);
        D_801D6214_801D2C74_1DFDAC_b740 = VSync_801D2C74_b740(1);
        D_801D6208_801D2C74_1DFDA0_b740 = 0;
        return;
    }
    if (D_801D63D4_801D2C74_1E0298_b740 == D_8007EE88_801D2C74_b740) {
        DrawOTag_801D2C74_b740(D_8007EE88_801D2C74_b740 + 0x44FC);
    } else {
        DrawOTag_801D2C74_b740(D_8007EE88_801D2C74_b740 + 0x46C);
    }
    D_801D6214_801D2C74_1DFDAC_b740 = VSync_801D2C74_b740(1);
}

s32 VSync_b67(s32) asm("VSync");
extern s32 D_801DFDA8_b67 asm("D_801DFDA8");
extern s32 D_801DFDAC_b67 asm("D_801DFDAC");

void func_801D8814(void) {
    D_801DFDA8_b67 = VSync_b67(1) - D_801DFDAC_b67;
}

typedef struct { s16 x, y, w, h; } Rc_h8844;
typedef struct { s16 h0, h2, h4, h6; u8 p[0x54]; Rc_h8844 disp, scr; s32 pad; u32 ot[0x1008]; } Db_h8844;
typedef struct { s32 m[8]; } Mx_h8844;
extern void func_801D8844_h8844(void) asm("func_801D8844");
extern void func_8004582C_h8844(s32) asm("func_8004582C");
extern s32 func_80044924_h8844(s32) asm("func_80044924");
extern s32 func_8003D8F4_h8844(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h8844(s32, s32, s32) asm("func_80045F14");
extern s32 func_80044EE0_h8844(s32) asm("func_80044EE0");
extern s32 D_801E029C_h8844 asm("D_801E029C");
extern s32 D_801E02A0_h8844 asm("D_801E02A0");
extern s32 D_801E02A4_h8844 asm("D_801E02A4");
extern void func_80041AEC_h8844(s32) asm("func_80041AEC");
extern void func_80042004_h8844(s32) asm("func_80042004");
extern void func_80041FD4_h8844(s32) asm("func_80041FD4");
extern s32 func_80041F0C_h8844(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h8844(s32) asm("func_80041F6C");
extern void func_801D8720_h8844(void) asm("func_801D8720");
extern void func_801D8814_h8844(void) asm("func_801D8814");
extern s32 D_801DFD9C_h8844 asm("D_801DFD9C");
extern void func_801DC6A8_h8844(void) asm("func_801DC6A8");
extern void ClearOTagR_h8844(u32 *, s32) asm("ClearOTagR");
extern Db_h8844 D_8007EE88_h8844[2] asm("D_8007EE88");
extern Db_h8844 *D_801E0298_h8844 asm("D_801E0298");
extern void DrawSync_h8844(s32) asm("DrawSync");
extern volatile s32 D_801DFD04_h8844 asm("D_801DFD04");
extern s32 DrawSyncCallback_h8844() asm("DrawSyncCallback");
extern void VSync_h8844(s32) asm("VSync");
extern s32 GetODE_h8844(void) asm("GetODE");
extern volatile s32 D_801DFDA4_h8844 asm("D_801DFDA4");
extern void func_8003F920_h8844(void **) asm("func_8003F920");
extern void SetDispMask_h8844(s32) asm("SetDispMask");
extern void func_8003CC2C_h8844(s32) asm("func_8003CC2C");
extern u32 *D_8007EE0C_h8844 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h8844 asm("D_8007EDFC");
extern void func_800307F8_h8844(u32 *) asm("func_800307F8");
extern void func_80032FAC_h8844(Mx_h8844 *) asm("func_80032FAC");
extern void func_8003E444_h8844(void) asm("func_8003E444");
extern void func_801DED8C_h8844(u32 *) asm("func_801DED8C");
extern void func_801DEF10_h8844(s32, s32, s32, u32 *) asm("func_801DEF10");
extern s32 func_801DBDE4_h8844(s32) asm("func_801DBDE4");
extern void func_800DDF50_h8844(s32, s32, s32) asm("func_800DDF50");
extern s32 D_801DFE30_h8844[] asm("D_801DFE30");
extern void func_80030680_h8844(void) asm("func_80030680");
extern volatile s32 D_801DFDA0_h8844 asm("D_801DFDA0");
extern void func_8003F8C4_h8844(void **) asm("func_8003F8C4");
extern void ResetGraph_h8844(s32) asm("ResetGraph");
extern void func_8003CCB0_h8844(void) asm("func_8003CCB0");
void func_801D8844_h8844(void) {
    s32 pad[2];
    Mx_h8844 m = {{0x1000, 0, 0x1000, 0, 0x1000, 0, 0x1F4, 0x200}};
    void *cb;
    s32 n, i, md, p, old;

    func_8004582C_h8844(9);
    D_801E029C_h8844 = func_8003D8F4_h8844(func_80044924_h8844(0xB), 0, 6);
    func_80045F14_h8844(0xB, D_801E029C_h8844, 0);
    func_80044EE0_h8844(0);
    D_801E02A0_h8844 = func_8003D8F4_h8844(func_80044924_h8844(0xC3), 0, 6);
    func_80045F14_h8844(0xC3, D_801E02A0_h8844, 0);
    func_80044EE0_h8844(0);
    func_80041AEC_h8844(D_801E02A0_h8844);
    func_80042004_h8844(D_801E02A0_h8844);
    func_80041FD4_h8844(D_801E02A0_h8844);
    n = 0;
    md = 0;
    p = func_80041F0C_h8844(3, 0x65636166);
    if (p) D_801E02A4_h8844 = func_80041F6C_h8844(p);
    cb = func_801D8720_h8844;
    D_801DFD9C_h8844 = 0;
    func_801DC6A8_h8844();
    ClearOTagR_h8844(D_8007EE88_h8844[0].ot, 0x1008);
    ClearOTagR_h8844(D_8007EE88_h8844[1].ot, 0x1008);
    D_801E0298_h8844 = &D_8007EE88_h8844[0];
    DrawSync_h8844(0);
    D_801DFD04_h8844 = 0;
    old = DrawSyncCallback_h8844(func_801D8814_h8844);
    VSync_h8844(0);
    D_801DFDA4_h8844 = GetODE_h8844() == 0;
    func_8003F920_h8844(&cb);
    while (1) {
        if (n >= 3) SetDispMask_h8844(1);
        i = n & 1;
        D_801E0298_h8844 = &D_8007EE88_h8844[i];
        ClearOTagR_h8844(D_801E0298_h8844->ot, 0x100);
        func_8003CC2C_h8844(i);
        D_8007EE0C_h8844 = D_801E0298_h8844->ot;
        D_8007EDFC_h8844 = D_801E0298_h8844->ot;
        func_800307F8_h8844(&D_801E0298_h8844->ot[2]);
        func_80032FAC_h8844(&m);
        func_8003E444_h8844();
        func_801DED8C_h8844(D_8007EE0C_h8844 + 0xFF);
        if (md != 6) {
            func_801DEF10_h8844(0x48, 0x187, 0x1000, D_8007EE0C_h8844 + 9);
            func_801DEF10_h8844(0xD9, -0x10, 0xCCC, D_8007EE0C_h8844 + 9);
        }
        if (func_801DBDE4_h8844(0)) break;
        func_800DDF50_h8844(D_8007EE88_h8844[0].h0, D_8007EE88_h8844[0].h2, D_801DFE30_h8844[0]);
        func_80030680_h8844();
        D_801DFDA0_h8844 = 1;
        while (D_801DFDA0_h8844);
        VSync_h8844(1);
        n++;
    }
    DrawSync_h8844(0);
    func_8003F8C4_h8844(&cb);
    DrawSyncCallback_h8844(old);
    DrawSync_h8844(0);
    ResetGraph_h8844(1);
    func_8003CCB0_h8844();
}

extern void func_801D8B80_h8B80(s32) asm("func_801D8B80");
extern void func_800DC8C8_h8B80() asm("func_800DC8C8");
extern void func_800DC8E8_h8B80(char *, s32) asm("func_800DC8E8");
extern s32 D_801DFDCC_h8B80 asm("D_801DFDCC");
void func_801D8B80_h8B80(s32 a) {
    func_800DC8C8_h8B80();
    switch (a) {
    case 0:
        func_800DC8E8_h8B80("\x82\xC7\x82\xF1\x82\xC8\x82\xB2\x97\x70\x8C\x8F\x82\xC5\x82\xB7\x82\xA9\x81\x48", 0x40);
        break;
    case 1:
        func_800DC8E8_h8B80("\x89\xBD\x82\xF0", 0x40);
        func_800DC8E8_h8B80("\x92\x62\x91\xA2\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 2:
        func_800DC8E8_h8B80("\x89\xBD\x82\xF0", 0x40);
        func_800DC8E8_h8B80("\x95\xAA\x89\xF0\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 3:
        func_800DC8E8_h8B80("\x89\xBD\x82\xF0", 0x40);
        func_800DC8E8_h8B80("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 16:
        switch (D_801DFDCC_h8B80) {
        case 0:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40);
            break;
        case 1:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40);
            break;
        case 2:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40);
            break;
        }
        func_800DC8E8_h8B80("\x8D\xEC\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 17:
        func_800DC8E8_h8B80("\x92\x62\x91\xA2\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x40);
        func_800DC8E8_h8B80("\x81\x40\x81\x40\x82\xCD\x82\xA2", 0x41);
        func_800DC8E8_h8B80("\x81\x40\x81\x40\x82\xA2\x82\xA2\x82\xA6", 0x42);
        break;
    case 18:
        switch (D_801DFDCC_h8B80) {
        case 0:
            func_800DC8E8_h8B80("\x82\xBB\x82\xCC\x95\x90\x8A\xED\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40);
            break;
        case 1:
            func_800DC8E8_h8B80("\x82\xBB\x82\xCC\x96\x68\x8B\xEF\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40);
            break;
        case 2:
            func_800DC8E8_h8B80("\x82\xBB\x82\xEA\x82\xF0\x8D\xEC\x82\xE9\x82\xC9\x82\xCD\x81\x41", 0x40);
            break;
        }
        func_800DC8E8_h8B80("\x91\x66\x8D\xDE\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x42", 0x41);
        break;
    case 19:
        func_800DC8E8_h8B80("\x82\xA8\x8B\xE0\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x49", 0x40);
        break;
    case 20:
        func_800DC8E8_h8B80("\x82\xCD\x82\xA2\x81\x41\x82\x50\x92\x9A\x82\xA0\x82\xAA\x82\xE8\x81\x49", 0x40);
        func_800DC8E8_h8B80("\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB5\x82\xBD\x81\x42", 0x41);
        break;
    case 32:
        switch (D_801DFDCC_h8B80) {
        case 0:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40);
            break;
        case 1:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40);
            break;
        case 2:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40);
            break;
        }
        func_800DC8E8_h8B80("\x95\xAA\x89\xF0\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 33:
        func_800DC8E8_h8B80("\x95\xAA\x89\xF0\x82\xB5\x82\xC4\x82\xE0\x82\xA2\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48", 0x40);
        func_800DC8E8_h8B80("\x81\x40\x81\x40\x82\xCD\x82\xA2", 0x41);
        func_800DC8E8_h8B80("\x81\x40\x81\x40\x82\xA2\x82\xA2\x82\xA6", 0x42);
        break;
    case 34:
        func_800DC8E8_h8B80("\x91\x95\x94\xF5\x92\x86\x82\xCC\x82\xE0\x82\xCC\x82\xCD", 0x40);
        func_800DC8E8_h8B80("\x95\xAA\x89\xF0\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x82\xE6", 0x41);
        break;
    case 35:
        func_800DC8E8_h8B80("\x82\xA8\x8B\xE0\x82\xAA\x91\xAB\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xE6\x81\x49", 0x40);
        break;
    case 36:
        func_800DC8E8_h8B80("\x82\xCD\x82\xA2\x81\x41\x82\x50\x92\x9A\x82\xA0\x82\xAA\x82\xE8\x81\x49", 0x40);
        func_800DC8E8_h8B80("\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB5\x82\xBD\x81\x42", 0x41);
        func_800DC8E8_h8B80("", 0x42);
        func_800DC8E8_h8B80("\x82\x58\x82\x58\x8C\xC2\x88\xC8\x8F\xE3\x82\xCC", 0x43);
        func_800DC8E8_h8B80("\x8E\x9D\x82\xBF\x82\xAB\x82\xEA\x82\xC8\x82\xA2\x91\x66\x8D\xDE\x82\xCD", 0x44);
        func_800DC8E8_h8B80("\x89\xBA\x8E\xE6\x82\xE8\x82\xB5\x82\xC4\x82\xA8\x82\xAB\x82\xDC\x82\xB5\x82\xBD\x82\xE6\x81\x42", 0x45);
        break;
    case 48:
        switch (D_801DFDCC_h8B80) {
        case 0:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x95\x90\x8A\xED\x82\xF0", 0x40);
            break;
        case 1:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x96\x68\x8B\xEF\x82\xF0", 0x40);
            break;
        case 2:
            func_800DC8E8_h8B80("\x82\xC7\x82\xCC\x83\x41\x83\x4E\x83\x5A\x83\x54\x83\x8A\x81\x5B\x82\xF0", 0x40);
            break;
        }
        func_800DC8E8_h8B80("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 49:
        func_800DC8E8_h8B80("\x82\xA2\x82\xAD\x82\xC2", 0x40);
        func_800DC8E8_h8B80("\x94\x84\x82\xE8\x82\xDC\x82\xB7\x82\xA9\x81\x48", 0x41);
        break;
    case 50:
        func_800DC8E8_h8B80("\x91\x95\x94\xF5\x92\x86\x82\xCC\x82\xE0\x82\xCC\x82\xCD", 0x40);
        func_800DC8E8_h8B80("\x89\xBA\x8E\xE6\x82\xE8\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42\0\0\0", 0x41); /* FAKE: the extra NULs pad .rodata so that the jump table lands 4 bytes later */
        break;
    }
}

extern s32 func_80044924_h8F48(s32) asm("func_80044924");
extern void *func_8003D8F4_h8F48(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h8F48(s32, void *, s32) asm("func_80045F14");
extern s32 func_80044EE0_h8F48(s32) asm("func_80044EE0");
extern void func_8004582C_h8F48(s32) asm("func_8004582C");
extern void *D_801E045C_h8F48 asm("D_801E045C");
extern s32 D_801E02AC_h8F48 asm("D_801E02AC");
extern void *D_801E02B4_h8F48 asm("D_801E02B4");
extern void *D_801E02B8_h8F48 asm("D_801E02B8");
extern void *D_801E02A8_h8F48 asm("D_801E02A8");
extern s32 D_801DFDC8_h8F48 asm("D_801DFDC8");
extern s32 D_801E0348_h8F48 asm("D_801E0348");
extern s32 D_801E0350_h8F48 asm("D_801E0350");
extern s32 D_801E02B0_h8F48 asm("D_801E02B0");
extern s32 D_800E21EC_h8F48 asm("D_800E21EC");
extern void func_801D8B80_h8F48(s32) asm("func_801D8B80");
void func_801D8F48(void) {
    D_801E045C_h8F48 = func_8003D8F4_h8F48(0x300, 0, 6);
    func_8004582C_h8F48(9);
    D_801E02AC_h8F48 = (s32) func_8003D8F4_h8F48(func_80044924_h8F48(0xBF), 0, 6);
    func_80045F14_h8F48(0xBF, (void *)D_801E02AC_h8F48, 0);
    D_801E02B4_h8F48 = func_8003D8F4_h8F48(func_80044924_h8F48(0xC0), 0, 6);
    func_80045F14_h8F48(0xC0, D_801E02B4_h8F48, 0);
    D_801E02B8_h8F48 = func_8003D8F4_h8F48(func_80044924_h8F48(0xA), 0, 6);
    func_80045F14_h8F48(0xA, D_801E02B8_h8F48, 0);
    D_801E02A8_h8F48 = func_8003D8F4_h8F48(func_80044924_h8F48(8), 0, 6);
    func_80045F14_h8F48(8, D_801E02A8_h8F48, 0);
    func_80044EE0_h8F48(0);
    D_801DFDC8_h8F48 = 0;
    D_801E0348_h8F48 = 0;
    D_801E0350_h8F48 = 0;
    D_801E02B0_h8F48 = D_801E02AC_h8F48 + (D_800E21EC_h8F48 << 7);
    func_801D8B80_h8F48(0);
}

typedef struct { s32 w[3]; } Buf_h9088;
extern u8 *D_8007EE0C_h9088 asm("D_8007EE0C");
extern s32 D_801DFE30_h9088 asm("D_801DFE30");
void func_80029684_h9088(char *, char *, s32) asm("func_80029684");
void func_801DDCC8_h9088(s32, s32, char *, u8 *) asm("func_801DDCC8");
void func_801DDEA4_h9088(s32, s32, s32, s32, u8 *, s32, s32) asm("func_801DDEA4");
const Buf_h9088 D_801DF778 = {0x20202020, 0x20202020, 0x202020};
const char D_801DF784[] = "%3d";
const char D_801DF788[] = "%03d";
/* Draw a number of up to nine digits with thousands separators, then the currency label. */
void func_801D9088(s32 x, s32 y, s32 n) {
    char s0[8], s1[8], s2[8];
    Buf_h9088 u = D_801DF778;
    s32 lo, mid, hi;
    s32 unused[2];

    lo = n % 1000;
    n /= 1000;
    mid = n % 1000;
    n /= 1000;
    hi = n % 1000;
    if (mid == 0 && hi == 0) {
        func_80029684_h9088(s0, (char *)D_801DF784, lo);
    } else {
        func_80029684_h9088(s0, (char *)D_801DF788, lo);
    }
    if (hi == 0) {
        func_80029684_h9088(s1, (char *)D_801DF784, mid);
    } else {
        func_80029684_h9088(s1, (char *)D_801DF788, mid);
    }
    func_80029684_h9088(s2, (char *)D_801DF784, hi);
    ((char *)&u)[8] = s0[0]; ((char *)&u)[8+1] = s0[1]; ((char *)&u)[8+2] = s0[2];
    if (mid > 0 || hi > 0) {
        ((char *)&u)[7] = ',';
        ((char *)&u)[4] = s1[0]; ((char *)&u)[4+1] = s1[1]; ((char *)&u)[4+2] = s1[2];
    }
    if (hi > 0) {
        ((char *)&u)[3] = ',';
        ((char *)&u)[0] = s2[0]; ((char *)&u)[0+1] = s2[1]; ((char *)&u)[0+2] = s2[2];
    }
    func_801DDCC8_h9088(x, y, ((char *)&u), D_8007EE0C_h9088 + 0x10);
    func_801DDEA4_h9088(x + 0x58, y, D_801DFE30_h9088, 0x21, D_8007EE0C_h9088 + 0x10, 0, 0x808080);
}

typedef struct { u8 p[0x20]; u16 eq[5]; u8 p2[0xCC - 0x2A]; } Ch_h9290;
extern Ch_h9290 D_8006EBC8_h9290[] asm("D_8006EBC8");
/* How many of a character's five equipment slots hold this item. */
s32 func_801D9290(s32 who, s32 id) {
    s32 n = 0;

    if (D_8006EBC8_h9290[who].eq[0] == id) {
        n++;
    }
    if (D_8006EBC8_h9290[who].eq[1] == id) {
        n++;
    }
    if (D_8006EBC8_h9290[who].eq[2] == id) {
        n++;
    }
    if (D_8006EBC8_h9290[who].eq[3] == id) {
        n++;
    }
    if (D_8006EBC8_h9290[who].eq[4] == id) {
        n++;
    }
    return n;
}

s32 func_800DCA30_b68(s32) asm("func_800DCA30");
s32 func_801D9290_b68(s32, s32) asm("func_801D9290");

s32 func_801D9310(s32 arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        if (func_800DCA30_b68(var_s0) != 0) {
            var_s1 += func_801D9290_b68(var_s0, arg0);
        }
        var_s0 += 1;
    } while (var_s0 < 0x2C);
    return var_s1;
}

typedef struct { u8 pad[0x2718]; u16 a[0x180]; u8 b[0x180]; } S9374;
extern S9374 D_8006EBC8_hm9374 asm("D_8006EBC8");
s32 func_801D9374(s32 a0) { s32 r = 0; s32 i; for (i = 0; i < 0x180; i++) { if (D_8006EBC8_hm9374.a[i] == a0) { r = D_8006EBC8_hm9374.b[i]; break; } } return r; }

/* near-twin of func_801D3B2C (0 immediates changed) */
extern s32 D_801DFEAC_b2_1E0350_b706 asm("D_801E0350");
extern s32 D_801DFD28_b2_1DFDD8_b706 asm("D_801DFDD8");
extern s16 *D_801DFFB8_b2_1E045C_b706 asm("D_801E045C");
/* Entry base+offset of the s16 table, with -1 (unused) read as 0. */
s32 func_801D93C0(void) {
    s32 v = D_801DFFB8_b2_1E045C_b706[D_801DFEAC_b2_1E0350_b706 + D_801DFD28_b2_1DFDD8_b706];

    if (v == -1) {
        v = 0;
    }
    return v;
}

typedef struct { u8 pad[8]; s16 v; s16 pad2; } S9404;
extern u8 *D_801E02B4_hm9404 asm("D_801E02B4"); extern S9404 *D_801E02B8_hm9404 asm("D_801E02B8"); s32 func_801D93C0_hm9404(void) asm("func_801D93C0");
s32 func_801D9404(void) { s32 tot = 0, last = 0, i, x; for (i = 0; i < 0x20; i++) { u8 *p = D_801E02B4_hm9404; s32 k = func_801D93C0_hm9404() << 5; s32 v = p[i + k]; if (v != 0) { if (i < 7) last = i; tot += v; } } if (last == 0) { x = 1000; } else { x = D_801E02B8_hm9404[last].v * 10; } x /= 5; return x * tot; }

/* near-twin of func_801D6DA8 (0 immediates changed) */
extern s16 *D_801E01C0_b1_1E045C_b707 asm("D_801E045C");
/* Entry I of the s16 table, with -1 (unused) read as 0. */
s32 func_801D94F4(s32 i) {
    s32 v = D_801E01C0_b1_1E045C_b707[i];

    if (v == -1) {
        v = 0;
    }
    return v;
}

typedef struct { u8 pad[0xA]; u8 b; u8 pad2; } S9520;
extern s16 D_801E0460_hm9520 asm("D_801E0460"); extern S9520 *D_801E02B8_hm9520 asm("D_801E02B8");
void func_801D9520(s16 *a0, s16 *a1, s32 a2) { s32 i; s32 m; D_801E0460_hm9520 = 0; m = -1; for (i = 0x17F; i >= 0; i--) a1[i] = m; for (i = 0; i < 0x40; i++, a0++) { s32 v = *a0; if (v == 0) break; if ((D_801E02B8_hm9520[v].b & 0xF) == a2) { a1[D_801E0460_hm9520] = *a0; D_801E0460_hm9520++; } } if (D_801E0460_hm9520 < 0xB) D_801E0460_hm9520 = 0xB; }

typedef struct { u8 p[0xA]; u8 bA, bB; } It_h95D4;
typedef struct { u8 p[0x20]; u16 h20, h22, h24, h26, h28; u8 p1[0xA2]; } Eq_h95D4;
typedef struct { Eq_h95D4 e[0x2C]; u8 p[0x408]; u16 h2718[0x180]; } Sv_h95D4;
extern s16 D_801E0460_h95D4 asm("D_801E0460");
extern Sv_h95D4 D_8006EBC8_h95D4 asm("D_8006EBC8");
extern It_h95D4 *D_801E02B8_h95D4 asm("D_801E02B8");
extern s32 D_801DFDC8_h95D4 asm("D_801DFDC8");
extern s32 func_800DCA30_h95D4(s32) asm("func_800DCA30");
s32 func_801D95D4(s16 *o, s32 m) {
    s32 v[4];
    s32 i, j, k, n, e;

    D_801E0460_h95D4 = 0;
    e = -1;
    for (i = 0x17F; i >= 0; i--) {
        o[i] = e;
    }
    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8_h95D4.h2718[i] != 0 && (D_801E02B8_h95D4[D_8006EBC8_h95D4.h2718[i]].bA & 0xF) == m) {
            if (D_801DFDC8_h95D4 == 0x20) {
                if (D_801E02B8_h95D4[D_8006EBC8_h95D4.h2718[i]].bB & 0x20) {
                    continue;
                }
            } else if (D_801DFDC8_h95D4 == 0x30) {
                if (D_801E02B8_h95D4[D_8006EBC8_h95D4.h2718[i]].bB & 0x80) {
                    continue;
                }
            }
            o[D_801E0460_h95D4] = D_8006EBC8_h95D4.h2718[i];
            D_801E0460_h95D4++;
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (func_800DCA30_h95D4(i) != 0) {
            switch (m) {
            case 0:
                v[0] = D_8006EBC8_h95D4.e[i].h20;
                n = 1;
                break;
            case 1:
                v[0] = D_8006EBC8_h95D4.e[i].h22;
                n = 1;
                break;
            case 2:
                v[0] = D_8006EBC8_h95D4.e[i].h24;
                v[1] = D_8006EBC8_h95D4.e[i].h26;
                v[2] = D_8006EBC8_h95D4.e[i].h28;
                n = 3;
                break;
            }
            for (j = 0; j < n; j++) {
                if (v[j] != 0 && !(D_801E02B8_h95D4[v[j]].bB & 0x20)) {
                    for (k = 0; k < D_801E0460_h95D4; k++) {
                        if (o[k] == v[j]) {
                            break;
                        }
                    }
                    if (k == D_801E0460_h95D4) {
                        D_801E0460_h95D4++;
                        o[k] = v[j];
                    }
                }
            }
        }
    }
    if (D_801E0460_h95D4 < 11) {
        D_801E0460_h95D4 = 11;
    }
}

s32 func_801DDEA4_801D9884(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9884 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9884 asm("D_801DFE90");

/* Draws glyph 10 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D9884(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9884(x, y, D_801DFE90_801D9884, 10, D_8007EE0C_801D9884 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9884(x + 8, y, D_801DFE90_801D9884, tens + 11, D_8007EE0C_801D9884 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9884(x + 0x10, y, D_801DFE90_801D9884, ones + 11, D_8007EE0C_801D9884 + 0x14, 0, arg3);
}

s32 func_801DDEA4_801D9988(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_8007EE0C_801D9988 asm("D_8007EE0C");
extern s32 D_801DFE90_801D9988 asm("D_801DFE90");

/* Draws glyph 2 at (x, y), then a two-digit number n: the tens digit (when non-zero) at x + 8 and
 * the units digit at x + 16 (digit glyphs start at 11). */
void func_801D9988(s32 x, s32 y, s32 n, s32 arg3) {
    s32 tens;
    s32 ones;

    tens = n / 10;
    ones = n - tens * 10;
    func_801DDEA4_801D9988(x, y, D_801DFE90_801D9988, 2, D_8007EE0C_801D9988 + 0x14, 0, arg3);
    if (tens != 0) {
        func_801DDEA4_801D9988(x + 8, y, D_801DFE90_801D9988, tens + 11, D_8007EE0C_801D9988 + 0x14, 0, arg3);
    }
    func_801DDEA4_801D9988(x + 0x10, y, D_801DFE90_801D9988, ones + 11, D_8007EE0C_801D9988 + 0x14, 0, arg3);
}

extern void func_80029684_h9A8C(char *, char *, s32) asm("func_80029684");
extern char D_801DF790_h9A8C[] asm("D_801DF790");
extern s32 D_8007EE0C_h9A8C asm("D_8007EE0C");
extern s32 D_801DFE30_h9A8C asm("D_801DFE30");
extern void func_801DDB60_h9A8C(s32, s32, char *, s32, s32) asm("func_801DDB60");
extern void func_801DDEA4_h9A8C(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
void func_801D9A8C(s32 x, s32 y, s32 a, s32 b, s32 c) {
    char buf[0x10];

    if (a != -1) {
        func_80029684_h9A8C(buf, D_801DF790_h9A8C, a);
        func_801DDB60_h9A8C(x, y + 2, buf, c, D_8007EE0C_h9A8C + 0x14);
    } else {
        func_801DDEA4_h9A8C(x + 2, y, D_801DFE30_h9A8C, 0x9E, D_8007EE0C_h9A8C + 0x14, 0, c);
    }
    func_801DDEA4_h9A8C(x + 0x10, y, D_801DFE30_h9A8C, 0x13, D_8007EE0C_h9A8C + 0x14, 0, c);
    func_80029684_h9A8C(buf, D_801DF790_h9A8C, b);
    func_801DDB60_h9A8C(x + 0x18, y + 2, buf, c, D_8007EE0C_h9A8C + 0x14);
}

typedef struct { s32 w0; u8 p[0x18]; s32 w1C; } Tx_h9BB0;
extern Tx_h9BB0 D_801DFE30_h9BB0 asm("D_801DFE30");
extern s32 D_8007EE0C_h9BB0 asm("D_8007EE0C");
extern s32 D_800E6968_h9BB0 asm("D_800E6968");
extern char D_801DF790_h9BB0[] asm("D_801DF790");
extern s32 D_801E0350_h9BB0 asm("D_801E0350");
extern s16 D_801E0460_h9BB0 asm("D_801E0460");
extern s32 D_801E034C_h9BB0 asm("D_801E034C");
extern void func_801DDEA4_h9BB0(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_801DDE90_h9BB0(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h9BB0(s32, s32, s32, s32) asm("func_801DCEB8");
extern s32 func_801D93C0_h9BB0(void) asm("func_801D93C0");
extern s32 func_801D9310_h9BB0(s32) asm("func_801D9310");
extern s32 func_801D9374_h9BB0(s32) asm("func_801D9374");
extern void func_80029684_h9BB0(u8 *, char *, s32) asm("func_80029684");
extern void func_801DDB60_h9BB0(s32, s32, u8 *, s32, s32) asm("func_801DDB60");
extern void func_800DDE50_h9BB0(s32, s32, s32, s32, s32) asm("func_800DDE50");
extern s32 func_801D94F4_h9BB0(s32) asm("func_801D94F4");
extern s32 func_801DDE48_h9BB0(s32, s32) asm("func_801DDE48");
extern void func_801DCA78_h9BB0(s32, s32, s32, s32) asm("func_801DCA78");
extern s32 func_800DC930_h9BB0(void) asm("func_800DC930");
extern void func_800DC63C_h9BB0(void) asm("func_800DC63C");
extern s32 func_800DC738_h9BB0(u8 *) asm("func_800DC738");
void func_801D9BB0(s32 a0) {
    u8 buf[0x38];
    u8 s[0x38];
    s32 i, x, y, r, t, m;

    func_801DDEA4_h9BB0(0x14, 0x20, D_801DFE30_h9BB0.w0, a0 + 0x9A, D_8007EE0C_h9BB0 + 0x14, 0, 0x808080);
    func_801DCEB8_h9BB0(func_801DDE90_h9BB0(D_800E6968_h9BB0, 0x8E), 0x1E, 0x144, 0x808080);
    func_801DCEB8_h9BB0(func_801DDE90_h9BB0(D_800E6968_h9BB0, 0x8F), 0x1E, 0x154, 0x808080);
    func_80029684_h9BB0(buf, D_801DF790_h9BB0, func_801D9310_h9BB0(func_801D93C0_h9BB0()));
    func_801DDB60_h9BB0(0xA0, 0x148, buf, 0x808080, D_8007EE0C_h9BB0 + 0x14);
    x = 0x14;
    func_80029684_h9BB0(buf, D_801DF790_h9BB0, func_801D9374_h9BB0(func_801D93C0_h9BB0()));
    func_801DDB60_h9BB0(0xA0, 0x158, buf, 0x808080, D_8007EE0C_h9BB0 + 0x14);
    if (D_801E0350_h9BB0 + 0xB < D_801E0460_h9BB0) {
        func_800DDE50_h9BB0(0xD2, 0x12E, 0, 1, D_801DFE30_h9BB0.w1C);
    }
    if (D_801E0350_h9BB0 > 0) {
        func_800DDE50_h9BB0(0xD2, 0x32, 1, 0, D_801DFE30_h9BB0.w1C);
    }
    i = 0;
    y = 0x20;
loop:
        t = y + 0x10;
        if (D_801E0350_h9BB0 + i < D_801E0460_h9BB0) {
        r = func_801D94F4_h9BB0(D_801E0350_h9BB0 + i);
        if (r > 0) {
            func_801DCA78_h9BB0(func_801DDE48_h9BB0(0, r), x + 0x30, t, 0x808080);
        }
        i++;
        y += 0x18;
        if (i < 0xB) {
            goto loop;
        }
    }
    if (func_800DC930_h9BB0() != 0 && D_801E034C_h9BB0 < 0xB) {
        func_800DC63C_h9BB0();
        func_800DC63C_h9BB0();
        s[0] = 0;
        if (func_800DC738_h9BB0(s) == 0) {
            D_801E034C_h9BB0 = 0xB;
        } else {
            D_801E034C_h9BB0 = D_801E034C_h9BB0 + 1;
        }
    }
}

extern s32 D_801DFDC8_h9E18 asm("D_801DFDC8");
extern s32 D_801DFE30_h9E18 asm("D_801DFE30");
extern s32 D_8007EE0C_h9E18 asm("D_8007EE0C");
extern void func_801DDEA4_h9E18(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_800E6968_h9E18 asm("D_800E6968");
extern s32 func_801DDE90_h9E18(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_h9E18(s32, s32, s32, s32) asm("func_801DCEB8");
extern s32 func_801D9404_h9E18(void) asm("func_801D9404");
extern void func_801D9088_h9E18(s32, s32, s32) asm("func_801D9088");
extern u8 *D_801E02B4_h9E18 asm("D_801E02B4");
extern s32 func_801D93C0_h9E18(void) asm("func_801D93C0");
extern s32 D_801E02C8_h9E18[] asm("D_801E02C8");
extern s32 func_801DDE48_h9E18(s32, s32) asm("func_801DDE48");
extern void func_801DCA78_h9E18(s32, s32, s32, s32) asm("func_801DCA78");
extern void func_801D9A8C_h9E18(s32, s32, s32, s32, s32) asm("func_801D9A8C");
void func_801D9E18(s32 f) {
    s32 i, n;
    s32 bx = 0xDC, by = 0x20;

    if (D_801DFDC8_h9E18 == 0x10) {
        func_801DDEA4_h9E18(0xDC, 0x20, D_801DFE30_h9E18, 0x9D, D_8007EE0C_h9E18 + 0x14, 0, 0x808080);
        func_801DCEB8_h9E18(func_801DDE90_h9E18(D_800E6968_h9E18, 0x91), 0x174, 0x1C, 0x808080);
        func_801D9088_h9E18(0x174, 0xD8, func_801D9404_h9E18());
        func_801DCEB8_h9E18(func_801DDE90_h9E18(D_800E6968_h9E18, 0x90), 0x154, 0xD4, 0x808080);
    } else {
        func_801DDEA4_h9E18(0xDC, 0x20, D_801DFE30_h9E18, 0x9F, D_8007EE0C_h9E18 + 0x14, 0, 0x808080);
        func_801DCEB8_h9E18(func_801DDE90_h9E18(D_800E6968_h9E18, 0x93), 0x134, 0x1C, 0x808080);
    }
    for (i = 0, n = 0; i < 0x20; i++) {
        u8 *q = D_801E02B4_h9E18;
        s32 c;
        q += i + func_801D93C0_h9E18() * 32;
        c = *q;
        if (c != 0) {
            s32 col = 0x808080;
            s32 x = (n & 1) * 0x90;
            s32 y = (n >> 1) * 0x18;
            s32 m = D_801E02C8_h9E18[i];
            if (m < c && D_801DFDC8_h9E18 == 0x10) {
                col = 0x303080;
            }
            func_801DCA78_h9E18(func_801DDE48_h9E18(0, i) + 1, bx + x + 4, by + y + 0x10, 0x808080);
            if (f == 0) {
                c = -1;
            }
            func_801D9A8C_h9E18(bx + x + 0x60, by + y + 0x10, c, m, col);
            n++;
        }
    }
}

extern s32 D_8006EBC8_b6 asm("D_8006EBC8");
u16 func_801DA074(s32 arg0)
{
  u8 *new_var;
  return *((u16 *) (new_var = ((u8 *) ((arg0 * 0xCC) + (new_var = &D_8006EBC8_b6))) + 0x20));
}

typedef struct { u8 pad0[0x22]; u16 val22; u8 pad24[0xCC - 0x24]; } Ent_801DA0A0;
extern Ent_801DA0A0 D_8006EBC8_801DA0A0[] asm("D_8006EBC8");

/* Field 0x22 of entry `i` of the 0xCC-byte table at D_8006EBC8. */
u16 func_801DA0A0(s32 i) {
    return D_8006EBC8_801DA0A0[i].val22;
}

extern s32 D_8006EBC8_b7 asm("D_8006EBC8");
u16 func_801DA0CC(s32 arg0, s32 arg1)
{
  u8 *new_var;
  return *((u16 *) (new_var = ((u8 *) (((arg1 * 2) + (arg0 * 0xCC)) + (new_var = &D_8006EBC8_b7))) + 0x24));
}

typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Ch_hA100;
typedef struct { u32 w0, w4; u8 b8, b9, bA, bB; } It_hA100;
typedef struct { u8 p[4]; u8 b4; u8 p1[0x17]; } Wp_hA100;
extern void func_801DA100_hA100(s32, s32) asm("func_801DA100");
extern s32 D_801DFE30_hA100 asm("D_801DFE30");
extern s32 D_8007EE0C_hA100 asm("D_8007EE0C");
extern It_hA100 *D_801E02B8_hA100 asm("D_801E02B8");
extern Ch_hA100 D_8006EBC8_hA100[] asm("D_8006EBC8");
extern s32 D_801E02A4_hA100 asm("D_801E02A4");
extern Wp_hA100 *D_801E02A8_hA100 asm("D_801E02A8");
extern void func_801DDEA4_hA100(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_801D93C0_hA100(void) asm("func_801D93C0");
extern s32 func_800DCA30_hA100(s32) asm("func_800DCA30");
extern s16 func_801DA074_hA100(s32) asm("func_801DA074");
extern s16 func_801DA0A0_hA100(s32) asm("func_801DA0A0");
extern s16 func_801DA0CC_hA100(s32, s32) asm("func_801DA0CC");
static __inline__ s32 bit_hA100(s32 id, s32 n) {
    if (n < 32) {
        return (D_801E02B8_hA100[id].w0 >> n) & 1;
    }
    return (D_801E02B8_hA100[id].w4 >> (n - 32)) & 1;
}
void func_801DA100_hA100(s32 x, s32 y) {
    s32 i, j, n, m, k, id, col, a, f;

    func_801DDEA4_hA100(x, y, D_801DFE30_hA100, 0xAD, D_8007EE0C_hA100 + 0x14, 0, 0x808080);
    n = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++, n++) {
            s32 sx = x + j * 24;

            col = 0x707070;
            k = D_8006EBC8_hA100[n].b2D + 1;
            id = func_801D93C0_hA100();
            if (func_800DCA30_hA100(n) != 0) {
                if (bit_hA100(id, n) == 0) {
                    col = 0x303030;
                }
            } else {
                col = 0;
            }
            func_801DDEA4_hA100(sx, y + i * 24, D_801E02A4_hA100, k, D_8007EE0C_hA100 + 0x14, 0, col);
            k = 0;
            id = func_801D93C0_hA100();
            if (id != 0 && col == 0x707070) {
                switch (D_801E02B8_hA100[id].bA & 0xF) {
                case 0:
                    a = func_801DA074_hA100(n);
                    if (a == id) {
                        k = 3;
                    } else if (D_801E02A8_hA100[a].b4 > D_801E02A8_hA100[id].b4) {
                        k = 2;
                    } else if (D_801E02A8_hA100[a].b4 < D_801E02A8_hA100[id].b4) {
                        k = 1;
                    }
                    break;
                case 1:
                    a = func_801DA0A0_hA100(n);
                    if (a == id) {
                        k = 3;
                    } else if (D_801E02A8_hA100[a].b4 > D_801E02A8_hA100[id].b4) {
                        k = 2;
                    } else if (D_801E02A8_hA100[a].b4 < D_801E02A8_hA100[id].b4) {
                        k = 1;
                    }
                    break;
                case 2:
                    for (m = 0; m < 3; m++) {
                        if (func_801DA0CC_hA100(n, m) == id) {
                            k = 3;
                        }
                    }
                    break;
                }
                if (k != 0) {
                    func_801DDEA4_hA100(sx, y + i * 24, D_801E02A4_hA100, k + 0x33, D_8007EE0C_hA100 + 0x10, 0, 0x808080);
                }
            }
        }
    }
}

extern s32 D_801E02C8_hmA46C[] asm("D_801E02C8"); s32 func_801D9374_hmA46C(s32) asm("func_801D9374");
void func_801DA46C(void) { s32 i; for (i = 0; i < 0x20; i++) D_801E02C8_hmA46C[i] = func_801D9374_hmA46C(i); }

typedef struct { u8 pad[0x2DE0]; s32 v; } SA4B8;
extern SA4B8 D_8006EBC8_hmA4B8 asm("D_8006EBC8"); extern u8 *D_801E02B4_hmA4B8 asm("D_801E02B4");
s32 func_801D93C0_hmA4B8(void) asm("func_801D93C0"); s32 func_801D9374_hmA4B8(s32) asm("func_801D9374"); s32 func_801D9404_hmA4B8(void) asm("func_801D9404");
s32 func_801DA4B8(void) { s32 ok = 1; s32 i; for (i = 0; i < 0x20; i++) { u8 *p = D_801E02B4_hmA4B8; s32 k = func_801D93C0_hmA4B8() << 5; s32 v = p[i + k]; if (v != 0 && func_801D9374_hmA4B8(i) < v) ok = 0; } if (ok) return (D_8006EBC8_hmA4B8.v < func_801D9404_hmA4B8()) * 2; return 1; }

typedef struct { u8 pad[0x2DE0]; s32 v; } SA570;
extern SA570 D_8006EBC8_hmA570 asm("D_8006EBC8"); extern u8 *D_801E02B4_hmA570 asm("D_801E02B4");
s32 func_801D93C0_hmA570(void) asm("func_801D93C0"); void func_800DDD44_hmA570(s32) asm("func_800DDD44"); void func_800DDDA8_hmA570(s32) asm("func_800DDDA8"); void func_801DA46C_hmA570(void) asm("func_801DA46C"); s32 func_801D9404_hmA570(void) asm("func_801D9404");
s32 func_801DA570(void) { s32 i, j, n; for (i = 0; i < 0x20; i++) { u8 *p = D_801E02B4_hmA570; s32 k = func_801D93C0_hmA570() << 5; n = p[i + k]; if (n != 0) { for (j = 0; j < n; j++) func_800DDD44_hmA570(i); } } func_800DDDA8_hmA570(func_801D93C0_hmA570()); func_801DA46C_hmA570(); D_8006EBC8_hmA570.v -= func_801D9404_hmA570(); return 1; }

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DF790);

extern void func_801DA640_hA640(void) asm("func_801DA640");
extern s32 D_801DFDCC_hA640 asm("D_801DFDCC");
extern volatile s32 D_801DFD04_hA640 asm("D_801DFD04");
extern s32 D_801E0348_hA640 asm("D_801E0348");
extern s32 D_800E6968_hA640 asm("D_800E6968");
extern s32 D_801DFDD0_hA640 asm("D_801DFDD0");
extern s32 D_801DFDD4_hA640 asm("D_801DFDD4");
extern s32 D_801DFDD8_hA640 asm("D_801DFDD8");
extern s32 D_8007EE0C_hA640 asm("D_8007EE0C");
extern s32 D_801E034C_hA640 asm("D_801E034C");
extern s32 D_801E0350_hA640 asm("D_801E0350");
extern s32 D_801E0458_hA640 asm("D_801E0458");
extern s32 D_801DFDF4_hA640 asm("D_801DFDF4");
extern s32 D_801DFDC8_hA640 asm("D_801DFDC8");
extern u16 D_8007E9EE_hA640 asm("D_8007E9EE");
extern u16 D_8007E9EA_hA640 asm("D_8007E9EA");
extern s16 D_801E0460_hA640 asm("D_801E0460");
extern s16 D_1F800010_hA640 asm("D_1F800010");
extern void func_801D9BB0_hA640(s32) asm("func_801D9BB0");
extern void func_800DC9D0_hA640(void) asm("func_800DC9D0");
extern void DrawSync_hA640(s32) asm("DrawSync");
extern s32 func_801DDE90_hA640(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_hA640(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DA100_hA640(s32, s32) asm("func_801DA100");
extern void func_801D9E18_hA640(s32) asm("func_801D9E18");
extern void func_801DDF5C_hA640(s32, s32, s32, s32) asm("func_801DDF5C");
extern void func_801DF3C4_hA640(s32) asm("func_801DF3C4");
extern void func_800DC5B0_hA640(void) asm("func_800DC5B0");
extern void func_800DC4FC_hA640(void) asm("func_800DC4FC");
extern s32 func_801D93C0_hA640(void) asm("func_801D93C0");
extern s32 func_801DA4B8_hA640(void) asm("func_801DA4B8");
extern void func_801D8B80_hA640(s32) asm("func_801D8B80");
extern void func_801DA570_hA640(void) asm("func_801DA570");
void func_801DA640_hA640(void) {
    s32 s, x, y;

    func_801D9BB0_hA640(D_801DFDCC_hA640);
    D_801DFD04_hA640 = 1;
    func_800DC9D0_hA640();
    DrawSync_hA640(0);
    D_801DFD04_hA640 = 0;
    x = 0x14;
    y = 0x20;
    switch (D_801E0348_hA640) {
    case 0:
            s = func_801DDE90_hA640(D_800E6968_hA640, D_801DFDCC_hA640 + 0x11);
            func_801DCEB8_hA640(s, D_801DFDD0_hA640, D_801DFDD4_hA640, 0x808080);
            func_801DA100_hA640(0xE6, 0x13A);
            func_801D9E18_hA640(1);
            func_801DDF5C_hA640(x + 10, y + D_801DFDD8_hA640 * 24 + 0x10, 1, D_8007EE0C_hA640 + 0x10);
            if (D_8007E9EE_hA640 & 0x1000) {
                if (D_801E034C_hA640 == 0xB) {
                    func_801DF3C4_hA640(1);
                    D_801E034C_hA640 = 0xB;
                    if (--D_801DFDD8_hA640 < 0) {
                        if (--D_801E0350_hA640 >= 0) {
                            D_801E034C_hA640 = 0;
                            func_800DC5B0_hA640();
                        } else {
                            D_801E0350_hA640 = 0;
                        }
                        D_801DFDD8_hA640 = 0;
                    }
                }
            }
            if (D_8007E9EE_hA640 & 0x4000) {
                if (D_801E034C_hA640 == 0xB) {
                    func_801DF3C4_hA640(1);
                    D_801E034C_hA640 = 0xB;
                    if (++D_801DFDD8_hA640 >= 0xB) {
                        if (++D_801E0350_hA640 <= D_801E0460_hA640 - 0xB) {
                            D_801E034C_hA640 = 0;
                            func_800DC4FC_hA640();
                        } else {
                            D_801E0350_hA640 = D_801E0460_hA640 - 0xB;
                        }
                        D_801DFDD8_hA640 = 0xA;
                    } else if (func_801D93C0_hA640() == 0) {
                        D_801DFDD8_hA640--;
                    }
                }
            }
            if (D_8007E9EA_hA640 & 0x20) {
                if (D_801E034C_hA640 == 0xB) {
                    func_801DF3C4_hA640(8);
                    switch (func_801DA4B8_hA640()) {
                    case 0:
                        D_801E0458_hA640 = 1;
                        D_801E0348_hA640 = 1;
                        break;
                    case 1:
                        D_801DFDF4_hA640 = 0x78;
                        D_801E0348_hA640 = 2;
                        break;
                    case 2:
                        D_801DFDF4_hA640 = 0x78;
                        D_801E0348_hA640 = 3;
                        break;
                    }
                    func_801D8B80_hA640(D_801E0348_hA640 + 0x10);
                }
            }
            if (D_8007E9EA_hA640 & 0x40) {
                D_801DFDC8_hA640 = 1;
                func_801DF3C4_hA640(6);
                func_801D8B80_hA640(0);
            }
            break;
    case 1:
            s = func_801DDE90_hA640(D_800E6968_hA640, 0x14);
            func_801DCEB8_hA640(s, D_801DFDD0_hA640, D_801DFDD4_hA640, 0x808080);
            func_801D9E18_hA640(1);
            func_801DDF5C_hA640(x + 10, y + D_801DFDD8_hA640 * 24 + 0x10, 0, D_8007EE0C_hA640 + 0x10);
            func_801DDF5C_hA640(D_801DFDD0_hA640, D_801DFDD4_hA640 + D_801E0458_hA640 * 16 + 0x16, 1, D_8007EE0C_hA640 + 0x10);
            if (D_8007E9EA_hA640 & 0x5000) {
                D_801E0458_hA640 = (D_801E0458_hA640 + 1) & 1;
            }
            if (D_8007E9EA_hA640 & 0x20) {
                if (D_801E0458_hA640 == 0) {
                    func_801DF3C4_hA640(0xBF);
                    func_801DA570_hA640();
                    D_801DFDF4_hA640 = 0x78;
                    D_801E0348_hA640 = 4;
                } else {
                    func_801DF3C4_hA640(6);
                    D_801E0348_hA640 = 0;
                }
                func_801D8B80_hA640(D_801E0348_hA640 + 0x10);
            }
            break;
    case 2:
    case 3:
            if (D_801E0348_hA640 == 2) {
                s = func_801DDE90_hA640(D_800E6968_hA640, D_801DFDCC_hA640 + 0x15);
                func_801DCEB8_hA640(s, D_801DFDD0_hA640, D_801DFDD4_hA640, 0x808080);
            } else {
                s = func_801DDE90_hA640(D_800E6968_hA640, 0x18);
                func_801DCEB8_hA640(s, D_801DFDD0_hA640, D_801DFDD4_hA640, 0x808080);
            }
            func_801D9E18_hA640(1);
            func_801DDF5C_hA640(x + 10, y + D_801DFDD8_hA640 * 24 + 0x10, 1, D_8007EE0C_hA640 + 0x10);
            D_801DFDF4_hA640 -= D_1F800010_hA640;
            if (D_801DFDF4_hA640 <= 0) {
                D_801E0348_hA640 = 0;
                func_801D8B80_hA640(0x10);
            }
            break;
    case 4:
            s = func_801DDE90_hA640(D_800E6968_hA640, 0x19);
            func_801DCEB8_hA640(s, D_801DFDD0_hA640, D_801DFDD4_hA640, 0x808080);
            func_801D9E18_hA640(0);
            func_801DDF5C_hA640(x + 10, y + D_801DFDD8_hA640 * 24 + 0x10, 1, D_8007EE0C_hA640 + 0x10);
            D_801DFDF4_hA640 -= D_1F800010_hA640;
            if (D_801DFDF4_hA640 <= 0) {
                D_801E0348_hA640 = 0;
                func_801D8B80_hA640(0x10);
            }
            break;
    }
}

const s32 jtbl_801DF794_pad = 0;

s32 func_801D9374_b69(s32) asm("func_801D9374");
s32 func_801D93C0_b69() asm("func_801D93C0");

s32 func_801DABB0(void) {
    return func_801D9374_b69(func_801D93C0_b69()) < 1;
}

typedef struct { u8 p[0x2DE0]; s32 w2DE0; } Sg_hABD8;
typedef struct { u8 p[8]; s16 h8, hA; } Pr_hABD8;
extern s32 D_801DFDF8_hABD8 asm("D_801DFDF8");
extern Sg_hABD8 D_8006EBC8_hABD8 asm("D_8006EBC8");
extern u8 *D_801E02B4_hABD8 asm("D_801E02B4");
extern Pr_hABD8 *D_801E02B8_hABD8 asm("D_801E02B8");
extern s32 func_801D93C0_hABD8() asm("func_801D93C0");
extern s32 func_801D9374_hABD8(s32) asm("func_801D9374");
extern void func_800DDDA8_hABD8(s32) asm("func_800DDDA8");
extern void func_800DDD44_hABD8(s32) asm("func_800DDD44");
extern void func_801DA46C_hABD8() asm("func_801DA46C");
s32 func_801DABD8(void) {
    s32 i, j, n, x;
    u8 *p;

    D_801DFDF8_hABD8 = 0;
    for (i = 0; i < 0x20; i++) {
        p = D_801E02B4_hABD8;
        p += i + func_801D93C0_hABD8() * 32;
        n = *p;
        if (n != 0) {
            x = n + func_801D9374_hABD8(i) - 0x63;
            if (x > 0) {
                x = x * D_801E02B8_hABD8[i].h8 * 10;
                D_8006EBC8_hABD8.w2DE0 += x / 4;
                D_801DFDF8_hABD8 = 1;
            }
            for (j = 0; j < n; j++) {
                func_800DDDA8_hABD8(i);
            }
        }
    }
    func_800DDD44_hABD8(func_801D93C0_hABD8());
    func_801DA46C_hABD8();
    return 1;
}

extern void func_801D9BB0_hAD08(s32) asm("func_801D9BB0");
extern void func_800DC9D0_hAD08(void) asm("func_800DC9D0");
extern s32 DrawSync_hAD08(s32) asm("DrawSync");
extern void func_801D9E18_hAD08(s32) asm("func_801D9E18");
extern s32 func_801DDE90_hAD08(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_hAD08(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DDF5C_hAD08(s32, s32, s32, s32) asm("func_801DDF5C");
extern void func_801DF3C4_hAD08(s32) asm("func_801DF3C4");
extern void func_800DC5B0_hAD08(void) asm("func_800DC5B0");
extern void func_800DC4FC_hAD08(void) asm("func_800DC4FC");
extern s32 func_801D93C0_hAD08(void) asm("func_801D93C0");
extern s32 func_801DABB0_hAD08(void) asm("func_801DABB0");
extern s32 func_801DABD8_hAD08(void) asm("func_801DABD8");
extern void func_801D8B80_hAD08(s32) asm("func_801D8B80");
extern void func_801D95D4_hAD08(s32, s32) asm("func_801D95D4");
extern void func_800DC624_hAD08(void) asm("func_800DC624");
extern s32 D_801DFDCC_hAD08 asm("D_801DFDCC");
extern volatile s32 D_801DFD04_hAD08 asm("D_801DFD04");
extern s32 D_801E0348_hAD08 asm("D_801E0348");
extern s32 D_800E6968_hAD08 asm("D_800E6968");
extern s32 D_801DFDD0_hAD08 asm("D_801DFDD0");
extern s32 D_801DFDD4_hAD08 asm("D_801DFDD4");
extern s32 D_801DFDD8_hAD08 asm("D_801DFDD8");
extern s32 D_8007EE0C_hAD08 asm("D_8007EE0C");
extern u16 D_8007E9EE_hAD08 asm("D_8007E9EE");
extern u16 D_8007E9EA_hAD08 asm("D_8007E9EA");
extern s32 D_801E034C_hAD08 asm("D_801E034C");
extern s32 D_801E0350_hAD08 asm("D_801E0350");
extern s16 D_801E0460_hAD08 asm("D_801E0460");
extern s32 D_801DFDF4_hAD08 asm("D_801DFDF4");
extern s32 D_801DFDF8_hAD08 asm("D_801DFDF8");
extern s32 D_801DFDC8_hAD08 asm("D_801DFDC8");
extern s32 D_801E0458_hAD08 asm("D_801E0458");
extern s32 D_801E045C_hAD08 asm("D_801E045C");
extern s16 D_1F800010_hAD08 asm("D_1F800010");
/* Run the shop's buy list for one frame. */
void func_801DAD08(void) {
    s32 x, y, s;

    func_801D9BB0_hAD08(D_801DFDCC_hAD08);
    D_801DFD04_hAD08 = 1;
    func_800DC9D0_hAD08();
    DrawSync_hAD08(0);
    D_801DFD04_hAD08 = 0;
    x = 0x14;
    y = 0x20;
    switch (D_801E0348_hAD08) {
    case 0:
        func_801DCEB8_hAD08(func_801DDE90_hAD08(D_800E6968_hAD08, D_801DFDCC_hAD08 + 0x1A), D_801DFDD0_hAD08, D_801DFDD4_hAD08, 0x808080);
        func_801D9E18_hAD08(1);
        func_801DDF5C_hAD08(x | 0xA, y + D_801DFDD8_hAD08 * 24 + 0x10, 1, D_8007EE0C_hAD08 + 0x10);
        if ((D_8007E9EE_hAD08 & 0x1000) && D_801E034C_hAD08 == 11) {
            func_801DF3C4_hAD08(1);
            D_801E034C_hAD08 = 11;
            D_801DFDD8_hAD08--;
            if (D_801DFDD8_hAD08 < 0) {
                D_801E0350_hAD08--;
                if (D_801E0350_hAD08 >= 0) {
                    D_801E034C_hAD08 = 0;
                    func_800DC5B0_hAD08();
                } else {
                    D_801E0350_hAD08 = 0;
                }
                D_801DFDD8_hAD08 = 0;
            }
        }
        if ((D_8007E9EE_hAD08 & 0x4000) && D_801E034C_hAD08 == 11) {
            func_801DF3C4_hAD08(1);
            D_801E034C_hAD08 = 11;
            D_801DFDD8_hAD08++;
            if (D_801DFDD8_hAD08 >= 11) {
                D_801E0350_hAD08++;
                if (D_801E0350_hAD08 <= D_801E0460_hAD08 - 11) {
                    D_801E034C_hAD08 = 0;
                    func_800DC4FC_hAD08();
                } else {
                    D_801E0350_hAD08 = D_801E0460_hAD08 - 11;
                }
                D_801DFDD8_hAD08 = 10;
            } else if (func_801D93C0_hAD08() == 0) {
                D_801DFDD8_hAD08--;
            }
        }
        if ((D_8007E9EA_hAD08 & 0x20) && D_801E034C_hAD08 == 11) {
            func_801DF3C4_hAD08(8);
            switch (func_801DABB0_hAD08()) {
            case 0:
                D_801E0458_hAD08 = 1;
                D_801E0348_hAD08 = 1;
                break;
            case 1:
                D_801DFDF4_hAD08 = 0x78;
                D_801E0348_hAD08 = 2;
                break;
            case 2:
                D_801DFDF4_hAD08 = 0x78;
                D_801E0348_hAD08 = 3;
                break;
            }
            func_801D8B80_hAD08(D_801E0348_hAD08 + 0x20);
        }
        if (D_8007E9EA_hAD08 & 0x40) {
            D_801DFDC8_hAD08 = 2;
            func_801DF3C4_hAD08(6);
            func_801D8B80_hAD08(0);
        }
        break;
    case 1:
        func_801DCEB8_hAD08(func_801DDE90_hAD08(D_800E6968_hAD08, 0x1D), D_801DFDD0_hAD08, D_801DFDD4_hAD08, 0x808080);
        func_801D9E18_hAD08(1);
        func_801DDF5C_hAD08(x | 0xA, y + D_801DFDD8_hAD08 * 24 + 0x10, 0, D_8007EE0C_hAD08 + 0x10);
        func_801DDF5C_hAD08(D_801DFDD0_hAD08, D_801DFDD4_hAD08 + D_801E0458_hAD08 * 16 + 0x16, 1, D_8007EE0C_hAD08 + 0x10);
        if (D_8007E9EA_hAD08 & 0x5000) {
            D_801E0458_hAD08 = (D_801E0458_hAD08 + 1) & 1;
        }
        if (D_8007E9EA_hAD08 & 0x20) {
            if (D_801E0458_hAD08 == 0) {
                func_801DF3C4_hAD08(0xBF);
                func_801DABD8_hAD08();
                func_801D95D4_hAD08(D_801E045C_hAD08, D_801DFDCC_hAD08);
                func_800DC624_hAD08();
                D_801E034C_hAD08 = 0;
                D_801DFDF4_hAD08 = 0x78;
                D_801E0348_hAD08 = 4;
            } else {
                func_801DF3C4_hAD08(6);
                D_801E0348_hAD08 = 0;
            }
            func_801D8B80_hAD08(D_801E0348_hAD08 + 0x20);
        }
        break;
    case 2:
    case 3:
        if (D_801E0348_hAD08 == 2) {
            s = func_801DDE90_hAD08(D_800E6968_hAD08, 0x1E);
        } else {
            s = func_801DDE90_hAD08(D_800E6968_hAD08, 0x18);
        }
        func_801DCEB8_hAD08(s, D_801DFDD0_hAD08, D_801DFDD4_hAD08, 0x808080);
        func_801D9E18_hAD08(1);
        func_801DDF5C_hAD08(x | 0xA, y + D_801DFDD8_hAD08 * 24 + 0x10, 1, D_8007EE0C_hAD08 + 0x10);
        D_801DFDF4_hAD08 -= D_1F800010_hAD08;
        if (D_801DFDF4_hAD08 <= 0) {
            D_801E0348_hAD08 = 0;
            func_801D8B80_hAD08(0x20);
        }
        break;
    case 4:
        func_801DCEB8_hAD08(func_801DDE90_hAD08(D_800E6968_hAD08, 0x1F), D_801DFDD0_hAD08, D_801DFDD4_hAD08, 0x808080);
        func_801D9E18_hAD08(0);
        func_801DDF5C_hAD08(x | 0xA, y + D_801DFDD8_hAD08 * 24 + 0x10, 1, D_8007EE0C_hAD08 + 0x10);
        D_801DFDF4_hAD08 -= D_1F800010_hAD08;
        if (D_801DFDF4_hAD08 <= 0) {
            D_801E0348_hAD08 = 0;
            func_801D8B80_hAD08(0x20);
        }
        if (D_801DFDF8_hAD08) {
            func_801DCEB8_hAD08(func_801DDE90_hAD08(D_800E6968_hAD08, 0x20), D_801DFDD0_hAD08, D_801DFDD4_hAD08 + 0x40, 0x808080);
        }
        break;
    }
}

typedef struct { u8 p[8]; s16 v; s16 w; } It_hB340;
extern It_hB340 *D_801E02B8_hB340 asm("D_801E02B8");
s32 func_801D93C0_hB340(s32) asm("func_801D93C0");
s32 func_801DB340(s32 n) {
    s32 v = D_801E02B8_hB340[func_801D93C0_hB340(n)].v;
    s32 m = n * 10;

    return v * m;
}

typedef struct { s32 w0; u8 p[0x18]; s32 w1C; } Tx_hB394;
extern Tx_hB394 D_801DFE30_hB394 asm("D_801DFE30");
extern s32 D_8007EE0C_hB394 asm("D_8007EE0C");
extern s32 D_800E6968_hB394 asm("D_800E6968");
extern char D_801DF790_hB394[] asm("D_801DF790");
extern s32 D_801E0350_hB394 asm("D_801E0350");
extern s16 D_801E0460_hB394 asm("D_801E0460");
extern s32 D_801E034C_hB394 asm("D_801E034C");
extern void func_801DDEA4_hB394(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_801DDE90_hB394(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_hB394(s32, s32, s32, s32) asm("func_801DCEB8");
extern s32 func_801D93C0_hB394(void) asm("func_801D93C0");
extern s32 func_801D9310_hB394(s32) asm("func_801D9310");
extern s32 func_801D9374_hB394(s32) asm("func_801D9374");
extern s32 func_80029684_hB394(u8 *, char *, s32) asm("func_80029684");
extern void func_801DDB60_hB394(s32, s32, u8 *, s32, s32) asm("func_801DDB60");
extern void func_800DDE50_hB394(s32, s32, s32, s32, s32) asm("func_800DDE50");
extern s32 func_801D94F4_hB394(s32) asm("func_801D94F4");
extern s32 func_801DDE48_hB394(s32, s32) asm("func_801DDE48");
extern void func_801DCA78_hB394(s32, s32, s32, s32) asm("func_801DCA78");
extern s32 func_800DC930_hB394(void) asm("func_800DC930");
extern void func_800DC63C_hB394(void) asm("func_800DC63C");
extern s32 func_800DC738_hB394(u8 *) asm("func_800DC738");
typedef struct { u8 p[8]; s16 h8; u8 p1[2]; } It_hB394;
extern It_hB394 *D_801E02B8_hB394 asm("D_801E02B8");
extern s32 func_801DDB38_hB394(s32, s32, u8 *, s32) asm("func_801DDB38");
s32 func_801DB394(s32 a0) {
    u8 buf[0x28];
    u8 s[0x70];
    s32 i, x, y, r, t;
    char *fmt;

    func_801DDEA4_hB394(0x14, 0x20, D_801DFE30_hB394.w0, a0 + 0xA0, D_8007EE0C_hB394 + 0x14, 0, 0x808080);
    x = 0x14;
    if (D_801E0350_hB394 + 0xB < D_801E0460_hB394) {
        func_800DDE50_hB394(0x11C, 0x138, 0, 1, D_801DFE30_hB394.w1C);
    }
    if (D_801E0350_hB394 > 0) {
        func_800DDE50_hB394(0x11C, 0x32, 1, 0, D_801DFE30_hB394.w1C);
    }
    for (i = 0, fmt = "%6d", y = 0x20; i < 0xB; i++, y += 0x18) {
        t = y + 0x10;
        if (D_801E0350_hB394 + i >= D_801E0460_hB394) {
            break;
        }
        r = func_801D94F4_hB394(D_801E0350_hB394 + i);
        if (r > 0) {
            func_801DCA78_hB394(func_801DDE48_hB394(0, r), x + 0x30, t, 0x808080);
            func_80029684_hB394(buf, fmt, D_801E02B8_hB394[r].h8 * 10 / 4);
            func_801DDB38_hB394(x + 0xB0, y + 0x12, buf, D_8007EE0C_hB394 + 0x10);
        }
    }

    if (func_800DC930_hB394() != 0) {
        if (D_801E034C_hB394 < 0xB) {
            func_800DC63C_hB394();
            func_800DC63C_hB394();
            s[0] = 0;
            if (func_800DC738_hB394(s) == 0) {
                D_801E034C_hB394 = 0xB;
            } else {
                D_801E034C_hB394 = D_801E034C_hB394 + 1;
            }
        } else if (D_801E034C_hB394 < 0xE) {
            D_801E034C_hB394 = D_801E034C_hB394 + 1;
        }
    }
}

extern s32 D_801DFE30_hB5B8 asm("D_801DFE30");
extern s32 D_8007EE0C_hB5B8 asm("D_8007EE0C");
extern void func_801DDEA4_hB5B8(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_800E6968_hB5B8 asm("D_800E6968");
extern char *func_801DDE90_hB5B8(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_hB5B8(char *, s32, s32, s32) asm("func_801DCEB8");
extern s32 func_801D93C0_hB5B8() asm("func_801D93C0");
extern s32 func_801D9310_hB5B8(s32) asm("func_801D9310");
extern s32 func_801D9374_hB5B8(s32) asm("func_801D9374");
extern u8 D_801DF790_hB5B8[] asm("D_801DF790");
extern void func_80029684_hB5B8(u8 *, u8 *, s32) asm("func_80029684");
extern void func_801DDB60_hB5B8(s32, s32, u8 *, s32, s32) asm("func_801DDB60");
extern s32 D_801E029C_hB5B8 asm("D_801E029C");
extern void func_801DCA78_hB5B8(char *, s32, s32, s32) asm("func_801DCA78");
void func_801DB5B8(void) {
    u8 buf[0x10];
    s32 n;

    func_801DDEA4_hB5B8(0x126, 0x46, D_801DFE30_hB5B8, 0x85, D_8007EE0C_hB5B8 + 0x14, 0, 0x808080);
    func_801DCEB8_hB5B8(func_801DDE90_hB5B8(D_800E6968_hB5B8, 0x8E), 0x12E, 0x9D, 0x808080);
    func_801DCEB8_hB5B8(func_801DDE90_hB5B8(D_800E6968_hB5B8, 0x8F), 0x12E, 0xAF, 0x808080);
    func_80029684_hB5B8(buf, D_801DF790_hB5B8, func_801D9310_hB5B8(func_801D93C0_hB5B8()));
    func_801DDB60_hB5B8(0x1AE, 0xA1, buf, 0x808080, D_8007EE0C_hB5B8 + 0x14);
    func_80029684_hB5B8(buf, D_801DF790_hB5B8, func_801D9374_hB5B8(func_801D93C0_hB5B8()));
    func_801DDB60_hB5B8(0x1AE, 0xB3, buf, 0x808080, D_8007EE0C_hB5B8 + 0x14);
    n = func_801D93C0_hB5B8() * 3;
    func_801DCA78_hB5B8(func_801DDE90_hB5B8(D_801E029C_hB5B8, n), 0x12E, 0x5E, 0x808080);
    func_801DCA78_hB5B8(func_801DDE90_hB5B8(D_801E029C_hB5B8, n + 1), 0x12E, 0x6E, 0x808080);
    func_801DCA78_hB5B8(func_801DDE90_hB5B8(D_801E029C_hB5B8, n + 2), 0x12E, 0x7E, 0x808080);
}

typedef struct { u16 h0, h2, h4, h6; } Pw_hB768;
typedef struct { u8 p[0x2DE0]; s32 w2DE0; } Sv_hB768;
extern void func_801DB394_hB768(s32) asm("func_801DB394");
extern void func_801DB5B8_hB768(void) asm("func_801DB5B8");
extern void func_800DC9D0_hB768(void) asm("func_800DC9D0");
extern s32 DrawSync_hB768(s32) asm("DrawSync");
extern s32 func_801DDE90_hB768(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_hB768(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DDF5C_hB768(s32, s32, s32, s32) asm("func_801DDF5C");
extern void func_801DF3C4_hB768(s32) asm("func_801DF3C4");
extern void func_800DC5B0_hB768(void) asm("func_800DC5B0");
extern void func_800DC4FC_hB768(void) asm("func_800DC4FC");
extern s32 func_801D93C0_hB768(void) asm("func_801D93C0");
extern s32 func_801D9374_hB768(s32) asm("func_801D9374");
extern void func_801D8B80_hB768(s32) asm("func_801D8B80");
extern void func_801DDEA4_hB768(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_80029684_hB768(u8 *, u8 *, ...) asm("func_80029684");
extern void func_801DDB38_hB768(s32, s32, u8 *, s32) asm("func_801DDB38");
extern s32 func_801DB340_hB768(s32) asm("func_801DB340");
extern void func_801D9088_hB768(s32, s32, s32) asm("func_801D9088");
extern void func_800DDD44_hB768(s32) asm("func_800DDD44");
extern void func_801D95D4_hB768(s32, s32) asm("func_801D95D4");
extern void func_800DC498_hB768(s32, s32) asm("func_800DC498");
extern void func_800DC624_hB768(void) asm("func_800DC624");
extern s32 D_801DFDCC_hB768 asm("D_801DFDCC");
extern volatile s32 D_801DFD04_hB768 asm("D_801DFD04");
extern s32 D_801E0348_hB768 asm("D_801E0348");
extern s32 D_800E6968_hB768 asm("D_800E6968");
extern s32 D_801DFDD0_hB768 asm("D_801DFDD0");
extern s32 D_801DFDD4_hB768 asm("D_801DFDD4");
extern s32 D_801DFDD8_hB768 asm("D_801DFDD8");
extern s32 D_8007EE0C_hB768 asm("D_8007EE0C");
extern u16 D_8007E9EE_hB768 asm("D_8007E9EE");
extern u16 D_8007E9EA_hB768 asm("D_8007E9EA");
extern Pw_hB768 D_8007E9E8_hB768 asm("D_8007E9E8");
extern s32 D_801E034C_hB768 asm("D_801E034C");
extern s32 D_801E0350_hB768 asm("D_801E0350");
extern s16 D_801E0460_hB768 asm("D_801E0460");
extern s32 D_801DFDEC_hB768 asm("D_801DFDEC");
extern s32 D_801DFDF4_hB768 asm("D_801DFDF4");
extern s32 D_801DFDC8_hB768 asm("D_801DFDC8");
extern s32 D_801DFE30_hB768 asm("D_801DFE30");
extern u8 D_801DF790_hB768[] asm("D_801DF790");
extern Sv_hB768 D_8006EBC8_hB768 asm("D_8006EBC8");
extern s32 D_801E045C_hB768 asm("D_801E045C");
extern s16 D_1F800010_hB768 asm("D_1F800010");
/* Run the shop's sell list for one frame. */
void func_801DB768(void) {
    u8 buf[8];
    s32 n;

    func_801DB394_hB768(D_801DFDCC_hB768);
    func_801DB5B8_hB768();
    D_801DFD04_hB768 = 1;
    func_800DC9D0_hB768();
    DrawSync_hB768(0);
    D_801DFD04_hB768 = 0;
    switch (D_801E0348_hB768) {
    case 0:
        func_801DCEB8_hB768(func_801DDE90_hB768(D_800E6968_hB768, D_801DFDCC_hB768 + 0x21), D_801DFDD0_hB768, D_801DFDD4_hB768, 0x808080);
        func_801DDF5C_hB768(0x1E, D_801DFDD8_hB768 * 24 + 0x30, 1, D_8007EE0C_hB768 + 0x10);
        if ((D_8007E9EE_hB768 & 0x1000) && D_801E034C_hB768 >= 11) {
            func_801DF3C4_hB768(1);
            D_801E034C_hB768 = 11;
            D_801DFDD8_hB768--;
            if (D_801DFDD8_hB768 < 0) {
                D_801E0350_hB768--;
                if (D_801E0350_hB768 >= 0) {
                    D_801E034C_hB768 = 0;
                    func_800DC5B0_hB768();
                } else {
                    D_801E0350_hB768 = 0;
                }
                D_801DFDD8_hB768 = 0;
            }
        }
        if ((D_8007E9EE_hB768 & 0x4000) && D_801E034C_hB768 >= 11) {
            func_801DF3C4_hB768(1);
            D_801E034C_hB768 = 11;
            D_801DFDD8_hB768++;
            if (D_801DFDD8_hB768 >= 11) {
                D_801E0350_hB768++;
                if (D_801E0350_hB768 <= D_801E0460_hB768 - 11) {
                    D_801E034C_hB768 = 0;
                    func_800DC4FC_hB768();
                } else {
                    D_801E0350_hB768 = D_801E0460_hB768 - 11;
                }
                D_801DFDD8_hB768 = 10;
            } else if (func_801D93C0_hB768() == 0) {
                D_801DFDD8_hB768--;
            }
        }
        if ((D_8007E9EA_hB768 & 0x20) && D_801E034C_hB768 >= 11) {
            if (func_801D9374_hB768(func_801D93C0_hB768())) {
                func_801DF3C4_hB768(8);
                D_801E0348_hB768 = 1;
                D_801DFDEC_hB768 = 0;
            } else {
                func_801DF3C4_hB768(0x18);
                D_801E0348_hB768 = 2;
                D_801DFDF4_hB768 = 0x78;
            }
            func_801D8B80_hB768(D_801E0348_hB768 + 0x30);
        }
        if (D_8007E9EA_hB768 & 0x40) {
            D_801DFDC8_hB768 = 3;
            func_801DF3C4_hB768(6);
            func_801D8B80_hB768(0);
        }
        break;
    case 1:
        func_801DCEB8_hB768(func_801DDE90_hB768(D_800E6968_hB768, 0x24), D_801DFDD0_hB768, D_801DFDD4_hB768, 0x808080);
        func_801DDF5C_hB768(0x1E, D_801DFDD8_hB768 * 24 + 0x30, 0, D_8007EE0C_hB768 + 0x10);
        func_801DDEA4_hB768(0x156, 0xC8, D_801DFE30_hB768, 0x86, D_8007EE0C_hB768 + 0x14, 0, 0x808080);
        func_801DCEB8_hB768(func_801DDE90_hB768(D_800E6968_hB768, 0x9A), 0x15E, 0xD4, 0x808080);
        func_801DCEB8_hB768(func_801DDE90_hB768(D_800E6968_hB768, 0x97), 0x15E, 0xE8, 0x808080);
        func_80029684_hB768(buf, D_801DF790_hB768, D_801DFDEC_hB768);
        func_801DDB38_hB768(0x19E, 0xD6, buf, D_8007EE0C_hB768 + 0x14);
        func_801D9088_hB768(0x16E, 0xED, func_801DB340_hB768(D_801DFDEC_hB768) / 4);
        if (D_8007E9EA_hB768 & 0x20) {
            func_801DF3C4_hB768(5);
            D_8006EBC8_hB768.w2DE0 += func_801DB340_hB768(D_801DFDEC_hB768) / 4;
            while (--D_801DFDEC_hB768 != -1) {
                func_800DDD44_hB768(func_801D93C0_hB768());
            }
            func_801D95D4_hB768(D_801E045C_hB768, D_801DFDCC_hB768);
            func_800DC498_hB768(0x10, 0xB);
            func_800DC624_hB768();
            D_801E034C_hB768 = 0;
            D_801DFDEC_hB768 = 0;
            D_801E0348_hB768 = 0;
            func_801D8B80_hB768(0x30);
        }
        if (D_8007E9E8_hB768.h2 & 0x40) {
            D_801E0348_hB768 = 0;
            func_801DF3C4_hB768(6);
        }
        if (D_8007E9E8_hB768.h6 & 0x1000) {
            D_801DFDEC_hB768 += 10;
            func_801DF3C4_hB768(1);
        }
        if (D_8007E9E8_hB768.h6 & 0x4000) {
            D_801DFDEC_hB768 -= 10;
            func_801DF3C4_hB768(1);
        }
        if (D_8007E9E8_hB768.h6 & 0x8000) {
            D_801DFDEC_hB768 -= 1;
            func_801DF3C4_hB768(1);
        }
        if (D_8007E9E8_hB768.h6 & 0x2000) {
            D_801DFDEC_hB768 += 1;
            func_801DF3C4_hB768(1);
        }
        if (D_801DFDEC_hB768 <= 0) {
            D_801DFDEC_hB768 = 1;
        }
        if (D_801DFDEC_hB768 > func_801D9374_hB768(func_801D93C0_hB768())) {
            D_801DFDEC_hB768 = func_801D9374_hB768(func_801D93C0_hB768());
        }
        break;
    case 2:
        func_801DCEB8_hB768(func_801DDE90_hB768(D_800E6968_hB768, 0x25), D_801DFDD0_hB768, D_801DFDD4_hB768, 0x808080);
        D_801DFDF4_hB768 -= D_1F800010_hB768;
        if (D_801DFDF4_hB768 <= 0) {
            D_801E0348_hB768 = 0;
            func_801D8B80_hB768(0x30);
        }
        break;
    }
}

typedef struct { u16 h0, h2, h4, h6; } Pad_hBDE4;
extern s32 func_801DDE90_hBDE4(s32, s32) asm("func_801DDE90");
extern void func_801DCEB8_hBDE4(s32, s32, s32, s32) asm("func_801DCEB8");
extern void func_801DF3C4_hBDE4(s32) asm("func_801DF3C4");
extern s32 D_800E6968_hBDE4 asm("D_800E6968");
extern s32 D_8007EE0C_hBDE4 asm("D_8007EE0C");
extern Pad_hBDE4 D_8007E9E8_hBDE4 asm("D_8007E9E8");
extern void func_800DC498_hBDE4(s32, s32) asm("func_800DC498");
extern void func_800DC624_hBDE4(void) asm("func_800DC624");
extern void func_801DB768_hBDE4(void) asm("func_801DB768");
extern void func_801DAD08_hBDE4(void) asm("func_801DAD08");
extern void func_801DA640_hBDE4(void) asm("func_801DA640");
extern void func_800DC318_hBDE4(void) asm("func_800DC318");
extern void func_800DC308_hBDE4(void) asm("func_800DC308");
extern void func_800DC9D0_hBDE4(void) asm("func_800DC9D0");
extern void func_801DE804_hBDE4(s32, s32, s32, s32) asm("func_801DE804");
extern void func_801DE288_hBDE4(s32, s32, s32) asm("func_801DE288");
extern void func_801DDEA4_hBDE4(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 func_801DCC60_hBDE4(s32) asm("func_801DCC60");
extern s32 func_801DC714_hBDE4(s32) asm("func_801DC714");
extern void func_801D9520_hBDE4(s32, s32, s32) asm("func_801D9520");
extern void func_801D95D4_hBDE4(s32, s32) asm("func_801D95D4");
extern void func_801D8B80_hBDE4(s32) asm("func_801D8B80");
extern void func_801DA46C_hBDE4(void) asm("func_801DA46C");
extern void func_8003D504_hBDE4(s32) asm("func_8003D504");
extern void func_80041C0C_hBDE4(s32) asm("func_80041C0C");
extern s32 D_801DFDC8_hBDE4 asm("D_801DFDC8");
extern s32 D_801DFDCC_hBDE4 asm("D_801DFDCC");
extern s32 D_801DFE30_hBDE4 asm("D_801DFE30");
extern s32 D_801DFDD0_hBDE4 asm("D_801DFDD0");
extern s32 D_801DFDD4_hBDE4 asm("D_801DFDD4");
extern s32 D_801E034C_hBDE4 asm("D_801E034C");
extern s32 D_801E0348_hBDE4 asm("D_801E0348");
extern s32 D_801DFDD8_hBDE4 asm("D_801DFDD8");
extern s32 D_801E0350_hBDE4 asm("D_801E0350");
extern s32 D_801DFDEC_hBDE4 asm("D_801DFDEC");
extern s32 D_801DFD9C_hBDE4 asm("D_801DFD9C");
extern s32 D_801E02B0_hBDE4 asm("D_801E02B0");
extern s32 D_801E045C_hBDE4 asm("D_801E045C");
extern s32 D_801E029C_hBDE4 asm("D_801E029C");
extern s32 D_801E02B8_hBDE4 asm("D_801E02B8");
extern s32 D_801E02B4_hBDE4 asm("D_801E02B4");
extern s32 D_801E02AC_hBDE4 asm("D_801E02AC");
extern s32 D_801E02A8_hBDE4 asm("D_801E02A8");
extern s32 D_801E02A0_hBDE4 asm("D_801E02A0");
/* One frame of the smithy menu. Returns 1 when the player leaves it. */
s32 func_801DBDE4(void) {
    s32 x = 0x114;
    s32 y = 0x84;

    switch (D_801DFDC8_hBDE4) {
    case 0x30:
        func_801DB768_hBDE4();
        goto draw;
    case 0x20:
        func_801DAD08_hBDE4();
        goto draw;
    case 0x10:
        func_801DA640_hBDE4();
    draw:
        func_800DC318_hBDE4();
        func_801DE804_hBDE4(D_801DFDCC_hBDE4, 1, D_8007EE0C_hBDE4 + 0x18, 5);
        break;
    case 1:
    case 2:
    case 3:
        func_801DDEA4_hBDE4(x, y, D_801DFE30_hBDE4, 0x77, D_8007EE0C_hBDE4 + 0x14, 0, 0x808080);
        func_801DCEB8_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0x92), x + (0xB8 - func_801DCC60_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0x92))) / 2, y + 0xE, 0x808080);
        func_800DC9D0_hBDE4();
        switch (D_801DFDC8_hBDE4) {
        case 1:
            func_801DCEB8_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0xE), D_801DFDD0_hBDE4, D_801DFDD4_hBDE4, 0x808080);
            break;
        case 2:
            func_801DCEB8_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0xF), D_801DFDD0_hBDE4, D_801DFDD4_hBDE4, 0x808080);
            break;
        case 3:
            func_801DCEB8_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0x10), D_801DFDD0_hBDE4, D_801DFDD4_hBDE4, 0x808080);
            break;
        }
        func_800DC308_hBDE4();
        func_801DE804_hBDE4(D_801DFDCC_hBDE4, 1, D_8007EE0C_hBDE4 + 0x18, 5);
        if (D_8007E9E8_hBDE4.h6 & 0x1000) {
            func_801DF3C4_hBDE4(1);
            if (--D_801DFDCC_hBDE4 < 0) {
                D_801DFDCC_hBDE4 = 2;
            }
        }
        if (D_8007E9E8_hBDE4.h6 & 0x4000) {
            func_801DF3C4_hBDE4(1);
            if (++D_801DFDCC_hBDE4 >= 3) {
                D_801DFDCC_hBDE4 = 0;
            }
        }
        if (D_8007E9E8_hBDE4.h2 & 0x20) {
            func_801DF3C4_hBDE4(8);
            func_800DC498_hBDE4(0x10, 0xB);
            func_800DC624_hBDE4();
            D_801E034C_hBDE4 = 0;
            D_801E0348_hBDE4 = 0;
            D_801DFDD8_hBDE4 = 0;
            D_801E0350_hBDE4 = 0;
            D_801DFDEC_hBDE4 = 0;
            D_801DFDC8_hBDE4 = D_801DFD9C_hBDE4 * 0x10 + 0x10;
            if (D_801DFD9C_hBDE4 == 0) {
                func_801D9520_hBDE4(D_801E02B0_hBDE4, D_801E045C_hBDE4, D_801DFDCC_hBDE4);
            } else {
                func_801D95D4_hBDE4(D_801E045C_hBDE4, D_801DFDCC_hBDE4);
            }
            func_801D8B80_hBDE4(D_801DFDC8_hBDE4);
            func_801DA46C_hBDE4();
        }
        if (D_8007E9E8_hBDE4.h2 & 0x40) {
            func_801DF3C4_hBDE4(6);
            D_801DFDC8_hBDE4 = 0;
            func_801D8B80_hBDE4(0);
        }
        break;
    case 0:
        func_801DDEA4_hBDE4(x, y, D_801DFE30_hBDE4, 0x77, D_8007EE0C_hBDE4 + 0x14, 0, 0x808080);
        func_801DCEB8_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0x92), x + (0xB8 - func_801DC714_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0x92))) / 2, y + 0xE, 0x808080);
        func_800DC9D0_hBDE4();
        func_801DCEB8_hBDE4(func_801DDE90_hBDE4(D_800E6968_hBDE4, 0xD), D_801DFDD0_hBDE4, D_801DFDD4_hBDE4, 0x808080);
        func_800DC308_hBDE4();
        func_801DE804_hBDE4(D_801DFD9C_hBDE4, 0, D_8007EE0C_hBDE4 + 0x18, 5);
        if (D_8007E9E8_hBDE4.h6 & 0x1000) {
            func_801DF3C4_hBDE4(1);
            if (--D_801DFD9C_hBDE4 < 0) {
                D_801DFD9C_hBDE4 = 2;
            }
        }
        if (D_8007E9E8_hBDE4.h6 & 0x4000) {
            func_801DF3C4_hBDE4(1);
            if (++D_801DFD9C_hBDE4 >= 3) {
                D_801DFD9C_hBDE4 = 0;
            }
        }
        if (D_8007E9E8_hBDE4.h2 & 0x20) {
            func_801DF3C4_hBDE4(8);
            D_801DFDC8_hBDE4 = D_801DFD9C_hBDE4 + 1;
            func_801D8B80_hBDE4(D_801DFDC8_hBDE4);
            D_801DFDCC_hBDE4 = 0;
        }
        if (D_8007E9E8_hBDE4.h2 & 0x40) {
            func_801DF3C4_hBDE4(6);
            func_8003D504_hBDE4(D_801E029C_hBDE4);
            func_8003D504_hBDE4(D_801E045C_hBDE4);
            func_8003D504_hBDE4(D_801E02B8_hBDE4);
            func_8003D504_hBDE4(D_801E02B4_hBDE4);
            func_8003D504_hBDE4(D_801E02AC_hBDE4);
            func_8003D504_hBDE4(D_801E02A8_hBDE4);
            func_80041C0C_hBDE4(D_801E02A0_hBDE4);
            func_8003D504_hBDE4(D_801E02A0_hBDE4);
            return 1;
        }
        break;
    }
    func_801DE288_hBDE4(D_801DFD9C_hBDE4, D_8007EE0C_hBDE4 + 0x18, 4);
    return 0;
}

extern s32 *D_801DFE80_801DC3CC asm("D_801DFE80");

/* Copies 15 rows of 8 bytes from block `blk` of the buffer at D_801DFE80 (+0x40) into a 64-byte
 * stride destination, starting at column `col`. */
void func_801DC3CC(s32 col, u8 *dst, s32 blk) {
    s32 i;
    s32 *d;
    s32 *s;

    s = D_801DFE80_801DC3CC;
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

/* near-twin of func_801D4F1C (0 immediates changed) */
/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void func_801DC420(s32 col, u16 *buf, u16 *src) {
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
void LoadImage_c_b0_b704(Rect_c *, u16 *) asm("LoadImage");
s32 DrawSync_c_b0_b704(s32) asm("DrawSync");
void func_801D3C94_c_b0_1DC7CC_b704(void) asm("func_801DC7CC");
/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void func_801DC6A8(void) {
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
    LoadImage_c_b0_b704(&r, clut);
    DrawSync_c_b0_b704(0);
    func_801D3C94_c_b0_1DC7CC_b704();
}

typedef struct { u16 ofs; u8 pad2[2]; s16 w; u8 pad6[6]; u8 adv; } Glyph_801DC714;
typedef struct { u8 pad0[0xC]; u16 tbl[1]; } Font_801DC714;
extern Font_801DC714 *D_800E6908_801DC714 asm("D_800E6908");

/* Pixel width of a text string: printable characters (0x21..0xBD) and 0xDB use their glyph's
 * widths plus one; anything else (or a glyph with no data) counts 4. */
s32 func_801DC714(u8 *s) {
    s32 w;
    u8 c;
    Glyph_801DC714 *g;

    w = 0;
    c = *s;
    if (c != 0) {
        do {
            if ((u8)(c - 0x21) < 0x9D || c == 0xDB) {
                if (c == 0xDB) {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714->tbl[3] + (s32)D_800E6908_801DC714);
                } else {
                    g = (Glyph_801DC714 *)(D_800E6908_801DC714->tbl[*s - 0x21] + (s32)D_800E6908_801DC714);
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

/* near-twin of func_801D54F8 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_i;
extern s32 D_800E6908_i_b742 asm("D_800E6908");
u16 *func_8003D8F4_i_b742(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_i_b742(void *) asm("func_8003D504");
s32 StoreImage_i_b742(Rect_i *, u16 *) asm("StoreImage");
s32 LoadImage_i_b742(Rect_i *, u16 *) asm("LoadImage");
s32 DrawSync_i_b742(s32) asm("DrawSync");
/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void func_801DC7CC(void) {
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

    clut = *(u16 *)(*(u16 *)(D_800E6908_i_b742 + 0xC) + D_800E6908_i_b742 + 0xA);
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = func_8003D8F4_i_b742(0x20, 1, 6);
    dst = func_8003D8F4_i_b742(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage_i_b742(&rect, src);
    DrawSync_i_b742(0);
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
    LoadImage_i_b742(&rect, dst);
    DrawSync_i_b742(0);
    func_8003D504_i_b742(src);
    func_8003D504_i_b742(dst);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_C900;
typedef struct { u8 pad[4]; s16 x, y; u8 u, v; u16 clut; u8 w, h; u16 tpage; } ENT_C900;
extern PFT4_C900 *D_1F800014_hmC900 asm("D_1F800014"); void AddPrim_hmC900(void *, void *) asm("AddPrim");
void func_801DC900(s32 x, s32 y, ENT_C900 *e, void *ot, s32 cy, s32 col) { u32 cl = e->clut; PFT4_C900 *p = D_1F800014_hmC900; D_1F800014_hmC900 = p + 1; p->x0 = e->x + x; p->y0 = e->y + y; p->x1 = e->w + (e->x + x); p->y1 = e->y + y; p->x2 = e->x + x; p->y2 = e->h + (e->y + y); p->x3 = e->w + (e->x + x); p->y3 = e->h + (e->y + y); p->u0 = e->u; p->v0 = e->v; p->u1 = e->u + e->w; p->v1 = e->v; p->u2 = e->u; p->v2 = e->v + e->h; p->u3 = e->u + e->w; p->v3 = e->v + e->h; *(s32 *)&p->r0 = col; p->clut = (((cl >> 6) + cy) << 6) | (cl & 0x3F); p->tpage = e->tpage; ((u8 *)p)[3] = 9; p->code = 0x2C; AddPrim_hmC900(ot, p); }

typedef struct { u8 pad[0xC]; u16 off[1]; } Font_hCA78;
extern Font_hCA78 *Fnt_hCA78 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_hCA78;
extern u8 *D_800E6908_hCA78 asm("D_800E6908");
extern u8 *D_8007EE0C_hCA78 asm("D_8007EE0C");
extern s32 D_801DFDFC_hCA78 asm("D_801DFDFC");
void func_801DC900_hCA78(s32, s32, Gl_hCA78 *, u8 *, s32, u32) asm("func_801DC900");
/* Draw a string with the variable-width font; returns its width. */
s32 func_801DCA78(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_hCA78 *g;
    s32 w = 0;
    s32 flag = 0;
    s32 t;

    if (col == 0x404041) {
        col = 0x808080;
        flag = 1;
    }
    *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hCA78 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801DFDFC_hCA78 / 128;
    c[2] = c[2] * D_801DFDFC_hCA78 / 128;
    while (*s != 0) {
        if ((u8)(*s - 0x21) < 0x9D || *s == 0xDB) {
            if (*s == 0xDB) {
                g = (Gl_hCA78 *)(Fnt_hCA78->off[3] + (u32)Fnt_hCA78);
            } else {
                g = (Gl_hCA78 *)(Fnt_hCA78->off[*s - 0x21] + (u32)Fnt_hCA78);
            }
            if (g->h0 != 0) {
                func_801DC900_hCA78(x + w, y, g, D_8007EE0C_hCA78 + 0x10, flag, col);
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

typedef struct { u16 h0, h2; s16 h4; u8 pad[6]; u8 bC; } Gl_hCC60;
typedef struct { u8 pad[0xC]; u16 off[1]; } Fnt_hCC60;
extern Fnt_hCC60 *D_800E6908_hCC60 asm("D_800E6908");
/* Pixel width of a string, stepping over the control characters. */
s32 func_801DCC60(u8 *str) {
    u8 *s = str;
    Gl_hCC60 *p;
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
                p = (Gl_hCC60 *)(D_800E6908_hCC60->off[g - 1] + (u32)D_800E6908_hCC60);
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

const s32 D_801DFA8C = 0; /* aligns the jump table */
typedef struct { u8 pad[0xC]; u16 off[1]; } Font_h3F40_hCEB8;
extern Font_h3F40_hCEB8 *Fnt_h3F40_hCEB8 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_h3F40_hCEB8;
extern u8 *D_8007EE0C_hCEB8 asm("D_8007EE0C");
extern s32 D_801DFDFC_hCEB8 asm("D_801DFDFC");
void func_801DC900_hCEB8(s32, s32, Gl_h3F40_hCEB8 *, u8 *, s32, u32) asm("func_801DC900");
/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 func_801DCEB8(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_h3F40_hCEB8 *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hCEB8 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801DFDFC_hCEB8 / 128;
    c[2] = c[2] * D_801DFDFC_hCEB8 / 128;
    while (*s != 0) {
        if (*s == 0x20) {
            s++;
            w += 4;
        } else if (*s == 9) {
            s++;
            w += 0x80;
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
                p = (Gl_h3F40_hCEB8 *)(Fnt_h3F40_hCEB8->off[g - 1] + (u32)Fnt_h3F40_hCEB8);
                if (p->h0 != 0) {
                    func_801DC900_hCEB8(x + w, y + h, p, D_8007EE0C_hCEB8 + 0x10, 0, col);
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

typedef struct { s16 x, y, w, h; } Rc_h5210;
extern s32 func_800225A4_h5210(s32) asm("func_800225A4");
extern void func_801DC3CC_hD220(s32, u16 *, s32) asm("func_801DC3CC");
extern void func_801DC420_hD220(u8, u16 *, u16 *) asm("func_801DC420");
extern void LoadImage_h5210(Rc_h5210 *, u16 *) asm("LoadImage");
extern s32 DrawSync_h5210(s32) asm("DrawSync");
s32 func_801DD220(u8 *s, s32 pos) {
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
func_801DC3CC_hD220(n & 7, buf, code - 0x83BF);
break;
default:
g = func_800225A4_h5210(code);
func_801DC420_hD220(n & 7, buf, g);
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

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp16_hD450;
typedef struct { u8 tag[3]; u8 len; u32 code; } Mode_hD450;
extern u8 *D_1F800014_hD450 asm("D_1F800014");
extern u8 *D_8007EE0C_hD450 asm("D_8007EE0C");
void AddPrim_hD450(void *, void *) asm("AddPrim");
extern s32 D_801DFDFC_hD450 asm("D_801DFDFC");
/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void func_801DD450(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    Sp16_hD450 *p;
    Mode_hD450 *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hD450 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801DFDFC_hD450 / 128;
    c[2] = c[2] * D_801DFDFC_hD450 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (Sp16_hD450 *)D_1F800014_hD450;
        D_1F800014_hD450 = (u8 *)(p + 1);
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
        AddPrim_hD450(D_8007EE0C_hD450 + 0x14, p);
    }
    m = (Mode_hD450 *)D_1F800014_hD450;
    D_1F800014_hD450 = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_hD450(D_8007EE0C_hD450 + 0x14, m);
}

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp_hD628;
typedef struct { u8 tag[3]; u8 len; u32 code; } Md_hD628;
extern u8 *D_1F800014_hD628 asm("D_1F800014");
extern u8 *D_8007EE0C_hD628 asm("D_8007EE0C");
extern s32 D_801DFDFC_hD628 asm("D_801DFDFC");
extern void AddPrim_hD628(void *, void *) asm("AddPrim");
void func_801DD628(s32 x, s32 y, s32 n, s32 sel) {
    Sp_hD628 *p;
    Md_hD628 *m;
    s32 i, tu, tile;
    u32 page;
    u32 col;
    s32 w = 16, h = 16;



    i = 0;
    tu = (i >> 4) << 7;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    tile = 0;
    for (; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hD628 / 128;
        ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801DFDFC_hD628 / 128;
        ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801DFDFC_hD628 / 128;
        p = (Sp_hD628 *)D_1F800014_hD628;
        D_1F800014_hD628 = (u8 *)(p + 1);
        p->len = 3;
        p->code = 0x7C;
        p->x0 = x + i * 16;
        p->y0 = y;
        p->u0 = tu + i * w;
        p->v0 = tu * h;
        p->clut = 0x3231;
        p->r0 = col;
        p->g0 = col >> 8;
        p->b0 = col >> 16;
        AddPrim_hD628(D_8007EE0C_hD628 + 0x14, p);
    }
    m = (Md_hD628 *)D_1F800014_hD628;
    D_1F800014_hD628 = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_hD628(D_8007EE0C_hD628 + 0x14, m);
}

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp16_h4B58_hD7FC;
typedef struct { u8 tag[3]; u8 len; u32 code; } Mode_h4B58_hD7FC;
extern u8 *D_1F800014_hD7FC asm("D_1F800014");
extern u8 *D_8007EE0C_hD7FC asm("D_8007EE0C");
void AddPrim_h4B58_hD7FC(void *, void *) asm("AddPrim");
extern s32 D_801DFDFC_hD7FC asm("D_801DFDFC");
/* Draw one 16x16 character tile, dimmed by the menu fade level. */
void func_801DD7FC(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    Sp16_h4B58_hD7FC *p;
    Mode_h4B58_hD7FC *m;
    s32 tu;
    u32 page;

    *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hD7FC / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801DFDFC_hD7FC / 128;
    c[2] = c[2] * D_801DFDFC_hD7FC / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    p = (Sp16_h4B58_hD7FC *)D_1F800014_hD7FC;
    D_1F800014_hD7FC = (u8 *)(p + 1);
    p->len = 3;
    p->code = 0x7C;
    p->x0 = x;
    p->y0 = y;
    p->u0 = n * 16 + tu;
    p->v0 = tile * 16;
    p->clut = 0x3231;
    p->r0 = col;
    p->g0 = col >> 8;
    p->b0 = col >> 16;
    AddPrim_h4B58_hD7FC(D_8007EE0C_hD7FC + 0x14, p);
    m = (Mode_h4B58_hD7FC *)D_1F800014_hD7FC;
    D_1F800014_hD7FC = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_h4B58_hD7FC(D_8007EE0C_hD7FC + 0x14, m);
}

/* near-twin of func_801D6130 (0 immediates changed) */
extern u8 D_801F3D34_k_1DFE24_b743[] asm("D_801DFE24");
/* Convert a game-encoded string to Shift-JIS: control bytes become a full-width space, bytes
 * from 0xF8 start a two-byte code, and every code is looked up in the 2-byte glyph table. */
void func_801DD968(u8 *dst, u8 *src) {
    s32 c;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            *dst++ = D_801F3D34_k_1DFE24_b743[c * 2];
            *dst = D_801F3D34_k_1DFE24_b743[c * 2 + 1];
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

/* near-twin of func_801D61CC (0 immediates changed) */
extern s32 D_801F40D4_o3_1DFDFC_b744 asm("D_801DFDFC");
extern s32 D_801F4000_o3_1DFE30_b744 asm("D_801DFE30");
void func_8004257C_o3_b744(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
/* Draw the digits of `str` 12 pixels apart (other characters leave a gap), in `col` dimmed by
 * the menu fade level. */
void func_801DDA04(s32 x, s32 y, u8 *str, s32 a3, s32 col) {
    u8 *c;
    s32 d;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_o3_1DFDFC_b744 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_o3_1DFDFC_b744 / 128;
    c[2] = c[2] * D_801F40D4_o3_1DFDFC_b744 / 128;
    for (; *str != 0; str++, x += 12) {
        if (*str >= '0' && *str <= '9') {
            d = 0;
            if (*str != '0') {
                d = *str - '0';
            }
            func_8004257C_o3_b744(x, y, D_801F4000_o3_1DFE30_b744, d + 9, a3, 0, col);
        }
    }
}

s32 func_801DDA04_b12(s32, s32, s32, s32, s32) asm("func_801DDA04");
void func_801DDB38(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801DDA04_b12(arg0, arg1, arg2, arg3, 0x808080);
}

void func_8004257C_hDB60(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
extern s32 D_801DFDFC_hDB60 asm("D_801DFDFC");
extern s32 D_801DFE30_hDB60 asm("D_801DFE30");
void func_801DDB60(s32 x, s32 y, u8 *s, s32 col, s32 arg4) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * D_801DFDFC_hDB60 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801DFDFC_hDB60 / 128;
    p[2] = p[2] * D_801DFDFC_hDB60 / 128;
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
                func_8004257C_hDB60(x, y, D_801DFE30_hDB60, glyph + 0x15, arg4, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

s32 func_801DDB60_b4(s32, s32, s32, s32, s32) asm("func_801DDB60");

void func_801DDCC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801DDB60_b4(arg0, arg1, arg2, 0x808080, arg3);
}

typedef struct { u8 r, g, b, c; } Cl_hDCF0;
typedef struct { u8 p[4]; s16 h4; u8 p1[6]; u8 bC; } Gl_hDCF0;
typedef struct { u8 p[0xC]; u16 hC[1]; } Fo_hDCF0;
extern s32 D_801DFDFC_hDCF0 asm("D_801DFDFC");
extern Fo_hDCF0 *D_800E6908_hDCF0 asm("D_800E6908");
extern s32 D_8007EE0C_hDCF0 asm("D_8007EE0C");
extern void func_801DC900_hDCF0(s32, s32, Gl_hDCF0 *, s32, s32, s32) asm("func_801DC900");
void func_801DDCF0(s32 x, s32 y, u8 *s, s32 w, s32 c) {
    s32 n = 0;
    Gl_hDCF0 *g;
    Cl_hDCF0 *p;
    s32 t;

    *(u8 *)&c = *(u8 *)&c * D_801DFDFC_hDCF0 / 128;
    p = (Cl_hDCF0 *)&c;
    p->g = p->g * D_801DFDFC_hDCF0 / 128;
    p->b = p->b * D_801DFDFC_hDCF0 / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            g = (Gl_hDCF0 *)(D_800E6908_hDCF0->hC[*s - 0x29] + (s32)D_800E6908_hDCF0);
            func_801DC900_hDCF0(x + n + 4, y, g, D_8007EE0C_hDCF0 + 0x14, 0, c);
            t = n + 2;
            n = t + (g->h4 + g->bC);
        } else {
            n += 9;
        }
        s++;
    }
}

/* near-twin of func_801D5208 (0 immediates changed) */
extern u8 D_8005783C_b4_b708[] asm("D_8005783C");
extern u8 D_800719B0_b4_b708[] asm("D_800719B0");
/* Record B of table A: table 1 is 16-byte records at D_800719B0; the others are offset tables in
 * the D_8005783C archive (offset of table A at +4 + A*4, then u16 offsets of its records). */
u8 *func_801DDE48(s32 a, s32 b) {
    u8 *base = D_8005783C_b4_b708;
    u8 *t;

    if (a == 1) {
        return D_800719B0_b4_b708 + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

s32 func_801DDE90(s32 arg0, s32 arg1)
{
  unsigned short new_var;
  new_var = *((s32 *) ((arg1 * 2) + arg0));
  return arg0 + new_var;
}

/* near-twin of func_801D68BC (0 immediates changed) */
extern s32 D_801F40D4_h_1DFDFC_b745 asm("D_801DFDFC");
void func_8004257C_h_b745(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (D_801DFDFC / 128). */
void func_801DDEA4(s16 x, s16 y, s32 a2, s32 a3, s32 a4, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h_1DFDFC_b745 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h_1DFDFC_b745 / 128;
    c[2] = c[2] * D_801F40D4_h_1DFDFC_b745 / 128;
    func_8004257C_h_b745(x, y, a2, a3, a4, a5, col);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_DF5C;
extern PF3_DF5C *D_1F800014_hmDF5C asm("D_1F800014");
extern s16 D_801DFE00_hmDF5C asm("D_801DFE00"); extern s16 D_801DFE02_hmDF5C asm("D_801DFE02"); void AddPrim_hmDF5C(void *, void *) asm("AddPrim");
void func_801DDF5C(s32 x, s32 y, s32 flag, void *ot) { PF3_DF5C *p = D_1F800014_hmDF5C; D_1F800014_hmDF5C = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x; p->y0 = y; p->x1 = x; p->y1 = y + 0xC; p->x2 = x + 0x17; p->y2 = y + 6; if (flag != 0) { p->r0 = D_801DFE00_hmDF5C; p->g0 = D_801DFE00_hmDF5C - 0x80; p->b0 = D_801DFE00_hmDF5C - 0x80; if (D_801DFE00_hmDF5C > 0xF0) { D_801DFE02_hmDF5C = -1; } else if (D_801DFE00_hmDF5C < 0x90) { D_801DFE02_hmDF5C = 1; } D_801DFE00_hmDF5C += D_801DFE02_hmDF5C * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hmDF5C(ot, p); }

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp4_hE058;
typedef struct { u8 p[3]; u8 len; u32 w4; } Dm_hE058;
typedef struct { u8 r, g, b, c; } Cl_hE058;
extern s32 D_801DFDFC_hE058 asm("D_801DFDFC");
extern s32 D_801E0538_hE058[] asm("D_801E0538");
extern s32 D_801E0548_hE058[] asm("D_801E0548");
extern u8 *D_1F800014_hE058 asm("D_1F800014");
extern void AddPrim_hE058(void *, void *) asm("AddPrim");
static __inline__ u8 ColG(u32 c) { return c >> 8; }
static __inline__ u8 ColB(u32 c) { return c >> 16; }
void func_801DE058(s32 i, s32 x, s32 y, void *ot, u32 c) {
    Cl_hE058 *q;
    Sp4_hE058 *p, *o;
    Dm_hE058 *m;
    s32 k = i;
    u8 r, g, b;

    ((Cl_hE058 *)&c)->r = ((Cl_hE058 *)&c)->r * D_801DFDFC_hE058 / 128;
    q = (Cl_hE058 *)&c;
    q->g = q->g * D_801DFDFC_hE058 / 128;
    q->b = q->b * D_801DFDFC_hE058 / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += D_801E0538_hE058[i];
    y += D_801E0548_hE058[i];
    p = (Sp4_hE058 *)D_1F800014_hE058;
    o = p + 1;
    D_1F800014_hE058 = (u8 *)(p + 2);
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
    r = ColB(c);
    g = ColG(c);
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
    AddPrim_hE058(ot, p);
    AddPrim_hE058(ot, o);
    m = (Dm_hE058 *)D_1F800014_hE058;
    D_1F800014_hE058 = (u8 *)(m + 1);
    m->len = 1;
    m->w4 = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim_hE058(ot, m);
}

s32 func_801DF0F8_b5(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801DF0F8");
extern s32 D_801DFE8C_b5 asm("D_801DFE8C");

void func_801DE23C(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801DF0F8_b5(arg0, arg1, 0x1000, arg2, 0, 0, D_801DFE8C_b5, arg3, 0x707070);
}

typedef struct { s32 w[6]; } T6_hE288;
typedef struct { s32 w[3]; } T3_hE288;
typedef struct { u8 p[0x2DE0]; s32 w2DE0; u8 p1[0x2C8]; s16 h30AC, h30AE; } Sa_hE288;
extern T6_hE288 D_801DFC94_hE288 asm("D_801DFC94");
extern s32 D_801DFDFC_hE288 asm("D_801DFDFC");
extern s32 D_801DFE04_hE288 asm("D_801DFE04");
extern s32 D_801DFE08_hE288 asm("D_801DFE08");
extern s32 D_801DFE0C_hE288 asm("D_801DFE0C");
extern s32 func_801DEF10_hE288(s32, s32, s32, s32) asm("func_801DEF10");
extern s32 D_800E21F4_hE288 asm("D_800E21F4");
extern s32 func_801DDEA4_hE288(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_801DFE30_hE288 asm("D_801DFE30");
extern s32 func_801DE23C_hE288(s32, s32, s32, s32) asm("func_801DE23C");
extern s32 D_8007EE0C_hE288 asm("D_8007EE0C");
extern Sa_hE288 D_8006EBC8_hE288 asm("D_8006EBC8");
extern u8 D_801DFCAC_hE288[] asm("D_801DFCAC");
extern s32 func_80029684_hE288(u8 *, u8 *, ...) asm("func_80029684");
extern s32 func_801DDB38_hE288(s32, s32, u8 *, s32) asm("func_801DDB38");
extern u32 D_8006B488_hE288 asm("D_8006B488");
extern u8 D_801DFCB0_hE288[] asm("D_801DFCB0");
extern s32 func_801DDCC8_hE288(s32, s32, u8 *, s32) asm("func_801DDCC8");
extern u8 D_801DFCC0_hE288[] asm("D_801DFCC0");
extern T3_hE288 D_801DFCC4_hE288 asm("D_801DFCC4");
extern u8 D_801DFCD0_hE288[] asm("D_801DFCD0");
extern u8 D_801DFCD4_hE288[] asm("D_801DFCD4");
void func_801DE288(s32 a, s32 pri, s32 fl) {
    T6_hE288 tb = D_801DFC94_hE288;
    u8 buf[16];
    u8 b1[8], b2[8], b3[8];
    s32 sv = D_801DFDFC_hE288;
    s32 i, y, n, base, cnt, col;
    s32 sec, min, hr, lo, mid, hi;

    if (fl & 1) {
        if (a != D_801DFE04_hE288) {
y = (tb.w[a] - D_801DFE08_hE288) / 10 * D_801DFE0C_hE288 + D_801DFE08_hE288;
            D_801DFE08_hE288 = y;
            if (D_801DFE0C_hE288 < 10) {
                D_801DFE0C_hE288++;
            } else {
                D_801DFE0C_hE288 = 0;
                D_801DFE04_hE288 = a;
            }
        } else {
            y = tb.w[a];
        }
        func_801DEF10_hE288(0x1BE, 0x16F, 0x800, pri);
        if (D_800E21F4_hE288 == 0) {
            D_801DFDFC_hE288 = 0x40;
        }
        base = 0x89;
        cnt = 2;
        func_801DDEA4_hE288(0x1BE, 0x16F, D_801DFE30_hE288, 0x88, pri, 0, 0x808080);
        func_801DE23C_hE288(0x1BE, 0x16F, (s16)y, D_8007EE0C_hE288 + 0x10);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == a) {
                col = 0x4E77;
            }
            func_801DDEA4_hE288(0x1BE, 0x16F, D_801DFE30_hE288, base + i, pri, 0, col);
        }
        D_801DFDFC_hE288 = sv;
    }
    if (fl & 4) {
        func_801DDEA4_hE288(0x1E, 0x186, D_801DFE30_hE288, 6, pri, 0, 0x808080);
        func_80029684_hE288(buf, D_801DFCAC_hE288, D_8006EBC8_hE288.h30AE < 100 ? D_8006EBC8_hE288.h30AE : 99);
        func_801DDB38_hE288(0x2C, 0x188, buf, pri);
        func_801DDEA4_hE288(0x42, 0x188, D_801DFE30_hE288, 0x13, pri, 0, 0x808080);
        func_80029684_hE288(buf, D_801DFCAC_hE288, D_8006EBC8_hE288.h30AC < 100 ? D_8006EBC8_hE288.h30AC : 99);
        func_801DDB38_hE288(0x4E, 0x188, buf, pri);
        sec = D_8006B488_hE288 / 60;
        min = sec / 60;
        sec = sec % 60;
        hr = min / 60;
        min = min % 60;
        func_801DDEA4_hE288(0x74, 0x17E, D_801DFE30_hE288, 0x24, pri, 0, 0x808080);
        func_80029684_hE288(buf, D_801DFCB0_hE288, hr, min, sec);
        func_801DDCC8_hE288(0x94, 0x17E, buf, pri);
        func_80029684_hE288(buf, D_801DFCC0_hE288, D_8006EBC8_hE288.w2DE0);
        lo = D_8006EBC8_hE288.w2DE0 % 1000;
        mid = D_8006EBC8_hE288.w2DE0 / 1000 % 1000;
        hi = D_8006EBC8_hE288.w2DE0 / 1000 / 1000 % 1000;
        *(T3_hE288 *)buf = D_801DFCC4_hE288;
        if (mid == 0 && hi == 0) {
            func_80029684_hE288(b1, D_801DFCD0_hE288, lo);
        } else {
            func_80029684_hE288(b1, D_801DFCD4_hE288, lo);
        }
        if (hi == 0) {
            func_80029684_hE288(b2, D_801DFCD0_hE288, mid);
        } else {
            func_80029684_hE288(b2, D_801DFCD4_hE288, mid);
        }
        func_80029684_hE288(b3, D_801DFCD0_hE288, hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[10] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
            if (hi > 0) {
                buf[0] = b3[0];
                buf[1] = b3[1];
                buf[2] = b3[2];
                buf[3] = ',';
            }
        }
        func_801DDCC8_hE288(0x7C, 0x190, buf, pri);
        func_801DDEA4_hE288(0xD4, 0x190, D_801DFE30_hE288, 0x21, pri, 0, 0x808080);
    }
}

typedef struct { s32 w[6]; } T6_hE804;
typedef struct { s32 w[3]; } T3_hE804;
typedef struct { u8 p[0x2DE0]; s32 w2DE0; u8 p1[0x2C8]; s16 h30AC, h30AE; } Sa_hE804;
extern T6_hE804 D_801DFC94_hE804 asm("D_801DFC94");
extern s32 D_801DFDFC_hE804 asm("D_801DFDFC");
extern s32 D_801DFE14_hE804 asm("D_801DFE14");
extern s32 D_801DFE18_hE804 asm("D_801DFE18");
extern s32 D_801DFE1C_hE804 asm("D_801DFE1C");
extern s32 func_801DEF10_hE804(s32, s32, s32, s32) asm("func_801DEF10");
extern s32 D_800E21F4_hE804 asm("D_800E21F4");
extern s32 func_801DDEA4_hE804(s32, s32, s32, s32, s32, s32, s32) asm("func_801DDEA4");
extern s32 D_801DFE30_hE804 asm("D_801DFE30");
extern s32 func_801DE23C_hE804(s32, s32, s32, s32) asm("func_801DE23C");
extern s32 D_8007EE0C_hE804 asm("D_8007EE0C");
extern Sa_hE804 D_8006EBC8_hE804 asm("D_8006EBC8");
extern u8 D_801DFCAC_hE804[] asm("D_801DFCAC");
extern s32 func_80029684_hE804(u8 *, u8 *, ...) asm("func_80029684");
extern s32 func_801DDB38_hE804(s32, s32, u8 *, s32) asm("func_801DDB38");
extern u32 D_8006B488_hE804 asm("D_8006B488");
extern u8 D_801DFCB0_hE804[] asm("D_801DFCB0");
extern s32 func_801DDCC8_hE804(s32, s32, u8 *, s32) asm("func_801DDCC8");
extern u8 D_801DFCC0_hE804[] asm("D_801DFCC0");
extern T3_hE804 D_801DFCC4_hE804 asm("D_801DFCC4");
extern u8 D_801DFCD0_hE804[] asm("D_801DFCD0");
extern u8 D_801DFCD4_hE804[] asm("D_801DFCD4");
void func_801DE804(s32 a, s32 b, s32 pri, s32 fl) {
    T6_hE804 tb = D_801DFC94_hE804;
    u8 buf[16];
    u8 b1[8], b2[8], b3[8];
    s32 sv = D_801DFDFC_hE804;
    s32 i, y, col, base, cnt, hr, min, sec, lo, mid, hi, n;

    if (fl & 1) {
        if (a != D_801DFE14_hE804) {
n = (tb.w[a] - D_801DFE18_hE804) / 10;
y = n * D_801DFE1C_hE804 + D_801DFE18_hE804;
            D_801DFE18_hE804 = y;
            if (D_801DFE1C_hE804 < 10) {
                D_801DFE1C_hE804++;
            } else {
                D_801DFE1C_hE804 = 0;
                D_801DFE14_hE804 = a;
            }
        } else {
            y = tb.w[a];
        }
        func_801DEF10_hE804(0x1BE, 0x16F, 0x800, pri);
        if (D_800E21F4_hE804 == 0) {
            D_801DFDFC_hE804 = 0x40;
        }
        base = 0x97;
        cnt = 3;
        if (b == 0) {
            base = 0x94;
        }
        func_801DDEA4_hE804(0x1BE, 0x16F, D_801DFE30_hE804, 0x8B, pri, 0, 0x808080);
        func_801DE23C_hE804(0x1BE, 0x16F, (s16)y, D_8007EE0C_hE804 + 0x10);
        for (i = 0; i < cnt; i++) {
            col = 0x808080;
            if (i == a) {
                col = 0x4E77;
            }
            func_801DDEA4_hE804(0x1BE, 0x16F, D_801DFE30_hE804, base + i, pri, 0, col);
        }
        D_801DFDFC_hE804 = sv;
    }
    if (fl & 4) {
        func_801DDEA4_hE804(0x1E, 0x186, D_801DFE30_hE804, 6, pri, 0, 0x808080);
        func_80029684_hE804(buf, D_801DFCAC_hE804, D_8006EBC8_hE804.h30AE < 100 ? D_8006EBC8_hE804.h30AE : 99);
        func_801DDB38_hE804(0x2C, 0x188, buf, pri);
        func_801DDEA4_hE804(0x42, 0x188, D_801DFE30_hE804, 0x13, pri, 0, 0x808080);
        func_80029684_hE804(buf, D_801DFCAC_hE804, D_8006EBC8_hE804.h30AC < 100 ? D_8006EBC8_hE804.h30AC : 99);
        func_801DDB38_hE804(0x4E, 0x188, buf, pri);
        sec = D_8006B488_hE804 / 60;
        min = sec / 60;
        sec = sec % 60;
        hr = min / 60;
        min = min % 60;
        func_801DDEA4_hE804(0x74, 0x17E, D_801DFE30_hE804, 0x24, pri, 0, 0x808080);
        func_80029684_hE804(buf, D_801DFCB0_hE804, hr, min, sec);
        func_801DDCC8_hE804(0x94, 0x17E, buf, pri);
        func_80029684_hE804(buf, D_801DFCC0_hE804, D_8006EBC8_hE804.w2DE0);
        lo = D_8006EBC8_hE804.w2DE0 % 1000;
        mid = D_8006EBC8_hE804.w2DE0 / 1000 % 1000;
        hi = D_8006EBC8_hE804.w2DE0 / 1000 / 1000 % 1000;
        *(T3_hE804 *)buf = D_801DFCC4_hE804;
        if (mid == 0 && hi == 0) {
            func_80029684_hE804(b1, D_801DFCD0_hE804, lo);
        } else {
            func_80029684_hE804(b1, D_801DFCD4_hE804, lo);
        }
        if (hi == 0) {
            func_80029684_hE804(b2, D_801DFCD0_hE804, mid);
        } else {
            func_80029684_hE804(b2, D_801DFCD4_hE804, mid);
        }
        func_80029684_hE804(b3, D_801DFCD0_hE804, hi);
        buf[8] = b1[0];
        buf[9] = b1[1];
        buf[10] = b1[2];
        if (mid > 0 || hi > 0) {
            buf[4] = b2[0];
            buf[5] = b2[1];
            buf[6] = b2[2];
            buf[7] = ',';
            if (hi > 0) {
                buf[0] = b3[0];
                buf[1] = b3[1];
                buf[2] = b3[2];
                buf[3] = ',';
            }
        }
        func_801DDCC8_hE804(0x7C, 0x190, buf, pri);
        func_801DDEA4_hE804(0xD4, 0x190, D_801DFE30_hE804, 0x21, pri, 0, 0x808080);
    }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_ED8C;
typedef struct { u32 tag; u32 code; } DT_ED8C;
extern u8 *D_1F800014_hmED8C asm("D_1F800014"); extern s32 D_801DFDFC_hmED8C asm("D_801DFDFC"); void AddPrim_hmED8C(void *, void *) asm("AddPrim"); u16 GetClut_hmED8C(s32, s32) asm("GetClut");
void func_801DED8C(void *ot) { u32 col; s32 i, j; SP_ED8C *p; DT_ED8C *t; col = 0x808080; ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801DFDFC_hmED8C / 128; ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801DFDFC_hmED8C / 128; ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801DFDFC_hmED8C / 128; for (j = 0; j < 7; j++) { for (i = 0; i < 8; i++) { p = (SP_ED8C *)D_1F800014_hmED8C; D_1F800014_hmED8C = (u8 *)(p + 1); p->y0 = j << 6; p->x0 = i << 6; p->u0 = 0; p->v0 = 0x80; p->w = 0x40; p->h = 0x40; p->clut = GetClut_hmED8C(0x380, 0xC0); *(u32 *)&p->r0 = col; ((u8 *)p)[3] = 4; p->code = 0x64; AddPrim_hmED8C(ot, p); } } t = (DT_ED8C *)D_1F800014_hmED8C; D_1F800014_hmED8C = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE100020E; AddPrim_hmED8C(ot, t); }

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFC94);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCAC);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCB0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCC0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCC4);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCD0);

INCLUDE_RODATA("asm/ov_shop/nonmatchings/shop_801D2804", D_801DFCD4);

typedef struct { s16 vx, vy, vz, pad; } SV_h597C_hEF10;
typedef struct { s32 vx, vy, vz, pad; } VV_h597C_hEF10;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h597C_hEF10;
typedef struct { u8 r, g, b, cd; } Co_h597C_hEF10;
extern s32 D_801DFDFC_hEF10 asm("D_801DFDFC");
extern s32 D_801DFE88_hEF10 asm("D_801DFE88");
void RotMatrix_h597C_hEF10() asm("RotMatrix");
void ScaleMatrix_h597C_hEF10() asm("ScaleMatrix");
void func_80026404_hEF10() asm("func_80026404");
void SetRotMatrix_h597C_hEF10() asm("SetRotMatrix");
void SetTransMatrix_h597C_hEF10() asm("SetTransMatrix");
void func_8008EF24_hEF10() asm("func_8008EF24");
void func_8008EF68_hEF10() asm("func_8008EF68");
void func_8008EF78_hEF10() asm("func_8008EF78");
void func_8008EF4C_hEF10() asm("func_8008EF4C");
void func_80090E44_hEF10() asm("func_80090E44");
void func_801DEF10(s32 x, s32 y, s32 size, void *ot) {
    VV_h597C_hEF10 t;
    SV_h597C_hEF10 rot = {0};
    VV_h597C_hEF10 sc = {0xD99, 0x1000, 0x1000};
    Co_h597C_hEF10 col = {0x80, 0x80, 0x80};
    Mx_h597C_hEF10 m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix_h597C_hEF10(&rot, &m);
    ScaleMatrix_h597C_hEF10(&m, &sc);
    func_80026404_hEF10(&m, &t);
    SetRotMatrix_h597C_hEF10(&m);
    SetTransMatrix_h597C_hEF10(&m);
    func_8008EF24_hEF10(D_801DFE88_hEF10, 2);
    func_8008EF68_hEF10(D_801DFE88_hEF10, 3);
    func_8008EF78_hEF10(D_801DFE88_hEF10, 0xFE00);
    col.r = col.r * D_801DFDFC_hEF10 / 128;
    col.g = col.g * D_801DFDFC_hEF10 / 128;
    col.b = col.b * D_801DFDFC_hEF10 / 128;
    func_8008EF4C_hEF10(D_801DFE88_hEF10, &col);
    func_80090E44_hEF10(D_801DFE88_hEF10, ot);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5B64_hF0F8;
typedef struct { s32 vx, vy, vz, pad; } VV_h5B64_hF0F8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h5B64_hF0F8;
typedef struct { u8 r, g, b, cd; } Co_h5B64_hF0F8;
extern u8 *D_8007EE0C_hF0F8 asm("D_8007EE0C");
extern s32 D_801DFDFC_hF0F8 asm("D_801DFDFC");
void RotMatrix_h5B64_hF0F8() asm("RotMatrix");
void ScaleMatrix_h5B64_hF0F8() asm("ScaleMatrix");
void func_80026404_hF0F8() asm("func_80026404");
void SetRotMatrix_h5B64_hF0F8() asm("SetRotMatrix");
void SetTransMatrix_h5B64_hF0F8() asm("SetTransMatrix");
void func_8008EF24_hF0F8() asm("func_8008EF24");
void func_8008EF68_hF0F8() asm("func_8008EF68");
void func_8008EF78_hF0F8() asm("func_8008EF78");
void func_8008EF4C_hF0F8() asm("func_8008EF4C");
void func_80090E44_hF0F8() asm("func_80090E44");
void func_801DF0F8(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, s32 model, s32 unused, u32 rgb) {
    VV_h5B64_hF0F8 t;
    SV_h5B64_hF0F8 rot = {0};
    VV_h5B64_hF0F8 sc = {0x1000, 0x1000, 0x1000};
    Co_h5B64_hF0F8 col = *(Co_h5B64_hF0F8 *)&rgb;
    Mx_h5B64_hF0F8 m;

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
    RotMatrix_h5B64_hF0F8(&rot, &m);
    ScaleMatrix_h5B64_hF0F8(&m, &sc);
    func_80026404_hF0F8(&m, &t);
    SetRotMatrix_h5B64_hF0F8(&m);
    SetTransMatrix_h5B64_hF0F8(&m);
    if (anim) {
        func_8008EF24_hF0F8(model, 2);
    }
    func_8008EF68_hF0F8(model, anim - 1);
    func_8008EF78_hF0F8(model, 0xFE00);
    col.r = col.r * D_801DFDFC_hF0F8 / 128;
    col.g = col.g * D_801DFDFC_hF0F8 / 128;
    col.b = col.b * D_801DFDFC_hF0F8 / 128;
    func_8008EF4C_hF0F8(model, &col);
    func_80090E44_hF0F8(model, D_8007EE0C_hF0F8 + 0x14);
}



const s32 D_801DFpadF0F8 = 0; /* trailing word of the table */

/* near-twin of func_801D5D98 (0 immediates changed) */
extern volatile s32 D_801D61B0_801D5D98_1DFD04_b746 asm("D_801DFD04");
s32 DrawSync_801D5D98_b746(s32) asm("DrawSync");
void func_8003D504_801D5D98_b746(s32) asm("func_8003D504");
s32 func_8003D8F4_801D5D98_b746(s32, s32, s32) asm("func_8003D8F4");
void func_80044EE0_801D5D98_b746(s32) asm("func_80044EE0");
void func_8004582C_801D5D98_b746(s32) asm("func_8004582C");
void func_80045F14_801D5D98_b746(s32, s32, s32) asm("func_80045F14");
void func_800DC7EC_801D5D98_b746(s32, s32, s32, s32, s32) asm("func_800DC7EC");
/* Allocates a 0x7220-byte buffer, fills it from `arg0 + 0xD`, uploads it (with D_801DFD04 set
 * while the transfer runs), then frees it. */
void func_801DF32C(s32 arg0) {
    s32 buf;

    func_8004582C_801D5D98_b746(9);
    buf = func_8003D8F4_801D5D98_b746(0x7220, 0, 6);
    func_80045F14_801D5D98_b746(arg0 + 0xD, buf, 0);
    func_80044EE0_801D5D98_b746(0);
    D_801D61B0_801D5D98_1DFD04_b746 = 1;
    func_800DC7EC_801D5D98_b746(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync_801D5D98_b746(0);
    D_801D61B0_801D5D98_1DFD04_b746 = 0;
    func_8003D504_801D5D98_b746(buf);
}

s32 func_8004A18C_b13(s32, s32, s32, s32) asm("func_8004A18C");
void func_801DF3C4(s32 arg0) {
    func_8004A18C_b13(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b14(s32, s32, s32, s32) asm("func_8004A18C");
void func_801DF3EC(s32 arg0, s32 arg1) {
    func_8004A18C_b14(arg0, arg1, 0x80, 0x7F);
}
