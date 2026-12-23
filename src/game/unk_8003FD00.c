#include "common.h"

typedef struct { s16 x, y, w, h; } Rc_hFD00;
typedef struct { Rc_hFD00 clip; s16 ofs[2]; Rc_hFD00 tw; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; u32 dr[16]; } Dr_hFD00;
typedef struct { Rc_hFD00 disp; Rc_hFD00 screen; u8 f[4]; } Ds_hFD00;
typedef struct { Dr_hFD00 draw; Ds_hFD00 disp; u32 ot[32]; } Db_hFD00;
typedef struct { u16 h0, h2, h4, h6, h8; } Kp_hFD00;
extern s32 D_8007EE20_hFD00[2] asm("D_8007EE20");
extern u32 func_8003DC64_hFD00(s32) asm("func_8003DC64");
extern u8 D_8006B394_hFD00 asm("D_8006B394");
extern void func_8004A4AC_hFD00(u32) asm("func_8004A4AC");
extern void func_8004A518_hFD00(u32) asm("func_8004A518");
extern s32 DrawSync_hFD00(s32) asm("DrawSync");
extern s32 VSync_hFD00(s32) asm("VSync");
extern Kp_hFD00 D_8007E9E8_hFD00 asm("D_8007E9E8");
extern s32 D_8007EE38_hFD00 asm("D_8007EE38");
extern s32 D_1F800014_hFD00 asm("D_1F800014");
extern s32 D_1F80000C_hFD00 asm("D_1F80000C");
extern s32 StoreImage_hFD00(Rc_hFD00 *, s32) asm("StoreImage");
extern s32 LoadImage_hFD00(Rc_hFD00 *, s32) asm("LoadImage");
extern Dr_hFD00 *GetDrawEnv_hFD00(Dr_hFD00 *) asm("GetDrawEnv");
extern Ds_hFD00 *GetDispEnv_hFD00(Ds_hFD00 *) asm("GetDispEnv");
extern Dr_hFD00 *PutDrawEnv_hFD00(Dr_hFD00 *) asm("PutDrawEnv");
extern Ds_hFD00 *PutDispEnv_hFD00(Ds_hFD00 *) asm("PutDispEnv");
extern Dr_hFD00 *SetDefDrawEnv_hFD00(Dr_hFD00 *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern Ds_hFD00 *SetDefDispEnv_hFD00(Ds_hFD00 *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_80040780_hFD00(void) asm("func_80040780");
extern s32 func_80041F0C_hFD00(s32, s32) asm("func_80041F0C");
extern u32 *ClearOTagR_hFD00(u32 *, s32) asm("ClearOTagR");
extern void DrawOTag_hFD00(u32 *) asm("DrawOTag");
extern void func_8002B6C0_hFD00(void) asm("func_8002B6C0");
extern u8 D_8006B3F7_hFD00 asm("D_8006B3F7");
extern u8 D_8006B3F9_hFD00 asm("D_8006B3F9");
extern void func_80030680_hFD00(void) asm("func_80030680");
extern void func_800404F4_hFD00(u32 *) asm("func_800404F4");
extern u32 *D_8007EC18_hFD00 asm("D_8007EC18");
extern u32 *D_8007EE0C_hFD00 asm("D_8007EE0C");
extern void L8003F63C_hFD00(void) asm(".L8003F63C");
extern void func_8002FE30_hFD00(char *, ...) asm("func_8002FE30");
extern char D_800622E8_hFD00[] asm("D_800622E8");
extern u8 D_8006B456_hFD00 asm("D_8006B456");
extern u8 D_8006B457_hFD00 asm("D_8006B457");
extern void func_800307CC_hFD00(s32) asm("func_800307CC");
extern s8 D_8006B3EF_hFD00 asm("D_8006B3EF");
extern void func_80336E48_hFD00(void) asm("func_80336E48");
extern void func_803395E8_hFD00(void) asm("func_803395E8");
extern u8 D_8006B43D_hFD00 asm("D_8006B43D");
extern void func_8002BB70_hFD00(s32) asm("func_8002BB70");
extern s32 PadInfoAct_hFD00(s32, s32, s32) asm("PadInfoAct");
extern void func_8002BB1C_hFD00(Kp_hFD00 *, s32, s32) asm("func_8002BB1C");
extern void func_80042928_hFD00(s16, s16, s32, s32, u32 *, s32, s32) asm("func_80042928");
extern u8 D_8006B479_hFD00 asm("D_8006B479");
extern u16 D_80070ED8_hFD00 asm("D_80070ED8");
extern u8 D_8007E788_hFD00 asm("D_8007E788");
extern u8 D_800724E4_hFD00 asm("D_800724E4");
extern s32 D_8007EE10_hFD00 asm("D_8007EE10");
void func_8003FD00(void) {
    Dr_hFD00 odraw;
    Ds_hFD00 odisp;
    Db_hFD00 b[2];
    Rc_hFD00 r;
    s32 sv[2];
    s32 s14, sC, s38, img;
    Db_hFD00 *p;
    u32 *ot;
    s32 i, k, txt;
    s32 x, y;

    k = 0;
    if (func_8003DC64_hFD00(D_8007EE20_hFD00[0]) > 0x37FFF) {
        D_8006B394_hFD00 = 1;
        func_8004A4AC_hFD00(0);
        DrawSync_hFD00(0);
        D_8007E9E8_hFD00.h2 = D_8007E9E8_hFD00.h0 = 0xFFFF;
        VSync_hFD00(0);
        r.x = 0;
        r.y = 0x100;
        r.w = 0x140;
        r.h = 0xE0;
        s14 = D_1F800014_hFD00;
        sC = D_1F80000C_hFD00;
        s38 = D_8007EE38_hFD00;
        sv[0] = D_8007EE20_hFD00[0];
        sv[1] = D_8007EE20_hFD00[1];
        img = D_8007EE20_hFD00[0];
        D_8007EE20_hFD00[0] = img + 0x28000;
        D_8007EE20_hFD00[1] = img + 0x2C000;
        StoreImage_hFD00(&r, img);
        GetDrawEnv_hFD00(&odraw);
        GetDispEnv_hFD00(&odisp);
        D_1F800014_hFD00 = D_8007EE20_hFD00[0];
        asm("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(0x1F8003FC) : "t0", "memory");
        func_80040780_hFD00();
        asm("addiu $sp, $sp, 4\nlw $sp, 0($sp)\nnop" : : : "memory");
        SetDefDispEnv_hFD00(&b[0].disp, 0x140, 0, 0x140, 0xE0);
        SetDefDrawEnv_hFD00(&b[1].draw, 0x140, 0, 0x140, 0xE0);
        SetDefDrawEnv_hFD00(&b[0].draw, 0, 0, 0x140, 0xE0);
        SetDefDispEnv_hFD00(&b[1].disp, 0, 0, 0x140, 0xE0);
        for (i = 0; i != 2; i++) {
            b[i].disp.screen = odisp.screen;
            b[i].draw.isbg = 1;
            b[i].draw.dtd = 1;
            b[i].draw.r0 = 0x3C;
            b[i].draw.g0 = 0x78;
            b[i].draw.b0 = 0x78;
        }
        if (odisp.disp.x < 0x140) {
            p = &b[0];
            i = 0;
        } else {
            p = &b[1];
            i = 1;
        }
        txt = func_80041F0C_hFD00(3, 0x73756170);
        while (1) {
            p = p == &b[0] ? &b[1] : &b[0];
            ot = p->ot;
            ClearOTagR_hFD00(ot, 0x20);
            i = 1 - i;
            func_8002B6C0_hFD00();
            D_8007EE38_hFD00 = D_1F800014_hFD00 = D_8007EE20_hFD00[i];
            D_1F80000C_hFD00 = D_8007EE38_hFD00 + 0x2000;
            if (D_8006B3F7_hFD00 == 0) {
                asm volatile(".word 0x1000D");
            }
            func_80030680_hFD00();
            func_800404F4_hFD00(ot);
            D_8007EC18_hFD00 = ot;
            if ((D_8007E9E8_hFD00.h8 & 0x90F) == 0x90F) {
                L8003F63C_hFD00();
            }
            if (D_8006B3F9_hFD00 == 0) {
                func_8002FE30_hFD00("\n%s\n", D_800622E8_hFD00);
                func_8002FE30_hFD00("debug %B\n", D_8006B456_hFD00);
                func_800307CC_hFD00(1);
                if (D_8007E9E8_hFD00.h2 & 0x10) {
                    if (D_8006B456_hFD00 = (D_8006B456_hFD00 == 0)) {
                        D_8006B457_hFD00 = D_8006B456_hFD00;
                    }
                }
                func_8002FE30_hFD00("disp key %B\n\0\0\0" /* FAKE: padding, last string of the object */, D_8006B3EF_hFD00);
                if (D_8007E9E8_hFD00.h2 & 0x20) {
                    D_8006B3EF_hFD00 = D_8006B3EF_hFD00 == 0;
                }
            }
            if (D_8006B3F7_hFD00 == 0 && (D_8007E9E8_hFD00.h2 & 0x100)) {
                func_80336E48_hFD00();
                func_803395E8_hFD00();
            }
            if (D_8007E9E8_hFD00.h2 & 0xA000) {
                func_8002BB70_hFD00(D_8006B43D_hFD00 == 0);
                if (PadInfoAct_hFD00(0, -1, 1) == 0) {
                    D_8006B43D_hFD00 = 0;
                }
                if (D_8006B43D_hFD00 != 0) {
                    k = 0xE0;
                }
            }
            if (k != 0) {
                func_8002BB1C_hFD00(&D_8007E9E8_hFD00, 0, k);
                k -= 10;
                if (k < 0) {
                    k = 0;
                }
            }
            if (txt != 0) {
                x = odisp.disp.w / 2;
                y = odisp.disp.h / 2;
                func_80042928_hFD00(x, y - 0x14, txt, 1, ot, 3, 0x808080);
                if (PadInfoAct_hFD00(0, -1, 1) != 0) {
                    if (D_8006B43D_hFD00 != 0) {
                        func_80042928_hFD00(x, y + 4, txt, 2, ot, 3, 0x808080);
                    } else {
                        func_80042928_hFD00(x, y + 4, txt, 3, ot, 3, 0x808080);
                    }
                }
                if (D_8006B479_hFD00 == 0 && D_80070ED8_hFD00 >= 0x34 && D_8007E788_hFD00 != 0) {
                    if (D_800724E4_hFD00 != 0) {
                        func_80042928_hFD00(x, y + 0x18, txt, 4, ot, 3, 0x808080);
                    } else {
                        func_80042928_hFD00(x, y + 0x18, txt, 5, ot, 3, 0x808080);
                    }
                    if (D_8007E9E8_hFD00.h2 & 0x5000) {
                        D_800724E4_hFD00 = D_800724E4_hFD00 == 0;
                    }
                }
            }
            DrawSync_hFD00(0);
            VSync_hFD00(0);
            PutDispEnv_hFD00(&p->disp);
            if (D_8007E9E8_hFD00.h2 & 0x800) {
                break;
            }
            PutDrawEnv_hFD00(&p->draw);
            DrawOTag_hFD00(&p->ot[31]);
        }
        if (p->draw.clip.x != odraw.clip.x) {
            p = p == &b[0] ? &b[1] : &b[0];
            ot = p->ot;
            ClearOTagR_hFD00(ot, 0x20);
            i = 1 - i;
            D_8007EE38_hFD00 = D_1F800014_hFD00 = D_8007EE20_hFD00[i];
            func_800404F4_hFD00(ot);
            DrawSync_hFD00(0);
            VSync_hFD00(0);
            PutDispEnv_hFD00(&odisp);
            PutDrawEnv_hFD00(&odraw);
            if (D_8006B479_hFD00 == 1) {
                DrawOTag_hFD00(&p->ot[31]);
            }
        }
        DrawSync_hFD00(0);
        D_1F800014_hFD00 = s14;
        D_1F80000C_hFD00 = sC;
        D_8007EE38_hFD00 = s38;
        r.x = 0;
        r.y = 0x100;
        r.w = 0x140;
        r.h = 0xE0;
        D_8007EE20_hFD00[0] = sv[0];
        D_8007EE20_hFD00[1] = sv[1];
        LoadImage_hFD00(&r, img);
        DrawSync_hFD00(0);
        D_8006B394_hFD00 = 0;
        func_8004A518_hFD00(0);
        D_8007EC18_hFD00 = D_8007EE0C_hFD00;
        D_8007EE10_hFD00 = VSync_hFD00(-1);
        VSync_hFD00(0);
        func_8002B6C0_hFD00();
    }
}

typedef struct { s16 x, y, w, h; } Rc_h04F4;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_h04F4;
typedef struct { u8 p[0x14]; F4_h04F4 *w14; } Sc_h04F4;
extern u8 *D_1F800014_h04F4 asm("D_1F800014");
extern void func_80011574_h04F4(void *) asm("func_80011574");
extern void func_800114A4_h04F4(void *, s32) asm("func_800114A4");
extern u16 GetTPage_h04F4(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_h04F4(void *, void *) asm("AddPrim");
extern s16 D_80086FC8_h04F4 asm("D_80086FC8");
extern s32 func_80025114_h04F4(s32) asm("func_80025114");
extern s32 func_80025044_h04F4(s32) asm("func_80025044");
void func_800404F4(u8 *ot) {
    Rc_h04F4 r;
    s32 pad[8];
    s32 n, w, h, m;
    s32 i, j;
    s32 a, b;

    r.x = 0;
    r.y = 0x100;
    r.w = 0x140;
    r.h = 0xE0;
    w = 0x140;
    h = 0xE0;
    m = 7;
    n = 0x40;
    D_80086FC8_h04F4 += 6;
    a = (func_80025114_h04F4(D_80086FC8_h04F4) + 0x1000) >> 7;
    b = (func_80025044_h04F4(D_80086FC8_h04F4) + 0x1000) >> 7;
    for (i = 0; i < w / n; i++) {
        for (j = 0; j < h / m; j++) {
            s32 x, y;
            F4_h04F4 *p = (F4_h04F4 *)D_1F800014_h04F4;
            D_1F800014_h04F4 = (u8 *)(p + 1);
            x = i * n;
            y = j * m;
            func_80011574_h04F4(p);
            func_800114A4_h04F4(p, 0);
            p->r0 = a - 0x80;
            p->g0 = 0x80;
            p->b0 = b - 0x80;
            p->u0 = (r.x + x) & 0x3F;
            p->v0 = r.y + y;
            p->u1 = ((r.x + x) & 0x3F) + n;
            p->v1 = r.y + y;
            p->u2 = (r.x + x) & 0x3F;
            p->v2 = r.y + y + m;
            p->u3 = ((r.x + x) & 0x3F) + n;
            p->v3 = r.y + y + m;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + n;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + m;
            p->x3 = x + n;
            p->y3 = y + m;
            p->tpage = GetTPage_h04F4(2, 0, r.x + x, r.y);
            AddPrim_h04F4(ot + 8, p);
        }
    }
}

typedef struct { s16 x, y, w, h; } Rc_h0780;
typedef struct { Rc_h0780 a; u8 p[0x10]; } De_h0780;
extern u16 *D_1F800014_h0780 asm("D_1F800014");
extern void GetDispEnv_h0780(De_h0780 *) asm("GetDispEnv");
extern void StoreImage_h0780(Rc_h0780 *, u16 *) asm("StoreImage");
extern void LoadImage_h0780(Rc_h0780 *, u16 *) asm("LoadImage");
extern s32 DrawSync_h0780(s32) asm("DrawSync");
extern s32 AverageZ3_h0780(s32, s32, s32) asm("AverageZ3");
void func_80040780(void) {
    De_h0780 d;
    Rc_h0780 r;
    u16 *p, *b0 = D_1F800014_h0780, *b1 = (u16 *)((u8 *)b0 + 0x8000);
    s32 i, j;

    GetDispEnv_h0780(&d);
    r = d.a;
    r.w = 0x40;
    StoreImage_h0780(&r, b0);
    DrawSync_h0780(0);
    for (i = 0; i != 5; i++) {
        if (i & 1) {
            p = b1;
        } else {
            p = b0;
        }
        r = d.a;
        r.x += (i + 1) * 0x40;
        r.w = 0x40;
        if (i != 5) {
            if (i & 1) {
                StoreImage_h0780(&r, b0);
            } else {
                StoreImage_h0780(&r, b1);
            }
        }
        j = 0;
do {
    u16 c = *p;
            s32 z = AverageZ3_h0780((c & 0x1F) << 2, (c & 0x3E0) >> 3, (c & 0x7C00) >> 8);
            *p++ = z | (z << 5) | (z << 10) | 0x8000;
j++;
        } while (j != 0x4000);
        r.x = i << 6;
        r.y = 0x100;
        LoadImage_h0780(&r, p - 0x4000);
    }
    DrawSync_h0780(0);
}
