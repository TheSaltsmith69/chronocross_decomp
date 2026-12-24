#include "common.h"

typedef struct { u8 p[0x3374]; u8 t[1]; } S8006EBC8h;
extern S8006EBC8h D_8006EBC8_h asm("D_8006EBC8");
extern u8 *D_800E4190[];
extern u8 D_800E3A04[];
typedef struct { u8 p[0x5C]; u32 f[1]; } S800E3A50_5C;
extern S800E3A50_5C D_800E3A50_5C asm("D_800E3A50");
typedef struct { u8 p[0x1A4]; s32 a; s32 b; s32 c; u8 q[0x2FC - 0x1B0]; s16 h; } S800E3A50_h;
extern S800E3A50_h D_800E3A50_h asm("D_800E3A50");
void func_800AD2C0(s32, s32, s32, s32, s32, s32);
extern s32 D_8007E6C0[];
extern s32 D_800E6480;
extern u8 *D_1F800004;
typedef struct { u16 h0; u16 a[20]; u16 b[20]; u16 h52; u16 h54; } S800E6910;
extern S800E6910 D_800E6910;

s32 CdControlB(s32, s32, s32 *);
s32 VSync(s32);
s32 func_80044B0C(s32);
void func_80044EE0(s32);
s32 func_800458F4(s32);
extern u8 D_8006B3F5;
extern s32 D_800E2200;

void func_800A44A4(void) {
    if (D_8006B3F5 != 0) {
        func_800458F4(0);
        func_80044EE0(0);
        func_80044B0C(0);
        func_80044EE0(0);
        VSync(3);
        do {
            VSync(3);
        } while (CdControlB(8, 0, &D_800E2200) == 0);
    }
}

s32 PCopen(s32, s32, s32);
s32 PCread(s32, s32, s32);
void func_80028614(s32);

void func_800A4518(s32 arg0, u8 *arg1, s32 arg2) {
    s32 fd;

    fd = PCopen(arg0, 0, 0);
    PCread(fd, arg1, arg2);
    func_80028614(fd);
}

void func_80044EE0_h4574(s32) asm("func_80044EE0");
void func_800A4518_h4574(char *, void *, s32) asm("func_800A4518");
void CdIntToPos_h4574(s32, u8 *) asm("CdIntToPos");
s32 VSync_h4574(s32) asm("VSync");
s32 CdControlB_h4574(s32, u8 *, u8 *) asm("CdControlB");
void func_80044B0C_h4574(s32) asm("func_80044B0C");
void func_80045E78_h4574(s32, void *, s32, s32) asm("func_80045E78");
extern u8 D_800E2200_h4574[] asm("D_800E2200");
extern void *D_80087950_h4574[] asm("D_80087950");
extern u8 D_8006B3F5_h4574 asm("D_8006B3F5");
extern u8 D_8006B47A_h4574 asm("D_8006B47A");
/* Load the file tables of disc n; returns 0 if fine, 2 for a wrong disc type, 3 for the other disc. */
s32 func_800A4574(s32 n) {
    s32 buf[12];
    u8 loc[8];
    s32 r;

    func_80044EE0_h4574(0);
    if (D_8006B3F5_h4574 == 0) {
        r = 0;
        if (n == 1) {
            func_800A4518_h4574("c:\\work\\cdrom.mdg", D_80087950_h4574[0], 0x60E0);
            func_800A4518_h4574("c:\\work\\cdrom.fid", D_80087950_h4574[1], 0x22);
            func_800A4518_h4574("c:\\work\\cdrom.fnd", D_80087950_h4574[2], 0x60E00);
        } else {
            func_800A4518_h4574("c:\\work\\cdrom2.mdg", D_80087950_h4574[0], 0x60E0);
            func_800A4518_h4574("c:\\work\\cdrom2.fid", D_80087950_h4574[1], 0x22);
            func_800A4518_h4574("c:\\work\\cdrom2.fnd\0A    ", D_80087950_h4574[2], 0x60E00);
        }
        D_8006B47A_h4574 = n;
    } else {
        CdIntToPos_h4574(0, loc);
        do {
            VSync_h4574(3);
            CdControlB_h4574(1, 0, D_800E2200_h4574);
        } while (!(D_800E2200_h4574[0] & 0x10));
        do {
            VSync_h4574(3);
            CdControlB_h4574(1, 0, D_800E2200_h4574);
        } while (D_800E2200_h4574[0] & 0x10);
        do {
            VSync_h4574(3);
            r = CdControlB_h4574(1, 0, D_800E2200_h4574);
        } while (!(D_800E2200_h4574[0] & 2) || r == 0);
        do {
            VSync_h4574(3);
        } while (CdControlB_h4574(0x13, 0, D_800E2200_h4574) == 0);
        do {
            VSync_h4574(3);
        } while (CdControlB_h4574(2, loc, D_800E2200_h4574) == 0);
        VSync_h4574(3);
        r = CdControlB_h4574(0x15, 0, D_800E2200_h4574);
        VSync_h4574(3);
        if (((D_800E2200_h4574[0] & 1) && (D_800E2200_h4574[1] & 0x40)) || r == 0) {
            return 2;
        }
        func_80044B0C_h4574(0xA0);
        func_80044EE0_h4574(0);
        VSync_h4574(3);
        VSync_h4574(3);
        func_80045E78_h4574(0x17, buf, 0x2C, 0);
        func_80044EE0_h4574(0);
        r = 2;
        if (buf[8] == 0x4F524843 && buf[9] == 0x52434F4E) {
            r = 3;
            if (*(u8 *)buf == n) {
                func_80045E78_h4574(0x18, D_80087950_h4574[0], 0x60E0, 0);
                r = 0;
                func_80044EE0_h4574(0);
                func_80045E78_h4574(0x25, D_80087950_h4574[1], 0x22, 0);
                func_80044EE0_h4574(0);
            }
        }
    }
    if (r == 0) {
        D_8006B47A_h4574 = n;
    }
    return r;
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_h4874;
extern u8 D_800E14E8_h4874[] asm("D_800E14E8");
extern FT4_h4874 D_800E2388_h4874[4][2] asm("D_800E2388");
extern u8 D_800E24C8_h4874[] asm("D_800E24C8");
void AddPrim_h4874(void *, void *) asm("AddPrim");
/* Draw the enabled button icons right-aligned at x = 0x130. */
void func_800A4874(void *ot, s32 n) {
    s32 w = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E24C8_h4874[i] != 0) {
            w += D_800E14E8_h4874[i * 4 + 2];
            (*(D_800E2388_h4874 + i))[n].x0 = 0x130 - w;
            (*(D_800E2388_h4874 + i))[n].y0 = D_800E14E8_h4874[i * 4 + 1] + 8;
            (*(D_800E2388_h4874 + i))[n].x1 = D_800E14E8_h4874[i * 4 + 2] + 0x130 - w;
            (*(D_800E2388_h4874 + i))[n].y1 = D_800E14E8_h4874[i * 4 + 1] + 8;
            (*(D_800E2388_h4874 + i))[n].x2 = 0x130 - w;
            (*(D_800E2388_h4874 + i))[n].y2 = D_800E14E8_h4874[i * 4 + 1] + 8 + D_800E14E8_h4874[i * 4 + 3];
            (*(D_800E2388_h4874 + i))[n].x3 = D_800E14E8_h4874[i * 4 + 2] + 0x130 - w;
            (*(D_800E2388_h4874 + i))[n].y3 = D_800E14E8_h4874[i * 4 + 1] + 8 + D_800E14E8_h4874[i * 4 + 3];
            AddPrim_h4874(ot, &(*(D_800E2388_h4874 + i))[n]);
        }
    }
}

typedef struct { s32 tag, c; s16 x0, y0; s32 u0; s16 x1, y1; s32 u1; s16 x2, y2; s32 u2; s16 x3, y3; s32 u3; } FT4_h49E4;
extern FT4_h49E4 D_800E2298_h49E4[3][2] asm("D_800E2298");
void AddPrim_h49E4(void *, void *) asm("AddPrim");
void func_800A49E4(s32 x, s32 y, void *ot, s32 n, s32 on) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800E2298_h49E4[i][n].x0 = x;
        D_800E2298_h49E4[i][n].y0 = y;
        D_800E2298_h49E4[i][n].x1 = x + 0x3C;
        D_800E2298_h49E4[i][n].y1 = y;
        D_800E2298_h49E4[i][n].x2 = x;
        D_800E2298_h49E4[i][n].y2 = y + 0xF;
        D_800E2298_h49E4[i][n].x3 = x + 0x3C;
        D_800E2298_h49E4[i][n].y3 = y + 0xF;
    }
    if (on == 0) {
        AddPrim_h49E4(ot, &D_800E2298_h49E4[1][n]);
    } else {
        AddPrim_h49E4(ot, &D_800E2298_h49E4[2][n]);
    }
    AddPrim_h49E4(ot, &D_800E2298_h49E4[0][n]);
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_h4AC4;
extern u8 D_800E14E8_h4AC4[] asm("D_800E14E8");
extern FT4_h4AC4 D_800E2388_h4AC4[4][2] asm("D_800E2388");
void func_80011574_h4AC4(void *) asm("func_80011574");
u16 GetClut_h4AC4(s32, s32) asm("GetClut");
u16 GetTPage_h4AC4(s32, s32, s32, s32) asm("GetTPage");
void func_800A4AC4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        FT4_h4AC4 *p = &D_800E2388_h4AC4[i][0];
        FT4_h4AC4 *q = &D_800E2388_h4AC4[i][1];

        func_80011574_h4AC4(p);
        p->u0 = D_800E14E8_h4AC4[i * 4];
        p->v0 = D_800E14E8_h4AC4[i * 4 + 1] + 0x70;
        p->u1 = D_800E14E8_h4AC4[i * 4] + D_800E14E8_h4AC4[i * 4 + 2];
        p->v1 = D_800E14E8_h4AC4[i * 4 + 1] + 0x70;
        p->u2 = D_800E14E8_h4AC4[i * 4];
        p->v2 = D_800E14E8_h4AC4[i * 4 + 1] + 0x70 + D_800E14E8_h4AC4[i * 4 + 3];
        p->u3 = D_800E14E8_h4AC4[i * 4] + D_800E14E8_h4AC4[i * 4 + 2];
        p->v3 = D_800E14E8_h4AC4[i * 4 + 1] + 0x70 + D_800E14E8_h4AC4[i * 4 + 3];
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p->clut = GetClut_h4AC4(0x30, 0xFB);
        p->tpage = GetTPage_h4AC4(0, 0, 0x380, 0x70);
        *q = *p;
    }
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_h4C4C;
extern FT4_h4C4C D_800E2298_h4C4C[3][2] asm("D_800E2298");
void func_800A4AC4_h4C4C(void) asm("func_800A4AC4");
void func_80011574_h4C4C(void *) asm("func_80011574");
u16 GetClut_h4C4C(s32, s32) asm("GetClut");
u16 GetTPage_h4C4C(s32, s32, s32, s32) asm("GetTPage");
void func_800A4C4C(void) {
    s32 i;

    func_800A4AC4_h4C4C();
    for (i = 0; i < 3; i++) {
        FT4_h4C4C *p = &D_800E2298_h4C4C[i][0];
        FT4_h4C4C *q = &D_800E2298_h4C4C[i][1];

        func_80011574_h4C4C(p);
        p->u0 = 0xA0;
        p->v0 = i * 15 + 0x80;
        p->u1 = 0xDC;
        p->v1 = i * 15 + 0x80;
        p->u2 = 0xA0;
        p->v2 = i * 15 + 0x8F;
        p->u3 = 0xDC;
        p->v3 = i * 15 + 0x8F;
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p->clut = GetClut_h4C4C(0x40, 0xFB);
        if (i == 0) {
            p->tpage = GetTPage_h4C4C(0, 2, 0x3A8, 0x80);
            p->code |= 2;
        } else {
            p->tpage = GetTPage_h4C4C(0, 0, 0x3A8, 0x80);
        }
        *q = p[0];
    }
}

void func_800A4DB0(void) {
    void func_8003F63C(void);
    extern u16 D_8007E9F0;
    if ((D_8007E9F0 & 0x90F) == 0x90F) {
        func_8003F63C();
    }
}

void func_800A4DE4(void) {
    extern s32 D_800E2238;
    func_8003D504(D_800E2238);
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } Tl_h4E0C;
typedef struct { u32 w[3]; } Dr_h4E0C;
extern void func_800A4E0C_h4E0C(void) asm("func_800A4E0C");
extern s32 func_8003D8F4_h4E0C(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_800E3A44_h4E0C asm("D_800E3A44");
extern s32 D_800E2238_h4E0C asm("D_800E2238");
extern void func_800D6C58_h4E0C(s32, s32, s32, s32, s32) asm("func_800D6C58");
extern Tl_h4E0C D_800E2248_h4E0C[] asm("D_800E2248");
extern void func_80011694_h4E0C(Tl_h4E0C *) asm("func_80011694");
extern u16 GetTPage_h4E0C(s32, s32, s32, s32) asm("GetTPage");
extern Dr_h4E0C D_800E2268_h4E0C[] asm("D_800E2268");
extern void SetDrawMode_h4E0C(Dr_h4E0C *, s32, s32, s32, s32) asm("SetDrawMode");
extern void DrawSync_h4E0C(s32) asm("DrawSync");
void func_800A4E0C_h4E0C(void)
{
  s32 new_var;
  D_800E2238_h4E0C = (new_var = func_8003D8F4_h4E0C(0x28000, 1, 2));
  func_800D6C58_h4E0C(D_800E3A44_h4E0C * 320, 0, 320, 0xE0, D_800E2238_h4E0C);
  func_80011694_h4E0C(&D_800E2248_h4E0C[0]);
  D_800E2248_h4E0C[0].r = 0;
  D_800E2248_h4E0C[0].g = 0;
  D_800E2248_h4E0C[0].b = 0;
  D_800E2248_h4E0C[0].y = 0;
  D_800E2248_h4E0C[0].x = 0;
  D_800E2248_h4E0C[0].w = 320;
  D_800E2248_h4E0C[0].h = 0xE0;
  D_800E2248_h4E0C[0].code |= 2;
  D_800E2248_h4E0C[1] = D_800E2248_h4E0C[0];
  SetDrawMode_h4E0C(&D_800E2268_h4E0C[0], 0, 0, GetTPage_h4E0C(0, 2, 0, 0), 0);
  SetDrawMode_h4E0C(&D_800E2268_h4E0C[1], 0, 0, GetTPage_h4E0C(0, 2, 0, 0), 0);
  DrawSync_h4E0C(0);
}

typedef struct { u8 r, g, b; } Cl_h4F44;
typedef struct { u32 tag; u8 r, g, b, c; s32 w[2]; } Tl_h4F44;
typedef struct { u32 a[3]; } Md_h4F44;
typedef struct { u8 p[8]; s16 h8, hA; u8 p1[0x4084]; } Fr_h4F44;
typedef struct { u8 p[0x5C]; u8 di[0x4014]; u32 ot[8]; } Db_h4F44;
typedef struct { u32 a : 24, l : 8; } Tg_h4F44;
#define SA(p, v) (((Tg_h4F44 *)(p))->a = (u32)(v))
extern void func_800A748C_h4F44(void) asm("func_800A748C");
extern Db_h4F44 *D_80086FB4_h4F44 asm("D_80086FB4");
extern void ClearOTagR_h4F44(void *, s32) asm("ClearOTagR");
extern s32 D_800E3A44_h4F44 asm("D_800E3A44");
extern Tl_h4F44 D_800E2248_h4F44[] asm("D_800E2248");
extern Md_h4F44 D_800E2268_h4F44[] asm("D_800E2268");
extern void func_800D6900_h4F44(void) asm("func_800D6900");
extern Fr_h4F44 D_8007EE88_h4F44[] asm("D_8007EE88");
extern void PutDrawEnv_h4F44(void *) asm("PutDrawEnv");
extern void PutDispEnv_h4F44(void *) asm("PutDispEnv");
extern void SetDispMask_h4F44(s32) asm("SetDispMask");
extern void ClearImage_h4F44(void *, s32, s32, s32) asm("ClearImage");
extern s32 D_800E2238_h4F44 asm("D_800E2238");
extern void func_800D6C94_h4F44(s32, s32, s32, s32, s32) asm("func_800D6C94");
extern void DrawOTag_h4F44(void *) asm("DrawOTag");
s32 func_800A4F44(void) {
    func_800A748C_h4F44();
    ClearOTagR_h4F44(D_80086FB4_h4F44->ot, 8);
    SA(&D_800E2248_h4F44[D_800E3A44_h4F44], ((Tg_h4F44 *)D_80086FB4_h4F44->ot)->a);
    SA(D_80086FB4_h4F44->ot, &D_800E2248_h4F44[D_800E3A44_h4F44]);
    SA(&D_800E2268_h4F44[D_800E3A44_h4F44], ((Tg_h4F44 *)D_80086FB4_h4F44->ot)->a);
    SA(D_80086FB4_h4F44->ot, &D_800E2268_h4F44[D_800E3A44_h4F44]);
    func_800D6900_h4F44();
    D_8007EE88_h4F44[D_800E3A44_h4F44].h8 = D_800E3A44_h4F44 * 320;
    D_8007EE88_h4F44[D_800E3A44_h4F44].hA = 0;
    PutDrawEnv_h4F44(D_80086FB4_h4F44);
    PutDispEnv_h4F44(D_80086FB4_h4F44->di);
    SetDispMask_h4F44(1);
    if (D_800E2248_h4F44[D_800E3A44_h4F44].r == 0xFC || D_800E2248_h4F44[D_800E3A44_h4F44].r == 0xFF) {
        ClearImage_h4F44(D_80086FB4_h4F44, 0, 0, 0);
        D_800E2248_h4F44[D_800E3A44_h4F44].r = D_800E2248_h4F44[D_800E3A44_h4F44].g = D_800E2248_h4F44[D_800E3A44_h4F44].b = 0xFF;
        return 0;
    }
    D_800E2248_h4F44[D_800E3A44_h4F44].r += 12;
    D_800E2248_h4F44[D_800E3A44_h4F44].g += 12;
    D_800E2248_h4F44[D_800E3A44_h4F44].b += 12;
    func_800D6C94_h4F44(D_800E3A44_h4F44 * 320, 0, 320, 224, D_800E2238_h4F44);
    DrawOTag_h4F44(&D_80086FB4_h4F44->ot[7]);
    return -1;
}

typedef struct { u8 pad[0x64]; s16 x64; s16 x66; s16 x68; s16 x6A; u8 rest[0x4090 - 0x6C]; } S8007EE88;
extern S8007EE88 D_8007EE88_s[2] asm("D_8007EE88");
void func_800A5150(void) {
    D_8007EE88_s[0].x66 = 10;
    D_8007EE88_s[1].x66 = 10;
    D_8007EE88_s[0].x68 = 0x100;
    D_8007EE88_s[1].x68 = 0x100;
    D_8007EE88_s[0].x64 = 0;
    D_8007EE88_s[1].x64 = 0;
    D_8007EE88_s[0].x6A = 0xD8;
    D_8007EE88_s[1].x6A = 0xD8;
}

extern S8007EE88 *D_80086FB4;
void SetDefDrawEnv(void *, s32, s32, s32, s32);
void SetDefDispEnv(void *, s32, s32, s32, s32);
void PutDrawEnv(void *);
void PutDispEnv(void *);
void func_800A5188(void) {
    SetDefDrawEnv(&D_8007EE88_s[0], 0, 0, 0x140, 0xE0);
    SetDefDrawEnv(&D_8007EE88_s[1], 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv((u8 *)&D_8007EE88_s[0] + 0x5C, 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv((u8 *)&D_8007EE88_s[1] + 0x5C, 0, 0, 0x140, 0xE0);
    func_800A5150();
    VSync(0);
    PutDrawEnv(D_80086FB4);
    PutDispEnv((u8 *)D_80086FB4 + 0x5C);
}

void ResetGraph(s32);
void InitGeom(void);
void func_80026784(s32, s32);
void func_800267A4(s32);
void func_800A5188(void);
void SetFarColor(s32, s32, s32);
void SetFogNear(s32, s32);
void SetBackColor(s32, s32, s32);
void func_800A5240(void) {
    ResetGraph(1);
    InitGeom();
    func_80026784(0xA0, 0x78);
    func_800267A4(0x80);
    func_800A5188();
    SetFarColor(0xFF, 0xFF, 0xFF);
    SetFogNear(0xBB8, 0x500);
    SetBackColor(0, 0, 0);
}

typedef struct { s32 vx; s32 vy; s32 vz; s32 pad; } V_a52;
typedef struct { s16 vx; s16 vy; s16 vz; s16 pad; } SV_a52;
typedef struct { s16 m[3][3]; s32 t[3]; } M_a52;
void VectorNormal_a52() asm("VectorNormal"); void OuterProduct12_a52() asm("OuterProduct12"); void ApplyMatrix_a52() asm("ApplyMatrix"); void PushMatrix_a52() asm("PushMatrix"); void PopMatrix_a52() asm("PopMatrix");
void func_800A52B0(M_a52 *m, SV_a52 *pos, SV_a52 *tgt, SV_a52 *up) {
    V_a52 v;
    V_a52 z;
    V_a52 x;
    V_a52 y;
    v.vx = up->vx;
    v.vy = up->vy;
    v.vz = up->vz;
    VectorNormal_a52(&v, &y);
    v.vx = tgt->vx - pos->vx;
    v.vy = tgt->vy - pos->vy;
    v.vz = tgt->vz - pos->vz;
    VectorNormal_a52(&v, &z);
    OuterProduct12_a52(&y, &z, &v);
    VectorNormal_a52(&v, &x);
    OuterProduct12_a52(&z, &x, &v);
    VectorNormal_a52(&v, &y);
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    PushMatrix_a52();
    ApplyMatrix_a52(m, pos, &v);
    m->t[0] = -v.vx;
    m->t[1] = -v.vy;
    m->t[2] = -v.vz;
    PopMatrix_a52();
}

void func_800A544C(u32 *p, s32 n) {
    n = n / 2;
    while (--n != -1) {
        *p++ |= 0x80008000;
    }
}

void func_800A5490(u32 *p, s32 n) {
    n = n / 2;
    while (--n != -1) {
        *p++ &= 0x7FFF7FFF;
    }
}

void func_80033588(s32, s32, s32, s32, s32);
void func_800A54D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80033588(arg0, arg3, arg4, arg1, arg2);
    DrawSync(0);
}

void func_8004582C(s32);
s32 func_80044924(s32);
void func_80045F14(s32, u8 *, s32);
extern u8 *D_800724E8;
void func_800A550C(s32 arg0) {
    s32 n;
    u8 *p;
    func_8004582C(5);
    n = arg0 * 3 + 0x85;
    p = func_8003D8F4(func_80044924(n), 1, 2);
    D_800724E8 = p;
    func_80045F14(n, p, 0);
}

extern s16 D_8007E6A8;
s32 func_80044DD4(void);
s32 func_800A5578(void) {
    if (func_80044DD4() != 0) {
        return -1;
    }
    D_8007E6A8 = -1;
    return 0;
}

typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } S8007E6F0;
extern S8007E6F0 D_8007E6F0;
extern s32 D_8007E698;
extern s32 D_8007E6B0;
void func_80046698(S8007E6F0 *, s32);
void func_800A55B4(s32 n) {
    s32 pad[2];
    s32 f;
    func_8004582C(5);
    f = n * 3;
    D_8007E6F0.a = f + 0x83;
    D_8007E6F0.b = D_8007E698 = (s32)func_8003D8F4(func_80044924(f + 0x83), 1, 2);
    D_8007E6F0.c = f + 0x84;
    D_8007E6F0.d = D_8007E6B0 = (s32)func_8003D8F4(func_80044924(f + 0x84), 1, 2);
    D_8007E6F0.e = 0;
    D_8007E6F0.f = 0;
    func_80046698(&D_8007E6F0, 0);
}

extern s16 D_8007E6A0;
extern s32 D_8007E698;
extern s32 D_8007E6B0;
void func_800A55B4(s32);
s32 func_800A565C(s32 n) {
    func_8004582C(5);
    if (func_80044DD4() != 0) {
        return -1;
    }
    if (n == D_8007E6A8) {
        return 0;
    }
    if (D_8007E6A0 == 0) {
        func_8003D504(D_8007E698);
        func_8003D504(D_8007E6B0);
        return D_8007E6A0 = -1;
    }
    func_800A55B4(n);
    D_8007E6A8 = n;
    return -1;
}

typedef struct { s32 b[0x2200]; } BIG_a57;
typedef struct { BIG_a57 *p; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } E_a57;
typedef struct { u16 a; u16 b; } W_a57;
extern E_a57 D_800E5598_a57[] asm("D_800E5598");
extern u16 D_800E14F8_a57[] asm("D_800E14F8");
extern BIG_a57 *D_8007E6D8_a57[] asm("D_8007E6D8");
extern s32 D_8007E778_a57[] asm("D_8007E778");
extern s32 D_8007E6C0_a57[] asm("D_8007E6C0");
void func_800A570C(void) {
    s32 i;
    func_8004582C(5);
    for (i = 0; i < 3; i++) {
        E_a57 *e = &D_800E5598_a57[i];
        e->p = (BIG_a57 *)func_8003D8F4(0x8800, 0, 2);
        e->h8 = D_800E14F8_a57[i * 2];
        e->hA = D_800E14F8_a57[i * 2 + 1];
        e->hC = 0;
        e->hE = i + 0xF0;
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_a57[i] == 0xFF) {
            break;
        }
        *D_800E5598_a57[i].p = *D_8007E6D8_a57[i];
        func_8003D504((s32)D_8007E6D8_a57[i]);
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_a57[i] == 0xFF) {
            break;
        }
        func_800A54D4(D_8007E778_a57[i], D_800E5598_a57[i].h8, D_800E5598_a57[i].hA, D_800E5598_a57[i].hC, D_800E5598_a57[i].hE);
        func_8003D504(D_8007E778_a57[i]);
        func_800C08AC(i);
    }
}

typedef struct { s32 a; u8 r[12]; } S800E5598b;
extern S800E5598b D_800E5598_b[] asm("D_800E5598");
void func_80094CD8(s32);
void func_8003D504(s32);
void func_800A58B4(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] != 0xFF) {
            func_80094CD8(D_800E5598_b[i].a);
        }
        func_8003D504(D_800E5598_b[i].a);
    }
}

typedef struct { u8 p[0xD8]; s32 fD8; u8 q[0x278 - 0xDC]; } A_a59;
extern A_a59 *D_800E257C_a59 asm("D_800E257C");
typedef struct { s32 f0; u8 p[0x2C]; } R_a59;
extern R_a59 D_800E5FA8_a59[] asm("D_800E5FA8");
extern u8 D_800E4914_a59[] asm("D_800E4914");
typedef struct { u8 p[0x304]; R_a59 r[6]; u8 q[0x664 - 0x424]; u8 b[6]; } S_a59;
extern S_a59 D_800E3A50_a59 asm("D_800E3A50");
R_a59 *func_800A593C(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) return 0;
        if (D_800E4914_a59[a] == 0xFF) return 0;
        D_800E5FA8_a59[a].f0 = D_800E257C_a59[D_800E4914_a59[a]].fD8;
        return &D_800E5FA8_a59[a];
    }
    if (a >= 6) return 0;
    if (D_800E3A50_a59.b[a] == 0xFF) return 0;
    D_800E3A50_a59.r[a].f0 = D_800E257C_a59[D_800E3A50_a59.b[a]].fD8;
    return &D_800E3A50_a59.r[a];
}

typedef struct { u8 p[0xD8]; s32 fD8; u8 q[0x278 - 0xDC]; } A_a5a;
extern A_a5a *D_800E257C_a5a asm("D_800E257C");
typedef struct { s32 f0; u8 p[0x2C]; } R_a5a;
extern R_a5a D_800E60D0_a5a[] asm("D_800E60D0");
extern u8 D_800E491C_a5a[] asm("D_800E491C");
typedef struct { u8 p[0x424]; R_a5a r[6]; u8 q[0x66A - 0x544]; u8 b[6]; } S_a5a;
extern S_a5a D_800E3A50_a5a asm("D_800E3A50");
R_a5a *func_800A5A28(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) return 0;
        if (D_800E491C_a5a[a] == 0xFF) return 0;
        D_800E60D0_a5a[a].f0 = D_800E257C_a5a[D_800E491C_a5a[a]].fD8;
        return &D_800E60D0_a5a[a];
    }
    if (a >= 6) return 0;
    if (D_800E3A50_a5a.b[a] == 0xFF) return 0;
    D_800E3A50_a5a.r[a].f0 = D_800E257C_a5a[D_800E3A50_a5a.b[a]].fD8;
    return &D_800E3A50_a5a.r[a];
}

typedef struct { u8 p[0xD8]; s32 fD8; u8 q[0x278 - 0xDC]; } A_a5b;
extern A_a5b *D_800E257C_a5b asm("D_800E257C");
typedef struct { s32 f0; u8 p[0x2C]; } R_a5b;
extern R_a5b D_800E5470_a5b[] asm("D_800E5470");
extern u8 D_800E41CC_a5b[] asm("D_800E41CC");
typedef struct { u8 p[0x544]; R_a5b r[6]; u8 q[0x670 - 0x664]; u8 b[6]; } S_a5b;
extern S_a5b D_800E3A50_a5b asm("D_800E3A50");
R_a5b *func_800A5B14(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) return 0;
        if (D_800E41CC_a5b[a] == 0xFF) return 0;
        D_800E5470_a5b[a].f0 = D_800E257C_a5b[D_800E41CC_a5b[a]].fD8;
        return &D_800E5470_a5b[a];
    }
    if (a >= 6) return 0;
    if (D_800E3A50_a5b.b[a] == 0xFF) return 0;
    D_800E3A50_a5b.r[a].f0 = D_800E257C_a5b[D_800E3A50_a5b.b[a]].fD8;
    return &D_800E3A50_a5b.r[a];
}

typedef struct { s16 x, y; } XY_h5C00;
typedef struct { u8 r, g, b, c; } Cv_h5C00;
typedef struct { u8 p[0x20]; s32 w20; u8 p1[0x10]; s16 h34[9]; s32 w48, w4C, w50; u8 p2[4]; void *w58; void *w5C; s32 w60; void *w64; u8 p3[8]; s32 w70; u8 p4[0xC]; u16 *w80; u8 p5[0x14]; u16 *w98; u8 p6[2]; s16 h9E; } Es_h5C00;
typedef struct { u8 p[0x5C]; s32 w5C, w60, w64, w68; Cv_h5C00 c6C[64]; u8 p1[0x284 - 0x16C]; s16 h284, h286, h288, h28A; } Sc_h5C00;
typedef struct { void *w0; s32 w4; s16 h8, hA, hC, hE; } Rs_h5C00;
typedef struct { u8 p[0x400]; s16 a[0x200]; } Kz_h5C00;
typedef struct { s16 h0[9]; s16 h12, h14, h16; u16 h18; s16 h1A, h1C, h1E, h20, h22, h24, h26; u16 h28[1]; } Hd_h5C00;
typedef struct { u8 b[64]; } T64_h5C00;
typedef struct { u8 p[0x80]; s32 n; T64_h5C00 t[1]; } Xh_h5C00;
extern void func_800308F8_h5C00(void *) asm("func_800308F8");
extern void func_80030904_h5C00(void *) asm("func_80030904");
extern void func_800308E0_h5C00(void *) asm("func_800308E0");
extern void func_800A5A28_h5C00(void) asm("func_800A5A28");
extern void func_800A593C_h5C00(void) asm("func_800A593C");
extern void func_800A5B14_h5C00(void) asm("func_800A5B14");
extern void func_8009C60C_h5C00(void) asm("func_8009C60C");
extern void func_8004582C_h5C00(s32) asm("func_8004582C");
extern s32 func_80044924_h5C00(s32) asm("func_80044924");
extern void *func_8003D8F4_h5C00(s32, s32, s32) asm("func_8003D8F4");
extern void *memcpy_h5C00(void *, void *, u32) asm("memcpy");
extern void func_8003D504_h5C00(void *) asm("func_8003D504");
extern void func_80029CEC_h5C00(void *, s32, s16) asm("func_80029CEC");
extern void func_80041AEC_h5C00(void *) asm("func_80041AEC");
extern void func_80042004_h5C00(void *) asm("func_80042004");
extern void func_80041FD4_h5C00(void *) asm("func_80041FD4");
extern void func_80042214_h5C00(void *) asm("func_80042214");
extern void func_8003D8A8_h5C00(s32) asm("func_8003D8A8");
extern void func_800D6C94_h5C00(s32, s32, s32, s32, void *) asm("func_800D6C94");
extern u32 func_800339DC_h5C00(void *) asm("func_800339DC");
extern void *func_80033974_h5C00(void *, s32) asm("func_80033974");
extern void func_8004AC00_h5C00(u8 *, s32) asm("func_8004AC00");
extern void func_80094C38_h5C00(void *) asm("func_80094C38");
extern void func_800B58C8_h5C00(s32) asm("func_800B58C8");
extern void func_800A67EC_h5C00(void) asm("func_800A67EC");
extern void func_800B5B98_h5C00(s32, s32) asm("func_800B5B98");
extern s32 func_800B5B34_h5C00(s32) asm("func_800B5B34");
extern s32 PadInfoAct_h5C00(s32, s32, s32) asm("PadInfoAct");
extern void func_800ACF60_h5C00(s32) asm("func_800ACF60");
extern void func_80315DE8_h5C00(void) asm("func_80315DE8");
extern void func_800B02B0_h5C00(void) asm("func_800B02B0");
extern void func_800CF188_h5C00(void) asm("func_800CF188");
extern void func_800AC794_h5C00(void *) asm("func_800AC794");
extern void func_80033074_h5C00(s32) asm("func_80033074");
extern void func_800267A4_h5C00(s32) asm("func_800267A4");
extern void func_800C882C_h5C00(void) asm("func_800C882C");
extern void func_800307CC_h5C00(u8) asm("func_800307CC");
extern void func_8001BF48_h5C00(s32, s32, s32, s32) asm("func_8001BF48");
extern s32 D_800A1204_h5C00 asm("D_800A1204");
extern u8 D_8006B3EE_h5C00 asm("D_8006B3EE");
extern u8 D_1F800000_h5C00 asm("D_1F800000");
extern s32 D_8007E6E8_h5C00 asm("D_8007E6E8");
extern void *D_8007E6B0_h5C00 asm("D_8007E6B0");
extern void *D_800E560C_h5C00 asm("D_800E560C");
extern s32 *D_8007E698_h5C00 asm("D_8007E698");
extern Es_h5C00 D_800E2508_h5C00 asm("D_800E2508");
extern u16 *D_800E2588_h5C00 asm("D_800E2588");
extern Sc_h5C00 D_800E3A50_h5C00 asm("D_800E3A50");
extern XY_h5C00 *D_800E39E4_h5C00 asm("D_800E39E4");
extern XY_h5C00 *D_800E55C8_h5C00 asm("D_800E55C8");
extern s16 D_800E41AC_h5C00 asm("D_800E41AC");
extern void *D_800E14BC_h5C00 asm("D_800E14BC");
extern s32 *D_800E3A48_h5C00 asm("D_800E3A48");
extern u8 *D_800E14B8_h5C00 asm("D_800E14B8");
extern void *D_800E41B8_h5C00 asm("D_800E41B8");
extern u8 D_800E2280_h5C00 asm("D_800E2280");
extern void *D_800E3A4C_h5C00 asm("D_800E3A4C");
extern s16 D_800E5590_h5C00 asm("D_800E5590");
extern Rs_h5C00 D_800E5050_h5C00[] asm("D_800E5050");
extern s16 D_800E57A0_h5C00[] asm("D_800E57A0");
extern u8 D_8006B3F4_h5C00 asm("D_8006B3F4");
extern u8 D_8006B456_h5C00 asm("D_8006B456");
extern u8 D_8006B3F7_h5C00 asm("D_8006B3F7");
extern s32 D_800E5468_h5C00 asm("D_800E5468");
extern u8 D_800E546C_h5C00 asm("D_800E546C");
extern s32 D_800E3D48_h5C00 asm("D_800E3D48");
extern void *D_8006B390_h5C00 asm("D_8006B390");
extern u8 D_800E41C0_h5C00[] asm("D_800E41C0");
extern u8 D_800724E4_h5C00 asm("D_800724E4");
extern u8 D_8006417C_h5C00 asm("D_8006417C");
extern u8 D_800E60C8_h5C00 asm("D_800E60C8");
extern s32 D_8007257C_h5C00 asm("D_8007257C");
extern s32 D_800E5614_h5C00 asm("D_800E5614");
extern s32 D_80076688_h5C00 asm("D_80076688");
void func_800A5C00(void) {
    u8 pad[48];
    s32 *hdr;
    s32 *it;
    s32 *q;
    s32 *t;
    s32 cnt, base, i;
    s32 len;
    void *a;
    void *b;
    void *src;
    s32 m;
    void *c;
    s32 n2;


    func_800308F8_h5C00(func_800A5A28_h5C00);
    func_80030904_h5C00(func_800A593C_h5C00);
    func_800308E0_h5C00(func_800A5B14_h5C00);
    func_8009C60C_h5C00();
    D_800A1204_h5C00 = 2;
    D_8006B3EE_h5C00 = 2;
    D_1F800000_h5C00 = 3;
    func_8004582C_h5C00(5);
    D_800E560C_h5C00 = c = func_8003D8F4_h5C00(func_80044924_h5C00(D_8007E6E8_h5C00 * 3 + 0x84), 0, 1);
    src = D_8007E6B0_h5C00;
    memcpy_h5C00(c, src, func_80044924_h5C00(D_8007E6E8_h5C00 * 3 + 0x84));
    func_8003D504_h5C00(D_8007E6B0_h5C00);
    func_80029CEC_h5C00(D_800E560C_h5C00, 5, D_8007E6E8_h5C00 * 3 + 0x84);
    func_80041AEC_h5C00(D_800E560C_h5C00);
    func_80042004_h5C00(D_800E560C_h5C00);
    func_80041FD4_h5C00(D_800E560C_h5C00);
    func_80042214_h5C00(D_800E560C_h5C00);
    hdr = D_8007E698_h5C00;
    base = 9;
    cnt = hdr[0];
    func_8003D8A8_h5C00(2);
    func_8004582C_h5C00(5);
    it = hdr + 1;
    D_800E2508_h5C00.h34[0] = ((s16 *)((u8 *)hdr + *it))[0];
    D_800E2508_h5C00.h34[1] = ((s16 *)((u8 *)hdr + *it))[1];
    D_800E2508_h5C00.h34[2] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[2];
    D_800E2508_h5C00.h34[3] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[3];
    D_800E2508_h5C00.h34[4] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[4];
    D_800E2508_h5C00.h34[5] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[5];
    D_800E2508_h5C00.h34[6] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[6];
    D_800E2508_h5C00.h34[7] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[7];
    D_800E2508_h5C00.h34[8] = ((Hd_h5C00 *)(*it + (s32)hdr))->h0[8];
    D_800E2508_h5C00.w48 = ((Hd_h5C00 *)(*it + (s32)hdr))->h12;
    D_800E2508_h5C00.w4C = ((Hd_h5C00 *)(*it + (s32)hdr))->h14;
    D_800E2508_h5C00.w50 = ((Hd_h5C00 *)(*it + (s32)hdr))->h16;
    D_800E2508_h5C00.w20 = ((Hd_h5C00 *)(*it + (s32)hdr))->h18;
    D_800E3A50_h5C00.h284 = ((Hd_h5C00 *)(*it + (s32)hdr))->h1A;
    D_800E3A50_h5C00.h286 = ((Hd_h5C00 *)(*it + (s32)hdr))->h1C;
    D_800E3A50_h5C00.h288 = ((Hd_h5C00 *)(*it + (s32)hdr))->h1E;
    D_800E3A50_h5C00.h28A = ((Hd_h5C00 *)(*it + (s32)hdr))->h20;
    D_800E2508_h5C00.w70 = ((Hd_h5C00 *)(*it + (s32)hdr))->h22;
    D_800E2508_h5C00.h9E = ((Hd_h5C00 *)(*it + (s32)hdr))->h24;
    i = 0;
    D_800E2508_h5C00.w98 = func_8003D8F4_h5C00(D_800E2508_h5C00.h9E * 12, 0, 2);
    D_800E39E4_h5C00 = (XY_h5C00 *)D_800E2508_h5C00.w98;
    D_800E55C8_h5C00 = (XY_h5C00 *)D_800E2508_h5C00.w98;
    D_800E3A50_h5C00.w5C = 0;
    D_800E3A50_h5C00.w60 = 0;
    D_800E3A50_h5C00.w64 = 0;
    D_800E3A50_h5C00.w68 = 0;
    D_800E39E4_h5C00 += D_800E2508_h5C00.h9E;
    D_800E55C8_h5C00 += D_800E2508_h5C00.h9E * 2;
    D_800E3A50_h5C00.h28A -= 0x18;
    for (i = 0; i < 0x40; i++) {
        D_800E3A50_h5C00.c6C[i].r = D_800E3A50_h5C00.c6C[i].g = D_800E3A50_h5C00.c6C[i].b = 0x80;
    }
    for (i = 0; i < D_800E2508_h5C00.h9E; i++) {
        D_800E2508_h5C00.w98[i] = *(u16 *)((u8 *)hdr + i * 4 + *it + 0x28);
        if (D_800E2508_h5C00.w98[i] == 0) {
            D_800E2508_h5C00.w98[i]++;
        }
    }
    it++;
    func_800D6C94_h5C00(0, 0xE0, 0x100, 0x10, ((u8 *)hdr + *it));
    it++;
    D_800E41AC_h5C00 = func_800339DC_h5C00(((u8 *)hdr + *it)) / 24;
    D_800E14BC_h5C00 = func_80033974_h5C00(((u8 *)hdr + *it), 0);
    it++;
    {
        s32 k;
        u8 *u;
        u8 *w;

        u = (u8 *)(D_800E3A48_h5C00 = func_80033974_h5C00(((u8 *)hdr + *it), 0));
        k = *(s32 *)(u + 0x80);
        D_800E14B8_h5C00 = (u += 0x84);
        D_800E14B8_h5C00 += k * 64;
    }
    it++;
    {
    s32 n;

    D_800E2508_h5C00.w60 = *(s32 *)((u8 *)hdr + *it);
    n = D_800E2508_h5C00.w60 * 14;
    D_800E2508_h5C00.w5C = func_8003D8F4_h5C00(n, 0, 2);
    memcpy_h5C00(D_800E2508_h5C00.w5C, (void *)(*it + (s32)hdr + 4), n);
    it++;
    }
    {
    s32 n;

    n = *(u32 *)((u8 *)hdr + *it) / 8;
    n *= 8;
    D_800E2508_h5C00.w58 = func_8003D8F4_h5C00(n, 0, 2);
    memcpy_h5C00(D_800E2508_h5C00.w58, (void *)(*it + (s32)hdr + 4), n);
    it++;
    }
    D_800E2508_h5C00.w64 = func_8003D8F4_h5C00(0x400, 0, 2);
    __builtin_memcpy(D_800E2508_h5C00.w64, ((u8 *)hdr + *it), 0x400);
    it++;
    len = func_800339DC_h5C00(((u8 *)hdr + *it));
    a = func_80033974_h5C00(((u8 *)hdr + *it), 1);
    it++;
    D_800E41B8_h5C00 = func_80033974_h5C00(((u8 *)hdr + *it), 0);
    it++;
    D_800E2280_h5C00 = 0;
    if (*(s32 *)((u8 *)hdr + *it) == 0x31736F79) {
        s32 n;

        n = ((s32 *)((u8 *)hdr + *it))[1];
        D_800E2280_h5C00 = 1;
        D_800E3A4C_h5C00 = func_8003D8F4_h5C00(n, 0, 2);
        memcpy_h5C00(D_800E3A4C_h5C00, (void *)(*it + (s32)hdr + 8), n);
        it++;
        n = *(s32 *)(*it + (s32)hdr + 4);
        if ((u32)n > 16) {
            q = (s32 *)((u8 *)hdr + (*it + 8));
            t = q;
            m = *t;
            for (i = 0; i < m; i++) {
                t++;
                func_8004AC00_h5C00((u8 *)q + *t, 1);
            }
        }
        base = 11;
    } else {
        it--;
    }
    D_800E5590_h5C00 = 0;
    for (i = 0; i < cnt - base; i++) {
        s32 n;

        it++;
        n = *(s32 *)((u8 *)hdr + *it);
        D_800E5050_h5C00[i].w0 = func_8003D8F4_h5C00(n, 0, 2);
        D_800E5050_h5C00[i].h8 = *(u16 *)(*it + (s32)hdr + 4);
        D_800E5050_h5C00[i].hA = *(u16 *)(*it + (s32)hdr + 6);
        D_800E5050_h5C00[i].hC = *(u16 *)(*it + (s32)hdr + 8);
        D_800E5050_h5C00[i].hE = *(u16 *)(*it + (s32)hdr + 10);
        memcpy_h5C00(D_800E5050_h5C00[i].w0, (void *)(*it + (s32)hdr + 12), n);
        func_80094C38_h5C00(D_800E5050_h5C00[i].w0);
        D_800E5590_h5C00++;
    }
    func_800B58C8_h5C00(D_8007E6E8_h5C00);
    for (i = 0; i < D_800E2508_h5C00.h9E; i++) {
        D_800E39E4_h5C00[i].x = D_800E39E4_h5C00[i].y = 0;
        D_800E55C8_h5C00[i].x = D_800E55C8_h5C00[i].y = 0;
    }
    func_800A67EC_h5C00();
    for (i = 0; i < 0x200; i++) {
        D_800E57A0_h5C00[i + 0x200] = 0;
    }
    func_800B5B98_h5C00(0x3C, 0);
    func_800B5B98_h5C00(0x46, 1);
    if (PadInfoAct_h5C00(0, -1, 1) == 0) {
        func_800B5B98_h5C00(0x38, 1);
    } else {
        func_800B5B98_h5C00(0x38, 0);
    }
    func_800ACF60_h5C00(0);
    func_800ACF60_h5C00(1);
    if (D_8006B3F4_h5C00) {
        func_80315DE8_h5C00();
    }
    func_800B02B0_h5C00();
    func_800CF188_h5C00();
    func_8003D504_h5C00(D_8007E698_h5C00);
    b = func_8003D8F4_h5C00(len, 1, 2);
    memcpy_h5C00(b, a, len);
    func_8003D504_h5C00(a);
    func_800AC794_h5C00(b);
    func_8003D504_h5C00(b);
    func_80033074_h5C00(D_800E2508_h5C00.w20);
    func_800267A4_h5C00(D_800E2508_h5C00.w20);
    func_800B5B98_h5C00(6, D_8007E6E8_h5C00);
    if (D_8006B456_h5C00 == 0 && D_8006B3F7_h5C00 != 0) {
        func_800B5B98_h5C00(0x34, 1);
        D_800E5468_h5C00 = 1;
    } else {
        func_800B5B98_h5C00(0x34, 0);
        D_800E5468_h5C00 = 0;
    }
    D_800E3D48_h5C00 = *D_800E2588_h5C00;
    D_800E546C_h5C00 = 1;
    func_800C882C_h5C00();
    D_800E546C_h5C00 = 0;
    D_8006B390_h5C00 = D_800E41C0_h5C00;
    func_800307CC_h5C00(1);
    D_800724E4_h5C00 = func_800B5B34_h5C00(0x52);
    if (D_8006417C_h5C00 == 0 && D_800E60C8_h5C00 != 0) {
        D_8007257C_h5C00 = 1;
        func_8001BF48_h5C00(D_800E5614_h5C00, 0, 0, D_80076688_h5C00);
    }
}

typedef struct { s32 f0; u8 p[0x10]; u32 f14; u8 q[0x30 - 0x18]; } R_a66;
typedef struct { u8 p[0x304]; R_a66 a[6]; R_a66 b[6]; R_a66 c[6]; u8 m0[6]; u8 m1[6]; u8 m2[6]; } S_a66;
extern S_a66 D_800E3A50_a66 asm("D_800E3A50");
extern R_a66 D_800E5FA8_a66[] asm("D_800E5FA8");
extern R_a66 D_800E60D0_a66[] asm("D_800E60D0");
extern R_a66 D_800E5470_a66[] asm("D_800E5470");
extern u8 D_800E4914_a66[] asm("D_800E4914");
extern u8 D_800E491C_a66[] asm("D_800E491C");
extern u8 D_800E41CC_a66[] asm("D_800E41CC");
void func_800A66A0_d(s32 k) asm("func_800A66A0");
void func_800A66A0_d(s32 k) {
    s32 i;
    for (i = 0; i < 6; i++) {
        switch (k) {
        case 0:
            D_800E3A50_a66.a[i].f0 = 0;
            D_800E3A50_a66.m0[i] = 0xFF;
            D_800E3A50_a66.a[i].f14 &= ~2;
            break;
        case 1:
            D_800E3A50_a66.b[i].f0 = 0;
            D_800E3A50_a66.m1[i] = 0xFF;
            D_800E3A50_a66.b[i].f14 &= ~2;
            break;
        case 2:
            D_800E3A50_a66.c[i].f0 = 0;
            D_800E3A50_a66.m2[i] = 0xFF;
            D_800E3A50_a66.c[i].f14 &= ~2;
            break;
        case 3:
            D_800E5FA8_a66[i].f0 = 0;
            D_800E4914_a66[i] = 0xFF;
            D_800E5FA8_a66[i].f14 &= ~2;
            break;
        case 4:
            D_800E60D0_a66[i].f0 = 0;
            D_800E491C_a66[i] = 0xFF;
            D_800E60D0_a66[i].f14 &= ~2;
            break;
        case 5:
            D_800E5470_a66[i].f0 = 0;
            D_800E41CC_a66[i] = 0xFF;
            D_800E5470_a66[i].f14 &= ~2;
            break;
        }
    }
}

typedef struct { s16 h0[8]; u8 q0[0x2]; s16 h12; s16 h14; u8 q1[0x2]; u32 w18; u32 w1C; u32 w20; u32 w24; u32 w28; u32 w2C; u32 w30; u32 w34; u32 w38; u32 w3C; u32 w40; u32 w44; u8 q2[0x1D4]; s16 h21C; u8 q3[0x2]; u16 h220; s16 h222; struct { u8 r, g, b, c; } col[16]; u32 w264; u32 w268; u32 w26C; u8 q4[0xA]; s16 h27A; s16 h27C; s16 h27E; s16 h280; u8 q5[0xA]; s16 h28C; s16 h28E; s16 h290; s16 h292; u8 b294; u8 b295; u8 b296; u8 q6[0x9]; struct { s16 st, p[5]; } pt[3]; u8 q7[0x38]; s16 h2FC; s16 h2FE; u8 q8[0x2]; s16 h302; u8 q9[0x374]; s32 w678[3]; u8 q10[0x4]; s16 h688[4]; u32 w690; u32 w694; u32 w698; u32 w69C; u32 w6A0; u32 w6A4; s16 h6A8[4]; u32 w6B0; u32 w6B4; s16 h6B8; s16 h6BA; s16 h6BC; s16 h6BE; s16 h6C0[4]; s16 h6C8; s16 h6CA; u32 w6CC; } Fs_h67EC;
typedef struct { u32 tag; u8 r, g, b, c; s16 h8, hA, hC; u16 hE; s16 h10, h12, h14; u16 h16; u8 q[0x10]; } Ft_h67EC;
typedef struct { u32 tag; u8 r, g, b, c; s16 h8, hA, hC, hE; } Ti_h67EC;
typedef struct { u32 w[3]; } Dm_h67EC;
extern u8 D_800E41D4_h67EC asm("D_800E41D4");
extern s16 D_800E41D6_h67EC asm("D_800E41D6");
extern u8 D_800E3A18_h67EC asm("D_800E3A18");
extern u8 D_800E25A8_h67EC asm("D_800E25A8");
extern u8 D_800E3A00_h67EC asm("D_800E3A00");
extern u8 D_800E39E0_h67EC asm("D_800E39E0");
extern u8 D_800E3A1A_h67EC asm("D_800E3A1A");
extern u8 D_800E41D8_h67EC asm("D_800E41D8");
extern u8 D_800E41D3_h67EC asm("D_800E41D3");
extern u8 D_800E5460_h67EC asm("D_800E5460");
extern u8 D_800E5049_h67EC asm("D_800E5049");
extern u8 D_800E41D9_h67EC asm("D_800E41D9");
extern u8 D_800E41D2_h67EC asm("D_800E41D2");
extern u8 D_800E41A4_h67EC asm("D_800E41A4");
extern u8 D_800E5799_h67EC asm("D_800E5799");
extern u8 D_800E418D_h67EC asm("D_800E418D");
extern u8 D_800E575A_h67EC asm("D_800E575A");
extern u8 D_800E41B4_h67EC asm("D_800E41B4");
extern u8 D_800E4910_h67EC asm("D_800E4910");
extern u8 D_800E579B_h67EC asm("D_800E579B");
extern u8 D_800E39E2_h67EC asm("D_800E39E2");
extern s32 D_800E5610_h67EC asm("D_800E5610");
extern u8 D_800E61F0_h67EC asm("D_800E61F0");
extern u8 D_800E60C8_h67EC asm("D_800E60C8");
extern s32 D_800E490C_h67EC asm("D_800E490C");
extern s16 D_800E3A10_h67EC asm("D_800E3A10");
extern u8 D_800E5618_h67EC asm("D_800E5618");
extern u8 D_800E4120_h67EC asm("D_800E4120");
extern s32 D_8007257C_h67EC asm("D_8007257C");
extern u8 D_800E491A_h67EC asm("D_800E491A");
extern s16 D_800E5794_h67EC asm("D_800E5794");
extern u8 D_8007E7B9_h67EC asm("D_8007E7B9");
extern u8 D_800E5608_h67EC asm("D_800E5608");
extern u8 D_800E4183_h67EC asm("D_800E4183");
extern u8 D_800E3A12_h67EC asm("D_800E3A12");
extern u8 D_800E5048_h67EC asm("D_800E5048");
extern u8 D_800E4182_h67EC asm("D_800E4182");
extern u8 D_800E3A40_h67EC asm("D_800E3A40");
extern u8 D_800E5630_h67EC asm("D_800E5630");
extern u8 D_800E39E1_h67EC asm("D_800E39E1");
extern u8 D_800E5798_h67EC asm("D_800E5798");
extern u8 D_800E39C0_h67EC[] asm("D_800E39C0");
extern u16 D_8007E69E_h67EC asm("D_8007E69E");
extern s16 D_800E3A0A_h67EC asm("D_800E3A0A");
extern s32 D_800E39F0_h67EC[] asm("D_800E39F0");
extern u8 D_8006401C_h67EC asm("D_8006401C");
extern volatile u8 D_800E579A_h67EC asm("D_800E579A");
extern s32 D_800E39B8_h67EC asm("D_800E39B8");
extern s16 D_800E5462_h67EC asm("D_800E5462");
extern u8 D_800E5458_h67EC asm("D_800E5458");
extern u8 D_8007E788_h67EC asm("D_8007E788");
extern Fs_h67EC D_800E3A50_h67EC asm("D_800E3A50");
extern Ft_h67EC D_800E4128_h67EC[] asm("D_800E4128");
extern Ti_h67EC D_800E3A20_h67EC[] asm("D_800E3A20");
extern Dm_h67EC D_800E4928_h67EC[] asm("D_800E4928");
extern void func_800A66A0_h67EC(s32) asm("func_800A66A0");
extern void func_80021C0C_h67EC(s32) asm("func_80021C0C");
extern void func_800C9728_h67EC(void) asm("func_800C9728");
extern void func_800A4C4C_h67EC(void) asm("func_800A4C4C");
extern void func_8001B0F8_h67EC(s32) asm("func_8001B0F8");
extern void func_800B0FD4_h67EC(s16 *) asm("func_800B0FD4");
extern void func_800C7960_h67EC(void) asm("func_800C7960");
extern void func_800AB4E8_h67EC(void) asm("func_800AB4E8");
extern void func_80011574_h67EC(Ft_h67EC *) asm("func_80011574");
extern void func_80011694_h67EC(Ti_h67EC *) asm("func_80011694");
extern void func_80011474_h67EC(void *, s32) asm("func_80011474");
extern u16 GetTPage_h67EC(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h67EC(s32, s32) asm("GetClut");
extern void SetDrawMode_h67EC(Dm_h67EC *, s32, s32, s32, s32) asm("SetDrawMode");
extern s32 func_800B5B34_h67EC(s32) asm("func_800B5B34");
extern void func_800B5B98_h67EC(s32, s32) asm("func_800B5B98");
/* Clear the field state before a new area is loaded. */
void func_800A67EC(void) {
    s32 i;
    s32 *v;

    for (i = 0; i < 6; i++) {
        func_800A66A0_h67EC(i);
    }
    for (i = 0; i < 4; i++) {
        D_800E3A50_h67EC.h6C0[i] = 0xFF;
    }
    for (i = 0; i < 8; i++) {
        D_800E3A50_h67EC.h0[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        func_80021C0C_h67EC(i);
    }
    for (i = 0; i < 3; i++) {
        D_800E3A50_h67EC.pt[i].st = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_800E39C0_h67EC[i] = 0;
    }
    func_800C9728_h67EC();
    func_800A4C4C_h67EC();
    D_8007E69E_h67EC = 0;
    func_8001B0F8_h67EC(1);
    D_800E3A0A_h67EC = 0x18;
    D_800E41D4_h67EC = 0;
    D_800E41D6_h67EC = 0;
    D_800E3A18_h67EC = 0;
    D_800E25A8_h67EC = 0;
    D_800E3A00_h67EC = 0;
    D_800E39E0_h67EC = 0;
    D_800E3A1A_h67EC = 0;
    D_800E41D8_h67EC = 0;
    D_800E41D3_h67EC = 0;
    D_800E5460_h67EC = 0;
    D_800E5049_h67EC = 0;
    D_800E41D9_h67EC = 0;
    D_800E41D2_h67EC = 0;
    D_800E41A4_h67EC = 0;
    D_800E5799_h67EC = 0;
    D_800E3A50_h67EC.w2C = 0;
    D_800E3A50_h67EC.w28 = 0;
    D_800E3A50_h67EC.w24 = 0;
    D_800E3A50_h67EC.w20 = 0;
    D_800E3A50_h67EC.w1C = 0;
    D_800E3A50_h67EC.w18 = 0;
    D_800E3A50_h67EC.h14 = 0;
    D_800E3A50_h67EC.h12 = 0;
    D_800E3A50_h67EC.w44 = 0;
    D_800E3A50_h67EC.w40 = 0;
    D_800E3A50_h67EC.w3C = 0;
    D_800E3A50_h67EC.w38 = 0;
    D_800E3A50_h67EC.w34 = 0;
    D_800E3A50_h67EC.w30 = 0;
    D_800E3A50_h67EC.h2FC = 0;
    D_800E3A50_h67EC.w6CC |= 0x4000;
    D_800E5798_h67EC = 0;
    D_800E3A50_h67EC.w6CC &= ~0x400;
    D_800E3A50_h67EC.w6CC &= ~0x20000;
    D_800E3A50_h67EC.w6CC &= ~0x10000;
    D_800E3A50_h67EC.w6CC &= ~0x20;
    D_800E3A50_h67EC.w6CC &= ~0x200;
    D_800E3A50_h67EC.w6CC &= ~0x100;
    D_800E3A50_h67EC.w6CC &= ~0x40;
    D_800E3A50_h67EC.w6CC &= ~0x10;
    D_800E3A50_h67EC.w6CC &= ~0x8;
    D_800E3A50_h67EC.w6CC &= ~0x4;
    D_800E3A50_h67EC.w6CC &= ~0x2;
    D_800E3A50_h67EC.w6CC &= ~0x1;
    D_800E3A50_h67EC.w6CC &= ~0x80;
    D_800E3A50_h67EC.w6CC &= ~0x2000;
    D_800E3A50_h67EC.w6CC &= ~0x1000;
    D_800E3A50_h67EC.w6CC &= ~0x800;
    D_800E3A50_h67EC.w6CC &= ~0x8000;
    D_800E3A50_h67EC.w6CC &= ~0x40000;
    D_800E3A50_h67EC.w6CC &= ~0x80000;
    D_800E418D_h67EC = 0;
    D_800E575A_h67EC = 0;
    D_800E41B4_h67EC = 0;
    D_800E4910_h67EC = 0;
    D_800E579B_h67EC = 0;
    D_800E39E2_h67EC = 0;
    D_800E5610_h67EC = 0;
    D_800E61F0_h67EC = 0;
    D_800E60C8_h67EC = 0;
    D_800E490C_h67EC = 0;
    D_800E3A10_h67EC = 0;
    D_800E5618_h67EC = 0;
    D_800E4120_h67EC = 0;
    D_800E3A50_h67EC.h6CA = 0;
    D_800E3A50_h67EC.h292 = 0;
    D_800E3A50_h67EC.h290 = 0;
    D_800E3A50_h67EC.h28E = 0;
    D_800E3A50_h67EC.h28C = 0;
    D_800E3A50_h67EC.w264 = 0;
    D_800E3A50_h67EC.h222 = 0;
    D_800E3A50_h67EC.w26C = 0;
    D_800E3A50_h67EC.w268 = 0;
    D_800E3A50_h67EC.h21C = 0;
    D_800E3A50_h67EC.h6BC = 0;
    D_800E3A50_h67EC.h6BA = 0;
    D_800E3A50_h67EC.h6B8 = 0;
    D_800E3A50_h67EC.w698 = 0;
    D_800E3A50_h67EC.w694 = 0;
    D_800E3A50_h67EC.w6A0 = 0;
    D_800E3A50_h67EC.w69C = 0;
    D_800E3A50_h67EC.w690 = 0;
    D_800E3A50_h67EC.w6A4 = 0;
    D_8007257C_h67EC = 0;
    D_800E491A_h67EC = 0;
    D_800E5794_h67EC = 0;
    D_8007E7B9_h67EC = 0;
    D_800E5608_h67EC = 0;
    D_800E4183_h67EC = 0;
    D_800E579A_h67EC = 0;
    D_800E3A50_h67EC.h6BE = -1;
    D_800E39F0_h67EC[0] = D_800E39F0_h67EC[1] = 0;
    D_800E39F0_h67EC[2] = 0x140;
    D_800E39F0_h67EC[3] = 0xD8;
    D_8006401C_h67EC = 0xFF;
    D_800E39B8_h67EC = -1;
    D_800E3A50_h67EC.h302 = 2;
    D_800E3A50_h67EC.h6C8 = 0x7F;
    D_800E5462_h67EC = D_800E39E1_h67EC = D_800E5630_h67EC = D_800E3A40_h67EC = D_800E4182_h67EC = D_800E5048_h67EC = D_800E3A12_h67EC = D_800E579A_h67EC;
    func_800B0FD4_h67EC(D_800E3A50_h67EC.h688);
    v = D_800E3A50_h67EC.w678;
    v[2] = v[1] = D_800E3A50_h67EC.w678[0] = 0x1000;
    D_800E3A50_h67EC.h220 = 0xFFFF;
    D_800E3A50_h67EC.h27A = 0xFF;
    D_800E3A50_h67EC.h27C = D_800E3A50_h67EC.h27E = D_800E3A50_h67EC.h280 = 0xA;
    D_800E5458_h67EC = 0;
    D_800E3A50_h67EC.h2FE = 5;
    func_800B0FD4_h67EC(D_800E3A50_h67EC.h6A8);
    D_800E3A50_h67EC.w6B0 = D_800E3A50_h67EC.w6B4 = 0x7FFF;
    D_800E3A50_h67EC.b294 = i;
    D_800E3A50_h67EC.b295 = i;
    D_800E3A50_h67EC.b296 = 0xB4;
    func_800C7960_h67EC();
    for (i = 0; i < 16; i++) {
        D_800E3A50_h67EC.col[i].r = D_800E3A50_h67EC.col[i].g = D_800E3A50_h67EC.col[i].b = 0x80;
    }
    func_800AB4E8_h67EC();
    func_80011574_h67EC(&D_800E4128_h67EC[0]);
    D_800E4128_h67EC[0].r = 0x80;
    D_800E4128_h67EC[0].g = 0x80;
    D_800E4128_h67EC[0].b = 0x80;
    D_800E4128_h67EC[0].h16 = GetTPage_h67EC(0, 0, 0x380, 0xC8);
    D_800E4128_h67EC[0].hE = GetClut_h67EC(0x20, 0xFB);
    D_800E4128_h67EC[1] = D_800E4128_h67EC[0];
    func_80011694_h67EC(&D_800E3A20_h67EC[0]);
    D_800E3A20_h67EC[0].r = 0x80;
    D_800E3A20_h67EC[0].g = 0x80;
    D_800E3A20_h67EC[0].b = 0x80;
    D_800E3A20_h67EC[0].hA = 0;
    D_800E3A20_h67EC[0].h8 = 0;
    D_800E3A20_h67EC[0].hC = 0x140;
    D_800E3A20_h67EC[0].hE = 0xE0;
    func_80011474_h67EC(&D_800E3A20_h67EC[0], 1);
    D_800E3A20_h67EC[1] = D_800E3A20_h67EC[0];
    for (i = 0; i < 2; i++) {
        SetDrawMode_h67EC(&D_800E4928_h67EC[i], 0, 0, GetTPage_h67EC(0, 2, 0, 0), 0);
    }
    func_800B5B98_h67EC(0x3A, func_800B5B34_h67EC(2));
    func_800B5B98_h67EC(0x34, 0);
    D_8007E788_h67EC = 0;
    func_800B5B98_h67EC(0x50, 0);
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_h6E0C;
extern FT4_h6E0C D_800E4128_h6E0C[2] asm("D_800E4128");
void func_800D6C18_h6E0C(s32, s32, s32, s32, s32, s32) asm("func_800D6C18");
void func_800A6E0C(s32 k) {
    if (k == 2) {
        D_800E4128_h6E0C[0].x0 = 0x6D;
        D_800E4128_h6E0C[0].y0 = 0x68;
        D_800E4128_h6E0C[0].x1 = 0xED;
        D_800E4128_h6E0C[0].y1 = 0x68;
        D_800E4128_h6E0C[0].x2 = 0x6D;
        D_800E4128_h6E0C[0].y2 = 0x78;
        D_800E4128_h6E0C[0].x3 = 0xED;
        D_800E4128_h6E0C[0].y3 = 0x78;
        D_800E4128_h6E0C[0].u0 = 0;
        D_800E4128_h6E0C[0].v0 = 0xD8;
        D_800E4128_h6E0C[0].u1 = 0x80;
        D_800E4128_h6E0C[0].v1 = 0xD8;
        D_800E4128_h6E0C[0].u2 = 0;
        D_800E4128_h6E0C[0].v2 = 0xE8;
        D_800E4128_h6E0C[0].u3 = 0x80;
        D_800E4128_h6E0C[0].v3 = 0xE8;
    } else {
        D_800E4128_h6E0C[0].x0 = 0x48;
        D_800E4128_h6E0C[0].y0 = 0x68;
        D_800E4128_h6E0C[0].x1 = 0x147;
        D_800E4128_h6E0C[0].y1 = 0x68;
        D_800E4128_h6E0C[0].x2 = 0x48;
        D_800E4128_h6E0C[0].y2 = 0x78;
        D_800E4128_h6E0C[0].x3 = 0x147;
        D_800E4128_h6E0C[0].y3 = 0x78;
        D_800E4128_h6E0C[0].u0 = 0;
        D_800E4128_h6E0C[0].v0 = 0xC8;
        D_800E4128_h6E0C[0].u1 = 0xFF;
        D_800E4128_h6E0C[0].v1 = 0xC8;
        D_800E4128_h6E0C[0].u2 = 0;
        D_800E4128_h6E0C[0].v2 = 0xD8;
        D_800E4128_h6E0C[0].u3 = 0xFF;
        D_800E4128_h6E0C[0].v3 = 0xD8;
        if (k == 0) {
            func_800D6C18_h6E0C(0x3A3, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        } else {
            func_800D6C18_h6E0C(0x3A7, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        }
    }
    {
        FT4_h6E0C *q = &D_800E4128_h6E0C[1];

        *q = q[-1];
    }
}

typedef struct { u8 p[0xF4]; s16 hF4; u8 p1[0x16E]; s16 h264; u8 p2[0xA]; u32 w270, w274; } Pe_h6F74;
typedef struct { u8 p[0x58]; s32 w58, w5C, w60, w64; u8 p1[0xC]; Pe_h6F74 *w74; u8 p2[0x20]; s32 w98; } Es_h6F74;
typedef struct { s32 w0; u8 p[0xC]; } E5_h6F74;
extern void func_800A6F74_h6F74(void) asm("func_800A6F74");
extern Es_h6F74 D_800E2508_h6F74 asm("D_800E2508");
extern void func_8003D504_h6F74(s32) asm("func_8003D504");
extern void func_800B0728_h6F74(void) asm("func_800B0728");
extern s16 D_800E5590_h6F74 asm("D_800E5590");
extern E5_h6F74 D_800E5050_h6F74[] asm("D_800E5050");
extern void func_80094CD8_h6F74(s32) asm("func_80094CD8");
extern void func_800ACA6C_h6F74(void) asm("func_800ACA6C");
extern s32 D_800E560C_h6F74 asm("D_800E560C");
extern void func_80041C0C_h6F74(s32) asm("func_80041C0C");
extern void func_8003A118_h6F74(void) asm("func_8003A118");
extern void func_8003B2E8_h6F74(void) asm("func_8003B2E8");
extern void func_800D6900_h6F74(void) asm("func_800D6900");
extern void func_8003CCB0_h6F74(void) asm("func_8003CCB0");
extern volatile u32 D_800E40F4_h6F74 asm("D_800E40F4");
extern u32 D_800E490C_h6F74 asm("D_800E490C");
extern u32 D_8007E7AC_h6F74 asm("D_8007E7AC");
extern u8 D_800E575A_h6F74 asm("D_800E575A");
extern void func_8004A26C_h6F74(s32, s32) asm("func_8004A26C");
extern s32 D_8007E6E8_h6F74 asm("D_8007E6E8");
extern u8 D_800E2280_h6F74 asm("D_800E2280");
extern s32 D_800E3A4C_h6F74 asm("D_800E3A4C");
extern s32 D_800E14BC_h6F74 asm("D_800E14BC");
extern s32 D_800E3A48_h6F74 asm("D_800E3A48");
extern s32 D_800E41B8_h6F74 asm("D_800E41B8");
extern void func_800CF450_h6F74(void) asm("func_800CF450");
void func_800A6F74_h6F74(void) {
    s32 i;
    u32 m;

    func_8003D504_h6F74(D_800E2508_h6F74.w5C);
    func_8003D504_h6F74(D_800E2508_h6F74.w58);
    func_800B0728_h6F74();
    for (i = 0; i < D_800E5590_h6F74; i++) {
        func_80094CD8_h6F74(D_800E5050_h6F74[i].w0);
        func_8003D504_h6F74(D_800E5050_h6F74[i].w0);
    }
    func_800ACA6C_h6F74();
    func_80041C0C_h6F74(D_800E560C_h6F74);
    func_8003A118_h6F74();
    func_8003B2E8_h6F74();
    func_800D6900_h6F74();
    func_8003CCB0_h6F74();
    D_8007E7AC_h6F74 = (D_800E40F4_h6F74 ^ 0xFF00) | (m = D_800E490C_h6F74 | 0xFF00FF);
    if (D_800E575A_h6F74 == 1) {
        func_8004A26C_h6F74(0, 0xFFFFFE);
    } else {
        func_8004A26C_h6F74(0, D_8007E7AC_h6F74);
    }
    D_8007E7AC_h6F74 ^= 0xFFFFFF;
    if (D_8007E6E8_h6F74 == 8) {
        func_8004A26C_h6F74(0, 0xFFFFFF);
    }
    if (D_800E2280_h6F74 != 0) {
        func_8003D504_h6F74(D_800E3A4C_h6F74);
    }
    func_8003D504_h6F74(D_800E2508_h6F74.w98);
    func_8003D504_h6F74(D_800E14BC_h6F74);
    func_8003D504_h6F74(D_800E3A48_h6F74);
    func_8003D504_h6F74(D_800E41B8_h6F74);
    func_8003D504_h6F74(D_800E560C_h6F74);
    func_8003D504_h6F74(D_800E2508_h6F74.w64);
    func_800CF450_h6F74();
}

extern u16 D_800E417E;
extern s16 D_800E4180;
extern s16 D_800E5620;
extern s16 D_800E5622;
extern s16 D_800E5758;
extern s16 D_800E575C;
extern u16 D_800E39BC;
extern s16 D_800E61F2;
void func_800A7164(void) {
    D_800E417E = 0;
    D_800E4180 = 0;
    D_800E5620 = 0;
    D_800E5622 = 0;
    D_800E5758 = 0;
    D_800E575C = 0;
    D_800E39BC = 0;
    D_800E61F2 = 0x18;
}

extern u8 D_800E39E8;
extern u8 D_800E5464;
extern s32 D_800E3A44;
void func_800A7164(void);
void func_800A5C00(void);
void func_800D8378(void);
void func_800A71AC(void) {
    D_800E39E8 = 0;
    D_800E5464 = 0;
    D_800E3A44 = 0;
    func_800A7164();
    func_800A5C00();
    func_800D8378();
}

typedef struct { u16 h0; u16 h2; u16 h4; u16 h6; u8 p[0x18 - 8]; u8 b18; u8 b19; u8 q[0x40 - 0x1A]; u16 h40; u16 h42; u16 h44; u16 h46; } P_a71;
extern P_a71 D_8007E9E8_a71 asm("D_8007E9E8");
extern s16 D_800E61F2_a71 asm("D_800E61F2");
extern u16 D_800E3C70_a71 asm("D_800E3C70");
extern u16 D_800E417E_a71 asm("D_800E417E");
extern u16 D_800E4180_a71 asm("D_800E4180");
extern u16 D_800E5620_a71 asm("D_800E5620");
extern u16 D_800E5622_a71 asm("D_800E5622");
extern u16 D_800E5758_a71 asm("D_800E5758");
extern u16 D_800E575C_a71 asm("D_800E575C");
extern u16 D_800E39BC_a71 asm("D_800E39BC");
void func_800A71F0(void) {
    if (D_800E61F2_a71 != 0) {
        D_800E417E_a71 = 0;
        D_800E4180_a71 = 0;
        D_800E5620_a71 = 0;
        D_800E5622_a71 = 0;
        D_800E5758_a71 = 0;
        D_800E575C_a71 = 0;
        D_800E39BC_a71 = 0;
        D_8007E9E8_a71.b18 = 0x80;
        D_8007E9E8_a71.b19 = 0x80;
        D_800E61F2_a71--;
        return;
    }
    D_800E417E_a71 = D_8007E9E8_a71.h0 & D_800E3C70_a71;
    D_800E4180_a71 = D_8007E9E8_a71.h40 & D_800E3C70_a71;
    D_800E5620_a71 = D_8007E9E8_a71.h2 & D_800E3C70_a71;
    D_800E5622_a71 = D_8007E9E8_a71.h42 & D_800E3C70_a71;
    D_800E5758_a71 = D_8007E9E8_a71.h6 & D_800E3C70_a71;
    D_800E575C_a71 = D_8007E9E8_a71.h46 & D_800E3C70_a71;
    if (D_800E417E_a71 & 0x200) D_800E417E_a71 |= 0x20;
    if (D_800E5620_a71 & 0x200) D_800E5620_a71 |= 0x20;
    if (D_800E5758_a71 & 0x200) D_800E5758_a71 |= 0x20;
    if (D_800E417E_a71 & 0x400) D_800E417E_a71 |= 0x40;
    if (D_800E5620_a71 & 0x400) D_800E5620_a71 |= 0x40;
    if (D_800E5758_a71 & 0x400) D_800E5758_a71 |= 0x40;
    D_800E39BC_a71 |= D_800E417E_a71;
}

void RotMatrix_gte(s16 *, u8 *);
void func_800A735C(u8 *arg0) {
    s16 v[4];
    func_800B0FD4(v);
    RotMatrix_gte(v, arg0);
    *(s32 *)(arg0 + 0x1C) = 0;
    *(s32 *)(arg0 + 0x18) = 0;
    *(s32 *)(arg0 + 0x14) = 0;
}

void func_800A73FC(void *, void *);
void func_800A739C(u8 *arg0, u8 *arg1) {
    func_800A73FC(arg0, arg1);
    func_800A73D8(arg0, arg1);
}

void func_800A73D8(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x14) = *(s32 *)(arg1 + 0x14);
    *(s32 *)(arg0 + 0x18) = *(s32 *)(arg1 + 0x18);
    *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg1 + 0x1C);
}

void func_800A73FC(void *a, void *b) {
    u16 *d = a;
    u16 *s = b;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
}

extern s32 D_800E41DC;
s32 VSync(s32);
void func_800A7468(void) {
    D_800E41DC = VSync(1);
}

extern s32 D_800E3A44;
extern S8007EE88 *D_80086FB4;
void func_800A748C(void) {
    D_800E3A44 = 1 - D_800E3A44;
    D_80086FB4 = &D_8007EE88_s[D_800E3A44];
}

void func_800A74CC(s16 *arg0, s32 *arg1) {
    arg0[0] = arg1[0] >> 16;
    arg0[1] = arg1[1] >> 16;
    arg0[2] = arg1[2] >> 16;
}

#define SetSpadStack(addr) __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(addr) : "$8", "memory")
#define ResetSpadStack() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)\n\tnop" : : : "memory")
extern s16 D_8006B230;
extern u8 D_800E3A12;
extern u8 *D_80086FB4_a74 asm("D_80086FB4");
extern u8 *D_8007EE0C_a74 asm("D_8007EE0C");
extern u8 *D_8007EDFC_a74 asm("D_8007EDFC");
extern s32 D_800E3A44;
extern u8 D_800E253C[];
void func_800A71F0(void);
void func_800307F8(u8 *);
void func_8003CC2C(s32);
void func_80032FAC(u8 *);
void func_800A74F0(void) {
    SetSpadStack(0x1F8003FC);
    func_800267A4(D_8006B230);
    if (D_800E3A12 == 0) {
        func_800A71F0();
    }
    func_800A748C();
    ClearOTagR(D_80086FB4_a74 + 0x70, 0x1000);
    ClearOTagR(D_80086FB4_a74 + 0x4070, 8);
    D_8007EE0C_a74 = D_80086FB4_a74 + 0x70;
    D_8007EDFC_a74 = D_80086FB4_a74 + 0x70;
    func_800307F8(D_80086FB4_a74 + 0x78);
    D_8007EDFC_a74 = D_80086FB4_a74 + 0x4070;
    func_800307F8(D_80086FB4_a74 + 0x4078);
    func_800307F8(D_80086FB4_a74 + 0x4070);
    func_8003CC2C(D_800E3A44);
    func_80032FAC(D_800E253C);
    ResetSpadStack();
}

typedef union { s32 w; struct { s16 lo, hi; } h; } U_a75;
typedef struct {
    u8 p[0x38]; U_a75 c[3]; s32 d[3]; u8 q[2]; s16 f52; s32 f54;
} S_a75;
typedef struct { u8 p[0x16C]; S_a75 s[1]; } G_a75;
extern G_a75 D_800E3A50_a75 asm("D_800E3A50");
void func_800A75EC(s32 i) {
    if (D_800E3A50_a75.s[i].f52 == 0) {
        return;
    }
    if (D_800E3A50_a75.s[i].f54 <= 0) {
        S_a75 *p = &D_800E3A50_a75.s[i];
        D_800E3A50_a75.s[i].f54 = 0;
        if (p == 0) {
            return;
        }
        if (D_800E3A50_a75.s[i].c[0].h.hi == 0 && D_800E3A50_a75.s[i].c[1].h.hi == 0 && D_800E3A50_a75.s[i].c[2].h.hi == 0) {
            D_800E3A50_a75.s[i].f52 = 0;
        }
        return;
    }
    D_800E3A50_a75.s[i].c[0].w += D_800E3A50_a75.s[i].d[0];
    if ((D_800E3A50_a75.s[i].c[0].w >> 16) >= 0x100) {
        D_800E3A50_a75.s[i].c[0].w = 0xFF0000;
    }
    if (D_800E3A50_a75.s[i].c[0].w < 0) {
        D_800E3A50_a75.s[i].c[0].w = 0;
    }
    D_800E3A50_a75.s[i].c[1].w += D_800E3A50_a75.s[i].d[1];
    if ((D_800E3A50_a75.s[i].c[1].w >> 16) >= 0x100) {
        D_800E3A50_a75.s[i].c[1].w = 0xFF0000;
    }
    if (D_800E3A50_a75.s[i].c[1].w < 0) {
        D_800E3A50_a75.s[i].c[1].w = 0;
    }
    D_800E3A50_a75.s[i].c[2].w += D_800E3A50_a75.s[i].d[2];
    if ((D_800E3A50_a75.s[i].c[2].w >> 16) >= 0x100) {
        D_800E3A50_a75.s[i].c[2].w = 0xFF0000;
    }
    if (D_800E3A50_a75.s[i].c[2].w < 0) {
        D_800E3A50_a75.s[i].c[2].w = 0;
    }
    D_800E3A50_a75.s[i].f54--;
}

extern s16 D_800E3A0A;
extern s8 D_800E41D4;
extern u8 D_800E3A08;
s32 func_800CF354(void);
s32 func_800AFB84(void);
s32 func_800A773C(void) {
    if (D_800E3A0A != 0) {
        return -1;
    }
    if (D_800E41D4 != 0) {
        return -1;
    }
    if (D_800E61F2 != 0) {
        return -1;
    }
    if (D_800E3A08 != 0) {
        return -1;
    }
    if (func_800CF354() != 0) {
        return -1;
    }
    if (func_800AFB84() == 0) {
        return 0;
    }
    return -1;
}

typedef struct { u8 p[0x3E]; s16 h3E; u8 p40[2]; s16 h42; u8 p44[2]; s16 h46; u8 p48[0xB2]; u16 hFA; u8 pFC[0x174]; u32 w270; u8 p274[4]; } Ob_h77C4;
typedef struct { u8 p[0x70]; s32 w70; Ob_h77C4 *w74; } Fs_h77C4;
typedef struct { s16 vx, vy, vz, pad; } Sv_h77C4;
typedef struct { s32 vx, vy, vz; } Vc_h77C4;
typedef struct { s16 h0[8]; u8 p10[0x20C]; s16 h21C; u8 p21E[0x66]; s16 h284, h286, h288, h28A; u8 p28C[0x76]; s16 h302; u8 p304[0x374]; Vc_h77C4 v678; u8 p684[4]; Sv_h77C4 v688; s32 w690; u8 p694[0x38]; u32 w6CC; } Es_h77C4;
typedef struct { s16 x, y, z; } P3_h77C4;
typedef struct { u8 p[0x70]; u32 ot[0x1000]; } Dw_h77C4;
typedef struct { u8 p[8]; s16 h8, hA; u8 pC[0x4084]; } Db_h77C4;
typedef struct { u8 p[0xA8]; u32 wA8, pAC, wB0, pB4; s16 hB8; u8 pBA[0x12]; } Pc_h77C4;
typedef struct { u8 p[0x384]; s32 w384; u8 p388[0x358]; Sv_h77C4 v6E0; Vc_h77C4 v6E8; u8 p6F4[4]; s16 h6F8, h6FA; u8 p6FC[0x64]; } Ov_h77C4;
#define SetSpad_h77C4(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad_h77C4() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
extern Ob_h77C4 *D_800E257C_h77C4 asm("D_800E257C");
extern Fs_h77C4 D_800E2508_h77C4 asm("D_800E2508");
extern Es_h77C4 D_800E3A50_h77C4 asm("D_800E3A50");
extern P3_h77C4 D_800E41C0_h77C4 asm("D_800E41C0");
extern s16 *D_800E39E4_h77C4 asm("D_800E39E4");
extern Db_h77C4 D_8007EE88_h77C4[] asm("D_8007EE88");
extern Pc_h77C4 D_8006EBC8_h77C4[] asm("D_8006EBC8");
extern Ov_h77C4 D_800E41E0_h77C4[] asm("D_800E41E0");
extern s32 D_8007E6C0_h77C4[] asm("D_8007E6C0");
extern u8 D_800E24C8_h77C4[] asm("D_800E24C8");
extern u8 *D_80086FB4_h77C4 asm("D_80086FB4");
extern s16 D_1F800010_h77C4 asm("D_1F800010");
extern u8 D_8007E69C_h77C4 asm("D_8007E69C");
extern u8 D_8006B3F9_h77C4 asm("D_8006B3F9");
extern u8 D_800E5048_h77C4 asm("D_800E5048");
extern u8 D_800E3A08_h77C4 asm("D_800E3A08");
extern u8 D_800E579B_h77C4 asm("D_800E579B");
extern u8 D_800E25A9_h77C4 asm("D_800E25A9");
extern u8 D_800E61F0_h77C4 asm("D_800E61F0");
extern u8 D_800E5460_h77C4 asm("D_800E5460");
extern u8 D_8006B3F4_h77C4 asm("D_8006B3F4");
extern u8 D_8006B457_h77C4 asm("D_8006B457");
extern u8 D_800E5458_h77C4 asm("D_800E5458");
extern u8 D_8007E788_h77C4 asm("D_8007E788");
extern u8 D_800724E4_h77C4 asm("D_800724E4");
extern u8 D_800E41B4_h77C4 asm("D_800E41B4");
extern u8 D_800E418D_h77C4 asm("D_800E418D");
extern u8 D_800E3A12_h77C4 asm("D_800E3A12");
extern u8 D_800E579A_h77C4 asm("D_800E579A");
extern s8 D_800E41D4_h77C4 asm("D_800E41D4");
extern u16 D_800E5622_h77C4 asm("D_800E5622");
extern u16 D_8007EA2E_h77C4 asm("D_8007EA2E");
extern u16 D_800E417E_h77C4 asm("D_800E417E");
extern u16 D_8007EDF8_h77C4 asm("D_8007EDF8");
extern u16 D_8007EDFA_h77C4 asm("D_8007EDFA");
extern u16 D_800E3C72_h77C4 asm("D_800E3C72");
extern u16 D_8007EE04_h77C4 asm("D_8007EE04");
extern s16 D_800E3C6C_h77C4 asm("D_800E3C6C");
extern s16 D_800E3A0A_h77C4 asm("D_800E3A0A");
extern s16 D_800E3C0E_h77C4 asm("D_800E3C0E");
extern s16 D_800E41D6_h77C4 asm("D_800E41D6");
extern s32 D_800E14C8_h77C4 asm("D_800E14C8");
extern s32 D_800E14C4_h77C4 asm("D_800E14C4");
extern s32 D_800E3A44_h77C4 asm("D_800E3A44");
extern s32 D_800E21EC_h77C4 asm("D_800E21EC");
extern s32 D_800E228C_h77C4 asm("D_800E228C");
extern s32 D_8007E6E8_h77C4 asm("D_8007E6E8");
extern s32 D_800724FC_h77C4 asm("D_800724FC");
extern s32 D_8007EE10_h77C4 asm("D_8007EE10");
extern s32 D_8007251C_h77C4 asm("D_8007251C");
extern s32 D_8007E7B4_h77C4 asm("D_8007E7B4");
extern s32 D_8007E6E4_h77C4 asm("D_8007E6E4");
extern s32 D_8007E6CC_h77C4 asm("D_8007E6CC");
extern s32 D_800E2284_h77C4 asm("D_800E2284");
extern s32 D_800E673C_h77C4 asm("D_800E673C");
extern s32 D_800E5450_h77C4 asm("D_800E5450");
extern s32 D_800E2288_h77C4 asm("D_800E2288");
extern volatile s32 D_800E41DC_h77C4 asm("D_800E41DC");
extern u32 D_800E411C_h77C4 asm("D_800E411C");
extern u32 D_8006B488_h77C4 asm("D_8006B488");
extern s32 func_800B5B34_h77C4(s32) asm("func_800B5B34");
extern s32 func_800AFB84_h77C4(void) asm("func_800AFB84");
extern s32 func_800BDC54_h77C4(void) asm("func_800BDC54");
extern s32 func_800CF354_h77C4(void) asm("func_800CF354");
extern s32 func_800BD8D0_h77C4(void) asm("func_800BD8D0");
extern s32 VSync_h77C4(s32) asm("VSync");
extern s32 PadInfoAct_h77C4(s32, s32, s32) asm("PadInfoAct");
extern s32 rand_h77C4(void) asm("rand");
extern s32 func_80025044_h77C4(s32) asm("func_80025044");
extern s32 func_80025114_h77C4(s32) asm("func_80025114");
extern void func_8004582C_h77C4(s32) asm("func_8004582C");
extern void func_800A74F0_h77C4(void) asm("func_800A74F0");
extern void func_8002B6C0_h77C4(void) asm("func_8002B6C0");
extern void func_800A4DB0_h77C4(void) asm("func_800A4DB0");
extern void func_800CFFE0_h77C4(void *, s32) asm("func_800CFFE0");
extern void PutDrawEnv_h77C4(void *) asm("PutDrawEnv");
extern void PutDispEnv_h77C4(void *) asm("PutDispEnv");
extern void DrawOTag_h77C4(void *) asm("DrawOTag");
extern void func_800A8A30_h77C4(s32) asm("func_800A8A30");
extern void func_80317888_h77C4(char *) asm("func_80317888");
extern void func_800B5440_h77C4(void) asm("func_800B5440");
extern void func_800A49E4_h77C4(s32, s32, void *, s32, s32) asm("func_800A49E4");
extern void func_8004A3A8_h77C4(s32) asm("func_8004A3A8");
extern void func_800A4874_h77C4(void *, s32) asm("func_800A4874");
extern void func_8003E444_h77C4(void) asm("func_8003E444");
extern void func_800B5B98_h77C4(s32, s32) asm("func_800B5B98");
extern void func_800C850C_h77C4(void) asm("func_800C850C");
extern void func_800B3864_h77C4(void) asm("func_800B3864");
extern void func_800B49A0_h77C4(s32) asm("func_800B49A0");
extern void func_800D664C_h77C4(void) asm("func_800D664C");
extern void func_800A75EC_h77C4(s32) asm("func_800A75EC");
extern void func_800AC01C_h77C4(s32) asm("func_800AC01C");
extern void func_800B4360_h77C4(void) asm("func_800B4360");
extern void func_800ACACC_h77C4(void *) asm("func_800ACACC");
extern void func_800ADE24_h77C4(void *) asm("func_800ADE24");
extern void func_800B35F8_h77C4(void *) asm("func_800B35F8");
extern void func_800B0968_h77C4(void *) asm("func_800B0968");
extern void func_800AA1C4_h77C4(void) asm("func_800AA1C4");
extern void func_800AD03C_h77C4(void) asm("func_800AD03C");
extern void func_800D5BF4_h77C4(void) asm("func_800D5BF4");
extern void func_800D1208_h77C4(void *, s32) asm("func_800D1208");
extern void func_800ABEF0_h77C4(void) asm("func_800ABEF0");
extern void func_800D9D08_h77C4(void *, s32) asm("func_800D9D08");
extern void func_800D9890_h77C4(void *, s32) asm("func_800D9890");
extern void func_800AB694_h77C4(void) asm("func_800AB694");
extern void func_803198FC_h77C4(void *, void *, s32) asm("func_803198FC");
extern void DrawSync_h77C4(s32) asm("DrawSync");
extern void func_8001B8B0_h77C4(s32) asm("func_8001B8B0");
extern void func_800D69B0_h77C4(s32) asm("func_800D69B0");
extern void SetDispMask_h77C4(s32) asm("SetDispMask");
extern void ClearImage_h77C4(void *, s32, s32, s32) asm("ClearImage");
/* One field frame: scroll and menu checks, game logic (once per elapsed step), scene building, then wait for the vertical blank and show the frame. */
/* One field frame: scroll and menu checks, game logic (once per elapsed step), scene building, then wait for the vertical blank and show the frame. */
s32 func_800A77C4(void) {
    s32 x, y, z;
    s32 i, j;
    u8 *p;
    u32 t, hh, mm, ss, fl;

    func_8004582C_h77C4(10);
    D_8007E69C_h77C4 = func_800B5B34_h77C4(0x36);
    x = D_800E257C_h77C4[D_800E3C6C_h77C4].h3E;
    D_800E41C0_h77C4.x = x;
    y = D_800E257C_h77C4[D_800E3C6C_h77C4].h42;
    D_800E41C0_h77C4.y = y;
    z = D_800E257C_h77C4[D_800E3C6C_h77C4].h46;
    D_800E41C0_h77C4.z = z;
    func_800A74F0_h77C4();
    if ((D_800E5622_h77C4 & 2) && D_8006B3F9_h77C4 == 0) {
        D_800E5048_h77C4 ^= 1;
    }
    if (D_800E5048_h77C4 != 0) {
        if (D_8007EA2E_h77C4 & 0x4000) {
            D_800E14C8_h77C4 -= 4;
        }
        if (D_8007EA2E_h77C4 & 0x1000) {
            D_800E14C8_h77C4 += 4;
        }
        if (D_8007EA2E_h77C4 & 0x8000) {
            D_800E14C4_h77C4 += 4;
        }
        if (D_8007EA2E_h77C4 & 0x2000) {
            D_800E14C4_h77C4 -= 4;
        }
        D_800E39E4_h77C4[0] = D_800E14C4_h77C4;
        D_800E39E4_h77C4[1] = D_800E14C8_h77C4;
        if (D_800E39E4_h77C4[0] > D_800E3A50_h77C4.h284) {
            D_800E39E4_h77C4[0] = D_800E3A50_h77C4.h284;
        }
        if (D_800E39E4_h77C4[0] < D_800E3A50_h77C4.h286) {
            D_800E39E4_h77C4[0] = D_800E3A50_h77C4.h286;
        }
        if (D_800E39E4_h77C4[1] > D_800E3A50_h77C4.h288) {
            D_800E39E4_h77C4[1] = D_800E3A50_h77C4.h288;
        }
        if (D_800E39E4_h77C4[1] < D_800E3A50_h77C4.h28A) {
            D_800E39E4_h77C4[1] = D_800E3A50_h77C4.h28A;
        }
    }
    if (D_8007E69C_h77C4 == 0 && D_800E3A0A_h77C4 == 0 && !((D_800E411C_h77C4 >> 13) & 1) && D_800E3A08_h77C4 != 0 && func_800AFB84_h77C4() == 0 && func_800BDC54_h77C4() == 0 && func_800CF354_h77C4() == 0) {
        func_8002B6C0_h77C4();
        func_800A4DB0_h77C4();
        func_800CFFE0_h77C4(D_80086FB4_h77C4 + 0x4080, D_800E3A44_h77C4);
        D_8007EE88_h77C4[D_800E3A44_h77C4 & 1].h8 = (D_800E3A44_h77C4 & 1) * 0x140;
        D_8007EE88_h77C4[D_800E3A44_h77C4 & 1].hA = 0;
        PutDrawEnv_h77C4(D_80086FB4_h77C4);
        PutDispEnv_h77C4(D_80086FB4_h77C4 + 0x5C);
        DrawOTag_h77C4(D_80086FB4_h77C4 + 0x408C);
        return 1;
    }
    if (D_800E579B_h77C4 != 0) {
        if (func_800B5B34_h77C4(0x2A) == 0x401 || func_800B5B34_h77C4(0x2A) == 0x43D) {
            if (func_800B5B34_h77C4(0x46) == 1 && func_800B5B34_h77C4(0x3C) == 1) {
                if (func_800B5B34_h77C4(0x2A) == 0x401) {
                    D_800E25A9_h77C4 = 0;
                } else {
                    D_800E25A9_h77C4 = 1;
                }
                D_800E61F0_h77C4 = 1;
            }
            D_800E579B_h77C4 = 0;
        }
        if (func_800B5B34_h77C4(0x2A) == 0x43F) {
            if (func_800B5B34_h77C4(0x46) == 1 && func_800B5B34_h77C4(0x3C) == 1) {
                D_800E21EC_h77C4 = func_800B5B34_h77C4(0x4A);
                func_800A8A30_h77C4(0xBD);
                D_800E5460_h77C4 = 1;
            }
            D_800E579B_h77C4 = 0;
        }
    }
    if (D_8006B3F4_h77C4 != 0) {
        func_80317888_h77C4("INIT    ");
    }
    if (D_8007E69C_h77C4 == 0) {
        func_800B5440_h77C4();
    }
    D_800E228C_h77C4 = 0;
    if (D_8006B457_h77C4 != 0) {
        if (D_8007E69C_h77C4 == 0 && D_8007E6E8_h77C4 != 8 && D_8007E6E8_h77C4 != 9 && func_800BD8D0_h77C4() == 0 && D_800E5458_h77C4 == 0 && D_800724FC_h77C4 == -1) {
            if (D_800E417E_h77C4 & 2) {
                func_800A49E4_h77C4(0xEC, 0xB4, D_80086FB4_h77C4 + 0x408C, D_800E3A44_h77C4, 0);
                D_8007EE10_h77C4 = VSync_h77C4(-1) - 8;
                func_8004A3A8_h77C4(2);
            } else if (D_800E417E_h77C4 & 1) {
                func_800A49E4_h77C4(0x10, 0xB4, D_80086FB4_h77C4 + 0x408C, D_800E3A44_h77C4, 1);
                D_8007EE10_h77C4 = VSync_h77C4(-1) - 1;
                func_8004A3A8_h77C4(-1);
            } else {
                func_8004A3A8_h77C4(0);
            }
        } else {
            func_8004A3A8_h77C4(0);
        }
    }
    if (!((D_800E411C_h77C4 >> 1) & 1) && D_800724FC_h77C4 == -1 && func_800BD8D0_h77C4() == 0) {
        func_800A4874_h77C4(D_80086FB4_h77C4 + 0x408C, D_800E3A44_h77C4);
    }
    func_8003E444_h77C4();
    if (D_8006B3F4_h77C4 != 0) {
        func_80317888_h77C4("YMIDLE  ");
    }
    SetSpad_h77C4(0x1F8003FC);
    if (PadInfoAct_h77C4(0, -1, 1) == 0) {
        func_800B5B98_h77C4(0x38, 0);
    } else {
        func_800B5B98_h77C4(0x38, 1);
    }
    for (i = 0; i < D_800E2508_h77C4.w70; i++) {
        D_800E2508_h77C4.w74[i].w270 &= ~0x10000;
    }
    for (i = 0; i < D_1F800010_h77C4; i++) {
        func_800C850C_h77C4();
        func_800B3864_h77C4();
        func_800B49A0_h77C4(D_800E3A50_h77C4.h21C);
        func_800D664C_h77C4();
        func_800A75EC_h77C4(0);
        func_800A75EC_h77C4(1);
        func_800B5B98_h77C4(0x12, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h21C].h3E);
        func_800B5B98_h77C4(0x16, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h21C].h42);
        func_800B5B98_h77C4(0x14, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h21C].h46);
        func_800B5B98_h77C4(0xA, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h21C].hFA & 0xFFF);
        func_800B5B98_h77C4(0xC, D_8007E6C0_h77C4[0]);
        func_800B5B98_h77C4(0xE, D_8007E6C0_h77C4[1]);
        func_800B5B98_h77C4(0x10, D_8007E6C0_h77C4[2]);
        func_800AC01C_h77C4(0);
        if (!((D_800E3A50_h77C4.w6CC >> 1) & 1)) {
            D_8007251C_h77C4++;
            if (D_8007251C_h77C4 > D_8007E7B4_h77C4 + 0x100) {
                D_8007251C_h77C4 = 0;
                D_8007E7B4_h77C4 = rand_h77C4() & 0x1FF;
                for (j = 0; j < 3; j++) {
                    if (D_8007E6C0_h77C4[j] != 0xFF) {
                        if ((D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wA8 | D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wB0) & 0x20) {
                            func_800B5B98_h77C4(0x40, 1);
                        }
                    }
                }
            }
            D_8007E6E4_h77C4++;
            if (D_8007E6E4_h77C4 > 0xF0) {
                D_8007E6E4_h77C4 = 0;
                for (j = 0; j < 3; j++) {
                    if (D_8007E6C0_h77C4[j] != 0xFF) {
                        if ((D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wA8 | D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wB0) & 1) {
                            D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 -= 4;
                            if (D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 <= 0) {
                                D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 = 1;
                            }
                        }
                    }
                }
            }
            if (D_8007E6CC_h77C4 > 0x80) {
                D_8007E6CC_h77C4 -= 0x80;
                D_800E2284_h77C4 = 8;
                for (j = 0; j < 3; j++) {
                    if (D_8007E6C0_h77C4[j] != 0xFF) {
                        if ((D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wA8 | D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wB0) & 8) {
                            D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 -= 4;
                        } else {
                            D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 -= 2;
                        }
                        if (D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 <= 0) {
                            D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].hB8 = 1;
                        }
                    }
                }
            }
        }
    }
    i = 3;
    p = D_800E24C8_h77C4 + i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    for (j = 0; j < 3; j++) {
        if (D_8007E6C0_h77C4[j] != 0xFF) {
            fl = D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wA8 | D_8006EBC8_h77C4[D_8007E6C0_h77C4[j]].wB0;
            if (fl & 1) {
                D_800E24C8_h77C4[3] = 1;
            }
            if (fl & 0x10) {
                D_800E24C8_h77C4[2] = 1;
            }
            if (fl & 8) {
                D_800E24C8_h77C4[1] = 1;
            }
            if (fl & 0x20) {
                D_800E24C8_h77C4[0] = 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (D_800E3A50_h77C4.h0[i] != -1) {
            func_800B5B98_h77C4(i * 6 + 0x300, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h0[i]].h3E);
            func_800B5B98_h77C4(i * 6 + 0x302, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h0[i]].h46);
            func_800B5B98_h77C4(i * 6 + 0x304, D_800E2508_h77C4.w74[D_800E3A50_h77C4.h0[i]].hFA);
        }
    }
    func_800B5B98_h77C4(0x330, D_800E39E4_h77C4[0]);
    func_800B5B98_h77C4(0x332, D_800E39E4_h77C4[1]);
    D_8007E788_h77C4 = func_800B5B34_h77C4(0x50);
    func_800B5B98_h77C4(0x52, D_800724E4_h77C4);
    t = D_8006B488_h77C4;
    hh = t / 216000;
    t -= hh * 216000;
    mm = t / 3600;
    t -= mm * 3600;
    ss = t / 60;
    func_800B5B98_h77C4(0x2C, hh);
    func_800B5B98_h77C4(0x2E, mm);
    func_800B5B98_h77C4(0x30, ss);
    if (D_8006B3F4_h77C4 != 0) {
        func_80317888_h77C4("EVENT   ");
    }
    if (D_800E673C_h77C4 != 0 && D_800E41B4_h77C4 != 0) {
        ResetSpad_h77C4();
    } else {
        func_800B4360_h77C4();
        if (D_8006B3F4_h77C4 != 0) {
            func_80317888_h77C4("OBJANIM ");
        }
        if (D_800E418D_h77C4 == 0) {
            func_800ACACC_h77C4(D_80086FB4_h77C4 + 0x70);
            func_800ADE24_h77C4(D_80086FB4_h77C4 + 0x70);
            if (D_8006B3F4_h77C4 != 0) {
                func_80317888_h77C4("MAP     ");
            }
        }
        func_800B35F8_h77C4(D_80086FB4_h77C4 + 0x78);
        func_800B0968_h77C4(D_80086FB4_h77C4 + 0x80);
        if (D_8006B3F4_h77C4 != 0) {
            func_80317888_h77C4("OBJECT  ");
        }
        func_800AA1C4_h77C4();
        func_800AD03C_h77C4();
        ResetSpad_h77C4();
        func_800D5BF4_h77C4();
        func_800D1208_h77C4(D_80086FB4_h77C4 + 0x4080, D_800E3A44_h77C4);
        if (D_8006B3F4_h77C4 != 0) {
            func_80317888_h77C4("MESSAGE ");
        }
        func_800ABEF0_h77C4();
        if (D_800E2284_h77C4 > 0) {
            D_800E2284_h77C4 -= D_1F800010_h77C4;
            if (D_800E3C0E_h77C4 == 0) {
                D_800E41E0_h77C4[0].v6E0.vz = ((func_80025044_h77C4(D_800E2284_h77C4 << 5) << 5) >> 12) + 0x1000;
                D_800E41E0_h77C4[0].v6E0.vy = D_800E41E0_h77C4[0].v6E0.vz = D_800E41E0_h77C4[0].v6E0.vx = 0x1000;
                D_800E41E0_h77C4[0].v6E8.vz = 0x1000;
                D_800E41E0_h77C4[0].v6E8.vy = D_800E41E0_h77C4[0].v6E8.vx = ((func_80025044_h77C4(D_800E2284_h77C4 << 7) << 4) >> 12) + 0x1010;
                D_800E41E0_h77C4[0].h6F8 = (u32)func_80025044_h77C4(D_800E2284_h77C4 << 6) >> 10;
                D_800E41E0_h77C4[0].h6FA = (u32)func_80025114_h77C4(D_800E2284_h77C4 * 57) >> 10;
                D_800E41E0_h77C4[0].w384 = 1;
                func_800D9D08_h77C4(D_80086FB4_h77C4 + 0x70, 1);
            }
        }
        if (((D_800E3A50_h77C4.w6CC >> 10) & 1) && D_800E41D4_h77C4 == 0) {
            Sv_h77C4 *d = &D_800E41E0_h77C4[1].v6E0;
            Sv_h77C4 *s = &D_800E3A50_h77C4.v688;
            Vc_h77C4 *d2 = &D_800E41E0_h77C4[1].v6E8;
            Vc_h77C4 *s2 = &D_800E3A50_h77C4.v678;

            D_800E41E0_h77C4[1].w384 = 1;
            d->vx = s->vx;
            d->vy = s->vy;
            d->vz = s->vz;
            d2->vx = s2->vx;
            d2->vy = s2->vy;
            d2->vz = s2->vz;
            func_800D9890_h77C4(&((Dw_h77C4 *)D_80086FB4_h77C4)->ot[D_800E3A50_h77C4.w690], 1);
        }
        func_800AB694_h77C4();
        if (D_8006B3F4_h77C4 != 0) {
            SetSpad_h77C4(0x1F8003FC);
            func_803198FC_h77C4(D_80086FB4_h77C4 + 0x70, D_80086FB4_h77C4 + 0x4070, D_800E3A44_h77C4);
            ResetSpad_h77C4();
        }
    }
    D_800E5450_h77C4 = VSync_h77C4(1);
    D_8007EDF8_h77C4 = D_800E5450_h77C4;
    DrawSync_h77C4(0);
    D_8007EDFA_h77C4 = D_800E41DC_h77C4;
    func_8001B8B0_h77C4(0);
    while (VSync_h77C4(-1) < D_800E2288_h77C4 + D_800E3A50_h77C4.h302 + ~-D_800E228C_h77C4) { /* FAKE: `~-n` is `n - 1`, written so that the sum keeps its order */ /* FAKE: `~-n` is `n - 1`, written so that the sum keeps its order */
    }
    if (D_800E3A12_h77C4 != 0) {
        D_800E579A_h77C4 = 1;
        VSync_h77C4(0);
    } else {
        VSync_h77C4(0);
        D_8007EE88_h77C4[D_800E3A44_h77C4].h8 = D_800E39E4_h77C4[0] + (D_800E3A44_h77C4 & 1) * 0x140;
        D_8007EE88_h77C4[D_800E3A44_h77C4].hA = D_800E39E4_h77C4[1];
        func_800D69B0_h77C4(3);
        PutDrawEnv_h77C4(D_80086FB4_h77C4);
        PutDispEnv_h77C4(D_80086FB4_h77C4 + 0x5C);
    }
    D_800E2288_h77C4 = VSync_h77C4(-1);
    D_800E5450_h77C4 = VSync_h77C4(1);
    SetSpad_h77C4(0x1F8003FC);
    SetDispMask_h77C4(1);
    if (!((D_800E411C_h77C4 >> 5) & 1)) {
        ClearImage_h77C4(D_80086FB4_h77C4, 0, 0, 0);
    }
    ResetSpad_h77C4();
    func_800D69B0_h77C4(0);
    SetSpad_h77C4(0x1F8003FC);
    if (D_800E673C_h77C4 == 0 || D_800E41B4_h77C4 == 0) {
        DrawOTag_h77C4(D_80086FB4_h77C4 + 0x406C);
        DrawOTag_h77C4(D_80086FB4_h77C4 + 0x408C);
    }
    D_8007EE04_h77C4 = D_800E3C72_h77C4;
    if (D_800E41D6_h77C4 != 0) {
        D_800E41D6_h77C4--;
    }
    ResetSpad_h77C4();
    return 0;
}
__asm__(".section .rodata\n\t.word 0\n\t.text"); /* zero word between the strings and the next jump table */

s32 func_80044DD4(void);
u8 func_8002A040(s32);
s32 func_800A89EC(void) {
    if (func_80044DD4() != 0) {
        return -1;
    }
    if (func_8002A040(0x74636E65) == 0) {
        return 0;
    }
    return -1;
}

extern s32 D_800E48E8_a8a[] asm("D_800E48E8");
extern s32 D_800E21E4;
extern s32 D_800E1504;
extern s32 D_800E1508;
extern s32 D_800E150C;
void func_800A8A30(s32 a) {
    func_80032DD0();
    func_8004582C(9);
    D_800E1504 = func_8003D070(func_80044924(a), D_800E21E4);
    D_800E48E8_a8a[0] = a;
    D_800E48E8_a8a[1] = D_800E1504;
    D_800E48E8_a8a[2] = 4;
    D_800E1508 = func_8003D8F4(func_80044924(4), 1, 2);
    D_800E48E8_a8a[3] = D_800E1508;
    D_800E48E8_a8a[4] = 5;
    D_800E150C = func_8003D8F4(func_80044924(5), 1, 2);
    D_800E48E8_a8a[5] = D_800E150C;
    D_800E48E8_a8a[6] = 0;
    D_800E48E8_a8a[7] = 0;
    func_80046698(D_800E48E8_a8a, 0);
}

s32 func_8004208C(s32, s32, s32);
s32 func_80041F6C(s32);
void func_8003BEC4(s32, s32);
void func_8003B8C8(s32);
void func_80032D78(s32);
void func_80029F58(s32);
extern u8 D_8007EDEC[];
extern u8 D_8007EDF0[];
extern u8 D_8002C1C8[];
void func_8002C9C0(void *);
void func_800A8B00(void) {
    s32 p = 0;
    while ((p = func_8004208C(p, 10, 0)) != 0) {
        func_8003BEC4(func_80041F6C(p), 1);
        func_8003B8C8(p);
    }
    func_80032D78(0);
    func_80029F58(0);
    D_8007EDEC[0] = 0;
    D_8007EDEC[1] = 0;
    D_8007EDEC[2] = 0;
    D_8007EDF0[0] = 0;
    D_8007EDF0[1] = 0;
    D_8007EDF0[2] = 0;
    func_8002C9C0(D_8002C1C8);
}

extern u32 D_800E411C;
extern u16 D_8007E69E;
extern s32 D_8007E6E8;
extern u8 D_8007E69C;
extern u8 D_8006B43E;
s32 func_800BDC54(void);
void func_800A8BA4(void) {
    s32 f = (D_800E411C >> 14) & 1;
    if (f == 1 && D_8007E69E == 0 && func_800BDC54() == 0 && D_8007E6E8 != 9 && D_8007E6E8 != 8 && D_8007E69C == 0) {
        D_8006B43E = f;
    } else {
        D_8006B43E = 0;
    }
}

typedef struct { s32 b[0x2200]; } BIG_a8c;
typedef struct { BIG_a8c *p; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } E_a8c;
typedef struct { u8 p[0x2D]; u8 b2D; u8 q[0xCC - 0x2E]; } R_a8c;
typedef struct { u8 p[0x278]; } A_a8c;
typedef struct { u8 p[0x74]; A_a8c *a; } S_a8c;
extern E_a8c D_800E5598_a8c[] asm("D_800E5598");
extern BIG_a8c *D_8007E6D8_a8c[] asm("D_8007E6D8");
extern s32 D_8007E778_a8c[] asm("D_8007E778");
extern s32 D_8007E6C0_a8c[] asm("D_8007E6C0");
extern s32 D_800E24D8_a8c[] asm("D_800E24D8");
extern s32 D_800724F0_a8c[] asm("D_800724F0");
extern R_a8c D_8006EBC8_a8c[] asm("D_8006EBC8");
extern S_a8c D_800E2508_a8c asm("D_800E2508");
void func_800A8C3C(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        s32 c = D_8007E6C0_a8c[i];
        if (c == 0xFF) {
            return;
        }
        if (D_800E24D8_a8c[i] != D_8006EBC8_a8c[c].b2D) {
            func_800BF798(i, i);
            func_80044EE0(0);
            func_800C0658(i);
            *D_800E5598_a8c[i].p = *D_8007E6D8_a8c[i];
            func_8003D504((s32)D_8007E6D8_a8c[i]);
            func_800A54D4(D_8007E778_a8c[i], D_800E5598_a8c[i].h8, D_800E5598_a8c[i].hA, D_800E5598_a8c[i].hC, D_800E5598_a8c[i].hE);
            func_8003D504(D_8007E778_a8c[i]);
            func_800C08AC(i);
            func_800C008C(&D_800E2508_a8c.a[D_800724F0_a8c[i]], i);
        }
    }
}

void func_8001B0F8(s32);
s32 func_8003D070(s32, s32);
extern s32 D_800E3A14;
void func_80044EE0(s32);
void func_8003FA64(void);
void func_800A8DF4(s32 arg0) {
    s32 p;
    func_8001B0F8(3);
    func_8004582C(5);
    arg0 += 0x719;
    p = func_8003D070(func_80044924(arg0), 0x801EE000);
    D_800E3A14 = p;
    func_80045F14(arg0, (u8 *)p, 0);
    func_80044EE0(0);
    func_8003FA64();
}

extern s32 D_800E3A14;
void func_800D6900(void);
void func_8003D504(s32);
void func_8003FA64(void);
void func_800A8E68(void) {
    func_800D6900();
    func_8003D504(D_800E3A14);
    func_8003FA64();
}

void func_800A8DF4(s32);
void func_801EE0B0(void);
void func_800A8E68(void);
void func_800A8EA0(void) {
    func_800A8DF4(3);
    func_801EE0B0();
    func_800A8E68();
}

typedef struct { s16 v[0x200]; } K4_h8ED0;
typedef struct { u8 p[0x2D]; u8 b2D; u8 q[0x9E]; } Ch_h8ED0;
typedef union { Ch_h8ED0 c[1]; struct { u8 p[0x2DD8]; s32 w2DD8; u8 q[8]; u8 b2DE4[4]; } s_h8ED0; } Eb_h8ED0;
typedef struct { u8 p[0x20]; s32 w20; } Es_h8ED0;
typedef struct { s16 x, y, w, h; } Rct_h8ED0;
extern void func_8001B11C_h8ED0(s32) asm("func_8001B11C");
extern s32 func_800BDC54_h8ED0(void) asm("func_800BDC54");
extern s32 func_800A773C_h8ED0(void) asm("func_800A773C");
extern s32 func_8003D9E0_h8ED0(void) asm("func_8003D9E0");
extern void func_800A8A30_h8ED0(s32) asm("func_800A8A30");
extern s32 func_8004A3A8_h8ED0(s32) asm("func_8004A3A8");
extern void func_800A8DF4_h8ED0(s32) asm("func_800A8DF4");
extern void func_801F07BC_h8ED0(void) asm("func_801F07BC");
extern void func_801F0CD8_h8ED0(void) asm("func_801F0CD8");
extern void func_801F0A84_h8ED0(void) asm("func_801F0A84");
extern void func_800A8E68_h8ED0(void) asm("func_800A8E68");
extern void func_800C7960_h8ED0(void) asm("func_800C7960");
extern void func_800D81DC_h8ED0(s32) asm("func_800D81DC");
extern void func_800A8B00_h8ED0(void) asm("func_800A8B00");
extern void func_8001B0F8_h8ED0(s32) asm("func_8001B0F8");
extern void func_800D6900_h8ED0(void) asm("func_800D6900");
extern void func_8003CCB0_h8ED0(void) asm("func_8003CCB0");
extern void func_800A4E0C_h8ED0(void) asm("func_800A4E0C");
extern s32 func_800A4F44_h8ED0(void) asm("func_800A4F44");
extern void func_80044EE0_h8ED0(s32) asm("func_80044EE0");
extern void func_800A4DE4_h8ED0(void) asm("func_800A4DE4");
extern void func_800D78BC_h8ED0(void) asm("func_800D78BC");
extern void *func_8003D8F4_h8ED0(s32, s32, s32) asm("func_8003D8F4");
extern s32 func_80044924_h8ED0(s32) asm("func_80044924");
extern void func_8004582C_h8ED0(s32) asm("func_8004582C");
extern void *memcpy_h8ED0(void *, void *, u32) asm("memcpy");
extern void func_8003D504_h8ED0(void *) asm("func_8003D504");
extern void func_800D6C58_h8ED0(s32, s32, s32, s32, void *) asm("func_800D6C58");
extern void func_800D6C94_h8ED0(s32, s32, s32, s32, void *) asm("func_800D6C94");
extern void func_800D6C18_h8ED0(s32, s32, s32, s32, s32, s32) asm("func_800D6C18");
extern void func_800D6BD4_h8ED0(s32, s32, s32, s32) asm("func_800D6BD4");
extern s32 func_800B5B34_h8ED0(s32) asm("func_800B5B34");
extern s32 func_800DBF90_h8ED0(u32, s32, s32) asm("func_800DBF90");
extern void func_800B5B98_h8ED0(s32, s32) asm("func_800B5B98");
extern void func_800A7468_h8ED0(void) asm("func_800A7468");
extern void func_800D79C0_h8ED0(void) asm("func_800D79C0");
extern void func_800A5188_h8ED0(void) asm("func_800A5188");
extern void func_80026784_h8ED0(s32, s32) asm("func_80026784");
extern void func_800267A4_h8ED0(s32) asm("func_800267A4");
extern void func_80033074_h8ED0(s32) asm("func_80033074");
extern void func_800CF088_h8ED0(void) asm("func_800CF088");
extern void func_8003CB78_h8ED0(s32, s32) asm("func_8003CB78");
extern void func_800A71F0_h8ED0(void) asm("func_800A71F0");
extern void func_800A7164_h8ED0(void) asm("func_800A7164");
extern s32 func_8004A0D0_h8ED0(void) asm("func_8004A0D0");
extern void func_8004A058_h8ED0(s32) asm("func_8004A058");
extern void func_8004A26C_h8ED0(s32, s32) asm("func_8004A26C");
extern void func_800CCB38_h8ED0(void) asm("func_800CCB38");
extern void func_8001A06C_h8ED0(void) asm("func_8001A06C");
extern void func_800A8EA0_h8ED0(void) asm("func_800A8EA0");
extern void func_800A8C3C_h8ED0(void) asm("func_800A8C3C");
extern void func_800AD3C0_h8ED0(s32) asm("func_800AD3C0");
extern void ResetGraph_h8ED0(s32) asm("ResetGraph");
extern void SetDispMask_h8ED0(s32) asm("SetDispMask");
extern s32 DrawSyncCallback_h8ED0(void *) asm("DrawSyncCallback");
extern s8 D_800E41D4_h8ED0 asm("D_800E41D4");
extern u8 D_1F800010_h8ED0 asm("D_1F800010");
extern s32 D_800724FC_h8ED0 asm("D_800724FC");
extern u16 D_800E5620_h8ED0 asm("D_800E5620");
extern u32 D_800E411C_h8ED0 asm("D_800E411C");
extern u8 D_800E3A00_h8ED0 asm("D_800E3A00");
extern u8 D_800E61F0_h8ED0 asm("D_800E61F0");
extern u8 D_800E25A9_h8ED0 asm("D_800E25A9");
extern u8 D_800E41D8_h8ED0 asm("D_800E41D8");
extern u8 D_800E41D2_h8ED0 asm("D_800E41D2");
extern u8 D_800E41A4_h8ED0 asm("D_800E41A4");
extern u8 D_800E41D3_h8ED0 asm("D_800E41D3");
extern u8 D_800E41D9_h8ED0 asm("D_800E41D9");
extern u8 D_800E5049_h8ED0 asm("D_800E5049");
extern u8 D_800E39E0_h8ED0 asm("D_800E39E0");
extern u8 D_800E39E1_h8ED0 asm("D_800E39E1");
extern u8 D_800E3A1A_h8ED0 asm("D_800E3A1A");
extern u8 D_800E5460_h8ED0 asm("D_800E5460");
extern s32 D_800E3A44_h8ED0 asm("D_800E3A44");
extern Eb_h8ED0 D_8006EBC8_h8ED0 asm("D_8006EBC8");
extern s32 D_8007E6C0_h8ED0[] asm("D_8007E6C0");
extern u8 D_80076698_h8ED0[] asm("D_80076698");
extern s32 D_8007252C_h8ED0 asm("D_8007252C");
extern s32 D_8007E7A4_h8ED0 asm("D_8007E7A4");
extern void *D_800E1510_h8ED0 asm("D_800E1510");
extern void *D_800E150C_h8ED0 asm("D_800E150C");
extern s32 D_800E1508_h8ED0 asm("D_800E1508");
extern void *D_800E1504_h8ED0 asm("D_800E1504");
extern s32 D_800E24D8_h8ED0[] asm("D_800E24D8");
extern Es_h8ED0 D_800E2508_h8ED0 asm("D_800E2508");
extern s16 D_800E3D4C_h8ED0 asm("D_800E3D4C");
extern s16 D_800E61F2_h8ED0 asm("D_800E61F2");
extern s32 D_80076684_h8ED0 asm("D_80076684");
extern K4_h8ED0 D_800E57A0_h8ED0 asm("D_800E57A0");
extern K4_h8ED0 D_80070ED8_h8ED0 asm("D_80070ED8");
extern s16 D_80070F1A_h8ED0 asm("D_80070F1A");
s32 func_800A8ED0(void) {
    s32 mode;
    s32 i;
    void *a;
    void *b;
    s32 old;
    void *src;
    void *dst;
    s32 k;
    Rct_h8ED0 r;

    if (D_800E41D4_h8ED0 > 0) {
        D_800E41D4_h8ED0 -= D_1F800010_h8ED0;
    } else {
        D_800E41D4_h8ED0 = 0;
        func_8001B11C_h8ED0(3);
    }
    if (D_800724FC_h8ED0 == -1) {
        mode = 0;
        if (func_800BDC54_h8ED0() == 0 && func_800A773C_h8ED0() == 0 && (D_800E5620_h8ED0 & 0x10) && !((D_800E411C_h8ED0 >> 12) & 1) && func_8003D9E0_h8ED0() > 0x50FFF) {
            func_800A8A30_h8ED0(3);
            D_800E41D8_h8ED0 = 1;
        }
        if (D_800E3A00_h8ED0 != 0 || D_800E61F0_h8ED0 != 0) {
            if (D_800E3A00_h8ED0 != 0) {
                k = 1;
            } else {
                k = (D_800E25A9_h8ED0 != 0) * 4;
            }
            func_8004A3A8_h8ED0(0);
            func_800A8DF4_h8ED0(k);
            if (D_800E3A00_h8ED0 != 0) {
                D_800E3A00_h8ED0 = 0;
                func_801F07BC_h8ED0();
            } else {
                D_800E61F0_h8ED0 = 0;
                if (D_800E25A9_h8ED0 == 0) {
                    func_801F0CD8_h8ED0();
                } else {
                    func_801F0A84_h8ED0();
                }
                D_800E25A9_h8ED0 = 0;
            }
            func_800A8E68_h8ED0();
            func_800C7960_h8ED0();
            if (D_800E3A00_h8ED0 == 0) {
                func_800D81DC_h8ED0(3);
            }
            func_8001B11C_h8ED0(3);
            return -1;
        }
        if (D_800E41D8_h8ED0 == 1 || D_800E41D2_h8ED0 == 1 || D_800E41A4_h8ED0 == 1 || D_800E41D3_h8ED0 == 1 || D_800E41D9_h8ED0 == 1 || D_800E5049_h8ED0 == 1 || D_800E39E0_h8ED0 == 1 || D_800E3A1A_h8ED0 == 1 || D_800E5460_h8ED0 == 1) {
            if (D_800E41A4_h8ED0 == 1) {
                func_800A8B00_h8ED0();
            }
            func_8001B0F8_h8ED0(3);
            func_800D6900_h8ED0();
            ResetGraph_h8ED0(1);
            func_8003CCB0_h8ED0();
            func_8004A3A8_h8ED0(0);
            func_800A4E0C_h8ED0();
            while (func_800A4F44_h8ED0() == -1) {
            }
            while (D_800E3A44_h8ED0 == 0) {
                func_800A4F44_h8ED0();
            }
            DrawSyncCallback_h8ED0(0);
            func_800D6900_h8ED0();
            SetDispMask_h8ED0(0);
            func_80044EE0_h8ED0(0);
            func_800A4DE4_h8ED0();
            func_800D78BC_h8ED0();
            for (i = 0; i < 3; i++) {
                D_8006EBC8_h8ED0.s_h8ED0.b2DE4[i] = D_8007E6C0_h8ED0[i];
            }
            a = func_8003D8F4_h8ED0(0x38000, 0, 2);
            b = func_8003D8F4_h8ED0(0x1000, 0, 2);
            if (D_800E41A4_h8ED0 != 0 || D_800E41D2_h8ED0 != 0) {
                func_800D6900_h8ED0();
                func_800D6C58_h8ED0(0x280, 0, 0x180, 0x100, a);
            } else {
                func_800D6C58_h8ED0(0, 0x100, 0x1C0, 0x100, a);
            }
            func_800D6C58_h8ED0(0x1C0, 0x100, 0x40, 0x100, D_80076698_h8ED0);
            func_800D6C58_h8ED0(0x200, 0xE0, 0x40, 0x20, b);
            func_800D6C18_h8ED0(0, 0xE0, 0x200, 0x20, 0, 0x1E0);
            D_8007252C_h8ED0 = 0;
            old = D_8007E7A4_h8ED0;
            func_8004582C_h8ED0(9);
            D_800E1510_h8ED0 = dst = func_8003D8F4_h8ED0(func_80044924_h8ED0(5), 0, 2);
            src = D_800E150C_h8ED0;
            memcpy_h8ED0(dst, src, func_80044924_h8ED0(5));
            func_8003D504_h8ED0(D_800E150C_h8ED0);
            if (D_800E41A4_h8ED0 != 0 || D_800E41D2_h8ED0 != 0) {
                func_800D6BD4_h8ED0(0x200, 0, 0x80, 0x1E0);
                if (D_800E41D2_h8ED0 != 0) {
                    mode = 0x30;
                } else {
                    mode = 3;
                }
            }
            if (D_800E41D3_h8ED0 != 0) {
                mode = 0x10;
            }
            if (D_800E41D8_h8ED0 != 0 || D_800E39E0_h8ED0 != 0) {
                mode = func_800B5B34_h8ED0(0x3C) != 1;
            }
            if (D_800E41D9_h8ED0 != 0) {
                mode = 0x20;
            }
            if (D_800E5049_h8ED0 != 0) {
                mode = 0x21;
            }
            if (D_800E5460_h8ED0 != 0) {
                mode = 0x22;
            }
            if (D_800E3A1A_h8ED0 != 0) {
                mode = 4;
            }
            for (i = 0; i < 3; i++) {
                D_800E24D8_h8ED0[i] = D_8006EBC8_h8ED0.c[D_8007E6C0_h8ED0[i]].b2D;
            }
            func_800D6900_h8ED0();
            func_800D6BD4_h8ED0(0, 0, 0x200, 0x1E0);
            func_800B5B98_h8ED0(0x4C, func_800DBF90_h8ED0(mode, D_800E1508_h8ED0, (s32)D_800E1510_h8ED0));
            func_800D6900_h8ED0();
            ResetGraph_h8ED0(1);
            SetDispMask_h8ED0(0);
            DrawSyncCallback_h8ED0(func_800A7468_h8ED0);
            func_800D79C0_h8ED0();
            func_8003D504_h8ED0(D_800E1504_h8ED0);
            func_800A5188_h8ED0();
            func_800D6BD4_h8ED0(0, 0, 0x200, 0x1E0);
            func_800D6BD4_h8ED0(0x200, 0, 0x40, 0xE0);
            func_800D6900_h8ED0();
            func_80026784_h8ED0(0xA0, 0x78);
            func_800267A4_h8ED0(D_800E2508_h8ED0.w20);
            func_80033074_h8ED0(D_800E2508_h8ED0.w20);
            func_800D6C18_h8ED0(0, 0x1E0, 0x200, 0x20, 0, 0xE0);
            func_800D6C94_h8ED0(0x200, 0xE0, 0x40, 0x20, b);
            func_800D6C94_h8ED0(0x1C0, 0x100, 0x40, 0x100, D_80076698_h8ED0);
            if (D_800E41A4_h8ED0 != 0 || D_800E41D2_h8ED0 != 0) {
                func_800D6C94_h8ED0(0x280, 0, 0x180, 0x100, a);
            } else {
                func_800D6C94_h8ED0(0, 0x100, 0x1C0, 0x100, a);
            }
            func_8003D504_h8ED0(a);
            func_8003D504_h8ED0(b);
            if (old != D_8007E7A4_h8ED0) {
                func_800CF088_h8ED0();
            }
            func_8003CB78_h8ED0(0x1C000, 0);
            func_800C7960_h8ED0();
            D_800E3D4C_h8ED0 = 1;
            func_800A71F0_h8ED0();
            func_800A7164_h8ED0();
            D_800E61F2_h8ED0 = 4;
            D_800E41D4_h8ED0 = 0x18;
            func_800D6BD4_h8ED0(0, 0, 0x280, 0xE0);
            if (D_8007252C_h8ED0 == 2 || D_8007252C_h8ED0 == 4) {
                func_8004A0D0_h8ED0();
                if (D_80076684_h8ED0 != 0) {
                    func_8004A058_h8ED0(D_80076684_h8ED0);
                    D_80076684_h8ED0 = 0;
                }
                func_8004A26C_h8ED0(0, 0xFFFFFF);
                func_800D6900_h8ED0();
                func_800D6BD4_h8ED0(0, 0x100, 0x380, 0x100);
                D_800E57A0_h8ED0 = D_80070ED8_h8ED0;
                D_800E41D8_h8ED0 = 0;
                D_800E3A1A_h8ED0 = 0;
                D_800E39E0_h8ED0 = 0;
                return 0;
            }
            switch (mode) {
            case 3:
            case 0x30:
                if (D_800E39E1_h8ED0 != 0) {
                    func_800CCB38_h8ED0();
                    func_8001A06C_h8ED0();
                    D_8006EBC8_h8ED0.s_h8ED0.w2DD8 = 0;
                    func_800A8EA0_h8ED0();
                    D_8006EBC8_h8ED0.s_h8ED0.w2DD8 = 1;
                }
                func_8004A0D0_h8ED0();
                if (D_80076684_h8ED0 != 0) {
                    func_8004A058_h8ED0(D_80076684_h8ED0);
                    D_80076684_h8ED0 = 0;
                }
                func_8004A26C_h8ED0(0, 0xFFFFFF);
                func_800D6900_h8ED0();
                func_800D6BD4_h8ED0(0, 0x100, 0x380, 0x100);
                func_800B5B98_h8ED0(0x42, 0);
                D_80070F1A_h8ED0 = 0;
                D_800E41A4_h8ED0 = 0;
                D_800E41D2_h8ED0 = 0;
                func_800AD3C0_h8ED0(0x10);
                break;
            case 0x10:
                D_800E41D3_h8ED0 = 0;
                func_800AD3C0_h8ED0(0x10);
                break;
            case 0:
            case 1:
            case 4:
                func_800A8C3C_h8ED0();
                D_800E41D8_h8ED0 = 0;
                D_800E39E0_h8ED0 = 0;
                D_800E3A1A_h8ED0 = 0;
                func_800B5B98_h8ED0(0x44, D_8007E7A4_h8ED0);
                func_800AD3C0_h8ED0(0x10);
                break;
            case 0x20:
                D_800E41D9_h8ED0 = 0;
                func_800AD3C0_h8ED0(0x10);
                break;
            case 0x21:
                D_800E5049_h8ED0 = 0;
                func_800AD3C0_h8ED0(0x10);
                break;
            case 0x22:
                D_800E5460_h8ED0 = 0;
                func_800AD3C0_h8ED0(0x10);
                break;
            }
        }
    }
    return -1;
}

const s32 jtbl_800A344C_pad = 0;

typedef struct { u32 addr : 24; u32 len : 8; } TAG_a99;
typedef struct { TAG_a99 t[4]; } OT_a99;
typedef struct { TAG_a99 tag; u8 r; u8 g; u8 b; u8 code; u8 p[8]; } T_a99;
typedef struct { TAG_a99 tag; u8 p[0x24]; } F_a99;
typedef struct { TAG_a99 tag; u8 p[8]; } M_a99;
extern s32 D_800E3A44_a99 asm("D_800E3A44");
extern OT_a99 D_800E2218_a99[] asm("D_800E2218");
extern T_a99 D_800E3A20_a99[] asm("D_800E3A20");
extern F_a99 D_800E4128_a99[] asm("D_800E4128");
extern M_a99 D_800E4928_a99[] asm("D_800E4928");
extern u8 *D_80086FB4_a99 asm("D_80086FB4");
extern s32 D_800E5454_a99 asm("D_800E5454");
#define ADDPRIM_a99(ot, p) ((p)->addr = (ot)->addr, (ot)->addr = (u32)(p))
void func_800A9930(s32 c, s32 flag) {
    func_800A748C();
    ClearOTagR(&D_800E2218_a99[D_800E3A44_a99], 2);
    D_800E3A20_a99[0].r = c;
    D_800E3A20_a99[0].g = c;
    D_800E3A20_a99[0].b = c;
    (D_800E3A20_a99 + 1)->r = c;
    (D_800E3A20_a99 + 1)->g = c;
    (D_800E3A20_a99 + 1)->b = c;

    if (!flag) {
        ADDPRIM_a99(&D_800E2218_a99[D_800E3A44_a99].t[0], &D_800E4128_a99[D_800E3A44_a99].tag);
    }
    ADDPRIM_a99(&D_800E2218_a99[D_800E3A44_a99].t[0], &D_800E3A20_a99[D_800E3A44_a99].tag);
    ADDPRIM_a99(&D_800E2218_a99[D_800E3A44_a99].t[0], &D_800E4928_a99[D_800E3A44_a99].tag);
    func_800D6900();
    PutDrawEnv(D_80086FB4_a99);
    PutDispEnv(D_80086FB4_a99 + 0x5C);
    func_800D6C94(D_800E3A44_a99 * 0x140, 0, 0x140, 0xE0, (void *)D_800E5454_a99);
    DrawOTag(&D_800E2218_a99[D_800E3A44_a99].t[1]);
}

extern u8 D_8006B47A_a9a asm("D_8006B47A");
extern u8 D_800E491A_a9a asm("D_800E491A");
extern s32 D_800E3A44_a9a asm("D_800E3A44");
extern s32 D_800E5454_a9a asm("D_800E5454");
extern s16 D_1F800010;
void func_800A9AFC(void) {
    s32 k = func_800B5B34(0x42);
    s32 old;
    s32 i;
    if (k + 1 == D_8006B47A_a9a) {
        D_800E491A_a9a = 0;
        return;
    }
    old = D_800E3A44_a9a;
    func_800D6900();
    func_800A5188();
    SetDispMask(1);
    D_800E5454_a9a = func_8003D8F4(0x28000, 0, 2);
    func_800D6C58(D_800E3A44_a9a * 0x140, 0, 0x140, 0xE0, (void *)D_800E5454_a9a);
    func_800A6E0C(k);
    for (i = 0; i < 0x20; i++) {
        func_800A9930(i * 4, 0);
    }
    while (1) {
        if (func_800A4574(k + 1) == 0) {
            for (i = 0; i < 0x1F; i++) {
                func_800A9930((0x1F - i) * 4, 1);
            }
            func_800D6900();
            func_8003D504(D_800E5454_a9a);
            if (old != D_800E3A44_a9a) {
                func_800A748C();
            }
            D_1F800010 = -1;
            return;
        }
        func_800A6E0C(2);
        for (i = 0; i < 0x7E; i++) {
            func_800A9930(0x80, 0);
        }
        func_800A6E0C(k);
        for (i = 0; i < 4; i++) {
            func_800A9930(0x80, 0);
        }
    }
}

typedef struct { u8 b[0x3D0]; } B3_h9CB0;
typedef struct { u8 b[0x4000]; } B4_h9CB0;
extern u16 D_800E41D6_h9CB0 asm("D_800E41D6");
extern u8 D_8006B3F4_h9CB0 asm("D_8006B3F4");
extern void func_803197C0_h9CB0(void) asm("func_803197C0");
extern void func_800AA49C_h9CB0(void) asm("func_800AA49C");
extern void func_800B5084_h9CB0(void) asm("func_800B5084");
extern void func_800AC01C_h9CB0(s32) asm("func_800AC01C");
extern s32 VSync_h9CB0(s32) asm("VSync");
extern s16 D_1F800010_h9CB0 asm("D_1F800010");
extern s32 D_800E2288_h9CB0 asm("D_800E2288");
extern s32 D_800E5450_h9CB0 asm("D_800E5450");
extern u8 D_8006B3F7_h9CB0 asm("D_8006B3F7");
extern s32 D_800712DC_h9CB0 asm("D_800712DC");
extern u8 D_8006B456_h9CB0 asm("D_8006B456");
extern u8 D_8006B457_h9CB0 asm("D_8006B457");
extern void func_800A8BA4_h9CB0(void) asm("func_800A8BA4");
extern s32 func_800A77C4_h9CB0(void) asm("func_800A77C4");
extern B3_h9CB0 D_80070ED8_h9CB0 asm("D_80070ED8");
extern B3_h9CB0 D_800E57A0_h9CB0 asm("D_800E57A0");
extern s32 func_800A8ED0_h9CB0(void) asm("func_800A8ED0");
extern void func_800A9AFC_h9CB0(void) asm("func_800A9AFC");
extern s32 D_800E3A44_h9CB0 asm("D_800E3A44");
extern s32 D_800724FC_h9CB0 asm("D_800724FC");
extern s32 func_800AA620_h9CB0(void) asm("func_800AA620");
extern void func_800B5B98_h9CB0(s32, s32) asm("func_800B5B98");
extern u8 D_800E3A19_h9CB0 asm("D_800E3A19");
extern u8 D_800E5458_h9CB0 asm("D_800E5458");
extern s32 func_80044EE0_h9CB0(s32) asm("func_80044EE0");
extern void func_8004A3A8_h9CB0(s32) asm("func_8004A3A8");
extern void func_8001B0F8_h9CB0(s32) asm("func_8001B0F8");
extern void func_800D6F08_h9CB0(void) asm("func_800D6F08");
extern void func_800C7960_h9CB0(void) asm("func_800C7960");
extern s16 D_800E5794_h9CB0 asm("D_800E5794");
extern void func_8001B11C_h9CB0(s32) asm("func_8001B11C");
extern u8 D_800E575A_h9CB0 asm("D_800E575A");
extern s32 func_80044DD4_h9CB0(void) asm("func_80044DD4");
extern u8 D_800E5618_h9CB0 asm("D_800E5618");
extern s32 D_80076684_h9CB0 asm("D_80076684");
extern void func_8004A058_h9CB0(s32) asm("func_8004A058");
extern B4_h9CB0 *D_8007240C_h9CB0 asm("D_8007240C");
extern B4_h9CB0 D_80072680_h9CB0 asm("D_80072680");
extern s32 D_80072398_h9CB0 asm("D_80072398");
extern void func_8004AC00_h9CB0(s32, s32) asm("func_8004AC00");
extern s32 D_8007E784_h9CB0 asm("D_8007E784");
extern s32 D_8007E6B8_h9CB0 asm("D_8007E6B8");
extern s32 D_80076680_h9CB0 asm("D_80076680");
extern s32 D_8007E774_h9CB0 asm("D_8007E774");
extern u32 func_8004A030_h9CB0(B4_h9CB0 *) asm("func_8004A030");
extern void func_8004A848_h9CB0(s32, s32) asm("func_8004A848");
extern void func_8003D504_h9CB0(void *) asm("func_8003D504");
extern u8 D_8006401C_h9CB0 asm("D_8006401C");
extern void func_800191D4_h9CB0(void) asm("func_800191D4");
extern s32 func_800A89EC_h9CB0(void) asm("func_800A89EC");
extern void func_800D7C10_h9CB0(void) asm("func_800D7C10");
extern void func_800D6900_h9CB0(void) asm("func_800D6900");
extern void func_800A6F74_h9CB0(void) asm("func_800A6F74");
extern void func_800AE748_h9CB0(void) asm("func_800AE748");
s32 func_800A9CB0(void) {
    D_800E41D6_h9CB0 = 2;
    if (D_8006B3F4_h9CB0 != 0) {
        func_803197C0_h9CB0();
    }
    func_800AA49C_h9CB0();
    func_800B5084_h9CB0();
    func_800AC01C_h9CB0(1);
    func_800AC01C_h9CB0(1);
    D_1F800010_h9CB0 = -1;
    D_800E2288_h9CB0 = VSync_h9CB0(-1);
    D_800E5450_h9CB0 = VSync_h9CB0(1);
    while (1) {
        if (D_8006B3F7_h9CB0 != 0 && (D_800712DC_h9CB0 & 0x20000000) == 0 && D_8006B456_h9CB0 == 0) {
            D_8006B457_h9CB0 = 0;
        } else {
            D_8006B457_h9CB0 = 1;
        }
        func_800A8BA4_h9CB0();
        if (func_800A77C4_h9CB0() == 1) {
            continue;
        }
        D_80070ED8_h9CB0 = D_800E57A0_h9CB0;
        if (func_800A8ED0_h9CB0() == 0) {
            func_800A9AFC_h9CB0();
            break;
        }
        func_800A9AFC_h9CB0();
        if (D_800E3A44_h9CB0 != 1) {
            continue;
        }
        if (D_800724FC_h9CB0 != -1) {
            continue;
        }
        if (func_800AA620_h9CB0() == 0) {
            func_800B5B98_h9CB0(2, D_800E3A19_h9CB0);
            break;
        }
        if (D_800E5458_h9CB0 == 1 && func_80044EE0_h9CB0(1) == 0) {
            func_8004A3A8_h9CB0(0);
            func_8001B0F8_h9CB0(5);
            func_80044EE0_h9CB0(0);
            func_800D6F08_h9CB0();
            D_1F800010_h9CB0 = -1;
            D_800E5458_h9CB0 = 0;
            func_800C7960_h9CB0();
            if (D_800E5794_h9CB0 != 0) {
                break;
            }
            func_8001B11C_h9CB0(5);
        }
        if (D_800E575A_h9CB0 != 1) {
            continue;
        }
        func_8001B0F8_h9CB0(5);
        if (func_80044DD4_h9CB0() != 0) {
            continue;
        }
        if (D_800E5618_h9CB0 == 1) {
            if (D_80076684_h9CB0 != 0) {
                func_8004A058_h9CB0(D_80076684_h9CB0);
            }
            D_80072680_h9CB0 = *D_8007240C_h9CB0;
            func_8004AC00_h9CB0(D_80072398_h9CB0, 1);
            D_8007E784_h9CB0 = -1;
            D_8007E6B8_h9CB0 = 2;
            D_80076680_h9CB0 = 2;
            D_8007E774_h9CB0 = 2;
            D_80076684_h9CB0 = (s32)func_8004A030_h9CB0(&D_80072680_h9CB0);
            func_8004A848_h9CB0(0, 0x7F);
            func_8003D504_h9CB0(D_8007240C_h9CB0);
            func_8003D504_h9CB0((void *)D_80072398_h9CB0);
            D_800E5618_h9CB0 = 0;
            D_8006401C_h9CB0 = 0xFF;
            if (D_8006B456_h9CB0 == 0) {
                func_800191D4_h9CB0();
            }
            continue;
        }
        if (func_800A89EC_h9CB0() != 0) {
            continue;
        }
        func_800D7C10_h9CB0();
        break;
    }
    D_80070ED8_h9CB0 = D_800E57A0_h9CB0;
    func_800D6900_h9CB0();
    func_800A6F74_h9CB0();
    func_800AE748_h9CB0();
}

typedef struct { u8 p0[0x374]; s16 h374; s16 h376; u8 p1[0x37C - 0x378]; s32 f37C; s32 f380; } E_aa1;
extern s32 D_800724FC_aa1 asm("D_800724FC");
extern E_aa1 D_800E4940_aa1 asm("D_800E4940");
extern s16 D_1F800010_aa1 asm("D_1F800010");
extern u8 *D_80086FB4_aa1 asm("D_80086FB4");
extern u8 D_80076698_aa1[] asm("D_80076698");
void func_800AA1C4(void) {
    s32 unused[2];
    switch (D_800724FC_aa1) {
    case 0:
    case 2:
    case 0x82:
        D_800724FC_aa1 = -1;
        break;
    case 6:
        D_800E4940_aa1.h376 += D_1F800010_aa1 * 12;
        if (D_800E4940_aa1.h376 > 0xF0) {
            D_800724FC_aa1 = 0x81;
        }
        func_800D9890(D_80086FB4_aa1 + 0x4070, 0);
        break;
    case 5:
        D_800E4940_aa1.h374 += D_1F800010_aa1 * 12;
        if (D_800E4940_aa1.h374 > 0x140) {
            D_800724FC_aa1 = 0x81;
        }
        func_800D9890(D_80086FB4_aa1 + 0x4070, 0);
        break;
    case 0x81:
        D_800724FC_aa1 = 0x80;
        func_800D8E58(0, 0);
        func_800D9890(D_80086FB4_aa1 + 0x4070, 0);
        break;
    case 1:
    case 3:
    case 4:
        D_800E4940_aa1.f380 -= D_800E4940_aa1.f37C * D_1F800010_aa1;
        if (D_800E4940_aa1.f380 < 0) {
            D_800E4940_aa1.f380 = 0;
            D_800724FC_aa1 = 0x81;
        }
        func_800D8E58(*(s16 *)((u8 *)&D_800E4940_aa1 + 0x382), 0);
        func_800D9890(D_80086FB4_aa1 + 0x4070, 0);
        break;
    case 0x80:
        func_800D6C94(0x380, 0, 0x40, 0x100, D_80076698_aa1);
        D_800724FC_aa1 = 0x82;
        break;
    case -1:
        func_8001B11C(1);
        break;
    }
}

typedef struct { u8 p[0x21C]; u16 h21C; u16 h21E; u8 q[0x6CC - 0x220]; u32 f6CC; } S800E3A50_21C;
extern S800E3A50_21C D_800E3A50_21C asm("D_800E3A50");
extern u32 D_800E411C;
extern s32 D_800724F0[];
extern s32 D_80072520[];
extern s32 D_8007E768[];
void func_800AA3C8(void) {
    s32 i;
    if ((D_800E411C >> 6) & 1) {
        for (i = 0; i < 3; i++) {
            D_800724F0[i] = D_80072520[i];
            D_8007E6C0[i] = D_8007E768[i];
        }
        D_800E3A50_21C.h21C = D_800E3A50_21C.h21E;
        D_800E3A50_21C.f6CC &= ~0x40;
    }
}

void func_80044EE0(s32);
void func_800AB060(void);
void func_800AAFE0(void);
void func_800AA45C(void) {
    func_80044EE0(0);
    func_800A5578();
    DrawSync(0);
    func_800AB060();
    func_800AAFE0();
}

extern s32 D_800724FC_aa4 asm("D_800724FC");
extern s32 D_800878F4_aa4 asm("D_800878F4");
extern u8 *D_80086FB4_aa4 asm("D_80086FB4");
extern s16 D_1F800010;
void func_800AA45C(); void func_800AD3C0(); void func_800AD480(); void func_800AA1C4(); void func_800D8EF0(); s32 func_800A5578();
void func_800AA49C(void) {
    s32 lim;
    s32 n;
    s32 unused[2];
    switch (D_800724FC_aa4) {
    case 5:
    case 6:
        func_800AA45C();
        func_800AD3C0(0);
        break;
    case 0:
    case 4:
        func_800AA45C();
        func_800AD3C0(0x30);
        break;
    case 2:
        func_800AA45C();
        func_800AD480(0x20);
        break;
    case 1:
    case 3:
        if (D_800724FC_aa4 == 1) {
            lim = 0x20000;
            n = 0x30;
        } else {
            lim = 0x30000;
            n = 0x20;
        }
        while (1) {
            func_800A74F0();
            D_1F800010 = 1;
            if (D_800878F4_aa4 < lim) {
                break;
            }
            func_800D9890(D_80086FB4_aa4 + 0x4070, 0);
            func_800D8EF0();
        }
        func_800AA1C4();
        func_800D8EF0();
        while (func_800A5578() == -1) {
            func_800A74F0();
            D_1F800010 = 1;
            func_800AA1C4();
            func_800D8EF0();
        }
        DrawSync(0);
        func_800AB060();
        func_800AAFE0();
        func_800AD3C0(n);
        break;
    }
}

__asm__(".section .rodata\n.align 3\n.section .text");
typedef struct { u8 p0[0x10]; s16 h10; u8 p1[0x300 - 0x12]; s16 h300; } E_aa6;
typedef struct { s16 x; s16 y; s16 w; s16 h; } R_aa6;
extern u8 D_800E39E8_aa6 asm("D_800E39E8");
extern E_aa6 D_800E3A50_aa6 asm("D_800E3A50");
extern s32 D_8007E6E8_aa6 asm("D_8007E6E8");
extern s32 D_800E3C10_aa6 asm("D_800E3C10");
extern s32 D_800724FC_aa6 asm("D_800724FC");
extern u8 D_80076698_aa6[] asm("D_80076698");
s32 func_800AA620(void) {
    R_aa6 r;
    s32 a;
    s32 b;
    s32 c;
    if (D_800E39E8_aa6 != 1) {
        return -1;
    }
    func_8001B0F8(4);
    if (D_800E3A50_aa6.h10) {
        D_800E3A50_aa6.h300 = 0;
    }
    switch (D_800E3A50_aa6.h300) {
    case 0:
        func_800AD420(0x50);
        if (func_800A565C(D_8007E6E8_aa6)) {
            return -1;
        }
        if (D_800E3C10_aa6) {
            return -1;
        }
        func_800D6BD4(0, 0, 0x280, 0xE0);
        break;
    case 2:
        func_800AD4E0(0x40);
        if (func_800A565C(D_8007E6E8_aa6)) {
            return -1;
        }
        if (D_800E3C10_aa6) {
            return -1;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x280;
        r.h = 0xE0;
        ClearImage(&r, 0xFF, 0xFF, 0xFF);
        DrawSync(0);
        break;
    case 1:
        a = 1;
        b = 1;
        c = 0x60;
        goto common;
    case 3:
    case 4:
        a = 1;
        b = 1;
        c = 0x20;
        goto common;
    case 5:
    case 6:
        a = 0;
        b = 0;
        c = 0;
    common:
        if (func_800A565C(D_8007E6E8_aa6)) {
            return -1;
        }
        func_800D6C58(0x380, 0, 0x40, 0x100, D_80076698_aa6);
        func_800D6C18(0x140, 0, 0x140, 0xE0, 0x280, 0);
        func_800D8FB4(a, b, c);
        break;
    default:
        goto fail;
    }
    func_800AA3C8();
    D_800724FC_aa6 = D_800E3A50_aa6.h300;
    D_800E3A50_aa6.h300 = 0;
    return 0;
fail:
    return -1;
}

typedef struct { u8 b[0x400]; } K_aa8;
typedef struct { u8 p0[0x2310]; K_aa8 k; u8 p1[0x2DE4 - 0x2710]; u8 b4; u8 b5; u8 b6; } P_aa8;
extern P_aa8 D_8006EBC8_aa8 asm("D_8006EBC8");
extern K_aa8 D_800E57A0_aa8 asm("D_800E57A0");
extern u8 D_8007E7A8_aa8 asm("D_8007E7A8");
extern s32 D_800724FC_aa8 asm("D_800724FC");
extern s16 D_800E3D50_aa8 asm("D_800E3D50");
extern s16 D_1F800010_aa8 asm("D_1F800010");
extern s32 D_8007E6E8_aa8 asm("D_8007E6E8");
extern u8 D_8006417C_aa8 asm("D_8006417C");
extern u8 D_8007E7B8_aa8 asm("D_8007E7B8");
extern s32 D_800724E8_aa8 asm("D_800724E8");
extern s32 D_8007E698_aa8 asm("D_8007E698");
void func_800AA830(void) {
    if (D_8006EBC8_aa8.b6 == D_8006EBC8_aa8.b5) {
        D_8006EBC8_aa8.b6 = 0xFF;
    }
    if (D_8006EBC8_aa8.b6 == D_8006EBC8_aa8.b4) {
        D_8006EBC8_aa8.b6 = 0xFF;
    }
    if (D_8006EBC8_aa8.b5 == D_8006EBC8_aa8.b4) {
        D_8006EBC8_aa8.b5 = 0xFF;
    }
    func_800A5240();
    func_8001AD30();
    func_80044EE0(0);
    func_800AB15C();
    func_800A570C();
    D_8007E7A8_aa8 = 0;
    D_800724FC_aa8 = 0;
    D_800E3D50_aa8 = 0;
    D_1F800010_aa8 = -1;
    D_800E57A0_aa8 = D_8006EBC8_aa8.k;
    func_800306AC(0x380, 0xF0);
    func_8003073C(0x10, 0x10, 0x140, 0xF0, 0, 0x200);
    func_8001ABF0();
    while (func_800A565C(D_8007E6E8_aa8) == -1) {
    }
    func_80044EE0(0);
    D_8007E7B8_aa8 = 0;
    if (D_8006417C_aa8) {
        D_800724E8_aa8 = func_8003D704(D_800724E8_aa8, 1);
        D_8007E698_aa8 = func_8003D704(D_8007E698_aa8, 1);
    }
    func_800A71AC();
}

typedef struct { u8 b[8]; } E8_hAA20;
typedef struct { u8 b0, p[3]; } Pt_hAA20;
typedef struct { u32 a : 4; u32 b : 4; } Fl_hAA20;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Ch_hAA20;
typedef struct { Ch_hAA20 c[0x31]; u32 w270C, w2710, w2714; u8 p[0x6CC]; u8 b2DE4[8]; } Gs_hAA20;
extern void func_8004A26C_hAA20(s32, s32) asm("func_8004A26C");
extern void func_8004582C_hAA20(s32) asm("func_8004582C");
extern void func_800D6900_hAA20(void) asm("func_800D6900");
extern void func_800A3AA4_hAA20(s32) asm("func_800A3AA4");
extern void func_80044EE0_hAA20(s32) asm("func_80044EE0");
extern s32 DrawSyncCallback_hAA20(void *) asm("DrawSyncCallback");
extern void func_800AA830_hAA20(void) asm("func_800AA830");
extern void func_80029D70_hAA20(s32) asm("func_80029D70");
extern void func_800D90A8_hAA20(s32, s32, s32, s32, s32, s32, s32) asm("func_800D90A8");
extern void func_800D949C_hAA20(s32, s32, s32, s32, s32, s32, s32) asm("func_800D949C");
extern void func_800A9CB0_hAA20(void) asm("func_800A9CB0");
extern void func_800A71F0_hAA20(void) asm("func_800A71F0");
extern void func_800A7164_hAA20(void) asm("func_800A7164");
extern void func_800A71AC_hAA20(void) asm("func_800A71AC");
extern void func_800A7468_hAA20(void) asm("func_800A7468");
extern void func_800A8EA0_hAA20(void) asm("func_800A8EA0");
extern void func_800A58B4_hAA20(void) asm("func_800A58B4");
extern void func_8001B50C_hAA20(void) asm("func_8001B50C");
extern void func_8001B13C_hAA20(void) asm("func_8001B13C");
extern void func_80041C0C_hAA20(void *) asm("func_80041C0C");
extern void func_8003D504_hAA20(void *) asm("func_8003D504");
extern s32 func_800B5B34_hAA20(s32) asm("func_800B5B34");
extern void func_800B5B98_hAA20(s32, s32) asm("func_800B5B98");
extern void func_8004A058_hAA20(s32) asm("func_8004A058");
extern s32 func_80044924_hAA20(s32) asm("func_80044924");
extern void *func_8003D8F4_hAA20(s32, s32, s32) asm("func_8003D8F4");
extern void *memcpy_hAA20(void *, void *, u32) asm("memcpy");
extern void func_800A550C_hAA20(s32) asm("func_800A550C");
extern s32 func_8001C09C_hAA20(s32) asm("func_8001C09C");
extern Gs_hAA20 D_8006EBC8_hAA20 asm("D_8006EBC8");
extern u8 D_8006B479_hAA20 asm("D_8006B479");
extern u8 D_8007E7B0_hAA20 asm("D_8007E7B0");
extern u8 D_8006417C_hAA20 asm("D_8006417C");
extern u16 D_8007E7AA_hAA20 asm("D_8007E7AA");
extern void *D_8007E6D0_hAA20 asm("D_8007E6D0");
extern u8 D_800567D0_hAA20[] asm("D_800567D0");
extern void *D_8007E6B4_hAA20 asm("D_8007E6B4");
extern u8 D_8005783C_hAA20[] asm("D_8005783C");
extern u8 D_8006B3F4_hAA20 asm("D_8006B3F4");
extern s32 D_80076684_hAA20 asm("D_80076684");
extern s32 D_8007E6E8_hAA20 asm("D_8007E6E8");
extern void *D_8007E698_hAA20 asm("D_8007E698");
extern void *D_8007E6B0_hAA20 asm("D_8007E6B0");
extern s32 D_8007252C_hAA20 asm("D_8007252C");
extern u8 D_800E39E1_hAA20 asm("D_800E39E1");
extern void *D_800E41A8_hAA20 asm("D_800E41A8");
extern s16 D_800E3D50_hAA20 asm("D_800E3D50");
extern E8_hAA20 D_80070ED8_hAA20 asm("D_80070ED8");
extern E8_hAA20 D_800E57A0_hAA20 asm("D_800E57A0");
extern u8 D_8007E7A8_hAA20 asm("D_8007E7A8");
extern u8 D_8007E7B8_hAA20 asm("D_8007E7B8");
extern s32 D_8007E774_hAA20 asm("D_8007E774");
extern s32 D_8007E6B8_hAA20 asm("D_8007E6B8");
extern s32 D_80076680_hAA20 asm("D_80076680");
extern s32 D_8007E784_hAA20 asm("D_8007E784");
extern s32 D_8007E7A4_hAA20 asm("D_8007E7A4");
extern u8 D_800E575A_hAA20 asm("D_800E575A");
extern Pt_hAA20 D_8007E6C0_hAA20[] asm("D_8007E6C0");
extern u8 D_8006EBC1_hAA20 asm("D_8006EBC1");
extern u8 D_8006EBC0_hAA20 asm("D_8006EBC0");
extern u8 D_8006B456_hAA20 asm("D_8006B456");
extern Fl_hAA20 D_8006CE2C_hAA20 asm("D_8006CE2C");
/* Main loop of the field: runs until the game leaves it. */
void func_800AAA20(void) {
    s32 i, n;
    void *a, *b;

    func_8004A26C_hAA20(0, 0xFFFFFF);
    func_8004582C_hAA20(5);
    D_8006B479_hAA20 = 0;
    func_800D6900_hAA20();
    if (D_8007E7B0_hAA20) {
        D_8007E7B0_hAA20 = 0;
        func_800A3AA4_hAA20(0);
    }
    if (D_8006417C_hAA20 && (D_8007E7AA_hAA20 & 4)) {
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8_hAA20.b2DE4[i] == 0xFF) break;
            if (D_8006EBC8_hAA20.b2DE4[i] != 0xC && D_8006EBC8_hAA20.b2DE4[i] != 0x1B && (D_8007E7AA_hAA20 & 4)) {
                D_8006EBC8_hAA20.c[D_8006EBC8_hAA20.b2DE4[i]].b2D = 0x3B;
            }
        }
    }
    func_80044EE0_hAA20(0);
    D_8007E6D0_hAA20 = D_800567D0_hAA20;
    D_8007E6B4_hAA20 = D_8005783C_hAA20;
    DrawSyncCallback_hAA20(func_800A7468_hAA20);
    func_800AA830_hAA20();
    if (D_8006B3F4_hAA20) {
        func_80029D70_hAA20(2);
    }
    for (;;) {
        func_800D90A8_hAA20(1, 0, 0x140, 0, 0, 0, 1);
        func_800D949C_hAA20(1, 0, 0x140, 0, 0, 0, 1);
        func_800A9CB0_hAA20();
        func_800A71F0_hAA20();
        func_800A7164_hAA20();
        if (D_8007252C_hAA20 == 2 || D_8007252C_hAA20 == 4) {
            if (D_800E39E1_hAA20) {
                func_800A8EA0_hAA20();
                D_8006EBC8_hAA20.w2714 |= 0x100000;
            }
            func_800D6900_hAA20();
            func_80041C0C_hAA20(D_800E41A8_hAA20);
            func_8003D504_hAA20(D_800E41A8_hAA20);
            func_800A58B4_hAA20();
            func_8001B50C_hAA20();
            D_800E3D50_hAA20 = 0;
            func_800B5B98_hAA20(2, func_800B5B34_hAA20(0x3A));
            D_80070ED8_hAA20 = D_800E57A0_hAA20;
            if (D_80076684_hAA20) {
                func_8004A058_hAA20(D_80076684_hAA20);
                D_80076684_hAA20 = 0;
            }
            func_8004A26C_hAA20(0, 0xFFFFFF);
            D_8007E6E8_hAA20 = func_800B5B34_hAA20(6);
            D_8007E7A8_hAA20 = 0;
            D_8007E7B8_hAA20 = 0;
            D_8007E774_hAA20 = -1;
            D_8007E6B8_hAA20 = -1;
            D_80076680_hAA20 = -1;
            D_8007E784_hAA20 = -1;
            D_8007E7A4_hAA20 = func_800B5B34_hAA20(0x44);
            D_80076684_hAA20 = 0;
            D_8007252C_hAA20 = 0;
            func_800AA830_hAA20();
        } else if (D_800E575A_hAA20 != 1) {
            func_8004582C_hAA20(5);
            n = func_80044924_hAA20(D_8007E6E8_hAA20 * 3 + 0x83);
            a = func_8003D8F4_hAA20(n, 0, 2);
            memcpy_hAA20(a, D_8007E698_hAA20, n);
            func_8003D504_hAA20(D_8007E698_hAA20);
            n = func_80044924_hAA20(D_8007E6E8_hAA20 * 3 + 0x84);
            b = func_8003D8F4_hAA20(n, 0, 2);
            memcpy_hAA20(b, D_8007E6B0_hAA20, n);
            func_8003D504_hAA20(D_8007E6B0_hAA20);
            func_8004582C_hAA20(5);
            func_800A550C_hAA20(D_8007E6E8_hAA20);
            n = func_80044924_hAA20(D_8007E6E8_hAA20 * 3 + 0x83);
            D_8007E698_hAA20 = func_8003D8F4_hAA20(n, 1, 2);
            memcpy_hAA20(D_8007E698_hAA20, a, n);
            func_8003D504_hAA20(a);
            n = func_80044924_hAA20(D_8007E6E8_hAA20 * 3 + 0x84);
            D_8007E6B0_hAA20 = func_8003D8F4_hAA20(n, 1, 2);
            memcpy_hAA20(D_8007E6B0_hAA20, b, n);
            func_8003D504_hAA20(b);
            func_800A71AC_hAA20();
        } else {
            break;
        }
    }
    func_800D6900_hAA20();
    func_80041C0C_hAA20(D_800E41A8_hAA20);
    func_8003D504_hAA20(D_800E41A8_hAA20);
    func_800A58B4_hAA20();
    DrawSyncCallback_hAA20(0);
    func_800D6900_hAA20();
    for (i = 0; i < 3; i++) {
        D_8006EBC8_hAA20.b2DE4[i] = D_8007E6C0_hAA20[i].b0;
    }
    if (D_800E575A_hAA20 == 1) {
        if (func_8001C09C_hAA20(D_8006EBC8_hAA20.b2DE4[3])) {
            D_8006EBC8_hAA20.b2DE4[3] = 0xFF;
        }
        D_8006EBC1_hAA20 = 0;
        D_8006EBC0_hAA20 = 1;
        if (D_8006B456_hAA20 == 0) {
            D_8006CE2C_hAA20.b = 8;
        } else {
            func_8001B13C_hAA20();
            D_8006CE2C_hAA20.b = 2;
        }
    }
}

extern s32 D_8007E6E8;
void func_8003B13C(s32, s32);
void func_8003CB78(s32, s32);
s32 func_80041F0C(s32, s32);
void func_8002A228(s32);
void func_8003D8A8(s32);
void func_800AAFE0(void) {
    s32 a;
    if (D_8007E6E8 == 8) {
        func_8003B13C(0xC000, 0);
        a = 0x20000;
    } else {
        func_8003B13C(0x4000, 0);
        a = 0x1C000;
    }
    func_8003CB78(a, 0);
    if (func_80041F0C(0x10, 0x706F6F6C) != 0) {
        func_8002A228(0x706F6F6C);
    }
    func_8003D8A8(2);
}

s32 func_80033974(s32 *, s32);
void func_80033530(s32 *);
void func_800AB060(void) {
    s32 *p = (s32 *)D_800724E8;
    s32 n = p[0];
    s32 *q = p;
    s32 i;
    if (n != 0x1201) {
        for (i = 0; i < n; i++) {
            s32 *e;
            q++;
            e = (s32 *)((u8 *)p + *q);
            if (*e != 0x6C7A7373) {
                func_80033530(e);
                DrawSync(0);
            } else {
                s32 r = func_80033974(e, 0);
                func_80033530((s32 *)r);
                DrawSync(0);
                func_8003D504(r);
            }
        }
    }
    DrawSync(0);
    func_8003D504((s32)D_800724E8);
    func_800C978C();
}

typedef struct { s32 w; } W1_hB15C;
extern void func_800AB15C_hB15C(void) asm("func_800AB15C");
extern s32 *D_80072578_hB15C asm("D_80072578");
extern void func_800A54D4_hB15C(s32, s32, s32, s32, s32) asm("func_800A54D4");
extern void func_8004582C_hB15C(s32) asm("func_8004582C");
extern s32 func_80044924_hB15C(s32) asm("func_80044924");
extern s32 func_8003D8F4_hB15C(s32, s32, s32) asm("func_8003D8F4");
extern W1_hB15C D_800E41A8_hB15C asm("D_800E41A8");
extern void memcpy_hB15C(s32, s32, s32) asm("memcpy");
extern void func_80041AEC_hB15C(s32) asm("func_80041AEC");
extern void func_80042004_hB15C(s32) asm("func_80042004");
extern void func_80041FD4_hB15C(s32) asm("func_80041FD4");
extern void func_80042214_hB15C(s32) asm("func_80042214");
extern void func_8003D504_hB15C(s32) asm("func_8003D504");
extern s32 D_80072518_hB15C asm("D_80072518");
void func_800AB15C_hB15C(void)
{
  s32 *p = D_80072578_hB15C;
  s32 *new_var;
  s32 q;
  s32 r;
  func_800A54D4_hB15C(((s32) p) + p[1], 0x200, 0xE0, 0, 0xFB);
  func_800A54D4_hB15C(((s32) p) + p[2], 0x390, 0xA0, 0x10, 0xFB);
  func_800A54D4_hB15C(((s32) p) + p[3], 0x3A0, 0x80, 0x100, 0xF4);
  func_8004582C_hB15C(5);
  new_var = &D_800E41A8_hB15C.w;
  q = (D_800E41A8_hB15C.w = func_8003D8F4_hB15C(func_80044924_hB15C(0x714), 0, 2));
  r = ((s32) p) + p[4];
  memcpy_hB15C(q, r, func_80044924_hB15C(0x714));
  func_80041AEC_hB15C(*new_var);
  func_80042004_hB15C(D_800E41A8_hB15C.w);
  func_80041FD4_hB15C(*new_var);
  func_80042214_hB15C(D_800E41A8_hB15C.w);
  func_800A54D4_hB15C(((s32) p) + p[5], 0x380, 0x80, 0x380, 0xC0);
  func_800A54D4_hB15C(((s32) p) + p[6], 0x380, 0xC8, 0x20, 0xFB);
  func_800A54D4_hB15C(((s32) p) + p[7], 0x3A8, 0x80, 0x40, 0xFB);
  func_800A54D4_hB15C(((s32) p) + p[8], 0x380, 0x70, 0x30, 0xFB);
  func_8003D504_hB15C((s32) D_80072578_hB15C);
  func_800A54D4_hB15C(D_80072518_hB15C, 0x380, 0, 0x100, 0xFD);
  func_8003D504_hB15C(D_80072518_hB15C);
}

typedef struct { s16 h0; s16 id; u8 p[0xC]; s16 h10; s16 h12; s16 h14; s16 h16; s32 f18; s32 f1C; } S800E5638;
extern S800E5638 D_800E5638[];
extern s32 D_800E41B0;
void func_800AB328(s32 id, s32 target, s32 n) {
    s32 i;
    if (n == 0) {
        n = 1;
    }
    for (i = 0; i < D_800E41B0; i++) {
        if (D_800E5638[i].id == id) {
            D_800E5638[i].f1C = -((D_800E5638[i].h10 - target) << 16) / n;
            D_800E5638[i].h16 = 1;
            D_800E5638[i].h14 = n;
            D_800E5638[i].f18 = D_800E5638[i].h10 << 16;
        }
    }
}

typedef struct { s16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16; s32 f18, f1C; } E_ab3;
extern E_ab3 D_800E5638_ab3[] asm("D_800E5638");
void func_8004A26C();
void func_800AB3B0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 i;
    if (D_800E41B0 < 8) {
        if (a0 != -1) {
            for (i = 0; i < D_800E41B0; i++) {
                if (D_800E5638_ab3[i].f2 == a0) {
                    D_800E5638_ab3[i].f2 = a0;
                    D_800E5638_ab3[i].f0 = a1;
                    D_800E5638_ab3[i].f4 = 0x7FFF;
                    D_800E5638_ab3[i].f8 = a2;
                    D_800E5638_ab3[i].fA = a4;
                    D_800E5638_ab3[i].fC = a3;
                    D_800E5638_ab3[i].f10 = a5;
                    D_800E5638_ab3[i].fE = a6;
                    D_800E5638_ab3[i].f12 = 0;
                    D_800E5638_ab3[i].f16 = 0;
                    func_8004A26C(0, 1 << D_800E5638_ab3[i].f6);
                    return;
                }
            }
        }
        D_800E5638_ab3[D_800E41B0].f6 = D_800E41B0 + 0x10;
        D_800E5638_ab3[D_800E41B0].f2 = a0;
        D_800E5638_ab3[D_800E41B0].f0 = a1;
        D_800E5638_ab3[D_800E41B0].f4 = 0x7FFF;
        D_800E5638_ab3[D_800E41B0].f8 = a2;
        D_800E5638_ab3[D_800E41B0].fA = a4;
        D_800E5638_ab3[D_800E41B0].fC = a3;
        D_800E5638_ab3[D_800E41B0].f10 = a5;
        D_800E5638_ab3[D_800E41B0].fE = a6;
        D_800E5638_ab3[D_800E41B0].f12 = 0;
        D_800E5638_ab3[D_800E41B0].f16 = 0;
        func_8004A26C(0, 1 << D_800E5638_ab3[D_800E41B0].f6);
        D_800E41B0++;
    }
}

typedef struct { s16 h0; s16 id; s16 h4; s16 h6; u8 p[0xE]; s16 h16; u8 q[8]; } S800E5638b;
extern S800E5638b D_800E5638_b[] asm("D_800E5638");
typedef struct { s16 a; s16 b; s16 c; s16 d; } S80072530f;
extern S80072530f D_80072530_f[] asm("D_80072530");
extern u16 *D_800E3A4C;
extern u8 D_8006417C;
extern u16 D_800E3A10;
void func_800AB4E8(void) {
    s32 i;
    D_800E41B0 = 0;
    for (i = 0; i < 9; i++) {
        D_800E5638_b[i].id = -1;
        D_800E5638_b[i].h6 = 0;
        D_800E5638_b[i].h0 = 0xFF;
        D_800E5638_b[i].h4 = 0x7FFF;
        D_800E5638_b[i].h16 = 0;
    }
    D_800E3A10 = *D_800E3A4C;
    if (D_8006417C == 0) {
        for (i = 0; i < 8; i++) {
            D_80072530_f[i].a = 0xFF;
            D_80072530_f[i].d = 0;
            D_80072530_f[i].c = 0;
            D_80072530_f[i].b = 0;
        }
    }
}

extern u8 *D_800E3A4C_b asm("D_800E3A4C");
s32 func_800AB584(s32 arg0) {
    s32 i = arg0 * 4;
    u8 *p = D_800E3A4C_b;
    s32 four = 4;
    p = (p + four) + i;
    return (s32)D_800E3A4C_b + *(s32 *)p;
}

extern u8 D_800E2280;
extern u8 D_8006417C;
extern s32 D_800E490C;
extern s16 D_800E3A10_ab5 asm("D_800E3A10");
void func_8004A26C();
s32 func_800AB584(s32);
void func_8004A1DC(s32, s32, s32, s32);
void func_8004A18C(s32, s32, s32, s32);
void func_800AB5A8(s32 a, s32 b, s32 c, s32 d) {
    if (D_800E2280 != 0) {
        func_8004A26C(0);
        if (D_8006417C == 0 && a != 0xFF) {
            if (!(a & 0x100)) {
                D_800E490C |= b;
                if (a < D_800E3A10_ab5) {
                    func_8004A1DC(func_800AB584(a), b, c, d);
                }
            } else {
                D_800E490C &= b ^ 0xFFFFFF;
                func_8004A18C(a & 0xFF, b, c, d);
            }
        }
    }
}

typedef struct { s16 x, y, z, w; } Sv_hB694;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hB694;
typedef struct { s16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16; s32 f18, f1C; } Sl_hB694;
typedef struct { u8 p[0x38]; s32 w38; s16 h3C, h3E, h40, h42, h44, h46; u8 p1[0x230]; } Ob_hB694;
extern s32 func_800BD950_hB694(void) asm("func_800BD950");
extern s16 D_800E3C6C_hB694 asm("D_800E3C6C");
extern Ob_hB694 *D_800E257C_hB694 asm("D_800E257C");
extern s32 D_800E41B0_hB694 asm("D_800E41B0");
extern Sl_hB694 D_800E5638_hB694[] asm("D_800E5638");
extern Sl_hB694 D_800E24E8_hB694 asm("D_800E24E8");
extern s32 func_8004A33C_hB694(s32) asm("func_8004A33C");
extern void func_8004A26C_hB694(s32, s32) asm("func_8004A26C");
extern s32 func_800AF46C_hB694(s32, s32, s32) asm("func_800AF46C");
extern s16 D_1F800010_hB694 asm("D_1F800010");
extern void func_800B0FD4_hB694(Sv_hB694 *) asm("func_800B0FD4");
extern void RotMatrix_hB694(Sv_hB694 *, Mt_hB694 *) asm("RotMatrix");
extern void CompMatrix_hB694(Mt_hB694 *, Mt_hB694 *, Mt_hB694 *) asm("CompMatrix");
extern void SetRotMatrix_hB694(Mt_hB694 *) asm("SetRotMatrix");
extern void SetTransMatrix_hB694(Mt_hB694 *) asm("SetTransMatrix");
extern s32 RotTransPers_hB694(Sv_hB694 *, s16 *, s32 *, s32 *) asm("RotTransPers");
extern s32 D_800E490C_hB694 asm("D_800E490C");
extern Mt_hB694 D_800E253C_hB694 asm("D_800E253C");
extern s16 *D_800E39E4_hB694 asm("D_800E39E4");
extern u8 D_800E2280_hB694 asm("D_800E2280");
extern s16 D_800E3A10_hB694 asm("D_800E3A10");
extern s32 func_800AB584_hB694(s32) asm("func_800AB584");
extern void func_8004A1DC_hB694(s32, s32, s32, s32) asm("func_8004A1DC");
extern void func_8004A18C_hB694(s32, s32, s32, s32) asm("func_8004A18C");
extern void func_8004A6D0_hB694(s32, s32, s32) asm("func_8004A6D0");
extern void func_8004A5E4_hB694(s32, s32, s32) asm("func_8004A5E4");
void func_800AB694(void) {
    Sv_hB694 r;
    Mt_hB694 m, w;
    s32 xy, p, flag;
    s32 x, y, z, i, j;
    s32 pan, vol, id, d, used;

    if (func_800BD950_hB694() == -1) {
        return;
    }
    x = D_800E257C_hB694[D_800E3C6C_hB694].h3E;
    y = D_800E257C_hB694[D_800E3C6C_hB694].h42;
    z = D_800E257C_hB694[D_800E3C6C_hB694].h46;
    for (i = 0; i < D_800E41B0_hB694; i++) {
        if (D_800E5638_hB694[i].f2 == -1) {
            D_800E5638_hB694[i].f4 = func_800AF46C_hB694(x - D_800E5638_hB694[i].f8, y - D_800E5638_hB694[i].fA, z - D_800E5638_hB694[i].fC);
        } else if (D_800E257C_hB694[D_800E5638_hB694[i].f2].w38 & 0x10) {
            if (func_8004A33C_hB694(1 << D_800E5638_hB694[i].f6) != 0) {
                func_8004A26C_hB694(0, 1 << D_800E5638_hB694[i].f6);
            }
            D_800E5638_hB694[i].f4 = 0x7FFF;
            D_800E5638_hB694[i].f0 = 0xFF;
            D_800E5638_hB694[i].f10 = 0;
        } else {
            D_800E5638_hB694[i].f4 = func_800AF46C_hB694(x - D_800E257C_hB694[D_800E5638_hB694[i].f2].h3E, y - D_800E257C_hB694[D_800E5638_hB694[i].f2].h42, z - D_800E257C_hB694[D_800E5638_hB694[i].f2].h46);
        }
        if (D_800E5638_hB694[i].f16 != 0) {
            for (j = 0; j < D_1F800010_hB694; j++) {
                if (D_800E5638_hB694[i].f14 > 0) {
                    D_800E5638_hB694[i].f18 += D_800E5638_hB694[i].f1C;
                    D_800E5638_hB694[i].f10 = D_800E5638_hB694[i].f18 >> 16;
                    if (D_800E5638_hB694[i].f10 >= 0x80) {
                        D_800E5638_hB694[i].f10 = 0x7F;
                    }
                    if (D_800E5638_hB694[i].f10 < 0) {
                        D_800E5638_hB694[i].f10 = 0;
                    }
                } else {
                    D_800E5638_hB694[i].f16 = 0;
                }
                D_800E5638_hB694[i].f14--;
            }
        }
    }
    for (i = 0; i < D_800E41B0_hB694; i++) {
        for (j = 0; j < D_800E41B0_hB694 - 1; j++) {
            if (D_800E5638_hB694[j].f4 > D_800E5638_hB694[j + 1].f4) {
                D_800E24E8_hB694 = (D_800E5638_hB694 + 1)[j];
                (D_800E5638_hB694 + 1)[j] = D_800E5638_hB694[j];
                D_800E5638_hB694[j] = D_800E24E8_hB694;
            }
        }
    }
    used = 0;
    func_800B0FD4_hB694(&r);
    RotMatrix_hB694(&r, &w);
    for (i = 0; i < 4; i++) {
        if (i >= D_800E41B0_hB694) {
            break;
        }
        if (D_800E5638_hB694[i].f2 == -1) {
            w.t[0] = D_800E5638_hB694[i].f8;
            w.t[1] = D_800E5638_hB694[i].fA;
            w.t[2] = D_800E5638_hB694[i].fC;
        } else {
            w.t[0] = D_800E257C_hB694[D_800E5638_hB694[i].f2].h3E;
            w.t[1] = D_800E257C_hB694[D_800E5638_hB694[i].f2].h42;
            w.t[2] = D_800E257C_hB694[D_800E5638_hB694[i].f2].h46;
        }
        CompMatrix_hB694(&D_800E253C_hB694, &w, &m);
        SetRotMatrix_hB694(&m);
        SetTransMatrix_hB694(&m);
        RotTransPers_hB694(&r, (s16 *)&xy, &p, &flag);
        pan = (((*(s16 *)&xy + D_800E39E4_hB694[0]) * 0x6666) >> 16) + 0x40;
        if (pan >= 0x100) {
            pan = 0xFF;
        }
        if (pan < 0) {
            pan = 0;
        }
        d = D_800E5638_hB694[i].f4;
        id = D_800E5638_hB694[i].f0;
        if (d > 0x900) {
            vol = 0;
        } else if (d < 0x100) {
            vol = 0x7F;
        } else {
            vol = (0x900 - d) >> 4;
        }
        if (vol >= 0x80) {
            vol = 0x7F;
        }
        if (D_800E2280_hB694 != 0) {
            vol = (vol * D_800E5638_hB694[i].f10) >> 7;
            if (func_8004A33C_hB694(1 << D_800E5638_hB694[i].f6) == 0) {
                if (D_800E5638_hB694[i].f12 == 0) {
                    func_8004A26C_hB694(0, 1 << D_800E5638_hB694[i].f6);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            D_800E490C_hB694 |= 1 << D_800E5638_hB694[i].f6;
                            if (id < D_800E3A10_hB694) {
                                func_8004A1DC_hB694(func_800AB584_hB694(id), 1 << D_800E5638_hB694[i].f6, pan, vol);
                            }
                        } else {
                            D_800E490C_hB694 &= ~(1 << D_800E5638_hB694[i].f6);
                            func_8004A18C_hB694(id & 0xFF, 1 << D_800E5638_hB694[i].f6, pan, vol);
                        }
                        D_800E5638_hB694[i].f12 = 1;
                    }
                } else if (D_800E5638_hB694[i].fE == 0) {
                    func_8004A26C_hB694(0, 1 << D_800E5638_hB694[i].f6);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            if (id < D_800E3A10_hB694) {
                                D_800E490C_hB694 |= 1 << D_800E5638_hB694[i].f6;
                                func_8004A26C_hB694(0, 1 << D_800E5638_hB694[i].f6);
                                func_8004A1DC_hB694(func_800AB584_hB694(id), 1 << D_800E5638_hB694[i].f6, pan, vol);
                            }
                        } else {
                            D_800E490C_hB694 &= (1 << D_800E5638_hB694[i].f6) ^ 0xFFFFFF;
                            func_8004A18C_hB694(id & 0xFF, 1 << D_800E5638_hB694[i].f6, pan, vol);
                        }
                        D_800E5638_hB694[i].f12 = 1;
                    }
                } else {
                    func_8004A26C_hB694(0, 1 << D_800E5638_hB694[i].f6);
                    D_800E5638_hB694[i].f4 = 0x7FFF;
                    D_800E5638_hB694[i].f0 = 0xFF;
                    D_800E5638_hB694[i].f10 = 0;
                }
            } else if (id == 0xFF) {
                func_8004A26C_hB694(0, 1 << D_800E5638_hB694[i].f6);
            } else {
                func_8004A6D0_hB694(0, 1 << D_800E5638_hB694[i].f6, pan);
                func_8004A5E4_hB694(0, 1 << D_800E5638_hB694[i].f6, vol);
            }
        }
        used |= 1 << D_800E5638_hB694[i].f6;
    }
    if ((used ^ 0xFF0000) != 0) {
        func_8004A26C_hB694(0, used ^ 0xFF0000);
    }
}

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MAT_abd;
typedef struct { s16 vx, vy, vz, pad; } SV_abd;
typedef struct { s16 vx, vy; } DV_abd;
typedef struct { SV_abd v; DV_abd sxy; s32 p; s32 flag; } W_abd;
typedef struct { u8 p[0x3E]; s16 h3E; u8 q[2]; s16 h42; u8 r[2]; s16 h46; u8 s[0x278 - 0x48]; } A_abd;
typedef struct { u8 p[0x34]; MAT_abd m; u8 q[0x74 - 0x54]; A_abd *a; } S_abd;
extern S_abd D_800E2508_abd asm("D_800E2508");
extern s32 D_800A1204;
s32 func_800ABDFC(s32 i, s32 *x, s32 *y, s32 dy) {
    MAT_abd m0;
    MAT_abd m1;
    W_abd w;
    s32 z;
    func_800A735C((u8 *)&m0);
    m0.t[0] = D_800E2508_abd.a[i].h3E;
    m0.t[1] = D_800E2508_abd.a[i].h42 + dy;
    m0.t[2] = D_800E2508_abd.a[i].h46;
    CompMatrix(&D_800E2508_abd.m, &m0, &m1);
    SetRotMatrix(&m1);
    SetTransMatrix(&m1);
    func_800B0FD4((s16 *)&w.v);
    z = RotTransPers(&w.v, &w.sxy, &w.p, &w.flag);
    *y = w.sxy.vy;
    *x = w.sxy.vx;
    return z >> D_800A1204;
}

typedef struct { s16 x, y; } XY_abe;
typedef struct { u32 tag; u32 code[2]; } DO_abe;
extern XY_abe D_800E61F8[];
extern DO_abe D_800E6248[];
extern DO_abe D_800E6290[];
extern s16 D_800E14C0;
extern u8 *D_80086FB4_abe asm("D_80086FB4");
void SetDrawOffset(DO_abe *, XY_abe *);
void func_800ABEF0(void) {
    u8 *ot;
    DO_abe *p, *q;
    D_800E61F8[D_800E3A44].x = D_800E3A44 * D_800E14C0;
    D_800E61F8[D_800E3A44].y = 0;
    SetDrawOffset(&D_800E6248[D_800E3A44], &D_800E61F8[D_800E3A44]);
    SetDrawOffset(&D_800E6290[D_800E3A44], &D_800E61F8[D_800E3A44]);
    p = &D_800E6248[D_800E3A44];
    q = &D_800E6290[D_800E3A44];
    ot = D_80086FB4_abe;
    p->tag = (p->tag & 0xFF000000) | (*(u32 *)(ot + 0x70) & 0xFFFFFF);
    *(u32 *)(ot + 0x70) = (*(u32 *)(ot + 0x70) & 0xFF000000) | ((u32)p & 0xFFFFFF);
    q->tag = (q->tag & 0xFF000000) | (*(u32 *)(ot + 0x4070) & 0xFFFFFF);
    *(u32 *)(ot + 0x4070) = (*(u32 *)(ot + 0x4070) & 0xFF000000) | ((u32)q & 0xFFFFFF);
}

typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x46]; s32 w264; u8 p2[2]; s16 h26A; u8 p3[2]; s16 h26E; u8 p4[0xA]; s16 h27A; u8 p5[8]; s16 h284, h286, h288, h28A; u8 p6[0x408]; s32 w694, w698, w69C, w6A0; u8 p7[0x14]; s16 h6B8, h6BA, h6BC; u8 p8[0xE]; u32 f0 : 1, f1 : 1, f2 : 6, f8 : 1, f9 : 23; } Gs_hC01C;
typedef struct { s16 x, y; } XY_hC01C;
extern Gs_hC01C D_800E3A50_hC01C asm("D_800E3A50");
extern u8 D_800E14E4_hC01C asm("D_800E14E4");
extern s32 D_800E4908_hC01C asm("D_800E4908");
extern s16 *D_800E39E4_hC01C asm("D_800E39E4");
extern s32 D_800E14C8_hC01C asm("D_800E14C8");
extern s32 D_800E14C4_hC01C asm("D_800E14C4");
extern s16 D_800E41D6_hC01C asm("D_800E41D6");
extern u32 D_800E411C_hC01C asm("D_800E411C");
extern XY_hC01C D_800E3A0C_hC01C asm("D_800E3A0C");
extern s16 D_800E3A0E_hC01C asm("D_800E3A0E");
extern s32 func_800ABDFC_hC01C(s32, s32 *, s32 *, s32) asm("func_800ABDFC");
extern s32 rand_hC01C(void) asm("rand");
void func_800AC01C(s32 a0) {
    s32 x, y, px, py, i;

    if (D_800E14E4_hC01C == 0) {
        if (D_800E3A50_hC01C.h27A == 0xFF) {
            if (!D_800E3A50_hC01C.f0) {
                if (!D_800E3A50_hC01C.f1 || a0 == 1) {
                    D_800E4908_hC01C = func_800ABDFC_hC01C(D_800E3A50_hC01C.h21C, &x, &y, D_800E3A50_hC01C.w264);
                    py = 0x78 - y;
                    px = 0xA0 - x;
                } else {
                    py = D_800E39E4_hC01C[1];
                    px = D_800E39E4_hC01C[0];
                }
            } else {
                px = D_800E3A50_hC01C.h26A;
                py = D_800E3A50_hC01C.h26E;
            }
        } else {
            func_800ABDFC_hC01C(D_800E3A50_hC01C.h27A, &x, &y, D_800E3A50_hC01C.w264);
            py = 0x78 - y;
            px = 0xA0 - x;
        }
    } else {
        py = D_800E14C8_hC01C;
        px = D_800E14C4_hC01C;
    }
    if (D_800E3A50_hC01C.h6BC != 0) {
        D_800E3A50_hC01C.h6BC--;
        D_800E3A50_hC01C.w694 += D_800E3A50_hC01C.w69C;
        D_800E3A50_hC01C.w698 += D_800E3A50_hC01C.w6A0;
    } else {
        D_800E3A50_hC01C.w694 = D_800E3A50_hC01C.h6B8 << 16;
        D_800E3A50_hC01C.w698 = D_800E3A50_hC01C.h6BA << 16;
    }
    if (!D_800E3A50_hC01C.f8) {
        if (px > D_800E3A50_hC01C.h284) {
            px = D_800E3A50_hC01C.h284;
        }
        if (px < D_800E3A50_hC01C.h286) {
            px = D_800E3A50_hC01C.h286;
        }
        if (py > D_800E3A50_hC01C.h288) {
            py = D_800E3A50_hC01C.h288;
        }
        if (py < D_800E3A50_hC01C.h28A) {
            py = D_800E3A50_hC01C.h28A;
        }
    }
    if (D_800E41D6_hC01C != 0) {
        for (i = 0; i < 0x40; i++) {
            D_800E39E4_hC01C[1] -= (D_800E39E4_hC01C[1] - py) / 12;
            D_800E39E4_hC01C[0] -= (D_800E39E4_hC01C[0] - px) / 12;
        }
        return;
    }
    if (!((D_800E411C_hC01C >> 9) & 1)) {
        D_800E39E4_hC01C[1] -= (D_800E39E4_hC01C[1] - py) / 12;
        D_800E39E4_hC01C[0] -= (D_800E39E4_hC01C[0] - px) / 12;
    } else {
        D_800E39E4_hC01C[1] = py;
        D_800E39E4_hC01C[0] = px;
    }
    if (D_800E3A50_hC01C.w694 != 0) {
        D_800E3A0C_hC01C.x = ((rand_hC01C() * (D_800E3A50_hC01C.w694 >> 16) + 1) >> 15) - (D_800E3A50_hC01C.w694 >> 16) / 2;
        if (!D_800E3A50_hC01C.f8) {
            if (D_800E39E4_hC01C[0] + D_800E3A0C_hC01C.x > D_800E3A50_hC01C.h284) {
                D_800E39E4_hC01C[0] = D_800E3A50_hC01C.h284;
            }
            if (D_800E39E4_hC01C[0] + D_800E3A0C_hC01C.x < D_800E3A50_hC01C.h286) {
                D_800E39E4_hC01C[0] = D_800E3A50_hC01C.h286;
            }
        }
    } else {
        D_800E3A0C_hC01C.x = 0;
    }
    if (D_800E3A50_hC01C.w698 != 0) {
        D_800E3A0C_hC01C.y = ((rand_hC01C() * (D_800E3A50_hC01C.w698 >> 16) + 1) >> 15) - (D_800E3A50_hC01C.w698 >> 16) / 2;
        if (!D_800E3A50_hC01C.f8) {
            if (D_800E39E4_hC01C[1] + D_800E3A0C_hC01C.y > D_800E3A50_hC01C.h288) {
                D_800E39E4_hC01C[1] = D_800E3A50_hC01C.h288;
            }
            if (D_800E39E4_hC01C[1] + D_800E3A0C_hC01C.y < D_800E3A50_hC01C.h28A) {
                D_800E39E4_hC01C[1] = D_800E3A50_hC01C.h28A;
            }
        }
    } else {
        D_800E3A0E_hC01C = 0;
    }
}

typedef struct { u8 a[0x1C]; u8 b[0x1C]; } P_ac4;
typedef struct { u8 p[0x6C]; P_ac4 *prims; u8 q[0x84 - 0x70]; u16 *rng; u8 r[0x9C - 0x88]; u16 n; } S_ac4;
extern S_ac4 D_800E2508_ac4 asm("D_800E2508");
void func_800AC48C(void) {
    s32 i, j;
    for (i = 0; i < D_800E2508_ac4.n; i++) {
        for (j = D_800E2508_ac4.rng[i]; j < D_800E2508_ac4.rng[i + 1] - 1; j++) {
            CatPrim(D_800E2508_ac4.prims[j].a, D_800E2508_ac4.prims[j + 1].a);
            CatPrim(D_800E2508_ac4.prims[j].b, D_800E2508_ac4.prims[j + 1].b);
        }
    }
}

u16 GetTPage_ac5(s32, s32, s32, s32) asm("GetTPage");
u16 GetClut_ac5(s32, s32) asm("GetClut");
void SetDrawMode_ac5(u8 *, s32, s32, s32, void *) asm("SetDrawMode");
void func_80011474_ac5(u8 *, s32) asm("func_80011474");
void func_800115F4_ac5(u8 *) asm("func_800115F4");
void MargePrim_ac5(u8 *, u8 *) asm("MargePrim");
extern u16 *D_800E6200_ac5 asm("D_800E6200");
extern u16 *D_800E6204_ac5 asm("D_800E6204");
void func_800AC58C(u8 *p, u32 *d, s32 idx) {
    u32 w0;
    u32 w1;
    u32 w2;
    s32 h;
    s32 x;
    s32 y;
    s32 cx;
    s32 cy;
    s32 u;
    s32 v;
    s32 tp;
    s32 abr;
    s32 w;
    s32 st;
    s32 uu;
    w0 = *d++;
    w2 = d[1];
    w1 = d[0];
    h = w2 >> 16;
    x = w0 & 0xFFFF;
    y = w0 >> 16;
    cx = (w1 >> 11) & 0x1F;
    cy = (w1 >> 27) + 0xE0;
    u = w1 & 0x7FF;
    v = ((w1 >> 16) & 0x7FF) + 0x100;
    tp = (w2 >> 13) & 3;
    abr = (w2 >> 11) & 3;
    w = w2 & 0xFF;
    st = (w2 >> 15) & 1;
    if (h < 8) {
        h = 8;
    }
    D_800E6200_ac5[idx] = w;
    D_800E6204_ac5[idx] = h;
    SetDrawMode_ac5(p, 0, 0, GetTPage_ac5(tp, abr, w1 & 0x7C0, 0x100), 0);
    SetDrawMode_ac5(p + 0x1C, 0, 0, GetTPage_ac5(tp, abr, w1 & 0x7C0, 0x100), 0);
    func_800115F4_ac5(p + 0xC);
    func_800115F4_ac5(p + 0x28);
    *(s16 *)(p + 0x14) = x;
    *(s16 *)(p + 0x30) = x;
    *(s16 *)(p + 0x16) = y;
    *(s16 *)(p + 0x32) = y;
    if (!tp) {
        p[0x18] = u << 2;
        p[0x34] = u << 2;
    } else {
        p[0x18] = (u << 1) & 0x7F;
        p[0x34] = (u << 1) & 0x7F;
    }
    p[0x19] = v;
    p[0x35] = v;
    p[0x10] = 0x80;
    p[0x11] = 0x80;
    p[0x12] = 0x80;
    p[0x2C] = 0x80;
    p[0x2D] = 0x80;
    p[0x2E] = 0x80;
    *(u16 *)(p + 0x1A) = GetClut_ac5(cx, cy);
    *(u16 *)(p + 0x36) = GetClut_ac5(cx, cy);
    func_80011474_ac5(p + 0xC, st);
    func_80011474_ac5(p + 0x28, st);
    MargePrim_ac5(p, p + 0xC);
    MargePrim_ac5(p + 0x1C, p + 0x28);
}

typedef struct { s32 w0, w4, w8; } T12_hC794;
typedef struct { u8 p[0x38]; } T38_hC794;
typedef struct { u8 p[0x68]; s32 w68; T38_hC794 *w6C; u8 p1[0xC]; u16 *w7C, *w80, *w84; T12_hC794 *w88, *w8C, *w90, *w94; s32 w98; u16 h9C; } Fd_hC794;
extern void func_800AC794_hC794(s32 *) asm("func_800AC794");
extern Fd_hC794 D_800E2508_hC794 asm("D_800E2508");
extern void *func_8003D8F4_hC794(s32, s32, s32) asm("func_8003D8F4");
extern u16 *D_800E6200_hC794 asm("D_800E6200");
extern u16 *D_800E6204_hC794 asm("D_800E6204");
extern void func_800AC58C_hC794(T38_hC794 *, s32 *, s32) asm("func_800AC58C");
extern void func_8003D504_hC794(void *) asm("func_8003D504");
extern void func_800AC48C_hC794(void) asm("func_800AC48C");
void func_800AC794_hC794(s32 *p) {
    s32 i = 0;

    D_800E2508_hC794.h9C = *p;
    D_800E2508_hC794.w84 = func_8003D8F4_hC794((D_800E2508_hC794.h9C + 1) * 2, 0, 2);
    D_800E2508_hC794.w7C = func_8003D8F4_hC794((D_800E2508_hC794.h9C + 1) * 2, 0, 2);
    D_800E2508_hC794.w80 = func_8003D8F4_hC794((D_800E2508_hC794.h9C + 1) * 2, 0, 2);
    p++;
    for (; i < D_800E2508_hC794.h9C; i++) {
        D_800E2508_hC794.w84[i] = *p++;
    }
    D_800E2508_hC794.w94 = D_800E2508_hC794.w90 = D_800E2508_hC794.w8C = D_800E2508_hC794.w88 = func_8003D8F4_hC794((D_800E2508_hC794.h9C + 1) * 48, 0, 2);
    D_800E2508_hC794.w8C = &D_800E2508_hC794.w88[D_800E2508_hC794.h9C + 1];
    D_800E2508_hC794.w90 = &D_800E2508_hC794.w88[(D_800E2508_hC794.h9C + 1) * 2];
    D_800E2508_hC794.w94 = &D_800E2508_hC794.w88[(D_800E2508_hC794.h9C + 1) * 3];
    D_800E2508_hC794.w68 = (u16)*p++;
    D_800E2508_hC794.w84[D_800E2508_hC794.h9C] = D_800E2508_hC794.w68;
    D_800E2508_hC794.w6C = func_8003D8F4_hC794(D_800E2508_hC794.w68 * 56, 0, 2);
    D_800E6200_hC794 = func_8003D8F4_hC794(D_800E2508_hC794.w68 * 2, 0, 2);
    D_800E6204_hC794 = func_8003D8F4_hC794(D_800E2508_hC794.w68 * 2, 0, 2);
    for (i = 0; i < D_800E2508_hC794.w68; i++) {
        func_800AC58C_hC794(&D_800E2508_hC794.w6C[i], p, i);
        p += 3;
    }
    for (i = 0; i < D_800E2508_hC794.h9C; i++) {
        D_800E2508_hC794.w7C[i] = D_800E6200_hC794[D_800E2508_hC794.w84[i]];
        D_800E2508_hC794.w80[i] = D_800E6204_hC794[D_800E2508_hC794.w84[i]];
    }
    func_8003D504_hC794(D_800E6200_hC794);
    func_8003D504_hC794(D_800E6204_hC794);
    func_800AC48C_hC794();
}

typedef struct { u8 p[0x6C]; s32 a6C; u8 q[0x7C - 0x70]; s32 a7C; s32 a80; s32 a84; s32 a88; } S800E2508;
extern S800E2508 D_800E2508;
void func_800ACA6C(void) {
    func_8003D504(D_800E2508.a84);
    func_8003D504(D_800E2508.a7C);
    func_8003D504(D_800E2508.a80);
    func_8003D504(D_800E2508.a88);
    func_8003D504(D_800E2508.a6C);
}

typedef struct { s16 x, y; } XY_hCACC;
typedef struct { u32 addr : 24, len : 8; u32 w[2]; } Do_hCACC;
typedef struct { u32 addr : 24, len : 8; u32 w[6]; } Dm_hCACC;
typedef struct { u32 addr : 24, len : 8; } Ot_hCACC;
typedef struct { u8 p[0x5C]; u32 w5C, w60; } Gs_hCACC;
typedef struct { u8 p[0x6C]; Dm_hCACC (*w6C_hCACC)[2]; u8 p1[0xC]; u16 *w7C, *w80, *w84; Do_hCACC *w88[2]; Do_hCACC *w90[2]; u16 *w98; u16 h9C; s16 h9E; } Es_hCACC;
extern void func_800ACACC_hCACC(Ot_hCACC *) asm("func_800ACACC");
extern Gs_hCACC D_800E3A50_hCACC asm("D_800E3A50");
extern Es_hCACC D_800E2508_hCACC asm("D_800E2508");
extern XY_hCACC *D_800E39E4_hCACC asm("D_800E39E4");
extern XY_hCACC *D_800E55C8_hCACC asm("D_800E55C8");
extern s32 D_800E3A44_hCACC asm("D_800E3A44");
extern s16 D_800E14C0_hCACC asm("D_800E14C0");
extern XY_hCACC D_800E3A0C_hCACC asm("D_800E3A0C");
extern XY_hCACC D_800E6208_hCACC[] asm("D_800E6208");
extern XY_hCACC D_800E6210_hCACC[] asm("D_800E6210");
extern void SetDrawOffset_hCACC(Do_hCACC *, XY_hCACC *) asm("SetDrawOffset");
void func_800ACACC_hCACC(Ot_hCACC *ot) {
    u8 fl[0x40];
    s32 i;
    u32 a, b;

    a = D_800E3A50_hCACC.w5C;
    b = D_800E3A50_hCACC.w60;
    for (i = 0; i < 0x20; i++) {
        fl[i] = a & 1;
        a >>= 1;
        fl[i + 0x20] = b & 1;
        b >>= 1;
    }
    for (i = 0; i < D_800E2508_hCACC.h9E; i++) {
        D_800E39E4_hCACC[i].x = D_800E55C8_hCACC[i].x + (D_800E39E4_hCACC->x << 12) / D_800E2508_hCACC.w98[i];
        D_800E39E4_hCACC[i].y = D_800E55C8_hCACC[i].y + (D_800E39E4_hCACC->y << 12) / D_800E2508_hCACC.w98[i];
    }
    for (i = 0; i < D_800E2508_hCACC.h9C; i++) {
        D_800E6208_hCACC[D_800E3A44_hCACC].x = D_800E39E4_hCACC->x + D_800E3A44_hCACC * D_800E14C0_hCACC + D_800E3A0C_hCACC.x;
        D_800E6208_hCACC[D_800E3A44_hCACC].y = D_800E39E4_hCACC->y + D_800E3A0C_hCACC.y;
        SetDrawOffset_hCACC(&D_800E2508_hCACC.w90[D_800E3A44_hCACC][i], &D_800E6208_hCACC[D_800E3A44_hCACC]);
        D_800E2508_hCACC.w90[D_800E3A44_hCACC][i].addr = ot[D_800E2508_hCACC.w80[i] - 2].addr;
        ot[D_800E2508_hCACC.w80[i] - 2].addr = (u32)&D_800E2508_hCACC.w90[D_800E3A44_hCACC][i];
        if (fl[D_800E2508_hCACC.w7C[i]] == 0) {
            D_800E2508_hCACC.w6C_hCACC[D_800E2508_hCACC.w84[i + 1] - 1][D_800E3A44_hCACC].addr = ot[D_800E2508_hCACC.w80[i]].addr;
            ot[D_800E2508_hCACC.w80[i]].addr = (u32)&D_800E2508_hCACC.w6C_hCACC[D_800E2508_hCACC.w84[i]][D_800E3A44_hCACC];
        }
    }
    for (i = 0; i < D_800E2508_hCACC.h9C; i++) {
        D_800E6210_hCACC[D_800E3A44_hCACC].x = D_800E39E4_hCACC[D_800E2508_hCACC.w7C[i]].x + D_800E3A44_hCACC * D_800E14C0_hCACC + D_800E3A0C_hCACC.x;
        D_800E6210_hCACC[D_800E3A44_hCACC].y = D_800E39E4_hCACC[D_800E2508_hCACC.w7C[i]].y + D_800E3A0C_hCACC.y;
        SetDrawOffset_hCACC(&D_800E2508_hCACC.w88[D_800E3A44_hCACC][i], &D_800E6210_hCACC[D_800E3A44_hCACC]);
        D_800E2508_hCACC.w88[D_800E3A44_hCACC][i].addr = ot[D_800E2508_hCACC.w80[i]].addr;
        ot[D_800E2508_hCACC.w80[i]].addr = (u32)&D_800E2508_hCACC.w88[D_800E3A44_hCACC][i];
    }
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } Tl_hCF60;
typedef struct { Tl_hCF60 t[2]; s32 w20, w24, w28; u8 p[0xC]; s16 h38, h3A; s32 w3C; u8 p1[0x18]; } Fd_hCF60;
typedef struct { u8 p[0x184]; Fd_hCF60 f[4]; u8 p1[0x18]; s16 h2FC; } Sc_hCF60;
extern Sc_hCF60 D_800E3A50_hCF60 asm("D_800E3A50");
extern u16 D_800E14C0_hCF60 asm("D_800E14C0");
extern void func_80011694_hCF60(Tl_hCF60 *) asm("func_80011694");
extern void func_80011474_hCF60(Tl_hCF60 *, s32) asm("func_80011474");
/* Set up fade layer i: a black screen-sized tile per buffer. */
void func_800ACF60(s32 i) {
    Tl_hCF60 *t = &D_800E3A50_hCF60.f[i].t[0];

    func_80011694_hCF60(t);
    t->r = 0;
    t->g = 0;
    t->b = 0;
    func_80011474_hCF60(t, 1);
    D_800E3A50_hCF60.f[i].t[0].y = 0;
    D_800E3A50_hCF60.f[i].t[0].x = 0;
    D_800E3A50_hCF60.f[i].t[0].w = D_800E14C0_hCF60;
    D_800E3A50_hCF60.f[i].t[0].h = 0xE0;
    *(Tl_hCF60 *)((s32)&D_800E3A50_hCF60.f[0].t[1] + i * sizeof(Fd_hCF60)) = *t;
    D_800E3A50_hCF60.f[i].h38 = 2;
    D_800E3A50_hCF60.f[i].w3C = 0;
    D_800E3A50_hCF60.f[i].h3A = 0;
    D_800E3A50_hCF60.f[i].w28 = 0;
    D_800E3A50_hCF60.f[i].w24 = 0;
    D_800E3A50_hCF60.f[i].w20 = 0;
    D_800E3A50_hCF60.h2FC = 1;
}

typedef struct { u32 tag; u32 code[2]; } DM_ad0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 w, h; } T_ad0;
typedef struct { DM_ad0 dm[2]; T_ad0 t[2]; s32 r; s32 g; s32 b; u8 p1[0x50 - 0x44]; s16 abr; s16 on; u8 p2[4]; } E_ad0;
typedef struct { u8 p[0x16C]; E_ad0 e[2]; } C_ad0;
typedef struct { s16 x, y, w, h; } R_ad0;
extern C_ad0 D_800E3A50_ad0 asm("D_800E3A50");
u16 GetTPage_ad0(s32, s32, s32, s32) asm("GetTPage");
extern E_ad0 D_800E3BBC_ad0[] asm("D_800E3BBC");
extern R_ad0 D_800E6218_ad0[][2] asm("D_800E6218");
extern u8 *D_80086FB4_ad0 asm("D_80086FB4");
typedef struct { unsigned addr : 24; unsigned len : 8; } PT_ad0;
#define setaddr_ad0(p, a) (((PT_ad0 *)(p))->addr = (u32)(a))
#define getaddr_ad0(p) (u32)(((PT_ad0 *)(p))->addr)
#define addPrim_ad0(ot, p) setaddr_ad0(p, getaddr_ad0(ot)), setaddr_ad0(ot, p)
#define setRECT_ad0(r, _x, _y, _w, _h) (r)->x = (_x), (r)->y = (_y), (r)->w = (_w), (r)->h = (_h)
#define setRGB0_ad0(p, _r, _g, _b) (p)->r0 = _r, (p)->g0 = _g, (p)->b0 = _b
void func_800AD03C(void) {
    s32 i;
    u8 *ot;
    T_ad0 *t;
    DM_ad0 *d;
    for (i = 0; i < 2; i++) {
        if (D_800E3A50_ad0.e[i].on != 0) {
            D_800E6218_ad0[D_800E3A44][i].y = 0;
            D_800E6218_ad0[D_800E3A44][i].x = 0;
            D_800E6218_ad0[D_800E3A44][i].w = 0xFF;
            D_800E6218_ad0[D_800E3A44][i].h = 0xFF;
            SetDrawMode(&D_800E3A50_ad0.e[i].dm[D_800E3A44], 0, 0, GetTPage_ad0(0, D_800E3A50_ad0.e[i].abr, 0, 0), &D_800E6218_ad0[D_800E3A44][i]);
            setRGB0_ad0(&D_800E3A50_ad0.e[i].t[D_800E3A44], D_800E3A50_ad0.e[i].r >> 16, D_800E3A50_ad0.e[i].g >> 16, D_800E3A50_ad0.e[i].b >> 16);
            if (i == 0) {

                addPrim_ad0(D_80086FB4_ad0 + 0x4070, &D_800E3A50_ad0.e[0].t[D_800E3A44]);
                addPrim_ad0(D_80086FB4_ad0 + 0x4070, &D_800E3A50_ad0.e[0].dm[D_800E3A44]);
            } else {

                addPrim_ad0(D_80086FB4_ad0 + 0x70, &D_800E3A50_ad0.e[1].t[D_800E3A44]);
                addPrim_ad0(D_80086FB4_ad0 + 0x70, &D_800E3A50_ad0.e[1].dm[D_800E3A44]);
            }
        }
    }
}

typedef struct { u8 t[0x20]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s16 h38; s16 h3A; s32 f3C; u8 q[0x58 - 0x40]; } R_ad2;
typedef struct { u8 p[0x184]; R_ad2 r[4]; } S_ad2;
extern S_ad2 D_800E3A50_ad2 asm("D_800E3A50");
extern u8 D_8006B3F4;
void func_80317904(s32, s32, s32, s32, s32);
void func_800AD2C0(s32 i, s32 n, s32 x, s32 y, s32 z, s32 e) {
    s32 vx, vy, vz;
    if (D_8006B3F4) {
        func_80317904(x, y, z, e, n);
    }
    if (n == 0) {
        n = 1;
    }
    vx = ((x << 16) - D_800E3A50_ad2.r[i].f20) / n;
    vy = ((y << 16) - D_800E3A50_ad2.r[i].f24) / n;
    vz = ((z << 16) - D_800E3A50_ad2.r[i].f28) / n;
    D_800E3A50_ad2.r[i].h38 = e;
    D_800E3A50_ad2.r[i].f3C = n;
    D_800E3A50_ad2.r[i].h3A = 1;
    D_800E3A50_ad2.r[i].f2C = vx;
    D_800E3A50_ad2.r[i].f30 = vy;
    D_800E3A50_ad2.r[i].f34 = vz;
}

void func_800AD3C0(s32 arg0) {
    if (D_800E3A50_h.h != 0) {
        D_800E3A50_h.a = D_800E3A50_h.b = D_800E3A50_h.c = 0xFF0000;
        D_800E3A50_h.h = 0;
        func_800AD2C0(0, arg0, 0, 0, 0, 2);
    }
}

void func_800AD420(s32 arg0) {
    if (D_800E3A50_h.h != 1) {
        D_800E3A50_h.h = 1;
        D_800E3A50_h.a = D_800E3A50_h.b = D_800E3A50_h.c = 0;
        func_800AD2C0(0, arg0, 0xFF, 0xFF, 0xFF, 2);
    }
}

void func_800AD480(s32 arg0) {
    if (D_800E3A50_h.h != 0) {
        D_800E3A50_h.a = D_800E3A50_h.b = D_800E3A50_h.c = 0xFF0000;
        D_800E3A50_h.h = 0;
        func_800AD2C0(0, arg0, 0, 0, 0, 1);
    }
}

void func_800AD4E0(s32 arg0) {
    if (D_800E3A50_h.h != 1) {
        D_800E3A50_h.h = 1;
        D_800E3A50_h.a = D_800E3A50_h.b = D_800E3A50_h.c = 0;
        func_800AD2C0(0, arg0, 0xFF, 0xFF, 0xFF, 1);
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_ad5;
typedef struct {
    u32 tag; u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} FT4_ad5;
typedef struct { SV_ad5 v[4]; FT4_ad5 prim[2]; } S_ad5;
void func_80011574(FT4_ad5 *);
void func_80011474(FT4_ad5 *, s32);
u16 GetTPage(s32, s32, s32, s32);
u16 GetClut(s32, s32);
void func_800AD53C(S_ad5 *s) {
    FT4_ad5 *p = &s->prim[0];
    FT4_ad5 *q = &s->prim[1];
    func_80011574(p);
    s->v[3].vx = -0x200;
    s->v[3].vy = 0;
    s->v[3].vz = -0x200;
    s->v[2].vx = 0x200;
    s->v[2].vy = 0;
    s->v[2].vz = -0x200;
    s->v[1].vx = -0x200;
    s->v[1].vy = 0;
    s->v[1].vz = 0x200;
    s->v[0].vx = 0x200;
    s->v[0].vy = 0;
    s->v[0].vz = 0x200;
    p->r0 = 0x40;
    p->g0 = 0x40;
    p->b0 = 0x40;
    p->tpage = GetTPage(0, 2, 0x200, 0xE0);
    p->clut = GetClut(0, 0xFB);
    func_80011474(p, 1);
    p->u0 = 0;
    p->v0 = 0xE0;
    p->u1 = 0x1E;
    p->v1 = 0xE0;
    p->u2 = 0;
    p->v2 = 0xFE;
    p->u3 = 0x1E;
    p->v3 = 0xFE;
    *q = *p;
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft_hD664;
typedef struct { s16 x, y, w, h; } Rc_hD664;
typedef struct { u32 w[6]; } Dm_hD664;
typedef struct { u8 p[0x10]; s16 h10; u8 p1[4]; s16 h16; u8 p2[0x34]; Dm_hD664 *w4C, *w50; Ft_hD664 *w54, *w58; } Gs_hD664;
extern void func_800AD664_hD664(s32) asm("func_800AD664");
extern Gs_hD664 D_800E3A50_hD664 asm("D_800E3A50");
extern u8 D_800E3A18_hD664 asm("D_800E3A18");
extern s32 func_8003D8F4_hD664(s32, s32, s32) asm("func_8003D8F4");
extern void func_80011574_hD664(Ft_hD664 *) asm("func_80011574");
extern void func_80011474_hD664(Ft_hD664 *, s32) asm("func_80011474");
extern u16 GetTPage_hD664(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMove_hD664(Dm_hD664 *, Rc_hD664 *, s32, s32) asm("SetDrawMove");
extern u16 D_800E1514_hD664[] asm("D_800E1514");
extern s32 func_800B5C1C_hD664(s32) asm("func_800B5C1C");
extern void func_800ADD68_hD664(s32, s32, s32, s32, s32, s32, s32) asm("func_800ADD68");
extern void func_800ADB44_hD664(void) asm("func_800ADB44");
extern s16 D_800E3A66_hD664 asm("D_800E3A66");
extern s16 D_800E3A62_hD664 asm("D_800E3A62");
void func_800AD664_hD664(s32 a) {
    Rc_hD664 r;
    s32 i, j;
    Ft_hD664 *p, *q;
    s32 t0, t1, t2, t3, t4, t5, u, v, w, yb, ya;

    D_800E3A50_hD664.h10 = 1;
    if (D_800E3A18_hD664 == 0) {
        D_800E3A50_hD664.w4C = (Dm_hD664 *)func_8003D8F4_hD664(0x180, 0, 2);
        D_800E3A50_hD664.w50 = (Dm_hD664 *)func_8003D8F4_hD664(0x180, 0, 2);
        D_800E3A50_hD664.w54 = (Ft_hD664 *)func_8003D8F4_hD664(0x3840, 0, 2);
        D_800E3A50_hD664.w58 = (Ft_hD664 *)func_8003D8F4_hD664(0x3840, 0, 2);
        D_800E3A50_hD664.h16 = 7;
        D_800E3A18_hD664 = 1;
        for (j = 0, yb = -0x450, ya = -0x460; j < 17; j++) {
            for (i = 0; i < 20; i++) {
                p = &D_800E3A50_hD664.w54[i + j * 20];
                q = &D_800E3A50_hD664.w58[i + j * 20];
                func_80011574_hD664(p);
                func_80011474_hD664(p, 0);
                p->r = 0x80;
                p->g = 0x80;
                p->b = 0x80;
                p->x0 = i * 16;
                p->y0 = j * 16;
                p->x1 = i * 16 + 16;
                p->y1 = j * 16;
                p->x2 = i * 16;
                p->y2 = j * 16 + 16;
                p->x3 = i * 16 + 16;
                p->y3 = j * 16 + 16;
                if (j >= 14) {
                    u = (i * 16) & 0x3F;
                    v = (i >> 2) * 16 + ya;
                    w = (i >> 2) * 16 + yb;
                    p->u0 = u;
                    p->v0 = v;
                    p->u1 = u + 16;
                    p->v1 = v;
                    p->u2 = u;
                    p->v2 = w;
                    p->u3 = u + 16;
                    p->v3 = w;
                    p->tpage = GetTPage_hD664(2, 0, 0x340, 0);
                    *q = *p;
                } else {
                    p->u0 = (i * 16) & 0x3F;
                    p->v0 = j * 16;
                    p->u1 = ((i * 16) & 0x3F) + 16;
                    p->v1 = j * 16;
                    p->u2 = (i * 16) & 0x3F;
                    p->v2 = j * 16 + 16;
                    p->u3 = ((i * 16) & 0x3F) + 16;
                    p->v3 = j * 16 + 16;
                    p->tpage = GetTPage_hD664(2, 0, (i * 16) & 0xFFC0, 0);
                    *q = *p;
                    q->tpage = GetTPage_hD664(2, 0, ((i * 16) & 0xFFC0) + 0x140, 0);
                }
            }
            yb += 80;
            ya += 80;
        }
        r.x = 0;
        r.y = 0x20;
        r.w = 0x140;
        r.h = 0xC0;
        SetDrawMove_hD664(&D_800E3A50_hD664.w4C[0], &r, 0, 0);
        r.x = 0x140;
        r.y = 0x20;
        r.w = 0x140;
        r.h = 0xC0;
        SetDrawMove_hD664(&D_800E3A50_hD664.w50[0], &r, 0x140, 0);
        r.w = 0x40;
        r.h = 0x10;
        for (j = 0; j < 15; j++) {
            r.x = D_800E1514_hD664[j * 2];
            r.y = D_800E1514_hD664[j * 2 + 1];
            SetDrawMove_hD664(&D_800E3A50_hD664.w4C[j + 1], &r, 0x340, j * 16);
            r.x = D_800E1514_hD664[j * 2] + 0x140;
            SetDrawMove_hD664(&D_800E3A50_hD664.w50[j + 1], &r, 0x340, j * 16);
        }
    }
    if (a == 0) {
        t0 = func_800B5C1C_hD664(1);
        t1 = func_800B5C1C_hD664(3);
        t2 = func_800B5C1C_hD664(5);
        t3 = func_800B5C1C_hD664(7);
        t4 = func_800B5C1C_hD664(9);
        t5 = func_800B5C1C_hD664(11);
        func_800ADD68_hD664(t0, t1, t2, t3, t4, t5, func_800B5C1C_hD664(13));
        D_800E3A66_hD664 = func_800B5C1C_hD664(15);
    } else if (a == 0xFF) {
        func_800ADD68_hD664(4, 4, 0x139, 0x100, 0x70, 0x82, 0x10);
        func_800ADB44_hD664();
    }
    D_800E3A62_hD664 = 0;
}

typedef struct { s16 x, y, w, h; } RECT_adb;
typedef struct { u8 a[0x1C]; u8 b[0x1C]; } P_adb;
typedef struct { u8 p[0x68]; s32 n; P_adb *prims; } S_adb;
extern S_adb D_800E2508_adb asm("D_800E2508");
typedef struct { u8 p[0x6CC]; u32 f; } S3_adb;
extern S3_adb D_800E3A50_adb asm("D_800E3A50");
void func_800ADB44(void) {
    RECT_adb r;
    s32 i;
    u8 *buf = func_8003D8F4(0x1800, 0, 2);
    r.x = 0;
    r.y = 0xF0;
    r.w = 0x100;
    r.h = 0xC;
    StoreImage(&r, buf);
    DrawSync(0);
    func_800A544C((u32 *)buf, 0x100);
    LoadImage(&r, buf);
    DrawSync(0);
    D_800E3A50_adb.f |= 0x20;
    for (i = 0; i < D_800E2508_adb.n; i++) {
        func_80011474(&D_800E2508_adb.prims[i].a[0xC], 1);
        func_80011474(&D_800E2508_adb.prims[i].b[0xC], 1);
    }
    func_8003D504((s32)buf);
}

typedef struct { s16 x, y, w, h; } RECT_adc;
typedef struct { u8 a[0x1C]; u8 b[0x1C]; } P_adc;
typedef struct { u8 p[0x68]; s32 n; P_adc *prims; } S_adc;
extern S_adc D_800E2508_adc asm("D_800E2508");
typedef struct { u8 p[0x6CC]; u32 f; } S3_adc;
extern S3_adc D_800E3A50_adc asm("D_800E3A50");
void func_800ADC54(void) {
    RECT_adc r;
    s32 i;
    u8 *buf = func_8003D8F4(0x1800, 0, 2);
    r.x = 0;
    r.y = 0xF0;
    r.w = 0x100;
    r.h = 0xC;
    StoreImage(&r, buf);
    DrawSync(0);
    func_800A5490((u32 *)buf, 0x100);
    LoadImage(&r, buf);
    DrawSync(0);
    D_800E3A50_adc.f &= ~0x20;
    for (i = 0; i < D_800E2508_adc.n; i++) {
        func_80011474(&D_800E2508_adc.prims[i].a[0xC], 0);
        func_80011474(&D_800E2508_adc.prims[i].b[0xC], 0);
    }
    func_8003D504((s32)buf);
}

typedef struct { u8 p[0x14]; s16 h14; u8 q[2]; s32 f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44; } S_add;
extern S_add D_800E3A50_add asm("D_800E3A50");
void func_800ADD68(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 n) {
    s32 t0, t1, t2, t3, t4, t5;
    if (n == 0) n = 1;
    t0 = ((a0 << 16) - D_800E3A50_add.f18) / n;
    t1 = ((a1 << 16) - D_800E3A50_add.f1C) / n;
    t2 = ((a2 << 16) - D_800E3A50_add.f20) / n;
    t3 = ((a3 << 16) - D_800E3A50_add.f24) / n;
    t4 = ((a4 << 16) - D_800E3A50_add.f28) / n;
    t5 = ((a5 << 16) - D_800E3A50_add.f2C) / n;
    D_800E3A50_add.h14 = n;
    D_800E3A50_add.f30 = t0;
    D_800E3A50_add.f34 = t1;
    D_800E3A50_add.f38 = t2;
    D_800E3A50_add.f3C = t3;
    D_800E3A50_add.f40 = t4;
    D_800E3A50_add.f44 = t5;
}

typedef struct { unsigned addr : 24; unsigned len : 8; } Tg_hDE24;
typedef struct { Tg_hDE24 t; u32 w[2]; } Dr_hDE24;
typedef struct { Tg_hDE24 t; u32 rgb; s16 x0, y0, x1p, u1p; s16 a, b; s16 x1, y1; s16 c, d; s16 x2, y2; s16 e, f; } Pq_hDE24;
typedef struct { Tg_hDE24 t; u32 rgb; s16 x0, y0; u16 u0, v0; s16 x1, y1; u16 u1, v1; s16 x2, y2; u16 u2, v2; s16 x3, y3; u16 u3, v3; } Ft_hDE24;
typedef struct { Tg_hDE24 t; u32 w[5]; } P18_hDE24;
typedef struct { u8 p[0x10]; s16 h10, h12, h14, h16; s32 v[6]; s32 d[6]; u16 h48, h4A; P18_hDE24 *w4C[2]; Ft_hDE24 *w54[2]; } S_hDE24;
#define SA_hDE24(p, v) (((Tg_hDE24 *)(p))->addr = (u32)(v))
#define GA_hDE24(p) (((Tg_hDE24 *)(p))->addr)
#define ADD_hDE24(ot, p) SA_hDE24(p, GA_hDE24(ot)), SA_hDE24(ot, p)
extern s32 func_80025114_hDE24(s32) asm("func_80025114");
extern void SetDrawOffset_hDE24(Dr_hDE24 *, s16 *) asm("SetDrawOffset");
extern S_hDE24 D_800E3A50_hDE24 asm("D_800E3A50");
extern s32 D_800E3A44_hDE24 asm("D_800E3A44");
extern s16 D_800E14C0_hDE24 asm("D_800E14C0");
extern s16 *D_800E39E4_hDE24 asm("D_800E39E4");
extern Dr_hDE24 D_800E6278_hDE24[] asm("D_800E6278");
extern Dr_hDE24 D_800E6260_hDE24[] asm("D_800E6260");
extern s16 D_800E6238_hDE24[][2] asm("D_800E6238");
extern s16 D_800E6240_hDE24[][2] asm("D_800E6240");
extern s16 D_1F800010_hDE24 asm("D_1F800010");
void func_800ADE24(u32 *ot) {
    s32 ax, ay, dx, dy;
    s32 pri, i, j, a, b, x, y;
    Ft_hDE24 *p;

    if (D_800E3A50_hDE24.h10 == 0) {
        return;
    }
    pri = D_800E3A50_hDE24.h16;
    if (pri < 7) {
        pri = 7;
    }
    D_800E6238_hDE24[D_800E3A44_hDE24][0] = D_800E39E4_hDE24[0] + D_800E3A44_hDE24 * D_800E14C0_hDE24;
    D_800E6238_hDE24[D_800E3A44_hDE24][1] = D_800E39E4_hDE24[1];
    SetDrawOffset_hDE24(&D_800E6278_hDE24[D_800E3A44_hDE24], D_800E6238_hDE24[D_800E3A44_hDE24]);
    ADD_hDE24(&ot[pri], &D_800E6278_hDE24[D_800E3A44_hDE24]);
    for (i = 0; i < D_1F800010_hDE24; i++) {
        if (D_800E3A50_hDE24.h12 == 0) {
            if (D_800E3A50_hDE24.h14 > 0) {
            step:
                D_800E3A50_hDE24.v[0] += D_800E3A50_hDE24.d[0];
                D_800E3A50_hDE24.v[1] += D_800E3A50_hDE24.d[1];
                D_800E3A50_hDE24.v[2] += D_800E3A50_hDE24.d[2];
                D_800E3A50_hDE24.v[3] += D_800E3A50_hDE24.d[3];
                D_800E3A50_hDE24.v[4] += D_800E3A50_hDE24.d[4];
                D_800E3A50_hDE24.v[5] += D_800E3A50_hDE24.d[5];
                D_800E3A50_hDE24.h14--;
            }
        } else {
            if (D_800E3A50_hDE24.h14 > 0) {
                goto step;
            }
            D_800E3A50_hDE24.v[5] = 0;
            D_800E3A50_hDE24.v[4] = 0;
            D_800E3A50_hDE24.v[3] = 0;
            D_800E3A50_hDE24.v[2] = 0;
            D_800E3A50_hDE24.v[1] = 0;
            D_800E3A50_hDE24.v[0] = 0;
            D_800E3A50_hDE24.h10 = 0;
        }
        D_800E3A50_hDE24.h48 += D_800E3A50_hDE24.v[4] >> 16;
        D_800E3A50_hDE24.h4A += D_800E3A50_hDE24.v[5] >> 16;
    }
    ax = D_800E3A50_hDE24.v[0] >> 16;
    ay = D_800E3A50_hDE24.v[1] >> 16;
    dy = D_800E3A50_hDE24.v[3] >> 16;
    dx = D_800E3A50_hDE24.v[2] >> 16;
    b = (s16)D_800E3A50_hDE24.h4A + dy * 11;
    for (i = 14; i < 17; i++) {
        y = (func_80025114_hDE24(b) * ay) >> 12;
        b += dy;
        a = (s16)D_800E3A50_hDE24.h48;
        for (j = 0; j < 20; j++) {
            x = (func_80025114_hDE24(a) * ax) >> 12;
            a += dx;
            p = &D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j];
            if (j != 0) {
                p->x0 = p->x2 = (p - 1)->x1 = (p - 1)->x3 = j * 16 + x;
                if (j == 19) {
                    D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x1 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x3 = 0x141;
                }
            } else {
                D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x0 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x2 = 0;
            }
            D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y0 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y1 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j - 20].y2 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j - 20].y3 = i * 16 + y - 0x30;
            if (i == 16) {
                D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y2 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y3 = 0xE0;
            }
            ADD_hDE24(&ot[pri], p);
        }
    }
    ADD_hDE24(&ot[pri], D_800E3A50_hDE24.w4C[D_800E3A44_hDE24]);
    b = (s16)D_800E3A50_hDE24.h4A;
    for (i = 0; i < 14; i++) {
        y = (func_80025114_hDE24(b) * ay) >> 12;
        b += dy;
        a = (s16)D_800E3A50_hDE24.h48;
        for (j = 0; j < 20; j++) {
            x = (func_80025114_hDE24(a) * ax) >> 12;
            a += dx;
            p = &D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j];
            if (i != 0) {
                if (i == 13) {
                    D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j - 20].y2 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j - 20].y3 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y0 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y1 = y + 0xF0;
                    y = (func_80025114_hDE24(b) * ay) >> 12;
                    D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y2 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].y3 = y + 0xF0;
                } else {
                    p->y0 = p->y1 = (p - 20)->y2 = (p - 20)->y3 = i * 16 + 0x20 + y;
                }
            } else {
                D_800E3A50_hDE24.w54[D_800E3A44_hDE24][j].y0 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][j].y1 = 0x20;
            }
            if (j != 0) {
                D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x0 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x2 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j - 1].x1 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j - 1].x3 = j * 16 + x;
                if (j == 19) {
                    D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x1 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x3 = 0x141;
                }
            } else {
                D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x0 = D_800E3A50_hDE24.w54[D_800E3A44_hDE24][i * 20 + j].x2 = 0;
            }
            ADD_hDE24(&ot[pri], p);
        }
    }
    for (i = 0; i < 15; i++) {
        ADD_hDE24(&ot[pri], &D_800E3A50_hDE24.w4C[D_800E3A44_hDE24][i + 1]);
    }
    D_800E6240_hDE24[D_800E3A44_hDE24][0] = D_800E3A44_hDE24 * D_800E14C0_hDE24;
    D_800E6240_hDE24[D_800E3A44_hDE24][1] = 0;
    SetDrawOffset_hDE24(&D_800E6260_hDE24[D_800E3A44_hDE24], D_800E6240_hDE24[D_800E3A44_hDE24]);
    ADD_hDE24(&ot[pri], &D_800E6260_hDE24[D_800E3A44_hDE24]);
}

typedef struct { u8 p[0x10]; s16 h10; u8 q[0x4C - 0x12]; s32 a; s32 b; s32 c; s32 d; } S800E3A50_4C;
extern S800E3A50_4C D_800E3A50_4C asm("D_800E3A50");
extern u8 D_800E3A18;
void func_800AE748(void) {
    D_800E3A50_4C.h10 = 0;
    if (D_800E3A18 != 0) {
        func_8003D504(D_800E3A50_4C.a);
        func_8003D504(D_800E3A50_4C.b);
        func_8003D504(D_800E3A50_4C.c);
        func_8003D504(D_800E3A50_4C.d);
        D_800E3A18 = 0;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_ae7;
typedef struct { s32 vx, vy, vz, pad; } V_ae7;
void func_800AE7B8(SV_ae7 *o, SV_ae7 *a, SV_ae7 *b, SV_ae7 *p, V_ae7 *n) {
    V_ae7 na;
    V_ae7 nb;
    V_ae7 d;
    d.vx = a->vx - o->vx;
    d.vy = a->vy - o->vy;
    d.vz = a->vz - o->vz;
    VectorNormal(&d, &na);
    d.vx = b->vx - o->vx;
    d.vy = b->vy - o->vy;
    d.vz = b->vz - o->vz;
    VectorNormal(&d, &nb);
    OuterProduct12(&na, &nb, n);
    if (n->vy == 0) {
        p->vy = 0;
        return;
    }
    p->vy = o->vy + (-(n->vx * (p->vx - o->vx)) - n->vz * (p->vz - o->vz)) / n->vy;
}

typedef struct { s16 x, y, z, w; } SV_hE8FC;
typedef struct { s16 a, b, c, r[4]; } Tr_hE8FC;
typedef struct { u8 p[0x58]; SV_hE8FC *v; Tr_hE8FC *t; } W_hE8FC;
extern W_hE8FC D_800E2508_hE8FC asm("D_800E2508");
/* Centre of a triangle, 16.16. */
void func_800AE8FC(s32 n, s32 *out) {
    W_hE8FC *w = &D_800E2508_hE8FC;
    Tr_hE8FC *t = (Tr_hE8FC *)(n * 14 + (s32)w->t);
    SV_hE8FC *v = w->v;

    out[0] = ((v[t->a].x + v[t->b].x + v[t->c].x) / 3) << 16;
    out[1] = ((v[t->a].y + v[t->b].y + v[t->c].y) / 3) << 16;
    out[2] = ((v[t->a].z + v[t->b].z + v[t->c].z) / 3) << 16;
}

#define gte_ldsxy3_hEA18(r0, r1, r2) __asm__ volatile ("mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_nclip_hEA18() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hEA18(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hEA18;
typedef struct { s32 x, y, z, w; } Vc_hEA18;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hEA18;
typedef struct { u8 r, g, b, c; } Col_hEA18;
typedef struct { s16 a, b, c, p[4]; } T_hEA18;
typedef struct { s32 i; Vc_hEA18 v; Sv_hEA18 s; } H_hEA18;
typedef struct { u8 p[0x58]; Sv_hEA18 *v; T_hEA18 *t; s32 n; } G_hEA18;
extern G_hEA18 D_800E2508_hEA18 asm("D_800E2508");
extern H_hEA18 D_800E62A8_hEA18[8] asm("D_800E62A8");
extern H_hEA18 *D_800E63A8_hEA18[8] asm("D_800E63A8");
extern void func_800AE7B8_hEA18(Sv_hEA18 *, Sv_hEA18 *, Sv_hEA18 *, Sv_hEA18 *, Vc_hEA18 *) asm("func_800AE7B8");
extern void func_800B0FD4_hEA18(Sv_hEA18 *) asm("func_800B0FD4");
extern void func_800B0FE4_hEA18(Vc_hEA18 *) asm("func_800B0FE4");
extern s32 func_800AEA18_hEA18(s32, s32, Sv_hEA18 *, Vc_hEA18 *, s32, s32) asm("func_800AEA18");
s32 func_800AEA18_hEA18(s32 x, s32 z, Sv_hEA18 *os, Vc_hEA18 *ov, s32 k, s32 md) {
    s32 un[12]; /* FAKE: unused, only sizes the stack frame */
    Sv_hEA18 a, b, c;
    s32 f0, f1, f2;
    T_hEA18 *t = D_800E2508_hEA18.t;
    Sv_hEA18 *v = D_800E2508_hEA18.v;
    s32 n = 0;
    s32 i, j, p0, p1, p2;
    s32 p = (x << 16) + z;
    s32 kk;
    H_hEA18 *h, *g, **q;
    Sv_hEA18 *ps;

    for (i = 0; i < D_800E2508_hEA18.n; i++) {
        p0 = (v[t[i].a].x << 16) + v[t[i].a].z;
        p1 = (v[t[i].b].x << 16) + v[t[i].b].z;
        p2 = (v[t[i].c].x << 16) + v[t[i].c].z;
        gte_ldsxy3_hEA18(p0, p1, p);
        gte_nclip_hEA18();
        gte_stopz_hEA18(&f0);
        if (f0 < 0) continue;
        gte_ldsxy3_hEA18(p1, p2, p);
        gte_nclip_hEA18();
        gte_stopz_hEA18(&f1);
        if (f1 < 0) continue;
        gte_ldsxy3_hEA18(p2, p0, p);
        gte_nclip_hEA18();
        gte_stopz_hEA18(&f2);
        if (f2 < 0) continue;
        a.x = v[t[i].a].x;
        a.y = v[t[i].a].y;
        a.z = v[t[i].a].z;
        b.x = v[t[i].b].x;
        b.y = v[t[i].b].y;
        b.z = v[t[i].b].z;
        c.x = v[t[i].c].x;
        c.y = v[t[i].c].y;
        c.z = v[t[i].c].z;
        ps = &D_800E62A8_hEA18[n].s;
        ps->x = x;
        ps->y = 0;
        ps->z = z;
        func_800AE7B8_hEA18(&a, &b, &c, ps, &D_800E62A8_hEA18[n].v);
        D_800E62A8_hEA18[n].i = i;
        n++;
        if (n >= 8) break;
    }
    kk = k;
    if (kk >= n) kk = 0;
    if (n == 0) {
        func_800B0FD4_hEA18(os);
        func_800B0FE4_hEA18(ov);
        return -1;
    }
    for (i = 0; i < n; i++) D_800E63A8_hEA18[i] = &D_800E62A8_hEA18[i];
    if (n != 1) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n - 1; j++) {
                h = D_800E63A8_hEA18[j];
                g = D_800E63A8_hEA18[j + 1];
                if (h->s.y < g->s.y) {
                    D_800E63A8_hEA18[j + 1] = h;
                    D_800E63A8_hEA18[j] = g;
                }
            }
        }
    }
    if (md == 0) {
        ov->x = D_800E63A8_hEA18[kk]->v.x;
        ov->y = D_800E63A8_hEA18[kk]->v.y;
        ov->z = D_800E63A8_hEA18[kk]->v.z;
        os->x = D_800E63A8_hEA18[kk]->s.x;
        os->y = D_800E63A8_hEA18[kk]->s.y;
        os->z = D_800E63A8_hEA18[kk]->s.z;
        return D_800E63A8_hEA18[kk]->i;
    } else {
        for (i = 0; i < n; i++) {
            if (kk >= D_800E63A8_hEA18[i]->s.y) goto found;
        }
        i = n - 1;
    found:
        ov->x = D_800E63A8_hEA18[i]->v.x;
        ov->y = D_800E63A8_hEA18[i]->v.y;
        ov->z = D_800E63A8_hEA18[i]->v.z;
        os->x = D_800E63A8_hEA18[i]->s.x;
        os->y = D_800E63A8_hEA18[i]->s.y;
        os->z = D_800E63A8_hEA18[i]->s.z;
        return D_800E63A8_hEA18[i]->i;
    }
}

typedef struct { s32 x, y, z; } V3_hEEE0;
typedef struct { s16 x, y, z, w; } S4_hEEE0;
typedef struct { s16 v[3], n[3]; u8 bC, bD; } Tr_hEEE0;
typedef struct { u8 p[0x58]; S4_hEEE0 *w58; Tr_hEEE0 *w5C; s32 w60; u32 *w64; } Mh_hEEE0;
typedef struct { u8 p[0x38]; s32 w38; u8 p1[0x44]; s32 w80; } Tk_hEEE0;
#define PK_hEEE0(a, b) (((a) << 16) + (b))
extern s32 func_80026C64_hEEE0(s32, s32, s32) asm("func_80026C64");
extern Mh_hEEE0 D_800E2508_hEEE0 asm("D_800E2508");
/* Walk the floor mesh from o's triangle along the move d. Returns the new triangle, or -1 with the wall edge in out. */
s32 func_800AEEE0(Tk_hEEE0 *o, V3_hEEE0 *pos, V3_hEEE0 *d, S4_hEEE0 *out) {
    s32 tri = o->w80;
    Tr_hEEE0 *tris = D_800E2508_hEEE0.w5C;
    S4_hEEE0 *vt = D_800E2508_hEEE0.w58;
    s32 from, cnt, flags;
    s32 to, last, side;
    s32 a, b, c;
    u32 at;

    if (tri == -1) {
        return -1;
    }
    cnt = 0;
    flags = o->w38 & 0x600000;
    to = PK_hEEE0((pos->x + d->x) >> 16, (pos->z + d->z) >> 16);
    from = PK_hEEE0(pos->x >> 16, pos->z >> 16);
    do {
        last = tri;
        a = PK_hEEE0(vt[tris[last].v[0]].x, vt[tris[last].v[0]].z);
        b = PK_hEEE0(vt[tris[last].v[1]].x, vt[tris[last].v[1]].z);
        c = PK_hEEE0(vt[tris[last].v[2]].x, vt[tris[last].v[2]].z);
        side = (u32)func_80026C64_hEEE0(a, b, to) >> 31;
        if (func_80026C64_hEEE0(b, c, to) < 0) {
            side |= 2;
        }
        if (func_80026C64_hEEE0(c, a, to) < 0) {
            side |= 4;
        }
        switch (side) {
        case 0:
            cnt = 0xFF;
            break;
        case 1:
            tri = tris[tri].n[0];
            break;
        case 2:
            tri = tris[tri].n[1];
            break;
        case 3:
            if (func_80026C64_hEEE0(b, to, from) < 0) {
                tri = tris[tri].n[0];
                side = 1;
            } else {
                tri = tris[tri].n[1];
                side = 2;
            }
            break;
        case 4:
            tri = tris[tri].n[2];
            break;
        case 5:
            if (func_80026C64_hEEE0(a, to, from) < 0) {
                tri = tris[tri].n[2];
                side = 4;
            } else {
                tri = tris[tri].n[0];
                side = 1;
            }
            break;
        case 6:
            if (func_80026C64_hEEE0(c, to, from) < 0) {
                tri = tris[tri].n[1];
                side = 2;
            } else {
                tri = tris[tri].n[2];
                side = 4;
            }
            break;
        case 7:
            tri = -1;
            break;
        }
        at = D_800E2508_hEEE0.w64[D_800E2508_hEEE0.w5C[tri].bC];
        if (at & flags) {
            tri = -1;
            break;
        }
        if (at & 0x800000) {
            tri = -1;
            break;
        }
        if (tri == -1) break;
    } while (++cnt < 0x40);
    if (tri != -1 && cnt != 0x80) {
        return tri;
    }
    switch (side) {
    case 1:
        out[0].x = vt[tris[last].v[0]].x;
        out[0].y = vt[tris[last].v[0]].y;
        out[0].z = vt[tris[last].v[0]].z;
        out[1].x = vt[tris[last].v[1]].x;
        out[1].y = vt[tris[last].v[1]].y;
        out[1].z = vt[tris[last].v[1]].z;
        break;
    case 2:
        out[0].x = vt[tris[last].v[1]].x;
        out[0].y = vt[tris[last].v[1]].y;
        out[0].z = vt[tris[last].v[1]].z;
        out[1].x = vt[tris[last].v[2]].x;
        out[1].y = vt[tris[last].v[2]].y;
        out[1].z = vt[tris[last].v[2]].z;
        break;
    case 4:
        out[0].x = vt[tris[last].v[2]].x;
        out[0].y = vt[tris[last].v[2]].y;
        out[0].z = vt[tris[last].v[2]].z;
        out[1].x = vt[tris[last].v[0]].x;
        out[1].y = vt[tris[last].v[0]].y;
        out[1].z = vt[tris[last].v[0]].z;
        break;
    }
    return -1;
}

void Square0(s32 *, s32 *);
s32 SquareRoot0(s32);
s32 func_800AF46C(s32 arg0, s32 arg1, s32 arg2) {
    s32 in[4];
    s32 out[4];
    in[0] = arg0;
    in[1] = arg1;
    in[2] = arg2;
    Square0(in, out);
    return SquareRoot0(out[0] + out[1] + out[2]);
}

s32 func_800AF4B4(s32 arg0, s32 arg1) {
    s32 in[4];
    s32 out[4];
    in[0] = arg0;
    in[1] = arg1;
    in[2] = 0;
    Square0(in, out);
    return SquareRoot0(out[0] + out[1]);
}

void Square0(s32 *, s32 *);
s32 SquareRoot0(s32);
s32 func_800AF4F4(s32 arg0) {
    s32 in[4];
    s32 out[4];
    in[0] = arg0;
    Square0(in, out);
    return SquareRoot0(out[0]);
}

typedef struct { s32 vx, vy, vz, pad; } V3_hF528;
s32 func_80027684_hF528(s32, s32) asm("func_80027684");
s32 func_800B0FE4_hF528(s32 *) asm("func_800B0FE4");
s32 VectorNormal_hF528(V3_hF528 *, V3_hF528 *) asm("VectorNormal");
s32 func_800AF4B4_hF528(s32, s32) asm("func_800AF4B4");
/* Turn a move so it slides along the wall v[0]-v[1]; returns the new heading. */
s32 func_800AF528(s16 ang, s16 *v, V3_hF528 *mv) {
    V3_hF528 d, n;
    s32 len;
    s32 t;
    s32 r;
    s16 wall;
    s16 ret;

    r = (0xC00 - ang) & 0xFFF;
    t = -func_80027684_hF528(v[6] - v[2], v[4] - v[0]) & 0xFFF;
    wall = t;
    ret = t;
    r = (r + wall) & 0xFFF;
    if ((u32)(r - 0x80) > 0xF00) {
        func_800B0FE4_hF528((s32 *)mv);
        return wall;
    }
    if (r < 0x800) {
        t += 0x800;
        ret = t & 0xFFF;
        d.vx = v[0] - v[4];
        d.vy = 0;
        d.vz = v[2] - v[6];
    } else {
        d.vx = v[4] - v[0];
        d.vy = 0;
        d.vz = v[6] - v[2];
    }
    VectorNormal_hF528(&d, &n);
    len = func_800AF4B4_hF528(mv->vx / 4096, mv->vz / 4096);
    mv->vx = n.vx * len;
    mv->vy = 0;
    mv->vz = n.vz * len;
    return ret;
}

typedef struct { s32 x, y, z, w; } V4_hF694;
typedef struct { s16 x, y, z, w; } P8_hF694;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_hF694;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_hF694 v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; u16 hE6; u8 p5[0xC]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_hF694 a118[8]; P8_hF694 a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_hF694;
struct Q { s16 a, b, c, r[4]; };
typedef struct { u8 p[0x58]; P8_hF694 *w58; struct Q *w5C; } Es_hF694;
extern Es_hF694 D_800E2508_hF694 asm("D_800E2508");
extern s32 func_80025114_hF694(s32) asm("func_80025114");
extern s32 func_80025044_hF694(s32) asm("func_80025044");
extern s32 func_800AEEE0_hF694(Tk_hF694 *, s32 *, V4_hF694 *, V4_hF694 *) asm("func_800AEEE0");
extern s32 func_800AF528_hF694(s32, V4_hF694 *, V4_hF694 *) asm("func_800AF528");
extern void func_800AE7B8_hF694(P8_hF694 *, P8_hF694 *, P8_hF694 *, P8_hF694 *, V4_hF694 *) asm("func_800AE7B8");
extern void VectorNormal_hF694(V4_hF694 *, V4_hF694 *) asm("VectorNormal");
extern s32 func_800AF4B4_hF694(s32, s32) asm("func_800AF4B4");
s32 func_800AF694(Tk_hF694 *p, s32 a) {
    V4_hF694 d, w;
    P8_hF694 sv;
    V4_hF694 v, n;
    s16 res = a;
    V4_hF694 *wp = &w;
    s32 r, k, m;
    s32 ang = (s16)a;
    P8_hF694 *vt;
    struct Q *t;

    k = ang - 0x200;
    k &= 0xFFF;
    d.x = p->w4C + (func_80025114_hF694(k) << 7);
    d.z = p->w54 - (func_80025044_hF694(k) << 7);
    if (func_800AEEE0_hF694(p, &p->w3C, &d, &w) == -1) {
        goto hit;
    }
    k = ang + 0x200;
    k &= 0xFFF;
    d.x = p->w4C + (func_80025114_hF694(k) << 7);
    d.z = p->w54 - (func_80025044_hF694(k) << 7);
    if (func_800AEEE0_hF694(p, &p->w3C, &d, &w) == -1) {
        goto hit;
    }
    do {
    k = a & 0xFFF;
    } while (0);
    d.x = p->w4C + (func_80025114_hF694(k) << 7);
    d.z = p->w54 - (func_80025044_hF694(k) << 7);
    if (func_800AEEE0_hF694(p, &p->w3C, &d, &w) == -1) {
hit:
        d.x = p->w4C;
        d.y = p->w50;
        d.z = p->w54;
        res = func_800AF528_hF694(ang, wp, &d);
    } else {
        d.x = p->w4C;
        d.y = p->w50;
        d.z = p->w54;
    }
    if (d.x == 0 && d.y == 0 && d.z == 0) {
        return -1;
    }
    r = func_800AEEE0_hF694(p, &p->w3C, &d, &w);
    if (r == -1) {
        return -1;
    }
    sv.x = (p->w3C + d.x) >> 16;
    sv.y = 0;
    sv.z = (p->w44 + d.z) >> 16;
    t = D_800E2508_hF694.w5C;
    vt = D_800E2508_hF694.w58;
    func_800AE7B8_hF694(&vt[t[r].a], &vt[t[r].b], &vt[t[r].c], &sv, &p->v5C);
    v.x = -d.x / 256;
    v.y = ((sv.y << 16) - p->w40) / 256;
    v.z = -d.z / 256;
    VectorNormal_hF694(&v, &n);
    m = func_800AF4B4_hF694(d.x / 4096, d.z / 4096);
    d.x = -(m * n.x);
    d.y = m * n.y;
    d.z = -(m * n.z);
    r = func_800AEEE0_hF694(p, &p->w3C, &d, &w);
    if (r == -1) {
        return -1;
    }
    sv.x = (p->w3C + d.x) >> 16;
    sv.y = 0;
    sv.z = (p->w44 + d.z) >> 16;
    func_800AE7B8_hF694(&vt[t[r].a], &vt[t[r].b], &vt[t[r].c], &sv, &p->v5C);
    p->w4C = d.x;
    p->w54 = d.z;
    p->w50 = (sv.y << 16) - p->w40;
    p->w84 = r;
    if (!(p->w7C & 0x800) && !p->f18) {
    do {
        p->hFA = res;
    } while (0);
    }
    return 0;
}

extern u8 D_800E5048;
s32 func_80041F6C(s32);
s32 *func_80034024(s32);
void func_800AFAF8(s32 x, s32 y, s32 z, s32 r, s32 id) {
    if (D_800E5048 == 0) {
        s32 *p = func_80034024(func_80041F6C(id));
        if (p != 0) {
            p[0] = x << 16;
            p[1] = y << 16;
            p[2] = z << 16;
            *(s16 *)((u8 *)p + 0x60) = -r;
        }
    }
}

extern u32 D_800E411C;
extern s32 D_800724FC;
s32 func_800AFB84(void) {
    u32 x = D_800E411C;
    if (!((x >> 19) & 1) && ((x >> 1) & 1)) {
        return -1;
    }
    if (D_800724FC != -1) {
        return -1;
    }
    return 0;
}

typedef struct { s32 w0; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Sl_hFBD0;
typedef struct { u8 q0[0x20]; s16 v20[4]; s16 v28[4]; s16 v30[4]; s32 w38; s32 w3C; s32 w40; s32 w44; u8 q7[0x4]; s16 v4C[8]; s32 w5C; s32 w60; s32 w64; u8 q11[0x4]; s32 w6C; s32 w70; s32 w74; u8 q14[0x4]; s32 w7C; u8 q15[0x38]; s32 wB8; u8 q16[0x4]; s16 hC0; s16 hC2; s16 hC4; s16 hC6; s16 hC8; s16 hCA; s32 wCC; s16 hD0; s16 hD2; s16 hD4; s16 hD6; s32 wD8; s32 wDC; s16 hE0; s16 hE2; s16 hE4; s16 hE6; s16 hE8; s16 hEA; s16 hEC; s16 hEE; s16 hF0; s16 hF2; s16 hF4; s16 hF6; u16 hF8; u16 hFA; u16 hFC; s16 hFE; s16 h100; s16 h102; s16 h104; s16 h106; u8 q49[0x4]; s16 h10C; s16 h10E; s16 h110; s16 h112; s16 h114; s16 h116; Sl_hFBD0 e[8]; u8 q56[0x70]; s32 w228; s32 w22C; u8 q58[0x2]; s16 h232; s32 w234; s16 h238; s16 h23A; u8 b23C; u8 b23D; u8 b23E; u8 q65[0x1]; s16 h240; u8 q66[0x2]; s16 h244; s16 h246; s16 h248; s16 h24A; s16 h24C; s16 h24E; u8 q72[0x2]; s16 h252; u8 q73[0x4]; s16 h258; s16 h25A; s16 h25C; s16 h25E; u8 q77[0x2]; s16 h262; u8 q78[0x2]; s16 h266; u8 q79[0x5]; u8 b26D; u8 b26E; u8 b26F; u32 f0 : 1, f1 : 1, f2 : 1, f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1, f8 : 1, f9 : 1, f10 : 1, f11 : 1, f12 : 1, f13 : 1, f14 : 1, f15 : 1, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 1, f21 : 1, f22 : 1, f23 : 1, f24 : 1, f25 : 1, f26 : 1, f27 : 1, f28 : 1, f29 : 1, f30 : 1, f31 : 1; u32 g0 : 8, g8 : 1, g9 : 1, g10 : 1, g11 : 1, g12 : 20; } Ac_hFBD0;
typedef struct { u8 p[0x20]; s16 v20[4]; u8 q[0x68]; } Bc_hFBD0;
typedef struct { u8 p[0x74]; Ac_hFBD0 *w74; Bc_hFBD0 *w78; } Mh_hFBD0;
typedef struct { s32 x, y, z; } V3_hFBD0;
extern Mh_hFBD0 D_800E2508_hFBD0 asm("D_800E2508");
extern void func_800AD53C_hFBD0(s16 *) asm("func_800AD53C");
extern void func_800AE8FC_hFBD0(s32, V3_hFBD0 *) asm("func_800AE8FC");
extern void func_800B0FE4_hFBD0(s16 *) asm("func_800B0FE4");
extern void func_800B0FD4_hFBD0(s16 *) asm("func_800B0FD4");
extern void func_800A735C_hFBD0(void *) asm("func_800A735C");
extern s32 rand_hFBD0(void) asm("rand");
extern void func_800B035C_hFBD0(s32, s16, s16, u16) asm("func_800B035C");
/* Set a character back to its starting state. */
void func_800AFBD0(s32 i, s32 keep) {
    V3_hFBD0 v;
    s32 j;

    func_800AD53C_hFBD0(D_800E2508_hFBD0.w78[i].v20);
    D_800E2508_hFBD0.w74[i].w38 = 0x4000;
    if (!keep) {
        D_800E2508_hFBD0.w74[i].w7C = 0;
        func_800AE8FC_hFBD0(0, &v);
        D_800E2508_hFBD0.w74[i].w3C = v.x;
        D_800E2508_hFBD0.w74[i].w40 = v.y;
        D_800E2508_hFBD0.w74[i].w44 = v.z;
        func_800B0FE4_hFBD0(D_800E2508_hFBD0.w74[i].v4C);
        func_800B0FD4_hFBD0(D_800E2508_hFBD0.w74[i].v20);
        D_800E2508_hFBD0.w74[i].w5C = 0x1000;
        D_800E2508_hFBD0.w74[i].w60 = 0x1000;
        D_800E2508_hFBD0.w74[i].w64 = 0x1000;
        D_800E2508_hFBD0.w74[i].hFA = 0;
        D_800E2508_hFBD0.w74[i].hFC = 0;
        D_800E2508_hFBD0.w74[i].hF8 = 0x8000;
    }
    func_800A735C_hFBD0(&D_800E2508_hFBD0.w74[i]);
    func_800A735C_hFBD0(&D_800E2508_hFBD0.w78[i]);
    D_800E2508_hFBD0.w74[i].w6C = 0x200;
    D_800E2508_hFBD0.w74[i].w70 = 0x200;
    D_800E2508_hFBD0.w74[i].w74 = 0x200;
    func_800B0FD4_hFBD0(D_800E2508_hFBD0.w74[i].v28);
    func_800B0FD4_hFBD0(D_800E2508_hFBD0.w74[i].v30);
    D_800E2508_hFBD0.w74[i].h25A = D_800E2508_hFBD0.w74[i].h25C = 0xFF;
    D_800E2508_hFBD0.w74[i].h252 = 4;
    D_800E2508_hFBD0.w74[i].h258 = 0xE00;
    D_800E2508_hFBD0.w74[i].h10C = 0x50;
    D_800E2508_hFBD0.w74[i].hEC = 6;
    D_800E2508_hFBD0.w74[i].hEE = 7;
    D_800E2508_hFBD0.w74[i].hE2 = 3;
    D_800E2508_hFBD0.w74[i].hE4 = 2;
    D_800E2508_hFBD0.w74[i].hEA = 4;
    D_800E2508_hFBD0.w74[i].hE0 = 1;
    D_800E2508_hFBD0.w74[i].hF4 = -1;
    D_800E2508_hFBD0.w74[i].hE6 = 0;
    D_800E2508_hFBD0.w74[i].hF0 = 5;
    D_800E2508_hFBD0.w74[i].hF2 = 3;
    D_800E2508_hFBD0.w74[i].hE8 = -1;
    D_800E2508_hFBD0.w74[i].f29 = D_800E2508_hFBD0.w74[i].f23 = 1;
    D_800E2508_hFBD0.w74[i].g0 = D_800E2508_hFBD0.w74[i].h262 = D_800E2508_hFBD0.w74[i].h246 = D_800E2508_hFBD0.w74[i].h248 = D_800E2508_hFBD0.w74[i].h24A = D_800E2508_hFBD0.w74[i].h110 = D_800E2508_hFBD0.w74[i].h244 = D_800E2508_hFBD0.w74[i].h24C = D_800E2508_hFBD0.w74[i].h25E = D_800E2508_hFBD0.w74[i].wB8 = D_800E2508_hFBD0.w74[i].w228 = D_800E2508_hFBD0.w74[i].w22C = 0;
    D_800E2508_hFBD0.w74[i].f31 = D_800E2508_hFBD0.w74[i].f30 = D_800E2508_hFBD0.w74[i].f27 = D_800E2508_hFBD0.w74[i].f24 = D_800E2508_hFBD0.w74[i].f0 = D_800E2508_hFBD0.w74[i].f1 = D_800E2508_hFBD0.w74[i].f2 = D_800E2508_hFBD0.w74[i].f5 = D_800E2508_hFBD0.w74[i].g11 = D_800E2508_hFBD0.w74[i].g10 = D_800E2508_hFBD0.w74[i].g9 = D_800E2508_hFBD0.w74[i].g8 = D_800E2508_hFBD0.w74[i].f7 = D_800E2508_hFBD0.w74[i].f26 = D_800E2508_hFBD0.w74[i].f11 = D_800E2508_hFBD0.w74[i].f28 = D_800E2508_hFBD0.w74[i].f22 = D_800E2508_hFBD0.w74[i].f8 = D_800E2508_hFBD0.w74[i].f9 = D_800E2508_hFBD0.w74[i].f10 = D_800E2508_hFBD0.w74[i].f12 = D_800E2508_hFBD0.w74[i].f20 = D_800E2508_hFBD0.w74[i].f13 = D_800E2508_hFBD0.w74[i].f14 = D_800E2508_hFBD0.w74[i].f15 = D_800E2508_hFBD0.w74[i].f6 = D_800E2508_hFBD0.w74[i].b26F = D_800E2508_hFBD0.w74[i].b26D = 0;
    D_800E2508_hFBD0.w74[i].b26E = 0;
    D_800E2508_hFBD0.w74[i].f3 = rand_hFBD0();
    D_800E2508_hFBD0.w74[i].f25 = D_800E2508_hFBD0.w74[i].f18 = D_800E2508_hFBD0.w74[i].f17 = 0;
    D_800E2508_hFBD0.w74[i].f19 = 0;
    D_800E2508_hFBD0.w74[i].f21 = 0;
    D_800E2508_hFBD0.w74[i].hF6 = -1;
    D_800E2508_hFBD0.w74[i].h102 = 0x12C;
    D_800E2508_hFBD0.w74[i].h100 = D_800E2508_hFBD0.w74[i].h104 = D_800E2508_hFBD0.w74[i].h106 = 0x26;
    D_800E2508_hFBD0.w74[i].h112 = 0;
    D_800E2508_hFBD0.w74[i].h238 = (rand_hFBD0() & 0xFF) + 0xFF;
    D_800E2508_hFBD0.w74[i].h23A = (rand_hFBD0() & 0xFF) + 0xFF;
    D_800E2508_hFBD0.w74[i].h10E = 0x1000;
    D_800E2508_hFBD0.w74[i].h240 = D_800E2508_hFBD0.w74[i].h24E = D_800E2508_hFBD0.w74[i].h114 = 0x80;
    D_800E2508_hFBD0.w74[i].b23C = D_800E2508_hFBD0.w74[i].b23D = D_800E2508_hFBD0.w74[i].b23E = 0x80;
    D_800E2508_hFBD0.w74[i].hC6 = D_800E2508_hFBD0.w74[i].hC8 = D_800E2508_hFBD0.w74[i].hCA = D_800E2508_hFBD0.w74[i].hC0 = D_800E2508_hFBD0.w74[i].hC2 = D_800E2508_hFBD0.w74[i].hC4 = 0x80;
    D_800E2508_hFBD0.w74[i].w234 = 0x40;
    D_800E2508_hFBD0.w74[i].h116 = D_800E2508_hFBD0.w74[i].hFE = -1;
    for (j = 0; j < 8; j++) {
        D_800E2508_hFBD0.w74[i].e[j].hC = D_800E2508_hFBD0.w74[i].e[j].h10 = D_800E2508_hFBD0.w74[i].e[j].h8 = D_800E2508_hFBD0.w74[i].e[j].hE = 0;
        D_800E2508_hFBD0.w74[i].e[j].h4 = 0xF;
        D_800E2508_hFBD0.w74[i].e[j].hA = -1;
        D_800E2508_hFBD0.w74[i].e[j].w0 = 0xFFFF;
        D_800E2508_hFBD0.w74[i].e[j].h6 = 0xFF;
        D_800E2508_hFBD0.w74[i].e[j].h12 = 0;
    }
    D_800E2508_hFBD0.w74[i].wD8 = 0;
    D_800E2508_hFBD0.w74[i].wDC = 0;
    D_800E2508_hFBD0.w74[i].hD0 = D_800E2508_hFBD0.w74[i].hD2 = D_800E2508_hFBD0.w74[i].hD4 = D_800E2508_hFBD0.w74[i].hD6 = D_800E2508_hFBD0.w74[i].wCC = D_800E2508_hFBD0.w74[i].h266 = 0;
    D_800E2508_hFBD0.w74[i].h232 = (rand_hFBD0() & 0x1F) + 0x20;
    func_800B035C_hFBD0(i, D_800E2508_hFBD0.w74[i].h104, D_800E2508_hFBD0.w74[i].h106, D_800E2508_hFBD0.w74[i].hFC);
}

typedef struct { u8 p[0x70]; s32 n; s32 a74; s32 a78; } S800E2508_f;
extern S800E2508_f D_800E2508_f asm("D_800E2508");
void func_800AFBD0(s32, s32);
void func_800B06E0_2(s32, s32) asm("func_800B06E0");
void func_800B02B0(void) {
    s32 i;
    D_800E2508_f.a74 = (s32)func_8003D8F4(D_800E2508_f.n * 0x278, 0, 2);
    D_800E2508_f.a78 = (s32)func_8003D8F4(D_800E2508_f.n * 0x90, 0, 2);
    for (i = 0; i < D_800E2508_f.n; i++) {
        func_800AFBD0(i, 0);
        func_800B06E0_2(i, 0);
    }
}

#define gte_ldv0_h035C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rt_h035C() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlvnl_h035C(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
#define gte_stflg_h035C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
typedef struct { s16 x, y, z, w; } Sv_h035C;
typedef struct { s32 x, y, z, w; } V4_h035C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h035C;
typedef struct { u8 p0[0x38]; u32 w38; s32 w3C, w40, w44, w48, w4C, w50, w54; u8 p1[0x34]; s32 w8C[8]; u8 p2[0x1CC]; } Ob_h035C;
typedef struct { u8 p[0x70]; s32 n; Ob_h035C *o; } Fd_h035C;
extern Fd_h035C D_800E2508_h035C asm("D_800E2508");
extern void RotMatrix_gte_h035C(Sv_h035C *, Mt_h035C *) asm("RotMatrix_gte");
extern void SetRotMatrix_h035C(Mt_h035C *) asm("SetRotMatrix");
extern void SetTransMatrix_h035C(Mt_h035C *) asm("SetTransMatrix");

void func_800B035C(s32 a, s32 w, s32 h, s32 ang) {
    Sv_h035C v[8];
    V4_h035C r;
    Mt_h035C m;
    s32 flg;
    s32 i, x, z;

    v[0].x = 0;
    v[0].y = ang + 0x400;
    v[0].z = 0;
    RotMatrix_gte_h035C(&v[0], &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix_h035C(&m);
    SetTransMatrix_h035C(&m);
    v[0].x = -w;
    v[0].y = 0;
    v[0].z = h;
    v[1].x = w;
    v[1].y = 0;
    v[1].z = h;
    v[2].x = w;
    v[2].y = 0;
    v[2].z = -h;
    v[3].x = -w;
    v[3].y = 0;
    v[3].z = -h;
    w += 0x20;
    h += 0x20;
    v[4].x = -w;
    v[4].y = 0;
    v[4].z = h;
    v[5].x = w;
    v[5].y = 0;
    v[5].z = h;
    v[6].x = w;
    v[6].y = 0;
    v[6].z = -h;
    v[7].x = -w;
    v[7].y = 0;
    v[7].z = -h;
    x = (D_800E2508_h035C.o[a].w3C + D_800E2508_h035C.o[a].w4C) >> 16;
    z = (D_800E2508_h035C.o[a].w44 + D_800E2508_h035C.o[a].w54) >> 16;
    for (i = 0; i < 8; i++) {
        gte_ldv0_h035C(&v[i]);
        gte_rt_h035C();
        gte_stlvnl_h035C(&r);
        gte_stflg_h035C(&flg);
        r.x += x;
        r.z += z;
        D_800E2508_h035C.o[a].w8C[i] = (r.z << 16) + r.x;
    }
}

s32 func_800AEA18(s32, s32, void *, s32, s32, s32);
s32 func_800B051C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 buf[4];
    func_800AEA18(arg0, arg1, buf, arg3, arg2, 1);
    return buf[1];
}

s32 func_800B054C(s32 arg0, s32 arg1, s32 arg2) {
    s16 buf[4];
    s32 buf2[4];
    func_800AEA18(arg0, arg1, buf, (s32)buf2, arg2, 0);
    return buf[1];
}

typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z, w48, dx, w50, dz, w58, w5C, w60, w64; u8 p1[0x14]; s32 w7C, w80; u8 p2[0x1F4]; } Ob_h057C;
typedef struct { s16 a, b, c, r[3]; u8 k, bD; } Tr_h057C;
typedef struct { u8 p[0x58]; s16 *v; Tr_h057C *t; s32 w60; s32 *k; u8 p2[0xC]; Ob_h057C *o; } W_h057C;
extern W_h057C D_800E2508_h057C asm("D_800E2508");
s32 func_800AEA18_h057C(s32, s32, void *, void *, s32, s32) asm("func_800AEA18");
/* Find the floor triangle under actor n; returns its height. */
s32 func_800B057C(n, k)
s32 n, k;
{
    struct { s16 lo, hi; } h;

    D_800E2508_h057C.o[n].w80 = func_800AEA18_h057C((D_800E2508_h057C.o[n].x + D_800E2508_h057C.o[n].dx) >> 16, (D_800E2508_h057C.o[n].z + D_800E2508_h057C.o[n].dz) >> 16, &h, &D_800E2508_h057C.o[n].w5C, k, 0);
    if (D_800E2508_h057C.o[n].w80 == -1) {
        D_800E2508_h057C.o[n].w80 = D_800E2508_h057C.o[n].w5C = D_800E2508_h057C.o[n].w64 = 0;
        D_800E2508_h057C.o[n].w60 = 0x1000;
        D_800E2508_h057C.o[n].f38 |= 0x40000;
    } else {
        D_800E2508_h057C.o[n].f38 &= ~0x40000;
    }
    D_800E2508_h057C.o[n].w7C = D_800E2508_h057C.k[D_800E2508_h057C.t[D_800E2508_h057C.o[n].w80].k];
    return h.hi << 16;
}

typedef struct { u8 p[0x40]; s32 f40; u8 q[0x278 - 0x44]; } S800E257C;
extern S800E257C *D_800E257C;
s32 func_800B057C();
void func_800B06E0(s32 arg0) {
    D_800E257C[arg0].f40 = func_800B057C(arg0);
}

typedef struct { u8 p[0x38]; u32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; s32 fDC; u8 r[0x254 - 0xE0]; s32 f254; u8 s[0x270 - 0x258]; u32 f270; u8 t[0x278 - 0x274]; } A_b07;
typedef struct { u8 p[0x70]; s32 n; A_b07 *a; s32 b; } S_b07;
extern S_b07 D_800E2508_b07 asm("D_800E2508");
void func_80097800();
void func_80095578();
void func_800B0728(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b07.n; i++) {
        if (!(D_800E2508_b07.a[i].f38 & 0x4000)) {
            if ((D_800E2508_b07.a[i].f270 >> 12) & 1) {
                func_80097800(D_800E2508_b07.a[i].fD8);
            }
            func_80095578(D_800E2508_b07.a[i].fD8);
            if ((D_800E2508_b07.a[i].f270 >> 11) & 1) {
                if ((D_800E2508_b07.a[i].f270 >> 12) & 1) {
                    func_80097800(D_800E2508_b07.a[i].fDC);
                }
                func_80095578(D_800E2508_b07.a[i].fDC);
            }
            if ((D_800E2508_b07.a[i].f270 >> 12) & 1) {
                func_8003D504(D_800E2508_b07.a[i].f254);
            }
        }
    }
    func_8003D504((s32)D_800E2508_b07.a);
    func_8003D504(D_800E2508_b07.b);
}

s32 func_800B0888(s32 a, s32 b, s32 c, s16 *out) {
    s32 d;
    s32 t = (a - b) & 0xFFF;
    if (t < 0x800) {
        d = t;
    } else {
        d = (b - a) & 0xFFF;
    }
    *out = d / c;
    if (d < 0x140) {
        return -1;
    }
    return 1;
}

s32 func_800B08D0(s32 a, s32 b, s32 c) {
    if (((a - b) & 0xFFF) < 0x800) {
        a -= c;
        if (((a - b) & 0xFFF) >= 0x800) {
            a = b;
        }
    } else {
        a += c;
        if (((a - b) & 0xFFF) < 0x801) {
            a = b;
        }
    }
    return a & 0xFFF;
}

s32 func_800B0928(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 == arg1) {
        return arg0;
    }
    if (arg0 < arg1) {
        arg0 += arg2;
        if (arg1 < arg0) {
            arg0 = arg1;
        }
    } else {
        arg0 -= arg2;
        if (arg0 < arg1) {
            arg0 = arg1;
        }
    }
    return arg0;
}

#define gte_ldopv1_h0968(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; lw $14, 8(%0); ctc2 $13, $2; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldopv2_h0968(r0) __asm__ volatile ("lwc2 $11, 8(%0); lwc2 $9, 0(%0); lwc2 $10, 4(%0)" : : "r"(r0))
#define gte_op12_h0968() __asm__ volatile ("nop; nop; op 1")
#define gte_stlvnl_h0968(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
#define gte_SetRotMatrix_h0968(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldclmv_h0968(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 6(%0); lhu $14, 12(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_rtir_h0968() __asm__ volatile ("nop; nop; mvmva 1, 0, 3, 3, 0")
#define gte_stclmv_h0968(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 6(%0); sh $14, 12(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetTransMatrix_h0968(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldlv0_h0968(r0) __asm__ volatile ("lhu $13, 4(%0); lhu $12, 0(%0); sll $13, $13, 16; or $12, $12, $13; mtc2 $12, $0; lwc2 $1, 8(%0)" : : "r"(r0) : "$12", "$13")
#define gte_rt_h0968() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_ldv3_h0968(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h0968() __asm__ volatile ("nop; nop; rtpt")
#define gte_ldv0_h0968(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_stsxy3_h0968(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stszotz_h0968(r0) __asm__ volatile ("mfc2 $12, $19; nop; sra $12, $12, 2; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_rtps_h0968() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h0968(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h0968;
typedef struct { s32 x, y, z, w; } Vc_h0968;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h0968;
typedef struct { u32 addr : 24, len : 8; } Tg_h0968;
typedef struct { u8 p[0x38]; u32 f38; s16 h3C, h3E, h40, h42, h44, h46; u8 p48[0x14]; Vc_h0968 v5C; Vc_h0968 sc; u32 f7C; u8 p80[0x38]; s32 wB8; u8 pBC[0x174]; s16 h230, h232; s32 w234; u8 p238[4]; u8 b23C, b23D, b23E; u8 p23F[0x39]; } E_h0968;
typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u32 uv0; s16 x1, y1; u32 uv1; s16 x2, y2; u32 uv2; s16 x3, y3; u32 uv3; } P_h0968;
typedef struct { Sv_h0968 v[4]; P_h0968 p[2]; } Sh_h0968;
typedef struct { u8 q[0x20]; Sv_h0968 v[4]; P_h0968 p[2]; } Q_h0968;
typedef struct { u8 p[0x34]; Mt_h0968 m; u8 q[0x1C]; s32 n; E_h0968 *e; Q_h0968 *w78; } G_h0968;
extern G_h0968 D_800E2508_h0968 asm("D_800E2508");
extern Mt_h0968 D_800E253C_h0968 asm("D_800E253C");
extern s32 D_800E3A44_h0968 asm("D_800E3A44");
extern s32 D_800A1204_h0968 asm("D_800A1204");
extern u8 D_800E5048_h0968 asm("D_800E5048");
extern s32 func_800B0928_h0968(s32, s32, s32) asm("func_800B0928");
extern void VectorNormal_h0968(Vc_h0968 *, Vc_h0968 *) asm("VectorNormal");
extern void ScaleMatrix_h0968(Mt_h0968 *, Vc_h0968 *) asm("ScaleMatrix");
void func_800B0968(u32 *ot) {
    Vc_h0968 nx, nz, up, tv;
    Mt_h0968 m, m2;
    s32 otz;
    s32 z;
    s32 i;
    E_h0968 *c, *e;
    Q_h0968 *q;

    up.x = 0;
    up.y = 0;
    up.z = 0x1000;
    for (i = 0; i < D_800E2508_h0968.n; i++) {
        c = (E_h0968 *)(i * 0x278 + (u32)D_800E2508_h0968.e);
        if (!(c->f38 & 0x10C420)) {
        e = &D_800E2508_h0968.e[i];
        q = &D_800E2508_h0968.w78[i];
        if (!(c->f7C & 0x6E000)) {
            c->w234 = func_800B0928_h0968(c->w234, (c->b23C + c->b23D + c->b23E) / 6, 4);
        } else {
            c->w234 = func_800B0928_h0968(c->w234, 0, 4);
        }
        D_800E2508_h0968.w78[i].p[D_800E3A44_h0968].r = D_800E2508_h0968.w78[i].p[D_800E3A44_h0968].g = D_800E2508_h0968.w78[i].p[D_800E3A44_h0968].b = e->w234;
        gte_ldopv1_h0968(&up);
        gte_ldopv2_h0968(&e->v5C);
        gte_op12_h0968();
        gte_stlvnl_h0968(&tv);
        VectorNormal_h0968(&tv, &nz);
        gte_ldopv1_h0968(&nz);
        gte_ldopv2_h0968(&e->v5C);
        gte_op12_h0968();
        gte_stlvnl_h0968(&tv);
        VectorNormal_h0968(&tv, &nx);
        m.m[0][0] = nz.x;
        m.m[0][1] = nz.y;
        m.m[0][2] = nz.z;
        m.m[1][0] = e->v5C.x;
        m.m[1][1] = e->v5C.y;
        m.m[1][2] = e->v5C.z;
        m.m[2][0] = nx.x;
        m.m[2][1] = nx.y;
        m.m[2][2] = nx.z;
        m.t[0] = e->h3E;
        m.t[1] = e->h230;
        m.t[2] = e->h46;
        gte_SetRotMatrix_h0968(&D_800E253C_h0968);
        gte_ldclmv_h0968(&m.m[0][0]);
        gte_rtir_h0968();
        gte_stclmv_h0968(&m2.m[0][0]);
        gte_ldclmv_h0968(&m.m[0][1]);
        gte_rtir_h0968();
        gte_stclmv_h0968(&m2.m[0][1]);
        gte_ldclmv_h0968(&m.m[0][2]);
        gte_rtir_h0968();
        gte_stclmv_h0968(&m2.m[0][2]);
        gte_SetTransMatrix_h0968(&D_800E253C_h0968);
        gte_ldlv0_h0968(&m.t[0]);
        gte_rt_h0968();
        gte_stlvnl_h0968(&m2.t[0]);
        ScaleMatrix_h0968(&m2, &D_800E2508_h0968.e[i].sc);
        gte_SetRotMatrix_h0968(&m2);
        gte_SetTransMatrix_h0968(&m2);
        gte_ldv3_h0968(&q->v[0], &q->v[1], &q->v[2]);
        gte_rtpt_h0968();
        gte_ldv0_h0968(&q->v[3]);
        gte_stsxy3_h0968(&q->p[D_800E3A44_h0968].x0, &q->p[D_800E3A44_h0968].x1, &q->p[D_800E3A44_h0968].x2);
        gte_stszotz_h0968(&otz);
        gte_rtps_h0968();
        gte_stsxy_h0968(&q->p[D_800E3A44_h0968].x3);
        otz >>= D_800A1204_h0968;
        if (!D_800E5048_h0968) {
            ((Tg_h0968 *)&q->p[D_800E3A44_h0968])->addr = ((Tg_h0968 *)((u32 *)(D_800E2508_h0968.e[i].wB8 * 4 + ((u32)ot + otz * 4))))->addr;
            ((Tg_h0968 *)((u32 *)(D_800E2508_h0968.e[i].wB8 * 4 + ((u32)ot + otz * 4))))->addr = (u32)&q->p[D_800E3A44_h0968];
        }
        } else {
            c->w234 = 0;
        }
    }
}

typedef struct { u8 p[8]; s16 x; s16 y; s16 w; s16 h; u8 q[8]; s16 x2; s16 y2; s16 w2; s16 h2; } S800E63E8;
extern S800E63E8 D_800E63E8;
extern s16 *D_800E39E4;
void func_800B0F1C(s16 x0, s16 x1, s32 y0, s32 y1) {
    S800E63E8 *r;
    s32 a = x0 + D_800E39E4[0];
    s32 b = x1 + D_800E39E4[0];
    s32 c = (y0 >> 16) + D_800E39E4[1];
    s32 d = (y1 >> 16) + D_800E39E4[1];
    s32 w;
    if (a < b) {
        r = &D_800E63E8;
        w = b - a;
        r->x = a;
        r->w = w;
        r->x2 = a;
    } else {
        r = &D_800E63E8;
        w = a - b;
        r->x = b;
        r->w = w;
        r->x2 = b;
    }
    r->w2 = w;
    if (c < d) {
        r = &D_800E63E8;
        w = d - c;
        r->y = c;
        r->h = w;
        r->y2 = c;
        r->h2 = w;
    } else {
        r = &D_800E63E8;
        w = c - d;
        r->y = d;
        r->h = w;
        r->y2 = d;
        r->h2 = w;
    }
}

void func_800B0FD4(s16 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
}

void func_800B0FE4(s32 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
}

#define gte_SetRotMatrix_h0FF4(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldclmv_h0FF4(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 6(%0); lhu $14, 12(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_rtir_h0FF4() __asm__ volatile ("nop; nop; mvmva 1, 0, 3, 3, 0")
#define gte_stclmv_h0FF4(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 6(%0); sh $14, 12(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetTransMatrix_h0FF4(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldlv0_h0FF4(r0) __asm__ volatile ("lhu $13, 4(%0); lhu $12, 0(%0); sll $13, $13, 16; or $12, $12, $13; mtc2 $12, $0; lwc2 $1, 8(%0)" : : "r"(r0) : "$12", "$13")
#define gte_rt_h0FF4() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlvnl_h0FF4(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldv3_h0FF4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h0FF4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy3_h0FF4(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0_h0FF4(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h0FF4() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h0FF4(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h0FF4;
typedef struct { s16 x, y; } Xy_h0FF4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h0FF4;
typedef struct { u8 p[0x2C]; u8 r, g, b, c; } O_h0FF4;
typedef struct {
    u8 p0[0x20]; Sv_h0FF4 v20; u8 p28[0x10]; u32 f38; s16 h3C, h3E, h40, h42, h44, h46; u8 p48[0x24]; s32 v6C[3]; u8 p78[4]; s32 w7C;
    u8 p80[8]; s32 w88; u8 p8C[0x34]; s16 hC0, hC2, hC4, hC6, hC8, hCA; u8 pCC[0xC]; O_h0FF4 *oD8; u8 pDC[0x2C]; s16 h108, h10A; u8 p10C[4]; s16 h110;
    u8 p112[0x12A]; u8 b23C, b23D, b23E; u8 p23F[0x31]; union { u32 w; u8 b[4]; struct { u32 q0 : 9, q9 : 1, qA : 14, q24 : 1, q25 : 7; } q; } f270; u8 p274[4];
} E_h0FF4;
typedef struct { u8 p[0x70]; s32 n; E_h0FF4 *e; } G_h0FF4;
typedef struct { u8 r, g, b, c; } Col_h0FF4;
typedef struct { u8 p[0x224]; Col_h0FF4 c[16]; } C_h0FF4;
extern G_h0FF4 D_800E2508_h0FF4 asm("D_800E2508");
extern C_h0FF4 D_800E3A50_h0FF4 asm("D_800E3A50");
extern Mt_h0FF4 D_800E253C_h0FF4 asm("D_800E253C");
extern s16 D_800E41D6_h0FF4 asm("D_800E41D6");
extern u8 D_8006B3F4_h0FF4 asm("D_8006B3F4");
extern s32 D_800E39B8_h0FF4 asm("D_800E39B8");
extern s16 * D_800E39E4_h0FF4 asm("D_800E39E4");
extern s32 D_800E63DC_h0FF4 asm("D_800E63DC");
extern void func_800B0FD4_h0FF4(Sv_h0FF4 *) asm("func_800B0FD4");
extern void RotMatrix_gte_h0FF4(Sv_h0FF4 *, Mt_h0FF4 *) asm("RotMatrix_gte");
extern void ScaleMatrix_h0FF4(Mt_h0FF4 *, s32 *) asm("ScaleMatrix");
extern void func_800B0F1C_h0FF4(s32, s32, s32, s32) asm("func_800B0F1C");
extern s32 func_800B0928_h0FF4(s32, s32, s32) asm("func_800B0928");
void func_800B0FF4(void) {
    Mt_h0FF4 m2, m;
    Sv_h0FF4 v[4];
    Sv_h0FF4 s;
    Xy_h0FF4 xy[4];
    s32 i, x0, x1;

    func_800B0FD4_h0FF4(&v[0]);
    func_800B0FD4_h0FF4(&v[1]);
    func_800B0FD4_h0FF4(&v[2]);
    func_800B0FD4_h0FF4(&v[3]);
    for (i = 0; i < D_800E2508_h0FF4.n; i++) {
        D_800E2508_h0FF4.e[i].f38 &= 0xFFFF7FFF;
        if (D_800E2508_h0FF4.e[i].f38 & 0x4020) continue;
        if ((D_800E2508_h0FF4.e[i].f270.q.q9 != 1 && D_800E41D6_h0FF4 == 0) || ((D_800E2508_h0FF4.e[i].f270.w >> 24) & 1)) {
            m.t[0] = D_800E2508_h0FF4.e[i].h3E;
            m.t[1] = D_800E2508_h0FF4.e[i].h42 + D_800E2508_h0FF4.e[i].h110;
            m.t[2] = D_800E2508_h0FF4.e[i].h46;
            s.x = D_800E2508_h0FF4.e[i].v20.x;
            s.y = 0;
            s.z = D_800E2508_h0FF4.e[i].v20.z;
            RotMatrix_gte_h0FF4(&s, &m);
            ScaleMatrix_h0FF4(&m, D_800E2508_h0FF4.e[i].v6C);
            gte_SetRotMatrix_h0FF4(&D_800E253C_h0FF4);
            gte_ldclmv_h0FF4(&m.m[0][0]);
            gte_rtir_h0FF4();
            gte_stclmv_h0FF4(&m2.m[0][0]);
            gte_ldclmv_h0FF4(&m.m[0][1]);
            gte_rtir_h0FF4();
            gte_stclmv_h0FF4(&m2.m[0][1]);
            gte_ldclmv_h0FF4(&m.m[0][2]);
            gte_rtir_h0FF4();
            gte_stclmv_h0FF4(&m2.m[0][2]);
            gte_SetTransMatrix_h0FF4(&D_800E253C_h0FF4);
            gte_ldlv0_h0FF4(&m.t[0]);
            gte_rt_h0FF4();
            gte_stlvnl_h0FF4(&m2.t[0]);
            gte_SetRotMatrix_h0FF4(&m2);
            gte_SetTransMatrix_h0FF4(&m2);
            v[0].x = v[2].z = -(D_800E2508_h0FF4.e[i].h108 / 2);
            v[1].x = v[3].z = D_800E2508_h0FF4.e[i].h108 / 2;
            v[3].y = -D_800E2508_h0FF4.e[i].h10A;
            gte_ldv3_h0FF4(&v[0], &v[1], &v[2]);
            gte_rtpt_h0FF4();
            gte_stsxy3_h0FF4(&xy[0], &xy[1], &xy[2]);
            gte_ldv0_h0FF4(&v[3]);
            gte_rtps_h0FF4();
            gte_stsxy_h0FF4(&xy[3]);
            if (D_8006B3F4_h0FF4 && D_800E39B8_h0FF4 == i) {
                func_800B0F1C_h0FF4(*(s32 *)&xy[0], *(s32 *)&xy[1], *(s32 *)&xy[2], *(s32 *)&xy[3]);
            }
            x0 = xy[0].x;
            x1 = xy[1].x;
            D_800E2508_h0FF4.e[i].w88 = ((x0 + D_800E39E4_h0FF4[0]) + (x1 + D_800E39E4_h0FF4[0])) / 2;
            if (x0 + D_800E39E4_h0FF4[0] > 320 || x1 + D_800E39E4_h0FF4[0] < 0 || xy[2].y + D_800E39E4_h0FF4[1] < 0 || xy[3].y + D_800E39E4_h0FF4[1] > 224) {
                goto hide;
            }
        }
        D_800E2508_h0FF4.e[i].hC6 = func_800B0928_h0FF4(D_800E2508_h0FF4.e[i].hC6, D_800E2508_h0FF4.e[i].hC0, 16);
        D_800E2508_h0FF4.e[i].hC8 = func_800B0928_h0FF4(D_800E2508_h0FF4.e[i].hC8, D_800E2508_h0FF4.e[i].hC2, 16);
        D_800E2508_h0FF4.e[i].hCA = func_800B0928_h0FF4(D_800E2508_h0FF4.e[i].hCA, D_800E2508_h0FF4.e[i].hC4, 16);
        if ((s32)D_800E2508_h0FF4.e[i].f270.w < 0) {
            D_800E2508_h0FF4.e[i].hC0 = D_800E2508_h0FF4.e[i].hC2 = D_800E2508_h0FF4.e[i].hC4 = 128;
        } else {
            D_800E2508_h0FF4.e[i].hC0 = D_800E3A50_h0FF4.c[D_800E2508_h0FF4.e[i].w7C & 0xF].r;
            D_800E2508_h0FF4.e[i].hC2 = D_800E3A50_h0FF4.c[D_800E2508_h0FF4.e[i].w7C & 0xF].g;
            D_800E2508_h0FF4.e[i].hC4 = D_800E3A50_h0FF4.c[D_800E2508_h0FF4.e[i].w7C & 0xF].b;
        }
        D_800E2508_h0FF4.e[i].oD8->r = D_800E2508_h0FF4.e[i].hC6 * D_800E2508_h0FF4.e[i].b23C / 128;
        D_800E2508_h0FF4.e[i].oD8->g = D_800E2508_h0FF4.e[i].hC8 * D_800E2508_h0FF4.e[i].b23D / 128;
        D_800E2508_h0FF4.e[i].oD8->b = D_800E2508_h0FF4.e[i].hCA * D_800E2508_h0FF4.e[i].b23E / 128;
        continue;
hide:
        if (!(D_800E2508_h0FF4.e[i].f38 & 0x400000) && !(D_800E2508_h0FF4.e[i].f270.b[3] & 1)) {
            D_800E2508_h0FF4.e[i].f38 |= 0x8000;
        }
    }
    D_800E63DC_h0FF4++;
}

typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; s32 fDC; u8 r[0x270 - 0xE0]; u32 f270; u8 s[4]; } A_b16;
typedef struct { u8 p[0x70]; s32 n; A_b16 *a; } S_b16;
extern S_b16 D_800E2508_b16 asm("D_800E2508");
void func_800B16B0(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b16.n; i++) {
        if (!(D_800E2508_b16.a[i].f38 & 0x83C020)) {
            func_80094140(D_800E2508_b16.a[i].fD8);
            if ((D_800E2508_b16.a[i].f270 >> 11) & 1) {
                func_80094140(D_800E2508_b16.a[i].fDC);
            }
        }
    }
}

typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; s32 fDC; u8 r[0x270 - 0xE0]; u32 f270; u8 s[4]; } A_b17;
typedef struct { u8 p[0x70]; s32 n; A_b17 *a; } S_b17;
extern S_b17 D_800E2508_b17 asm("D_800E2508");
void func_800B176C(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b17.n; i++) {
        s32 f = D_800E2508_b17.a[i].f38;
        if (!(f & 0x3C020)) {
            if (f & 0x800000) {
                func_80094140(D_800E2508_b17.a[i].fD8);
                if ((D_800E2508_b17.a[i].f270 >> 11) & 1) {
                    func_80094140(D_800E2508_b17.a[i].fDC);
                }
            }
        }
    }
}

typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; s32 fDC; u8 r[0x270 - 0xE0]; u32 f270; u8 s[4]; } A_b18;
typedef struct { u8 p[0x70]; s32 n; A_b18 *a; } S_b18;
extern S_b18 D_800E2508_b18 asm("D_800E2508");
extern A_b18 *D_800A1258_b18 asm("D_800A1258");
void func_800B1834(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b18.n; i++) {
        if (!(D_800E2508_b18.a[i].f38 & 0x81C020)) {
            D_800A1258_b18 = &D_800E2508_b18.a[i];
            func_80094318(D_800E2508_b18.a[i].fD8);
            if ((D_800E2508_b18.a[i].f270 >> 11) & 1) {
                func_80094318(D_800E2508_b18.a[i].fDC);
            }
        }
    }
}

typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; s32 fDC; u8 r[0x270 - 0xE0]; u32 f270; u8 s[4]; } A_b19;
typedef struct { u8 p[0x70]; s32 n; A_b19 *a; } S_b19;
extern S_b19 D_800E2508_b19 asm("D_800E2508");
extern A_b19 *D_800A1258_b19 asm("D_800A1258");
void func_800B18F0(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b19.n; i++) {
        s32 f = D_800E2508_b19.a[i].f38;
        if (!(f & 0x1C020)) {
            if (f & 0x800000) {
                D_800A1258_b19 = &D_800E2508_b19.a[i];
                func_80094318(D_800E2508_b19.a[i].fD8);
                if ((D_800E2508_b19.a[i].f270 >> 11) & 1) {
                    func_80094318(D_800E2508_b19.a[i].fDC);
                }
            }
        }
    }
}

#define gte_SetRotMatrix_h19B8(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldclmv_h19B8(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 6(%0); lhu $14, 12(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_rtir_h19B8() __asm__ volatile ("nop; nop; mvmva 1, 0, 3, 3, 0")
#define gte_stclmv_h19B8(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 6(%0); sh $14, 12(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetTransMatrix_h19B8(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldlv0_h19B8(r0) __asm__ volatile ("lhu $13, 4(%0); lhu $12, 0(%0); sll $13, $13, 16; or $12, $12, $13; mtc2 $12, $0; lwc2 $1, 8(%0)" : : "r"(r0) : "$12", "$13")
#define gte_rt_h19B8() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlvnl_h19B8(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h19B8;
typedef struct { s32 x, y, z, w; } Vc_h19B8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h19B8;
typedef struct { u8 r, g, b, c; } Col_h19B8;
typedef struct { u8 p[0xAC]; u16 hAC, hAE, hB0; } O_h19B8;
typedef struct { Mt_h19B8 m; u8 p20[8]; s16 h28, h2A, h2C, h2E; Sv_h19B8 r30; u32 f38; s16 h3C, h3E, h40, h42, h44, h46; u8 p48[0x24]; s32 s6C, s70, s74; u8 p78[0x60]; O_h19B8 *oD8, *oDC; u8 pE0[0x164]; s16 h244; u8 p246[0x18]; s16 h25E; u8 p260[6]; s16 h266, h268; u8 p26A[6]; u32 w270; u8 p274[4]; } E_h19B8;
typedef struct { u8 p[0x70]; s32 n; E_h19B8 *e; } G_h19B8;
extern G_h19B8 D_800E2508_h19B8 asm("D_800E2508");
extern void RotMatrix_gte_h19B8(Sv_h19B8 *, Mt_h19B8 *) asm("RotMatrix_gte");
extern void func_80097854_h19B8(O_h19B8 *, s32, Sv_h19B8 **, Mt_h19B8 **) asm("func_80097854");
extern void func_800B0FD4_h19B8(Sv_h19B8 *) asm("func_800B0FD4");
extern void func_80096270_h19B8(O_h19B8 *, Vc_h19B8 *) asm("func_80096270");
extern void func_80096294_h19B8(O_h19B8 *, Sv_h19B8 *) asm("func_80096294");
void func_800B19B8(void) {
    Mt_h19B8 m, m2;
    Vc_h19B8 v;
    Sv_h19B8 s;
    Sv_h19B8 *ps;
    Mt_h19B8 *pm;
    s32 i, t0, t1, t2;

    for (i = 0; i < D_800E2508_h19B8.n; i++) {
        if (D_800E2508_h19B8.e[i].f38 & 0x1C020) continue;
        if (!(D_800E2508_h19B8.e[i].f38 & 0x800000)) continue;
        RotMatrix_gte_h19B8(&D_800E2508_h19B8.e[i].r30, &m);
        func_80097854_h19B8(D_800E2508_h19B8.e[D_800E2508_h19B8.e[i].h266].oD8, D_800E2508_h19B8.e[i].h268, &ps, &pm);
        m.t[0] = ps->x + D_800E2508_h19B8.e[i].h28;
        m.t[1] = ps->y + D_800E2508_h19B8.e[i].h2A;
        m.t[2] = ps->z + D_800E2508_h19B8.e[i].h2C;
        gte_SetRotMatrix_h19B8(pm);
        gte_ldclmv_h19B8(&m.m[0][0]);
        gte_rtir_h19B8();
        gte_stclmv_h19B8(&m2.m[0][0]);
        gte_ldclmv_h19B8(&m.m[0][1]);
        gte_rtir_h19B8();
        gte_stclmv_h19B8(&m2.m[0][1]);
        gte_ldclmv_h19B8(&m.m[0][2]);
        gte_rtir_h19B8();
        gte_stclmv_h19B8(&m2.m[0][2]);
        gte_SetTransMatrix_h19B8(pm);
        gte_ldlv0_h19B8(&m.t[0]);
        gte_rt_h19B8();
        gte_stlvnl_h19B8(&m2.t[0]);
        D_800E2508_h19B8.e[i].m = m2;
        v.x = m2.t[0] << 12;
        v.y = m2.t[1] << 12;
        v.z = m2.t[2] << 12;
        func_800B0FD4_h19B8(&s);
        func_80096270_h19B8(D_800E2508_h19B8.e[i].oD8, &v);
        func_80096294_h19B8(D_800E2508_h19B8.e[i].oD8, &s);
        t0 = D_800E2508_h19B8.e[i].s6C << 3;
        s.x = t0;
        t1 = D_800E2508_h19B8.e[i].s70 << 3;
        s.y = t1;
        t2 = D_800E2508_h19B8.e[i].s74 << 3;
        s.z = t2;
        D_800E2508_h19B8.e[i].oD8->hAC = s.x;
        D_800E2508_h19B8.e[i].oD8->hAE = s.y;
        D_800E2508_h19B8.e[i].oD8->hB0 = s.z;
        if ((D_800E2508_h19B8.e[i].w270 >> 11) & 1) {
            switch (D_800E2508_h19B8.e[i].h25E) {
            case 4:
                v.x = (D_800E2508_h19B8.e[i].h244 - D_800E2508_h19B8.e[i].h3E) << 12;
                break;
            case 16:
                v.z = (D_800E2508_h19B8.e[i].h244 - D_800E2508_h19B8.e[i].h46) << 12;
                break;
            case 8:
                v.y = (D_800E2508_h19B8.e[i].h244 - D_800E2508_h19B8.e[i].h42) << 12;
                break;
            }
            func_80096270_h19B8(D_800E2508_h19B8.e[i].oDC, &v);
            func_80096294_h19B8(D_800E2508_h19B8.e[i].oDC, &s);
            D_800E2508_h19B8.e[i].oDC->hAC = D_800E2508_h19B8.e[i].s6C;
            D_800E2508_h19B8.e[i].oDC->hAE = D_800E2508_h19B8.e[i].s70;
            D_800E2508_h19B8.e[i].oDC->hB0 = D_800E2508_h19B8.e[i].s74;
        }
    }
}

#define gte_ldopv1_h1E7C(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; lw $14, 8(%0); ctc2 $13, $2; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldopv2_h1E7C(r0) __asm__ volatile ("lwc2 $11, 8(%0); lwc2 $9, 0(%0); lwc2 $10, 4(%0)" : : "r"(r0))
#define gte_op12_h1E7C() __asm__ volatile ("nop; nop; op 1")
#define gte_stlvnl_h1E7C(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h1E7C;
typedef struct { s32 x, y, z, w; } Vc_h1E7C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1E7C;
typedef struct { u8 p[0xAC]; u16 hAC, hAE, hB0; } O_h1E7C;
typedef struct {
    Mt_h1E7C m; Sv_h1E7C v20; u8 p28[0x10]; u32 f38; union { s32 w3C; struct { s16 h3C, h3E; } h; } x; union { s32 w40; struct { s16 h40, h42; } h; } y; union { s32 w44; struct { s16 h44, h46; } h; } z;
    u8 p48[0x14]; Vc_h1E7C v5C; s32 s6C, s70, s74; u8 p78[0x60]; O_h1E7C *oD8, *oDC; u8 pE0[0x1C]; u16 hFC; u8 pFE[0x12]; s16 h110; u8 p112[0x132]; s16 h244; u8 p246[0x18]; s16 h25E; u8 p260[0x10];
    u32 q0 : 5, q5 : 1, q6 : 2, q8 : 1, q9 : 2, q11 : 1, q12 : 17, q29 : 1, q30 : 2; u32 w274;
} E_h1E7C;
typedef struct { Mt_h1E7C m; u8 p[0x70]; } Q_h1E7C;
typedef struct { u8 p[0x70]; s32 n; E_h1E7C *e; Q_h1E7C *q; } G_h1E7C;
typedef struct { u32 q0 : 1, q1 : 1, q2 : 5, q7 : 1, q8 : 24; } Fl_h1E7C;
extern G_h1E7C D_800E2508_h1E7C asm("D_800E2508");
extern Fl_h1E7C D_800E411C_h1E7C asm("D_800E411C");
extern s16 D_800E41D6_h1E7C asm("D_800E41D6");
extern s32 VectorNormal_h1E7C(Vc_h1E7C *, Vc_h1E7C *) asm("VectorNormal");
extern void OuterProduct12_h1E7C(Vc_h1E7C *, Vc_h1E7C *, Vc_h1E7C *) asm("OuterProduct12");
extern void MatrixNormal_h1E7C(Mt_h1E7C *, Mt_h1E7C *) asm("MatrixNormal");
extern void MatrixNormal_0_h1E7C(Mt_h1E7C *, Mt_h1E7C *) asm("MatrixNormal_0");
extern void MatrixNormal_1_h1E7C(Mt_h1E7C *, Mt_h1E7C *) asm("MatrixNormal_1");
extern void MatrixNormal_2_h1E7C(Mt_h1E7C *, Mt_h1E7C *) asm("MatrixNormal_2");
extern void MulMatrix_h1E7C(Mt_h1E7C *, Mt_h1E7C *) asm("MulMatrix");
extern s32 func_800B0928_h1E7C(s32, s32, s32) asm("func_800B0928");
extern void RotMatrix_gte_h1E7C(Sv_h1E7C *, Mt_h1E7C *) asm("RotMatrix_gte");
extern void func_800B0FD4_h1E7C(Sv_h1E7C *) asm("func_800B0FD4");
extern void func_80096270_h1E7C(O_h1E7C *, Vc_h1E7C *) asm("func_80096270");
extern void func_80096294_h1E7C(O_h1E7C *, Sv_h1E7C *) asm("func_80096294");
void func_800B1E7C(void) {
    Mt_h1E7C m2, m, m3;
    Vc_h1E7C v;
    Sv_h1E7C s, s1;
    Vc_h1E7C up, a, cr;
    Vc_h1E7C vec[3];
    Vc_h1E7C cr2, nn;
    Mt_h1E7C m4;
    s32 i, j, k, r, best, idx;
    E_h1E7C *e;

    for (i = 0; i < D_800E2508_h1E7C.n; i++) {
        e = (E_h1E7C *)(i * 0x278 + (u32)D_800E2508_h1E7C.e);
        if (e->f38 & 0x81C020) continue;
        m3.t[0] = m3.t[1] = m3.t[2] = 0;
        m.t[0] = m.t[1] = m.t[2] = 0;
        m2.t[0] = m2.t[1] = m2.t[2] = 0;
        if (!e->q5) {
            if (e->q8 == 1 || D_800E411C_h1E7C.q7 == 1) {
                up.x = 0;
                up.y = 0;
                up.z = 0x1000;
                gte_ldopv1_h1E7C(&up);
                gte_ldopv2_h1E7C(&e->v5C);
                gte_op12_h1E7C();
                gte_stlvnl_h1E7C(&cr);
                VectorNormal_h1E7C(&cr, &a);
                gte_ldopv1_h1E7C(&a);
                gte_ldopv2_h1E7C(&e->v5C);
                gte_op12_h1E7C();
                gte_stlvnl_h1E7C(&cr);
                VectorNormal_h1E7C(&cr, &up);
                m3.m[0][0] = a.x;
                m3.m[0][1] = a.y;
                m3.m[0][2] = a.z;
                m3.m[1][0] = e->v5C.x;
                m3.m[1][1] = e->v5C.y;
                m3.m[1][2] = e->v5C.z;
                m3.m[2][0] = up.x;
                m3.m[2][1] = up.y;
                m3.m[2][2] = up.z;
                MatrixNormal_h1E7C(&m3, &m);
                if (D_800E41D6_h1E7C == 0 && !D_800E2508_h1E7C.e[i].q29) {
                    for (j = 0; j < 3; j++) {
                        for (k = 0; k < 3; k++) {
                            m.m[j][k] = func_800B0928_h1E7C(D_800E2508_h1E7C.q[i].m.m[j][k], m.m[j][k], 0xAA);
                        }
                    }
                }
                {
                E_h1E7C *f = (E_h1E7C *)(i * 0x278 + (u32)D_800E2508_h1E7C.e);
                f->q29 = 0;
                D_800E2508_h1E7C.q[i].m = m;
                for (j = 0; j < 3; j++) {
                    vec[j].x = m.m[j][0];
                    vec[j].y = m.m[j][1];
                    vec[j].z = m.m[j][2];
                }
                }
                best = -1;
                idx = -1;
                OuterProduct12_h1E7C(&vec[0], &vec[1], &cr2);
                r = VectorNormal_h1E7C(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 2;
                }
                OuterProduct12_h1E7C(&vec[1], &vec[2], &cr2);
                r = VectorNormal_h1E7C(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 0;
                }
                OuterProduct12_h1E7C(&vec[0], &vec[2], &cr2);
                if (VectorNormal_h1E7C(&cr2, &nn) > best) {
                    idx = 1;
                }
                switch (idx) {
                case 0:
                    m4.m[1][0] = vec[1].x;
                    m4.m[1][1] = vec[1].y;
                    m4.m[1][2] = vec[1].z;
                    m4.m[2][0] = vec[2].x;
                    m4.m[2][1] = vec[2].y;
                    m4.m[2][2] = vec[2].z;
                    MatrixNormal_1_h1E7C(&m4, &m);
                    break;
                case 1:
                    m4.m[0][0] = vec[0].x;
                    m4.m[0][1] = vec[0].y;
                    m4.m[0][2] = vec[0].z;
                    m4.m[2][0] = vec[2].x;
                    m4.m[2][1] = vec[2].y;
                    m4.m[2][2] = vec[2].z;
                    MatrixNormal_2_h1E7C(&m4, &m);
                    break;
                case 2:
                    m4.m[0][0] = vec[0].x;
                    m4.m[0][1] = vec[0].y;
                    m4.m[0][2] = vec[0].z;
                    m4.m[1][0] = vec[1].x;
                    m4.m[1][1] = vec[1].y;
                    m4.m[1][2] = vec[1].z;
                    MatrixNormal_0_h1E7C(&m4, &m);
                    break;
                }
                {
                Sv_h1E7C *p = &((E_h1E7C *)(i * 0x278 + (u32)D_800E2508_h1E7C.e))->v20;
                s.x = p->x;
                s.y = p->y;
                s.z = p->z;
                }
                s1.x = 0;
                s1.y = D_800E2508_h1E7C.e[i].hFC - 0x800;
                s1.z = 0;
                RotMatrix_gte_h1E7C(&s1, &m3);
                MulMatrix_h1E7C(&m, &m3);
            } else {
                {
                Sv_h1E7C *p = &((E_h1E7C *)(i * 0x278 + (u32)D_800E2508_h1E7C.e))->v20;
                s.x = p->x;
                s.y = p->y;
                s.z = p->z;
                }
                s1.x = 0;
                s1.y = D_800E2508_h1E7C.e[i].hFC;
                s1.z = 0;
                RotMatrix_gte_h1E7C(&s1, &m);
            }
        } else {
            func_800B0FD4_h1E7C(&s);
            s1.x = D_800E2508_h1E7C.e[i].v20.x;
            s1.y = D_800E2508_h1E7C.e[i].hFC;
            s1.z = D_800E2508_h1E7C.e[i].v20.z;
            RotMatrix_gte_h1E7C(&s1, &m);
        }
        D_800E2508_h1E7C.e[i].m = m;
        v.x = D_800E2508_h1E7C.e[i].x.w3C >> 4;
        v.y = (D_800E2508_h1E7C.e[i].y.w40 >> 4) + (D_800E2508_h1E7C.e[i].h110 << 12);
        v.z = D_800E2508_h1E7C.e[i].z.w44 >> 4;
        func_80096270_h1E7C(D_800E2508_h1E7C.e[i].oD8, &v);
        func_80096294_h1E7C(D_800E2508_h1E7C.e[i].oD8, &s);
        D_800E2508_h1E7C.e[i].oD8->hAC = D_800E2508_h1E7C.e[i].s6C;
        D_800E2508_h1E7C.e[i].oD8->hAE = D_800E2508_h1E7C.e[i].s70;
        D_800E2508_h1E7C.e[i].oD8->hB0 = D_800E2508_h1E7C.e[i].s74;
        if (D_800E2508_h1E7C.e[i].q11) {
            switch (D_800E2508_h1E7C.e[i].h25E) {
            case 4:
                v.x = (D_800E2508_h1E7C.e[i].h244 - D_800E2508_h1E7C.e[i].x.h.h3E) << 12;
                break;
            case 16:
                v.z = (D_800E2508_h1E7C.e[i].h244 - D_800E2508_h1E7C.e[i].z.h.h46) << 12;
                break;
            case 8:
                v.y = (D_800E2508_h1E7C.e[i].h244 - D_800E2508_h1E7C.e[i].y.h.h42) << 12;
                break;
            }
            func_80096270_h1E7C(D_800E2508_h1E7C.e[i].oDC, &v);
            func_80096294_h1E7C(D_800E2508_h1E7C.e[i].oDC, &s);
            D_800E2508_h1E7C.e[i].oDC->hAC = D_800E2508_h1E7C.e[i].s6C;
            D_800E2508_h1E7C.e[i].oDC->hAE = D_800E2508_h1E7C.e[i].s70;
            D_800E2508_h1E7C.e[i].oDC->hB0 = D_800E2508_h1E7C.e[i].s74;
        }
    }
}

typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0x42 - 0x3C]; s16 h42; u8 p2[0x7C - 0x44]; s32 f7C; u8 p3[0xD8 - 0x80]; s32 fD8; s32 fDC; u8 p4[0x10E - 0xE0]; s16 h10E; u8 p5[0x242 - 0x110]; s16 h242; u8 p6[0x270 - 0x244]; u32 f270; u32 f274; } A_b26;
typedef struct { u8 p[0x70]; s32 n; A_b26 *a; } S_b26;
extern S_b26 D_800E2508_b26 asm("D_800E2508");
extern s16 D_1F800010_b26 asm("D_1F800010");
void func_800B2690(void) {
    s32 i;
    s32 v;
    s16 s;
    s32 w;
    for (i = 0; i < D_800E2508_b26.n; i++) {
        if (!(D_800E2508_b26.a[i].f38 & 0x1C020)) {
            if (D_800E2508_b26.a[i].f7C & 0xC000) {
                if (D_800E2508_b26.a[i].h242 == D_800E2508_b26.a[i].h42) {
                    v = 0;
                } else {
                    if (D_800E2508_b26.a[i].h42 < D_800E2508_b26.a[i].h242) {
                        v = (D_1F800010_b26 * (D_800E2508_b26.a[i].h10E << 6)) / 4096;
                    } else {
                        v = -(D_1F800010_b26 * (D_800E2508_b26.a[i].h10E << 6)) / 4096;
                    }
                }
                w = D_800E2508_b26.a[i].h42;
                D_800E2508_b26.a[i].h242 = w;
            } else {
                if (!((D_800E2508_b26.a[i].f270 >> 10) & 1)) {
                    v = (D_1F800010_b26 * (D_800E2508_b26.a[i].h10E << 6)) / 4096;
                } else {
                    v = -(D_1F800010_b26 * (D_800E2508_b26.a[i].h10E << 6)) / 4096;
                }
            }
            s = v;
            func_80096354(D_800E2508_b26.a[i].fD8, s);
            if ((D_800E2508_b26.a[i].f270 >> 11) & 1) {
                func_80096354(D_800E2508_b26.a[i].fDC, s);
            }
        }
    }
}

s32 func_800B2864(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg0) {
    case 0:
    case 1:
        if (arg1 == 0xC) {
            return arg2 + 0x12E;
        }
        if (arg1 == 0x19) {
            return arg2 + 0x1BB;
        }
        if (arg0 == 0) {
            return arg2 + 0x102;
        }
        return arg2 + 0x12A;
    case 2:
        return arg2 + 0x12C;
    case 3:
        return arg2;
    case 4:
        return arg2 + 2;
    }
    return 0;
}

typedef struct { u8 p[0x3E]; s16 h3E, h40, h42, h44, h46; u8 p1[0x40]; s32 w88; u8 p2[0x8A]; s16 h116; u8 p3[0x142]; s16 h25A[2]; u8 p4[0x15]; u8 b273; u8 p5[4]; } Pp_h28E0;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x48C]; s16 h6AA, h6AC, h6AE; s32 w6B0, w6B4; u8 p2[8]; s16 h6C0[4]; } Gs_h28E0;
extern Gs_h28E0 D_800E3A50_h28E0 asm("D_800E3A50");
extern Pp_h28E0 *D_800E257C_h28E0 asm("D_800E257C");
extern s32 func_800B2864_h28E0(s32, s32, s32) asm("func_800B2864");
extern s32 func_800AF46C_h28E0(s32, s32, s32) asm("func_800AF46C");
extern s16 D_800E4118_h28E0 asm("D_800E4118");
extern s32 D_800E63E0_h28E0 asm("D_800E63E0");
extern void func_800AB5A8_h28E0(s32, s32, s32, s32) asm("func_800AB5A8");
void func_800B28E0(s32 a, s32 b, s32 c) {
    s32 k, v, d, n, lo, hi;

    if (c == D_800E3A50_h28E0.h21C || (D_800E257C_h28E0[c].b273 & 1)) {
        if (a & 0x30) {
            s32 t0 = D_800E257C_h28E0[c].h25A[((a >> 4) - 1) & 1];
            if (t0 == 0xFF) {
                s32 t = D_800E3A50_h28E0.h6C0[b & 3];
                if (t == 0xFF) {
                    return;
                }
                if (D_800E257C_h28E0[c].h116 == -1) {
                    return;
                }
                k = func_800B2864_h28E0(t, D_800E257C_h28E0[c].h116 & 0x3F, a & 1);
            } else {
                k = t0;
            }
            v = (D_800E257C_h28E0[c].w88 * 0x6666 >> 16) + 0x40;
            if (v > 0xFF) {
                v = 0xFF;
            }
            if (v < 0) {
                v = 0;
            }
            d = func_800AF46C_h28E0(D_800E257C_h28E0[c].h3E, D_800E3A50_h28E0.h6AA - D_800E257C_h28E0[c].h42, D_800E3A50_h28E0.h6AC - D_800E257C_h28E0[c].h46);
            hi = D_800E3A50_h28E0.w6B4;
            lo = D_800E3A50_h28E0.w6B0;
            n = 0;
            if (hi >= d) {
                if (d < lo) {
                    n = 0x7F;
                } else {
                    s32 r = hi - lo;
                    s32 e = d - lo;
                    if (r == 0) {
                        r = 1;
                    }
                    n = e * (0x800000 / r) >> 16;
                    if (n >= 0x80) {
                        n = 0x7F;
                    }
                    n = 0x7F - n;
                }
            }
            n = n * ((D_800E4118_h28E0 << 16) / 128) >> 16;
            func_800AB5A8_h28E0(k, 1 << ((D_800E63E0_h28E0 & 1) + 6), v, n);
            D_800E63E0_h28E0++;
        }
    }
}

#define gte_SetRotMatrix_h2B3C(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h2B3C(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s32 x, y, z, w; } Vc_h2B3C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h2B3C;
typedef struct { u8 p[0x30]; u8 r, g, b, c; u8 q[0x4C]; s16 h80, h82; u8 s[0xA2]; s16 h126; } O_h2B3C;
typedef struct {
    u8 p0[0x38]; u32 f38; s16 h3C, h3E, h40, h42, h44, h46; u8 p48[0x34]; u32 w7C; u8 p80[0x38]; s32 wB8; u8 pBC[0x1C]; O_h2B3C *oD8, *oDC;
    u8 pE0[2]; s16 hE2, hE4; u8 pE6[0xE]; s16 hF4; u8 pF6[6]; u16 hFC; u8 pFE[0x160]; s16 h25E; u8 p260[2]; s16 h262; u8 p264[0xC];
    u32 q0 : 11, q11 : 1, q12 : 10, q22 : 1, q23 : 1, q24 : 2, q26 : 1, q27 : 1, q28 : 2, q30 : 1, q31 : 1; u32 r0 : 8, r8 : 2, r10 : 1, r11 : 1, r12 : 20;
} E_h2B3C;
typedef struct { u8 p[0x70]; s32 n; E_h2B3C *e; } G_h2B3C;
typedef struct { u8 r, g, b, c; } Col_h2B3C;
typedef struct { u8 p[0x27A]; u16 h27A[4]; u8 q[0x12]; Col_h2B3C c294; u8 r[0x60]; s32 w2F8; } C_h2B3C;
extern G_h2B3C D_800E2508_h2B3C asm("D_800E2508");
extern C_h2B3C D_800E3A50_h2B3C asm("D_800E3A50");
extern Mt_h2B3C * D_800A1274_h2B3C asm("D_800A1274");
extern u8 D_800E5048_h2B3C asm("D_800E5048");
extern u16 D_800E4180_h2B3C asm("D_800E4180");
extern s32 D_800E63D0_h2B3C asm("D_800E63D0");
extern s32 D_800E63D4_h2B3C asm("D_800E63D4");
extern s32 D_800E63D8_h2B3C asm("D_800E63D8");
extern s32 D_800E156C_h2B3C[] asm("D_800E156C");
extern s32 D_800E1554_h2B3C[] asm("D_800E1554");
extern void func_800AFAF8_h2B3C(s32, s32, s32, s32, s32) asm("func_800AFAF8");
extern void func_8009789C_h2B3C(O_h2B3C *, s32, Vc_h2B3C *) asm("func_8009789C");
extern void func_80096190_h2B3C(O_h2B3C *, s32) asm("func_80096190");
extern void func_800961A4_h2B3C(O_h2B3C *, s32) asm("func_800961A4");
extern void func_800B28E0_h2B3C(s32, s32, s32) asm("func_800B28E0");
extern void func_80096178_h2B3C(O_h2B3C *, s32) asm("func_80096178");
extern void func_80094118_h2B3C(O_h2B3C *, u32 *) asm("func_80094118");
void func_800B2B3C_h2B3C(u32 *ot) asm("func_800B2B3C");
void func_800B2B3C_h2B3C(u32 *ot) {
    Vc_h2B3C v;
    s32 i, j, k, a, b, f, m;

    for (i = 0; i < D_800E2508_h2B3C.n; i++) {
        if (D_800E2508_h2B3C.e[i].f38 & 0x10C020) continue;
        if (D_800E2508_h2B3C.e[i].w7C & 0x60000) {
            D_800E2508_h2B3C.e[i].oD8->h82 = D_800E3A50_h2B3C.h27A[(D_800E2508_h2B3C.e[i].w7C & 0x60000) >> 17];
            D_800E2508_h2B3C.e[i].oD8->h80 = D_800E3A50_h2B3C.w2F8;
            D_800E2508_h2B3C.e[i].oD8->r = D_800E3A50_h2B3C.c294.r;
            D_800E2508_h2B3C.e[i].oD8->g = D_800E3A50_h2B3C.c294.g;
            D_800E2508_h2B3C.e[i].oD8->b = D_800E3A50_h2B3C.c294.b;
            f = 1;
            a = 1;
            b = 1;
            if (!D_800E2508_h2B3C.e[i].q22) {
                if (D_800E2508_h2B3C.e[i].hF4 == D_800E2508_h2B3C.e[i].hE4 || D_800E2508_h2B3C.e[i].hF4 == D_800E2508_h2B3C.e[i].hE2) {
                    m = 3;
                } else {
                    m = 15;
                }
                if (D_800E2508_h2B3C.e[i].oD8->h82 - D_800E2508_h2B3C.e[i].h42 < -40) {
                    if (!(D_800E2508_h2B3C.e[i].h262 & m)) {
                        func_800AFAF8_h2B3C(D_800E2508_h2B3C.e[i].h3E, D_800E2508_h2B3C.e[i].oD8->h82, D_800E2508_h2B3C.e[i].h46, D_800E2508_h2B3C.e[i].hFC, D_800E63D0_h2B3C);
                    }
                } else {
                    k = D_800E2508_h2B3C.e[i].oD8->h126;
                    for (j = 0; j < 4; j++) {
                        if (k & 1) {
                            func_8009789C_h2B3C(D_800E2508_h2B3C.e[i].oD8, D_800E156C_h2B3C[j], &v);
                            func_800AFAF8_h2B3C(v.x, D_800E2508_h2B3C.e[i].h42, v.z, D_800E2508_h2B3C.e[i].hFC, D_800E63D4_h2B3C);
                        }
                        k >>= 1;
                    }
                }
                D_800E2508_h2B3C.e[i].h262++;
            }
            if (D_800E2508_h2B3C.e[i].q11) {
                func_80096190_h2B3C(D_800E2508_h2B3C.e[i].oDC, 8);
            }
        } else {
            D_800E2508_h2B3C.e[i].oD8->h80 = 0;
            D_800E2508_h2B3C.e[i].oD8->h82 = 0;
            f = 0;
            if (D_800E2508_h2B3C.e[i].q11) {
                D_800E2508_h2B3C.e[i].oDC->h80 = 0;
                D_800E2508_h2B3C.e[i].oDC->h82 = 0;
            }
            if (!D_800E2508_h2B3C.e[i].q23) {
                k = D_800E2508_h2B3C.e[i].oD8->h126;
                for (j = 0; j < 4; j++) {
                    if (k & 1) {
                        func_8009789C_h2B3C(D_800E2508_h2B3C.e[i].oD8, D_800E156C_h2B3C[j], &v);
                        func_800AFAF8_h2B3C(v.x, D_800E2508_h2B3C.e[i].h42, v.z, D_800E2508_h2B3C.e[i].hFC, D_800E63D8_h2B3C);
                    }
                    k >>= 1;
                }
            }
            if (D_800E2508_h2B3C.e[i].q11) {
                func_800961A4_h2B3C(D_800E2508_h2B3C.e[i].oDC, 8);
                func_800961A4_h2B3C(D_800E2508_h2B3C.e[i].oDC, 4);
                func_800961A4_h2B3C(D_800E2508_h2B3C.e[i].oDC, 16);
                func_80096190_h2B3C(D_800E2508_h2B3C.e[i].oDC, D_800E2508_h2B3C.e[i].h25E);
                a = 0;
                b = 3;
            } else {
                b = 0;
                a = 0;
            }
            if (D_800E2508_h2B3C.e[i].q27) {
                a = 4;
            }
        }
        if (D_800E2508_h2B3C.e[i].q30) {
            switch (D_800E2508_h2B3C.e[i].r0) {
            case 2:
                func_80096190_h2B3C(D_800E2508_h2B3C.e[i].oD8, 0x40);
                break;
            case 3:
                func_80096190_h2B3C(D_800E2508_h2B3C.e[i].oD8, 0x20);
                break;
            }
            a = 5;
        }
        if (!(D_800E2508_h2B3C.e[i].w7C & 0xC000)) {
            func_800B28E0_h2B3C(D_800E2508_h2B3C.e[i].oD8->h126, f, i);
        }
        D_800E2508_h2B3C.e[i].oD8->h126 = 0;
        if (D_800E2508_h2B3C.e[i].r10) {
            func_80096190_h2B3C(D_800E2508_h2B3C.e[i].oD8, 0x100);
        }
        if (D_800E5048_h2B3C == 1 && (D_800E2508_h2B3C.e[i].r11 == 1 || (D_800E4180_h2B3C & 0x40))) continue;
        gte_SetRotMatrix_h2B3C(D_800A1274_h2B3C);
        gte_SetTransMatrix_h2B3C(D_800A1274_h2B3C);
        func_80096178_h2B3C(D_800E2508_h2B3C.e[i].oD8, D_800E1554_h2B3C[a]);
        func_80094118_h2B3C(D_800E2508_h2B3C.e[i].oD8, ot + D_800E2508_h2B3C.e[i].wB8);
        if (D_800E2508_h2B3C.e[i].q11 && !D_800E2508_h2B3C.e[i].q26) {
            gte_SetRotMatrix_h2B3C(D_800A1274_h2B3C);
            gte_SetTransMatrix_h2B3C(D_800A1274_h2B3C);
            func_80096178_h2B3C(D_800E2508_h2B3C.e[i].oDC, D_800E1554_h2B3C[b]);
            func_80094118_h2B3C(D_800E2508_h2B3C.e[i].oDC, ot + D_800E3A50_h2B3C.w2F8 + D_800E2508_h2B3C.e[i].wB8);
        }
    }
}

typedef struct { u8 p[0x100]; s32 f100; } M_b32;
typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; M_b32 *fD8; s32 fDC; u8 r[0x270 - 0xE0]; u32 f270; u8 s[4]; } A_b32;
typedef struct { u8 p[0x70]; s32 n; A_b32 *a; } S_b32;
extern S_b32 D_800E2508_b32 asm("D_800E2508");
extern A_b32 *D_800A1258_b32 asm("D_800A1258");
void func_800B323C(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b32.n; i++) {
        if (!(D_800E2508_b32.a[i].f38 & 0x1C020) && D_800E2508_b32.a[i].fD8->f100 != 0) {
            D_800A1258_b32 = &D_800E2508_b32.a[i];
            if ((D_800E2508_b32.a[i].f270 >> 11) & 1) {
                func_8009B1A0(D_800E2508_b32.a[i].fDC);
            }
            func_8009B1A0(D_800E2508_b32.a[i].fD8);
        }
    }
}

typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; s32 fDC; u8 r[0x270 - 0xE0]; u32 f270; u8 s[4]; } A_b33;
typedef struct { u8 p[0x70]; s32 n; A_b33 *a; } S_b33;
extern S_b33 D_800E2508_b33 asm("D_800E2508");
void func_800B3310(void) {
    s32 i;
    for (i = 0; i < D_800E2508_b33.n; i++) {
        if (!(D_800E2508_b33.a[i].f38 & 0x1C020)) {
            func_80096888(D_800E2508_b33.a[i].fD8);
            if ((D_800E2508_b33.a[i].f270 >> 11) & 1) {
                func_80096888(D_800E2508_b33.a[i].fDC);
            }
        }
    }
}

typedef struct { u8 p0[0x18]; s16 h18; u8 p1[0x22 - 0x1A]; s16 h22; s16 h24; } M_b33;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_b33 *m0; s32 fDC; u8 p2[0xE2 - 0xE0]; s16 hE2; s16 hE4; u8 p3[0xE8 - 0xE6]; s16 hE8; u8 p4[0xF4 - 0xEA]; s16 hF4; u8 p5[0x246 - 0xF6]; s16 h246; u8 p6[0x24C - 0x248]; s16 h24C; u8 p7[0x274 - 0x24E]; u32 f274; } A_b33x;
typedef struct { u8 p[0x70]; s32 n; A_b33x *a; } S_b33x;
extern S_b33x D_800E2508_b33x asm("D_800E2508");
extern u16 D_800E1550_b33x asm("D_800E1550");
void func_800B33CC(void) {
    s32 i;
    s32 odd;
    odd = D_800E1550_b33x & 1;
    for (i = 0; i < D_800E2508_b33x.n; i++) {
        if (D_800E2508_b33x.a[i].f38 & 0xC020) {
            continue;
        }
        if ((i & 1) == odd || D_800E2508_b33x.a[i].hF4 == D_800E2508_b33x.a[i].hE2 || D_800E2508_b33x.a[i].hF4 == D_800E2508_b33x.a[i].hE4 || D_800E2508_b33x.a[i].m0->h24 != 0) {
            D_800E2508_b33x.a[i].f38 &= ~0x20000;
        } else {
            D_800E2508_b33x.a[i].f38 |= 0x20000;
        }
        if (D_800E2508_b33x.a[i].hF4 == D_800E2508_b33x.a[i].hE8) {
            D_800E2508_b33x.a[i].m0->h22 = 0;
            if (D_800E2508_b33x.a[i].h24C != D_800E2508_b33x.a[i].m0->h18) {
                D_800E2508_b33x.a[i].h24C = D_800E2508_b33x.a[i].m0->h18;
            } else if (D_800E2508_b33x.a[i].h246) {
                D_800E2508_b33x.a[i].f38 |= 0x10000;
                D_800E2508_b33x.a[i].h246--;
                goto skip;
            } else {
                D_800E2508_b33x.a[i].h246 = (rand() & 0x3F) + 0x40;
                D_800E2508_b33x.a[i].m0->h18 = 0;
                D_800E2508_b33x.a[i].h24C = -1;
            }
        }
        D_800E2508_b33x.a[i].f38 &= ~0x10000;
    skip:
        if ((D_800E2508_b33x.a[i].f274 >> 9) & 1) {
            D_800E2508_b33x.a[i].f38 &= ~0x20000;
        }
    }
}

extern void *D_800A1274;
extern u8 D_800E253C[];
extern u16 D_800E1550;
void func_800B0FF4(void);
void func_800B33CC(void);
void func_800B1E7C(void);
void func_800B2690(void);
void func_800B323C(void);
void func_800B3310(void);
void func_800B16B0(void);
void func_800B1834(void);
void func_800B19B8(void);
void func_800B176C(void);
void func_800B18F0(void);
void func_80098694(s32, s32);
void func_800B2B3C(s32);
void func_80098720(void);
void func_800B35F8(s32 a) {
    D_800A1274 = D_800E253C;
    func_800B0FF4();
    func_800B33CC();
    func_800B1E7C();
    func_800B2690();
    func_800B323C();
    func_800B3310();
    func_800B16B0();
    func_800B1834();
    func_800B19B8();
    func_800B176C();
    func_800B18F0();
    func_80098694(0x800, 0);
    func_800B2B3C(a);
    func_80098720();
    D_800E1550++;
}

#define gte_ldsxy3_h36A8(r0, r1, r2) __asm__ volatile ("mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_nclip_h36A8() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h36A8(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldsxy0_h36A8(r0) __asm__ volatile ("mtc2 %0, $12" : : "r"(r0))
#define gte_ldsxy1_h36A8(r0) __asm__ volatile ("mtc2 %0, $13" : : "r"(r0))
typedef struct { u8 p0[0x38]; u32 w38; s32 w3C, w40, w44, w48, w4C, w50, w54; u8 p1[0x34]; s32 w8C, w90, w94, w98; u8 p2[0x1DC]; } Ob_h36A8;
typedef struct { u8 p[0x70]; s32 n; Ob_h36A8 *o; } Fd_h36A8;
extern Fd_h36A8 D_800E2508_h36A8 asm("D_800E2508");

s32 func_800B36A8(s32 a) {
    s32 t;
    s32 i, xy;
    s32 x, z;

    x = (D_800E2508_h36A8.o[a].w3C + D_800E2508_h36A8.o[a].w4C) >> 16;
    z = (D_800E2508_h36A8.o[a].w44 + D_800E2508_h36A8.o[a].w54) >> 16;
    xy = (z << 16) + x;
    for (i = 0; i < D_800E2508_h36A8.n; i++) {
        if (!(D_800E2508_h36A8.o[i].w38 & 0x400050) && i != a && (D_800E2508_h36A8.o[i].w38 & 0x200)) {
            gte_ldsxy3_h36A8(D_800E2508_h36A8.o[i].w8C, D_800E2508_h36A8.o[i].w90, xy);
            gte_nclip_h36A8();
            gte_stopz_h36A8(&t);
            gte_ldsxy0_h36A8(D_800E2508_h36A8.o[i].w90);
            gte_ldsxy1_h36A8(D_800E2508_h36A8.o[i].w94);
            gte_nclip_h36A8();
            if (t > 0) continue;
            gte_stopz_h36A8(&t);
            gte_ldsxy0_h36A8(D_800E2508_h36A8.o[i].w94);
            gte_ldsxy1_h36A8(D_800E2508_h36A8.o[i].w98);
            gte_nclip_h36A8();
            if (t > 0) continue;
            gte_stopz_h36A8(&t);
            gte_ldsxy0_h36A8(D_800E2508_h36A8.o[i].w98);
            gte_ldsxy1_h36A8(D_800E2508_h36A8.o[i].w8C);
            gte_nclip_h36A8();
            if (t > 0) continue;
            gte_stopz_h36A8(&t);
            if (t <= 0) return -1;
        }
    }
    return 0;
}

#define gte_ldlvl_h3864(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_sqr0_h3864() __asm__ volatile ("nop; nop; sqr 0")
#define gte_stlvnl_h3864(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldsxy3_h3864(r0, r1, r2) __asm__ volatile ("mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_nclip_h3864() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h3864(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldsxy0_h3864(r0) __asm__ volatile ("mtc2 %0, $12" : : "r"(r0))
#define gte_ldsxy1_h3864(r0) __asm__ volatile ("mtc2 %0, $13" : : "r"(r0))
typedef struct { s32 x, y, z, w; } Vc_h3864;
typedef struct {
    u8 p0[0x38]; u32 f38; s32 w3C, w40, w44, w48; Vc_h3864 v4C; u8 p5C[0x20]; u32 w7C; s32 w80, w84, w88, w8C, w90, w94, w98; u8 p9C[0x5C]; u16 hF8, hFA, hFC, hFE; s16 h100, h102, h104, h106; u8 p108[4]; u16 h10C; u8 p10E[4]; s16 h112;
    u8 p114[0x15C]; u32 q0 : 1, q1 : 1, q2 : 14, q16 : 1, q17 : 1, q18 : 1, q19 : 1, q20 : 1, q21 : 1, q22 : 10; u32 w274;
} E_h3864;
typedef struct { u8 p[0xC]; u8 bC, bD; } K_h3864;
typedef struct { u8 p[0x5C]; K_h3864 *w5C; s32 w60; s32 *w64; u8 q[8]; s32 n; E_h3864 *e; } G_h3864;
typedef struct { u8 p[0x21C]; s16 h21C; u8 q[0xE0]; s16 h2FE; u8 r[0x3CC]; u32 q0 : 1, q1 : 1, q2 : 30; } C_h3864;
extern G_h3864 D_800E2508_h3864 asm("D_800E2508");
extern C_h3864 D_800E3A50_h3864 asm("D_800E3A50");
extern s32 D_800E14D4_h3864 asm("D_800E14D4");
extern s32 D_800E14D0_h3864 asm("D_800E14D0");
extern s32 D_800E14D8_h3864 asm("D_800E14D8");
extern s32 D_800E14E0_h3864 asm("D_800E14E0");
extern s32 D_800E14DC_h3864 asm("D_800E14DC");
extern s32 func_80025114_h3864(s32) asm("func_80025114");
extern s32 func_80025044_h3864(s32) asm("func_80025044");
extern s32 func_800AF694_h3864(E_h3864 *, s32, s32) asm("func_800AF694");
extern void func_800B0FE4_h3864(Vc_h3864 *) asm("func_800B0FE4");
extern void func_800B035C_h3864(s32, s32, s32, s32) asm("func_800B035C");
extern s32 func_800B36A8_h3864(s32) asm("func_800B36A8");
void func_800B3864(void) {
    Vc_h3864 d, d2;
    Vc_h3864 un[2]; /* FAKE: unused, only sizes the stack frame */
    Vc_h3864 v;
    s32 op;
    s32 i, p, x, z, y, y2, xz, n;
    s32 a0, a1, b, ang, s0;
    u32 fl;

    D_800E14D4_h3864 = -1;
    D_800E14D0_h3864 = -1;
    D_800E14D8_h3864 = -1;
    D_800E14E0_h3864 = -1;
    D_800E14DC_h3864 = -1;
    p = D_800E3A50_h3864.h21C;
    n = D_800E2508_h3864.n;
    for (i = 0; i < n; i++) {
        D_800E2508_h3864.e[i].w84 = D_800E2508_h3864.e[i].w80;
        if (D_800E2508_h3864.e[i].f38 & 0x50) continue;
        a0 = D_800E2508_h3864.e[i].w7C;
        ang = D_800E2508_h3864.e[i].hF8;
        if ((a0 & 0x800) && !D_800E2508_h3864.e[i].q18 && !(i == p && D_800E3A50_h3864.q1 == 1) && (!(D_800E2508_h3864.e[i].f38 & 0x40) || D_800E2508_h3864.e[i].q19)) {
            a1 = a0 & 0x700;
            a1 <<= 1;
            b = a1 & 0xFFF;
            s0 = D_800E3A50_h3864.h2FE * 12;
            D_800E2508_h3864.e[i].v4C.x += func_80025114_h3864(b) * s0;
            D_800E2508_h3864.e[i].v4C.z -= func_80025044_h3864(b) * s0;
            ang = a1;
            if (!(D_800E2508_h3864.e[i].hF8 & 0x8000)) {
                if (!D_800E2508_h3864.e[i].q1) {
                    s0 = D_800E2508_h3864.e[i].h10C;
                } else {
                    s0 = D_800E2508_h3864.e[i].h10C * 2 + (D_800E2508_h3864.e[i].h10C >> 1);
                }
                D_800E2508_h3864.e[i].v4C.x += func_80025114_h3864(D_800E2508_h3864.e[i].hF8 & 0xFFF) * s0;
                D_800E2508_h3864.e[i].v4C.z -= func_80025044_h3864(D_800E2508_h3864.e[i].hF8 & 0xFFF) * s0;
                D_800E2508_h3864.e[i].hFA = D_800E2508_h3864.e[i].hF8;
            }
        } else if (!(ang & 0x8000)) {
            a0 = ang & 0xFFF;
            if (!D_800E2508_h3864.e[i].q1) {
                s0 = D_800E2508_h3864.e[i].h10C;
            } else {
                s0 = D_800E2508_h3864.e[i].h10C * 2 + (D_800E2508_h3864.e[i].h10C >> 1);
            }
            D_800E2508_h3864.e[i].v4C.x += func_80025114_h3864(a0) * s0;
            D_800E2508_h3864.e[i].v4C.z -= func_80025044_h3864(a0) * s0;
            D_800E2508_h3864.e[i].hFA = ang;
        } else {
            ang = D_800E2508_h3864.e[i].hFA;
        }
        if (D_800E2508_h3864.e[i].w7C & 0x1000) {
            D_800E2508_h3864.e[i].v4C.x >>= 1;
            D_800E2508_h3864.e[i].v4C.z >>= 1;
        }
        if (i == p) {
            Vc_h3864 *q = &((E_h3864 *)(i * 0x278 + (u32)D_800E2508_h3864.e))->v4C;
            v.x = q->x;
            v.y = q->y;
            v.z = q->z;
        }
        if (D_800E2508_h3864.e[i].v4C.x != 0 || D_800E2508_h3864.e[i].v4C.y != 0 || D_800E2508_h3864.e[i].v4C.z != 0) {
            if (func_800AF694_h3864(&D_800E2508_h3864.e[i], ang, i)) {
                func_800B0FE4_h3864(&D_800E2508_h3864.e[i].v4C);
            } else {
                D_800E2508_h3864.e[i].q16 = 1;
            }
        }
        D_800E2508_h3864.e[i].hF8 |= 0x8000;
    }
    s0 = 0;
    y = (D_800E2508_h3864.e[p].w40 + D_800E2508_h3864.e[p].v4C.y) >> 16;
    y2 = (y - D_800E2508_h3864.e[p].h102) << 16;
    x = (D_800E2508_h3864.e[p].w3C + D_800E2508_h3864.e[p].v4C.x) >> 16;
    z = (D_800E2508_h3864.e[p].w44 + D_800E2508_h3864.e[p].v4C.z) >> 16;
    xz = (z << 16) + x;
    for (i = 0; i < n; i++) {
        if (i == p) continue;
        fl = D_800E2508_h3864.e[i].f38;
        if (fl & 0x10) goto move;
        if (!(fl & 0x100)) goto move;
        if (D_800E2508_h3864.e[i].w40 >= y2 && (D_800E2508_h3864.e[i].w40 >> 16) - D_800E2508_h3864.e[i].h102 <= y) {
            if (!(fl & 0x200)) {
                d.x = ((D_800E2508_h3864.e[i].w3C + D_800E2508_h3864.e[i].v4C.x) >> 16) - x;
                d.z = ((D_800E2508_h3864.e[i].w44 + D_800E2508_h3864.e[i].v4C.z) >> 16) - z;
                d.y = D_800E2508_h3864.e[i].h100 + D_800E2508_h3864.e[D_800E3A50_h3864.h21C].h100;
                gte_ldlvl_h3864(&d);
                gte_sqr0_h3864();
                gte_stlvnl_h3864(&d2);
                if (d2.x + d2.z < d2.y) {
                    if (!D_800E2508_h3864.e[i].q21 || D_800E2508_h3864.e[i].h112 < 0x40) s0++;
                    D_800E14E0_h3864 = i;
                    goto hit;
                }
            } else {
                if (((D_800E2508_h3864.e[i].hFC + 0x400) & 0xFFF) != (D_800E2508_h3864.e[i].hFA & 0xFFF) || D_800E2508_h3864.e[i].q16) {
                    func_800B035C_h3864(i, D_800E2508_h3864.e[i].h104, D_800E2508_h3864.e[i].h106, D_800E2508_h3864.e[i].hFC);
                }
                gte_ldsxy3_h3864(D_800E2508_h3864.e[i].w8C, D_800E2508_h3864.e[i].w90, xz);
                gte_nclip_h3864();
                gte_stopz_h3864(&op);
                gte_ldsxy0_h3864(D_800E2508_h3864.e[i].w90);
                gte_ldsxy1_h3864(D_800E2508_h3864.e[i].w94);
                gte_nclip_h3864();
                if (op > 0) goto move;
                gte_stopz_h3864(&op);
                gte_ldsxy0_h3864(D_800E2508_h3864.e[i].w94);
                gte_ldsxy1_h3864(D_800E2508_h3864.e[i].w98);
                gte_nclip_h3864();
                if (op > 0) goto move;
                gte_stopz_h3864(&op);
                gte_ldsxy0_h3864(D_800E2508_h3864.e[i].w98);
                gte_ldsxy1_h3864(D_800E2508_h3864.e[i].w8C);
                gte_nclip_h3864();
                if (op > 0) goto move;
                gte_stopz_h3864(&op);
                if (op > 0) goto move;
                D_800E14D0_h3864 = i;
                if (!D_800E2508_h3864.e[i].q21 || D_800E2508_h3864.e[i].h112 < 0x40) s0++;
                goto hit;
            }
        }
move:
        D_800E2508_h3864.e[i].h112 = 0;
        D_800E2508_h3864.e[i].w80 = D_800E2508_h3864.e[i].w84;
        D_800E2508_h3864.e[i].w3C += D_800E2508_h3864.e[i].v4C.x;
        D_800E2508_h3864.e[i].w44 += D_800E2508_h3864.e[i].v4C.z;
        D_800E2508_h3864.e[i].w40 += D_800E2508_h3864.e[i].v4C.y;
        if ((fl & 0xC0) != 0x40) {
D_800E2508_h3864.e[i].w7C = D_800E2508_h3864.w64[D_800E2508_h3864.w5C[D_800E2508_h3864.e[i].w80].bC];
} else if (D_800E2508_h3864.e[i].q19) {
D_800E2508_h3864.e[i].w7C = D_800E2508_h3864.w64[D_800E2508_h3864.w5C[D_800E2508_h3864.e[i].w80].bC];
} else {
 D_800E2508_h3864.e[i].w7C = 0;
}
        func_800B0FE4_h3864(&D_800E2508_h3864.e[i].v4C);
        continue;
hit:
        D_800E2508_h3864.e[i].h112++;
        D_800E2508_h3864.e[i].f38 |= 0x80000;
        if (D_800E2508_h3864.e[i].f38 & 0x2000) {
            D_800E2508_h3864.e[i].v4C.x = v.x;
            D_800E2508_h3864.e[i].v4C.y = v.y;
            D_800E2508_h3864.e[i].v4C.z = v.z;
            if (func_800B36A8_h3864(i)) {
                func_800B0FE4_h3864(&D_800E2508_h3864.e[i].v4C);
            }
        } else {
            func_800B0FE4_h3864(&D_800E2508_h3864.e[i].v4C);
        }
    }
    if (s0 == 0) {
        D_800E2508_h3864.e[p].w80 = D_800E2508_h3864.e[p].w84;
        D_800E2508_h3864.e[p].w3C += D_800E2508_h3864.e[p].v4C.x;
        D_800E2508_h3864.e[p].w44 += D_800E2508_h3864.e[p].v4C.z;
        D_800E2508_h3864.e[p].w40 += D_800E2508_h3864.e[p].v4C.y;
        D_800E2508_h3864.e[p].w7C = D_800E2508_h3864.w64[D_800E2508_h3864.w5C[D_800E2508_h3864.e[p].w84].bC];
    }
    func_800B0FE4_h3864(&D_800E2508_h3864.e[p].v4C);
}

typedef struct { u8 p[0x24]; s16 h24; u8 p1[0xDA]; s32 w100; u8 p2[0x20]; s16 h124; } Ob_h4360;
typedef struct { u8 p[0x38]; u32 w38; u8 p1[0x20]; s32 w5C; u8 p2[4]; s32 w64; u8 p3[0x14]; u32 w7C; u8 p4[0x58]; Ob_h4360 *wD8, *wDC; s16 hE0; u8 p5[0xA]; s16 hEC, hEE, hF0, hF2, hF4, hF6; u8 p6[2]; u16 hFA, hFC; u8 p7[6]; s16 h104, h106; u8 p8[0x138]; s16 h240; u8 p9[0xC]; s16 h24E; u8 pA[0x20]; u32 q0 : 11, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1, b16 : 1, q17 : 15; u32 r0 : 8, c8 : 1, r9 : 23; } Ac_h4360;
typedef struct { u8 p[0x70]; s32 w70; Ac_h4360 *w74; } Mh_h4360;
extern s32 func_80027684_h4360(s32, s32) asm("func_80027684");
extern s32 func_800B0888_h4360(s32, s32, s32, s16 *) asm("func_800B0888");
extern s32 func_800B74B0_h4360(Ac_h4360 *, s32) asm("func_800B74B0");
extern void func_8009635C_h4360(Ob_h4360 *, s32, s32) asm("func_8009635C");
extern void func_8009B0D8_h4360(Ob_h4360 *, s32, s32) asm("func_8009B0D8");
extern s32 func_800B08D0_h4360(s32, s32, s32) asm("func_800B08D0");
extern void func_800B035C_h4360(s32, s32, s32, s32) asm("func_800B035C");
extern Mh_h4360 D_800E2508_h4360 asm("D_800E2508");
extern s16 D_800E41D6_h4360 asm("D_800E41D6");
extern s16 D_1F800010_h4360 asm("D_1F800010");
/* Per frame: turn every character towards its goal and pick its animation. */
void func_800B4360(void) {
    s32 i, r, turned, dir;

    for (i = 0; i < D_800E2508_h4360.w70; i++) {
        turned = 0;
        if (!(D_800E2508_h4360.w74[i].w38 & 0x10)) {
            if (D_800E2508_h4360.w74[i].w7C & 0xC000) {
                D_800E2508_h4360.w74[i].hFA = func_80027684_h4360(-D_800E2508_h4360.w74[i].w64, D_800E2508_h4360.w74[i].w5C);
            }
            if ((D_800E2508_h4360.w74[i].w38 & 0x200) && (((D_800E2508_h4360.w74[i].hFC + 0x400) & 0xFFF) != (D_800E2508_h4360.w74[i].hFA & 0xFFF) || D_800E2508_h4360.w74[i].b16)) {
                turned = 1;
            }
            if (!(D_800E2508_h4360.w74[i].w38 & 0x4000)) {
                D_800E2508_h4360.w74[i].c8 |= D_800E2508_h4360.w74[i].wD8->h124;
                if (D_800E2508_h4360.w74[i].b13 == 1) {
                    if (D_800E2508_h4360.w74[i].b14 == 1) {
                        D_800E2508_h4360.w74[i].c8 = 1;
                        if (!D_800E2508_h4360.w74[i].b15) {
                            D_800E2508_h4360.w74[i].h240 = D_800E2508_h4360.w74[i].h24E;
                        }
                        r = func_800B0888_h4360(D_800E2508_h4360.w74[i].hFC + 0x400, D_800E2508_h4360.w74[i].hFA, 0x30, &D_800E2508_h4360.w74[i].h24E);
                        if (D_800E2508_h4360.w74[i].h24E == 0) {
                            D_800E2508_h4360.w74[i].b14 = 0;
                            D_800E2508_h4360.w74[i].hFC = D_800E2508_h4360.w74[i].hFA - 0x400;
                            goto back; /* FAKE: shares the copy below */
                        } else {
                            if (r != -1) {
                                dir = D_800E2508_h4360.w74[i].hFA - 0x400;
                                if (((D_800E2508_h4360.w74[i].hFC - dir) & 0xFFF) < 0x800) {
                                    D_800E2508_h4360.w74[i].hF4 = D_800E2508_h4360.w74[i].hEE;
                                } else {
                                    D_800E2508_h4360.w74[i].hF4 = D_800E2508_h4360.w74[i].hEC;
                                }
                                D_800E2508_h4360.w74[i].c8 = 1;
                                D_800E2508_h4360.w74[i].hF6 = -1;
                            }
                            D_800E2508_h4360.w74[i].b14 = 0;
                            D_800E2508_h4360.w74[i].b15 = 1;
                        }
                    } else if (D_800E2508_h4360.w74[i].b15 == 1) {
                        if (((D_800E2508_h4360.w74[i].hFC + 0x400) & 0xFFF) == (D_800E2508_h4360.w74[i].hFA & 0xFFF)) {
                        back:
                            D_800E2508_h4360.w74[i].b14 = 0;
                            D_800E2508_h4360.w74[i].h24E = D_800E2508_h4360.w74[i].h240;
                            D_800E2508_h4360.w74[i].b15 = 0;
                        }
                    }
                } else if (D_800E2508_h4360.w74[i].b15 == 1) {
                    D_800E2508_h4360.w74[i].h24E = D_800E2508_h4360.w74[i].h240;
                    D_800E2508_h4360.w74[i].b15 = 0;
                    D_800E2508_h4360.w74[i].b14 = 0;
                }
                if (D_800E2508_h4360.w74[i].w7C & 0xC000) {
                    if (D_800E2508_h4360.w74[i].w7C & 0x8000) {
                        D_800E2508_h4360.w74[i].hF4 = D_800E2508_h4360.w74[i].hF2;
                    } else {
                        D_800E2508_h4360.w74[i].hF4 = D_800E2508_h4360.w74[i].hF0;
                    }
                    if (D_800E2508_h4360.w74[i].hF4 != D_800E2508_h4360.w74[i].hF6) {
                        D_800E2508_h4360.w74[i].c8 = 1;
                    }
                }
                if (D_800E2508_h4360.w74[i].hF4 != D_800E2508_h4360.w74[i].hF6 && (D_800E2508_h4360.w74[i].hF4 != D_800E2508_h4360.w74[i].hE0 || D_800E2508_h4360.w74[i].wD8->h24 == 0)) {
                    if (D_800E2508_h4360.w74[i].wD8->w100 == 0) {
                        func_8009635C_h4360(D_800E2508_h4360.w74[i].wD8, func_800B74B0_h4360(&D_800E2508_h4360.w74[i], D_800E2508_h4360.w74[i].hF4), 0x20);
                    } else {
                        func_8009B0D8_h4360(D_800E2508_h4360.w74[i].wD8, func_800B74B0_h4360(&D_800E2508_h4360.w74[i], D_800E2508_h4360.w74[i].hF4), 0);
                    }
                    if (D_800E2508_h4360.w74[i].b11) {
                    if (D_800E2508_h4360.w74[i].wDC->w100 == 0) {
                        func_8009635C_h4360(D_800E2508_h4360.w74[i].wDC, func_800B74B0_h4360(&D_800E2508_h4360.w74[i], D_800E2508_h4360.w74[i].hF4), 0x20);
                    } else {
                        func_8009B0D8_h4360(D_800E2508_h4360.w74[i].wDC, func_800B74B0_h4360(&D_800E2508_h4360.w74[i], D_800E2508_h4360.w74[i].hF4), 0);
                    }
                    }
                    D_800E2508_h4360.w74[i].hF6 = D_800E2508_h4360.w74[i].hF4;
                }
            } else {
                D_800E2508_h4360.w74[i].c8 = 1;
            }
            if (D_800E41D6_h4360 == 0) {
                if (D_800E2508_h4360.w74[i].h24E) {
                    D_800E2508_h4360.w74[i].hFC = func_800B08D0_h4360(D_800E2508_h4360.w74[i].hFC + 0x400, D_800E2508_h4360.w74[i].hFA, D_800E2508_h4360.w74[i].h24E * D_1F800010_h4360) - 0x400;
                }
            } else if (D_800E2508_h4360.w74[i].h24E) {
                D_800E2508_h4360.w74[i].hFC = D_800E2508_h4360.w74[i].hFA - 0x400;
            }
            if (turned) {
                func_800B035C_h4360(i, D_800E2508_h4360.w74[i].h104, D_800E2508_h4360.w74[i].h106, D_800E2508_h4360.w74[i].hFC);
            }
        }
    }
}

#define gte_ldlvl_h49A0(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_sqr0_h49A0() __asm__ volatile ("nop; nop; sqr 0")
#define gte_stlvnl_h49A0(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldsxy3_h49A0(r0, r1, r2) __asm__ volatile ("mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_nclip_h49A0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h49A0(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s32 x, y, z, w; } Vc_h49A0;
typedef struct { s32 w0; s16 h4, h6, h8, hA; s32 wC, w10; } Sl_h49A0;
typedef struct {
    u8 p0[0x38]; u32 f38; s16 h3C, h3E, h40, h42, h44, h46; u8 p48[0x54]; s32 s9C[4]; u8 pAC[0x4E]; u16 hFA; u8 pFC[4]; s16 h100, h102; u8 p104[0x14];
    Sl_h49A0 s[8]; u8 p1B8[0xB8]; u32 q0 : 6, q6 : 1, q7 : 1, q8 : 24; u32 w274;
} E_h49A0;
typedef struct { u8 p[0x70]; s32 n; E_h49A0 *e; } G_h49A0;
typedef struct { u32 q0 : 1, q1 : 1, q2 : 5, q7 : 1, q8 : 24; } Fl_h49A0;
extern G_h49A0 D_800E2508_h49A0 asm("D_800E2508");
extern u8 D_800E579B_h49A0 asm("D_800E579B");
extern s32 D_800E14D4_h49A0 asm("D_800E14D4");
extern s32 D_800E14D8_h49A0 asm("D_800E14D8");
extern s32 D_800E14DC_h49A0 asm("D_800E14DC");
extern u16 D_800E5620_h49A0 asm("D_800E5620");
extern Fl_h49A0 D_800E411C_h49A0 asm("D_800E411C");
extern s32 func_800CF2E8_h49A0(void) asm("func_800CF2E8");
extern s32 func_80027684_h49A0(s32, s32) asm("func_80027684");
extern s32 func_800B5AD0_h49A0(s32, s32) asm("func_800B5AD0");
void func_800B49A0(s32 n) {
    Vc_h49A0 d, d2, r, r2;
    s32 op;
    s32 ra, rb, y, y2, x, z, t;
    s32 xz;
    s32 i, j, k, st, dist, ang;

    y = D_800E2508_h49A0.e[n].h42;
    y2 = y - D_800E2508_h49A0.e[n].h102;
    ra = D_800E2508_h49A0.e[n].h100 + 0x10;
    rb = D_800E2508_h49A0.e[n].h100 + 0x30;
    z = D_800E2508_h49A0.e[n].h46;
    x = D_800E2508_h49A0.e[n].h3E;
    xz = (z << 16) + x;
    t = func_800CF2E8_h49A0();
    st = 0;
    for (i = 1; i < D_800E2508_h49A0.n; i++) {
        k = 0xFF;
        if (!(D_800E2508_h49A0.e[i].f38 & 0x400012) && D_800E2508_h49A0.e[i].h42 >= y2 && D_800E2508_h49A0.e[i].h42 - D_800E2508_h49A0.e[i].h102 <= y) {
            if (!(D_800E2508_h49A0.e[i].f38 & 0x200)) {
                d.x = D_800E2508_h49A0.e[i].h3E - x;
                d.z = D_800E2508_h49A0.e[i].h46 - z;
                gte_ldlvl_h49A0(&d);
                gte_sqr0_h49A0();
                gte_stlvnl_h49A0(&d2);
                r.x = ra + D_800E2508_h49A0.e[i].h100;
                r.z = rb + D_800E2508_h49A0.e[i].h100;
                dist = d2.x + d2.z;
                gte_ldlvl_h49A0(&r);
                gte_sqr0_h49A0();
                gte_stlvnl_h49A0(&r2);
                if (dist < r2.z && D_800E2508_h49A0.e[i].q6 == 1 && D_800E579B_h49A0 == 1) {
                    k = 4;
                    st = 2;
                } else {
                    if (dist < r2.z) D_800E14D8_h49A0 = i;
                    if (dist < r2.x) D_800E14DC_h49A0 = i;
                    if (dist < r2.z && (D_800E5620_h49A0 & 0x20) && !D_800E411C_h49A0.q1 && !(D_800E2508_h49A0.e[i].f38 & 8)) {
                        if (t == 0) {
                            ang = -func_80027684_h49A0(d.z, d.x);
 ang = ((D_800E2508_h49A0.e[n].hFA & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                            if (ang >= 0x545 && ang < 0xABC) {
                                D_800E5620_h49A0 = 0;
                                k = 2;
                                st = 3;
                            }
                        }
                    } else if (dist < r2.x) {
                        if (!(D_800E2508_h49A0.e[i].f38 & 4)) {
                            k = 3;
                            st = 4;
                        }
                    }
                }
            } else {
                gte_ldsxy3_h49A0(D_800E2508_h49A0.e[i].s9C[0], D_800E2508_h49A0.e[i].s9C[1], xz);
                gte_nclip_h49A0();
                gte_stopz_h49A0(&op);
                if (op <= 0) {
                gte_ldsxy3_h49A0(D_800E2508_h49A0.e[i].s9C[1], D_800E2508_h49A0.e[i].s9C[2], xz);
                gte_nclip_h49A0();
                gte_stopz_h49A0(&op);
                if (op <= 0) {
                gte_ldsxy3_h49A0(D_800E2508_h49A0.e[i].s9C[2], D_800E2508_h49A0.e[i].s9C[3], xz);
                gte_nclip_h49A0();
                gte_stopz_h49A0(&op);
                if (op <= 0) {
                gte_ldsxy3_h49A0(D_800E2508_h49A0.e[i].s9C[3], D_800E2508_h49A0.e[i].s9C[0], xz);
                gte_nclip_h49A0();
                gte_stopz_h49A0(&op);
                if (op <= 0) {
                    D_800E14D4_h49A0 = i;
                    if (D_800E2508_h49A0.e[i].q6 == 1 && D_800E579B_h49A0 == 1) {
                        k = 4;
                        st = 2;
                    } else if ((D_800E5620_h49A0 & 0x20) && !D_800E411C_h49A0.q1 && !(D_800E2508_h49A0.e[i].f38 & 8)) {
                        if (t == 0) {
                            if (!(D_800E2508_h49A0.e[i].f38 & 0x1000)) {
                                D_800E5620_h49A0 = 0;
                                k = 2;
                                st = 3;
                            } else {
                                d.x = D_800E2508_h49A0.e[i].h3E - x;
                                d.z = D_800E2508_h49A0.e[i].h46 - z;
                                ang = -func_80027684_h49A0(d.z, d.x);
 ang = ((D_800E2508_h49A0.e[n].hFA & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                                if (ang >= 0x545 && ang < 0xABC) {
                                    k = 2;
                                    st = 3;
                                }
                            }
                        }
                    } else if (!(D_800E2508_h49A0.e[i].f38 & 4)) {
                        k = 3;
                        st = 4;
                    }
                }
                }
                }
                }
            }
        }
        if (k != 0xFF) {
            for (j = 0; j < 8; j++) {
                if (D_800E2508_h49A0.e[i].s[j].h6 == (k & 0xFF)) break;
            }
            if (j == 8) {
                for (j = 0; j < 8; j++) {
                    if (D_800E2508_h49A0.e[i].s[j].h4 == 15 && D_800E2508_h49A0.e[i].s[j].h8 == 0) {
                        D_800E2508_h49A0.e[i].s[j].w0 = func_800B5AD0_h49A0(i, k);
                        D_800E2508_h49A0.e[i].s[j].h4 = st;
                        D_800E2508_h49A0.e[i].s[j].h6 = k;
                        if (k == 2) {
                            D_800E2508_h49A0.e[i].q7 = 1;
                        }
                        break;
                    }
                }
            }
        }
    }
    D_800E579B_h49A0 = 0;
}

typedef struct { u8 p[0x18]; s16 h18, h1A, h1C, h1E, h20, h22, h24, h26, h28, h2A; u8 b2C, b2D, b2E, b2F; } Mt_h5084;
typedef struct { u8 p[0x38]; s32 w38; u8 p1[0x40]; s32 w7C; u8 p2[0x40]; s16 hC0, hC2, hC4, hC6, hC8, hCA; u8 p3[0xC]; Mt_h5084 *wD8, *wDC; u8 p4[0x16]; s16 hF6; u8 p5[0x144]; u8 b23C, b23D, b23E, b23F; u8 p6[0x30]; u32 q0 : 11; u32 q11 : 1; u32 q12 : 19; u32 q31 : 1; u8 p7[4]; } Oy_h5084;
typedef struct { u8 p[0x34]; s32 w34; u8 p1[0x38]; s32 w70; Oy_h5084 *w74; } Fy_h5084;
typedef struct { u8 r, g, b, c; } Cl_h5084;
typedef struct { u8 p[0x224]; Cl_h5084 c[16]; } Gy_h5084;
extern void func_800B5084_h5084(void) asm("func_800B5084");
extern s32 func_80041F0C_h5084(s32, s32) asm("func_80041F0C");
extern s32 D_800E63D0_h5084 asm("D_800E63D0");
extern s32 D_800E63D4_h5084 asm("D_800E63D4");
extern s32 D_800E63D8_h5084 asm("D_800E63D8");
extern Fy_h5084 D_800E2508_h5084 asm("D_800E2508");
extern s32 *D_800A1274_h5084 asm("D_800A1274");
extern s32 rand_h5084(void) asm("rand");
extern s16 D_1F800010_h5084 asm("D_1F800010");
extern void func_800B33CC_h5084(void) asm("func_800B33CC");
extern void func_800B1E7C_h5084(void) asm("func_800B1E7C");
extern void func_800B2690_h5084(void) asm("func_800B2690");
extern void func_800B3310_h5084(void) asm("func_800B3310");
extern void func_800B323C_h5084(void) asm("func_800B323C");
extern void func_800B16B0_h5084(void) asm("func_800B16B0");
extern void func_800B4360_h5084(void) asm("func_800B4360");
extern Gy_h5084 D_800E3A50_h5084 asm("D_800E3A50");
void func_800B5084_h5084(void) {
    s32 i, j;

    D_800E63D0_h5084 = func_80041F0C_h5084(0xA, 0x31307A6D);
    D_800E63D4_h5084 = func_80041F0C_h5084(0xA, 0x32307A6D);
    D_800E63D8_h5084 = func_80041F0C_h5084(0xA, 0x31697361);
    D_800A1274_h5084 = &D_800E2508_h5084.w34;
    for (i = 0; i < 2; i++) {
        D_1F800010_h5084 = (rand_h5084() & 0xF) + 1;
        func_800B33CC_h5084();
        func_800B1E7C_h5084();
        func_800B2690_h5084();
        func_800B3310_h5084();
        func_800B323C_h5084();
        func_800B16B0_h5084();
        for (j = 0; j < D_800E2508_h5084.w70; j++) {
            D_800E2508_h5084.w74[j].hF6 = -1;
        }
        func_800B4360_h5084();
    }
    D_1F800010_h5084 = 1;
    for (i = 0; i < D_800E2508_h5084.w70; i++) {
        if (!(D_800E2508_h5084.w74[i].w38 & 0x4000)) {
            if (D_800E2508_h5084.w74[i].q31) {
                D_800E2508_h5084.w74[i].hC0 = D_800E2508_h5084.w74[i].hC2 = D_800E2508_h5084.w74[i].hC4 = 0x80;
            } else {
                D_800E2508_h5084.w74[i].hC0 = D_800E3A50_h5084.c[D_800E2508_h5084.w74[i].w7C & 0xF].r;
                D_800E2508_h5084.w74[i].hC2 = D_800E3A50_h5084.c[D_800E2508_h5084.w74[i].w7C & 0xF].g;
                D_800E2508_h5084.w74[i].hC4 = D_800E3A50_h5084.c[D_800E2508_h5084.w74[i].w7C & 0xF].b;
            }
            D_800E2508_h5084.w74[i].hC6 = D_800E2508_h5084.w74[i].hC0;
            D_800E2508_h5084.w74[i].hC8 = D_800E2508_h5084.w74[i].hC2;
            D_800E2508_h5084.w74[i].hCA = D_800E2508_h5084.w74[i].hC4;
            D_800E2508_h5084.w74[i].wD8->b2C = D_800E2508_h5084.w74[i].hC6 * D_800E2508_h5084.w74[i].b23C / 128;
            D_800E2508_h5084.w74[i].wD8->b2D = D_800E2508_h5084.w74[i].hC8 * D_800E2508_h5084.w74[i].b23D / 128;
            D_800E2508_h5084.w74[i].wD8->b2E = D_800E2508_h5084.w74[i].hCA * D_800E2508_h5084.w74[i].b23E / 128;
            D_800E2508_h5084.w74[i].wD8->h1C = D_800E2508_h5084.w74[i].wD8->h24 = 0;
            D_800E2508_h5084.w74[i].wD8->h18 = ((D_800E2508_h5084.w74[i].wD8->h1A >> 8) * rand_h5084() >> 15) << 8;
            if (D_800E2508_h5084.w74[i].q11) {
                D_800E2508_h5084.w74[i].wDC->h24 = D_800E2508_h5084.w74[i].wDC->h1C = 0;
                D_800E2508_h5084.w74[i].wDC->h18 = D_800E2508_h5084.w74[i].wD8->h18;
            }
        }
    }
}

typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; s32 m0; s32 m1; u8 p2[0x270 - 0xE0]; u32 f270; u8 p3[0x278 - 0x274]; } A_b54;
typedef struct { u8 p0[0x74]; A_b54 *a; } W_b54;
extern s16 D_800E3A0A_b54 asm("D_800E3A0A");
extern u16 D_800E5620_b54 asm("D_800E5620");
extern s32 D_8007E6C0_b54[] asm("D_8007E6C0");
extern u32 D_800E411C_b54 asm("D_800E411C");
extern W_b54 D_800E2508_b54 asm("D_800E2508");
extern s32 D_800724F0_b54[] asm("D_800724F0");
void func_800B5440(void) {
    s32 i;
    s32 t;
    if (D_800E3A0A_b54 > 0) {
        D_800E3A0A_b54--;
        return;
    }
    if (!(D_800E5620_b54 & 0x100)) {
        return;
    }
    if (func_800BDC54() == -1) {
        return;
    }
    if (D_8007E6C0_b54[1] == 0xFF) {
        return;
    }
    if ((D_800E411C_b54 >> 11) & 1) {
        return;
    }
    if ((D_800E411C_b54 >> 1) & 1) {
        return;
    }
    if ((D_800E411C_b54 >> 6) & 1) {
        return;
    }
    DrawSync(0);
    func_800C0658(0);
    func_800C0658(1);
    func_800C0658(2);
    func_800C0C98(0, 1);
    func_800C0C98(1, 2);
    if (D_8007E6C0_b54[2] == 0xFF) {
        t = D_8007E6C0_b54[0];
        D_8007E6C0_b54[0] = D_8007E6C0_b54[1];
        D_8007E6C0_b54[1] = t;
    } else {
        t = D_8007E6C0_b54[0];
        D_8007E6C0_b54[0] = D_8007E6C0_b54[1];
        D_8007E6C0_b54[1] = D_8007E6C0_b54[2];
        D_8007E6C0_b54[2] = t;
    }
    for (i = 0; i < 3; i++) {
        if (D_800724F0_b54[i] != 0xFF) {
            func_800C008C(&D_800E2508_b54.a[D_800724F0_b54[i]], i);
        }
    }
    func_800B1E7C();
    func_800B3310();
    for (i = 0; i < 3; i++) {
        if (D_800724F0_b54[i] != 0xFF && !(D_800E2508_b54.a[D_800724F0_b54[i]].f38 & 0x1C020)) {
            func_80096888(D_800E2508_b54.a[D_800724F0_b54[i]].m0);
            if ((D_800E2508_b54.a[D_800724F0_b54[i]].f270 >> 11) & 1) {
                func_80096888(D_800E2508_b54.a[D_800724F0_b54[i]].m1);
            }
        }
    }
    func_800B16B0();
    func_800B1834();
}

typedef struct { s16 h0; s16 h2; s16 h4; u16 h6; u16 h8; u16 hA; u16 hC; u16 hE; u16 h10; s16 h12; } R_b56;
typedef struct { u8 p0[0x3C]; s32 f3C; s32 f40; s32 f44; u8 p3[0x5C - 0x48]; u16 h5C; u8 p4[2]; u16 h60; u8 p5[2]; u16 h64; u8 p6[0x80 - 0x66]; u16 h80; u8 p7[0xF4 - 0x82]; u16 hF4; u8 p8[0xFA - 0xF6]; u16 hFA; u8 p9[0x278 - 0xFC]; } A_b56;
typedef struct { u8 p[0x70]; s32 n; A_b56 *a; } S_b56;
typedef struct { u8 p[0x28C]; s16 k[4]; } K_b56;
extern S_b56 D_800E2508_b56 asm("D_800E2508");
extern R_b56 D_800E25B0_b56[][128] asm("D_800E25B0");
extern K_b56 D_800E3A50_b56 asm("D_800E3A50");
void func_800B569C(s32 a, s32 b) {
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h0 = (s32)D_800E2508_b56.a[a].f3C >> 16;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h2 = (s32)D_800E2508_b56.a[a].f40 >> 16;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h4 = (s32)D_800E2508_b56.a[a].f44 >> 16;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h6 = D_800E2508_b56.a[a].h5C;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h8 = D_800E2508_b56.a[a].h60;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].hA = D_800E2508_b56.a[a].h64;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].hC = D_800E2508_b56.a[a].h80;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].hE = D_800E2508_b56.a[a].hFA;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h10 = D_800E2508_b56.a[a].hF4;
    D_800E25B0_b56[b][D_800E3A50_b56.k[b]].h12 = 0;
    D_800E3A50_b56.k[b] = (D_800E3A50_b56.k[b] + 1) & 0x7F;
}

extern u8 *D_800E14B8;
s16 func_800B589C(s32 arg0) {
    u8 *p = D_800E14B8 + arg0;
    return p[0] + (p[1] << 8);
}

typedef struct { s16 id; s16 pad; s32 v; } E_b58;
extern E_b58 D_80072500_b58[] asm("D_80072500");
void func_800B58C8(void) {
    E_b58 tmp[3];
    s32 i;
    s32 n;
    for (i = 0; i < 3; i++) {
        tmp[i].id = -1;
        tmp[i].v = 0;
    }
    i = 0;
    n = 0;
    for (; i < 3; i++) {
        if (D_8007E6E8 == D_80072500_b58[i].id) {
            n++;
            tmp[0] = D_80072500_b58[i];
            D_80072500_b58[i].id = -1;
            break;
        }
    }
    i = 0;
    if (n == 0) {
        n = 1;
        D_80072500_b58[2].id = -1;
        tmp[0].id = D_8007E6E8;
    }
    for (; i < 3; i++) {
        if (D_80072500_b58[i].id != -1) {
            tmp[n++] = D_80072500_b58[i];
        }
    }
    for (i = 0; i < 3; i++) {
        D_80072500_b58[i] = tmp[i];
    }
}

extern s32 D_80072500[];
void func_800B59EC(s32 arg0) {
    D_80072500[1] |= 1 << arg0;
}

extern s32 D_80072504;

s32 func_800B5A0C(s32 arg0) {
    s32 m;
    s32 *p;

    p = &D_80072504;
    m = 1 << arg0;
    if (!(D_80072504 & m)) {
        return 0;
    }
    return -1;
}

extern s32 D_800E6474;
void func_800B5A34(s32 arg0) {
    if (D_800E14B8[0] == 0xFF) {
        s32 b = arg0 << 3;
        s32 v;
        *(s32 *)(D_1F800004 + 0x3C) = func_800B589C(b | 1) << 16;
        *(s32 *)(D_1F800004 + 0x44) = func_800B589C(b | 3) << 16;
        v = func_800B589C(b | 5) & 0xFFF;
        *(s16 *)(D_1F800004 + 0xFA) = *(s16 *)(D_1F800004 + 0xFC) = v;
        ((void (*)(s32, s32))func_800B06E0)(D_800E6474, func_800B589C(b | 7));
    }
}

extern u8 *D_800E3A48_p asm("D_800E3A48");

s32 func_800B5AD0(s32 arg0, s32 arg1) {
    u8 *p = D_800E3A48_p;
    return (s32)*(u16 *)(p + (((arg0 << 5) + arg1) << 1) + 0x84);
}

extern u32 *D_800E3A48;
s32 func_800B5AF4(s32 arg0) {
    if (!(D_800E3A48[arg0 >> 6] & (1 << ((arg0 >> 1) & 0x1F)))) {
        return 0;
    }
    return -1;
}

extern s16 D_800E57A0_a[] asm("D_800E57A0");
s32 func_800B5B34(s32 arg0) {
    if (!(D_800E3A48[arg0 >> 6] & (1 << ((arg0 >> 1) & 0x1F)))) {
        return D_800E57A0_a[arg0 >> 1];
    }
    return (u16)D_800E57A0_a[arg0 >> 1];
}

extern s16 D_800E57A0_m2c[] asm("D_800E57A0");
void func_800B5B98(s32 arg0, s32 arg1) {
    s32 new_var;
    s32 new_var3;
    s16 new_var2;
    new_var3 = arg0 >> 1;
    if (new_var2 || arg0) {
        new_var2 = (s16) arg1;
        new_var = arg0 >> 1;
        D_800E57A0_m2c[new_var] = new_var2;
    } else {
        new_var2 = (s16) arg1;
        new_var = new_var3;
        D_800E57A0_m2c[new_var] = new_var2;
    }
}

s16 func_800B5BB4(s32 arg0) {
    u8 *p = D_800E14B8 + (*(s32 *)(D_1F800004 + 0x228) + arg0);
    return p[0] + (p[1] << 8);
}

u16 func_800B5BEC(s32 arg0) {
    u8 *p = D_800E14B8 + (*(s32 *)(D_1F800004 + 0x228) + arg0);
    return p[0] | (p[1] << 8);
}

s32 func_800B5B34(s32);
s32 func_800B5C1C(s32 arg0) {
    u16 v = func_800B5BEC(arg0);
    if (v & 0x8000) {
        return v & 0x7FFF;
    }
    return func_800B5B34(v);
}

s32 func_800B5C54(s32 arg0, s32 arg1, s32 arg2) {
    if (!(arg1 & arg2)) {
        return func_800B5B34(func_800B5BEC(arg0));
    }
    return func_800B5BB4(arg0);
}

typedef struct { s16 a; s16 b; } P800B5C98;
void func_80029C10(P800B5C98);
void func_800B5C98(void) {
    P800B5C98 p;
    p.a = func_800B5C1C(1);
    p.b = func_800B5C1C(3);
    func_80029C10(p);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { s16 a; s16 b; s32 c; } S80072530c;
extern S80072530c D_80072530_c[] asm("D_80072530");
void func_8004A628(s32, s32, s32, s32);
void func_800B5CF8(void) {
    s32 ch = func_800B5C1C(1);
    s32 a;
    D_80072530_c[ch].b = func_800B5C1C(5);
    a = func_800B5C1C(3);
    func_8004A628(0, 1 << (ch + 8), a, func_800B5C1C(5));
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

typedef struct { s16 a; s16 b; s32 c; } S80072530;
extern S80072530 D_80072530[];
void func_8004A26C(s32, s32);
void func_800B5D90(void) {
    s32 v = func_800B5C1C(1) & 7;
    func_8004A26C(0, 1 << (v + 8));
    D_80072530[v].a = 0xFF;
    D_80072530[v].b = 0;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { s16 a, b, c, d; } E_b5e;
extern E_b5e D_80072530_b5e[] asm("D_80072530");
void func_800AB5A8(s32, s32, s32, s32);
void func_800B5E00(void) {
    s32 id;
    s32 v = 0x80;
    s32 p;
    s32 ch;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        p = 0x7F;
        id = func_800B5C1C(2);
        ch = func_800B5C1C(4);
        *(s32 *)(D_1F800004 + 0x228) += 6;
    } else {
        id = func_800B5C1C(2);
        v = func_800B5C1C(4);
        p = func_800B5C1C(6);
        ch = func_800B5C1C(8);
        *(s32 *)(D_1F800004 + 0x228) += 10;
    }
    ch &= 7;
    D_80072530_b5e[ch].a = id;
    D_80072530_b5e[ch].b = p;
    D_80072530_b5e[ch].c = v;
    D_80072530_b5e[ch].d = 0;
    func_800AB5A8(id, 1 << (ch + 8), v, p);
}

void func_800AB3B0(s32, s32, s32, s32, s32, s32, s32);
void func_800B5F10(void) {
    s32 a = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x20);
    s32 c = func_800B5C54(7, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x10);
    s32 d = func_800B5C1C(1);
    s32 e = func_800B5C1C(10);
    s32 f = func_800B5C1C(12);
    func_800AB3B0(-1, d, a, b, c, e, f);
    *(s32 *)(D_1F800004 + 0x228) += 0xE;
}

extern s32 D_800E6474;
void func_800AB3B0(s32, s32, s32, s32, s32, s32, s32);
void func_800B6020(void) {
    s32 a = func_800B5C1C(1);
    s32 b = func_800B5C1C(3);
    s32 c = func_800B5C1C(5);
    func_800AB3B0(D_800E6474, a, 0, 0, 0, b, c);
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; s32 m0; s32 m1; u8 p2[0x26E - 0xE0]; u8 b26E; u8 b26F; u32 f270; u8 p3[0x278 - 0x274]; } A_b60;
typedef struct { u8 p0[0x74]; A_b60 *a; } W_b60;
typedef struct { s32 f0; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } R_b60;
extern W_b60 D_800E2508_b60 asm("D_800E2508");
extern R_b60 D_800E5598_b60[] asm("D_800E5598");
extern R_b60 D_800E5050_b60[] asm("D_800E5050");
extern u32 D_800E411C_b60 asm("D_800E411C");
void func_800B60A4(void) {
    s32 i;
    s32 n;
    s32 k;
    i = func_800C6BA4(1);
    if (i != 0xFF) {
        n = func_800B5C1C(2);
        if (!(D_800E2508_b60.a[i].f38 & 0x4000)) {
            if (n == 0) {
                func_800961A4(D_800E2508_b60.a[i].m0, 2);
                if ((D_800E2508_b60.a[i].f270 >> 11) & 1) {
                    func_800961A4(D_800E2508_b60.a[i].m1, 2);
                }
            } else {
                func_80096190(D_800E2508_b60.a[i].m0, 2);
                n--;
                if ((D_800E2508_b60.a[i].f270 >> 11) & 1) {
                    func_80096190(D_800E2508_b60.a[i].m1, 2);
                }
                if (!((D_800E411C_b60 >> 6) & 1)) {
                    k = func_800B9E74(i);
                } else {
                    k = func_800B9EB0(i);
                }
                if (k != -1) {
                    func_800961E4(D_800E2508_b60.a[i].m0, 1, n, D_800E5598_b60[k].h8, D_800E5598_b60[k].hA);
                    if ((D_800E2508_b60.a[i].f270 >> 11) & 1) {
                        func_800961E4(D_800E2508_b60.a[i].m1, 1, n, D_800E5598_b60[k].h8, D_800E5598_b60[k].hA);
                    }
                } else {
                    func_800961E4(D_800E2508_b60.a[i].m0, 1, n, D_800E5050_b60[D_800E2508_b60.a[i].b26E].h8, D_800E5050_b60[D_800E2508_b60.a[i].b26E].hA);
                    if ((D_800E2508_b60.a[i].f270 >> 11) & 1) {
                        func_800961E4(D_800E2508_b60.a[i].m1, 1, n, D_800E5050_b60[D_800E2508_b60.a[i].b26E].h8, D_800E5050_b60[D_800E2508_b60.a[i].b26E].hA);
                    }
                }
            }
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { u32 b0 : 5; u32 b5 : 1; u32 rest : 26; } F800B6344;
void func_800B6344(void) {
    ((F800B6344 *)(D_1F800004 + 0x270))->b5 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x20]; s16 f20; s16 f22; s16 f24; u8 q[0x278 - 0x26]; } A_b63;
extern A_b63 *D_800E257C_b63 asm("D_800E257C");
typedef struct { u8 p[0x228]; s32 pc; } C_b63;
extern C_b63 *D_1F800004_b63 asm("D_1F800004");
s32 func_800C6BA4(s32);
void func_800B638C(void) {
    s32 n = func_800C6BA4(2);
    if (n != 0xFF) {
        s32 v = func_800B5C1C(3);
        switch (D_800E14B8[D_1F800004_b63->pc + 1]) {
        case 0:
            D_800E257C_b63[n].f20 = v;
            break;
        case 1:
            D_800E257C_b63[n].f22 = v;
            break;
        case 2:
            D_800E257C_b63[n].f24 = v;
            break;
        }
    }
    D_1F800004_b63->pc += 5;
}

void func_800B64AC(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x20) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800B64E8(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x22) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800B6524(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x24) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800B6560(void) {
    *(s32 *)(D_1F800004 + 0xB8) = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

s32 func_800B65BC(u8 *arg0) {
    if (!((*(u32 *)(arg0 + 0x270) >> 1) & 1)) {
        return *(u16 *)(arg0 + 0x10C);
    }
    return *(u16 *)(arg0 + 0x10C) * 2 + (*(u16 *)(arg0 + 0x10C) >> 1);
}

typedef struct { s32 x, y, z, pad; } Ve_h65F8;
typedef struct { s16 x, y, z, h6, h8, hA, hC, p[3]; } Tr_h65F8;
typedef struct { s16 h0, hx; } Fx_h65F8;
typedef union { s32 w; Fx_h65F8 h; } Fw_h65F8;
typedef struct { u8 p[0x3C]; Fw_h65F8 x, y, z; u8 p0[0x14]; s32 w5C, w60, w64; u8 p1[0x18]; s32 w80; u8 p2[0x5C]; u16 hE0, hE2, hE4; u8 p3[0xE]; u16 hF4; u8 p4[2]; s16 hF8, hFA; u8 p5[0x10]; u16 h10C; u8 p6[0x18]; struct { s16 h126; u8 q[18]; } e[12]; u8 p7[0x12]; s32 w228, w22C; u8 p8[0x1E]; s16 h24E; u8 p9[0x24]; u32 w274; } Ac_h65F8;
typedef struct { u8 p[0x70]; s32 w70; Ac_h65F8 *w74; } Mh_h65F8;
typedef struct { s16 x, z, y, dir, st; u16 ang; } Pt_h65F8;
typedef struct { u8 p[0x28C]; s16 h28C[6]; Pt_h65F8 pt[3]; u8 p1[0x410]; u32 w6CC; } Fs_h65F8;
#define spin_h65F8(a) ((a)->e[D_1F800004_h65F8->w22C].h126 == 0 && (a)->h24E)
extern s32 func_800AF4B4_h65F8(s32, s32) asm("func_800AF4B4");
extern s32 func_800AF46C_h65F8(s32, s32, s32) asm("func_800AF46C");
extern s32 VectorNormal_h65F8(Ve_h65F8 *, Ve_h65F8 *) asm("VectorNormal");
extern s32 func_80027684_h65F8(s32, s32) asm("func_80027684");
extern void func_800B569C_h65F8(s32, s32) asm("func_800B569C");
extern void func_800B06E0_h65F8(s32, s32) asm("func_800B06E0");
extern void func_800B057C_h65F8(s32, s32) asm("func_800B057C");
extern Fs_h65F8 D_800E3A50_h65F8 asm("D_800E3A50");
extern s32 D_800724F0_h65F8[] asm("D_800724F0");
extern Mh_h65F8 D_800E2508_h65F8 asm("D_800E2508");
extern s32 D_800E6488_h65F8 asm("D_800E6488");
extern s32 D_800E648C_h65F8 asm("D_800E648C");
extern Tr_h65F8 D_800E25B0_h65F8[][0x80] asm("D_800E25B0");
extern Ac_h65F8 *D_1F800004_h65F8 asm("D_1F800004");
extern s32 D_800E6480_h65F8 asm("D_800E6480");
/* Walk the party members to their places before a scene. */
void func_800B65F8(void) {
    Ve_h65F8 in, out;
    s32 dist, i, id;
    s32 cnt;
    s32 hit = 0;
    s32 j, n, idx, dx, dz, y;
    s32 spd, ang;
    Ac_h65F8 *a;
    Mh_h65F8 *mh = &D_800E2508_h65F8;

    cnt = 0;
    for (i = 0; i < 3; i++) {
        id = D_800724F0_h65F8[i];
        if (id != 0xFF) {
        a = &mh->w74[id];
        spd = a->h10C;
        switch (D_800E3A50_h65F8.pt[i].st) {
        case 0:
            dx = a->x.h.hx;
            dz = a->z.h.hx;
            y = a->y.h.hx;
            dist = func_800AF4B4_h65F8(D_800E6488_h65F8 - dx, D_800E648C_h65F8 - dz);
            n = i - 1;
            idx = (D_800E3A50_h65F8.h28C[n] - 1) & 0x7F;
            for (j = 0; j < 0x80; j++) {
                if (func_800AF46C_h65F8(dx - D_800E25B0_h65F8[n][idx].x, y - D_800E25B0_h65F8[n][idx].y, dz - D_800E25B0_h65F8[n][idx].z) < 0x32) {
                    hit = 1;
                    break;
                }
                idx = (idx - 1) & 0x7F;
            }
            in.x = D_800E25B0_h65F8[n][idx].x - a->x.h.hx;
            in.y = D_800E25B0_h65F8[n][idx].y - a->y.h.hx;
            in.z = D_800E25B0_h65F8[n][idx].z - a->z.h.hx;
            VectorNormal_h65F8(&in, &out);
            a->x.w += out.x * spd;
            a->y.w += out.y * spd;
            a->z.w += out.z * spd;
            dx = D_800E25B0_h65F8[n][idx].x - a->x.h.hx;
            dz = D_800E25B0_h65F8[n][idx].z - (a->z.w >> 16);
            if (spin_h65F8(a)) {
                a->hFA = a->hF8 = -func_80027684_h65F8(dz, dx) & 0xFFF;
            }
            a->w80 = D_800E25B0_h65F8[n][idx].hC;
            a->w5C = D_800E25B0_h65F8[n][idx].h6;
            a->w60 = D_800E25B0_h65F8[n][idx].h8;
            a->w64 = D_800E25B0_h65F8[n][idx].hA;
            a->hF4 = a->hE4;
            a->w274 |= 0x100;
            if (dist < 0x78 || !hit) {
                D_800E3A50_h65F8.pt[i].st = 1;
            }
            if (i == 1) {
                func_800B569C_h65F8(id, 1);
            }
            break;
        case 1:
            if ((func_800AF4B4_h65F8(D_800E3A50_h65F8.pt[i].x - a->x.h.hx, D_800E3A50_h65F8.pt[i].z - a->z.h.hx) << 4) <= spd * 2) {
                a->x.w = D_800E3A50_h65F8.pt[i].x << 16;
                a->y.w = D_800E3A50_h65F8.pt[i].y << 16;
                a->z.w = D_800E3A50_h65F8.pt[i].z << 16;
                func_800B06E0_h65F8(id, D_800E3A50_h65F8.pt[i].dir);
                a->y.w = D_800E3A50_h65F8.pt[i].y << 16;
                a->hF4 = a->hE0;
                if (spin_h65F8(a)) {
                    a->hFA = D_800E3A50_h65F8.pt[i].ang | 0x8000;
                }
                D_800E3A50_h65F8.pt[i].st = 2;
            } else {
                in.x = D_800E3A50_h65F8.pt[i].x - a->x.h.hx;
                in.y = D_800E3A50_h65F8.pt[i].y - a->y.h.hx;
                in.z = D_800E3A50_h65F8.pt[i].z - a->z.h.hx;
                VectorNormal_h65F8(&in, &out);
            a->x.w += out.x * spd;
            a->y.w += out.y * spd;
            a->z.w += out.z * spd;
                a->hF4 = a->hE2;
                dx = D_800E3A50_h65F8.pt[i].x - a->x.h.hx;
                dz = D_800E3A50_h65F8.pt[i].z - a->z.h.hx;
                if (spin_h65F8(a)) {
                    a->hFA = (-func_80027684_h65F8(dz, dx) & 0xFFF) | 0x8000;
                }
            }
            break;
        case 2:
            cnt++;
            break;
        }
        func_800B057C_h65F8(id, D_800E3A50_h65F8.pt[i].dir);
        } else {
            cnt++;
        }
    }
    if (cnt == 3) {
        D_1F800004_h65F8->w228++;
        D_800E3A50_h65F8.w6CC &= ~8;
    }
    D_800E6480_h65F8 = 1;
}

typedef struct { u8 p[0x3C]; s32 w3C, w40, w44; u8 p1[0xB2]; u16 hFA, hFC; u8 p2[0x17A]; } Pa_h6C28;
typedef struct { s32 x, y, z, w; } V4_h6C28;
typedef struct { u8 p[0x74]; Pa_h6C28 *w74; } Ga_h6C28;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x6E]; s16 h28C, h28E; } Gc_h6C28;
extern void func_800B6C28_h6C28(void) asm("func_800B6C28");
extern Gc_h6C28 D_800E3A50_h6C28 asm("D_800E3A50");
extern Ga_h6C28 D_800E2508_h6C28 asm("D_800E2508");
extern s32 func_80025114_h6C28(s32) asm("func_80025114");
extern s32 func_80025044_h6C28(s32) asm("func_80025044");
extern s32 D_800724F0_h6C28[] asm("D_800724F0");
extern void func_800B569C_h6C28(s32, s32) asm("func_800B569C");
void func_800B6C28_h6C28(void) {
    V4_h6C28 a, b;
    s32 r, i;

    D_800E3A50_h6C28.h28E = 0;
    D_800E3A50_h6C28.h28C = 0;
    r = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].hFA & 0xFFF;
    a.x = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].w3C - (func_80025114_h6C28(r + 0x200) << 11);
    a.y = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].w40;
    a.z = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].w44 + (func_80025044_h6C28(r + 0x200) << 11);
    b.x = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].w3C - (func_80025114_h6C28(r - 0x200) << 11);
    b.y = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].w40;
    b.z = D_800E2508_h6C28.w74[D_800E3A50_h6C28.h21C].w44 + (func_80025044_h6C28(r - 0x200) << 11);
    if (D_800724F0_h6C28[1] != 0xFF) {
        D_800E2508_h6C28.w74[D_800724F0_h6C28[1]].w3C = a.x;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[1]].w40 = a.y;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[1]].w44 = a.z;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[1]].hFC = r - 0x400;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[1]].hFA = r;
    }
    if (D_800724F0_h6C28[2] != 0xFF) {
        D_800E2508_h6C28.w74[D_800724F0_h6C28[2]].w3C = b.x;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[2]].w40 = b.y;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[2]].w44 = b.z;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[2]].hFC = r - 0x400;
        D_800E2508_h6C28.w74[D_800724F0_h6C28[2]].hFA = r;
    }
    for (i = 0; i < 0x80; i++) func_800B569C_h6C28(D_800E3A50_h6C28.h21C, 0);
    if (D_800724F0_h6C28[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) func_800B569C_h6C28(D_800724F0_h6C28[1], 1);
    }
}

typedef struct { s32 x, y, z; } V3_h6FA8;
typedef struct { s32 x, y, z, w; } V4_h6FA8;
typedef struct { u8 p[0x3C]; V3_h6FA8 pos; u8 p1[0x98]; u16 hE0, hE2; u8 p2[0x10]; u16 hF4; u8 p3[4]; u16 hFA; u8 p4[0x10]; u16 h10C; u8 p5[0x166]; u32 w274; } Pe_h6FA8;
typedef struct { V3_h6FA8 pos; s32 wC; s16 h10; u16 h12; } Sl_h6FA8;
typedef struct { u8 p[0x74]; Pe_h6FA8 *w74; } Es_h6FA8;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x9E]; Sl_h6FA8 a[3]; u8 p2[0x3D4]; u32 w6CC; } Eq_h6FA8;
typedef struct { u8 p[0x228]; s32 w228; } Gs_h6FA8;
extern void func_800B6FA8_h6FA8(void) asm("func_800B6FA8");
extern Gs_h6FA8 *D_1F800004_h6FA8 asm("D_1F800004");
extern u8 *D_800E14B8_h6FA8 asm("D_800E14B8");
extern s32 D_800724F0_h6FA8[] asm("D_800724F0");
extern Es_h6FA8 D_800E2508_h6FA8 asm("D_800E2508");
extern Eq_h6FA8 D_800E3A50_h6FA8 asm("D_800E3A50");
extern s32 D_800E6480_h6FA8 asm("D_800E6480");
extern s32 func_80025114_h6FA8(s32) asm("func_80025114");
extern s32 func_80025044_h6FA8(s32) asm("func_80025044");
extern s32 func_800AF4B4_h6FA8(s32, s32) asm("func_800AF4B4");
extern void VectorNormal_h6FA8(V4_h6FA8 *, V4_h6FA8 *) asm("VectorNormal");
extern s32 func_80027684_h6FA8(s32, s32) asm("func_80027684");
extern void func_800B6C28_h6FA8(void) asm("func_800B6C28");
#define PL D_800E2508_h6FA8.w74[D_800E3A50_h6FA8.h21C]
void func_800B6FA8_h6FA8(void) {
    V4_h6FA8 v, o;
    s32 i, n, d, ang, spd;
    Pe_h6FA8 *p;
    V3_h6FA8 *a, *b, *c, *e;

    n = 0;
    if (D_800E14B8_h6FA8[D_1F800004_h6FA8->w228 + 1] != 1) {
        D_800E3A50_h6FA8.w6CC |= 0x10;
        for (i = 0; i < 3; i++) {
            D_800E3A50_h6FA8.a[i].h12 = PL.hFA & 0xFFF;
            if (D_800724F0_h6FA8[i] != 0xFF) {
                D_800E3A50_h6FA8.a[i].h10 = 0;
            } else {
                D_800E3A50_h6FA8.a[i].h10 = 1;
            }
        }
        D_800E3A50_h6FA8.a[0].h10 = 1;
        a = &D_800E3A50_h6FA8.a[0].pos;
        ang = PL.hFA & 0xFFF;
        b = &PL.pos;
        a->x = b->x;
        a->y = b->y;
        a->z = b->z;
        c = &D_800E3A50_h6FA8.a[1].pos;
        c->x = PL.pos.x - func_80025114_h6FA8(ang + 0x200) * 0x800;
        c->y = PL.pos.y;
        c->z = PL.pos.z + func_80025044_h6FA8(ang + 0x200) * 0x800;
        e = &D_800E3A50_h6FA8.a[2].pos;
        e->x = PL.pos.x - func_80025114_h6FA8(ang - 0x200) * 0x800;
        e->y = PL.pos.y;
        e->z = PL.pos.z + func_80025044_h6FA8(ang - 0x200) * 0x800;
        D_1F800004_h6FA8->w228 += 2;
    } else {
        for (i = 0; i < 3; i++) {
            if (D_800724F0_h6FA8[i] != 0xFF) {
                p = &D_800E2508_h6FA8.w74[D_800724F0_h6FA8[i]];
                p->w274 |= 0x100;
                spd = p->h10C;
                switch (D_800E3A50_h6FA8.a[i].h10) {
                case 0:
                    d = func_800AF4B4_h6FA8((D_800E3A50_h6FA8.a[i].pos.x - p->pos.x) >> 16, (D_800E3A50_h6FA8.a[i].pos.z - p->pos.z) >> 16) << 4;
                    if (!(spd * 2 < d)) {
                        V3_h6FA8 *q = &D_800E3A50_h6FA8.a[i].pos;

                        p->pos.x = q->x;
                        p->pos.y = q->y;
                        p->pos.z = q->z;
                        p->hF4 = p->hE0;
                        p->hFA = D_800E3A50_h6FA8.a[i].h12 | 0x8000;
                        D_800E3A50_h6FA8.a[i].h10 = 1;
                    } else {
                        v.x = (D_800E3A50_h6FA8.a[i].pos.x - p->pos.x) >> 16;
                        v.y = (D_800E3A50_h6FA8.a[i].pos.y - p->pos.y) >> 16;
                        v.z = (D_800E3A50_h6FA8.a[i].pos.z - p->pos.z) >> 16;
                        VectorNormal_h6FA8(&v, &o);
                        p->pos.x += o.x * spd;
                        p->pos.y += o.y * spd;
                        p->pos.z += o.z * spd;
                        p->hF4 = p->hE2;
                        p->hFA = (-func_80027684_h6FA8((D_800E3A50_h6FA8.a[i].pos.z - p->pos.z) >> 16, (D_800E3A50_h6FA8.a[i].pos.x - p->pos.x) >> 16) & 0xFFF) | 0x8000;
                    }
                    break;
                case 1:
                    p->hF4 = p->hE0;
                    n++;
                    p->hFA = D_800E3A50_h6FA8.a[i].h12 | 0x8000;
                    break;
                }
            } else {
                n++;
            }
        }
    }
    if (n == 3) {
        func_800B6C28_h6FA8();
        D_800E3A50_h6FA8.w6CC &= ~0x10;
        D_1F800004_h6FA8->w228 += 2;
    }
    D_800E6480_h6FA8 = 1;
}

s32 func_800B74B0(u8 *p, s32 a1) {
    u16 h;
    if ((*(u32 *)(p + 0x270) >> 12) & 1) {
        return a1;
    }
    if (!(a1 & 0x80)) {
        return a1;
    }
    h = *(u16 *)(p + 0xE0);
    if (!(h & 0x80)) {
        return (s16)h;
    }
    return 1;
}

typedef struct { s32 w0, w4, w8; } Fl_h74FC;
typedef struct { u8 p[0xD8]; s32 wD8, wDC; s16 hE0; u8 p1[0x12]; s16 hF4; u8 p2[0x15E]; Fl_h74FC *w254; u8 p3[0x18]; u32 a0 : 11, b11 : 1, b12 : 1, a13 : 19; s32 w274; } Ob_h74FC;
typedef struct { u8 p[0x74]; Ob_h74FC *w74; } Mg_h74FC;
typedef struct { u8 p[0x228]; s32 w228; } Tk_h74FC;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Ch_h74FC;
extern void func_800B74FC_h74FC(void) asm("func_800B74FC");
extern Tk_h74FC *D_1F800004_h74FC asm("D_1F800004");
extern u8 *D_800E14B8_h74FC asm("D_800E14B8");
extern u8 D_800E546C_h74FC asm("D_800E546C");
extern s32 D_800E6480_h74FC asm("D_800E6480");
extern Mg_h74FC D_800E2508_h74FC asm("D_800E2508");
extern Ch_h74FC D_8006EBC8_h74FC[] asm("D_8006EBC8");
extern s32 D_8007E6C0_h74FC[] asm("D_8007E6C0");
extern u8 D_800E25A8_h74FC asm("D_800E25A8");
extern s32 func_800BDC54_h74FC(void) asm("func_800BDC54");
extern s32 func_800C6BA4_h74FC(s32) asm("func_800C6BA4");
extern s32 func_800B9E74_h74FC(s32) asm("func_800B9E74");
extern s32 func_80044EE0_h74FC(s32) asm("func_80044EE0");
extern s32 func_800B74B0_h74FC(Ob_h74FC *, s16) asm("func_800B74B0");
extern void func_8009635C_h74FC(s32, s32, s32) asm("func_8009635C");
extern void func_80096888_h74FC(s32) asm("func_80096888");
extern void func_8003D504_h74FC(Fl_h74FC *) asm("func_8003D504");
extern void func_8004582C_h74FC(s32) asm("func_8004582C");
extern Fl_h74FC *func_8003D8F4_h74FC(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h74FC(s32, Fl_h74FC *, s32) asm("func_80045F14");
extern void func_800977C4_h74FC(s32, s32) asm("func_800977C4");
extern void func_8009B098_h74FC(s32, s32) asm("func_8009B098");
void func_800B74FC_h74FC(void) {
    s32 n, k, id;
    Fl_h74FC *f;

    if (D_800E14B8_h74FC[D_1F800004_h74FC->w228 + 1] == 0) {
        if (func_800BDC54_h74FC() == -1) {
            D_800E6480_h74FC = 1;
            return;
        }
        n = func_800C6BA4_h74FC(2);
        if (n != 0xFF && (k = func_800B9E74_h74FC(n)) != -1) {
        if (D_800E2508_h74FC.w74[n].b12) {
            func_80044EE0_h74FC(0);
            D_800E2508_h74FC.w74[n].hF4 = D_800E2508_h74FC.w74[n].hE0;
            D_800E2508_h74FC.w74[n].w274 |= 0x100;
            func_8009635C_h74FC(D_800E2508_h74FC.w74[n].wD8, func_800B74B0_h74FC(&D_800E2508_h74FC.w74[n], D_800E2508_h74FC.w74[n].hE0), 0);
            func_80096888_h74FC(D_800E2508_h74FC.w74[n].wD8);
            if (D_800E2508_h74FC.w74[n].b11) {
                func_8009635C_h74FC(D_800E2508_h74FC.w74[n].wDC, func_800B74B0_h74FC(&D_800E2508_h74FC.w74[n], D_800E2508_h74FC.w74[n].hE0), 0);
                func_80096888_h74FC(D_800E2508_h74FC.w74[n].wDC);
            }
            func_8003D504_h74FC(D_800E2508_h74FC.w74[n].w254);
        }
        id = D_8006EBC8_h74FC[D_8007E6C0_h74FC[k]].b2D + 0x795;
        D_800E25A8_h74FC = 1;
        func_80044EE0_h74FC(0);
        func_8004582C_h74FC(5);
        D_800E2508_h74FC.w74[n].w254 = func_8003D8F4_h74FC(0x8000, 0, 2);
        D_800E2508_h74FC.w74[n].b12 = 1;
        func_80045F14_h74FC(id, D_800E2508_h74FC.w74[n].w254, 0);
        D_1F800004_h74FC->w228 += 3;
        } else {
            D_800E6480_h74FC = 1;
            D_1F800004_h74FC->w228 += 5;
        }
    } else {
        if (D_800E546C_h74FC != 0) {
            func_80044EE0_h74FC(0);
        }
        if (func_80044EE0_h74FC(1) != 0) {
            D_800E6480_h74FC = 1;
            return;
        }
        func_80044EE0_h74FC(0);
        n = func_800C6BA4_h74FC(-1);
        f = D_800E2508_h74FC.w74[n].w254;
        func_800977C4_h74FC(D_800E2508_h74FC.w74[n].wD8, (s32)f + f->w4);
        func_8009B098_h74FC(D_800E2508_h74FC.w74[n].wD8, (s32)f + f->w8);
        if (D_800E2508_h74FC.w74[n].b11) {
            f = D_800E2508_h74FC.w74[n].w254;
            func_800977C4_h74FC(D_800E2508_h74FC.w74[n].wDC, (s32)f + f->w4);
            func_8009B098_h74FC(D_800E2508_h74FC.w74[n].wDC, (s32)f + f->w8);
        }
        D_800E25A8_h74FC = 0;
        D_1F800004_h74FC->w228 += 2;
    }
}

typedef struct { u8 p[0x24]; s16 f24; } D_b78;
typedef struct {
    u8 p[0xD8]; D_b78 *fD8; s32 fDC; u8 q[0xF6 - 0xE0]; u16 fF6; u8 r[0x254 - 0xF8]; s32 f254; u8 s[0x270 - 0x258];
    u32 b0 : 11; u32 b11 : 1; u32 b12 : 1; u32 b13 : 19; s32 f274;
} A_b78;
typedef struct { u8 p[0x74]; A_b78 *a; } G_b78;
extern G_b78 D_800E2508_b78 asm("D_800E2508");
extern s32 D_800E6480;
s32 func_800BDC54(void);
s32 func_800C6BA4(s32);
void func_80097800(s32);
void func_8003D504(s32);
void func_800B78E0(void) {
    s32 n;
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    n = func_800C6BA4(1);
    if (n != 0xFF) {
        G_b78 *g = &D_800E2508_b78;
        if (g->a[n].b12) {
            if ((g->a[n].fF6 & 0x80) || g->a[n].fD8->f24 != 0) {
                D_800E6480 = 1;
                return;
            }
            func_80097800((s32)g->a[n].fD8);
            if (g->a[n].b11) {
                func_80097800(g->a[n].fDC);
            }
            func_8003D504(g->a[n].f254);
            g->a[n].b12 = 0;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x228]; s32 pc; } C_b7a;
extern C_b7a *D_1F800004_b7a asm("D_1F800004");
s32 func_80044EE0_b7a(s32) asm("func_80044EE0");
extern u8 *D_800E5FA0;
extern u8 D_800E5798;
extern s32 D_800E6480;
s32 func_800BDC54(void);
void func_8004AC00(u8 *, s32);
void func_8003D504(s32);
u8 *func_8003D8F4(s32, s32, s32);
void func_800B7A24(void) {
    s32 id;
    if (D_800E14B8[D_1F800004_b7a->pc + 1] == 0) {
        if (func_800BDC54() == -1) {
            D_800E6480 = 1;
            return;
        }
        id = func_800B5C1C(2) + 0x8B;
        func_80044EE0_b7a(0);
        func_8004582C(10);
        func_80045F14(id, D_800E5FA0 = func_8003D8F4(func_80044924(id), 0, 2), 0);
        func_8004582C(5);
        D_800E5798 = 1;
        D_1F800004_b7a->pc += 4;
        return;
    }
    if (func_80044EE0_b7a(1) != 0) {
        D_800E6480 = 1;
        return;
    }
    func_80044EE0_b7a(0);
    func_8004AC00(D_800E5FA0, 1);
    func_8003D504((s32)D_800E5FA0);
    D_800E5798 = 0;
    D_1F800004_b7a->pc += 2;
}

typedef struct { s32 w0, w4, w8; } Hd_h7B58;
typedef struct { u8 p[0xD8]; s32 wD8, wDC; s16 hE0; u8 p1[0x12]; s16 hF4; u8 p2[0x15E]; Hd_h7B58 *w254; u8 p3[0x18]; u32 b0 : 11; u32 b11 : 1; u32 b12 : 1; u32 b13 : 19; s32 w274; } Ob_h7B58;
typedef struct { u8 p[0x74]; Ob_h7B58 *w74; } Gl_h7B58;
typedef struct { u8 p[0x228]; s32 w228; } Sc_h7B58;
extern void func_800B7B58_h7B58(void) asm("func_800B7B58");
extern Sc_h7B58 *D_1F800004_h7B58 asm("D_1F800004");
extern u8 *D_800E14B8_h7B58 asm("D_800E14B8");
extern s32 D_800E6480_h7B58 asm("D_800E6480");
extern Gl_h7B58 D_800E2508_h7B58 asm("D_800E2508");
extern u8 D_800E25A8_h7B58 asm("D_800E25A8");
extern s32 func_800BDC54_h7B58(void) asm("func_800BDC54");
extern s32 func_800C6BA4_h7B58(s32) asm("func_800C6BA4");
extern s32 func_800B5C1C_h7B58(s32) asm("func_800B5C1C");
extern s32 func_800B74B0_h7B58(Ob_h7B58 *, s32) asm("func_800B74B0");
extern void func_8009635C_h7B58(s32, s32, s32) asm("func_8009635C");
extern void func_80096888_h7B58(s32) asm("func_80096888");
extern void func_8003D504_h7B58(Hd_h7B58 *) asm("func_8003D504");
extern s32 func_80044EE0_h7B58(s32) asm("func_80044EE0");
extern void func_8004582C_h7B58(s32) asm("func_8004582C");
extern Hd_h7B58 *func_8003D8F4_h7B58(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h7B58(s32, Hd_h7B58 *, s32) asm("func_80045F14");
extern void func_800977C4_h7B58(s32, s32) asm("func_800977C4");
extern void func_8009B098_h7B58(s32, s32) asm("func_8009B098");
void func_800B7B58_h7B58(void) {
    s32 id, k, sz;
    Hd_h7B58 *h;

    if (D_800E14B8_h7B58[D_1F800004_h7B58->w228 + 1] == 0) {
        if (func_800BDC54_h7B58() == -1) {
            D_800E6480_h7B58 = 1;
            return;
        }
        id = func_800C6BA4_h7B58(2);
        k = func_800B5C1C_h7B58(3);
        if (!(k & 0x100)) {
            k = (k & 0xFF) + 0x7D6;
            sz = 0xC000;
        } else {
            k = (k & 0xFF) + 0x795;
            sz = 0x8000;
        }
        if (id != 0xFF) {
            if (D_800E2508_h7B58.w74[id].b12) {
                D_800E2508_h7B58.w74[id].hF4 = D_800E2508_h7B58.w74[id].hE0;
                D_800E2508_h7B58.w74[id].w274 |= 0x100;
                func_8009635C_h7B58(D_800E2508_h7B58.w74[id].wD8, func_800B74B0_h7B58(&D_800E2508_h7B58.w74[id], D_800E2508_h7B58.w74[id].hE0), 0);
                func_80096888_h7B58(D_800E2508_h7B58.w74[id].wD8);
                if (D_800E2508_h7B58.w74[id].b11) {
                    func_8009635C_h7B58(D_800E2508_h7B58.w74[id].wDC, func_800B74B0_h7B58(&D_800E2508_h7B58.w74[id], D_800E2508_h7B58.w74[id].hE0), 0);
                    func_80096888_h7B58(D_800E2508_h7B58.w74[id].wDC);
                }
                func_8003D504_h7B58(D_800E2508_h7B58.w74[id].w254);
            }
            D_800E25A8_h7B58 = 1;
            func_80044EE0_h7B58(0);
            func_8004582C_h7B58(5);
            D_800E2508_h7B58.w74[id].w254 = func_8003D8F4_h7B58(sz, 0, 2);
            D_800E2508_h7B58.w74[id].b12 = 1;
            func_80045F14_h7B58(k, D_800E2508_h7B58.w74[id].w254, 0);
            D_1F800004_h7B58->w228 += 5;
        } else {
            D_800E6480_h7B58 = 1;
            D_1F800004_h7B58->w228 += 7;
        }
    } else {
        if (func_80044EE0_h7B58(1) != 0) {
            D_800E6480_h7B58 = 1;
            return;
        }
        func_80044EE0_h7B58(0);
        id = func_800C6BA4_h7B58(-3);
        h = D_800E2508_h7B58.w74[id].w254;
        func_800977C4_h7B58(D_800E2508_h7B58.w74[id].wD8, (s32)h + h->w4);
        func_8009B098_h7B58(D_800E2508_h7B58.w74[id].wD8, (s32)h + h->w8);
        if (D_800E2508_h7B58.w74[id].b11) {
            h = D_800E2508_h7B58.w74[id].w254;
            func_800977C4_h7B58(D_800E2508_h7B58.w74[id].wDC, (s32)h + h->w4);
            func_8009B098_h7B58(D_800E2508_h7B58.w74[id].wDC, (s32)h + h->w8);
        }
        D_800E25A8_h7B58 = 0;
        D_1F800004_h7B58->w228 += 2;
    }
}

typedef struct { u8 p[0xF4]; s16 hF4; u8 p1[0x16E]; s16 h264; u8 p2[0xA]; u32 w270, w274; } Pe_h7EF8;
typedef struct { u8 p[0x58]; s32 w58, w5C, w60, w64; u8 p1[0xC]; Pe_h7EF8 *w74; u8 p2[0x20]; s32 w98; } Es_h7EF8;
typedef struct { u8 p[0x6CC]; u32 w6CC; } Eq_h7EF8;
typedef struct { u8 p[0x228]; s32 w228; } Gs_h7EF8;
extern void func_800B7EF8_h7EF8(void) asm("func_800B7EF8");
extern u32 D_800E411C_h7EF8 asm("D_800E411C");
extern u8 D_800E5630_h7EF8 asm("D_800E5630");
extern s16 D_800E5462_h7EF8 asm("D_800E5462");
extern s32 D_800724F0_h7EF8[] asm("D_800724F0");
extern Es_h7EF8 D_800E2508_h7EF8 asm("D_800E2508");
extern Eq_h7EF8 D_800E3A50_h7EF8 asm("D_800E3A50");
extern Gs_h7EF8 *D_1F800004_h7EF8 asm("D_1F800004");
extern s32 D_800E6480_h7EF8 asm("D_800E6480");
void func_800B7EF8_h7EF8(void) {
    s32 i, n;

    if (!((D_800E411C_h7EF8 >> 3) & 1)) {
        if (D_800E5630_h7EF8 == 0) {
            D_800E5462_h7EF8 = 0xF0;
        } else {
            D_800E5462_h7EF8--;
        }
        D_800E5630_h7EF8 = 1;
        for (i = 0, n = 0; i < 3; i++) {
            if (D_800724F0_h7EF8[i] == 0xFF) {
                n++;
            } else if (D_800E2508_h7EF8.w74[D_800724F0_h7EF8[i]].hF4 != 2) {
                if (D_800E2508_h7EF8.w74[D_800724F0_h7EF8[i]].hF4 != 3) {
                    n++;
                }
            }
        }
        if (n == 3 || D_800E5462_h7EF8 == 0) {
            D_800E3A50_h7EF8.w6CC |= 0x10;
            D_1F800004_h7EF8->w228 += 1;
            D_800E5630_h7EF8 = 0;
        }
    }
    D_800E6480_h7EF8 = 1;
}

typedef struct { s16 x, y, z, w; } S4_h8020;
typedef struct { s16 x, y, o, z, f, u; } Tg_h8020;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x7A]; Tg_h8020 t[3]; u8 p2[0x410]; u32 a : 3; u32 f3 : 1; u32 f4 : 1; u32 b : 27; } Fe_h8020;
typedef struct { s32 w0; s16 h4, h6; u8 p[0xC]; } Ev_h8020;
typedef struct { u8 p[0x38]; s32 w38; u8 p0[2]; s16 h3E; s32 w40; u8 p1[2]; s16 h46; s32 w48; u8 p2[0xCC]; Ev_h8020 e[8]; u8 p3[0x70]; s32 w228, w22C; s16 h230; u8 p4[0x3E]; u32 q0 : 1; u32 q1 : 1; u32 q2 : 5; u32 q7 : 1; u32 q8 : 2; u32 q10 : 1; u32 q11 : 21; s32 w274; } Ob_h8020;
typedef struct { u8 p[0x68]; s32 w68; void *w6C; s32 w70; Ob_h8020 *w74; } Fd_h8020;
typedef struct { u8 p[0x228]; s32 w228; } Vm_h8020;
extern Fe_h8020 D_800E3A50_h8020 asm("D_800E3A50");
extern Fd_h8020 D_800E2508_h8020 asm("D_800E2508");
extern s32 D_800E6488_h8020 asm("D_800E6488");
extern s32 D_800E648C_h8020 asm("D_800E648C");
extern s32 func_800B5C1C_h8020(s32) asm("func_800B5C1C");
extern Vm_h8020 *D_1F800004_h8020 asm("D_1F800004");
extern u8 *D_800E14B8_h8020 asm("D_800E14B8");
extern s32 func_800B5C54_h8020(s32, s32, s32) asm("func_800B5C54");
extern s32 func_80025114_h8020(s32) asm("func_80025114");
extern s32 func_80025044_h8020(s32) asm("func_80025044");
extern s32 D_800724F0_h8020[] asm("D_800724F0");
extern s32 func_800AEA18_h8020(s32, s32, S4_h8020 *, S4_h8020 *, s32, s32) asm("func_800AEA18");
extern s32 D_800E6480_h8020 asm("D_800E6480");
void func_800B8020(void) {
    S4_h8020 a, c, u;
    s16 r;
    s32 ang;
    s32 i = 0;
    s32 z;

    if (D_800E3A50_h8020.f3 == 0) {
        D_800E3A50_h8020.f3 = 1;
        D_800E3A50_h8020.f4 = 1;
        D_800E6488_h8020 = D_800E2508_h8020.w74[D_800E3A50_h8020.h21C].h3E;
        D_800E648C_h8020 = D_800E2508_h8020.w74[D_800E3A50_h8020.h21C].h46;
        r = func_800B5C1C_h8020(6);
        D_800E3A50_h8020.t[2].u = D_800E3A50_h8020.t[1].u = D_800E3A50_h8020.t[0].u = r;
        ang = r;
        D_800E3A50_h8020.t[2].z = D_800E3A50_h8020.t[1].z = D_800E3A50_h8020.t[0].z = D_800E14B8_h8020[D_1F800004_h8020->w228 + 8];
        D_800E3A50_h8020.t[0].x = func_800B5C54_h8020(1, D_800E14B8_h8020[D_1F800004_h8020->w228 + 5], 0x80);
        D_800E3A50_h8020.t[0].y = func_800B5C54_h8020(3, D_800E14B8_h8020[D_1F800004_h8020->w228 + 5], 0x40);
        D_800E3A50_h8020.t[1].x = ((D_800E3A50_h8020.t[0].x << 16) - (func_80025114_h8020(ang + 0x200) << 11)) >> 16;
        D_800E3A50_h8020.t[1].y = ((D_800E3A50_h8020.t[0].y << 16) + (func_80025044_h8020(ang + 0x200) << 11)) >> 16;
        D_800E3A50_h8020.t[2].x = ((D_800E3A50_h8020.t[0].x << 16) - (func_80025114_h8020(ang - 0x200) << 11)) >> 16;
        D_800E3A50_h8020.t[2].y = ((D_800E3A50_h8020.t[0].y << 16) + (func_80025044_h8020(ang - 0x200) << 11)) >> 16;
        for (; i < 3; i++) {
            if (D_800724F0_h8020[i] != 0xFF) {
                D_800E3A50_h8020.t[i].f = 0;
                if (func_800AEA18_h8020(D_800E3A50_h8020.t[i].x, D_800E3A50_h8020.t[i].y, &a, &c, D_800E3A50_h8020.t[i].z, 0) != -1) {
                    D_800E3A50_h8020.t[i].o = a.y;
                } else {
                    D_800E3A50_h8020.t[i].o = D_800E2508_h8020.w74[D_800E3A50_h8020.h21C].w40 >> 16;
                }
            } else {
                D_800E3A50_h8020.t[i].f = 1;
            }
        }
        {
            s16 one;
            s16 q;
            do { /* FAKE: only steers register allocation */
                one = 1;
                q = D_800E3A50_h8020.f4;
            } while (0);
            D_800E3A50_h8020.t[0].f = one;
            if (q == 1) {
                D_800E3A50_h8020.t[2].f = q;
                D_800E3A50_h8020.t[1].f = q;
                asm volatile ("" : : "r"(one)); /* FAKE: keeps `one` alive */
            }
        }
        D_1F800004_h8020->w228 += 9;
    }
    D_800E6480_h8020++;
}

typedef struct { s16 x, y, z, w; } S4_h82E0;
typedef struct { s16 x, y, o, z, f, u; } Tg_h82E0;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x7A]; Tg_h82E0 t[3]; u8 p2[0x410]; union { u32 w; struct { u32 a : 3; u32 f3 : 1; u32 f4 : 1; u32 b : 27; } s; } f; } Fe_h82E0;
typedef struct { u8 p[0x3E]; s16 h3E; u8 p1[6]; s16 h46; u8 p2[0x230]; } Ob_h82E0;
typedef struct { u8 p[0x228]; s32 w228; } Vm_h82E0;
extern void func_800B82E0_h82E0(void) asm("func_800B82E0");
extern Fe_h82E0 D_800E3A50_h82E0 asm("D_800E3A50");
extern Ob_h82E0 *D_800E257C_h82E0 asm("D_800E257C");
extern s32 D_800E6488_h82E0 asm("D_800E6488");
extern s32 D_800E648C_h82E0 asm("D_800E648C");
extern Vm_h82E0 *D_1F800004_h82E0 asm("D_1F800004");
extern u8 *D_800E14B8_h82E0 asm("D_800E14B8");
extern s32 func_800B5C54_h82E0(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800B5C1C_h82E0(s32) asm("func_800B5C1C");
extern s32 D_800724F0_h82E0[] asm("D_800724F0");
extern void func_800AEA18_h82E0(s32, s32, S4_h82E0 *, S4_h82E0 *, s32, s32) asm("func_800AEA18");
extern struct { s32 v; } D_800E6480_h82E0 asm("D_800E6480");
void func_800B82E0_h82E0(void) {
    Fe_h82E0 *p;
    S4_h82E0 a, c, unused; /* FAKE: `unused` sets the frame size */
    s32 i;
    s16 one, q;

    if (D_800E3A50_h82E0.f.s.f3 == 0) {
        D_800E3A50_h82E0.f.s.f3 = 1;
        D_800E3A50_h82E0.f.s.f4 = 1;
        D_800E6488_h82E0 = D_800E257C_h82E0[D_800E3A50_h82E0.h21C].h3E;
        D_800E648C_h82E0 = D_800E257C_h82E0[D_800E3A50_h82E0.h21C].h46;
        D_800E3A50_h82E0.t[0].x = func_800B5C54_h82E0(1, D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0xD], 0x80);
        D_800E3A50_h82E0.t[0].y = func_800B5C54_h82E0(3, D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0xD], 0x40);
        D_800E3A50_h82E0.t[1].x = func_800B5C54_h82E0(5, D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0xD], 0x20);
        D_800E3A50_h82E0.t[1].y = func_800B5C54_h82E0(7, D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0xD], 0x10);
        D_800E3A50_h82E0.t[2].x = func_800B5C54_h82E0(9, D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0xD], 0x8);
        D_800E3A50_h82E0.t[2].y = func_800B5C54_h82E0(11, D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0xD], 0x4);
        D_800E3A50_h82E0.t[0].u = func_800B5C1C_h82E0(0xE);
        D_800E3A50_h82E0.t[1].u = func_800B5C1C_h82E0(0x10);
        D_800E3A50_h82E0.t[2].u = func_800B5C1C_h82E0(0x12);
        D_800E3A50_h82E0.t[0].z = D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0x14];
        D_800E3A50_h82E0.t[1].z = D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0x15];
        D_800E3A50_h82E0.t[2].z = D_800E14B8_h82E0[D_1F800004_h82E0->w228 + 0x16];
        for (i = 0; i < 3; i++) {
            if (D_800724F0_h82E0[i] != 0xFF) {
                D_800E3A50_h82E0.t[i].f = 0;
                func_800AEA18_h82E0(D_800E3A50_h82E0.t[i].x, D_800E3A50_h82E0.t[i].y, &a, &c, D_800E3A50_h82E0.t[i].z, 0);
                do { /* FAKE: only steers scheduling */
                    D_800E3A50_h82E0.t[i].o = a.y;
                } while (0);
            } else {
                D_800E3A50_h82E0.t[i].f = 1;
            }
        }
        p = &D_800E3A50_h82E0;
        one = 1;
        q = p->f.s.f4;
        p->t[0].f = one;
        if (q == 1) {
            p->t[2].f = q;
            p->t[1].f = q;
            __asm__("" : : "r"(one)); /* FAKE: keeps the two constants 1 apart */
        }
        D_1F800004_h82E0->w228 += 0x17;
    }
    if (p) i = 1; /* FAKE: leaves no code, decides the delay slot of the first branch */
    D_800E6480_h82E0.v++;
}

typedef struct { u8 p[0x284]; s16 a; s16 b; s16 c; s16 d; } S_b85;
extern S_b85 D_800E3A50_b85 asm("D_800E3A50");
void func_800B857C(void) {
    D_800E3A50_b85.a = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x80);
    D_800E3A50_b85.b = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x40);
    D_800E3A50_b85.c = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x20);
    D_800E3A50_b85.d = func_800B5C54(7, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 9], 0x10);
    *(s32 *)(D_1F800004 + 0x228) += 10;
}

typedef struct { u8 p[0x38]; s32 f38; s32 f3C; s32 f40; s32 f44; u8 q[0x228 - 0x48]; s32 pc; u8 r[0x270 - 0x22C]; u32 f270; } C_b86;
extern C_b86 *D_1F800004_b86 asm("D_1F800004");
extern u8 D_800E546C;
extern s32 D_800E6474;
s32 func_800B057C_2(s32, s32) asm("func_800B057C");
void func_800B865C(void) {
    s32 v;
    C_b86 *c;
    D_1F800004_b86->f3C = func_800B5C54(1, D_800E14B8[D_1F800004_b86->pc + 7], 0x80) << 16;
    D_1F800004_b86->f44 = func_800B5C54(3, D_800E14B8[D_1F800004_b86->pc + 7], 0x40) << 16;
    v = func_800B5C54(5, D_800E14B8[D_1F800004_b86->pc + 7], 0x20);
    c = D_1F800004_b86;
    c->f38 |= 0x40;
    c->f40 = v << 16;
    v = c->f40;
    if (D_800E546C != 0) {
        func_800B06E0_2(D_800E6474, 0);
    } else if ((c->f270 >> 19) & 1) {
        func_800B057C_2(D_800E6474, 0);
    }
    D_1F800004_b86->f40 = v;
    D_1F800004_b86->f270 |= 0x10000;
    D_1F800004_b86->pc += 8;
}

typedef struct { u8 p[0x38]; u32 f38; s32 f3C; u8 q[4]; s32 f44; u8 r[0x228 - 0x48]; s32 pc; u8 s[0x270 - 0x22C]; u32 f270; } C_b87;
extern C_b87 *D_1F800004_b87 asm("D_1F800004");
extern s32 D_800E6474;
void func_800B06E0_2(s32, s32) asm("func_800B06E0");
void func_800B878C(void) {
    D_1F800004_b87->f3C = func_800B5C54(1, D_800E14B8[D_1F800004_b87->pc + 5], 0x80) << 16;
    D_1F800004_b87->f44 = func_800B5C54(3, D_800E14B8[D_1F800004_b87->pc + 5], 0x40) << 16;
    D_1F800004_b87->f38 &= ~0x40;
    func_800B06E0_2(D_800E6474, func_800B5C1C(6));
    D_1F800004_b87->f270 |= 0x10000;
    D_1F800004_b87->pc += 8;
}

s32 func_80025044(s32);
void func_800B8854(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    s32 a = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x20);
    func_800B5B98(v, (func_80025044(a) * b) >> 12);
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

typedef struct { u8 p[0x228]; s32 pc; } C_b89;
extern C_b89 *D_1F800004_b89 asm("D_1F800004");
extern u8 D_800E546C;
extern s32 D_80076688;
extern u8 D_800E60C8;
extern s32 D_800E5614;
extern s32 D_8007257C;
extern s32 D_800E6470;
extern s32 D_800E6480;
s32 func_800BDC54(void);
s32 func_8001BF48(s32, s32, s32, s32);
void func_800B8910(void) {
    s32 a;
    if (D_800E546C != 0) {
        D_80076688 = func_800B5C1C(3);
        D_800E60C8 = 1;
        D_800E5614 = func_800B5C1C(1);
        D_1F800004_b89->pc += 5;
        return;
    }
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        D_1F800004_b89->pc--;
        return;
    }
    a = func_800B5C1C(1);
    D_8007257C = 1;
    if (func_8001BF48(a, 0, 0, func_800B5C1C(3)) == 0) {
        D_800E6470++;
        D_1F800004_b89->pc += 5;
        return;
    }
    D_800E6480 = 1;
    D_1F800004_b89->pc--;
}

typedef struct { u8 p[0x228]; s32 pc; } C_b8a;
extern C_b8a *D_1F800004_b8a asm("D_1F800004");
extern u8 D_800E546C;
extern s32 D_80076688;
extern u8 D_800E60C8;
extern s32 D_800E5614;
extern s32 D_8007257C;
extern s32 D_800E6470;
extern s32 D_800E6480;
s32 func_8001B788(s32);
s32 func_8001BF6C(s32, s32, s32);
void func_800B8A30(void) {
    s32 a;
    if (D_800E546C != 0) {
        D_80076688 = 0x7F;
        D_800E60C8 = 1;
        D_800E5614 = func_800B5C1C(1);
        D_1F800004_b8a->pc += 3;
        return;
    }
    if (func_800BDC54() != -1) {
        a = func_800B5C1C(1);
        if (a != 0xFF) {
            s32 r = func_8001B788(a);
            if (r == 1) {
                D_8007257C = r;
            }
        }
        if (func_8001BF6C(a, 0, 0) == 0) {
            D_800E6470++;
            D_1F800004_b8a->pc += 3;
            return;
        }
    }
    D_800E6480 = 1;
}

s32 func_8001BF6C(s32, s32, s32);
s32 func_800BDC54(void);
void func_800B8B24(void) {
    if (func_800BDC54() != -1 && func_8001BF6C(func_800B5C1C(1), 0, 0) == 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        D_800E6480 = 1;
    }
}

extern s32 D_8007E784;
void func_800B8B98(void) {
    if (D_8007E784 == -1) {
        (*(s32 *)(D_1F800004 + 0x228))++;
        return;
    }
    D_800E6480 = 1;
}

typedef struct { u8 p[0x294]; u8 a; u8 b; u8 c; } S800E3A50_294;
extern S800E3A50_294 D_800E3A50_294 asm("D_800E3A50");
void func_800B8BD8(void) {
    D_800E3A50_294.a = func_800B5C1C(1);
    D_800E3A50_294.b = func_800B5C1C(3);
    D_800E3A50_294.c = func_800B5C1C(5);
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

s32 func_80025114(s32);
void func_800B8C38(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    s32 a = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x20);
    func_800B5B98(v, (func_80025114(a) * b) >> 12);
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

void func_800B8CF4(void) {
    *(s16 *)(D_1F800004 + 0x100) = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x102) = func_800B5C1C(3);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800B8D44(void) {
    *(s16 *)(D_1F800004 + 0x104) = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x106) = func_800B5C1C(3);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800B8D94(void) {
    u8 *c = D_1F800004;
    switch (D_800E14B8[*(s32 *)(c + 0x228) + 1]) {
    case 0:
        *(s32 *)(c + 0x38) |= 0x200;
        break;
    case 1:
        *(s32 *)(c + 0x38) &= ~0x200;
        break;
    case 2:
        *(s32 *)(c + 0x38) |= 0x1200;
        break;
    case 3:
        *(s32 *)(c + 0x38) &= ~0x1200;
        break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0xC]; u8 a[0x1C]; u8 b[0x10]; } P_b8e;
typedef struct { u8 p[0x6C]; P_b8e *prims; u8 q[0x7C - 0x70]; u16 *ids; u8 r[4]; u16 *ranges; u8 s[0x9C - 0x88]; u16 n; } S_b8e;
extern S_b8e D_800E2508_b8e asm("D_800E2508");
void func_80011474();
void func_800B8E4C(void) {
    s32 b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    s32 id = func_800B5C1C(2);
    s32 i;
    s32 j;
    DrawSync(0);
    for (i = 0; i < D_800E2508_b8e.n; i++) {
        if (D_800E2508_b8e.ids[i] == id) {
            for (j = D_800E2508_b8e.ranges[i]; j < D_800E2508_b8e.ranges[i + 1]; j++) {
                func_80011474(D_800E2508_b8e.prims[j].a, b);
                func_80011474(D_800E2508_b8e.prims[j].b, b);
            }
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

extern s16 *D_800E39E4;
void func_800B5B98(s32, s32);
void func_800B8FAC(void) {
    func_800B5B98(func_800B5BEC(1), D_800E39E4[0]);
    func_800B5B98(func_800B5BEC(3), D_800E39E4[1]);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x10]; u8 r0; u8 g0; u8 b0; u8 q[0x2C - 0x13]; u8 r1; u8 g1; u8 b1; u8 s[0x38 - 0x2F]; } P_b90;
typedef struct { u8 p[0x6C]; P_b90 *prims; u8 q[0x7C - 0x70]; u16 *ids; u8 r[4]; u16 *ranges; u8 s[0x9C - 0x88]; u16 n; } S_b90;
typedef struct { u8 r; u8 g; u8 b; u8 pad; } C_b90;
typedef struct { u8 p[0x6C]; C_b90 c[1]; } G_b90;
extern S_b90 D_800E2508_b90 asm("D_800E2508");
extern G_b90 D_800E3A50_b90 asm("D_800E3A50");
extern s32 D_800E6480;
typedef struct { u8 p[0x228]; s32 pc; } X_b90;
extern X_b90 *D_1F800004_b90 asm("D_1F800004");
void func_800B9020(void) {
    s32 id = func_800B5C1C(1);
    s32 r = func_800B5C1C(3);
    s32 g = func_800B5C1C(5);
    s32 b = func_800B5C1C(7);
    s32 i;
    s32 j;
    D_800E3A50_b90.c[id].r = r;
    D_800E3A50_b90.c[id].g = g;
    D_800E3A50_b90.c[id].b = b;
    DrawSync(0);
    for (i = 0; i < D_800E2508_b90.n; i++) {
        if (D_800E2508_b90.ids[i] == id) {
            for (j = D_800E2508_b90.ranges[i]; j < D_800E2508_b90.ranges[i + 1]; j++) {
                D_800E2508_b90.prims[j].r0 = r;
                D_800E2508_b90.prims[j].g0 = g;
                D_800E2508_b90.prims[j].b0 = b;
                D_800E2508_b90.prims[j].r1 = r;
                D_800E2508_b90.prims[j].g1 = g;
                D_800E2508_b90.prims[j].b1 = b;
            }
        }
    }
    D_1F800004_b90->pc += 9;
    D_800E6480 = 1;
}

typedef struct {
    u8 p[0x6CC];
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1;
    u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 b11 : 1; u32 b12 : 1; u32 b13 : 1; u32 rest : 18;
} S800E3A50f;
extern S800E3A50f D_800E3A50_f asm("D_800E3A50");
void func_800B91C4(void) {
    D_800E3A50_f.b5 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800AD664(s32);
void func_800B9218(void) {
    func_800AD664(0);
    *(s32 *)(D_1F800004 + 0x228) += 0x11;
}

typedef struct { s32 w; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Gs_h9254;
typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z; u8 p1[0xB6]; u16 hFE; u8 p1b[0x16]; u16 h116; Gs_h9254 e[8]; u8 p2[0x60]; s32 ret[4]; s32 st, cur; u8 p3[0x2A]; u16 h25A[9]; u8 b26C, b26D, b26E, b26F; u32 f270, f274; } G_h9254;
extern G_h9254 *Gp_h9254 asm("D_1F800004");
extern G_h9254 *D_800E257C_h9254 asm("D_800E257C");
extern s16 D_800E3C6C_h9254 asm("D_800E3C6C");
extern u8 *D_800E14B8_h9254 asm("D_800E14B8");
extern s32 D_800E6470_h9254 asm("D_800E6470");
s32 func_800B5BEC_h9254(s32) asm("func_800B5BEC");
s32 func_800B5C1C_h9254(s32) asm("func_800B5C1C");
s32 func_800BAA90_h9254(s32) asm("func_800BAA90");
s32 func_800C6BA4_h9254(s32) asm("func_800C6BA4");
s32 func_800B5C54_h9254(s32, s32, s32) asm("func_800B5C54");
void func_800ADD68_h9254(s32, s32, s32, s32, s32, s32, s32) asm("func_800ADD68");
void DrawSync_h9254(s32) asm("DrawSync");
void func_800AE748_h9254(void) asm("func_800AE748");
extern struct { s16 v; } D_800E3A62_s_h9254 asm("D_800E3A62");
extern struct { s16 v; } D_800E3A60_s_h9254 asm("D_800E3A60");
extern s32 D_800E6480_h9254 asm("D_800E6480");
void func_800B9254(void) {
    switch (D_800E14B8_h9254[Gp_h9254->st + 1]) {
    case 0:
        func_800ADD68_h9254(0, 0, 0, 0, 0, 0, func_800B5C1C_h9254(2));
        D_800E3A62_s_h9254.v = 1;
        Gp_h9254->st += 4;
        break;
    case 1:
        if (D_800E3A60_s_h9254.v == 0) {
            Gp_h9254->st += 2;
        }
        break;
    case 2:
        D_800E3A60_s_h9254.v = 0;
        DrawSync_h9254(0);
        Gp_h9254->st += 2;
        break;
    case 3:
        DrawSync_h9254(0);
        func_800AE748_h9254();
        Gp_h9254->st += 2;
        break;
    }
    D_800E6480_h9254 = 1;
}

void func_800B9384(void) {
    s32 v = func_800B5C1C(1);
    s32 i = 0;
    u8 *c = D_1F800004;
    s32 *t = D_8007E6C0;
    for (; i < 3; i++, t++) {
        if (v == *t) {
            *(s32 *)(c + 0x228) += 5;
            return;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
}

typedef struct { u8 p[0x37BC]; u32 f[2]; } S8006EBC8f;
extern S8006EBC8f D_8006EBC8_f asm("D_8006EBC8");
s32 func_800B9408(s32 arg0) {
    if (arg0 < 0x2C) {
        if (D_8006EBC8_f.f[arg0 >> 5] & (1 << (arg0 & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

typedef struct { u8 p[0x2DD8]; u32 a[0x279]; u32 b[2]; } S8006EBC8i;
extern S8006EBC8i D_8006EBC8_i asm("D_8006EBC8");
s32 func_800B9450(s32 arg0) {
    if (arg0 < 0x2C) {
        if ((D_8006EBC8_i.b[arg0 >> 5] | D_8006EBC8_i.a[arg0 >> 5]) & (1 << (arg0 & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

typedef struct { u8 p[0x2DD8]; u32 a[0x27C]; u32 b[2]; } S8006EBC8_37C8;
extern S8006EBC8_37C8 D_8006EBC8_37C8 asm("D_8006EBC8");
s32 func_800B94A0(s32 arg0) {
    if (arg0 < 0x2C) {
        if (D_8006EBC8_37C8.b[arg0 >> 5] & ~D_8006EBC8_37C8.a[arg0 >> 5] & (1 << (arg0 & 0x1F))) {
            D_8006EBC8_37C8.b[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
            return 0;
        }
        D_8006EBC8_37C8.b[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
    }
    return -1;
}

typedef struct { u8 p0[0x2DD8]; u32 f2DD8[2]; u8 p1[0x3794 - 0x2DE0]; u32 f3794[2]; u32 f379C[2]; } S8006EBC8c;
extern S8006EBC8c D_8006EBC8_c asm("D_8006EBC8");
void func_800B950C(s32 arg0) {
    if (arg0 < 0x2C) {
        D_8006EBC8_c.f2DD8[arg0 >> 5] |= 1 << (arg0 & 0x1F);
    }
}

void func_800B954C(s32 arg0) {
    if (arg0 < 0x2C) {
        D_8006EBC8_c.f2DD8[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
    }
}

void func_800B9590(s32 arg0) {
    if (arg0 < 0x2C) {
        D_8006EBC8_c.f379C[arg0 >> 5] |= 1 << (arg0 & 0x1F);
    }
}

void func_800B95D0(s32 arg0) {
    if (arg0 < 0x2C) {
        D_8006EBC8_c.f379C[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
    }
}

void func_800B9614(s32 arg0) {
    if (arg0 < 0x2C) {
        D_8006EBC8_c.f3794[arg0 >> 5] |= 1 << (arg0 & 0x1F);
    }
}

void func_800B9654(s32 arg0) {
    if (arg0 < 0x2C) {
        D_8006EBC8_c.f3794[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
    }
}

s32 func_8001C09C(s32);
void func_800B9698(void) {
    if (func_8001C09C(func_800B5C1C(1)) == 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800B96F4(void) {
    if (func_800B9408(func_800B5C1C(1)) == 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800B9750(void) {
    if (func_800B9450(func_800B5C1C(1)) == 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

s32 func_800B94A0(s32);
void func_800B97AC(void) {
    if (func_800B94A0(func_800B5C1C(1)) == 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800B9808(void) {
    func_800B950C(func_800B5C1C(1));
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800B984C(void) {
    func_800B954C(func_800B5C1C(1));
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800B9890(void) {
    s32 v = func_800B5C1C(3);
    s32 i;
    for (i = 0; i < 3; i++) {
        if (v == D_8007E6C0[i]) {
            func_800B5B98(func_800B5BEC(1), i);
            *(s32 *)(D_1F800004 + 0x228) += 5;
            return;
        }
    }
    func_800B5B98(func_800B5BEC(1), -1);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_80032D78(s32);
void func_80029F58(s32);
void func_800B9940(void) {
    s32 pc = *(s32 *)(D_1F800004 + 0x228);
    s32 key;
    s32 r;
    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    if (key == 0x30303030) {
        func_80032D78(0);
        func_80029F58(0);
    } else {
        r = func_80041F0C(0x10, key);
        if (r != 0) {
            func_80029F58(r);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800B99EC(void) {
    s32 pc = *(s32 *)(D_1F800004 + 0x228);
    s32 key;
    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    if (func_80041F0C(0x10, key) != 0) {
        func_8002A228(key);
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_8003B594(s32);
void func_800B9A84(void) {
    s32 pc = *(s32 *)(D_1F800004 + 0x228);
    s32 key;
    s32 v;
    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    v = func_80041F0C(10, key);
    if (v != 0) {
        func_8003B594(v);
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0xD8]; s32 fD8; u8 q[0x278 - 0xDC]; } A_b9b;
extern A_b9b *D_800E257C_b9b asm("D_800E257C");
typedef struct { u8 p[0x14]; s32 x; s32 y; s32 z; } M_b9b;
typedef struct { u8 p[0x228]; s32 pc; } C_b9b;
extern C_b9b *D_1F800004_b9b asm("D_1F800004");
s32 func_800C6BA4(s32);
s32 func_80041F0C(s32, s32);
void func_80097854(s32, s32, s16 **, M_b9b **);
void func_8003B550(s32, s32);
void func_8003B594(s32);
void func_800B9B10(void) {
    s16 *v;
    M_b9b *m;
    s32 n = func_800C6BA4(5);
    if (n != 0xFF) {
        s32 pc = D_1F800004_b9b->pc;
        s32 key;
        s32 r;
        key = D_800E14B8[pc + 1];
        key |= D_800E14B8[pc + 2] << 8;
        key |= D_800E14B8[pc + 3] << 16;
        key |= D_800E14B8[pc + 4] << 24;
        r = func_80041F0C(10, key);
        if (r != 0) {
            func_80097854(D_800E257C_b9b[n].fD8, func_800B5C1C(6), &v, &m);
            m->x += v[0];
            m->y += v[1];
            m->z += v[2];
            func_8003B550(r, (s32)m);
            func_8003B594(r);
        }
    }
    D_1F800004_b9b->pc += 8;
}

typedef struct { u8 p[0xB4]; s32 fB4; } M_b9c;
typedef struct { u8 p[0xD8]; M_b9c *fD8; u8 q[0x278 - 0xDC]; } A_b9c;
extern A_b9c *D_800E257C_b9c asm("D_800E257C");
void func_8003B550(s32, s32);
void func_8003B594(s32);
void func_800B9C44(void) {
    s32 i = func_800C6BA4(5);
    s32 v;
    s32 key;
    if (i != 0xFF) {
        s32 pc = *(s32 *)(D_1F800004 + 0x228);
        key = D_800E14B8[pc + 1];
        key |= D_800E14B8[pc + 2] << 8;
        key |= D_800E14B8[pc + 3] << 16;
        key |= D_800E14B8[pc + 4] << 24;
        v = func_80041F0C(10, key);
        if (v != 0) {
            func_8003B550(v, D_800E257C_b9c[i].fD8->fB4 + 0x24);
            func_8003B594(v);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

s32 func_8004208C(s32, s32, s32);
void func_8003B8C8(s32);
s32 func_80041F6C(s32);
void func_8003BEC4(s32, s32);
void func_8003B610(s32);
void func_800B9D28(s32 flag) {
    s32 pc = *(s32 *)(D_1F800004 + 0x228);
    s32 key;
    s32 v;
    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    v = 0;
    if (key == 0x30303030) {
        while ((v = func_8004208C(v, 10, 0)) != 0) {
            func_8003B8C8(v);
            func_8003BEC4(func_80041F6C(v), 1);
        }
    } else {
        v = func_80041F0C(10, key);
        if (v != 0) {
            if (flag == 0) {
                func_8003B610(v);
            } else {
                func_8003B8C8(v);
            }
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800B9D28(s32);
void func_800B9E34(void) {
    func_800B9D28(1);
}

void func_800B9E54(void) {
    func_800B9D28(0);
}

extern s32 D_800724F0[];
s32 func_800B9E74(s32 arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] == arg0) {
            return i;
        }
    }
    return -1;
}

extern s32 D_80072520[];
s32 func_800B9EB0(s32 arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_80072520[i] == arg0) {
            return i;
        }
    }
    return -1;
}

extern s32 D_800E6474;
extern s32 D_800724F0[];
extern s32 D_8007E6C0[];
void func_800B9EEC(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] == D_800E6474) {
            if (D_8007E6C0[i] == func_800B5C1C(1)) {
                *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
            } else {
                *(s32 *)(D_1F800004 + 0x228) += 5;
            }
            return;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800B9FA4(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, D_8007E6C0[func_800B5C1C(3)]);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800BA014(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) &= ~0x400;
    } else {
        *(u32 *)(c + 0x38) |= 0x400;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800BA07C(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) |= 0x100;
    } else {
        *(u32 *)(c + 0x38) &= ~0x100;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

s32 func_80027684(s32, s32);
void func_800BA0E4(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    s32 a = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x20);
    func_800B5B98(v, (s16)func_80027684(a, b));
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

s32 rand(void);
void func_800BA19C(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, rand());
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BA1F0(void) {
    s32 r = rand();
    s32 v = (r * (func_800B5C1C(3) + 1)) >> 15;
    func_800B5B98(func_800B5BEC(1), v);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800BA25C(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x >>= func_800B5C1C(3);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800BA2C8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x <<= func_800B5C1C(3);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800BA334(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x *= func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA3C8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    s32 d = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    if (d == 0) {
        d = 1;
    }
    x /= d;
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA468(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x ^= func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA4F8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x |= func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA588(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x &= func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA618(void) {
    s32 v = func_800B5B34(func_800B5BEC(1)) - 1;
    func_800B5B98(func_800B5BEC(1), v);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BA678(void) {
    s32 v = func_800B5B34(func_800B5BEC(1)) + 1;
    func_800B5B98(func_800B5BEC(1), v);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BA6D8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x &= ~(1 << func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40));
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA774(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x |= 1 << func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA80C(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x -= func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800BA89C(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    x += func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

void func_800B5B98(s32, s32);
void func_800BA92C(void) {
    func_800B5B98(func_800B5BEC(1), 0);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BA974(void) {
    func_800B5B98(func_800B5BEC(1), 1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BA9BC(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40));
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

s32 func_800BAA38(s32 arg0) {
    s32 i;
    if (arg0 == 0xFF) {
        return -1;
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            return -1;
        }
        if (D_8007E6C0[i] == arg0) {
            return i;
        }
    }
    return -1;
}

extern s32 D_8007E6C8;
extern s32 D_8007E6C4;
s32 func_800BAA90(s32 arg0) {
    if (arg0 == 0xFF) {
        return D_8007E6C8;
    }
    if (arg0 == 0xFE) {
        return D_8007E6C4;
    }
    if (arg0 == 0xFD) {
        return D_8007E6C0[0];
    }
    if (arg0 == 0xFC) {
        return 0xFF;
    }
    if (arg0 < 0x2C) {
        return arg0;
    }
    return 0xFF;
}

extern u8 D_800E546C;
void func_800BAB04(void) {
    u8 *c = D_1F800004;
    s32 f;
    s32 v = D_800E14B8[*(s32 *)(c + 0x228) + 1];
    f = D_800E546C;
    *(u16 *)(c + 0xFA) = ((v << 9) & 0xFFF) | 0x8000;
    if (f == 0) {
        *(u32 *)(c + 0x270) |= 0x4000;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct {
    u8 pad0[0xFA];
    s16 h0FA;
    u8 pad1[0x12C];
    s32 h228;
    u8 pad2[0x44];
    s32 h270;
} S_1F800004;

extern S_1F800004 *D_1F800004_q asm("D_1F800004");

void func_800BAB6C(void) {
    S_1F800004 *p;
    S_1F800004 *q;
    s32 v;

    v = func_800B5C1C(1);
    p = D_1F800004_q;
    p->h0FA = (s16)((v & 0xFFF) | 0x8000);
    if (D_800E546C == 0) {
        p->h270 = p->h270 | 0x4000;
    }
    q = D_1F800004_q;
    q->h228 = q->h228 + 3;
}

typedef struct { u8 p[0xFA]; u16 hFA; u8 q[0x228 - 0xFC]; s32 pc; u8 s[0x270 - 0x22C]; u32 f270; } C_bab;
extern C_bab *D_1F800004_bab asm("D_1F800004");
extern u8 D_800E546C;
void func_800BABD4(void) {
    s32 a = func_800B5C1C(2);
    C_bab *c;
    if (a >= 0x800) {
        a -= 2;
    }
    c = D_1F800004_bab;
    if (D_800E14B8[c->pc + 1] == 0) {
        c->hFA = ((c->hFA + a) & 0xFFF) | 0x8000;
    } else {
        c->hFA = ((c->hFA - a) & 0xFFF) | 0x8000;
    }
    if (D_800E546C == 0) {
        D_1F800004_bab->f270 |= 0x4000;
    }
    D_1F800004_bab->pc += 4;
}

void func_800BAC9C(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x270) |= 0x20000000;
        *(u32 *)(c + 0x38) &= ~0x20;
    } else {
        *(u32 *)(c + 0x38) |= 0x20;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; s32 fD8; s32 fDC; s16 hE0; u8 p2[0xF4 - 0xE2]; s16 hF4; s16 hF6; u8 p3[0x270 - 0xF8]; u32 f270; u32 f274; } A_bad;
typedef struct { u8 p[0x70]; s32 n; A_bad *a; } S_bad;
extern S_bad D_800E2508_bad asm("D_800E2508");
extern A_bad *D_800E257C_bad asm("D_800E257C");
void func_800BAD18(void) {
    s32 id = func_800C6BA4(2);
    if (id != 0xFF) {
        if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1]) {
            D_800E2508_bad.a[id].f38 &= ~0x10;
            if (!(D_800E2508_bad.a[id].f38 & 0x4000)) {
                D_800E2508_bad.a[id].hF4 = D_800E2508_bad.a[id].hE0;
                D_800E2508_bad.a[id].f274 |= 0x100;
                D_800E2508_bad.a[id].hF6 = 0;
                func_8009635C(D_800E2508_bad.a[id].fD8, func_800B74B0((u8 *)&D_800E2508_bad.a[id], D_800E2508_bad.a[id].hE0), 8);
                func_80096888(D_800E2508_bad.a[id].fD8);
                if ((D_800E2508_bad.a[id].f270 >> 11) & 1) {
                    func_8009635C(D_800E2508_bad.a[id].fDC, func_800B74B0((u8 *)&D_800E2508_bad.a[id], D_800E2508_bad.a[id].hE0), 8);
                    func_80096888(D_800E2508_bad.a[id].fDC);
                }
            }
        } else {
            D_800E257C_bad[id].f38 |= 0x10;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BAF00(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) |= 0x2;
    } else {
        *(u32 *)(c + 0x38) &= ~0x2;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800BAF68(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) |= 0x4;
    } else {
        *(u32 *)(c + 0x38) &= ~0x4;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800BAFD0(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) |= 0x8;
    } else {
        *(u32 *)(c + 0x38) &= ~0x8;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800BB038(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        func_800AD3C0(func_800B5C1C(2));
    } else {
        func_800AD420(func_800B5C1C(2));
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { s16 x, y, w, h; } R_bb0;
typedef struct { s16 x, y; } V_bb0;
extern u8 D_8006B3F4;
extern s32 D_800E39F0_bb0[] asm("D_800E39F0");
void func_800BB0C0(void) {
    P800B5C98 v;
    R_bb0 r;
    if (D_8006B3F4 != 0) {
        D_800E39F0_bb0[0] = func_800B5C1C(1);
        D_800E39F0_bb0[1] = func_800B5C1C(3);
        D_800E39F0_bb0[2] = func_800B5C1C(5);
        D_800E39F0_bb0[3] = func_800B5C1C(7);
        r.x = D_800E39F0_bb0[0];
        r.y = D_800E39F0_bb0[1];
        r.w = D_800E39F0_bb0[2];
        r.h = D_800E39F0_bb0[3];
        func_80029C3C(&r);
        v.a = D_800E39F0_bb0[0];
        v.b = D_800E39F0_bb0[1];
        func_80029C10(v);
    }
    *(s32 *)(D_1F800004 + 0x228) += 9;
}

extern u8 D_800E39E2;
void func_800BB190(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        D_800E39E2 = 1;
    } else {
        D_800E39E2 = 0;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s16 D_800E3D4E;
void func_800BB1F0(void) {
    D_800E3D4E = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

s32 func_800BB4CC(s32);
s32 func_800BB230(s32 arg0) {
    if (arg0 < 0x400) {
        if (func_800BB4CC(arg0) != -1) {
            return 0;
        }
        return -1;
    }
    if (arg0 < 0x440) {
        if (func_800CFD04(arg0 - 0x401) != 0) {
            return 0;
        }
    }
    return -1;
}

typedef struct { u8 p[0x2718]; u16 a[0x180]; u8 b[0x180]; u16 c[0xC0]; u8 d[0xC0]; } S_bb2;
extern S_bb2 D_8006EBC8_bb2 asm("D_8006EBC8");
s32 func_800BB294(s32 id) {
    s32 i;
    if (id < 0x200) {
        if (id == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8_bb2.a[i] == id && D_8006EBC8_bb2.b[i] != 0) {
                return i;
            }
        }
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8_bb2.a[i] == 0) {
                D_8006EBC8_bb2.b[i] = 0;
                return i;
            }
            if (D_8006EBC8_bb2.b[i] == 0) {
                D_8006EBC8_bb2.a[i] = 0;
                return i;
            }
        }
        return -1;
    }
    if (id == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_bb2.c[i] == id - 0x200 && D_8006EBC8_bb2.d[i] != 0) {
            return i;
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_bb2.c[i] == 0) {
            D_8006EBC8_bb2.d[i] = 0;
            return i;
        }
        if (D_8006EBC8_bb2.d[i] == 0) {
            D_8006EBC8_bb2.c[i] = 0;
            return i;
        }
    }
    return -1;
}

typedef struct
{
  u8 p[0x2718];
  u16 a[0x180];
  u8 b[0x180];
  u16 c[0xC0];
  u8 d[0xC0];
} S_bb2_l;
s32 func_800BB294_b8(s32 id) asm("func_800BB294");
extern S_bb2_l D_8006EBC8_m2c_b8 asm("D_8006EBC8");
void func_800BB3EC(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_v0;
  s32 var_s2;
  u32 temp_v0_2;
  u8 temp_v0_3;
  u8 *temp_v1;
  u8 *temp;
  var_s2 = arg1;
  if (arg0 != (-1))
  {
 do { } while (0);
    temp_v0 = func_800BB294_b8(arg0 + 0x200);
    if (temp_v0 != (-1))
    {
      D_8006EBC8_m2c_b8.c[temp_v0] = (u16) arg0;
      if (arg2 != 0)
      {
        temp_v0_2 = arg0;
        temp_v0_2 = temp_v0_2 & 0xFFFF;
        temp = (u8 *) (&D_8006EBC8_m2c_b8.p[temp_v0_2 >> 3]);
        if (!((((s32) (*((u8 *) (temp + 0x37A4)))) >> (temp_v0_2 & 7)) & 1))
        {
          var_s2 = 1;
        }
      }
      temp_v1 = &D_8006EBC8_m2c_b8.p[temp_v0];
      temp_v0_2 = 0;
      temp_v0_3 = (*((u8 *) (temp_v1 + 0x2D18))) + var_s2;
      *((u8 *) (temp_v1 + 0x2D18)) = temp_v0_3;
      if (((u32) (temp_v0_3 & 0xFF)) >= 0x63U)
      {
        *((u8 *) (temp_v1 + 0x2D18)) = 0x63U;
      }
      if ((*((u8 *) (temp_v1 + 0x2D18))) == temp_v0_2)
      {
        D_8006EBC8_m2c_b8.c[temp_v0] = 0;
      }
    }
  }
}
s32 func_800BB294_b8(s32);
void func_800BB3EC(s32, s32, s32);
void func_800BB3EC(s32, s32, s32);

extern S_bb2 D_8006EBC8_m2c_b9 asm("D_8006EBC8");
s32 func_800BB4CC(s32 id)
{
    s32 i;
    if (id < 0x200) {
        if (id == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8_m2c_b9.a[i] == id && D_8006EBC8_m2c_b9.b[i] != 0) {
                return i;
            }
        }
        return -1;
    }
    if (id == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_m2c_b9.c[i] == id - 0x200 && D_8006EBC8_m2c_b9.d[i] != 0) {
            return i + 0x200;
        }
    }
    return -1;
}

typedef struct { u8 p[0x2718]; s16 h[0x180]; u8 b[1]; } S8006EBC8_BB58C;
extern S8006EBC8_BB58C D_8006EBC8_bb asm("D_8006EBC8");
s32 func_800BB294(s32);
void func_800BB58C(s32 id, s32 n) {
    if (id != -1) {
        s32 i = func_800BB294(id);
        if (i != -1) {
            D_8006EBC8_bb.h[i] = id;
            if ((u8)(D_8006EBC8_bb.b[i] += n) >= 100) {
                D_8006EBC8_bb.b[i] = 99;
            }
        }
    }
}

void func_800BB58C(s32, s32);
void func_800BB3EC(s32, s32, s32);
void func_800CFD44(s32, s32);
void func_800BB614(s32 arg0) {
    if (arg0 < 0x200) {
        func_800BB58C(arg0, 1);
    } else if (arg0 < 0x400) {
        if (arg0 >= 0x261 && arg0 < 0x26C) {
            func_800BB3EC(arg0 - 0x200, 5, 0);
        } else {
            func_800BB3EC(arg0 - 0x200, 1, 0);
        }
    } else if (arg0 < 0x440) {
        func_800CFD44(arg0 - 0x400, 1);
    }
}

typedef struct { u8 p[0x2718]; u16 a[0x180]; u8 b[0x180]; u16 c[0xC0]; u8 d[0xC0]; } S_bb6;
extern S_bb6 D_8006EBC8_bb6 asm("D_8006EBC8");
s32 func_800BB4CC(s32);
void func_800CFD44(s32, s32);
void func_800BB690(s32 a) {
    s32 i;
    if (a < 0x200) {
        i = func_800BB4CC(a);
        if (i != -1) {
            if (D_8006EBC8_bb6.b[i] == 1) {
                D_8006EBC8_bb6.a[i] = 0;
                D_8006EBC8_bb6.b[i] = 0;
            } else {
                D_8006EBC8_bb6.b[i]--;
            }
        }
    } else if (a < 0x400) {
        i = func_800BB4CC(a);
        if (i != -1) {
            i -= 0x200;
            if (D_8006EBC8_bb6.d[i] == 1) {
                D_8006EBC8_bb6.c[i] = 0;
                D_8006EBC8_bb6.d[i] = 0;
            } else {
                D_8006EBC8_bb6.d[i]--;
            }
        }
    } else if (a < 0x440) {
        func_800CFD44(a - 0x400, 0);
    }
}

extern s32 D_800719A8;
void func_800BB768(void) {
    u8 *c = D_1F800004;
    s32 pc = *(s32 *)(c + 0x228);
    s32 key;
    key = D_800E14B8[pc + 1];
    key += D_800E14B8[pc + 2] << 8;
    key += D_800E14B8[pc + 3] << 16;
    key += D_800E14B8[pc + 4] << 24;
    if (D_800719A8 >= key) {
        *(s32 *)(c + 0x228) = pc + 7;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(5);
    }
}

typedef struct { u8 p[0x2DE0]; s32 v2DE0; } S_k9a;
extern S_k9a D_8006EBC8_k9 asm("D_8006EBC8");
extern u8 *D_1F800004;

void func_800BB7F8(void) {
    s32 a = func_800B5C1C(2);
    S_k9a *p = &D_8006EBC8_k9;
    s32 v;
    v = p->v2DE0;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        v += a;
        if (0x98967F < v) v = 0x98967F;
    } else {
        v -= a;
        if (v < 0) v = 0;
    }
    p->v2DE0 = v;
    __asm__ volatile("" ::: "memory");
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800BB690(s32);
void func_800BB8A0(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        func_800BB614(func_800B5C1C(2));
    } else {
        func_800BB690(func_800B5C1C(2));
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

extern u8 D_8006EBC8_bb9[] asm("D_8006EBC8");
s32 func_800BB4CC(s32);
s32 func_800CFD04(s32);
void func_800BB928(void) {
    s32 r = 0;
    s32 a = func_800B5C1C(3);
    s32 i;
    if (a < 0x200) {
        i = func_800BB4CC(a);
        if (i != -1) {
            r = D_8006EBC8_bb9[i + 0x2A18];
        }
    } else if (a < 0x400) {
        i = func_800BB4CC(a);
        if (i != -1) {
            r = D_8006EBC8_bb9[i + 0x2B18];
        }
    } else if (a < 0x440) {
        if (func_800CFD04(a - 0x401)) {
            r = 1;
        }
    }
    func_800B5B98(func_800B5BEC(1), r);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

s32 func_800BB230(s32);
void func_800BBA0C(void) {
    if (func_800BB230(func_800B5C1C(1)) == 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

typedef struct { u8 p[0x38]; u32 f38; u8 q[0x278 - 0x3C]; } S800E257Ce;
void func_800BBA68(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF && !(((S800E257Ce *)D_800E257C)[v].f38 & 0x8000)) {
        *(s32 *)(D_1F800004 + 0x228) += 4;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(2);
    }
}

typedef struct { u8 p[0x38]; s32 w38; u8 p1[0xDA]; s16 h116; u8 p2[0x160]; } Ob_hBAF4;
typedef struct { u8 p[0x74]; Ob_hBAF4 *w74; } Fd_hBAF4;
typedef struct { u8 p[0x21C]; u16 h21C, h21E; u8 p1[0x4AC]; u32 f0 : 6; u32 f6 : 1; u32 f7 : 25; } Fe_hBAF4;
typedef struct { u8 p[0x228]; s32 w228; } Vm_hBAF4;
extern Vm_hBAF4 *D_1F800004_hBAF4 asm("D_1F800004");
extern u8 *D_800E14B8_hBAF4 asm("D_800E14B8");
extern Fe_hBAF4 D_800E3A50_hBAF4 asm("D_800E3A50");
extern s32 D_8007E6C0_hBAF4[] asm("D_8007E6C0");
extern s32 D_8007E768_hBAF4[] asm("D_8007E768");
extern s32 D_800724F0_hBAF4[] asm("D_800724F0");
extern s32 D_80072520_hBAF4[] asm("D_80072520");
extern s32 func_800B5C1C_hBAF4(s32) asm("func_800B5C1C");
extern Fd_hBAF4 D_800E2508_hBAF4 asm("D_800E2508");
void func_800BBAF4(void) {
    s32 i, j, t, u;

    if (D_800E14B8_hBAF4[D_1F800004_hBAF4->w228 + 1] == 0) {
        if (D_800E3A50_hBAF4.f6 == 0) {
            D_1F800004_hBAF4->w228 += 2;
            return;
        }
        for (i = 0; i < 3; i++) {
            D_800724F0_hBAF4[i] = D_80072520_hBAF4[i];
            D_8007E6C0_hBAF4[i] = D_8007E768_hBAF4[i];
        }
        D_800E3A50_hBAF4.h21C = D_800E3A50_hBAF4.h21E;
        D_800E3A50_hBAF4.f6 = 0;
        D_1F800004_hBAF4->w228 += 2;
    } else {
        if (D_800E3A50_hBAF4.f6 == 1) {
            D_1F800004_hBAF4->w228 += 4;
            return;
        }
        D_800E3A50_hBAF4.f6 = 1;
        t = func_800B5C1C_hBAF4(2);
        for (i = 0; i < 3; i++) {
            D_80072520_hBAF4[i] = D_800724F0_hBAF4[i];
            D_8007E768_hBAF4[i] = D_8007E6C0_hBAF4[i];
        }
        for (j = 0; j < 3; j++) {
            for (i = 0; i < 2; i++) {
                if (D_8007E6C0_hBAF4[i + 1] == t || (D_8007E6C0_hBAF4[i] != t && D_8007E6C0_hBAF4[i + 1] < D_8007E6C0_hBAF4[i])) {
                    u = D_800724F0_hBAF4[i + 1];
                    D_800724F0_hBAF4[i + 1] = D_800724F0_hBAF4[i];
                    D_800724F0_hBAF4[i] = u;
                    u = D_8007E6C0_hBAF4[i + 1];
                    D_8007E6C0_hBAF4[i + 1] = D_8007E6C0_hBAF4[i];
                    D_8007E6C0_hBAF4[i] = u;
                }
            }
        }
        D_800E3A50_hBAF4.h21E = D_800E3A50_hBAF4.h21C;
        D_1F800004_hBAF4->w228 += 4;
    }
    for (i = 0; i < 3; i++) {
        if (D_800724F0_hBAF4[i] != 0xFF) {
            D_800E2508_hBAF4.w74[D_800724F0_hBAF4[i]].w38 &= ~1;
            if (D_800E2508_hBAF4.w74[D_800724F0_hBAF4[i]].h116 == D_8007E6C0_hBAF4[0]) {
                D_800E3A50_hBAF4.h21C = D_800724F0_hBAF4[i];
                D_800E2508_hBAF4.w74[D_800724F0_hBAF4[i]].w38 |= 1;
            }
        }
    }
}

void func_800BBE10(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(s32 *)(c + 0xB4) = 0;
        *(s32 *)(c + 0x228) += 2;
    } else {
        *(s32 *)(c + 0xB4) += 0x4000;
        *(s16 *)(c + 0x110) += *(s32 *)(c + 0xB4) >> 16;
        if (*(s16 *)(c + 0x110) > 0) {
            *(s16 *)(c + 0x110) = 0;
            *(s32 *)(c + 0x228) += 2;
        }
    }
}

void func_800BBE88(void) {
    *(s16 *)(D_1F800004 + 0x110) = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { s16 a; s16 b; } P_bbe;
extern P_bbe *D_800E55C8_bbe asm("D_800E55C8");
extern s16 D_800E25A6;
void func_800BBEE4(void) {
    s32 a = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x80);
    s32 b = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40);
    s32 i = func_800B5C1C(6);
    if (i < D_800E25A6) {
        D_800E55C8_bbe[i].a = a;
        D_800E55C8_bbe[i].b = b;
    }
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

typedef struct { u32 b0 : 6; u32 b6 : 1; u32 rest : 25; } F800BBFAC;
void func_800BBFAC(void) {
    ((F800BBFAC *)(D_1F800004 + 0x270))->b6 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s32 D_800E3D48;
void func_800BBFF4(void) {
    D_800E3D48 = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x10C]; s16 h10C; u8 q[0x24E - 0x10E]; s16 h24E; u8 r[0x278 - 0x250]; } S800E257Cb;
void func_800BC034(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        ((S800E257Cb *)D_800E257C)[v].h24E = func_800B5C1C(2);
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800BC0B0(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x24E) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x38]; u32 f38; u8 q[0x274 - 0x3C]; u32 f274; } S800E257Cj;
void func_800BC0EC(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF && !(((S800E257Cj *)D_800E257C)[v].f38 & 0x4000) && !((((S800E257Cj *)D_800E257C)[v].f274 >> 8) & 1)) {
        D_800E6480 = 1;
    } else {
        *(s32 *)(D_1F800004 + 0x228) += 2;
    }
}

typedef struct { u8 p[0x124]; s16 h124; } M_bc1;
typedef struct { u8 p[0x38]; s32 f38; u8 q[0xD8 - 0x3C]; M_bc1 *fD8; u8 r[0xF4 - 0xDC]; s16 hF4; s16 hF6; u8 s[0x228 - 0xF8]; s32 pc; u8 t[0x274 - 0x22C]; u32 f274; } C_bc1;
extern C_bc1 *D_1F800004_bc1 asm("D_1F800004");
extern s16 D_800E41D6;
extern s32 D_800E6470;
extern s32 D_800E6480;
void func_800BC190(void) {
    s32 v;
    C_bc1 *c;
    if (D_800E41D6 != 0) {
        D_800E6480 = 1;
        return;
    }
    v = func_800B5C1C(1);
    if (v == 0xFF) {
        D_1F800004_bc1->hF6 = -1;
    } else {
        D_1F800004_bc1->hF4 = v;
    }
    c = D_1F800004_bc1;
    if (!(c->f38 & 0x4000)) {
        s32 n = D_800E6470;
        c->fD8->h124 = 0;
        D_800E6470 = n + 1;
        c->f274 &= ~0x100;
    }
    D_1F800004_bc1->pc += 3;
}

typedef struct { u8 p[0xF4]; s16 fF4; s16 fF6; u8 q[0x278 - 0xF8]; } A_bc2;
extern A_bc2 *D_800E257C_bc2 asm("D_800E257C");
typedef struct { u8 p[0x124]; s16 f124; } D_bc2;
typedef struct { u8 p[0x38]; u32 f38; u8 q[0xD8 - 0x3C]; D_bc2 *fD8; u8 r[0x274 - 0xDC]; u32 f274; } B_bc2;
typedef struct { u8 p[0x74]; B_bc2 *a; } G_bc2;
extern G_bc2 D_800E2508_bc2 asm("D_800E2508");
extern s16 D_800E41D6;
extern s32 D_800E6470;
extern s32 D_800E6480;
s32 func_800C6BA4(s32);
void func_800BC254(void) {
    s32 n, v;
    if (D_800E41D6 != 0) {
        D_800E6480 = 1;
        return;
    }
    n = func_800C6BA4(1);
    if (n != 0xFF) {
        G_bc2 *g;
        v = func_800B5C1C(2);
        if (v == 0xFF) {
            D_800E257C_bc2[n].fF6 = -1;
        } else {
            D_800E257C_bc2[n].fF4 = v;
        }
        g = &D_800E2508_bc2;
        if (!(g->a[n].f38 & 0x4000)) {
            g->a[n].fD8->f124 = 0;
            g->a[n].f274 &= ~0x100;
        }
        D_800E6470++;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { u8 p[0x23C]; u8 b23C; u8 b23D; u8 b23E; u8 q[0x278 - 0x23F]; } A_bc3;
typedef struct { u8 p[0x74]; A_bc3 *a; } S_bc3;
extern S_bc3 D_800E2508_bc3 asm("D_800E2508");
void func_800BC39C(void) {
    s32 i = func_800C6BA4(1);
    if (i != 0xFF) {
        D_800E2508_bc3.a[i].b23C = func_800B5C1C(2);
        D_800E2508_bc3.a[i].b23D = func_800B5C1C(4);
        D_800E2508_bc3.a[i].b23E = func_800B5C1C(6);
    }
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

extern s32 D_800E6470;
extern u8 D_8006EBC1;
void func_800BC458(void) {
    D_800E6470 += 0x40;
    if (D_8006EBC1 < 2) {
        u8 *c = D_1F800004;
        *(u32 *)(c + 0x38) |= 0x30;
        *(s32 *)(c + 0x228) += 4;
        func_800B59EC(*(s16 *)(c + 0x250));
    } else {
        *(s32 *)(D_1F800004 + 0x228) += 1;
    }
}

extern s32 D_8007E774;
extern u8 *D_8008BE50;
s32 func_800BC4E4(void) {
    if (D_8007E774 == -1) {
        return 0;
    }
    return *(s16 *)(D_8008BE50 + 0x56);
}

typedef struct { u8 p[0x228]; s32 w228; u8 p1[0x44]; s32 w270; } Vm_hC514;
typedef struct { u8 p[0x21C]; union { s16 h; u8 b; } h21C; u8 p1[0x4A0]; union { s16 h; u8 b; } h6BE; u8 p2[0xC]; s32 w6CC; } Fe_hC514;
extern void func_800BC514_hC514(void) asm("func_800BC514");
extern u8 D_800E4182_hC514 asm("D_800E4182");
extern u8 D_800E3A40_hC514 asm("D_800E3A40");
extern s32 func_800BDC54_hC514(void) asm("func_800BDC54");
extern s32 D_800E6480_hC514 asm("D_800E6480");
extern Vm_hC514 *D_1F800004_hC514 asm("D_1F800004");
extern Fe_hC514 D_800E3A50_hC514 asm("D_800E3A50");
extern s32 func_800B5C1C_hC514(s32) asm("func_800B5C1C");
extern s16 D_8007E7AA_hC514 asm("D_8007E7AA");
extern u8 D_800E5608_hC514 asm("D_800E5608");
extern s32 func_8001B788_hC514(s32) asm("func_8001B788");
extern s32 D_8007257C_hC514 asm("D_8007257C");
extern s32 func_800BC4E4_hC514(void) asm("func_800BC4E4");
extern s32 D_80072574_hC514 asm("D_80072574");
extern s32 D_8007E774_hC514 asm("D_8007E774");
extern s32 D_80072570_hC514 asm("D_80072570");
extern void func_8004A0B0_hC514() asm("func_8004A0B0");
extern void func_8001BF6C_hC514(s32, s32, s32) asm("func_8001BF6C");
extern u8 D_800E5618_hC514 asm("D_800E5618");
extern void func_800D78BC_hC514(void) asm("func_800D78BC");
extern void func_8004A26C_hC514(s32, s32) asm("func_8004A26C");
extern u8 D_8006401C_hC514 asm("D_8006401C");
extern void func_8001B058_hC514(s32) asm("func_8001B058");
extern u8 D_8006B456_hC514 asm("D_8006B456");
extern void func_800191D4_hC514(void) asm("func_800191D4");
extern void func_8004A848_hC514(s32, s32) asm("func_8004A848");
extern u8 D_800E6474_hC514 asm("D_800E6474");
extern u8 D_800E4914_hC514 asm("D_800E4914");
extern u8 D_800E491C_hC514 asm("D_800E491C");
extern s32 func_80041F0C_hC514(s32, s32) asm("func_80041F0C");
extern void func_8002A228_hC514(s32) asm("func_8002A228");
extern u8 D_800E575A_hC514 asm("D_800E575A");
extern u16 D_8006EBBE_hC514 asm("D_8006EBBE");
extern u8 D_80072404_hC514 asm("D_80072404");
void func_800BC514_hC514(void) {
    s32 r;

    if (D_800E4182_hC514 == 1) {
        D_800E6480_hC514 = 1;
        return;
    }
    D_800E3A40_hC514 = 1;
    if (func_800BDC54_hC514() == -1) {
        D_800E6480_hC514 = 1;
        return;
    }
    D_1F800004_hC514->w270 |= 1;
    D_800E3A50_hC514.w6CC |= 2;
    D_8007E7AA_hC514 = r = func_800B5C1C_hC514(5);
    if (D_800E5608_hC514 == 0) {
        if ((func_8001B788_hC514(0x14) == 1 || (r & 0x40)) && !(r & 1)) {
            D_8007257C_hC514 = 1;
            D_80072574_hC514 = func_800BC4E4_hC514();
            D_80072570_hC514 = D_8007E774_hC514;
            func_8004A0B0_hC514();
            if (r & 0x40) {
                func_8001BF6C_hC514(0x31, 0, 0);
            } else {
                func_8001BF6C_hC514(0x14, 0, 0);
            }
            D_800E5608_hC514 = 1;
            D_800E6480_hC514 = 1;
            D_800E5618_hC514 = 0;
            return;
        }
    }
    func_800D78BC_hC514();
    func_8004A26C_hC514(0, 0xFFFFFE);
    if (D_800E5608_hC514 == 0) {
        D_80072574_hC514 = func_800BC4E4_hC514();
        D_80072570_hC514 = D_8007E774_hC514;
        if (!(r & 1)) {
            func_8004A0B0_hC514();
            D_8006401C_hC514 = 0;
            func_8001B058_hC514(2);
            D_800E5618_hC514 = 1;
        } else {
            D_8006401C_hC514 = 0xFF;
            D_800E5618_hC514 = 0;
            if (D_8006B456_hC514 == 0) {
                func_800191D4_hC514();
            }
        }
    } else {
        func_8004A848_hC514(0, 0x7F);
        D_8006401C_hC514 = 0xFF;
        if (D_8006B456_hC514 == 0) {
            func_800191D4_hC514();
        }
    }
    D_800E4914_hC514 = D_800E6474_hC514;
    if (D_800E3A50_hC514.h6BE.h == -1) {
        D_800E491C_hC514 = D_800E3A50_hC514.h21C.b;
    } else {
        D_800E491C_hC514 = D_800E3A50_hC514.h6BE.b;
    }
    if (func_80041F0C_hC514(0x10, 0x74636E65) != 0) {
        func_8002A228_hC514(0x74636E65);
    }
    D_800E575A_hC514 = 1;
    D_8006EBBE_hC514 = func_800B5C1C_hC514(1) + 0x200;
    D_80072404_hC514 = func_800B5C1C_hC514(3);
    D_800E6480_hC514 = 1;
    D_1F800004_hC514->w228 += 7;
}

typedef struct { u8 p[0x228]; s32 w228; u8 p1[0x44]; s32 w270; } Vm_hC7B8;
typedef struct { u8 p[0x21C]; union { s16 h; u8 b; } h21C; u8 p1[0x4A0]; union { s16 h; u8 b; } h6BE; u8 p2[0xC]; s32 w6CC; } Fe_hC7B8;
extern void func_800BC7B8_hC7B8(void) asm("func_800BC7B8");
extern u8 D_800E4182_hC7B8 asm("D_800E4182");
extern u8 D_800E3A40_hC7B8 asm("D_800E3A40");
extern s32 func_800BDC54_hC7B8(void) asm("func_800BDC54");
extern s32 D_800E6480_hC7B8 asm("D_800E6480");
extern Vm_hC7B8 *D_1F800004_hC7B8 asm("D_1F800004");
extern Fe_hC7B8 D_800E3A50_hC7B8 asm("D_800E3A50");
extern s32 func_800B5C1C_hC7B8(s32) asm("func_800B5C1C");
extern s16 D_8007E7AA_hC7B8 asm("D_8007E7AA");
extern u8 D_800E5608_hC7B8 asm("D_800E5608");
extern s32 func_8001B788_hC7B8(s32) asm("func_8001B788");
extern s32 D_8007257C_hC7B8 asm("D_8007257C");
extern s32 func_800BC4E4_hC7B8(void) asm("func_800BC4E4");
extern s32 D_80072574_hC7B8 asm("D_80072574");
extern s32 D_8007E774_hC7B8 asm("D_8007E774");
extern s32 D_80072570_hC7B8 asm("D_80072570");
extern void func_8004A0B0_hC7B8() asm("func_8004A0B0");
extern void func_8001BF6C_hC7B8(s32, s32, s32) asm("func_8001BF6C");
extern u8 D_800E5618_hC7B8 asm("D_800E5618");
extern void func_800D78BC_hC7B8(void) asm("func_800D78BC");
extern void func_8004A26C_hC7B8(s32, s32) asm("func_8004A26C");
extern u8 D_8006401C_hC7B8 asm("D_8006401C");
extern void func_8001B058_hC7B8(s32) asm("func_8001B058");
extern u8 D_8006B456_hC7B8 asm("D_8006B456");
extern void func_800191D4_hC7B8(void) asm("func_800191D4");
extern void func_8004A848_hC7B8(s32, s32) asm("func_8004A848");
extern u8 D_800E6474_hC7B8 asm("D_800E6474");
extern u8 D_800E4914_hC7B8 asm("D_800E4914");
extern u8 D_800E491C_hC7B8 asm("D_800E491C");
extern s32 func_80041F0C_hC7B8(s32, s32) asm("func_80041F0C");
extern void func_8002A228_hC7B8(s32) asm("func_8002A228");
extern u8 D_800E575A_hC7B8 asm("D_800E575A");
extern u16 D_8006EBBE_hC7B8 asm("D_8006EBBE");
extern u8 D_80072404_hC7B8 asm("D_80072404");
void func_800BC7B8_hC7B8(void) {
    s32 r;

    if (D_800E4182_hC7B8 == 1) {
        D_800E6480_hC7B8 = 1;
        return;
    }
    D_800E3A40_hC7B8 = 1;
    if (func_800BDC54_hC7B8() == -1) {
        D_800E6480_hC7B8 = 1;
        return;
    }
    D_1F800004_hC7B8->w270 |= 1;
    D_800E3A50_hC7B8.w6CC |= 2;
    D_8007E7AA_hC7B8 = r = func_800B5C1C_hC7B8(5);
    if (D_800E5608_hC7B8 == 0) {
        if ((func_8001B788_hC7B8(0x14) == 1 || (r & 0x40)) && !(r & 1)) {
            D_8007257C_hC7B8 = 1;
            D_80072574_hC7B8 = func_800BC4E4_hC7B8();
            D_80072570_hC7B8 = D_8007E774_hC7B8;
            func_8004A0B0_hC7B8();
            if (r & 0x40) {
                func_8001BF6C_hC7B8(0x31, 0, 0);
            } else {
                func_8001BF6C_hC7B8(0x14, 0, 0);
            }
            D_800E5608_hC7B8 = 1;
            D_800E6480_hC7B8 = 1;
            D_800E5618_hC7B8 = 0;
            return;
        }
    }
    func_800D78BC_hC7B8();
    func_8004A26C_hC7B8(0, 0xFFFFFE);
    if (D_800E5608_hC7B8 == 0) {
        D_80072574_hC7B8 = func_800BC4E4_hC7B8();
        D_80072570_hC7B8 = D_8007E774_hC7B8;
        if (!(r & 1)) {
            func_8004A0B0_hC7B8();
            D_8006401C_hC7B8 = 0;
            func_8001B058_hC7B8(2);
            D_800E5618_hC7B8 = 1;
        } else {
            D_8006401C_hC7B8 = 0xFF;
            D_800E5618_hC7B8 = 0;
            if (D_8006B456_hC7B8 == 0) {
                func_800191D4_hC7B8();
            }
        }
    } else {
        D_8006401C_hC7B8 = 0xFF;
        D_800E5618_hC7B8 = 0;
        func_8004A848_hC7B8(0, 0x7F);
        if (D_8006B456_hC7B8 == 0) {
            func_800191D4_hC7B8();
        }
    }
    D_800E4914_hC7B8 = D_800E6474_hC7B8;
    if (D_800E3A50_hC7B8.h6BE.h == -1) {
        D_800E491C_hC7B8 = D_800E3A50_hC7B8.h21C.b;
    } else {
        D_800E491C_hC7B8 = D_800E3A50_hC7B8.h6BE.b;
    }
    if (func_80041F0C_hC7B8(0x10, 0x74636E65) != 0) {
        func_8002A228_hC7B8(0x74636E65);
    }
    D_800E575A_hC7B8 = 1;
    D_8006EBBE_hC7B8 = func_800B5C1C_hC7B8(1);
    D_80072404_hC7B8 = func_800B5C1C_hC7B8(3);
    D_800E6480_hC7B8 = 1;
    D_1F800004_hC7B8->w228 += 7;
}

void func_800BCA6C(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        ((S800E257Cb *)D_800E257C)[v].h10C = func_800B5C1C(2) << 4;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800BCAEC(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        ((S800E257Cb *)D_800E257C)[v].h10C = func_800B5C1C(2);
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800BCB68(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x10C) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BCBA4(void) {
    s32 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x10C) = v << 4;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BD30C(s32);
void func_800BCBE4(void) {
    u8 *c = D_1F800004;
    u8 *p = c + *(s32 *)(c + 0x22C) * 20;
    *(s16 *)(p + 0x122) = -1;
    func_800BD30C(9);
}

void func_800C3994(s32);
void func_800BCC2C(void) {
    u8 *c = D_1F800004;
    u8 *p = c + *(s32 *)(c + 0x22C) * 20;
    *(s16 *)(p + 0x122) = -1;
    func_800C3994(9);
}

void func_800BCC74(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] != 1) {
        s32 v = func_800B5C1C(7);
        u8 *c = D_1F800004;
        s32 o = *(s32 *)(c + 0x22C) * 20;
        *(s16 *)(c + o + 0x122) = v;
    }
    func_800C3994(0xB);
}

void func_800C3E08(s32);
void func_800BCCF0(void) {
    u8 *c = D_1F800004;
    u8 *p = c + *(s32 *)(c + 0x22C) * 20;
    *(s16 *)(p + 0x122) = -1;
    func_800C3E08(3);
}

void func_800BCD38(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] != 1) {
        s32 v = func_800B5C1C(3);
        u8 *c = D_1F800004;
        s32 o = *(s32 *)(c + 0x22C) * 20;
        *(s16 *)(c + o + 0x122) = v;
    }
    func_800C3E08(5);
}

void func_800BCEF4(s32);
void func_800BCDB4(void) {
    u8 *c = D_1F800004;
    u8 *p = c + *(s32 *)(c + 0x22C) * 20;
    *(s16 *)(p + 0x122) = -1;
    func_800BCEF4(3);
}

void func_800BCDFC(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] != 1) {
        s32 v = func_800B5C1C(3);
        u8 *c = D_1F800004;
        s32 o = *(s32 *)(c + 0x22C) * 20;
        *(s16 *)(c + o + 0x122) = v;
    }
    func_800BCEF4(5);
}

void func_800BCE78(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] != 1) {
        s32 v = func_800B5C1C(9);
        u8 *c = D_1F800004;
        s32 o = *(s32 *)(c + 0x22C) * 20;
        *(s16 *)(c + o + 0x122) = v;
    }
    func_800BD30C(0xB);
}

typedef struct { s32 x, y, z, w; } V4_hCEF4;
typedef struct { s16 x, y, z, w; } P8_hCEF4;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_hCEF4;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; s32 w5C, w60, w64; u8 p3[0x14]; s32 w7C, w80; u8 p4[0x5C]; u16 hE0, hE2; u8 p5[0x10]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_hCEF4 a118[8]; P8_hCEF4 a1B8[8]; u8 p8[0x10]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 2, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_hCEF4;
extern Tk_hCEF4 *D_1F800004_hCEF4 asm("D_1F800004");
extern u8 *D_800E14B8_hCEF4 asm("D_800E14B8");
extern Tk_hCEF4 *D_800E257C_hCEF4 asm("D_800E257C");
extern s32 D_800E6480_hCEF4 asm("D_800E6480");
extern s32 D_800E6474_hCEF4 asm("D_800E6474");
extern s32 func_800B65BC_hCEF4(Tk_hCEF4 *) asm("func_800B65BC");
extern s32 func_800C6BA4_hCEF4(s32) asm("func_800C6BA4");
extern s32 func_800AF46C_hCEF4(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_hCEF4(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_hCEF4(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_hCEF4(s32, s32, s32) asm("func_800B08D0");
extern s32 func_80027684_hCEF4(s32, s32) asm("func_80027684");
extern s32 func_80025114_hCEF4(s32) asm("func_80025114");
extern s32 func_80025044_hCEF4(s32) asm("func_80025044");
extern void VectorNormal_hCEF4(V4_hCEF4 *, V4_hCEF4 *) asm("VectorNormal");
void func_800BCEF4(s32 a0) {
    V4_hCEF4 v, o;
    s32 spd, n, d, dx, dy, dz;

    spd = func_800B65BC_hCEF4(D_1F800004_hCEF4);
    D_1F800004_hCEF4->w38 |= 0x40;
    D_1F800004_hCEF4->f16 = 1;
    n = func_800C6BA4_hCEF4(2);
    if (n != 0xFF) {
    if (D_800E14B8_hCEF4[D_1F800004_hCEF4->w228 + 1] != 1) {
        D_1F800004_hCEF4->w228 += a0;
        return;
    }
    dx = ((s16 *)&D_800E257C_hCEF4[n].w3C)[1];
    dz = ((s16 *)&D_800E257C_hCEF4[n].w44)[1];
    dy = ((s16 *)&D_800E257C_hCEF4[n].w40)[1];
    ((P8_hCEF4 *)(D_1F800004_hCEF4->w22C * 8 + (s32)(D_1F800004_hCEF4)))[55].x = dx;
    ((P8_hCEF4 *)(D_1F800004_hCEF4->w22C * 8 + (s32)(D_1F800004_hCEF4)))[55].y = dy;
    ((P8_hCEF4 *)(D_1F800004_hCEF4->w22C * 8 + (s32)(D_1F800004_hCEF4)))[55].z = dz;
    dx -= ((s16 *)&D_1F800004_hCEF4->w3C)[1];
    dz -= ((s16 *)&D_1F800004_hCEF4->w44)[1];
    if (D_1F800004_hCEF4->a118[D_1F800004_hCEF4->w22C].hE == 0 && D_1F800004_hCEF4->h24E != 0) {
        D_1F800004_hCEF4->hFA = (-func_80027684_hCEF4(dz, dx) & 0xFFF) | 0x8000;
    }
    D_1F800004_hCEF4->hF4 = D_1F800004_hCEF4->hE2;
    D_1F800004_hCEF4->w274 |= 0x100;
    d = func_800AF46C_hCEF4(D_1F800004_hCEF4->a1B8[D_1F800004_hCEF4->w22C].x - ((s16 *)&D_1F800004_hCEF4->w3C)[1], D_1F800004_hCEF4->a1B8[D_1F800004_hCEF4->w22C].y - ((s16 *)&D_1F800004_hCEF4->w40)[1], D_1F800004_hCEF4->a1B8[D_1F800004_hCEF4->w22C].z - ((s16 *)&D_1F800004_hCEF4->w44)[1]) << 4;
    if (!(spd * 2 + (D_800E257C_hCEF4[n].h100 + D_1F800004_hCEF4->h100 * 16) < d)) {
        D_1F800004_hCEF4->hF4 = D_1F800004_hCEF4->hE0;
        D_1F800004_hCEF4->w274 |= 0x100;
        if (D_1F800004_hCEF4->f19) {
            func_800B057C_hCEF4(D_800E6474_hCEF4, 0);
        }
        D_1F800004_hCEF4->w228 += 3;
    } else {
        v.x = D_1F800004_hCEF4->a1B8[D_1F800004_hCEF4->w22C].x - ((s16 *)&D_1F800004_hCEF4->w3C)[1];
        v.y = D_1F800004_hCEF4->a1B8[D_1F800004_hCEF4->w22C].y - ((s16 *)&D_1F800004_hCEF4->w40)[1];
        v.z = D_1F800004_hCEF4->a1B8[D_1F800004_hCEF4->w22C].z - ((s16 *)&D_1F800004_hCEF4->w44)[1];
        VectorNormal_hCEF4(&v, &o);
        D_1F800004_hCEF4->w3C += o.x * spd;
        D_1F800004_hCEF4->w40 += o.y * spd;
        D_1F800004_hCEF4->w44 += o.z * spd;
        if (D_1F800004_hCEF4->f19) {
            func_800B057C_hCEF4(D_800E6474_hCEF4, 0);
        }
        D_800E6480_hCEF4++;
        if (D_1F800004_hCEF4->a118[D_1F800004_hCEF4->w22C].hA == 0) {
            D_1F800004_hCEF4->hF4 = D_1F800004_hCEF4->hE0;
            D_1F800004_hCEF4->w274 |= 0x100;
            D_1F800004_hCEF4->w228 += 3;
        }
    }
    D_1F800004_hCEF4->a118[D_1F800004_hCEF4->w22C].hA--;
    } else {
        if (D_800E14B8_hCEF4[D_1F800004_hCEF4->w228 + 1] != 1) {
            s32 k = D_1F800004_hCEF4->w228 + 3;
            D_1F800004_hCEF4->w228 = k + a0;
        } else {
            D_1F800004_hCEF4->w228 += 3;
        }
        D_1F800004_hCEF4->hF4 = D_1F800004_hCEF4->hE0;
        D_1F800004_hCEF4->w274 |= 0x100;
    }
}

typedef struct { s32 x, y, z, w; } V4_hD30C;
typedef struct { s16 x, y, z, w; } P8_hD30C;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_hD30C;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_hD30C v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; u16 hE6; u8 p5[0xC]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_hD30C a118[8]; P8_hD30C a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_hD30C;
extern void func_800BD30C_hD30C(s32) asm("func_800BD30C");
extern Tk_hD30C *D_1F800004_hD30C asm("D_1F800004");
extern u8 *D_800E14B8_hD30C asm("D_800E14B8");
extern s32 D_800E6480_hD30C asm("D_800E6480");
extern s32 D_800E6474_hD30C asm("D_800E6474");
extern s32 func_800B65BC_hD30C(Tk_hD30C *) asm("func_800B65BC");
extern s32 func_800B5C54_hD30C(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800AF46C_hD30C(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_hD30C(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_hD30C(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_hD30C(s32, s32, s32) asm("func_800B08D0");
extern void func_800B0FE4_hD30C(s32 *) asm("func_800B0FE4");
extern s32 func_80027684_hD30C(s32, s32) asm("func_80027684");
extern s32 func_80025114_hD30C(s32) asm("func_80025114");
extern s32 func_80025044_hD30C(s32) asm("func_80025044");
extern s32 SquareRoot0_hD30C(s32) asm("SquareRoot0");
extern void VectorNormal_hD30C(V4_hD30C *, V4_hD30C *) asm("VectorNormal");
void func_800BD30C_hD30C(s32 a0) {
    V4_hD30C v, o;
    s32 spd, x, y, z, d;

    spd = func_800B65BC_hD30C(D_1F800004_hD30C);
    D_1F800004_hD30C->w38 |= 0x40;
    D_1F800004_hD30C->f16 = 1;
    if (D_800E14B8_hD30C[D_1F800004_hD30C->w228 + 1] != 1) {
        x = func_800B5C54_hD30C(2, D_800E14B8_hD30C[D_1F800004_hD30C->w228 + 8], 0x80);
        z = func_800B5C54_hD30C(4, D_800E14B8_hD30C[D_1F800004_hD30C->w228 + 8], 0x40);
        y = func_800B5C54_hD30C(6, D_800E14B8_hD30C[D_1F800004_hD30C->w228 + 8], 0x20);
        if (D_800E14B8_hD30C[D_1F800004_hD30C->w228 + 1] == 2) {
            x += ((s16 *)&D_1F800004_hD30C->w3C)[1];
            y += ((s16 *)&D_1F800004_hD30C->w40)[1];
            z += ((s16 *)&D_1F800004_hD30C->w44)[1];
        }
        ((P8_hD30C *)(D_1F800004_hD30C->w22C * 8 + (s32)D_1F800004_hD30C))[55].x = x;
        ((P8_hD30C *)(D_1F800004_hD30C->w22C * 8 + (s32)D_1F800004_hD30C))[55].y = y;
        ((P8_hD30C *)(D_1F800004_hD30C->w22C * 8 + (s32)D_1F800004_hD30C))[55].z = z;
        D_1F800004_hD30C->w228 += a0;
        if (D_1F800004_hD30C->a118[D_1F800004_hD30C->w22C].hE == 0 && D_1F800004_hD30C->h24E != 0) {
            D_1F800004_hD30C->hFA = (-func_80027684_hD30C(z - ((s16 *)&D_1F800004_hD30C->w44)[1], x - ((s16 *)&D_1F800004_hD30C->w3C)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004_hD30C->a1F8[D_1F800004_hD30C->w22C] = D_1F800004_hD30C->hFA;
        return;
    }
    D_1F800004_hD30C->hFA = D_1F800004_hD30C->a1F8[D_1F800004_hD30C->w22C];
    D_1F800004_hD30C->hF4 = D_1F800004_hD30C->hE2;
    D_1F800004_hD30C->w274 |= 0x100;
    d = func_800AF46C_hD30C(D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].x - ((s16 *)&D_1F800004_hD30C->w3C)[1], D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].y - ((s16 *)&D_1F800004_hD30C->w40)[1], D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].z - ((s16 *)&D_1F800004_hD30C->w44)[1]) << 4;
    if (!(spd < d)) {
        D_1F800004_hD30C->w3C = D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].x << 16;
        D_1F800004_hD30C->w40 = D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].y << 16;
        D_1F800004_hD30C->w44 = D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].z << 16;
        D_1F800004_hD30C->hF4 = D_1F800004_hD30C->hE0;
        D_1F800004_hD30C->w274 |= 0x100;
        D_1F800004_hD30C->w228 += 2;
        if (D_1F800004_hD30C->f19) {
            func_800B057C_hD30C(D_800E6474_hD30C, 0);
        }
    } else {
        v.x = D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].x - ((s16 *)&D_1F800004_hD30C->w3C)[1];
        v.y = D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].y - ((s16 *)&D_1F800004_hD30C->w40)[1];
        v.z = D_1F800004_hD30C->a1B8[D_1F800004_hD30C->w22C].z - ((s16 *)&D_1F800004_hD30C->w44)[1];
        VectorNormal_hD30C(&v, &o);
        D_1F800004_hD30C->w3C += o.x * spd;
        D_1F800004_hD30C->w40 += o.y * spd;
        D_1F800004_hD30C->w44 += o.z * spd;
        if (D_1F800004_hD30C->f19) {
            func_800B057C_hD30C(D_800E6474_hD30C, 0);
        }
        D_800E6480_hD30C++;
        if (D_1F800004_hD30C->a118[D_1F800004_hD30C->w22C].hA == 0) {
            D_1F800004_hD30C->hF4 = D_1F800004_hD30C->hE0;
            D_1F800004_hD30C->w274 |= 0x100;
            D_1F800004_hD30C->w228 += 2;
        }
    }
    D_1F800004_hD30C->a118[D_1F800004_hD30C->w22C].hA--;
}

extern u8 D_800E39E0;
s32 func_800BD774(void) {
    if (D_800E39E0 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E3A1A;
s32 func_800BD794(void) {
    if (D_800E3A1A == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E41D8;
s32 func_800BD7B4(void) {
    if (D_800E41D8 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E41D3;
s32 func_800BD7D4(void) {
    if (D_800E41D3 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E41D9;
s32 func_800BD7F4(void) {
    if (D_800E41D9 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E5049;
s32 func_800BD814(void) {
    if (D_800E5049 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E5460;
s32 func_800BD834(void) {
    if (D_800E5460 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E41A4;
extern u8 D_800E41D2;
s32 func_800BD854(void) {
    if (D_800E41A4 == 1) {
        return -1;
    }
    if (D_800E41D2 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E5464;
s32 func_800BD88C(void) {
    if (D_800E5464 != 0) {
        return -1;
    }
    return 0;
}

s32 func_800BD8AC(void) {
    if (D_8007E784 != -1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E39E8;
s32 func_800BD8D0(void) {
    if (D_800E39E8 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E5458;
s32 func_800BD8F0(void) {
    if (D_800E5458 == 1) {
        return -1;
    }
    return 0;
}

extern u8 D_800E41C8;
s32 func_800BD910(void) {
    if (D_800E41C8 != 0) {
        return -1;
    }
    return 0;
}

extern u8 D_800E25A8;
s32 func_800BD930(void) {
    if (D_800E25A8 != 0) {
        return -1;
    }
    return 0;
}

extern u8 D_800E575A;
s32 func_800BD950(void) {
    if (D_800E575A != 0) {
        return -1;
    }
    return 0;
}

extern u8 D_800E5799;
s32 func_800BD970(void) {
    if (D_800E5799 != 0) {
        return -1;
    }
    return 0;
}

extern u8 D_800E61F0;
s32 func_800BD990(void) {
    if (D_800E61F0 != 0) {
        return -1;
    }
    return 0;
}

extern u8 D_800E3A00;
s32 func_800BD9B0(void) {
    if (D_800E3A00 != 0) {
        return -1;
    }
    return 0;
}

extern u8 D_800E5798;
s32 func_800BD9D0(void) {
    if (D_800E5798 != 0) {
        return -1;
    }
    return 0;
}

s32 func_800BD8AC(void);
void func_800BD9F0(void) {
    s16 f = func_800BD8D0() == -1;
    if (func_800BD8AC() == -1) {
        f |= 2;
    }
    if (func_800BD88C() == -1) {
        f |= 4;
    }
    if (func_800BD950() == -1) {
        f |= 8;
    }
    if (func_800BD910() == -1) {
        f |= 0x10;
    }
    if (func_800BD930() == -1) {
        f |= 0x20;
    }
    func_800B5B98(0x4E, f);
}

extern u8 D_800E546C_bda asm("D_800E546C");
s32 func_800BD8D0(); s32 func_800BD88C(); s32 func_800BD950(); s32 func_800BD990(); s32 func_800BD970(); s32 func_800BD9B0(); s32 func_800BD9D0();
s32 func_800BD814(); s32 func_800BD834(); s32 func_800BD7B4(); s32 func_800BD774(); s32 func_800BD794(); s32 func_800BD7D4(); s32 func_800BD7F4();
s32 func_800BD854(); s32 func_800BD8F0(); s32 func_800BD930();
void func_80044EE0();
s32 func_800BDAA0(void) {
    if (D_800E546C_bda != 0) {
        func_80044EE0(0);
    }
    if (func_800BD8D0() == -1) return -1;
    if (func_800BD88C() == -1) return -1;
    if (func_800BD950() == -1) return -1;
    if (func_800BD990() == -1) return -1;
    if (func_800BD970() == -1) return -1;
    if (func_800BD9B0() == -1) return -1;
    if (func_800BD9D0() == -1) return -1;
    if (func_800BD814() == -1) return -1;
    if (func_800BD834() == -1) return -1;
    if (func_800BD7B4() == -1) return -1;
    if (func_800BD774() == -1) return -1;
    if (func_800BD794() == -1) return -1;
    if (func_800BD7D4() == -1) return -1;
    if (func_800BD7F4() == -1) return -1;
    if (func_800BD854() == -1) return -1;
    if (func_800BD8F0() == -1) return -1;
    if (func_800BD930() == -1) return -1;
    return 0;
}

s32 func_800BDAA0(void);
s32 func_800BD8AC(void);
s32 func_800BDC08(void) {
    if (func_800BDAA0() == -1) {
        return -1;
    }
    if (func_800BD8AC() == -1) {
        return -1;
    }
    return 0;
}

s32 func_800BDC54(void) {
    if (func_800BDC08() == -1) {
        return -1;
    }
    if (func_800BD910() == -1) {
        return -1;
    }
    return 0;
}

typedef struct { s32 a; s32 b; u8 p[0x2C]; s16 h; } S800E5760b;
extern S800E5760b D_800E5760_b asm("D_800E5760");
void func_800BDCA0(void) {
    D_800E5760_b.a = func_800B5C1C(1);
    D_800E5760_b.b = func_800B5C1C(3);
    D_800E5760_b.h = 1;
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x6CC]; u32 f6CC; } S_bdc;
extern S_bdc D_800E3A50_bdc asm("D_800E3A50");
extern s32 D_8007E6E8;
extern u8 D_800E39E8;
extern u8 D_800E3A19;
extern s32 D_800E6480;
s32 func_800BDC54(void);
void func_800BDCFC(void) {
    u8 *c;
    s32 v;
    *(u32 *)(D_1F800004 + 0x270) |= 1;
    D_800E3A50_bdc.f6CC |= 2;
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    func_800B5B98(8, D_8007E6E8);
    D_800E39E8 = 1;
    D_8007E6E8 = func_800B5C1C(1);
    v = func_800B5C1C(3);
    c = D_1F800004;
    {
        s32 pc = *(s32 *)(c + 0x228);
        D_800E3A19 = v;
        *(s32 *)(c + 0x228) = pc + 5;
    }
}

extern s32 D_800E6470;
void func_800BDDB8(void) {
    s32 d = D_800E6470;
    u8 *c = D_1F800004;
    s32 pc = *(s32 *)(c + 0x228);
    D_800E6470 = d + 0x40;
    *(s32 *)(c + 0x228) = pc + 1;
}

s32 func_80026C64(s32, s32, s32);

s32 func_800BDDE0(s32 a0, s32 a1, s32 a2, s32 a3, s32 c) {
    if (func_80026C64(a0, a1, c) < 0) return -1;
    if (func_80026C64(a1, a2, c) < 0) return -1;
    if (func_80026C64(a2, a3, c) < 0) return -1;
    if (func_80026C64(a3, a0, c) >= 0) return 0;
    return -1;
}

typedef struct { s32 w; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Gs_hDE84;
typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z; u8 p1[0xB6]; u16 hFE; u8 p1b[0x16]; u16 h116; Gs_hDE84 e[8]; u8 p2[0x60]; s32 ret[4]; s32 st, cur; u8 p3[0x2A]; u16 h25A[9]; u8 b26C, b26D, b26E, b26F; u32 f270, f274; } G_hDE84;
extern G_hDE84 *Gp_hDE84 asm("D_1F800004");
extern G_hDE84 *D_800E257C_hDE84 asm("D_800E257C");
extern s16 D_800E3C6C_hDE84 asm("D_800E3C6C");
extern u8 *D_800E14B8_hDE84 asm("D_800E14B8");
extern s32 D_800E6470_hDE84 asm("D_800E6470");
typedef struct { s16 x, y, z; } P3_hDE84;
typedef struct { P3_hDE84 v[4]; } Qd_hDE84;
extern Qd_hDE84 *D_800E14BC_hDE84 asm("D_800E14BC");
#define PK_hDE84(p) (((p).z << 16) + (p).x)
s32 func_800B5BEC_hDE84(s32) asm("func_800B5BEC");
s32 func_800B5C1C_hDE84(s32) asm("func_800B5C1C");
s32 func_800BAA90_hDE84(s32) asm("func_800BAA90");
s32 func_800C6BA4_hDE84(s32) asm("func_800C6BA4");
s32 func_800B5C54_hDE84(s32, s32, s32) asm("func_800B5C54");
s32 func_800BDDE0_hDE84(s32, s32, s32, s32, s32) asm("func_800BDDE0");
extern s32 D_800E14CC_hDE84 asm("D_800E14CC");
/* Event op: jump to a sub-script when the actor stands inside quad k. */
void func_800BDE84(void) {
    s32 k = D_800E14B8_hDE84[Gp_hDE84->st + 1];

    if (func_800BDDE0_hDE84(PK_hDE84(D_800E14BC_hDE84[k].v[0]), PK_hDE84(D_800E14BC_hDE84[k].v[1]), PK_hDE84(D_800E14BC_hDE84[k].v[2]), PK_hDE84(D_800E14BC_hDE84[k].v[3]), (((s16 *)&D_800E257C_hDE84[D_800E3C6C_hDE84])[0x23] << 16) + ((s16 *)&D_800E257C_hDE84[D_800E3C6C_hDE84])[0x1F]) == 0 && Gp_hDE84->b26F != 4) {
        D_800E14CC_hDE84 = k;
        Gp_hDE84->ret[Gp_hDE84->b26F] = Gp_hDE84->st + 4;
        Gp_hDE84->st = func_800B5BEC_hDE84(2) & 0xFFFF;
        Gp_hDE84->b26F++;
    } else {
        Gp_hDE84->st += 4;
        D_800E6470_hDE84++;
    }
}

typedef struct { u8 p[0x228]; s32 w228; } Ct_hDFE4;
typedef struct { u8 p[0x42]; s16 h42; u8 p1[0xBE]; s16 h102; u8 p2[0x174]; } Ob_hDFE4;
typedef struct { s16 h0, h2; u8 p[0x14]; } Bx_hDFE4;
extern Ct_hDFE4 *D_1F800004_hDFE4 asm("D_1F800004");
extern s32 D_800E14B8_hDFE4 asm("D_800E14B8");
extern s16 D_800E3C6C_hDFE4 asm("D_800E3C6C");
extern Ob_hDFE4 *D_800E257C_hDFE4 asm("D_800E257C");
extern Bx_hDFE4 *D_800E14BC_hDFE4 asm("D_800E14BC");
extern s32 D_800E6470_hDFE4 asm("D_800E6470");
extern void func_800BDE84_hDFE4() asm("func_800BDE84");
void func_800BDFE4(void) {
    u8 *pc = (u8 *)(D_1F800004_hDFE4->w228 + D_800E14B8_hDFE4);
    Ob_hDFE4 *q = D_800E257C_hDFE4;
Ob_hDFE4 *o = (Ob_hDFE4 *)(D_800E3C6C_hDFE4 * sizeof(Ob_hDFE4) + (u32)q);

    if (o->h42 > D_800E14BC_hDFE4[pc[1]].h2 && o->h42 - o->h102 < D_800E14BC_hDFE4[pc[1]].h2) {
        func_800BDE84_hDFE4();
    } else {
        D_1F800004_hDFE4->w228 += 4;
        D_800E6470_hDFE4++;
    }
}

typedef struct { s16 x0, y0, x1, y1, x2, y2, x3, y3, x4, y4, x5, y5; } T_be0;
typedef struct { u8 p[0x3E]; s16 f3E; u8 q[6]; s16 f46; u8 r[0x278 - 0x48]; } A_be0;
extern A_be0 *D_800E257C_be0 asm("D_800E257C");
typedef struct { u8 p[0x228]; s32 pc; } C_be0;
extern C_be0 *D_1F800004_be0 asm("D_1F800004");
extern T_be0 *D_800E14BC_t asm("D_800E14BC");
extern s16 D_800E3C6C;
extern s32 D_800E14CC;
extern s32 D_800E6470;
s32 func_800BDDE0(s32, s32, s32, s32, s32);
void func_800BE0BC(void) {
    s32 k = D_800E14B8[D_1F800004_be0->pc + 1];
    if (func_800BDDE0((D_800E14BC_t[k].x1 << 16) + D_800E14BC_t[k].x0,
                      (D_800E14BC_t[k].y2 << 16) + D_800E14BC_t[k].y1,
                      (D_800E14BC_t[k].x4 << 16) + D_800E14BC_t[k].x3,
                      (D_800E14BC_t[k].y5 << 16) + D_800E14BC_t[k].y4,
                      (D_800E257C_be0[D_800E3C6C].f46 << 16) + D_800E257C_be0[D_800E3C6C].f3E) == 0) {
        D_800E14CC = k;
        D_1F800004_be0->pc += 4;
        return;
    }
    D_1F800004_be0->pc = func_800B5BEC(2);
    D_800E6470++;
}

typedef struct { s32 w; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Gs_hE1DC;
typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z; u8 p1[0xB6]; u16 hFE; u8 p1b[0x16]; u16 h116; Gs_hE1DC e[8]; u8 p2[0x60]; s32 ret[4]; s32 st, cur; u8 p3[0x2A]; u16 h25A[9]; u8 b26C, b26D, b26E, b26F; u32 f270, f274; } G_hE1DC;
extern G_hE1DC *Gp_hE1DC asm("D_1F800004");
extern G_hE1DC *D_800E257C_hE1DC asm("D_800E257C");
extern struct { s16 v; } D_800E3C6C_s_hE1DC asm("D_800E3C6C");
extern u8 *D_800E14B8_hE1DC asm("D_800E14B8");
extern s32 D_800E6470_hE1DC asm("D_800E6470");
typedef struct { s16 x, y; s16 r[10]; } Lv_hE1DC;
extern Lv_hE1DC *D_800E14BC_hE1DC asm("D_800E14BC");
void func_800BE0BC_hE1DC(void) asm("func_800BE0BC");
s32 func_800B5BEC_hE1DC(s32) asm("func_800B5BEC");
/* Event op: is the actor between the two heights of volume k? */
void func_800BE1DC(void) {
    s32 k = D_800E14B8_hE1DC[Gp_hE1DC->st + 1];

    if (((s16 *)&D_800E257C_hE1DC[D_800E3C6C_s_hE1DC.v])[0x21] > D_800E14BC_hE1DC[k].y && ((s16 *)&D_800E257C_hE1DC[D_800E3C6C_s_hE1DC.v])[0x21] - ((s16 *)&D_800E257C_hE1DC[D_800E3C6C_s_hE1DC.v])[0x81] < D_800E14BC_hE1DC[k].y) {
        func_800BE0BC_hE1DC();
    } else {
        Gp_hE1DC->st = func_800B5BEC_hE1DC(2) & 0xFFFF;
        D_800E6470_hE1DC++;
    }
}

extern u16 D_800E39BC;
void func_800BE2BC(void) {
    u8 *c = D_1F800004;
    s32 pc = *(s32 *)(c + 0x228);
    D_800E39BC = 0;
    *(s32 *)(c + 0x228) = pc + 1;
}

void func_800BE2E0(s32 arg0) {
    if ((u16)(func_800B5BEC(1) & arg0) != 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800BE344(s32 arg0) {
    if (func_800B5BEC(1) == (u16)arg0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

extern u16 D_800E39BC;
void func_800BE344(s32);
void func_800BE3A8(void) {
    func_800BE344(D_800E39BC);
}

extern u16 D_800E417E;
void func_800BE3D0(void) {
    func_800BE344(D_800E417E);
}

void func_800BE2E0(s32);
void func_800BE3F8(void) {
    func_800BE2E0(D_800E39BC);
}

void func_800BE420(void) {
    func_800BE2E0(D_800E417E);
}

typedef struct { u8 p[0x3E]; s16 h3E; u8 q[2]; s16 h42; u8 r[2]; s16 h46; u8 s[0x278 - 0x48]; } A_be4;
extern A_be4 *D_800E257C_be4 asm("D_800E257C");
void func_800BE448(void) {
    s32 i = func_800C6BA4(3);
    s32 j = func_800C6BA4(4);
    s32 x0 = D_800E257C_be4[i].h3E;
    s32 z0 = D_800E257C_be4[i].h46;
    s32 y0 = D_800E257C_be4[i].h42;
    s32 x1 = D_800E257C_be4[j].h3E;
    s32 z1 = D_800E257C_be4[j].h46;
    s32 y1 = D_800E257C_be4[j].h42;
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, func_800AF46C(x1 - x0, y1 - y0, z1 - z0));
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x3E]; s16 h3E; u8 q[6]; s16 h46; u8 s[0x278 - 0x48]; } A_be5;
extern A_be5 *D_800E257C_be5 asm("D_800E257C");
s32 func_800AF4B4(s32, s32);
void func_800BE534(void) {
    s32 a = func_800C6BA4(3);
    s32 b = func_800C6BA4(4);
    s32 ax = D_800E257C_be5[a].h3E;
    s32 az = D_800E257C_be5[a].h46;
    s32 bx = D_800E257C_be5[b].h3E;
    s32 bz = D_800E257C_be5[b].h46;
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, func_800AF4B4(bx - ax, bz - az));
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

s32 func_800AF46C();
void func_800BE604(void) {
    s32 a = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xF], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xF], 0x20);
    s32 c = func_800B5C54(7, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xF], 0x10);
    s32 d = func_800B5C54(9, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xF], 8);
    s32 e = func_800B5C54(0xB, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xF], 4);
    s32 f = func_800B5C54(0xD, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xF], 2);
    s32 var = (u16)func_800B5BEC(1);
    func_800B5B98(var, func_800AF46C(d - a, f - c, e - b));
    *(s32 *)(D_1F800004 + 0x228) += 0x10;
}

s32 func_800AF4B4(s32, s32);
void func_800BE770(void) {
    s32 a = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xB], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xB], 0x20);
    s32 c = func_800B5C54(7, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xB], 0x10);
    s32 d = func_800B5C54(9, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 0xB], 0x8);
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, func_800AF4B4(c - a, d - b));
    *(s32 *)(D_1F800004 + 0x228) += 0xC;
}

typedef struct { u8 p0[0x268]; s32 f268; s32 f26C; s32 f270; s32 f274; s16 h278; u8 p2[0x6CC - 0x27A]; u32 f6CC; } E_be8;
typedef struct { s16 h0; s16 h2; } P_be8;
extern E_be8 D_800E3A50_be8 asm("D_800E3A50");
extern P_be8 *D_800E39E4_be8 asm("D_800E39E4");
void func_800BE880(void) {
    s32 tx;
    s32 ty;
    s32 n;
    s32 x0;
    s32 y0;
    D_800E3A50_be8.f6CC |= 1;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        tx = func_800B5C54(2, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 8], 0x80) << 16;
        ty = func_800B5C54(4, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 8], 0x40) << 16;
        n = func_800B5C54(6, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 8], 0x20);
        D_800E3A50_be8.h278 = n;
        if (n == 0) {
            D_800E3A50_be8.f268 = tx;
            D_800E3A50_be8.f26C = ty;
            *(s32 *)(D_1F800004 + 0x228) += 11;
        } else {
            x0 = D_800E39E4_be8->h0 << 16;
            y0 = D_800E39E4_be8->h2 << 16;
            D_800E3A50_be8.f268 = x0;
            D_800E3A50_be8.f26C = y0;
            if (n == 0x7FFF) {
                n = func_800AF4B4((tx - x0) >> 16, (ty - y0) >> 16);
            }
            D_800E3A50_be8.h278 = n;
            D_800E3A50_be8.f270 = (tx - x0) / n + 1;
            D_800E3A50_be8.f274 = (ty - y0) / n + 1;
            *(s32 *)(D_1F800004 + 0x228) += 9;
        }
    } else if (D_800E3A50_be8.h278 < 0) {
        D_800E3A50_be8.f268 = func_800B5C54(-7, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) - 1], 0x80) << 16;
        D_800E3A50_be8.f26C = func_800B5C54(-5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) - 1], 0x40) << 16;
        D_800E3A50_be8.f274 = 0;
        D_800E3A50_be8.f270 = 0;
        *(s32 *)(D_1F800004 + 0x228) += 2;
    } else {
        D_800E3A50_be8.f268 += D_800E3A50_be8.f270;
        D_800E3A50_be8.f26C += D_800E3A50_be8.f274;
    }
    D_800E3A50_be8.h278--;
    D_800E6480 = 1;
}

extern s16 D_800E3CCA;
void func_800BEABC(void) {
    D_800E3CCA = 0xFF;
    (*(s32 *)(D_1F800004 + 0x228))++;
}

extern s16 D_800E3CCA;
s32 func_800C6BA4(s32);
void func_800BEAE4(void) {
    D_800E3CCA = func_800C6BA4(1);
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800BEB24(void) {
    s32 v = func_800B5C1C(1);
    if (func_800B5B34(0) < v) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800BEB8C(void) {
    s32 v = func_800B5C1C(1);
    if (v >= func_800B5B34(0)) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800BEBF4(void) {
    s32 v = func_800B5C1C(1);
    if (v < func_800B5B34(0)) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800BEC5C(void) {
    s32 v = func_800B5C1C(1);
    if (func_800B5B34(0) >= v) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

void func_800BECC4(void) {
    s32 v = func_800B5C1C(1);
    if (func_800B5B34(0) == v) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

extern s32 D_800E6470;
void func_800BED28(void) {
    D_800E6470 += 0x20;
    func_800B5B98(0, func_800B5C1C(1));
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BED80(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, func_800B5B34(0));
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800BEDD8(void) {
    s32 a = func_800B5B34(func_800B5BEC(1));
    s32 b = func_800B5B34(func_800B5BEC(3));
    func_800B5B98(func_800B5BEC(3), a);
    func_800B5B98(func_800B5BEC(1), b);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800B5B98(s32, s32);
void func_800BEE68(void) {
    u16 v = func_800B5BEC(1) + func_800B5C1C(5);
    func_800B5B98(func_800B5BEC(3), D_800E14B8[v]);
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

void func_800BEEDC(void) {
    u16 off = func_800B5BEC(1) + func_800B5C1C(5);
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7] == 0) {
        func_800B5B98(func_800B5BEC(3), D_800E14B8[off] | (D_800E14B8[off + 1] << 8));
    } else {
        func_800B5B98(func_800B5BEC(3), (s16)(D_800E14B8[off] + (D_800E14B8[off + 1] << 8)));
    }
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

void func_800BEFC0(void) {
    u32 v = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);
    func_800B5B98(idx, func_800B5B34(idx) | bit);
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800BF050(void) {
    u32 v = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);
    func_800B5B98(idx, func_800B5B34(idx) & ~bit);
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800BF0E4(void) {
    u32 v = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    s32 bit = 1 << (v & 0xF);
    if (func_800B5B34(v >> 4) & bit) {
        *(s32 *)(D_1F800004 + 0x228) += 6;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(4);
    }
}

void func_800BF178(void) {
    s32 a = func_800B5C1C(9);
    s32 b = func_800B5C1C(3) & 0xFF;
    s32 c = func_800B5C1C(5) & 0xFF;
    s32 d = func_800B5C1C(7) & 0xFF;
    func_800AD2C0(1, a, b, c, d, func_800B5C1C(1));
    *(s32 *)(D_1F800004 + 0x228) += 0xB;
}

typedef struct { u8 r, g, b, a; } Cl_hF21C;
typedef struct { u8 p[0x224]; Cl_hF21C c[16]; } Ea_hF21C;
typedef struct { u8 p[0x228]; s32 w228; } Gs_hF21C;
extern u16 func_800B5BEC_hF21C(s32) asm("func_800B5BEC");
extern u8 *D_800E14B8_hF21C asm("D_800E14B8");
extern Ea_hF21C D_800E3A50_hF21C asm("D_800E3A50");
extern Gs_hF21C *D_1F800004_hF21C asm("D_1F800004");
void func_800BF21C(void) {
    s32 i;
    u16 r = func_800B5BEC_hF21C(1);
    s32 k;

    for (i = 0; i < 16; i++) {
        D_800E3A50_hF21C.c[i].r = D_800E14B8_hF21C[i * 4 + r];
        D_800E3A50_hF21C.c[i].g = D_800E14B8_hF21C[i * 4 + r + 1];
        D_800E3A50_hF21C.c[i].b = D_800E14B8_hF21C[i * 4 + r + 2];
    }
    D_1F800004_hF21C->w228 += 3;
}

typedef struct { u8 p[0x27C]; s16 a[1]; } S800E3A50_27C;
extern S800E3A50_27C D_800E3A50_27C asm("D_800E3A50");
void func_800BF2C0(void) {
    s32 v = func_800B5C54(2, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 4], 0x80);
    u8 *c = D_1F800004;
    D_800E3A50_27C.a[D_800E14B8[*(s32 *)(c + 0x228) + 1]] = v;
    *(s32 *)(c + 0x228) += 5;
}

extern s32 D_800E3CB4;
void func_800BF344(void) {
    D_800E3CB4 = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

extern u8 (*D_800E256C)[4];
s32 func_800BF3A4(s32 a, s32 b) {
    switch (b) {
    case 0:
        return D_800E256C[a][0];
    case 1:
        return D_800E256C[a][1];
    case 2:
        return D_800E256C[a][2];
    case 3:
        return D_800E256C[a][3];
    }
    return 0;
}

extern s32 *D_800E256C_hF458 asm("D_800E256C");
/* Replace byte k of entry n. */
s32 func_800BF458(s32 n, s32 k, s32 v) {
    switch (k) {
    case 0:
        D_800E256C_hF458[n] = (D_800E256C_hF458[n] & ~0xFF) | v;
        break;
    case 1:
        v <<= 8;
        D_800E256C_hF458[n] = (D_800E256C_hF458[n] & 0xFFFF00FF) | v;
        break;
    case 2:
        v <<= 16;
        D_800E256C_hF458[n] = (D_800E256C_hF458[n] & 0xFF00FFFF) | v;
        break;
    case 3:
        v <<= 24;
        D_800E256C_hF458[n] = (D_800E256C_hF458[n] & 0x00FFFFFF) | v;
        break;
    }
}

s32 func_800BF458(s32, s32, s32);
void func_800BF520(void) {
    s32 v = func_800B5C1C(3);
    func_800BF458(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1], D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 2], v);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

s32 func_800BF3A4(s32, s32);
s32 func_800BF458(s32, s32, s32);
void func_800BF588(void) {
    s32 v = func_800BF3A4(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1], D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 2]);
    v |= func_800B5C1C(3);
    func_800BF458(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1], D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 2], v);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

s32 func_800BF3A4(s32, s32);
void func_800BF628(void) {
    s32 v = func_800BF3A4(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1], D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 2]);
    func_800B5B98(func_800B5BEC(3), v);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800BF6A8(void) {
    s32 v = func_800BF3A4(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1], D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 2]);
    v &= func_800B5C1C(3);
    func_800BF458(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1], D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 2], v);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

s32 func_800BF748(s32 arg0, s32 *out) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == arg0) {
            return -1;
        }
        if (D_8007E6C0[i] == 0xFF) {
            *out = i;
            return 0;
        }
    }
    return -1;
}

typedef struct { u8 p[0x2D]; u8 b2D; u8 q[0xCC - 0x2E]; } R_bf7;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } L_bf7;
extern R_bf7 D_8006EBC8_bf7[] asm("D_8006EBC8");
extern s32 D_8007E6C0_bf7[] asm("D_8007E6C0");
extern s32 D_8007E6D8_bf7[] asm("D_8007E6D8");
extern s32 D_8007E778_bf7[] asm("D_8007E778");
extern L_bf7 D_800E55D0_bf7 asm("D_800E55D0");
extern s32 D_800E6490_bf7 asm("D_800E6490");
extern s32 D_800E647C_bf7 asm("D_800E647C");
void func_8004582C(); void func_80044EE0(); s32 func_80044924(); void func_80046698();
void func_800BF798(s32 x, s32 slot) {
    s32 v;
    s32 sz;
    func_8004582C(5);
    func_80044EE0(0);
    D_800E55D0_bf7.f0 = D_8006EBC8_bf7[D_8007E6C0_bf7[slot]].b2D * 2 + 2;
    D_800E55D0_bf7.f4 = D_8007E6D8_bf7[slot] = func_8003D8F4(0x8800, 1, 2);
    sz = func_80044924(D_8006EBC8_bf7[D_8007E6C0_bf7[slot]].b2D * 2 + 3);
    D_800E55D0_bf7.f8 = D_8006EBC8_bf7[D_8007E6C0_bf7[slot]].b2D * 2 + 3;
    D_800E55D0_bf7.fC = D_8007E778_bf7[slot] = func_8003D8F4(sz, 1, 2);
    D_800E55D0_bf7.f14 = 0;
    D_800E55D0_bf7.f10 = 0;
    func_80046698((void *)&D_800E55D0_bf7, 0);
    D_800E6490_bf7 = x;
    D_800E647C_bf7 = slot;
}

typedef struct { u8 p[0x2D]; u8 f2D; u8 q[0xCC - 0x2E]; } P_bf9;
extern P_bf9 D_8006EBC8_bf9[] asm("D_8006EBC8");
extern s32 D_800E6480;
s32 func_800BDC54(void);
void func_800BF798(s32, s32);
typedef struct { u8 p[0x228]; s32 pc; } C_bf9;
extern C_bf9 *D_1F800004_bf9 asm("D_1F800004");
void func_800BF90C(void) {
    s32 v, n, r;
    P_bf9 *p;
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    v = func_800B5C1C(3);
    n = func_800BAA90(func_800B5C1C(1));
    if (n != 0xFF) {
        { P_bf9 *base = D_8006EBC8_bf9; p = base + n; }
        if (p->f2D != v) {
            r = func_800BAA38(n);
            if (r != -1) {
                if (D_800E5464 == 0) {
                    p->f2D = v;
                    DrawSync(0);
                    D_800E5464 = 1;
                    func_800BF798(n, r);
                    D_800E6480 = 1;
                    D_1F800004_bf9->pc += 5;
                } else {
                    D_800E6480 = 1;
                }
                return;
            }
            p->f2D = v;
        }
    }
    D_1F800004_bf9->pc += 6;
}

typedef struct { u8 p[0x2D]; u8 b2D; u8 q[0xCC - 0x2E]; } S8006EBC8_cc;
extern S8006EBC8_cc D_8006EBC8_cc[] asm("D_8006EBC8");
void func_800BFA44(void) {
    s32 i = func_800BAA90(func_800B5C1C(1));
    s32 v = 0;
    if (i != 0xFF) {
        v = D_8006EBC8_cc[i].b2D;
    }
    func_800B5B98(func_800B5BEC(3), v);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

extern u8 D_800E5464;
extern s32 D_800E6480;
extern s32 D_8007E6C0[];
void func_800BF798(s32, s32);
void func_800BFAD4(void) {
    s32 a;
    s32 slot;
    if (func_800BDC54() != -1 && D_800E5464 == 0) {
        func_80044EE0(0);
        a = func_800B5C1C(1);
        if (a < 0x2C) {
            func_800B950C(a);
            if (func_800BF748(a, &slot) == 0) {
                D_800E5464 = 1;
                D_8007E6C0[slot] = a;
                func_800BF798(a, slot);
                *(s32 *)(D_1F800004 + 0x228) += 3;
                return;
            }
        }
        *(s32 *)(D_1F800004 + 0x228) += 4;
    } else {
        D_800E6480 = 1;
    }
}

void func_80095A08(s32, s16 *);
void func_800BFBC4(s32 arg0, u8 *arg1) {
    s16 v[4];
    func_80095A08(arg0, v);
    if (v[0] < v[2]) {
        *(s16 *)(arg1 + 0x108) = v[2];
    } else {
        *(s16 *)(arg1 + 0x108) = v[0];
    }
    *(s16 *)(arg1 + 0x10A) = v[1];
}

typedef struct { s32 x, y, z, w; } V4_hFC20;
typedef struct { s16 x, y, z, w; } P8_hFC20;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_hFC20;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; s32 w5C, w60, w64; u8 p3[0x14]; s32 w7C, w80; u8 p4[0x5C]; u16 hE0, hE2; u8 p5[0x10]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_hFC20 a118[8]; P8_hFC20 a1B8[8]; u8 p8[0x10]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 2, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_hFC20;
typedef struct { u8 p[0x70]; s32 w70; Tk_hFC20 *w74; } Mg_hFC20;
typedef struct { u8 p[0x21C]; s16 h21C; } Mh_hFC20;
extern Tk_hFC20 *D_1F800004_hFC20 asm("D_1F800004");
extern u8 *D_800E14B8_hFC20 asm("D_800E14B8");
extern u8 D_800E546C_hFC20 asm("D_800E546C");
extern s32 D_800E6478_hFC20 asm("D_800E6478");
extern s32 D_800E6474_hFC20 asm("D_800E6474");
extern s32 D_800E6484_hFC20 asm("D_800E6484");
extern Mg_hFC20 D_800E2508_hFC20 asm("D_800E2508");
extern Mh_hFC20 D_800E3A50_hFC20 asm("D_800E3A50");
extern s32 func_800B5AD0_hFC20(s32, s32) asm("func_800B5AD0");
extern s32 func_800BAA90_hFC20(s32) asm("func_800BAA90");
extern void func_800AFBD0_hFC20(s32, s32) asm("func_800AFBD0");
extern void func_800CED44_hFC20(s32) asm("func_800CED44");
void func_800BFC20(s32 a0) {
    s32 i, pc;
    s32 s74, s228, s78;
    Tk_hFC20 *sv;

    if (D_800E546C_hFC20 == 0) {
        s78 = D_800E6478_hFC20;
        sv = D_1F800004_hFC20;
        s228 = sv->w228;
        s74 = D_800E6474_hFC20;
        for (i = 0; i < D_800E2508_hFC20.w70; i++) {
            D_1F800004_hFC20 = &D_800E2508_hFC20.w74[i];
            D_800E6474_hFC20 = i;
            pc = func_800B5AD0_hFC20(i, 0);
            D_1F800004_hFC20->w228 = pc;
            if (D_800E14B8_hFC20[pc] == 0xE && func_800BAA90_hFC20(D_800E14B8_hFC20[pc + 1]) == a0) {
                func_800AFBD0_hFC20(i, 1);
                D_1F800004_hFC20 = &D_800E2508_hFC20.w74[i];
                D_800E6474_hFC20 = i;
                pc = func_800B5AD0_hFC20(i, 2);
                D_1F800004_hFC20->w228 = pc;
                if (D_800E14B8_hFC20[pc] == 0) {
                    D_1F800004_hFC20->w38 |= 8;
                }
                pc = func_800B5AD0_hFC20(i, 3);
                D_1F800004_hFC20->w228 = pc;
                if (D_800E14B8_hFC20[pc] == 0) {
                    D_1F800004_hFC20->w38 |= 4;
                }
                D_1F800004_hFC20->w228 = func_800B5AD0_hFC20(i, 0);
                D_800E6478_hFC20 = 0;
                D_800E6484_hFC20 = 1;
                func_800CED44_hFC20(0xFFFF);
                D_1F800004_hFC20->w3C = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w3C;
                D_1F800004_hFC20->w40 = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w40;
                D_1F800004_hFC20->w44 = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w44;
                D_1F800004_hFC20->w5C = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w5C;
                D_1F800004_hFC20->w60 = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w60;
                D_1F800004_hFC20->w64 = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w64;
                D_1F800004_hFC20->w7C = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w7C;
                D_1F800004_hFC20->w80 = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].w80;
                D_1F800004_hFC20->hF8 = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].hF8;
                D_1F800004_hFC20->hFA = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].hFA;
                D_1F800004_hFC20->hFC = D_800E2508_hFC20.w74[D_800E3A50_hFC20.h21C].hFC;
                D_800E6484_hFC20 = 0;
                break;
            }
        }
        D_800E6478_hFC20 = s78;
        D_1F800004_hFC20 = sv;
        sv->w228 = s228;
        D_800E6474_hFC20 = s74;
    }
}

u8 *func_8003D8F4(s32, s32, s32);
void func_8009552C(void *, u8 *, u8 *);
u8 *func_800C0048(void *arg0, s32 arg1) {
    u8 *p = func_8003D8F4(0x1000, arg1, 2);
    func_8009552C(arg0, p, p + 0x1000);
    return p;
}

typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; s32 m0; s32 m1; s16 hE0; u8 p2[0xF6 - 0xE2]; s16 hF6; u8 p2b[0xFE - 0xF8]; s16 hFE; u8 p3[0x116 - 0x100]; s16 h116; u8 p4[0x25E - 0x118]; s16 h25E; u8 p5[0x264 - 0x260]; s16 h264; u8 p6[0x26D - 0x266]; u8 b26D; u8 b26E; u8 b26F; u32 f270; u32 f274; } A_c00;
typedef struct { s32 f0; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } R_c00;
extern R_c00 D_800E5598_c00[] asm("D_800E5598");
extern R_c00 D_800E5050_c00[] asm("D_800E5050");
extern A_c00 *D_800A1258_c00 asm("D_800A1258");
extern s32 D_8007E6C0_c00[] asm("D_8007E6C0");
void func_800C008C(A_c00 *a, s32 idx) {
    R_c00 *r;
    s32 m;
    m = func_800C0048(D_800E5598_c00[idx].f0, 0);
    a->m0 = m;
    func_800961A4(m, 0x200);
    func_800961E4(a->m0, 1, 0, D_800E5598_c00[idx].h8, D_800E5598_c00[idx].hA);
    func_80096238(a->m0, D_800E5598_c00[idx].hC, D_800E5598_c00[idx].hE);
    func_8009635C(a->m0, func_800B74B0((u8 *)a, a->hE0), 0);
    func_80096888(a->m0);
    func_80094140(a->m0);
    D_800A1258_c00 = a;
    func_80094318(a->m0);
    func_800BFBC4(a->m0, (u8 *)a);
    a->hF6 = -1;
    a->b26D = 0;
    a->f274 |= 0x100;
    a->f38 &= ~0x4000;
    a->h116 = D_8007E6C0_c00[idx];
    a->hFE = D_8007E6C0_c00[idx];
    if ((a->f270 >> 11) & 1) {
        if (!((a->f270 >> 28) & 1)) {
            m = func_800C0048(D_800E5598_c00[idx].f0, 0);
            a->m1 = m;
            func_800961A4(m, 0x200);
            func_800961E4(a->m1, 1, 0, D_800E5598_c00[idx].h8, D_800E5598_c00[idx].hA);
            func_80096238(a->m1, D_800E5598_c00[idx].hC, D_800E5598_c00[idx].hE);
        } else {
            m = func_800954BC(D_800E5050_c00[a->h264].f0, 0);
            a->m1 = m;
            func_800961A4(m, 0x200);
            func_800961E4(a->m1, 1, 0, D_800E5050_c00[a->h264].h8, D_800E5050_c00[a->h264].hA);
            func_80096238(a->m1, D_800E5050_c00[a->h264].hC, D_800E5050_c00[a->h264].hE);
        }
        func_80096190(a->m1, a->h25E);
        func_8009635C(a->m1, func_800B74B0((u8 *)a, a->hE0), 0);
        func_80096888(a->m1);
        func_80094140(a->m1);
        D_800A1258_c00 = a;
        func_80094318(a->m1);
    }
}

typedef struct { s32 b[0x2200]; } BIG_c02;
typedef struct { BIG_c02 *p; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } E_c02;
typedef struct { u8 b[0x278]; } A_c02;
extern E_c02 D_800E5598_c02[] asm("D_800E5598");
extern BIG_c02 *D_8007E6D8_c02[] asm("D_8007E6D8");
extern s32 D_8007E778_c02[] asm("D_8007E778");
extern s32 D_800E647C_c02 asm("D_800E647C");
extern s32 D_800724F0_c02[] asm("D_800724F0");
extern A_c02 *D_800E257C_c02 asm("D_800E257C");
extern u8 D_800E5464_c02 asm("D_800E5464");
s32 func_80044EE0_c02(s32) asm("func_80044EE0");
void func_800C02EC(void) {
    s32 n;
    s32 m;
    if (func_80044EE0_c02(1) == 0) {
        func_80044EE0_c02(0);
        func_800C0658(D_800E647C_c02);
        *D_800E5598_c02[D_800E647C_c02].p = *D_8007E6D8_c02[D_800E647C_c02];
        func_8003D504((s32)D_8007E6D8_c02[D_800E647C_c02]);
        func_800A54D4(D_8007E778_c02[D_800E647C_c02], D_800E5598_c02[D_800E647C_c02].h8, D_800E5598_c02[D_800E647C_c02].hA, D_800E5598_c02[D_800E647C_c02].hC, D_800E5598_c02[D_800E647C_c02].hE);
        func_8003D504(D_8007E778_c02[D_800E647C_c02]);
        func_800C08AC(D_800E647C_c02);
        *(s32 *)(D_1F800004 + 0x228) -= 5;
        n = func_800BAA90(func_800B5C1C(1));
        if (n != 0xFF) {
            m = func_800BAA38(n);
            if (m != -1 && D_800724F0_c02[m] != 0xFF) {
                func_800C008C(&D_800E257C_c02[D_800724F0_c02[m]], m);
            }
        }
        {
            s32 *pp = (s32 *)(D_1F800004 + 0x228);
            s32 pc = *pp;
            D_800E5464_c02 = 0;
            *pp = pc + 6;
        }
    } else {
        D_800E6480 = 1;
    }
}

typedef struct { s32 w[0x2200]; } S88_h04D4;
typedef struct { S88_h04D4 *w0; s32 w4; s16 h8, hA, hC, hE; } Rm_h04D4;
typedef struct { u8 p[0x228]; s32 w228; } Gs_h04D4;
extern void func_800C04D4_h04D4(void) asm("func_800C04D4");
extern u8 D_800E546C_h04D4 asm("D_800E546C");
extern s32 func_80044EE0_h04D4(s32) asm("func_80044EE0");
extern s32 D_800E647C_h04D4 asm("D_800E647C");
extern S88_h04D4 *D_8007E6D8_h04D4[] asm("D_8007E6D8");
extern Rm_h04D4 D_800E5598_h04D4[] asm("D_800E5598");
extern void func_8003D504_h04D4(void *) asm("func_8003D504");
extern void func_800A54D4_h04D4(void *, s32, s32, s32, s32) asm("func_800A54D4");
extern void *D_8007E778_h04D4[] asm("D_8007E778");
extern void func_800C08AC_h04D4(s32) asm("func_800C08AC");
extern s32 D_800E6490_h04D4 asm("D_800E6490");
extern void func_800BFC20_h04D4(s32) asm("func_800BFC20");
extern void func_800B6C28_h04D4(void) asm("func_800B6C28");
extern Gs_h04D4 *D_1F800004_h04D4 asm("D_1F800004");
extern u8 D_800E5464_h04D4 asm("D_800E5464");
extern s32 D_800E6480_h04D4 asm("D_800E6480");
void func_800C04D4_h04D4(void) {
    if (D_800E546C_h04D4 != 0) {
        func_80044EE0_h04D4(0);
    }
    if (func_80044EE0_h04D4(1) == 0) {
        func_80044EE0_h04D4(0);
        *D_800E5598_h04D4[D_800E647C_h04D4].w0 = *D_8007E6D8_h04D4[D_800E647C_h04D4];
        func_8003D504_h04D4(D_8007E6D8_h04D4[D_800E647C_h04D4]);
        func_800A54D4_h04D4(D_8007E778_h04D4[D_800E647C_h04D4], D_800E5598_h04D4[D_800E647C_h04D4].h8, D_800E5598_h04D4[D_800E647C_h04D4].hA, D_800E5598_h04D4[D_800E647C_h04D4].hC, D_800E5598_h04D4[D_800E647C_h04D4].hE);
        func_8003D504_h04D4(D_8007E778_h04D4[D_800E647C_h04D4]);
        func_800C08AC_h04D4(D_800E647C_h04D4);
        func_800BFC20_h04D4(D_800E6490_h04D4);
        func_800B6C28_h04D4();
        D_1F800004_h04D4->w228 += 1;
        D_800E5464_h04D4 = 0;
    } else {
        D_800E6480_h04D4 = 1;
    }
}

typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; s32 fD8; s32 fDC; s16 hE0; u8 p2[0xF4 - 0xE2]; s16 hF4; u8 p3[0x254 - 0xF6]; s32 f254; u8 p4[0x270 - 0x258]; u32 f270; u32 f274; } A_c06;
typedef struct { u8 p[0x70]; s32 n; A_c06 *a; } S_c06;
extern S_c06 D_800E2508_c06 asm("D_800E2508");
extern s32 D_800724F0_c06[] asm("D_800724F0");
void func_800C0658(s32 s) {
    s32 id = D_800724F0_c06[s];
    if (id == 0xFF) {
        return;
    }
    if (D_800E2508_c06.a[id].f38 & 0x4000) {
        return;
    }
    D_800E2508_c06.a[id].hF4 = D_800E2508_c06.a[id].hE0;
    D_800E2508_c06.a[id].f274 |= 0x100;
    if ((D_800E2508_c06.a[id].f270 >> 12) & 1) {
        func_8009635C(D_800E2508_c06.a[id].fD8, func_800B74B0((u8 *)&D_800E2508_c06.a[id], D_800E2508_c06.a[id].hE0), 0);
        func_80096888(D_800E2508_c06.a[id].fD8);
        func_80097800(D_800E2508_c06.a[id].fD8);
    }
    func_80095578(D_800E2508_c06.a[id].fD8);
    if ((D_800E2508_c06.a[id].f270 >> 11) & 1) {
        if ((D_800E2508_c06.a[id].f270 >> 12) & 1) {
            func_8009635C(D_800E2508_c06.a[id].fDC, func_800B74B0((u8 *)&D_800E2508_c06.a[id], D_800E2508_c06.a[id].hE0), 0);
            func_80096888(D_800E2508_c06.a[id].fDC);
            func_80097800(D_800E2508_c06.a[id].fDC);
        }
        func_80095578(D_800E2508_c06.a[id].fDC);
    }
    if ((D_800E2508_c06.a[id].f270 >> 12) & 1) {
        func_8003D504(D_800E2508_c06.a[id].f254);
    }
    D_800E2508_c06.a[id].f270 &= ~0x1000;
    D_800E2508_c06.a[id].f38 |= 0x4000;
}

typedef struct { s32 a; u8 p[6]; u16 h; s32 c; } S800E5598;
extern S800E5598 D_800E5598[];
void func_80094C38(s32);
void func_80095E18(s32, s32, u16);
void func_800C08AC(s32 arg0) {
    func_80094C38(D_800E5598[arg0].a);
    func_80095E18(D_800E5598[arg0].a, 0, D_800E5598[arg0].h);
}

void func_80095F9C(s32, s32, u16);
void func_80094CD8(s32);
void func_800C08F4(s32 arg0) {
    func_80095F9C(D_800E5598[arg0].a, 0, D_800E5598[arg0].h);
    func_80094CD8(D_800E5598[arg0].a);
}

typedef struct { s32 w[0x2200]; } Big_c09;
typedef struct { Big_c09 *p; s32 f4; s16 f8, fA, fC, fE; } E_c09;
extern E_c09 D_800E5598_c09[] asm("D_800E5598");
void func_800D6C18(s32, s32, s32, s32, s32, s32);
void func_800C093C(s32 a, s32 b) {
    if (D_8007E6C0[a] != 0xFF) {
        func_800C08F4(a);
    }
    if (D_8007E6C0[b] != 0xFF) {
        func_800C08F4(b);
        *D_800E5598_c09[a].p = *D_800E5598_c09[b].p;
        func_800D6C18(D_800E5598_c09[b].f8, D_800E5598_c09[b].fA, 0x40, 0x80, D_800E5598_c09[a].f8, D_800E5598_c09[a].fA);
        func_800D6C18(D_800E5598_c09[b].fC, D_800E5598_c09[b].fE, 0x100, 1, D_800E5598_c09[a].fC, D_800E5598_c09[a].fE);
        func_800C08AC(a);
    }
}

typedef struct { s32 b[0x2200]; } BIG_c0a;
typedef struct { BIG_c0a *p; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } E_c0a;
extern E_c0a D_800E5598_c0a[] asm("D_800E5598");
void func_800C0A78(s32 a, s32 b) {
    s32 buf;
    buf = func_8003D8F4(0x4000, 0, 2);
    func_800D6C58(D_800E5598_c0a[b].h8, D_800E5598_c0a[b].hA, 0x40, 0x80, buf);
    func_800D6C18(D_800E5598_c0a[a].h8, D_800E5598_c0a[a].hA, 0x40, 0x80, D_800E5598_c0a[b].h8, D_800E5598_c0a[b].hA);
    func_800D6C94(D_800E5598_c0a[a].h8, D_800E5598_c0a[a].hA, 0x40, 0x80, buf);
    func_800D6C58(D_800E5598_c0a[b].hC, D_800E5598_c0a[b].hE, 0x100, 1, buf);
    func_800D6C18(D_800E5598_c0a[a].hC, D_800E5598_c0a[a].hE, 0x100, 1, D_800E5598_c0a[b].hC, D_800E5598_c0a[b].hE);
    func_800D6C94(D_800E5598_c0a[a].hC, D_800E5598_c0a[a].hE, 0x100, 1, buf);
    func_8003D504(buf);
    buf = func_8003D8F4(0x8800, 0, 2);
    *(BIG_c0a *)buf = *D_800E5598_c0a[b].p;
    *D_800E5598_c0a[b].p = *D_800E5598_c0a[a].p;
    *D_800E5598_c0a[a].p = *(BIG_c0a *)buf;
    func_8003D504(buf);
}

typedef struct { u8 p[0xF4]; s16 hF4; u8 p1[0x16E]; s16 h264; u8 p2[0xA]; u32 f0 : 28, f28 : 1, f29 : 3; u32 w274; } Pe_h0C98;
typedef struct { u8 p[0x58]; s32 w58, w5C, w60, w64; u8 p1[0xC]; Pe_h0C98 *w74; u8 p2[0x20]; s32 w98; } Es_h0C98;
typedef struct { u8 p[0x2310]; u16 h2310[0xB8], h2480[3]; } Bg_h0C98;
extern void func_800C0C98_h0C98(s32, s32) asm("func_800C0C98");
extern s32 D_8007E6C0_h0C98[] asm("D_8007E6C0");
extern Bg_h0C98 D_8006EBC8_h0C98 asm("D_8006EBC8");
extern u16 D_800E57A0_h0C98[] asm("D_800E57A0");
extern void func_800C08F4_h0C98(s32) asm("func_800C08F4");
extern void func_800C0A78_h0C98(s32, s32) asm("func_800C0A78");
extern void func_800C08AC_h0C98(s32) asm("func_800C08AC");
extern s32 D_800724F0_h0C98[] asm("D_800724F0");
extern Es_h0C98 D_800E2508_h0C98 asm("D_800E2508");
void func_800C0C98_h0C98(s32 a, s32 b) {
    s32 t;
    u16 h;

    if (D_8007E6C0_h0C98[b] != 0xFF) {
        h = D_8006EBC8_h0C98.h2310[a + 0xB8];
        D_8006EBC8_h0C98.h2310[a + 0xB8] = D_8006EBC8_h0C98.h2310[b + 0xB8];
        D_8006EBC8_h0C98.h2310[b + 0xB8] = h;
        D_800E57A0_h0C98[0xB8] = D_8006EBC8_h0C98.h2480[0];
        D_800E57A0_h0C98[0xB9] = D_8006EBC8_h0C98.h2480[1];
        D_800E57A0_h0C98[0xBA] = D_8006EBC8_h0C98.h2480[2];
        func_800C08F4_h0C98(b);
        func_800C08F4_h0C98(a);
        func_800C0A78_h0C98(b, a);
        func_800C08AC_h0C98(a);
        func_800C08AC_h0C98(b);
        t = D_800E2508_h0C98.w74[D_800724F0_h0C98[b]].h264;
        D_800E2508_h0C98.w74[D_800724F0_h0C98[b]].h264 = D_800E2508_h0C98.w74[D_800724F0_h0C98[a]].h264;
        D_800E2508_h0C98.w74[D_800724F0_h0C98[a]].h264 = t;
        t = D_800E2508_h0C98.w74[D_800724F0_h0C98[b]].f28;
        D_800E2508_h0C98.w74[D_800724F0_h0C98[b]].f28 = D_800E2508_h0C98.w74[D_800724F0_h0C98[a]].f28;
        D_800E2508_h0C98.w74[D_800724F0_h0C98[a]].f28 = t;
    }
}

typedef struct { u8 p[0x38]; u32 f38; u8 q[0x278 - 0x3C]; } S800E257Cd;
void func_800AFBD0(s32, s32);
void func_800C0E84(s32 arg0) {
    if (D_800724F0[arg0] != 0xFF) {
        func_800AFBD0(D_800724F0[arg0], 1);
        ((S800E257Cd *)D_800E257C)[D_800724F0[arg0]].f38 |= 0x10;
        D_800724F0[arg0] = 0xFF;
    }
}

typedef struct { u8 p0[0x3C]; s32 f3C; s32 f40; s32 f44; u8 p1[0x7C - 0x48]; s32 f7C; s32 f80; u8 p2[0xF8 - 0x84]; u16 hF8; u16 hFA; u16 hFC; u8 p3[0x278 - 0xFE]; } A_c0f;
typedef struct { u8 p[0x70]; s32 n; A_c0f *a; } S_c0f;
extern S_c0f D_800E2508_c0f asm("D_800E2508");
extern s32 D_800724F0_c0f[] asm("D_800724F0");
void func_800C0F08(s32 a, s32 b) {
    if (b == 0xFF || a == 0xFF) {
        return;
    }
    D_800E2508_c0f.a[D_800724F0_c0f[a]].f3C = D_800E2508_c0f.a[D_800724F0_c0f[b]].f3C;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].f40 = D_800E2508_c0f.a[D_800724F0_c0f[b]].f40;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].f44 = D_800E2508_c0f.a[D_800724F0_c0f[b]].f44;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].f7C = D_800E2508_c0f.a[D_800724F0_c0f[b]].f7C;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].f80 = D_800E2508_c0f.a[D_800724F0_c0f[b]].f80;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].hF8 = D_800E2508_c0f.a[D_800724F0_c0f[b]].hF8;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].hFA = D_800E2508_c0f.a[D_800724F0_c0f[b]].hFA;
    D_800E2508_c0f.a[D_800724F0_c0f[a]].hFC = D_800E2508_c0f.a[D_800724F0_c0f[b]].hFC;
}

typedef struct { u8 p[0x278]; } Ob_h1160;
typedef struct { u8 p[0x74]; Ob_h1160 *w74; } Gl_h1160;
typedef struct { u8 p[0x228]; s32 w228; } Sc_h1160;
extern void func_800C1160_h1160(void) asm("func_800C1160");
extern Sc_h1160 *D_1F800004_h1160 asm("D_1F800004");
extern u8 *D_800E14B8_h1160 asm("D_800E14B8");
extern s32 D_800E6480_h1160 asm("D_800E6480");
extern Gl_h1160 D_800E2508_h1160 asm("D_800E2508");
extern u8 D_800E5464_h1160 asm("D_800E5464");
extern u8 D_800E546C_h1160 asm("D_800E546C");
extern s32 D_8007E6C0_h1160[] asm("D_8007E6C0");
extern s32 D_800724F0_h1160[] asm("D_800724F0");
extern s32 func_800BAA90_h1160(s32) asm("func_800BAA90");
extern s32 func_800BAA38_h1160(s32) asm("func_800BAA38");
extern void func_800C093C_h1160(s32, s32) asm("func_800C093C");
extern void func_800C08F4_h1160(s32) asm("func_800C08F4");
extern void DrawSync_h1160(s32) asm("DrawSync");
extern void func_800C0658_h1160(s32) asm("func_800C0658");
extern void func_800C0E84_h1160(s32) asm("func_800C0E84");
extern void func_800C008C_h1160(Ob_h1160 *, s32) asm("func_800C008C");
extern void func_800C0F08_h1160(s32, s32) asm("func_800C0F08");
void func_800C1160_h1160(void) {
    s32 n;
    s32 *q;

    if (D_800E5464_h1160 == 0) {
        n = func_800BAA38_h1160(func_800BAA90_h1160(D_800E14B8_h1160[D_1F800004_h1160->w228 + 1]));
        if (D_800E546C_h1160 != 0) {
            switch (n) {
            case 0:
                func_800C093C_h1160(0, 1);
                D_8007E6C0_h1160[0] = D_8007E6C0_h1160[1];
                D_8007E6C0_h1160[1] = 0xFF;
                func_800C093C_h1160(1, 2);
                D_8007E6C0_h1160[1] = D_8007E6C0_h1160[2];
                D_8007E6C0_h1160[2] = 0xFF;
                break;
            case 1:
                func_800C093C_h1160(1, 2);
                D_8007E6C0_h1160[1] = D_8007E6C0_h1160[2];
                D_8007E6C0_h1160[2] = 0xFF;
                break;
            case 2:
                func_800C08F4_h1160(2);
                D_8007E6C0_h1160[2] = 0xFF;
                break;
            }
        } else if (n != -1) {
            DrawSync_h1160(0);
            q = D_800724F0_h1160;
            switch (n) {
            case 0:
                func_800C0658_h1160(0);
                func_800C0658_h1160(1);
                func_800C0658_h1160(2);
                func_800C093C_h1160(0, 1);
                D_8007E6C0_h1160[0] = D_8007E6C0_h1160[1];
                D_8007E6C0_h1160[1] = 0xFF;
                func_800C093C_h1160(1, 2);
                D_8007E6C0_h1160[1] = D_8007E6C0_h1160[2];
                D_8007E6C0_h1160[2] = 0xFF;
                if (q[1] == 0xFF) {
                    func_800C0E84_h1160(0);
                } else {
                    func_800C008C_h1160(&D_800E2508_h1160.w74[q[0]], 0);
                    if (q[2] == 0xFF) {
                        func_800C0E84_h1160(1);
                    } else {
                        func_800C008C_h1160(&D_800E2508_h1160.w74[q[1]], 1);
                        func_800C0F08_h1160(1, 2);
                        func_800C0E84_h1160(2);
                    }
                }
                break;
            case 1:
                func_800C0658_h1160(1);
                func_800C0658_h1160(2);
                func_800C093C_h1160(1, 2);
                D_8007E6C0_h1160[1] = D_8007E6C0_h1160[2];
                D_8007E6C0_h1160[2] = 0xFF;
                if (q[2] == 0xFF) {
                    func_800C0E84_h1160(1);
                } else {
                    func_800C008C_h1160(&D_800E2508_h1160.w74[q[1]], 1);
                    func_800C0F08_h1160(1, 2);
                    func_800C0E84_h1160(2);
                }
                break;
            case 2:
                func_800C0658_h1160(2);
                func_800C08F4_h1160(2);
                D_8007E6C0_h1160[2] = 0xFF;
                func_800C0E84_h1160(2);
                break;
            }
        }
        D_1F800004_h1160->w228 += 2;
    } else {
        D_800E6480_h1160 = 1;
    }
}

typedef struct { u8 p[0xC]; u8 c; u8 q; } R14_c14;
typedef struct { u8 p[0x80]; s32 f80; u8 q[0x278 - 0x84]; } A278_c14;
typedef struct { u8 p[0x5C]; R14_c14 *r; u8 q[0x74 - 0x60]; A278_c14 *a; } S2508_c14;
extern S2508_c14 D_800E2508_c14 asm("D_800E2508");
void func_800C14A8(void) {
    s32 i = func_800C6BA4(1);
    if (i != 0xFF && func_800B5C1C(2) == D_800E2508_c14.r[D_800E2508_c14.a[i].f80].c) {
        *(s32 *)(D_1F800004 + 0x228) += 6;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(4);
    }
}

typedef struct { u8 p[0x3E]; s16 h3E; u8 q[2]; s16 h42; u8 r[2]; s16 h46; u8 s[0x278 - 0x48]; } A_c15;
extern A_c15 *D_800E257C_c15 asm("D_800E257C");
typedef struct { u8 p[0x3E]; s16 h3E; u8 q[2]; s16 h42; u8 r[2]; s16 h46; u8 s[0x228 - 0x48]; s32 pc; } C_c15;
extern C_c15 *D_1F800004_c15 asm("D_1F800004");
s32 func_800AF46C(s32, s32, s32);
void func_800C1560(void) {
    s32 i = func_800C6BA4(1);
    if (i != 0xFF) {
        A_c15 *a = &D_800E257C_c15[i];
        C_c15 *c = D_1F800004_c15;
        s32 d = func_800AF46C(c->h3E - a->h3E, c->h42 - a->h42, c->h46 - a->h46);
        if (d < func_800B5C1C(2)) {
            D_1F800004_c15->pc += 6;
            return;
        }
    }
    D_1F800004_c15->pc = func_800B5BEC(4);
}

typedef struct { u8 p[0x3E]; s16 f3E; u8 q[2]; s16 f42; u8 r[2]; s16 f46; u8 s[0x278 - 0x48]; } A_c16;
extern A_c16 *D_800E257C_c16 asm("D_800E257C");
typedef struct { u8 p[0x3E]; s16 f3E; u8 q[2]; s16 f42; u8 r[2]; s16 f46; u8 s[0xFC - 0x48]; u16 fFC; u8 t[0x228 - 0xFE]; s32 pc; } C_c16;
extern C_c16 *D_1F800004_c16 asm("D_1F800004");
s32 func_800C6BA4(s32);
s32 func_80027684(s32, s32);
void func_800C162C(void) {
    s32 n = func_800C6BA4(1);
    if (n != 0xFF) {
        A_c16 *a = &D_800E257C_c16[n];
        s32 d = func_800AF46C(D_1F800004_c16->f3E - a->f3E, D_1F800004_c16->f42 - a->f42, D_1F800004_c16->f46 - a->f46);
        if (d < func_800B5C1C(2)) {
            s32 ang, lim;
            s32 dx = a->f3E - D_1F800004_c16->f3E;
            ang = (-func_80027684(a->f46 - D_1F800004_c16->f46, dx) - 0x400) & 0xFFF;
            ang = (ang - D_1F800004_c16->fFC) & 0xFFF;
            lim = func_800B5C1C(4);
            if (ang < lim || (-lim & 0xFFF) < ang) {
                D_1F800004_c16->pc += 8;
                return;
            }
        }
    }
    D_1F800004_c16->pc = func_800B5BEC(6);
}

void func_800C1768(void) {
    s32 v = func_800B5C1C(1);
    D_800E3A50_5C.f[v >> 5] &= ~(1 << (v & 0x1F));
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800C17D0(void) {
    s32 v = func_800B5C1C(1);
    D_800E3A50_5C.f[v >> 5] |= 1 << (v & 0x1F);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800C1834(void) {
    if (D_800E5458 == 1) {
        D_800E6480 = 1;
        return;
    }
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { u8 p[8]; s32 w8, wC; u8 p1[8]; s32 w18, w1C, w20; u16 h24; u8 p2[2]; s16 h28, h2A, h2C, h2E, h30, h32, h34, h36; } E57_h1870;
typedef struct { u8 p[0x228]; s32 w228; } Gs_h1870;
extern void func_800C1870_h1870(void) asm("func_800C1870");
extern s32 func_800BDC54_h1870(void) asm("func_800BDC54");
extern s32 D_800E6480_h1870 asm("D_800E6480");
extern s32 D_800E6738_h1870 asm("D_800E6738");
extern s32 D_800E6760_h1870 asm("D_800E6760");
extern s32 func_800B5C1C_h1870(s32) asm("func_800B5C1C");
extern E57_h1870 D_800E5760_h1870 asm("D_800E5760");
extern u8 D_8006B47A_h1870 asm("D_8006B47A");
extern s32 D_800E1E6C_h1870[] asm("D_800E1E6C");
extern s32 D_800E20AC_h1870[] asm("D_800E20AC");
extern s32 D_800E66EC_h1870 asm("D_800E66EC");
extern u8 D_800E5458_h1870 asm("D_800E5458");
extern Gs_h1870 *D_1F800004_h1870 asm("D_1F800004");
void func_800C1870_h1870(void) {
    s32 r, n, k;

    if (func_800BDC54_h1870() == -1) {
        D_800E6480_h1870 = 1;
        return;
    }
    D_800E6738_h1870 = 1;
    D_800E6760_h1870 = 1;
    r = func_800B5C1C_h1870(1);
    D_800E5760_h1870.wC = n = r & 0xFF;
    k = n * 6;
    D_800E5760_h1870.h2A = 1;
    if (D_8006B47A_h1870 == 1) {
        D_800E5760_h1870.w18 = D_800E1E6C_h1870[k];
        D_800E5760_h1870.w1C = D_800E1E6C_h1870[k + 1];
        D_800E5760_h1870.w20 = D_800E1E6C_h1870[k + 2];
        D_800E5760_h1870.h24 = D_800E1E6C_h1870[k + 3];
        D_800E5760_h1870.w8 = D_800E1E6C_h1870[k + 4];
        D_800E5760_h1870.h36 = D_800E1E6C_h1870[k + 5];
    } else {
        D_800E5760_h1870.w18 = D_800E20AC_h1870[k];
        D_800E5760_h1870.w1C = D_800E20AC_h1870[k + 1];
        D_800E5760_h1870.w20 = D_800E20AC_h1870[k + 2];
        D_800E5760_h1870.h24 = D_800E20AC_h1870[k + 3];
        D_800E5760_h1870.w8 = D_800E20AC_h1870[k + 4];
        D_800E5760_h1870.h36 = D_800E20AC_h1870[k + 5];
    }
    if (D_800E5760_h1870.h24 == 3) {
        D_800E6760_h1870 = 2;
        D_800E5760_h1870.h24 = 0;
        D_800E66EC_h1870 = 0;
    }
    if (D_800E5760_h1870.h24 == 4) {
        D_800E6760_h1870 = 2;
        D_800E5760_h1870.h24 = 0;
        D_800E66EC_h1870 = 1;
    }
    D_800E5760_h1870.h28 = r >> 8;
    D_800E5760_h1870.h2C = 0;
    D_800E5760_h1870.h2E = 0;
    D_800E5760_h1870.h32 = 0;
    D_800E5458_h1870 = 1;
    if (D_800E5760_h1870.h34 != 0) {
        D_800E5760_h1870.h2C = 8;
    }
    D_1F800004_h1870->w228 += 3;
}

typedef struct { u8 p[8]; s32 w8, wC; u8 p1[8]; s32 w18, w1C, w20; u16 h24; u8 p2[2]; s16 h28, h2A, h2C, h2E, h30, h32, h34, h36; } E57_h1A54;
typedef struct { u8 p[0x228]; s32 w228; } Gs_h1A54;
extern void func_800C1A54_h1A54(void) asm("func_800C1A54");
extern s32 func_800BDC54_h1A54(void) asm("func_800BDC54");
extern s32 D_800E6480_h1A54 asm("D_800E6480");
extern s32 D_800E6738_h1A54 asm("D_800E6738");
extern s32 D_800E6760_h1A54 asm("D_800E6760");
extern s32 func_800B5C1C_h1A54(s32) asm("func_800B5C1C");
extern E57_h1A54 D_800E5760_h1A54 asm("D_800E5760");
extern u8 D_8006B47A_h1A54 asm("D_8006B47A");
extern s32 D_800E1E6C_h1A54[] asm("D_800E1E6C");
extern s32 D_800E20AC_h1A54[] asm("D_800E20AC");
extern s32 D_800E66EC_h1A54 asm("D_800E66EC");
extern u8 D_800E5458_h1A54 asm("D_800E5458");
extern Gs_h1A54 *D_1F800004_h1A54 asm("D_1F800004");
void func_800C1A54_h1A54(void) {
    s32 r, n, k;

    if (func_800BDC54_h1A54() == -1) {
        D_800E6480_h1A54 = 1;
        return;
    }
    D_800E6738_h1A54 = 1;
    D_800E6760_h1A54 = 1;
    D_800E5760_h1A54.w8 = D_800E5760_h1A54.wC = n = func_800B5C1C_h1A54(1) & 0xFF;
    k = n * 6;
    D_800E5760_h1A54.h2A = 1;
    if (D_8006B47A_h1A54 == 1) {
        D_800E5760_h1A54.w18 = D_800E1E6C_h1A54[k];
        D_800E5760_h1A54.w1C = D_800E1E6C_h1A54[k + 1];
        D_800E5760_h1A54.w20 = D_800E1E6C_h1A54[k + 2];
        D_800E5760_h1A54.h24 = D_800E1E6C_h1A54[k + 3];
        D_800E5760_h1A54.w8 = D_800E1E6C_h1A54[k + 4];
        D_800E5760_h1A54.h36 = D_800E1E6C_h1A54[k + 5];
    } else {
        D_800E5760_h1A54.w18 = D_800E20AC_h1A54[k];
        D_800E5760_h1A54.w1C = D_800E20AC_h1A54[k + 1];
        D_800E5760_h1A54.w20 = D_800E20AC_h1A54[k + 2];
        D_800E5760_h1A54.h24 = D_800E20AC_h1A54[k + 3];
        D_800E5760_h1A54.w8 = D_800E20AC_h1A54[k + 4];
        D_800E5760_h1A54.h36 = D_800E20AC_h1A54[k + 5];
    }
    D_800E5760_h1A54.h2E = 0;
    D_800E5760_h1A54.h32 = 0;
    r = func_800B5C1C_h1A54(3);
    D_800E5760_h1A54.h28 = r & 3;
    D_800E5458_h1A54 = 1;
    D_800E5760_h1A54.h2C = r;
    if (D_800E5760_h1A54.h24 == 3) {
        D_800E6760_h1A54 = 2;
        D_800E5760_h1A54.h24 = 0;
        D_800E66EC_h1A54 = 0;
    }
    if (D_800E5760_h1A54.h24 == 4) {
        D_800E6760_h1A54 = 2;
        D_800E5760_h1A54.h24 = 0;
        D_800E66EC_h1A54 = 1;
    }
    if (D_800E5760_h1A54.h34 != 0) {
        D_800E5760_h1A54.h2C = r | 8;
    }
    D_1F800004_h1A54->w228 += 5;
}

typedef struct { u8 p[0x6C]; s32 f6C; s32 f70; s32 f74; u8 q[0x278 - 0x78]; } A_c1c;
extern A_c1c *D_800E257C_c1c asm("D_800E257C");
s32 func_800C6BA4(s32);
void func_800C1C28(void) {
    s32 a = func_800C6BA4(2);
    if (a != 0xFF) {
        if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] & 1) {
            D_800E257C_c1c[a].f6C = func_800B5C1C(3);
        }
        if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] & 2) {
            D_800E257C_c1c[a].f70 = func_800B5C1C(3);
        }
        if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] & 4) {
            D_800E257C_c1c[a].f74 = func_800B5C1C(3);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x10E]; s16 h10E; u8 q[0x278 - 0x110]; } S800E257Cf;
void func_800C1D88(void) {
    s32 v = func_800C6BA4(4);
    if (v != 0xFF) {
        ((S800E257Cf *)D_800E257C)[v].h10E = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800C1E20(void) {
    *(s16 *)(D_1F800004 + 0x10E) = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

extern s16 D_800E3C72;
void func_800C1E7C(void) {
    D_800E3C72 = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800C1EBC(void) {
    *(s16 *)(D_1F800004 + 0xD0) = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0xD2) = func_800B5C1C(3);
    *(s16 *)(D_1F800004 + 0xD4) = func_800B5C1C(5);
    *(s16 *)(D_1F800004 + 0xD6) = func_800B5C1C(7);
    *(s32 *)(D_1F800004 + 0xCC) = func_800B5C1C(9);
    *(s32 *)(D_1F800004 + 0x228) += 0xB;
}

typedef struct { u8 p0[0x268]; s32 f268; s32 f26C; s32 f270; s32 f274; s16 h278; u8 p1[0x284 - 0x27A]; s16 h284; s16 h286; s16 h288; s16 h28A; u8 p2[0x6CC - 0x28C]; u32 f6CC; } E_c1f;
typedef struct { s16 h0; s16 h2; } P_c1f;
extern E_c1f D_800E3A50_c1f asm("D_800E3A50");
extern P_c1f *D_800E39E4_c1f asm("D_800E39E4");
void func_800C1F3C(void) {
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 a;
    s32 b;
    D_800E3A50_c1f.f6CC |= 1;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        i = func_800C6BA4(2);
        if (i != 0xFF) {
            func_800ABDFC(i, &x, &y, 0);
            y = 0x78 - y;
            x = 0xA0 - x;
            if (!((D_800E3A50_c1f.f6CC >> 8) & 1)) {
                if (D_800E3A50_c1f.h284 < x) {
                    x = D_800E3A50_c1f.h284;
                }
                if (x < D_800E3A50_c1f.h286) {
                    x = D_800E3A50_c1f.h286;
                }
                if (D_800E3A50_c1f.h288 < y) {
                    y = D_800E3A50_c1f.h288;
                }
                if (y < D_800E3A50_c1f.h28A) {
                    y = D_800E3A50_c1f.h28A;
                }
            }
            x <<= 16;
            y <<= 16;
            n = func_800B5C1C(3);
            if (n == 0) {
                D_800E3A50_c1f.f268 = x;
                D_800E3A50_c1f.f26C = y;
                *(s32 *)(D_1F800004 + 0x228) += 7;
            } else {
                a = D_800E39E4_c1f->h0 << 16;
                b = D_800E39E4_c1f->h2 << 16;
                D_800E3A50_c1f.f268 = a;
                D_800E3A50_c1f.f26C = b;
                if (n == 0x7FFF) {
                    n = func_800AF4B4((x - a) >> 16, (y - b) >> 16);
                }
                D_800E3A50_c1f.h278 = n;
                D_800E3A50_c1f.f270 = (x - a) / n + 1;
                D_800E3A50_c1f.f274 = (y - b) / n + 1;
                *(s32 *)(D_1F800004 + 0x228) += 5;
            }
        } else {
            *(s32 *)(D_1F800004 + 0x228) += 7;
        }
    } else if (D_800E3A50_c1f.h278 < 0) {
        D_800E3A50_c1f.f274 = 0;
        D_800E3A50_c1f.f270 = 0;
        *(s32 *)(D_1F800004 + 0x228) += 2;
    } else {
        D_800E3A50_c1f.f268 += D_800E3A50_c1f.f270;
        D_800E3A50_c1f.f26C += D_800E3A50_c1f.f274;
    }
    D_800E3A50_c1f.h278--;
    D_800E6480 = 1;
}

typedef struct { u8 p0[0x21C]; s16 h21C; u8 p1[0x264 - 0x21E]; s32 f264; s32 f268; s32 f26C; s32 f270; s32 f274; s16 h278; u8 p2[0x6CC - 0x27A]; u32 f6CC; } E_c21;
typedef struct { s16 h0; s16 h2; } P_c21;
extern E_c21 D_800E3A50_c21 asm("D_800E3A50");
extern P_c21 *D_800E39E4_c21 asm("D_800E39E4");
void func_800C21E4(void) {
    s32 x;
    s32 y;
    s32 a;
    s32 b;
    s32 tx;
    s32 ty;
    s32 n;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        D_800E3A50_c21.f268 = a = D_800E39E4_c21->h0 << 16;
        D_800E3A50_c21.f26C = b = D_800E39E4_c21->h2 << 16;
        D_800E3A50_c21.f6CC |= 1;
        func_800ABDFC(D_800E3A50_c21.h21C, &x, &y, D_800E3A50_c21.f264);
        tx = (0xA0 - x) << 16;
        ty = (0x78 - y) << 16;
        n = func_800B5C1C(2);
        if (n == 0) {
            *(s32 *)(D_1F800004 + 0x228) += 6;
            D_800E3A50_c21.f274 = 0;
            D_800E3A50_c21.f270 = 0;
            D_800E3A50_c21.f6CC &= ~1;
            func_800AC01C(0);
        } else {
            if (n == 0x7FFF) {
                n = func_800AF4B4((tx - a) >> 16, (ty - b) >> 16);
            }
            D_800E3A50_c21.h278 = n;
            D_800E3A50_c21.f270 = (tx - a) / n + 1;
            D_800E3A50_c21.f274 = (ty - b) / n + 1;
            *(s32 *)(D_1F800004 + 0x228) += 4;
        }
    } else if (D_800E3A50_c21.h278 < 0) {
        D_800E3A50_c21.f274 = 0;
        D_800E3A50_c21.f270 = 0;
        D_800E3A50_c21.f6CC &= ~1;
        func_800AC01C(0);
        *(s32 *)(D_1F800004 + 0x228) += 2;
    } else {
        D_800E3A50_c21.f268 += D_800E3A50_c21.f270;
        D_800E3A50_c21.f26C += D_800E3A50_c21.f274;
    }
    D_800E3A50_c21.h278--;
    D_800E6480 = 1;
}

extern u8 D_8006B3F9;
void func_8002FE30(const char *, ...);
void func_800C2400(void) {
    s32 v = func_800B5B34(func_800B5BEC(1));
    if (D_8006B3F9 == 0) {
        func_8002FE30("DEBUG=%xh %d \n", v, v);
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

extern s32 D_800E4908;
void func_800B5B98(s32, s32);
void func_800C2468(void) {
    func_800B5B98(func_800B5BEC(1), D_800E4908);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800C24B4(void) {
    u16 v = func_800B5BEC(1);
    func_800B5B98(v, *(u16 *)(D_1F800004 + 0xFA) & 0xFFF);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0xFA]; u16 hFA; u16 hFC; u8 q[0x278 - 0xFE]; } S800E257Cg;
void func_800C250C(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        func_800B5B98(func_800B5BEC(2), ((S800E257Cg *)D_800E257C)[v].hFA & 0xFFF);
    } else {
        func_800B5B98(func_800B5BEC(2), 0);
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { u8 p[0x3E]; s16 h3E; u8 q[2]; s16 h42; u8 r[2]; s16 h46; u8 s[0x278 - 0x48]; } A_c25;
typedef struct { u8 p[0x74]; A_c25 *a; } S_c25;
extern S_c25 D_800E2508_c25 asm("D_800E2508");
void func_800C25AC(void) {
    s32 i = func_800C6BA4(1);
    if (i != 0xFF) {
        func_800B5B98(func_800B5BEC(2), D_800E2508_c25.a[i].h3E);
        func_800B5B98(func_800B5BEC(4), D_800E2508_c25.a[i].h46);
        func_800B5B98(func_800B5BEC(6), D_800E2508_c25.a[i].h42);
    } else {
        func_800B5B98(func_800B5BEC(2), 0);
        func_800B5B98(func_800B5BEC(4), 0);
        func_800B5B98(func_800B5BEC(6), 0);
    }
    *(s32 *)(D_1F800004 + 0x228) += 8;
}

typedef struct { s32 x, y, z, w; } V4_h26C4;
typedef struct { s16 x, y, z, w; } P8_h26C4;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_h26C4;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_h26C4 v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; s16 hE6; u8 p5[0xC]; s16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_h26C4 a118[8]; P8_h26C4 a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; s16 h230; u8 pA[0x1C]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_h26C4;
extern void func_800C26C4_h26C4(void) asm("func_800C26C4");
extern Tk_h26C4 *D_1F800004_h26C4 asm("D_1F800004");
extern u8 *D_800E14B8_h26C4 asm("D_800E14B8");
extern s32 D_800E6480_h26C4 asm("D_800E6480");
extern s32 D_800E6474_h26C4 asm("D_800E6474");
extern s32 func_800B65BC_h26C4(Tk_h26C4 *) asm("func_800B65BC");
extern s32 func_800B5C54_h26C4(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800AF46C_h26C4(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_h26C4(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_h26C4(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_h26C4(s32, s32, s32) asm("func_800B08D0");
extern void func_800B0FE4_h26C4(s32 *) asm("func_800B0FE4");
extern s32 func_80027684_h26C4(s32, s32) asm("func_80027684");
extern s32 func_80025114_h26C4(s32) asm("func_80025114");
extern s32 func_80025044_h26C4(s32) asm("func_80025044");
extern s32 SquareRoot0_h26C4(s32) asm("SquareRoot0");
extern void VectorNormal_h26C4(V4_h26C4 *, V4_h26C4 *) asm("VectorNormal");
extern s32 func_800B5C1C_h26C4(s32) asm("func_800B5C1C");
extern s32 func_800B054C_h26C4(s32, s32, s32) asm("func_800B054C");
extern s32 func_800B051C_h26C4(s32, s32, s32, s32) asm("func_800B051C");
void func_800C26C4_h26C4(void) {
    s32 n, x, y, z, k, g;

    switch (D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 1] & 3) {
    case 0:
        n = func_800B5C54_h26C4(6, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x20);
common:
        if (n == 0) {
            n = 1;
        }
        x = func_800B5C54_h26C4(2, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x80);
        z = func_800B5C54_h26C4(4, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x40);
        y = func_800B054C_h26C4(x, z, func_800B5C1C_h26C4(9));
        y = ((y << 16) - D_1F800004_h26C4->w40) / n;
        D_1F800004_h26C4->wB4 = -(n << 16);
        D_1F800004_h26C4->hBC = n;
        D_1F800004_h26C4->hBE = 0;
        D_1F800004_h26C4->wB4 += y;
        D_1F800004_h26C4->wAC = ((x << 16) - D_1F800004_h26C4->w3C) / (n + 1);
        D_1F800004_h26C4->wB0 = ((z << 16) - D_1F800004_h26C4->w44) / (n + 1);
        if (D_1F800004_h26C4->a118[D_1F800004_h26C4->w22C].hE == 0 && D_1F800004_h26C4->h24E != 0) {
            D_1F800004_h26C4->hFA = (-func_80027684_h26C4(((z << 16) - D_1F800004_h26C4->w44) >> 16, ((x << 16) - D_1F800004_h26C4->w3C) >> 16) & 0xFFF) | 0x8000;
        }
        D_1F800004_h26C4->w228 += 0xB;
        break;
    case 1:
        x = (func_800B5C54_h26C4(2, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x80) << 16) - D_1F800004_h26C4->w3C;
        z = (func_800B5C54_h26C4(4, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x40) << 16) - D_1F800004_h26C4->w44;
        n = func_800AF4B4_h26C4(x >> 16, z >> 16) / func_800B5C54_h26C4(6, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x20);
        goto common;
    case 2:
        x = func_800B5C54_h26C4(2, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x80);
        z = func_800B5C54_h26C4(4, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x40);
        n = func_800B054C_h26C4(x, z, func_800B5C1C_h26C4(9)) - ((s16 *)&D_1F800004_h26C4->w40)[1];
        z = -func_800B5C54_h26C4(6, D_800E14B8_h26C4[D_1F800004_h26C4->w228 + 8], 0x20);
        x = SquareRoot0_h26C4(z);
        g = z - n;
        if (g < 0) {
            n = x - SquareRoot0_h26C4(-g);
        } else {
            n = x + SquareRoot0_h26C4(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (D_1F800004_h26C4->hBE < D_1F800004_h26C4->hBC) {
            D_1F800004_h26C4->w3C += D_1F800004_h26C4->wAC;
            D_1F800004_h26C4->w44 += D_1F800004_h26C4->wB0;
            D_1F800004_h26C4->w40 += D_1F800004_h26C4->wB4;
            D_1F800004_h26C4->wB4 += 0x20000;
            D_1F800004_h26C4->h230 = func_800B051C_h26C4(((s16 *)&D_1F800004_h26C4->w3C)[1], ((s16 *)&D_1F800004_h26C4->w44)[1], ((s16 *)&D_1F800004_h26C4->w40)[1], (s32)&D_1F800004_h26C4->v5C);
            if (D_1F800004_h26C4->wB4 > 0 && D_1F800004_h26C4->hF4 != D_1F800004_h26C4->hE6) {
                D_1F800004_h26C4->hF4 = D_1F800004_h26C4->hE6;
                D_1F800004_h26C4->w274 |= 0x100;
            }
        } else {
            D_1F800004_h26C4->w3C = func_800B5C54_h26C4(-9, D_800E14B8_h26C4[D_1F800004_h26C4->w228 - 3], 0x80) << 16;
            D_1F800004_h26C4->w44 = func_800B5C54_h26C4(-7, D_800E14B8_h26C4[D_1F800004_h26C4->w228 - 3], 0x40) << 16;
            D_1F800004_h26C4->w40 = func_800B054C_h26C4(((s16 *)&D_1F800004_h26C4->w3C)[1], ((s16 *)&D_1F800004_h26C4->w44)[1], func_800B5C1C_h26C4(-2)) << 16;
            D_1F800004_h26C4->w228 += 2;
        }
        D_1F800004_h26C4->hBE++;
        break;
    }
    D_800E6480_h26C4 = 1;
}

typedef struct { s32 x, y, z, w; } V4_h2B6C;
typedef struct { s16 x, y, z, w; } P8_h2B6C;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_h2B6C;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_h2B6C v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; s16 hE6; u8 p5[0xC]; s16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_h2B6C a118[8]; P8_h2B6C a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_h2B6C;
extern void func_800C2B6C_h2B6C(void) asm("func_800C2B6C");
extern Tk_h2B6C *D_1F800004_h2B6C asm("D_1F800004");
extern u8 *D_800E14B8_h2B6C asm("D_800E14B8");
extern s32 D_800E6480_h2B6C asm("D_800E6480");
extern s32 D_800E6474_h2B6C asm("D_800E6474");
extern s32 func_800B65BC_h2B6C(Tk_h2B6C *) asm("func_800B65BC");
extern s32 func_800B5C54_h2B6C(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800AF46C_h2B6C(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_h2B6C(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_h2B6C(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_h2B6C(s32, s32, s32) asm("func_800B08D0");
extern void func_800B0FE4_h2B6C(s32 *) asm("func_800B0FE4");
extern s32 func_80027684_h2B6C(s32, s32) asm("func_80027684");
extern s32 func_80025114_h2B6C(s32) asm("func_80025114");
extern s32 func_80025044_h2B6C(s32) asm("func_80025044");
extern s32 SquareRoot0_h2B6C(s32) asm("SquareRoot0");
extern void VectorNormal_h2B6C(V4_h2B6C *, V4_h2B6C *) asm("VectorNormal");
void func_800C2B6C_h2B6C(void) {
    s32 n, x, y, z, k, g;

    D_1F800004_h2B6C->w38 |= 0x40;
    switch (D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 1] & 3) {
    case 0:
        n = func_800B5C54_h2B6C(8, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x10);
common:
        if (n == 0) {
            n = 1;
        }
        x = func_800B5C54_h2B6C(2, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x80);
        z = func_800B5C54_h2B6C(4, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x40);
        y = func_800B5C54_h2B6C(6, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x20);
        y = ((y << 16) - D_1F800004_h2B6C->w40) / n;
        D_1F800004_h2B6C->wB4 = -(n << 16);
        D_1F800004_h2B6C->hBC = n;
        D_1F800004_h2B6C->hBE = 0;
        D_1F800004_h2B6C->wB4 += y;
        D_1F800004_h2B6C->wAC = ((x << 16) - D_1F800004_h2B6C->w3C) / (n + 1);
        D_1F800004_h2B6C->wB0 = ((z << 16) - D_1F800004_h2B6C->w44) / (n + 1);
        if (D_1F800004_h2B6C->a118[D_1F800004_h2B6C->w22C].hE == 0 && D_1F800004_h2B6C->h24E != 0) {
            D_1F800004_h2B6C->hFA = (-func_80027684_h2B6C(z - ((s16 *)&D_1F800004_h2B6C->w44)[1], x - ((s16 *)&D_1F800004_h2B6C->w3C)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004_h2B6C->w228 += 0xB;
        break;
    case 1:
        x = (func_800B5C54_h2B6C(2, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x80) << 16) - D_1F800004_h2B6C->w3C;
        z = (func_800B5C54_h2B6C(4, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x40) << 16) - D_1F800004_h2B6C->w44;
        n = func_800AF4B4_h2B6C(x >> 16, z >> 16) / func_800B5C54_h2B6C(8, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x10);
        goto common;
    case 2:
        n = ((func_800B5C54_h2B6C(6, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x20) << 16) - D_1F800004_h2B6C->w40) >> 16;
        k = -func_800B5C54_h2B6C(8, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 + 10], 0x10);
        z = SquareRoot0_h2B6C(k);
        g = k - n;
        if (g < 0) {
            n = z - SquareRoot0_h2B6C(-g);
        } else {
            n = z + SquareRoot0_h2B6C(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (D_1F800004_h2B6C->hBE < D_1F800004_h2B6C->hBC) {
            D_1F800004_h2B6C->w3C += D_1F800004_h2B6C->wAC;
            D_1F800004_h2B6C->w44 += D_1F800004_h2B6C->wB0;
            D_1F800004_h2B6C->w40 += D_1F800004_h2B6C->wB4;
            D_1F800004_h2B6C->wB4 += 0x20000;
            if (D_1F800004_h2B6C->wB4 > 0 && D_1F800004_h2B6C->hF4 != D_1F800004_h2B6C->hE6) {
                D_1F800004_h2B6C->hF4 = D_1F800004_h2B6C->hE6;
                D_1F800004_h2B6C->w274 |= 0x100;
            }
        } else {
            D_1F800004_h2B6C->w3C = func_800B5C54_h2B6C(-9, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 - 1], 0x80) << 16;
            D_1F800004_h2B6C->w44 = func_800B5C54_h2B6C(-7, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 - 1], 0x40) << 16;
            D_1F800004_h2B6C->w40 = func_800B5C54_h2B6C(-5, D_800E14B8_h2B6C[D_1F800004_h2B6C->w228 - 1], 0x20) << 16;
            D_1F800004_h2B6C->w228 += 2;
        }
        if (D_1F800004_h2B6C->f19) {
            func_800B057C_h2B6C(D_800E6474_h2B6C, 0);
        }
        D_1F800004_h2B6C->hBE++;
        break;
    }
    D_800E6480_h2B6C = 1;
}

void func_800C2FE8(void) {
    u8 *c = D_1F800004;
    u8 *p = c + *(s32 *)(c + 0x22C) * 20;
    *(s16 *)(p + 0x126) = D_800E14B8[*(s32 *)(c + 0x228) + 1];
    *(s32 *)(c + 0x228) += 2;
}

typedef struct { s32 x, y, z, w; } V4_h3030;
typedef struct { s16 x, y, z, w; } P8_h3030;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_h3030;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_h3030 v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; u16 hE6; u8 p5[0xC]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_h3030 a118[8]; P8_h3030 a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_h3030;
extern void func_800C3030_h3030(void) asm("func_800C3030");
extern Tk_h3030 *D_1F800004_h3030 asm("D_1F800004");
extern u8 *D_800E14B8_h3030 asm("D_800E14B8");
extern s32 D_800E6480_h3030 asm("D_800E6480");
extern s32 D_800E6474_h3030 asm("D_800E6474");
extern s32 func_800B65BC_h3030(Tk_h3030 *) asm("func_800B65BC");
extern s32 func_800B5C54_h3030(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800AF46C_h3030(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_h3030(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_h3030(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_h3030(s32, s32, s32) asm("func_800B08D0");
extern void func_800B0FE4_h3030(s32 *) asm("func_800B0FE4");
extern s32 func_80027684_h3030(s32, s32) asm("func_80027684");
extern s32 func_80025114_h3030(s32) asm("func_80025114");
extern s32 func_80025044_h3030(s32) asm("func_80025044");
extern s32 SquareRoot0_h3030(s32) asm("SquareRoot0");
extern void VectorNormal_h3030(V4_h3030 *, V4_h3030 *) asm("VectorNormal");
extern s32 func_800B5C1C_h3030(s32) asm("func_800B5C1C");
void func_800C3030_h3030(void) {
    V4_h3030 v, o;
    s32 spd, x, z, d, k, ang, r;

    if (D_800E14B8_h3030[D_1F800004_h3030->w228 + 1] != 1) {
        D_1F800004_h3030->a118[D_1F800004_h3030->w22C].hA = func_800B5C1C_h3030(4);
    }
    spd = func_800B65BC_h3030(D_1F800004_h3030);
    if (D_800E14B8_h3030[D_1F800004_h3030->w228 + 1] != 1) {
        ang = func_800B5C1C_h3030(2);
        x = func_80025114_h3030(ang) * spd / 16 * D_1F800004_h3030->a118[D_1F800004_h3030->w22C].hA * 2 / 0x1000 + ((s16 *)&D_1F800004_h3030->w3C)[1];
        z = -(func_80025044_h3030(ang) * spd / 16 * D_1F800004_h3030->a118[D_1F800004_h3030->w22C].hA * 2) / 0x1000 + ((s16 *)&D_1F800004_h3030->w44)[1];
        ((P8_h3030 *)(D_1F800004_h3030->w22C * 8 + (s32)D_1F800004_h3030))[55].x = x;
        ((P8_h3030 *)(D_1F800004_h3030->w22C * 8 + (s32)D_1F800004_h3030))[55].y = 0;
        ((P8_h3030 *)(D_1F800004_h3030->w22C * 8 + (s32)D_1F800004_h3030))[55].z = z;
        D_1F800004_h3030->w228 += 6;
        if (D_1F800004_h3030->a118[D_1F800004_h3030->w22C].hE == 0 && D_1F800004_h3030->h24E != 0) {
            D_1F800004_h3030->hFA = (-func_80027684_h3030(z - ((s16 *)&D_1F800004_h3030->w44)[1], x - ((s16 *)&D_1F800004_h3030->w3C)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004_h3030->a1F8[D_1F800004_h3030->w22C] = D_1F800004_h3030->hFA;
        return;
    }
    D_1F800004_h3030->hFA = D_1F800004_h3030->a1F8[D_1F800004_h3030->w22C];
    D_1F800004_h3030->hF4 = D_1F800004_h3030->hE2;
    D_1F800004_h3030->w274 |= 0x100;
    d = func_800AF4B4_h3030(D_1F800004_h3030->a1B8[D_1F800004_h3030->w22C].x - ((s16 *)&D_1F800004_h3030->w3C)[1], D_1F800004_h3030->a1B8[D_1F800004_h3030->w22C].z - ((s16 *)&D_1F800004_h3030->w44)[1]) << 4;
    if (!(spd * 2 < d)) {
        D_1F800004_h3030->hF4 = D_1F800004_h3030->hE0;
        D_1F800004_h3030->w274 |= 0x100;
        D_1F800004_h3030->w228 += 2;
    } else {
        if (D_1F800004_h3030->f25) {
            x = D_1F800004_h3030->a1B8[D_1F800004_h3030->w22C].x - ((s16 *)&D_1F800004_h3030->w3C)[1];
            z = D_1F800004_h3030->a1B8[D_1F800004_h3030->w22C].z - ((s16 *)&D_1F800004_h3030->w44)[1];
            r = func_800B08D0_h3030(D_1F800004_h3030->a208[D_1F800004_h3030->w22C], -func_80027684_h3030(z, x) & 0xFFF, D_1F800004_h3030->h114);
            ang = (s16)r;
            k = ang & 0xFFF;
            D_1F800004_h3030->a208[D_1F800004_h3030->w22C] = r;
            D_1F800004_h3030->hFC = ang + 0x400;
            D_1F800004_h3030->w4C += func_80025114_h3030(k) * spd;
            D_1F800004_h3030->w54 -= func_80025044_h3030(k) * spd;
        } else {
            v.x = D_1F800004_h3030->a1B8[D_1F800004_h3030->w22C].x - ((s16 *)&D_1F800004_h3030->w3C)[1];
            v.y = 0;
            v.z = D_1F800004_h3030->a1B8[D_1F800004_h3030->w22C].z - ((s16 *)&D_1F800004_h3030->w44)[1];
            VectorNormal_h3030(&v, &o);
            D_1F800004_h3030->w4C = o.x * spd;
            D_1F800004_h3030->w54 = o.z * spd;
        }
        D_800E6480_h3030++;
        if (D_1F800004_h3030->a118[D_1F800004_h3030->w22C].hA == 0) {
            D_1F800004_h3030->hF4 = D_1F800004_h3030->hE0;
            D_1F800004_h3030->w274 |= 0x100;
            D_1F800004_h3030->w228 += 2;
        }
    }
    D_1F800004_h3030->a118[D_1F800004_h3030->w22C].hA--;
}

typedef struct { s32 x, y, z, w; } V4_h34E0;
typedef struct { s16 x, y, z, w; } P8_h34E0;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_h34E0;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_h34E0 v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; u16 hE6; u8 p5[0xC]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_h34E0 a118[8]; P8_h34E0 a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_h34E0;
extern void func_800C34E0_h34E0(void) asm("func_800C34E0");
extern Tk_h34E0 *D_1F800004_h34E0 asm("D_1F800004");
extern u8 *D_800E14B8_h34E0 asm("D_800E14B8");
extern s32 D_800E6480_h34E0 asm("D_800E6480");
extern s32 D_800E6474_h34E0 asm("D_800E6474");
extern s32 func_800B65BC_h34E0(Tk_h34E0 *) asm("func_800B65BC");
extern s32 func_800B5C54_h34E0(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800AF46C_h34E0(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_h34E0(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_h34E0(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_h34E0(s32, s32, s32) asm("func_800B08D0");
extern void func_800B0FE4_h34E0(s32 *) asm("func_800B0FE4");
extern s32 func_80027684_h34E0(s32, s32) asm("func_80027684");
extern s32 func_80025114_h34E0(s32) asm("func_80025114");
extern s32 func_80025044_h34E0(s32) asm("func_80025044");
extern s32 SquareRoot0_h34E0(s32) asm("SquareRoot0");
extern void VectorNormal_h34E0(V4_h34E0 *, V4_h34E0 *) asm("VectorNormal");
extern s32 func_800B5C1C_h34E0(s32) asm("func_800B5C1C");
void func_800C34E0_h34E0(void) {
    V4_h34E0 v, o;
    s32 m, spd, x, y, z, d, k, n;

    n = 1;
    if (D_800E14B8_h34E0[D_1F800004_h34E0->w228 + 1] != 1) {
        n = D_1F800004_h34E0->a118[D_1F800004_h34E0->w22C].hA = func_800B5C1C_h34E0(6);
    }
    spd = func_800B65BC_h34E0(D_1F800004_h34E0);
    D_1F800004_h34E0->w38 |= 0x40;
    if (D_800E14B8_h34E0[D_1F800004_h34E0->w228 + 1] != 1) {
        k = func_800B5C1C_h34E0(2);
        spd = spd;
        x = func_80025114_h34E0(k) * spd / 16 * (m = n * 2) / 0x1000 + ((s16 *)&D_1F800004_h34E0->w3C)[1];
        z = -(func_80025044_h34E0(k) * spd / 16 * m) / 0x1000 + ((s16 *)&D_1F800004_h34E0->w44)[1];
        y = func_80025044_h34E0(func_800B5C1C_h34E0(4)) * spd / 16 * (n << 13) / 0x1000 + ((s16 *)&D_1F800004_h34E0->w40)[1];
        ((P8_h34E0 *)(D_1F800004_h34E0->w22C * 8 + (s32)D_1F800004_h34E0))[55].x = x;
        ((P8_h34E0 *)(D_1F800004_h34E0->w22C * 8 + (s32)D_1F800004_h34E0))[55].y = y;
        ((P8_h34E0 *)(D_1F800004_h34E0->w22C * 8 + (s32)D_1F800004_h34E0))[55].z = z;
        D_1F800004_h34E0->w228 += 8;
        if (D_1F800004_h34E0->a118[D_1F800004_h34E0->w22C].hE == 0 && D_1F800004_h34E0->h24E != 0) {
do {
do {
            D_1F800004_h34E0->hFA = (-func_80027684_h34E0(z - ((s16 *)&D_1F800004_h34E0->w44)[1], x - ((s16 *)&D_1F800004_h34E0->w3C)[1]) & 0xFFF) | 0x8000;
} while (0);
} while (0);
        }
        D_1F800004_h34E0->a1F8[D_1F800004_h34E0->w22C] = D_1F800004_h34E0->hFA;
        return;
    }
    D_1F800004_h34E0->hFA = D_1F800004_h34E0->a1F8[D_1F800004_h34E0->w22C];
    D_1F800004_h34E0->hF4 = D_1F800004_h34E0->hE2;
    D_1F800004_h34E0->w274 |= 0x100;
    d = func_800AF46C_h34E0(D_1F800004_h34E0->a1B8[D_1F800004_h34E0->w22C].x - ((s16 *)&D_1F800004_h34E0->w3C)[1], D_1F800004_h34E0->a1B8[D_1F800004_h34E0->w22C].y - ((s16 *)&D_1F800004_h34E0->w40)[1], D_1F800004_h34E0->a1B8[D_1F800004_h34E0->w22C].z - ((s16 *)&D_1F800004_h34E0->w44)[1]) << 4;
    if (!(spd * 2 < d)) {
        D_1F800004_h34E0->hF4 = D_1F800004_h34E0->hE0;
        D_1F800004_h34E0->w274 |= 0x100;
        D_1F800004_h34E0->w228 += 2;
        if (D_1F800004_h34E0->f19) {
            func_800B057C_h34E0(D_800E6474_h34E0, 0);
        }
    } else {
        v.x = D_1F800004_h34E0->a1B8[D_1F800004_h34E0->w22C].x - ((s16 *)&D_1F800004_h34E0->w3C)[1];
        v.y = D_1F800004_h34E0->a1B8[D_1F800004_h34E0->w22C].y - ((s16 *)&D_1F800004_h34E0->w40)[1];
        v.z = D_1F800004_h34E0->a1B8[D_1F800004_h34E0->w22C].z - ((s16 *)&D_1F800004_h34E0->w44)[1];
        VectorNormal_h34E0(&v, &o);
        D_1F800004_h34E0->w3C += o.x * spd;
        D_1F800004_h34E0->w40 += o.y * spd;
        D_1F800004_h34E0->w44 += o.z * spd;
        if (D_1F800004_h34E0->f19) {
            func_800B057C_h34E0(D_800E6474_h34E0, 0);
        }
        D_800E6480_h34E0++;
        if (D_1F800004_h34E0->a118[D_1F800004_h34E0->w22C].hA == 0) {
            D_1F800004_h34E0->hF4 = D_1F800004_h34E0->hE0;
            D_1F800004_h34E0->w274 |= 0x100;
            D_1F800004_h34E0->w228 += 2;
        }
    }
    D_1F800004_h34E0->a118[D_1F800004_h34E0->w22C].hA--;
}

typedef struct { s32 x, y, z, w; } V4_h3994;
typedef struct { s16 x, y, z, w; } P8_h3994;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_h3994;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; V4_h3994 v5C; u8 p3[0x10]; s32 w7C, w80, w84; u8 p3b[0x24]; s32 wAC, wB0, wB4; u8 p3c[4]; s16 hBC, hBE; u8 p4[0x20]; u16 hE0, hE2; u8 p5a[2]; u16 hE6; u8 p5[0xC]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_h3994 a118[8]; P8_h3994 a1B8[8]; u16 a1F8[8]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 1, f18 : 1, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_h3994;
extern void func_800C3994_h3994(s32) asm("func_800C3994");
extern Tk_h3994 *D_1F800004_h3994 asm("D_1F800004");
extern u8 *D_800E14B8_h3994 asm("D_800E14B8");
extern s32 D_800E6480_h3994 asm("D_800E6480");
extern s32 D_800E6474_h3994 asm("D_800E6474");
extern s32 func_800B65BC_h3994(Tk_h3994 *) asm("func_800B65BC");
extern s32 func_800B5C54_h3994(s32, s32, s32) asm("func_800B5C54");
extern s32 func_800AF46C_h3994(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_h3994(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_h3994(s32, s32) asm("func_800B057C");
extern s32 func_800B08D0_h3994(s32, s32, s32) asm("func_800B08D0");
extern void func_800B0FE4_h3994(s32 *) asm("func_800B0FE4");
extern s32 func_80027684_h3994(s32, s32) asm("func_80027684");
extern s32 func_80025114_h3994(s32) asm("func_80025114");
extern s32 func_80025044_h3994(s32) asm("func_80025044");
extern s32 SquareRoot0_h3994(s32) asm("SquareRoot0");
extern void VectorNormal_h3994(V4_h3994 *, V4_h3994 *) asm("VectorNormal");
void func_800C3994_h3994(s32 a0) {
    V4_h3994 v, o;
    s32 spd, x, z, d, k;
    s32 ang, r;

    spd = func_800B65BC_h3994(D_1F800004_h3994);
    D_1F800004_h3994->f16 = 1;
    if (D_800E14B8_h3994[D_1F800004_h3994->w228 + 1] != 1) {
        x = func_800B5C54_h3994(2, D_800E14B8_h3994[D_1F800004_h3994->w228 + 6], 0x80);
        z = func_800B5C54_h3994(4, D_800E14B8_h3994[D_1F800004_h3994->w228 + 6], 0x40);
        if (D_800E14B8_h3994[D_1F800004_h3994->w228 + 1] == 2) {
            x += ((s16 *)&D_1F800004_h3994->w3C)[1];
            z += ((s16 *)&D_1F800004_h3994->w44)[1];
        }
        ((P8_h3994 *)(D_1F800004_h3994->w22C * 8 + (s32)D_1F800004_h3994))[55].x = x;
        ((P8_h3994 *)(D_1F800004_h3994->w22C * 8 + (s32)D_1F800004_h3994))[55].y = 0;
        ((P8_h3994 *)(D_1F800004_h3994->w22C * 8 + (s32)D_1F800004_h3994))[55].z = z;
        D_1F800004_h3994->w228 += a0;
        if (D_1F800004_h3994->a118[D_1F800004_h3994->w22C].hE == 0 && D_1F800004_h3994->h24E != 0) {
            D_1F800004_h3994->hFA = (-func_80027684_h3994(z - ((s16 *)&D_1F800004_h3994->w44)[1], x - ((s16 *)&D_1F800004_h3994->w3C)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004_h3994->a1F8[D_1F800004_h3994->w22C] = D_1F800004_h3994->hFA;
        D_1F800004_h3994->a208[D_1F800004_h3994->w22C] = D_1F800004_h3994->hFC + 0x400;
        return;
    }
    D_1F800004_h3994->hFA = D_1F800004_h3994->a1F8[D_1F800004_h3994->w22C];
    D_1F800004_h3994->hF4 = D_1F800004_h3994->hE2;
    D_1F800004_h3994->w274 |= 0x100;
    d = func_800AF4B4_h3994(D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].x - ((s16 *)&D_1F800004_h3994->w3C)[1], D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].z - ((s16 *)&D_1F800004_h3994->w44)[1]) << 4;
    if (!(spd * 2 < d)) {
        D_1F800004_h3994->w3C = D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].x << 16;
        D_1F800004_h3994->w44 = D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].z << 16;
        func_800B0FE4_h3994(&D_1F800004_h3994->w4C);
        D_1F800004_h3994->hF4 = D_1F800004_h3994->hE0;
        D_1F800004_h3994->w274 |= 0x100;
        D_1F800004_h3994->w228 += 2;
    } else {
        if (D_1F800004_h3994->f25) {
            x = D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].x - ((s16 *)&D_1F800004_h3994->w3C)[1];
            z = D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].z - ((s16 *)&D_1F800004_h3994->w44)[1];
            r = func_800B08D0_h3994(D_1F800004_h3994->a208[D_1F800004_h3994->w22C], -func_80027684_h3994(z, x) & 0xFFF, D_1F800004_h3994->h114);
            ang = (s16)r;
            k = ang & 0xFFF;
            D_1F800004_h3994->a208[D_1F800004_h3994->w22C] = r;
            D_1F800004_h3994->hFC = ang - 0x400;
            D_1F800004_h3994->w4C += func_80025114_h3994(k) * spd;
            D_1F800004_h3994->w54 -= func_80025044_h3994(k) * spd;
        } else {
            v.x = D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].x - ((s16 *)&D_1F800004_h3994->w3C)[1];
            v.y = 0;
            v.z = D_1F800004_h3994->a1B8[D_1F800004_h3994->w22C].z - ((s16 *)&D_1F800004_h3994->w44)[1];
            VectorNormal_h3994(&v, &o);
            D_1F800004_h3994->w4C = o.x * spd;
            D_1F800004_h3994->w54 = o.z * spd;
        }
        D_800E6480_h3994++;
        if (D_1F800004_h3994->a118[D_1F800004_h3994->w22C].hA == 0) {
            D_1F800004_h3994->hF4 = D_1F800004_h3994->hE0;
            D_1F800004_h3994->w274 |= 0x100;
            D_1F800004_h3994->w228 += 2;
        }
    }
    D_1F800004_h3994->a118[D_1F800004_h3994->w22C].hA--;
}

typedef struct { s32 x, y, z, w; } V4_h3E08;
typedef struct { s16 x, y, z, w; } P8_h3E08;
typedef struct { u8 p[0xA]; s16 hA; u8 p1[2]; s16 hE; u8 p2[4]; } Mv_h3E08;
typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[4]; s32 w4C, w50, w54; u8 p2[4]; s32 w5C, w60, w64; u8 p3[0x14]; s32 w7C, w80; u8 p4[0x5C]; u16 hE0, hE2; u8 p5[0x10]; u16 hF4; u8 p6[2]; u16 hF8, hFA, hFC, hFE; s16 h100; u8 p7[0x12]; s16 h114, h116; Mv_h3E08 a118[8]; P8_h3E08 a1B8[8]; u8 p8[0x10]; s16 a208[8]; u8 p9[0x10]; s32 w228, w22C; u8 pA[0x1E]; s16 h24E; u8 pB[0x20]; u32 f0 : 16, f16 : 1, f17 : 2, f19 : 1, f20 : 5, f25 : 1, f26 : 6; u32 w274; } Tk_h3E08;
extern Tk_h3E08 *D_1F800004_h3E08 asm("D_1F800004");
extern u8 *D_800E14B8_h3E08 asm("D_800E14B8");
extern Tk_h3E08 *D_800E257C_h3E08 asm("D_800E257C");
extern s32 D_800E6480_h3E08 asm("D_800E6480");
extern s32 D_800E6474_h3E08 asm("D_800E6474");
extern s32 func_800B65BC_h3E08(Tk_h3E08 *) asm("func_800B65BC");
extern s32 func_800C6BA4_h3E08(s32) asm("func_800C6BA4");
extern s32 func_800AF46C_h3E08(s32, s32, s32) asm("func_800AF46C");
extern s32 func_800AF4B4_h3E08(s32, s32) asm("func_800AF4B4");
extern s32 func_800B057C_h3E08(s32, s32) asm("func_800B057C");
extern s16 func_800B08D0_h3E08(s32, s32, s32) asm("func_800B08D0");
extern s32 func_80027684_h3E08(s32, s32) asm("func_80027684");
extern s32 func_80025114_h3E08(s32) asm("func_80025114");
extern s32 func_80025044_h3E08(s32) asm("func_80025044");
extern void VectorNormal_h3E08(V4_h3E08 *, V4_h3E08 *) asm("VectorNormal");
void func_800C3E08(s32 a0) {
    V4_h3E08 v, o;
    s32 spd, n, d, dx, dz, ang, t;

    spd = func_800B65BC_h3E08(D_1F800004_h3E08);
    n = func_800C6BA4_h3E08(2);
    if (n != 0xFF) {
    if (D_800E14B8_h3E08[D_1F800004_h3E08->w228 + 1] != 1) {
        D_1F800004_h3E08->w228 += a0;
        return;
    }
    D_1F800004_h3E08->hF4 = D_1F800004_h3E08->hE2;
    D_1F800004_h3E08->w274 |= 0x100;
    dx = ((s16 *)&D_800E257C_h3E08[n].w3C)[1];
    dz = ((s16 *)&D_800E257C_h3E08[n].w44)[1];
    ((P8_h3E08 *)(D_1F800004_h3E08->w22C * 8 + (s32)(D_1F800004_h3E08)))[55].x = dx;
    ((P8_h3E08 *)(D_1F800004_h3E08->w22C * 8 + (s32)(D_1F800004_h3E08)))[55].y = 0;
    ((P8_h3E08 *)(D_1F800004_h3E08->w22C * 8 + (s32)(D_1F800004_h3E08)))[55].z = dz;
    dx -= ((s16 *)&D_1F800004_h3E08->w3C)[1];
    dz -= ((s16 *)&D_1F800004_h3E08->w44)[1];
    if (D_1F800004_h3E08->a118[D_1F800004_h3E08->w22C].hE == 0 && D_1F800004_h3E08->h24E != 0) {
        D_1F800004_h3E08->hFA = (-func_80027684_h3E08(dz, dx) & 0xFFF) | 0x8000;
    }
    d = func_800AF4B4_h3E08(D_1F800004_h3E08->a1B8[D_1F800004_h3E08->w22C].x - ((s16 *)&D_1F800004_h3E08->w3C)[1], D_1F800004_h3E08->a1B8[D_1F800004_h3E08->w22C].z - ((s16 *)&D_1F800004_h3E08->w44)[1]) << 4;
    if (!(spd * 2 + (D_800E257C_h3E08[n].h100 + D_1F800004_h3E08->h100 * 16) < d)) {
        D_1F800004_h3E08->hF4 = D_1F800004_h3E08->hE0;
        D_1F800004_h3E08->w274 |= 0x100;
        D_1F800004_h3E08->w228 += 3;
    } else {
        if (D_1F800004_h3E08->f25) {
            dx = D_1F800004_h3E08->a1B8[D_1F800004_h3E08->w22C].x - ((s16 *)&D_1F800004_h3E08->w3C)[1];
{
            t = D_1F800004_h3E08->a1B8[D_1F800004_h3E08->w22C].z - ((s16 *)&D_1F800004_h3E08->w44)[1];
            dz = t;
}
            t = D_1F800004_h3E08->a208[D_1F800004_h3E08->w22C] = func_800B08D0_h3E08(D_1F800004_h3E08->a208[D_1F800004_h3E08->w22C], -func_80027684_h3E08(dz, dx) & 0xFFF, D_1F800004_h3E08->h114);
            D_1F800004_h3E08->hFC = t;
            ang = t & 0xFFF;
            D_1F800004_h3E08->w4C += func_80025114_h3E08(ang) * spd;
            D_1F800004_h3E08->w54 -= func_80025044_h3E08(ang) * spd;
        } else {
            v.x = D_1F800004_h3E08->a1B8[D_1F800004_h3E08->w22C].x - ((s16 *)&D_1F800004_h3E08->w3C)[1];
            v.y = 0;
            v.z = D_1F800004_h3E08->a1B8[D_1F800004_h3E08->w22C].z - ((s16 *)&D_1F800004_h3E08->w44)[1];
            VectorNormal_h3E08(&v, &o);
            D_1F800004_h3E08->w4C = o.x * spd;
            D_1F800004_h3E08->w54 = o.z * spd;
        }
        D_800E6480_h3E08++;
        if (D_1F800004_h3E08->a118[D_1F800004_h3E08->w22C].hA == 0) {
            D_1F800004_h3E08->hF4 = D_1F800004_h3E08->hE0;
            D_1F800004_h3E08->w274 |= 0x100;
            D_1F800004_h3E08->w228 += 3;
        }
    }
    D_1F800004_h3E08->a118[D_1F800004_h3E08->w22C].hA--;
    } else {
        if (D_800E14B8_h3E08[D_1F800004_h3E08->w228 + 1] != 1) {
            s32 k = D_1F800004_h3E08->w228 + 3;
            D_1F800004_h3E08->w228 = k + a0;
        } else {
            D_1F800004_h3E08->w228 += 3;
        }
        D_1F800004_h3E08->hF4 = D_1F800004_h3E08->hE0;
        D_1F800004_h3E08->w274 |= 0x100;
    }
}

void func_800C4224(void) {
    s32 v = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
    *(s32 *)(D_1F800004 + 0x228) += v * 3;
}

void func_800C4264(void) {
    switch (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1]) {
    case 0: *(s16 *)(D_1F800004 + 0xE0) = func_800B5C1C(2); break;
    case 1: *(s16 *)(D_1F800004 + 0xE2) = func_800B5C1C(2); break;
    case 2: *(s16 *)(D_1F800004 + 0xE4) = func_800B5C1C(2); break;
    case 3: *(s16 *)(D_1F800004 + 0xE6) = func_800B5C1C(2); break;
    case 4: *(s16 *)(D_1F800004 + 0xF0) = func_800B5C1C(2); break;
    case 5: *(s16 *)(D_1F800004 + 0xEA) = func_800B5C1C(2); break;
    case 6: *(s16 *)(D_1F800004 + 0xF2) = func_800B5C1C(2); break;
    case 7: *(s16 *)(D_1F800004 + 0xEC) = func_800B5C1C(2); break;
    case 8: *(s16 *)(D_1F800004 + 0xEE) = func_800B5C1C(2); break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800C43BC(void) {
    u8 *p = D_1F800004;
    *(u16 *)(p + 0xF8) |= 0x8000;
    func_800B0FE4((s32 *)(p + 0x4C));
    D_800E6480 = 1;
}

void func_800C43BC(void);
void func_800C43FC(void) {
    func_800C43BC();
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { u8 p[0x38]; u32 f38; u8 q[0x270 - 0x3C]; u32 f270; u8 r[4]; } A_c44;
typedef struct { u8 p[0x74]; A_c44 *a; } S_c44;
extern S_c44 D_800E2508_c44 asm("D_800E2508");
extern A_c44 *D_800E257C_c44 asm("D_800E257C");
void func_800C4438(void) {
    s32 i = func_800C6BA4(2);
    if (i != 0xFF) {
        if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
            D_800E2508_c44.a[i].f38 &= ~0x20;
            D_800E2508_c44.a[i].f270 |= 0x20000000;
        } else {
            D_800E257C_c44[i].f38 |= 0x20;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x270]; u32 f270; u8 q[4]; } A_c45;
extern A_c45 *D_800E257C_c45 asm("D_800E257C");
typedef struct { u8 p[0x38]; u32 f38; u8 q[0x228 - 0x3C]; s32 pc; u8 r[0x266 - 0x22C]; s16 h266; s16 h268; u8 s[0x270 - 0x26A]; u32 f270; } C_c45;
extern C_c45 *D_1F800004_c45 asm("D_1F800004");
void func_800C452C(void) {
    s32 i;
    if (D_800E14B8[D_1F800004_c45->pc + 1] == 0) {
        D_1F800004_c45->h266 = 0;
        D_1F800004_c45->f38 &= ~0x800000;
    } else {
        i = func_800C6BA4(1);
        if (i != 0xFF) {
            D_800E257C_c45[i].f270 |= 0x200;
            D_1F800004_c45->h266 = i;
            D_1F800004_c45->f270 |= 0x200;
            D_1F800004_c45->h268 = func_800B5C1C(2);
            D_1F800004_c45->f38 |= 0x800000;
        }
    }
    D_1F800004_c45->pc += 4;
}

typedef struct { u8 p[0x3C]; s32 f3C; u8 q[4]; s32 f44; u8 r[0xFA - 0x48]; u16 hFA; u8 s[0x270 - 0xFC]; u32 f270; u8 t[4]; } A_c46;
typedef struct { u8 p[0x74]; A_c46 *a; } S_c46;
extern S_c46 D_800E2508_c46 asm("D_800E2508");
extern u8 D_800E546C;
void func_800C461C(void) {
    s32 i = func_800C6BA4(1);
    s32 j = func_800C6BA4(2);
    if (i != 0xFF) {
        D_800E2508_c46.a[i].hFA = (-func_80027684((D_800E2508_c46.a[j].f44 - D_800E2508_c46.a[i].f44) >> 16, (D_800E2508_c46.a[j].f3C - D_800E2508_c46.a[i].f3C) >> 16) & 0xFFF) | 0x8000;
        if (D_800E546C == 0) {
            D_800E2508_c46.a[i].f270 |= 0x4000;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0xFA]; u16 hFA; u8 q[0x270 - 0xFC]; u32 f270; u8 r[4]; } A800C471C;
typedef struct { u8 p[0x74]; A800C471C *a; } S800E2508_h;
extern S800E2508_h D_800E2508_h asm("D_800E2508");
void func_800C471C(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        D_800E2508_h.a[v].hFA = (func_800B5C1C(2) & 0xFFF) | 0x8000;
        if (D_800E546C == 0) {
            D_800E2508_h.a[v].f270 |= 0x4000;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { u8 p0[0xE0]; u16 hE0; u16 hE2; u8 p1[0xF4 - 0xE4]; u16 hF4; u8 p2[2]; u16 hF8; u16 hFA; u8 p3[0x228 - 0xFC]; s32 pc; u8 p4[0x232 - 0x22C]; s16 h232; u8 p5[0x270 - 0x234]; u32 f270; u32 f274; } A_c47;
extern A_c47 *D_1F800004_c47 asm("D_1F800004");
void func_800C47CC(void) {
    s32 s;
    if (--D_1F800004_c47->h232 < 0) {
        D_1F800004_c47->f270 = (D_1F800004_c47->f270 & ~4) | ((rand() & 1) << 2);
        D_1F800004_c47->h232 = (rand() & 0x1F) + 0x20;
    }
    if (!((D_1F800004_c47->f270 >> 2) & 1)) {
        D_1F800004_c47->hF8 = D_1F800004_c47->hFA | 0x8000;
        D_1F800004_c47->hF4 = D_1F800004_c47->hE0;
        D_1F800004_c47->f274 |= 0x100;
        if (D_800E14B8[D_1F800004_c47->pc + 1] != 1) {
            goto end;
        }
    }
    D_1F800004_c47->hF4 = D_1F800004_c47->hE2;
    D_1F800004_c47->f274 |= 0x100;
    if (!(rand() & 0xFF)) {
        D_1F800004_c47->f270 = (D_1F800004_c47->f270 & ~8) | ((rand() & 1) << 3);
    }
    if ((D_1F800004_c47->f270 >> 3) & 1) {
        s = 0x80;
    } else {
        s = -0x80;
    }
    if (!(rand() & 0xF)) {
        if (rand() & 7) {
            D_1F800004_c47->hF8 = (D_1F800004_c47->hFA + s) & 0xFFF;
        } else {
            D_1F800004_c47->hF8 = (D_1F800004_c47->hFA - s) & 0xFFF;
        }
        D_1F800004_c47->hF4 = D_1F800004_c47->hE2;
        D_1F800004_c47->f274 |= 0x100;
    } else {
        D_1F800004_c47->hF8 = D_1F800004_c47->hFA & 0xFFF;
        D_1F800004_c47->hF4 = D_1F800004_c47->hE2;
        D_1F800004_c47->f274 |= 0x100;
    }
end:
    D_1F800004_c47->pc += 2;
}

void func_800C49E4(void) {
    *(s16 *)(D_1F800004 + 0xFE) = -1;
    (*(s32 *)(D_1F800004 + 0x228))++;
}

void func_800C4A08(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0xFE) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

s32 func_800CF4DC(s32);
void func_800CF390(s32);
void DrawSync(s32);
void func_800C4A44(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        s32 s = func_800CF4DC(v);
        if (s != -1) {
            DrawSync(0);
            func_800CF390(s);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x3C]; s32 f3C; u8 q[4]; s32 f44; u8 r[0x278 - 0x48]; } A_c4a;
extern A_c4a *D_800E257C_c4a asm("D_800E257C");
typedef struct { u8 p[0x3C]; s32 f3C; u8 q[4]; s32 f44; u8 r[0xFA - 0x48]; u16 hFA; u8 s[0x228 - 0xFC]; s32 pc; u8 t[0x270 - 0x22C]; u32 f270; } C_c4a;
extern C_c4a *D_1F800004_c4a asm("D_1F800004");
extern u8 D_800E546C;
s32 func_80027684(s32, s32);
void func_800C4ABC(void) {
    s32 i = func_800C6BA4(1);
    if (i != 0xFF) {
        D_1F800004_c4a->hFA = (-func_80027684((D_800E257C_c4a[i].f44 - D_1F800004_c4a->f44) >> 16, (D_800E257C_c4a[i].f3C - D_1F800004_c4a->f3C) >> 16) & 0xFFF) | 0x8000;
        if (D_800E546C == 0) {
            D_1F800004_c4a->f270 |= 0x4000;
        }
    }
    D_1F800004_c4a->pc += 2;
}

typedef struct { s16 v; s16 p[9]; } Gs_h4B84;
typedef struct { u8 p[0x124]; Gs_h4B84 e[13]; s32 st; s32 cur; } G_h4B84;
extern G_h4B84 *Gp_h4B84 asm("D_1F800004");
s32 func_800B5C1C_h4B84(s32) asm("func_800B5C1C");
extern s32 D_800E6480_h4B84 asm("D_800E6480");
void func_800C4B84(void) {
    if (Gp_h4B84->e[Gp_h4B84->cur].v == 0) {
        Gp_h4B84->e[Gp_h4B84->cur].v = func_800B5C1C_h4B84(1);
    } else {
        Gp_h4B84->e[Gp_h4B84->cur].v--;
    }
    if (Gp_h4B84->e[Gp_h4B84->cur].v == 0) {
        Gp_h4B84->st += 3;
    }
    D_800E6480_h4B84 = 1;
}

typedef struct { u8 p[0x270]; u32 f270; u8 r[4]; } A800C4C50;
typedef struct { u8 p[0x70]; s32 n; A800C4C50 *a; } S800E2508_i;
extern S800E2508_i D_800E2508_i asm("D_800E2508");
void func_800C4C50(void) {
    u8 *c = D_1F800004;
    s32 i;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x270) &= ~1;
    } else {
        for (i = 0; i < D_800E2508_i.n; i++) {
            D_800E2508_i.a[i].f270 &= ~1;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p0[0x228]; s32 f228; u8 p1[0x270 - 0x22C]; s32 f270; } C_1F800004;
extern C_1F800004 *D_1F800004_p asm("D_1F800004");
extern E_c21 D_800E3A50_m2c asm("D_800E3A50");
void func_800C4D00(void) {
    C_1F800004 *p = D_1F800004_p;
    p->f270 |= 1;
    D_800E3A50_m2c.f6CC |= 2;
    D_800E6470 += 0x40;
    p->f228++;
}

typedef struct { u8 p[0x100]; s32 f100; } M_c4d;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_c4d *m0; M_c4d *m1; s16 hE0; u8 p2[0xF4 - 0xE2]; s16 hF4; u8 p3[0x228 - 0xF6]; s32 pc; u8 p4[0x26D - 0x22C]; u8 b26D; u8 b26E; u8 b26F; u32 f270; u32 f274; } A_c4d;
typedef struct { s32 f0; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } R_c4d;
extern A_c4d *D_1F800004_c4d asm("D_1F800004");
extern R_c4d D_800E5050_c4d[] asm("D_800E5050");
extern u8 D_800E39C0_c4d[] asm("D_800E39C0");
extern A_c4d *D_800A1258_c4d asm("D_800A1258");
extern s32 D_800E6474_c4d asm("D_800E6474");
void func_800B06E0_c4d(s32, s32) asm("func_800B06E0");
void func_800C4D48(void) {
    s32 n;
    M_c4d *m;
    n = func_800B5C1C(1);
    m = (M_c4d *)func_800954BC(D_800E5050_c4d[n].f0, 0);
    D_1F800004_c4d->m0 = m;
    func_800961A4(m, 0x200);
    func_800961E4(D_1F800004_c4d->m0, 1, 0, D_800E5050_c4d[n].h8, D_800E5050_c4d[n].hA);
    func_80096238(D_1F800004_c4d->m0, D_800E5050_c4d[n].hC, D_800E5050_c4d[n].hE);
    if (!D_800E39C0_c4d[n]) {
        func_80096120(D_1F800004_c4d->m0);
        D_800E39C0_c4d[n] = 1;
    }
    if (D_1F800004_c4d->m0->f100 == 0) {
        D_1F800004_c4d->hE0 = 0;
        D_1F800004_c4d->hF4 = 0;
        D_1F800004_c4d->f274 |= 0x100;
    } else {
        D_1F800004_c4d->f274 |= 0x800;
    }
    func_80096354(D_1F800004_c4d->m0, 0x80);
    func_8009635C(D_1F800004_c4d->m0, func_800B74B0((u8 *)D_1F800004_c4d, D_1F800004_c4d->hE0), 0);
    func_80096888(D_1F800004_c4d->m0);
    func_80094140(D_1F800004_c4d->m0);
    D_800A1258_c4d = D_1F800004_c4d;
    func_80094318(D_1F800004_c4d->m0);
    func_800BFBC4((s32)D_1F800004_c4d->m0, (u8 *)D_1F800004_c4d);
    func_800B06E0_c4d(D_800E6474_c4d, 0);
    D_1F800004_c4d->b26D = 0;
    D_1F800004_c4d->b26E = n;
    D_1F800004_c4d->f38 = (D_1F800004_c4d->f38 & ~0x4000) | 0x200100;
    D_1F800004_c4d->pc += 3;
}

typedef struct { u8 p[0x100]; s32 f100; } M_c4f;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_c4f *m0; M_c4f *m1; s16 hE0; u8 p2[0xF4 - 0xE2]; s16 hF4; u8 p3[0x228 - 0xF6]; s32 pc; u8 p4[0x250 - 0x22C]; u16 h250; u8 p5[0x26D - 0x252]; u8 b26D; u8 b26E; u8 b26F; u32 f270; u32 f274; } A_c4f;
typedef struct { s32 f0; s32 f4; s16 h8; s16 hA; s16 hC; s16 hE; } R_c4f;
extern A_c4f *D_1F800004_c4f asm("D_1F800004");
extern R_c4f D_800E5050_c4f[] asm("D_800E5050");
extern u8 D_800E39C0_c4f[] asm("D_800E39C0");
extern A_c4f *D_800A1258_c4f asm("D_800A1258");
extern s32 D_800E6474_c4f asm("D_800E6474");
extern s32 D_800E5610_c4f asm("D_800E5610");
void func_800B06E0_c4f(s32, s32) asm("func_800B06E0");
void func_800C4F4C(void) {
    s32 n;
    M_c4f *m;
    n = func_800B5C1C(1);
    m = (M_c4f *)func_800954BC(D_800E5050_c4f[n].f0, 0);
    D_1F800004_c4f->m0 = m;
    func_800961A4(m, 0x200);
    func_800961E4(D_1F800004_c4f->m0, 1, 0, D_800E5050_c4f[n].h8, D_800E5050_c4f[n].hA);
    func_80096238(D_1F800004_c4f->m0, D_800E5050_c4f[n].hC, D_800E5050_c4f[n].hE);
    if (!D_800E39C0_c4f[n]) {
        func_80096120(D_1F800004_c4f->m0);
        D_800E39C0_c4f[n] = 1;
    }
    if (D_1F800004_c4f->m0->f100 == 0) {
        D_1F800004_c4f->hE0 = 0;
        D_1F800004_c4f->hF4 = 0;
        D_1F800004_c4f->f274 |= 0x100;
    }
    func_80096354(D_1F800004_c4f->m0, 0x80);
    func_8009635C(D_1F800004_c4f->m0, func_800B74B0((u8 *)D_1F800004_c4f, D_1F800004_c4f->hE0), 0);
    func_80096888(D_1F800004_c4f->m0);
    func_80094140(D_1F800004_c4f->m0);
    D_800A1258_c4f = D_1F800004_c4f;
    func_80094318(D_1F800004_c4f->m0);
    func_800BFBC4((s32)D_1F800004_c4f->m0, (u8 *)D_1F800004_c4f);
    func_800B06E0_c4f(D_800E6474_c4f, 0);
    D_1F800004_c4f->b26E = n;
    D_1F800004_c4f->f38 = (D_1F800004_c4f->f38 & ~0x4000) | 0x200100;
    if (func_800B5A0C(D_800E5610_c4f)) {
        D_1F800004_c4f->f38 |= 0x200030;
    }
    D_1F800004_c4f->h250 = D_800E5610_c4f;
    D_1F800004_c4f->f274 |= 0x800;
    D_1F800004_c4f->f270 |= 0x100000;
    D_1F800004_c4f->b26D = 0;
    D_800E5610_c4f++;
    D_1F800004_c4f->pc += 3;
}

typedef struct { s32 w; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Gs_h5198;
typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z; u8 p1[0xB6]; u16 hFE; u8 p1b[0x16]; u16 h116; Gs_h5198 e[8]; u8 p2[0x60]; s32 ret[4]; s32 st, cur; u8 p3[0x2A]; u16 h25A[9]; u8 b26C, b26D, b26E, b26F; u32 f270, f274; } G_h5198;
extern G_h5198 *Gp_h5198 asm("D_1F800004");
extern G_h5198 *D_800E257C_h5198 asm("D_800E257C");
extern struct { s16 v; } D_800E3C6C_s_h5198 asm("D_800E3C6C");
extern u8 *D_800E14B8_h5198 asm("D_800E14B8");
extern s32 D_800E6470_h5198 asm("D_800E6470");
typedef struct { s16 x, y, z, r[7]; } Tl_h5198;
extern Tl_h5198 D_800E25B0_h5198[2][128] asm("D_800E25B0");
typedef struct { u16 lo, hi; } Hw_h5198;
extern Hw_h5198 D_8007E6C0_h5198[] asm("D_8007E6C0");
extern s32 D_800724F0_h5198[] asm("D_800724F0");
s32 func_800B5BEC_h5198(s32) asm("func_800B5BEC");
s32 func_800B5C1C_h5198(s32) asm("func_800B5C1C");
s32 func_800BAA90_h5198(s32) asm("func_800BAA90");
s32 func_800C6BA4_h5198(s32) asm("func_800C6BA4");
s32 func_800B5C54_h5198(s32, s32, s32) asm("func_800B5C54");
s32 func_800BAA38_h5198(s32) asm("func_800BAA38");
void func_800C008C_h5198(G_h5198 *, s32) asm("func_800C008C");
s32 func_800B5B34_h5198(s32) asm("func_800B5B34");
void func_800B5A34_h5198(s32) asm("func_800B5A34");
extern s32 D_800E6474_h5198 asm("D_800E6474");
extern s32 D_800E6484_h5198 asm("D_800E6484");
extern s32 D_800E6478_h5198 asm("D_800E6478");
extern s32 D_800E6480_h5198 asm("D_800E6480");
/* Event op: bind this actor to a party slot and reset its follow trail. */
void func_800C5198(void) {
    u32 n = func_800BAA38_h5198(func_800BAA90_h5198(func_800B5C1C_h5198(1)));
    s32 i;

    if (n != -1) {
        Gp_h5198->b26D = 0;
        if (n == 0) {
            D_800E3C6C_s_h5198.v = D_800E6474_h5198;
            Gp_h5198->f38 |= 1;
        }
        Gp_h5198->h116 = Gp_h5198->hFE = D_8007E6C0_h5198[n].lo;
        D_800724F0_h5198[n] = D_800E6474_h5198;
        func_800C008C_h5198(Gp_h5198, n);
        if (D_800E6484_h5198 == 0) {
            func_800B5A34_h5198(func_800B5B34_h5198(2));
        }
        if (n < 2) {
            for (i = 0; i < 0x80; i++) {
                D_800E25B0_h5198[n][i].x = Gp_h5198->x >> 16;
                D_800E25B0_h5198[n][i].y = Gp_h5198->y >> 16;
                D_800E25B0_h5198[n][i].z = Gp_h5198->z >> 16;
            }
        }
        Gp_h5198->f38 |= 0x400000;
    } else {
        D_800E6478_h5198 = 1;
        D_800E6480_h5198 = 1;
        Gp_h5198->f38 |= 0x30;
    }
    Gp_h5198->f274 |= 0x800;
    Gp_h5198->st += 3;
}

s32 rand(void);
void func_800C533C(void) {
    *(s16 *)(D_1F800004 + 0x238) = (rand() & 0x3FF) + 0x200;
}

typedef struct { u8 p[0x14]; u8 b14; u8 q[3]; u8 b18; u8 b19; } S8007E9E8;
extern S8007E9E8 D_8007E9E8;
void func_800C5370(void) {
    s32 r = 0;
    if (D_8007E9E8.b14 == 1) {
        if ((u32)(D_8007E9E8.b19 - 0x4C) >= 0x69 || D_8007E9E8.b18 < 0x4C || D_8007E9E8.b18 >= 0xB5) {
            r = 1;
        }
    }
    if (r) {
        *(s32 *)(D_1F800004 + 0x228) += 3;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(1);
    }
}

#define gte_ldlvl_h540C(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_sqr0_h540C() __asm__ volatile ("nop; nop; sqr 0")
#define gte_stlvnl_h540C(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s32 x, y, z, w; } Vc_h540C;
typedef struct Pl_h540C {
    u8 p0[0x38];
    s32 w38, w3C, w40, w44;
    u8 p48[0x14];
    s32 w5C, w60, w64;
    u8 p68[0x14];
    s32 w7C, w80;
    u8 p84[0x5C];
    u16 hE0, hE2, hE4, hE6, hE8, hEA, hEC, hEE, hF0, hF2, hF4, hF6, hF8, hFA, hFC, hFE;
    u8 p100[0xC];
    u16 h10C;
    u8 p10E[0x11A];
    s32 w228;
    u8 p22C[0xC];
    s16 h238, h23A;
    u8 p23C[0x16];
    u16 h252;
    u8 p254[0xC];
    s16 h260;
    u8 p262[0xE];
    union { u32 w; struct { u32 f0 : 17, f17 : 1, f18 : 1, f19 : 13; } b; } u;
    u32 w274;
} Pl_h540C;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC; u16 hE, h10, h12; } Tr_h540C;
typedef struct { u8 p[0xC]; u8 bC, bD; } Tk_h540C;
typedef struct { u8 p[0x5C]; Tk_h540C *w5C; s32 w60; s32 *w64; u8 p1[0xC]; Pl_h540C *w74; u8 p2[0x30]; } Gm_h540C;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[4]; u16 h222; u8 p2[0x68]; s16 h28C[2], h290[2]; u8 p3[0x438]; u32 w6CC; u8 p4[0x5E]; u16 h72E; } St_h540C;
typedef struct { u8 p[0xA8]; s32 wA8, wAC, wB0; u8 p1[0x18]; } Eq_h540C;
typedef struct { u8 p[0x14]; u8 b14, b15, b16, b17, b18, b19; } Pd_h540C;
extern Pl_h540C *D_1F800004_h540C asm("D_1F800004");
extern s32 D_8007E6C0_h540C[] asm("D_8007E6C0");
extern Eq_h540C D_8006EBC8_h540C[] asm("D_8006EBC8");
extern s16 D_800E61F2_h540C asm("D_800E61F2");
extern St_h540C D_800E3A50_h540C asm("D_800E3A50");
extern u16 D_800E417E_h540C asm("D_800E417E");
extern Gm_h540C D_800E2508_h540C asm("D_800E2508");
extern Tr_h540C D_800E25B0_h540C[][128] asm("D_800E25B0");
extern s32 D_8007E6AC_h540C asm("D_8007E6AC");
extern Pd_h540C D_8007E9E8_h540C asm("D_8007E9E8");
extern s32 D_800E3A1C_h540C asm("D_800E3A1C");
extern s32 D_800E561C_h540C asm("D_800E561C");
extern u16 D_800E167C_h540C[] asm("D_800E167C");
extern u8 D_800E39E8_h540C asm("D_800E39E8");
extern s32 D_800E6408_h540C asm("D_800E6408");
extern s32 D_8007E6CC_h540C asm("D_8007E6CC");
extern s32 D_800E6474_h540C asm("D_800E6474");
extern s32 D_800724F4_h540C asm("D_800724F4");
extern u8 D_800E5630_h540C asm("D_800E5630");
extern s32 func_800AF4B4_h540C(s32, s32) asm("func_800AF4B4");
extern s32 func_80027684_h540C(s32, s32) asm("func_80027684");
extern s32 func_80025044_h540C(s32) asm("func_80025044");
extern s32 func_80025114_h540C(s32) asm("func_80025114");
extern void func_800C533C_h540C(void) asm("func_800C533C");
extern void func_800B569C_h540C(s32, s32) asm("func_800B569C");
extern s32 func_800AF46C_h540C(s32, s32, s32) asm("func_800AF46C");
extern void VectorNormal_h540C(Vc_h540C *, Vc_h540C *) asm("VectorNormal");
extern s32 SquareRoot0_h540C(s32) asm("SquareRoot0");
extern s32 rand_h540C(void) asm("rand");
#define P_h540C D_1F800004_h540C
#define ANIM_h540C(n) { P_h540C->hF4 = P_h540C->n; P_h540C->w274 |= 0x100; }
#define RUN_h540C() { ANIM_h540C(hE4) P_h540C->u.w |= 2; }
#define WALK_h540C() { ANIM_h540C(hE2) P_h540C->u.w &= ~2; }
#define ATTR_h540C(t, n) D_800E2508_h540C.w64[D_800E2508_h540C.w5C[D_800E25B0_h540C[t][n].hC].bC]
void func_800C540C(void) {
    Vc_h540C a;
    Vc_h540C b;
    s32 i, na, nb, t, n, ang;
    s32 x, y, z;
    s32 d, d2;
    s32 sp;
    s32 st;
    s32 k;
    Tr_h540C *e;

    na = 0;
    nb = 0;
    for (i = 0; i < 3; i++) {
        s32 id = D_8007E6C0_h540C[i];

        if (id != 0xFF) {
            s32 f = D_8006EBC8_h540C[id].wA8 | D_8006EBC8_h540C[id].wB0;

            if (f & 0x10) {
                na++;
            }
            if (f & 0x20) {
                nb++;
            }
        }
    }
    st = D_800E61F2_h540C;
    if ((P_h540C->w38 & 1) && (P_h540C->w7C & 0xC800)) {
        st = 0;
    }
    if (!((D_800E3A50_h540C.w6CC >> 4) & 1) && st == 0) {
        if (P_h540C->w38 & 1) {
            if (!(D_800E3A50_h540C.w6CC & 6)) {
                if ((D_800E417E_h540C & 0x40) && na == 0) {
                    if (!(D_8007E6AC_h540C & 1)) {
                        RUN_h540C()
                    } else {
                        WALK_h540C()
                    }
                } else {
                    if ((D_8007E6AC_h540C & 1) && na == 0) {
                        RUN_h540C()
                    } else {
                        WALK_h540C()
                    }
                }
                if (D_8007E9E8_h540C.b14 == 1) {
                    D_800E3A1C_h540C = func_800AF4B4_h540C(0x7F - D_8007E9E8_h540C.b19, D_8007E9E8_h540C.b18 - 0x7F);
                    D_800E561C_h540C = D_800E3A1C_h540C;
                    if (D_8007E9E8_h540C.b19 >= 0x4C && D_8007E9E8_h540C.b19 <= 0xB4 && D_8007E9E8_h540C.b18 >= 0x4C && D_8007E9E8_h540C.b18 <= 0xB4) {
                        P_h540C->hF8 = D_800E167C_h540C[(D_800E417E_h540C >> 12) ^ 0xF];
                        D_800E3A1C_h540C = 0;
                        D_800E561C_h540C = 0;
                    } else {
                        P_h540C->hF8 = -func_80027684_h540C(0x7F - D_8007E9E8_h540C.b19, D_8007E9E8_h540C.b18 - 0x7F) & 0xFFF;
                        if (D_800E3A1C_h540C >= 0x7D && (D_8007E6AC_h540C & 2)) {
if ((D_800E417E_h540C & 0x40) && (D_8007E6AC_h540C & 1)) {
walk:
WALK_h540C()
} else {
if (na != 0) goto walk;
RUN_h540C()
}
                        }
                    }
                    if (!(D_8007E9E8_h540C.b17 >= 0x4C && D_8007E9E8_h540C.b17 <= 0xB4 && D_8007E9E8_h540C.b16 >= 0x4C && D_8007E9E8_h540C.b16 <= 0xB4)) {
                        P_h540C->hFA = (-func_80027684_h540C(0x7F - D_8007E9E8_h540C.b17, D_8007E9E8_h540C.b16 - 0x7F) & 0xFFF) | 0x8000;
                    }
                } else {
                    P_h540C->hF8 = D_800E167C_h540C[(D_800E417E_h540C >> 12) ^ 0xF];
                }
                if (P_h540C->w7C & 0xC800) {
                    WALK_h540C()
                }
                if ((D_800E3A50_h540C.w6CC >> 15) & 1) {
                    RUN_h540C()
                }
                if (D_800E39E8_h540C == 1) {
                    P_h540C->hF8 |= 0x8000;
                }
                if (!(P_h540C->hF8 & 0x8000) && nb != 0) {
                    P_h540C->hF8 = (P_h540C->hF8 + ((func_80025044_h540C(D_800E6408_h540C) << 9) >> 12)) & 0xFFF;
                }
                if (!(P_h540C->hF8 & 0x8000) || (P_h540C->w7C & 0x800)) {
                    if (P_h540C->w7C & 0x10000) {
                        if (!((P_h540C->u.w >> 1) & 1)) {
                            D_8007E6CC_h540C += 2;
                        } else {
                            D_8007E6CC_h540C += 5;
                        }
                    } else {
                        D_8007E6CC_h540C = 0;
                    }
                    func_800C533C_h540C();
                    if (!(P_h540C->hF8 & 0x8000)) {
                        P_h540C->hF8 = (P_h540C->hF8 + D_800E3A50_h540C.h222) & 0xFFF;
                    } else {
                        ANIM_h540C(hE0)
                    }
                    func_800B569C_h540C(D_800E6474_h540C, 0);
                }
            } else {
                P_h540C->hF8 = P_h540C->hFC | 0x8000;
                ANIM_h540C(hE0)
            }
        } else {
            P_h540C->w38 |= 0xC0;
            x = P_h540C->w3C >> 16;
            z = P_h540C->w44 >> 16;
            y = P_h540C->w40 >> 16;
            d = func_800AF46C_h540C(x - (D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w3C >> 16), y - (D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w40 >> 16), z - (D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w44 >> 16));
            if (D_800724F4_h540C == D_800E6474_h540C) {
                d2 = d;
                t = 0;
            } else {
                t = 1;
                d2 = func_800AF46C_h540C(x - (D_800E2508_h540C.w74[D_800724F4_h540C].w3C >> 16), y - (D_800E2508_h540C.w74[D_800724F4_h540C].w40 >> 16), z - (D_800E2508_h540C.w74[D_800724F4_h540C].w44 >> 16));
            }
            if (P_h540C->u.b.f18 == 1) {
                n = P_h540C->h260;
                goto found;
            } else if (P_h540C->u.b.f17 == 1) {
                n = P_h540C->h260;
                P_h540C->w3C = D_800E25B0_h540C[t][n].h0 << 16;
                P_h540C->w40 = D_800E25B0_h540C[t][n].h2 << 16;
                P_h540C->w44 = D_800E25B0_h540C[t][n].h4 << 16;
                P_h540C->hFA = P_h540C->hF8 = D_800E25B0_h540C[t][n].hE;
                P_h540C->hF4 = D_800E25B0_h540C[t][n].h10;
                P_h540C->w274 |= 0x100;
                if (!(ATTR_h540C(t, n) & 0x800) || n == ((D_800E3A50_h540C.h28C[t] - 1) & 0x7F)) {
                    P_h540C->u.w &= ~0x20000;
                } else {
                    P_h540C->h260 = (P_h540C->h260 + 1) & 0x7F;
                }
                goto done;
            } else if (d < 0x50 && D_800E5630_h540C == 0) {
                sp = P_h540C->h10C;
                x = D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w3C;
z = D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w44;
x = (x >> 16) - (P_h540C->w3C >> 16);
z = (z >> 16) - (P_h540C->w44 >> 16);
ang = func_80027684_h540C(z, x) & 0xFFF;
                if ((((D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].hFA & 0xFFF) + ang) & 0xFFF) > t + 0x7FF) {
                    ang += 0x80;
                } else {
                    ang -= 0x80;
                }
                x = -func_80025114_h540C(ang) << 11;
                z = func_80025044_h540C(ang) << 11;
                x += D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w3C;
                y = D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w40;
                z = D_800E2508_h540C.w74[D_800E3A50_h540C.h21C].w44 - z;
                a.x = (x >> 16) - (P_h540C->w3C >> 16);
                a.y = (y >> 16) - (P_h540C->w40 >> 16);
                a.z = (z >> 16) - (P_h540C->w44 >> 16);
                VectorNormal_h540C(&a, &b);
                P_h540C->w3C += b.x * sp;
                P_h540C->w40 += b.y * sp;
                P_h540C->w44 += b.z * sp;
                P_h540C->hFA = P_h540C->hF8 = -func_80027684_h540C(z, x) & 0xFFF;
                P_h540C->hFA = P_h540C->hF8 = -ang & 0xFFF;
                P_h540C->u.w |= 0x400;
                ANIM_h540C(hE2)
                func_800C533C_h540C();
                if (t == 0) {
                    func_800B569C_h540C(D_800E6474_h540C, 1);
                }
            } else if (d2 > 0xC8) {
                n = (D_800E3A50_h540C.h28C[t] - 1) & 0x7F;
                ang = 0x64;
                if (!(ATTR_h540C(t, n) & 0xC800) && !(P_h540C->w7C & 0xC800)) {
                    ang = 0x32;
                }
                for (i = 0; i < 0x80; i++) {
                    a.x = x - D_800E25B0_h540C[t][n].h0;
                    a.y = y - D_800E25B0_h540C[t][n].h2;
                    a.z = z - D_800E25B0_h540C[t][n].h4;
                    gte_ldlvl_h540C(&a);
                    gte_sqr0_h540C();
                    gte_stlvnl_h540C(&b);
                    if (SquareRoot0_h540C(b.x + b.y + b.z) < ang) {
                        break;
                    }
                    n = (n - 1) & 0x7F;
                }
found:
                D_800E3A50_h540C.h290[t] = n;
                sp = P_h540C->h10C - ((t + 1) << 4);
                if (d2 > 0xE6) {
                    sp += P_h540C->h10C >> 1;
                    sp += 0x20;
                    ANIM_h540C(hE4)
                }
                if (d2 > 0x15E) {
                    sp = P_h540C->h10C * 3;
                    ANIM_h540C(hE4)
                } else if (d2 < 0xFA) {
                    ANIM_h540C(hE2)
                }
                if (!((P_h540C->u.w >> 18) & 1)) {
                    if (ATTR_h540C(t, n) & 0x800) {
                        P_h540C->h260 = n;
                        P_h540C->u.w |= 0x20000;
                        P_h540C->u.w |= 0x40000;
                    }
                } else {
                    d2 = func_800AF46C_h540C(D_800E25B0_h540C[t][n].h0 - (P_h540C->w3C >> 16), D_800E25B0_h540C[t][n].h2 - (P_h540C->w40 >> 16), D_800E25B0_h540C[t][n].h4 - (P_h540C->w44 >> 16));
if ((d2 << 4) <= sp * 2) {
                        P_h540C->u.w &= ~0x40000;
                    }
                }
                a.x = D_800E25B0_h540C[t][n].h0 - (P_h540C->w3C >> 16);
                a.y = D_800E25B0_h540C[t][n].h2 - (P_h540C->w40 >> 16);
                a.z = D_800E25B0_h540C[t][n].h4 - (P_h540C->w44 >> 16);
                VectorNormal_h540C(&a, &b);
                P_h540C->w3C += b.x * sp;
                P_h540C->w40 += b.y * sp;
                P_h540C->w44 += b.z * sp;
                P_h540C->hFA = P_h540C->hF8 = -func_80027684_h540C(D_800E25B0_h540C[t][n].h4 - (P_h540C->w44 >> 16), D_800E25B0_h540C[t][n].h0 - (P_h540C->w3C >> 16)) & 0xFFF;
done:
                P_h540C->w80 = k = D_800E25B0_h540C[t][n].hC;
                P_h540C->w7C = D_800E2508_h540C.w64[D_800E2508_h540C.w5C[k].bC];
                P_h540C->w5C = D_800E25B0_h540C[t][n].h6;
                P_h540C->w60 = D_800E25B0_h540C[t][n].h8;
                P_h540C->w64 = D_800E25B0_h540C[t][n].hA;
                if (t == 0) {
                    func_800B569C_h540C(D_800E6474_h540C, 1);
                }
                func_800C533C_h540C();
            } else {
                ANIM_h540C(hE0)
            }
        }
        if ((P_h540C->hF8 & 0x8000) && !(P_h540C->u.w & 0x60000)) {
            ANIM_h540C(hE0)
        }
    } else {
        P_h540C->hF8 = P_h540C->hFC | 0x8000;
    }
    if (!(D_800E3A50_h540C.w6CC & 6) && !(P_h540C->u.w & 0x60000)) {
        if (P_h540C->h238 > 0) {
            P_h540C->h238--;
        } else {
            ANIM_h540C(h252)
            if (P_h540C->h23A > 0) {
                P_h540C->h23A--;
            } else {
                P_h540C->h23A = (rand_h540C() & 0x3FF) + 0x100;
                if (rand_h540C() & 1) {
                    P_h540C->h252 = P_h540C->hEA;
                } else {
                    P_h540C->h252 = P_h540C->hE0;
                }
            }
        }
    }
    P_h540C->w228++;
}

typedef struct { u8 p[0x228]; s32 pc; } C800C6550;
extern C800C6550 *D_1F800004_c asm("D_1F800004");
void func_800C540C(void);
void func_800C6550(void) {
    s32 pc = D_1F800004_c->pc;
    func_800C540C();
    D_1F800004_c->pc = pc;
    D_800E6480 = 1;
}

void func_800C659C(void) {
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { s16 a; s16 b; u8 r[16]; } T800C65BC;
typedef struct { u8 p[0x11C]; T800C65BC s[13]; u8 pad[8]; s32 pc; s32 idx; } C800C65BC;
extern C800C65BC *D_1F800004_d asm("D_1F800004");
extern s32 D_800E6478;
void func_800C65BC(void) {
    C800C65BC *c = D_1F800004_d;
    D_800E6480 = 1;
    c->s[c->idx].a = 0xF;
    D_800E6478 = 1;
    c->s[c->idx].b = 0xFF;
}

void func_800C6614(void) {
    *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(1);
}

__asm__(".section .rodata\n.align 3\n.section .text");

typedef struct { u8 p[0x228]; s32 w228; } Vm_h6644;
extern void func_800C6644_h6644(void) asm("func_800C6644");
extern Vm_h6644 *D_1F800004_h6644 asm("D_1F800004");
extern s32 D_800E14B8_h6644 asm("D_800E14B8");
extern u16 func_800B5BEC_h6644(s32) asm("func_800B5BEC");
extern s32 func_800B5B34_h6644(u16) asm("func_800B5B34");
extern s32 func_800B5AF4_h6644(u16) asm("func_800B5AF4");
extern s16 func_800B5BB4_h6644(s32) asm("func_800B5BB4");
void func_800C6644_h6644(void) {
    s32 b = 0;
    s32 a = b;
    s32 n;

    switch (((u8 *)(D_1F800004_h6644->w228 + D_800E14B8_h6644))[5] & 0xF0) {
    case 0:
        a = func_800B5B34_h6644(func_800B5BEC_h6644(1));
        b = func_800B5B34_h6644(func_800B5BEC_h6644(3));
        if (func_800B5AF4_h6644(func_800B5BEC_h6644(1)) != 0) {
            b &= 0xFFFF;
        } else {
            b = (s16)b;
        }
        break;
    case 0x40:
        a = func_800B5B34_h6644(func_800B5BEC_h6644(1));
        b = func_800B5BB4_h6644(3);
        if (func_800B5AF4_h6644(func_800B5BEC_h6644(1)) != 0) {
            b &= 0xFFFF;
        }
        break;
    case 0x80:
        a = func_800B5BB4_h6644(1);
        b = func_800B5B34_h6644(func_800B5BEC_h6644(3));
        if (func_800B5AF4_h6644(func_800B5BEC_h6644(3)) != 0) {
            a &= 0xFFFF;
        }
        break;
    case 0xC0:
        a = func_800B5BB4_h6644(1);
        b = func_800B5BB4_h6644(3);
        break;
    }
    n = 0;
    switch (((u8 *)(D_1F800004_h6644->w228 + D_800E14B8_h6644))[5] & 0xF) {
    case 0:
        if (a == b) n++;
        break;
    case 1:
        if (a != b) n++;
        break;
    case 2:
        if (a > b) n++;
        break;
    case 3:
        if (a < b) n++;
        break;
    case 4:
        if (a >= b) n++;
        break;
    case 5:
        if (a <= b) n++;
        break;
    case 6:
        if (a & b) n++;
        break;
    case 7:
        if (a != b) n++;
        break;
    case 8:
        if (a | b) n++;
        break;
    case 9:
        if (a & b) n++;
        break;
    case 10:
        if (~a & b) n++;
        break;
    }
    if (n == 1) {
        D_1F800004_h6644->w228 += 8;
    } else {
        D_1F800004_h6644->w228 = func_800B5BEC_h6644(6);
    }
}

__asm__(".section .rodata\n.align 3\n.section .text");

typedef struct { u8 p[0x218]; s32 r[4]; } C800C68E0;
void func_800C68E0(void) {
    C800C68E0 *c = (C800C68E0 *)D_1F800004;
    if (((u8 *)c)[0x26F] != 4) {
        c->r[((u8 *)c)[0x26F]] = *(s32 *)((u8 *)c + 0x228) + 3;
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(1);
        D_1F800004[0x26F]++;
    } else {
        D_800E6480 = 1;
    }
}

void func_800C6958(void) {
    C800C65BC *c = D_1F800004_d;
    u8 n = ((u8 *)c)[0x26F];
    if (n == 0) {
        D_800E6478 = 1;
        c->s[c->idx].a = 0xF;
        D_800E6480 = 1;
        c->s[c->idx].b = 0xFF;
    } else {
        C800C68E0 *d;
        ((u8 *)c)[0x26F] = n - 1;
        d = (C800C68E0 *)D_1F800004_d;
        *(s32 *)((u8 *)d + 0x228) = d->r[((u8 *)d)[0x26F]];
    }
}

typedef struct { s32 f0; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; s16 h10; s16 h12; } SL_c69;
typedef struct { u8 p[0x118]; SL_c69 s[8]; u8 q[0x22C - 0x1B8]; s32 idx; } C_c69;
extern C_c69 *D_1F800004_c69 asm("D_1F800004");
extern s32 D_800E6474;
extern s32 D_800E6480;
s32 func_800B5AD0(s32, s32);
void func_800C69EC(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (D_1F800004_c69->s[i].h4 == 7) {
            s32 v = func_800B5AD0(D_800E6474, 1);
            C_c69 *c = D_1F800004_c69;
            c->s[i].f0 = v;
            c->s[i].h4 = 0xF;
            c->s[i].hA = -1;
            c->s[i].f0 = 0xFFFF;
            c->s[i].h8 = 0;
            c->s[i].h10 = 0;
            c->s[i].hC = 0;
            c->s[i].hE = 0;
            c->s[i].h6 = 0xFF;
        }
    }
    D_1F800004_c69->s[D_1F800004_c69->idx].h4 = 0xF;
    D_800E6480 = 1;
    D_1F800004_c69->s[D_1F800004_c69->idx].h6 = 0xFF;
}

typedef struct { s32 w0; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Sl_h6AEC;
typedef struct { u8 p[0x118]; Sl_h6AEC s[8]; u8 p1[0x70]; s32 w228, w22C; u8 p2[0x3F]; u8 b26F; s32 w270; u8 p3[4]; } Ct_h6AEC;
extern Ct_h6AEC *D_1F800004_h6AEC asm("D_1F800004");
extern Ct_h6AEC *D_800E257C_h6AEC asm("D_800E257C");
extern s32 D_800E6480_h6AEC asm("D_800E6480");
/* Reset the script slots of the running object. */
s32 func_800C6AEC(void) {
    s32 i;
    Ct_h6AEC *q, *c;
    Ct_h6AEC **pp;

    for (i = 0; i < 8; i++) {
        D_1F800004_h6AEC->s[i].h8 = 0;
        D_1F800004_h6AEC->s[i].h10 = 0;
        D_1F800004_h6AEC->s[i].hC = 0;
        D_1F800004_h6AEC->s[i].hE = 0;
        D_1F800004_h6AEC->s[i].h4 = 0xF;
        D_1F800004_h6AEC->s[i].hA = -1;
        D_1F800004_h6AEC->s[i].w0 = 0xFFFF;
        D_1F800004_h6AEC->s[i].h6 = 0xFF;
        D_1F800004_h6AEC->s[i].h12 = 0;
    }
    c = D_1F800004_h6AEC;
    pp = &D_800E257C_h6AEC;
    q = (Ct_h6AEC *)(i * 0x278 + (s32)*pp);
    q->b26F = 0;
    D_800E6480_h6AEC = 1;
    q->w270 &= ~0x80;
    c->w22C = 0;
    c->w228 = 0;
    c->w270 &= ~1;
}

extern s32 D_800724F0[];
extern s32 D_800724F4;
extern s32 D_800724F8;
extern s32 D_800E6474;
s32 func_800BAA38(s32);
s32 func_800C6BA4(s32 n) {
    s32 v = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + n];
    if (v == 0xFF) {
        v = D_800724F0[0];
    } else if (v == 0xFE) {
        v = D_800724F4;
    } else if (v == 0xFD) {
        v = D_800724F8;
    } else {
        if (v == 0xFB) {
            v = D_800E6474;
        }
        if (v >= 0x80) {
            v = func_800BAA38(v - 0x80);
            if (v == -1) {
                v = 0xFF;
            } else {
                v = D_800724F0[v];
            }
        }
    }
    return v;
}

s32 func_800C6C78(u8 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < 8; i++, arg0 += 0x14) {
        if (arg1 == *(s16 *)(arg0 + 0x11E)) {
            return -1;
        }
    }
    return 0;
}

typedef struct { s32 f0; s16 h4; s16 h6; s16 h8; s16 hA; s32 fC; s16 h10; s16 h12; } L_c6c;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0x118 - 0x3C]; L_c6c s[8]; u8 p2[0x228 - 0x1B8]; s32 pc; s32 idx; u8 p3[0x278 - 0x230]; } A_c6c;
extern A_c6c *D_1F800004_c6c asm("D_1F800004");
extern A_c6c *D_800E257C_c6c asm("D_800E257C");
void func_800C6CA8(void) {
    s32 id;
    A_c6c *a;
    s32 i;
    id = func_800C6BA4(1);
    if (func_800BDAA0() == -1) {
        D_800E6480 = 1;
        return;
    }
    if (id != 0xFF) {
        a = &D_800E257C_c6c[id];
        if (a->f38 & 0x10) {
            D_1F800004_c6c->s[D_1F800004_c6c->idx].h10 = 0;
            a->s[D_1F800004_c6c->s[D_1F800004_c6c->idx].h12].h8 = 0;
        } else if (func_800C6C78((u8 *)a, D_800E14B8[D_1F800004_c6c->pc + 2] & 0x1F) != -1) {
            for (i = 0; i < 8; i++) {
                if (a->s[i].h4 == 15 && a->s[i].h8 == 0) {
                    a->s[i].f0 = func_800B5AD0(id, D_800E14B8[D_1F800004_c6c->pc + 2] & 0x1F);
                    a->s[i].h4 = D_800E14B8[D_1F800004_c6c->pc + 2] >> 5;
                    a->s[i].h6 = D_800E14B8[D_1F800004_c6c->pc + 2] & 0x1F;
                    D_1F800004_c6c->pc += 3;
                    return;
                }
            }
            return;
        }
    }
    D_1F800004_c6c->pc += 3;
}

typedef struct { s32 w0; s16 h4, h6, h8; u8 p[6]; s16 h10, h12; } Ew_h6E9C;
typedef struct { u8 p[0x38]; s32 w38; u8 p1[0xDC]; Ew_h6E9C e[8]; u8 p2[0x70]; s32 w228, w22C; u8 p3[0x48]; } Ox_h6E9C;
typedef struct { u8 p[0x74]; Ox_h6E9C *w74; } Fx_h6E9C;
extern void func_800C6E9C_h6E9C(void) asm("func_800C6E9C");
extern s32 func_800C6BA4_h6E9C(s32) asm("func_800C6BA4");
extern s32 func_800BDAA0_h6E9C(void) asm("func_800BDAA0");
extern s32 D_800E6480_h6E9C asm("D_800E6480");
extern Fx_h6E9C D_800E2508_h6E9C asm("D_800E2508");
extern Ox_h6E9C *D_1F800004_h6E9C asm("D_1F800004");
extern u8 *D_800E14B8_h6E9C asm("D_800E14B8");
extern s32 func_800C6C78_h6E9C(Ox_h6E9C *, s32) asm("func_800C6C78");
extern s32 func_800B5AD0_h6E9C(s32, s32) asm("func_800B5AD0");
void func_800C6E9C_h6E9C(void) {
    s32 r = func_800C6BA4_h6E9C(1);
    s32 i, t;
    Ox_h6E9C *o;

    if (func_800BDAA0_h6E9C() == -1) {
        D_800E6480_h6E9C = 1;
        return;
    }
    if (r != 0xFF) {
        o = &D_800E2508_h6E9C.w74[r];
        if (o->w38 & 0x10) {
            D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h10 = 0;
            o->e[D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h12].h8 = 0;
        } else {
            switch (D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h10) {
            case 0:
                if (func_800C6C78_h6E9C(o, D_800E14B8_h6E9C[D_1F800004_h6E9C->w228 + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (o->e[i].h4 == 15 && o->e[i].h8 == 0) {
                        o->e[i].w0 = func_800B5AD0_h6E9C(r, D_800E14B8_h6E9C[D_1F800004_h6E9C->w228 + 2] & 0x1F);
                        o->e[i].h4 = D_800E14B8_h6E9C[D_1F800004_h6E9C->w228 + 2] >> 5;
                        o->e[i].h6 = D_800E14B8_h6E9C[D_1F800004_h6E9C->w228 + 2] & 0x1F;
                        D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h12 = i;
                        o->e[D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h12].h8 = 1;
                        D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h10 = 1;
                        return;
                    }
                }
                return;
            case 1:
                t = D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h12;
                if (o->w22C == t || o->e[t].h4 == 15) {
                    D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h10 = 2;
                } else {
                    D_800E6480_h6E9C = 1;
                }
                return;
            case 2:
                if (o->e[D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h12].h4 == 15) {
                    D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h10 = 0;
                    o->e[D_1F800004_h6E9C->e[D_1F800004_h6E9C->w22C].h12].h8 = 0;
                    D_1F800004_h6E9C->w228 += 3;
                } else {
                    D_800E6480_h6E9C = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    D_1F800004_h6E9C->w228 += 3;
}

typedef struct { s32 w0; s16 h4, h6, h8, hA; s32 wC; s16 h10, h12; } Ev_h7218;
typedef struct { u8 p[0x38]; s32 w38; u8 p1[0xDC]; Ev_h7218 e[8]; u8 p2[0x70]; s32 w228, w22C; u8 p3[0x48]; } Ob_h7218;
extern Ob_h7218 *D_1F800004_h7218 asm("D_1F800004");
extern u8 *D_800E14B8_h7218 asm("D_800E14B8");
extern Ob_h7218 *D_800E257C_h7218 asm("D_800E257C");
extern s32 D_800E6480_h7218 asm("D_800E6480");
extern s32 func_800BDAA0_h7218(void) asm("func_800BDAA0");
extern s32 func_800C6BA4_h7218(s32) asm("func_800C6BA4");
extern s32 func_800C6C78_h7218(Ob_h7218 *, s32) asm("func_800C6C78");
extern s32 func_800B5AD0_h7218(s32, s32) asm("func_800B5AD0");
void func_800C7218(void) {
    s32 id, i;
    Ob_h7218 *p;

    if (func_800BDAA0_h7218() == -1) {
        D_800E6480_h7218 = 1;
        return;
    }
    id = func_800C6BA4_h7218(1);
    if (id != 0xFF) {
        p = &D_800E257C_h7218[id];
        if (p->w38 & 0x10) {
            D_1F800004_h7218->e[D_1F800004_h7218->w22C].h10 = 0;
            p->e[D_1F800004_h7218->e[D_1F800004_h7218->w22C].h12].h8 = 0;
        } else {
            switch (D_1F800004_h7218->e[D_1F800004_h7218->w22C].h10) {
            case 0:
                if (func_800C6C78_h7218(p, D_800E14B8_h7218[D_1F800004_h7218->w228 + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (p->e[i].h4 == 0xF && p->e[i].h8 == 0) {
                        p->e[i].w0 = func_800B5AD0_h7218(id, D_800E14B8_h7218[D_1F800004_h7218->w228 + 2] & 0x1F);
                        p->e[i].h4 = D_800E14B8_h7218[D_1F800004_h7218->w228 + 2] >> 5;
                        p->e[i].h6 = D_800E14B8_h7218[D_1F800004_h7218->w228 + 2] & 0x1F;
                        D_1F800004_h7218->e[D_1F800004_h7218->w22C].h12 = i;
                        p->e[D_1F800004_h7218->e[D_1F800004_h7218->w22C].h12].h8 = 1;
                        D_1F800004_h7218->e[D_1F800004_h7218->w22C].h10 = 1;
                        return;
                    }
                }
                return;
            case 1:
                if (p->w22C == D_1F800004_h7218->e[D_1F800004_h7218->w22C].h12 || p->e[D_1F800004_h7218->e[D_1F800004_h7218->w22C].h12].h4 == 0xF) {
                    D_1F800004_h7218->w228 += 3;
                    D_1F800004_h7218->e[D_1F800004_h7218->w22C].h10 = 0;
                    p->e[D_1F800004_h7218->e[D_1F800004_h7218->w22C].h12].h8 = 0;
                } else {
                    D_800E6480_h7218 = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    D_1F800004_h7218->w228 += 3;
}

typedef struct { s32 f0; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; s16 h10; s16 h12; } SL_c75;
typedef struct { u8 p[0x38]; u32 f38; u8 p2[0x118 - 0x3C]; SL_c75 s[8]; u8 q[0x228 - 0x1B8]; s32 pc; s32 idx; u8 r[0x26C - 0x230]; u8 b26C; } C_c75;
typedef struct { u8 p[0x54B]; u8 b54B; } M_c75;
extern C_c75 *D_1F800004_c75 asm("D_1F800004");
extern M_c75 *D_800E4190_c75[] asm("D_800E4190");
extern s32 D_800E6474_c75 asm("D_800E6474");
extern s32 D_800E6470;
extern s32 D_800E6480;
s32 func_800CF53C(); s32 func_800CF59C(); s32 func_800CF4DC(); void func_800CF390();
void func_800C7558(void) {
    s32 r;
    if (func_800CF53C(D_800E6474_c75) == -1) {
        D_800E6470 += 0x20;
        func_800B5B98(4, D_1F800004_c75->b26C);
        D_800E6480 = 1;
        D_1F800004_c75->pc += 1;
        return;
    }
    if (D_1F800004_c75->f38 & 0x8000) {
        r = func_800CF59C(D_800E6474_c75);
        if (r != -1) {
            if (!(D_800E4190_c75[r]->b54B & 1)) {
                C_c75 *c;
                r = func_800CF4DC(D_800E6474_c75);
                if (r != -1) {
                    DrawSync(0);
                    func_800CF390(r);
                }
                c = D_1F800004_c75;
                c->s[c->idx].h4 = 0xF;
                D_800E6480 = 1;
                c->s[c->idx].h6 = 0xFF;
            }
        }
    }
    D_800E6480 = 1;
}

typedef struct {
    u8 p[0x546]; u8 f546; u8 f547;
    u32 b0 : 1; u32 bf : 9; u32 b10 : 3; u32 b13 : 1; u32 b14 : 2; u32 b16 : 1; u32 b17 : 15;
} O_c76;
extern O_c76 *D_800E4190_c76[] asm("D_800E4190");
typedef struct { u8 p[0x228]; s32 pc; } C_c76;
extern C_c76 *D_1F800004_c76 asm("D_1F800004");
extern s32 D_800E6474;
extern s32 D_800E640C;
extern s32 D_800E6410;
extern s32 D_800E6480;
s32 func_800CF53C(s32);
s32 func_800CF4DC(s32);
void func_800C76C4(void) {
    if (func_800CF53C(D_800E6474) == 0) {
        s32 i = func_800CF4DC(D_800E6474);
        D_800E4190_c76[i]->b13 = 0;
        D_800E4190_c76[i]->bf = D_800E4190_c76[i]->f546 = D_800E14B8[D_1F800004_c76->pc + 1] >> 4;
        D_800E4190_c76[i]->f547 = D_800E14B8[D_1F800004_c76->pc + 1] & 0xF;
        D_800E4190_c76[i]->b16 = 1;
        D_800E640C = D_800E14B8[D_1F800004_c76->pc + 1] >> 4;
        D_800E6410 = D_800E14B8[D_1F800004_c76->pc + 1] & 0xF;
    }
    D_1F800004_c76->pc += 2;
    D_800E6480 = 1;
}

s32 func_800C7D18_i(s32, s32) asm("func_800C7D18");
void func_800C77F8(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        *(s32 *)(D_1F800004 + 0x228) += 1;
        if (func_800C7D18_i(v, 1) == -1) {
            *(s32 *)(D_1F800004 + 0x228) -= 1;
        }
        D_800E6480 = 1;
    } else {
        *(s32 *)(D_1F800004 + 0x228) += 8;
    }
}

void func_800C7898(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        *(s32 *)(D_1F800004 + 0x228) += 1;
        if (func_800C7D18_i(v, 1) == -1) {
            *(s32 *)(D_1F800004 + 0x228) -= 1;
        }
        D_800E6480 = 1;
    } else {
        *(s32 *)(D_1F800004 + 0x228) += 6;
    }
}

extern s32 D_800E6474;
void func_800C7D18(s32, s32);
void func_800C7938(void) {
    func_800C7D18(D_800E6474, 0);
}

extern s16 D_800E5628[];
extern u8 D_800E41C8;
extern s32 D_800E545C;
extern s32 D_800E6414;
void func_800C7960(void) {
    s32 i;
    s16 v = -1;
    D_800E41C8 = 0;
    D_800E545C = 0;
    D_800E6414 = -1;
    for (i = 3; i >= 0; i--) {
        D_800E5628[i] = v;
    }
}

extern u8 D_8006EBC8_kb[] asm("D_8006EBC8");
extern u8 D_8006EBF5;
extern s32 D_800E157C;

s32 func_800C79A8(s32 arg0, s32 arg1)
{
  u8 *new_var3;
  unsigned short new_var;
  u8 var_a0;
  new_var3 = &D_800E157C;
  var_a0 = *((((*((s16 *) (((u8 *) (&D_800E257C[arg0])) + 0xFE))) * 2) + arg1) + new_var3);
  if ((var_a0 == 0x2B) && (((u32) (D_8006EBC8_kb[0x2271] - 0x2B)) < 6U))
  {
    new_var = D_8006EBC8_kb[0x2271];
    var_a0 = new_var;
  }
  if (((((u32) D_800E411C) >> 0x12) & 1) && (var_a0 == 1))
  {
    var_a0 = 0x5B;
  }
  if (((var_a0 == 0) && (!((((u32) D_800E411C) >> 0x11) & 1))) && (D_8006EBF5 == 0x31))
  {
    var_a0 = 0x31;
  }
  return var_a0;
}

typedef struct { u8 p0[0xFE]; s16 hFE; u8 p1[0x278 - 0x100]; } A_c7a;
extern A_c7a *D_800E257C_c7a asm("D_800E257C");
extern u8 D_800E41C8_c7a asm("D_800E41C8");
extern s32 D_800E6414_c7a asm("D_800E6414");
extern u16 *D_800E646C_c7a asm("D_800E646C");
extern s32 D_800E545C_c7a asm("D_800E545C");
extern s16 D_800E5628_c7a[] asm("D_800E5628");
s32 func_80044EE0_c7a(s32) asm("func_80044EE0");
s32 func_800C7A74(s32 *out, s32 id, s32 arg2) {
    s32 unused[2];
    s32 v;
    s32 i;
    u16 *p;
    if (D_800E257C_c7a[id].hFE == -1) {
        *out = -1;
        return 0;
    }
    if (func_800BDC08() == -1) {
        return -1;
    }
    v = func_800C79A8(id, arg2);
    if (D_800E41C8_c7a != 0) {
        if (D_800E6414_c7a != v) {
            return -1;
        }
        if (func_80044EE0_c7a(1) != 0) {
            return -1;
        }
        func_80044EE0_c7a(0);
        func_800A54D4(D_800E646C_c7a, ((D_800E545C_c7a & 1) << 5) | 0x300, (D_800E545C_c7a >> 1) << 6, 0, D_800E545C_c7a + 0xF3);
        func_800D6C58(0, D_800E545C_c7a + 0xF3, 0x100, 1, D_800E646C_c7a);
        func_800A544C(D_800E646C_c7a, 0x100);
        func_800D6C94(0, D_800E545C_c7a + 0xF3, 0x100, 1, D_800E646C_c7a);
        p = D_800E646C_c7a;
        for (i = 0; i < 0x100; i++) {
            if (p[i] & 0x7FFF) {
                p[i] = 0xFFFF;
            }
        }
        func_800D6C94(0, D_800E545C_c7a + 0xF7, 0x100, 1, D_800E646C_c7a);
        func_8003D504(D_800E646C_c7a);
        D_800E5628_c7a[D_800E545C_c7a] = D_800E6414_c7a;
        D_800E41C8_c7a = 0;
        D_800E6414_c7a = -1;
        D_800E545C_c7a = (D_800E545C_c7a + 1) & 3;
    }
    for (i = 0; i < 4; i++) {
        if (v == D_800E5628_c7a[i]) {
            *out = i;
            return 0;
        }
    }
    if (D_800E6414_c7a == -1) {
        D_800E6414_c7a = v;
        func_8004582C(5);
        D_800E646C_c7a = (u16 *)func_8003D8F4(func_80044924(D_800E6414_c7a + 0x736), 0, 2);
        func_80045F14(D_800E6414_c7a + 0x736, D_800E646C_c7a, 0);
        D_800E41C8_c7a = 1;
    }
    return -1;
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[0xD6]; u16 hFA; u8 p2[2]; s16 hFE; u8 p3[2]; s16 h102; u8 p4[0x16C]; u32 w270; u8 p5[4]; } Ob_h7D18;
typedef struct { u8 p[0x74]; Ob_h7D18 *w74; } Fs_h7D18;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x4AC]; s16 h6CA; } Es_h7D18;
typedef struct { u8 p[0xCC]; s32 wCC; s16 hD0, hD2, hD4, hD6; u8 p1[0x150]; u8 *w228; } Cx_h7D18;
extern s32 func_800BDC08_h7D18(void) asm("func_800BDC08");
extern s32 D_800724FC_h7D18 asm("D_800724FC");
extern u8 D_800E3A40_h7D18 asm("D_800E3A40");
extern u8 D_800E4182_h7D18 asm("D_800E4182");
extern Ob_h7D18 *D_800E257C_h7D18 asm("D_800E257C");
extern s16 D_800E411A_h7D18 asm("D_800E411A");
extern s32 D_800E14B8_h7D18 asm("D_800E14B8");
extern Cx_h7D18 *D_1F800004_h7D18 asm("D_1F800004");
extern s32 func_800C7A74_h7D18(s32 *, s32, s32) asm("func_800C7A74");
extern s32 D_800E6474_h7D18 asm("D_800E6474");
extern s32 func_800CF53C_h7D18(s32) asm("func_800CF53C");
extern s32 func_800CF624_h7D18(void) asm("func_800CF624");
extern u16 func_800B5BEC_h7D18(s32) asm("func_800B5BEC");
extern s32 func_800D5CC0_h7D18(s32) asm("func_800D5CC0");
extern s32 func_800D65A8_h7D18(s32) asm("func_800D65A8");
extern Fs_h7D18 D_800E2508_h7D18 asm("D_800E2508");
extern s32 func_800D6194_h7D18(s32, s32, s32) asm("func_800D6194");
extern s32 func_800ABDFC_h7D18(s32, s32 *, s32 *, s32) asm("func_800ABDFC");
extern Es_h7D18 D_800E3A50_h7D18 asm("D_800E3A50");
extern s16 *D_800E39E4_h7D18 asm("D_800E39E4");
extern s32 func_800CF26C_h7D18(void) asm("func_800CF26C");
extern s32 D_800E169C_h7D18[] asm("D_800E169C");
extern void func_800D4A10_h7D18(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_800D4A10");
extern s32 func_800C7D18_h7D18(s32) asm("func_800C7D18");
s32 func_800C7D18_h7D18(s32 a) {
    s32 slot, x, y, px, py, x2, y2;
    s32 t;
    s32 msg, tail, up;
    s32 ang, fl, side, win, w, h, tw;
    u8 *q;

    tail = 0;
    up = 0;
    if (func_800BDC08_h7D18() == -1 || D_800724FC_h7D18 != -1 || D_800E3A40_h7D18 != 0) {
        return -1;
    }
    D_800E4182_h7D18 = 1;
    ang = (D_800E257C_h7D18[a].hFA + D_800E411A_h7D18 + D_800E257C_h7D18[a].h22) & 0xFFF;
    if ((D_1F800004_h7D18->w228 + D_800E14B8_h7D18)[3] == 0) {
        fl = D_1F800004_h7D18->wCC;
    } else {
        fl = (D_1F800004_h7D18->w228 + D_800E14B8_h7D18)[3] | (D_1F800004_h7D18->wCC & 0xFF00);
    }
    {
        u32 k = ang - 0x401;
        side = k < 0x800;
    }
    if (fl & 0x1000) {
        side = 0;
    }
    if (fl & 0x800) {
        side = 1;
    }
    if (func_800C7A74_h7D18(&slot, a, side) == -1) {
        return -1;
    }
    D_800E4182_h7D18 = 0;
    if (func_800CF53C_h7D18(D_800E6474_h7D18) != -1) {
        return -1;
    }
    win = func_800CF624_h7D18();
    if (win != -1) {
    msg = func_800B5BEC_h7D18(1);
    w = func_800D5CC0_h7D18(msg);
    h = func_800D65A8_h7D18(msg);
    tw = func_800D6194_h7D18(msg, D_800E2508_h7D18.w74[a].hFE, win);
    if ((D_800E2508_h7D18.w74[a].hFA & 0xFFF) < 0x800) {
        D_800E2508_h7D18.w74[a].w270 |= 0x10;
    } else {
        D_800E2508_h7D18.w74[a].w270 &= ~0x10;
    }
    if ((D_1F800004_h7D18->w228 + D_800E14B8_h7D18)[3] == 0) {
        fl = D_1F800004_h7D18->wCC;
    } else {
        fl = (D_1F800004_h7D18->w228 + D_800E14B8_h7D18)[3] | (D_1F800004_h7D18->wCC & 0xFF00);
    }
    if (fl & 2) {
        w = 0x14;
        h = 4;
        tw = 0xF0;
    }
    if (D_1F800004_h7D18->hD4 != 0) {
        w = D_1F800004_h7D18->hD4;
        tw = w * 12;
    }
    if (D_1F800004_h7D18->hD6 != 0) {
        h = D_1F800004_h7D18->hD6;
    }
    if (!(fl & 0x40) && slot != -1) {
        tail = 1;
        h = 4;
        if (!(fl & 2)) {
            tw += 0x40;
        }
    }
    func_800ABDFC_h7D18(a, &x, &y, -(D_800E2508_h7D18.w74[a].h102 / 2));
    func_800ABDFC_h7D18(D_800E3A50_h7D18.h21C, &px, &py, 0);
    ang = (D_800E2508_h7D18.w74[a].hFA + D_800E3A50_h7D18.h6CA + D_800E2508_h7D18.w74[a].h22) & 0xFFF;
    {
        u32 k = ang - 0x401;
        side = k < 0x800;
    }
    x += D_800E39E4_h7D18[0] - tw / 2;
    y += D_800E39E4_h7D18[1] - h * 13 / 2;
    switch ((fl >> 2) & 3) {
    case 0:
        if (!((D_800E2508_h7D18.w74[a].w270 >> 4) & 1)) {
            switch (func_800CF26C_h7D18()) {
            case -1:
            case 0:
                goto above;
            case 1:
                goto below;
            default:
                goto above;
            }
        } else {
            switch (func_800CF26C_h7D18()) {
            case 0:
                goto above;
            case -1:
            case 1:
                goto below;
            default:
                goto above;
            }
        }
    case 1:
    above:
        func_800ABDFC_h7D18(a, &x2, &y2, 0);
        up = 1;
        t = y2 + 8;
        y2 = t + D_800E39E4_h7D18[1];
        break;
    case 2:
    below:
        func_800ABDFC_h7D18(a, &x2, &y2, -D_800E257C_h7D18[a].h102);
        y2 += -8 + (D_800E39E4_h7D18[1] - h * 13);
        break;
    case 3:
        x = 0xA0 - tw / 2;
        y2 = 0x6C - h * 13 / 2;
        break;
    }
    x2 = x;
    if (D_1F800004_h7D18->hD0 != 0) {
        x2 = D_1F800004_h7D18->hD0 - tw / 2;
    }
    if (D_1F800004_h7D18->hD2 != 0) {
        y2 = D_1F800004_h7D18->hD2 - h * 13 / 2;
    }
    if (fl & 2) {
        x2 = 0xA0 - tw / 2;
        if (!((fl >> 2) & 1)) {
            y2 = 0x41 - h * 13 / 2;
        } else {
            y2 = 0xB7 - h * 13 / 2;
        }
    }
    if (fl & 1) {
        x = x2;
        y = y2;
    }
    if (y2 < 0x14) {
        y2 = 0x14;
    }
    if (y2 > 0xC4 - h * 13) {
        y2 = 0xC4 - h * 13;
    }
    if (x2 < 0x20) {
        x2 = 0x20;
    }
    if (x2 > 0x120 - tw) {
        x2 = 0x120 - tw;
    }
    func_800D4A10_h7D18(win, msg, x2, y2, w, h, 0x280, D_800E169C_h7D18[win], fl, a, tw, x, y, slot, tail, up, side);
    D_1F800004_h7D18->w228 += 4;
    return 0;
    }
    return -1;
}

typedef struct { u8 p[0x6CC]; u32 b0 : 1; u32 b1 : 1; u32 rest : 30; } S800E3A50_b1;
extern S800E3A50_b1 D_800E3A50_b1 asm("D_800E3A50");
typedef struct { u8 p[0x38]; u32 f38; u8 q[0x270 - 0x3C]; u32 b0 : 1; u32 rest : 31; u8 r[0x278 - 0x274]; } A800C8478;
typedef struct { u8 p[0x70]; s32 n; A800C8478 *a; } S800E2508_c;
extern S800E2508_c D_800E2508_c asm("D_800E2508");
void func_800C8478(void) {
    s32 i;
    D_800E3A50_b1.b1 = 0;
    for (i = 0; i < D_800E2508_c.n; i++) {
        if (!(D_800E2508_c.a[i].f38 & 0x10)) {
            D_800E3A50_b1.b1 |= D_800E2508_c.a[i].b0;
        }
    }
}

typedef struct { s16 x, y, o, z, f, u; } Tg_h850C;
typedef struct { u8 p[0x21C]; s16 h21C; u8 p1[0x7A]; Tg_h850C t[3]; u8 p2[0x410]; u32 a : 3; u32 f3 : 1; u32 f4 : 1; u32 b : 27; } Fe_h850C;
typedef struct { s32 w0; s16 h4, h6; u8 p[0xC]; } Ev_h850C;
typedef struct { u8 p[0x38]; s32 w38; u8 p0[2]; s16 h3E; s32 w40; u8 p1[2]; s16 h46; s32 w48; u8 p2[0xCC]; Ev_h850C e[8]; u8 p3[0x70]; s32 w228, w22C; s16 h230; u8 p4[0x3E]; u32 q0 : 1; u32 q1 : 1; u32 q2 : 5; u32 q7 : 1; u32 q8 : 2; u32 q10 : 1; u32 q11 : 21; s32 w274; } Ob_h850C;
typedef struct { u8 p[0x68]; s32 w68; void *w6C; s32 w70; Ob_h850C *w74; } Fd_h850C;
typedef struct { u8 p[0x228]; s32 w228; } Vm_h850C;
extern void func_800C850C_h850C(void) asm("func_800C850C");
extern s32 D_800E14CC_h850C asm("D_800E14CC");
extern s32 rand_h850C(void) asm("rand");
extern s32 D_800E6408_h850C asm("D_800E6408");
extern void func_800C8478_h850C(void) asm("func_800C8478");
extern Fd_h850C D_800E2508_h850C asm("D_800E2508");
extern s32 D_800724F0_h850C[] asm("D_800724F0");
extern Fe_h850C D_800E3A50_h850C asm("D_800E3A50");
extern Ob_h850C *D_1F800004_h850C asm("D_1F800004");
extern s32 D_800E6474_h850C asm("D_800E6474");
extern s32 func_800B5AD0_h850C(s32, s32) asm("func_800B5AD0");
extern s32 D_800E6478_h850C asm("D_800E6478");
extern void func_800CED44_h850C(s32) asm("func_800CED44");
void func_800C850C_h850C(void) {
    s32 i, j, m, k, t;
    u32 fl;

    D_800E14CC_h850C = -1;
    D_800E6408_h850C += (rand_h850C() & 0x1F) + 0x20;
    func_800C8478_h850C();
    for (i = 0; i < D_800E2508_h850C.w70; i++) {
        if (i == D_800724F0_h850C[0] || i == D_800724F0_h850C[1] || i == D_800724F0_h850C[2]) {
            D_800E2508_h850C.w74[i].w38 &= 0xFFF7FF3F;
        } else {
            D_800E2508_h850C.w74[i].w38 &= 0xFFF7FF7F;
        }
        {
            Ob_h850C *q = (Ob_h850C *)(i * sizeof(Ob_h850C) + (s32)D_800E2508_h850C.w74);
            q->q10 = 0;
            q->q1 = 0;
        }
        D_800E2508_h850C.w74[i].w48 = D_800E2508_h850C.w74[i].w40;
        D_800E2508_h850C.w74[i].h230 = D_800E2508_h850C.w74[i].w40 >> 16;
    }
    for (i = 0; i < D_800E2508_h850C.w70; i++) {
        if (!(D_800E2508_h850C.w74[i].w38 & 0x10)) {
            if (D_800E3A50_h850C.f3 == 0 || (i != D_800724F0_h850C[0] && i != D_800724F0_h850C[1] && i != D_800724F0_h850C[2])) {
                D_1F800004_h850C = &D_800E2508_h850C.w74[i];
                D_800E6474_h850C = i;
                m = 15;
                for (j = 0; j < 8; j++) {
                    if (D_1F800004_h850C->e[j].h4 <= m) {
                        m = D_1F800004_h850C->e[j].h4;
                        D_1F800004_h850C->w22C = j;
                    }
                }
                if (m == 15) {
                    D_1F800004_h850C->e[0].w0 = func_800B5AD0_h850C(i, 1);
                    D_1F800004_h850C->e[0].h4 = 7;
                    D_1F800004_h850C->w22C = 0;
                }
                D_1F800004_h850C->w228 = D_1F800004_h850C->e[D_1F800004_h850C->w22C].w0;
                D_800E6478_h850C = 1;
                if (D_1F800004_h850C->q7 == 1 && D_1F800004_h850C->e[D_1F800004_h850C->w22C].h6 == 2) {
                    D_1F800004_h850C->q7 = 0;
                }
                func_800CED44_h850C(8);
                D_1F800004_h850C->e[D_1F800004_h850C->w22C].w0 = D_1F800004_h850C->w228;
            }
        }
    }
    func_800C8478_h850C();
}

typedef struct { u8 p[0x38]; u32 w38; s32 w3C, w40, w44; u8 p1[0x34]; s32 w7C, w80; u8 p2[0x5C]; u16 hE0; u8 p3[0x12]; s16 hF4; u8 p4[4]; u16 hFA, hFC; u8 p5[6]; s16 h104, h106; u8 p6[0x120]; s32 w228; u8 p7[0x48]; u32 w274; } Ac_h882C;
typedef struct { u8 p[0x70]; s32 w70; Ac_h882C *w74; } Mh_h882C;
typedef struct { s16 h0[8]; u8 p[0x20C]; s16 h21C; u8 p1[0x6E]; s16 h28C, h28E; } Fs_h882C;
extern s32 func_800B5AD0_h882C(s32, s32) asm("func_800B5AD0");
extern void func_800CED44_h882C(s32) asm("func_800CED44");
extern void func_800B035C_h882C(s32, s16, s16, u16) asm("func_800B035C");
extern void func_800AC01C_h882C(s32) asm("func_800AC01C");
extern void func_800B6C28_h882C(void) asm("func_800B6C28");
extern s32 func_800B5B34_h882C(s32) asm("func_800B5B34");
extern void func_800B06E0_h882C(s32, s32) asm("func_800B06E0");
extern void func_800B569C_h882C(s32, s32) asm("func_800B569C");
extern s16 D_800E3C6C_h882C asm("D_800E3C6C");
extern s32 D_800E6484_h882C asm("D_800E6484");
extern s32 D_800724F0_h882C[3] asm("D_800724F0");
extern s16 D_1F800010_h882C asm("D_1F800010");
extern s32 D_800E6418_h882C asm("D_800E6418");
extern Mh_h882C D_800E2508_h882C asm("D_800E2508");
extern s32 D_800E6474_h882C asm("D_800E6474");
extern s32 D_800E6478_h882C asm("D_800E6478");
extern Ac_h882C *D_1F800004_h882C asm("D_1F800004");
extern u8 *D_800E14B8_h882C asm("D_800E14B8");
extern Fs_h882C D_800E3A50_h882C asm("D_800E3A50");
/* Start the scripts of all actors on a newly loaded map and place the party. */
void func_800C882C(void) {
    s32 i, n;
    s32 *p;

    D_800E3C6C_h882C = 0;
    D_800E6484_h882C = 0;
    D_800724F0_h882C[0] = D_800724F0_h882C[1] = D_800724F0_h882C[2] = 0xFF;
    D_1F800010_h882C = 0x20;
    D_800E6418_h882C = 1;
    for (i = 0; i < D_800E2508_h882C.w70; i++) {
        D_800E6474_h882C = i;
        D_1F800004_h882C = &D_800E2508_h882C.w74[i];
        D_1F800004_h882C->w228 = func_800B5AD0_h882C(i, 2);
        if (D_800E14B8_h882C[D_1F800004_h882C->w228] == 0 || i == 0) {
            D_1F800004_h882C->w38 |= 8;
        }
        D_1F800004_h882C->w228 = func_800B5AD0_h882C(i, 3);
        if (D_800E14B8_h882C[D_1F800004_h882C->w228] == 0 || i == 0) {
            D_1F800004_h882C->w38 |= 4;
        }
        D_1F800004_h882C->w228 = func_800B5AD0_h882C(i, 0);
    }
    for (i = 0; i < D_800E2508_h882C.w70; i++) {
        D_800E6474_h882C = i;
        D_800E6478_h882C = 0;
        D_1F800004_h882C = &D_800E2508_h882C.w74[i];
        func_800CED44_h882C(0xFFFF);
        if (D_800E2508_h882C.w74[i].hF4 == -1) {
            D_800E2508_h882C.w74[i].hF4 = D_800E2508_h882C.w74[i].hE0;
            D_800E2508_h882C.w74[i].w274 |= 0x100;
        }
        D_800E2508_h882C.w74[i].hFC = D_800E2508_h882C.w74[i].hFA - 0x400;
        func_800B035C_h882C(i, D_800E2508_h882C.w74[i].h104, D_800E2508_h882C.w74[i].h106, D_800E2508_h882C.w74[i].hFC);
    }
    if (D_800E3C6C_h882C == 0) {
        for (i = 0; i < 3; i++) {
            if (D_800724F0_h882C[i] != 0xFF) {
                D_800E3A50_h882C.h21C = D_800724F0_h882C[i];
                D_800E2508_h882C.w74[D_800724F0_h882C[i]].w38 |= 1;
                break;
            }
        }
    }
    if (D_800E6418_h882C) {
        func_800AC01C_h882C(0);
        func_800B6C28_h882C();
        return;
    }
    D_800E3A50_h882C.h28C = D_800E3A50_h882C.h28E = 0;
    for (i = 0; i < 8; i++) {
        n = D_800E3A50_h882C.h0[i];
        if (n != -1) {
            D_800E2508_h882C.w74[n].w3C = func_800B5B34_h882C(i * 6 + 0x300) << 16;
            D_800E2508_h882C.w74[n].w44 = func_800B5B34_h882C(i * 6 + 0x302) << 16;
            D_800E2508_h882C.w74[n].hFA = func_800B5B34_h882C(i * 6 + 0x304);
            func_800B06E0_h882C(n, 0);
        }
    }
    if (D_800724F0_h882C[1] != 0xFF && D_800E2508_h882C.w74[D_800724F0_h882C[1]].w80 == 0) {
        D_800E2508_h882C.w74[D_800724F0_h882C[1]].w40 = D_800E2508_h882C.w74[D_800E3A50_h882C.h21C].w40;
        D_800E2508_h882C.w74[D_800724F0_h882C[1]].w7C = D_800E2508_h882C.w74[D_800E3A50_h882C.h21C].w7C;
        D_800E2508_h882C.w74[D_800724F0_h882C[1]].w80 = D_800E2508_h882C.w74[D_800E3A50_h882C.h21C].w80;
    }
    if (D_800724F0_h882C[2] != 0xFF && D_800E2508_h882C.w74[D_800724F0_h882C[2]].w80 == 0) {
        D_800E2508_h882C.w74[D_800724F0_h882C[2]].w40 = D_800E2508_h882C.w74[D_800E3A50_h882C.h21C].w40;
        D_800E2508_h882C.w74[D_800724F0_h882C[2]].w7C = D_800E2508_h882C.w74[D_800E3A50_h882C.h21C].w7C;
        D_800E2508_h882C.w74[D_800724F0_h882C[2]].w80 = D_800E2508_h882C.w74[D_800E3A50_h882C.h21C].w80;
    }
    for (i = 0; i < 0x80; i++) {
        func_800B569C_h882C(D_800E3A50_h882C.h21C, 0);
    }
    if (D_800724F0_h882C[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            func_800B569C_h882C(D_800724F0_h882C[1], 1);
        }
    }
}

void func_800C8E54(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x270) |= 0x20000100;
    } else {
        D_800E3A50_f.b7 = 1;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u32 b0 : 9; u32 b9 : 1; u32 rest : 22; } F800C8ECC;
void func_800C8ECC(void) {
    ((F800C8ECC *)(D_1F800004 + 0x270))->b9 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s16 D_800E3D50;
void func_800C8F14(void) {
    D_800E3D50 = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x38]; s32 w38; u8 p0[0xA0]; s32 wDC; s16 hE0; u8 p1[0x14]; s16 hF6; u8 p2[0x130]; s32 w228; u8 p3[0x32]; s16 h25E; u8 p4[4]; s16 h264; u8 p5[8]; u8 b26E, b26F; u32 q0 : 11; u32 q11 : 1; u32 q12 : 16; u32 q28 : 1; u32 q29 : 3; } Oc_h8F54;
typedef struct { s32 w0, w4; s16 h8, hA, hC, hE; } Tb_h8F54;
extern void func_800C8F54_h8F54(void) asm("func_800C8F54");
extern Oc_h8F54 *D_1F800004_h8F54 asm("D_1F800004");
extern void DrawSync_h8F54(s32) asm("DrawSync");
extern void func_80095578_h8F54(s32) asm("func_80095578");
extern s32 func_800B5C1C_h8F54(s32) asm("func_800B5C1C");
extern s32 func_800B9E74_h8F54(s32) asm("func_800B9E74");
extern s32 D_800E6474_h8F54 asm("D_800E6474");
extern Tb_h8F54 D_800E5598_h8F54[] asm("D_800E5598");
extern Tb_h8F54 D_800E5050_h8F54[] asm("D_800E5050");
extern s32 func_800C0048_h8F54(s32, s32) asm("func_800C0048");
extern s32 func_800954BC_h8F54(s32, s32) asm("func_800954BC");
extern void func_800961A4_h8F54(s32, s32) asm("func_800961A4");
extern void func_800961E4_h8F54(s32, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_h8F54(s32, s32, s32) asm("func_80096238");
extern s32 func_800B74B0_h8F54(Oc_h8F54 *, s32) asm("func_800B74B0");
extern void func_8009635C_h8F54(s32, s32, s32) asm("func_8009635C");
extern void func_80096190_h8F54(s32, s32) asm("func_80096190");
extern void func_80096888_h8F54(s32) asm("func_80096888");
extern void func_80094140_h8F54(s32) asm("func_80094140");
extern void func_80094318_h8F54(s32) asm("func_80094318");
extern Oc_h8F54 *D_800A1258_h8F54 asm("D_800A1258");
void func_800C8F54_h8F54(void) {
    s32 r;
    s32 o;

    if (D_1F800004_h8F54->q11) {
        DrawSync_h8F54(0);
        func_80095578_h8F54(D_1F800004_h8F54->wDC);
        o = func_800B5C1C_h8F54(1);
        if (o == 0xFF) {
            D_1F800004_h8F54->q28 = 0;
            if (D_1F800004_h8F54->w38 & 0x400000) {
                r = func_800B9E74_h8F54(D_800E6474_h8F54);
                if (r == -1) {
                    goto end;
                }
                {
                
                D_1F800004_h8F54->wDC = func_800C0048_h8F54(D_800E5598_h8F54[r].w0, 0);
            func_800961A4_h8F54(D_1F800004_h8F54->wDC, 0x200);
            func_800961E4_h8F54(D_1F800004_h8F54->wDC, 1, 0, D_800E5598_h8F54[r].h8, D_800E5598_h8F54[r].hA);
            func_80096238_h8F54(D_1F800004_h8F54->wDC, D_800E5598_h8F54[r].hC, D_800E5598_h8F54[r].hE);
                }
            } else {
                r = D_1F800004_h8F54->b26E;
                D_1F800004_h8F54->wDC = func_800954BC_h8F54(D_800E5050_h8F54[r].w0, 0);
            func_800961A4_h8F54(D_1F800004_h8F54->wDC, 0x200);
            func_800961E4_h8F54(D_1F800004_h8F54->wDC, 1, 0, D_800E5050_h8F54[r].h8, D_800E5050_h8F54[r].hA);
            func_80096238_h8F54(D_1F800004_h8F54->wDC, D_800E5050_h8F54[r].hC, D_800E5050_h8F54[r].hE);
            }
            func_8009635C_h8F54(D_1F800004_h8F54->wDC, func_800B74B0_h8F54(D_1F800004_h8F54, D_1F800004_h8F54->hE0), 0);
        } else {
                        D_1F800004_h8F54->h264 = o;
            D_1F800004_h8F54->q28 = 1;
            D_1F800004_h8F54->wDC = func_800954BC_h8F54(D_800E5050_h8F54[(s16)o].w0, 0);
            func_800961A4_h8F54(D_1F800004_h8F54->wDC, 0x200);
            func_800961E4_h8F54(D_1F800004_h8F54->wDC, 1, 0, D_800E5050_h8F54[D_1F800004_h8F54->h264].h8, D_800E5050_h8F54[D_1F800004_h8F54->h264].hA);
            func_80096238_h8F54(D_1F800004_h8F54->wDC, D_800E5050_h8F54[D_1F800004_h8F54->h264].hC, D_800E5050_h8F54[D_1F800004_h8F54->h264].hE);
            func_8009635C_h8F54(D_1F800004_h8F54->wDC, func_800B74B0_h8F54(D_1F800004_h8F54, D_1F800004_h8F54->hE0), 0);
        }
        func_80096190_h8F54(D_1F800004_h8F54->wDC, D_1F800004_h8F54->h25E);
        func_80096888_h8F54(D_1F800004_h8F54->wDC);
        func_80094140_h8F54(D_1F800004_h8F54->wDC);
        D_800A1258_h8F54 = D_1F800004_h8F54;
        func_80094318_h8F54(D_1F800004_h8F54->wDC);
        D_1F800004_h8F54->hF6 = -1;
    }
end:
    D_1F800004_h8F54->w228 += 3;
}

typedef struct { u8 p[0x38]; s32 w38; u8 p1[0xA0]; s32 wDC; s16 hE0; u8 p2[0x146]; s32 w228; u8 p3[0x18]; s16 h244; u8 p4[0x18]; s16 h25E; u8 p5[0xE]; u8 b26E; u8 p6; u32 b0 : 11, b11 : 1, b12 : 20; } Gs_h9210;
typedef struct { s32 w0, w4; s16 h8, hA, hC, hE; } En_h9210;
extern Gs_h9210 *D_1F800004_h9210 asm("D_1F800004");
extern s32 D_800E6474_h9210 asm("D_800E6474");
extern s32 func_800B9E74_h9210(s32) asm("func_800B9E74");
extern En_h9210 D_800E5598_h9210[] asm("D_800E5598");
extern s32 func_800C0048_h9210(s32, s32) asm("func_800C0048");
extern En_h9210 D_800E5050_h9210[] asm("D_800E5050");
extern s32 func_800954BC_h9210(s32, s32) asm("func_800954BC");
extern void func_800961A4_h9210(s32, s32) asm("func_800961A4");
extern void func_800961E4_h9210(s32, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_h9210(s32, s32, s32) asm("func_80096238");
extern u8 *D_800E14B8_h9210 asm("D_800E14B8");
extern void func_80096190_h9210(s32, s32) asm("func_80096190");
extern void func_80096354_h9210(s32, s32) asm("func_80096354");
extern s32 func_800B74B0_h9210(Gs_h9210 *, s32) asm("func_800B74B0");
extern void func_8009635C_h9210(s32, s32, s32) asm("func_8009635C");
extern void func_80096888_h9210(s32) asm("func_80096888");
extern void func_80094140_h9210(s32) asm("func_80094140");
extern void func_80094318_h9210(s32) asm("func_80094318");
extern Gs_h9210 *D_800A1258_h9210 asm("D_800A1258");
extern s32 func_800B5C54_h9210(s32, s32, s32) asm("func_800B5C54");
void func_800C9210(void) {
    s32 s;
    s32 r;

    s = (s32)D_1F800004_h9210;
    if (!((Gs_h9210 *)s)->b11) {
        if (((Gs_h9210 *)s)->w38 & 0x400000) {
            s = func_800B9E74_h9210(D_800E6474_h9210);
            if (s == -1) {
                goto end;
            }
            { s32 t = (s32)D_800E5598_h9210;
                do { /* FAKE: only steers register allocation */
                    s = s * 16;
                } while (0);

                s = s + t; }
            r = func_800C0048_h9210(((En_h9210 *)s)->w0, 0);
            D_1F800004_h9210->wDC = r;
            func_800961A4_h9210(r, 0x200);
            func_800961E4_h9210(D_1F800004_h9210->wDC, 1, 0, ((En_h9210 *)s)->h8, ((En_h9210 *)s)->hA);
            func_80096238_h9210(D_1F800004_h9210->wDC, ((En_h9210 *)s)->hC, ((En_h9210 *)s)->hE);
        } else {
            s = ((Gs_h9210 *)s)->b26E;
            { s32 t = (s32)D_800E5050_h9210;
                do { /* FAKE: only steers register allocation */
                    s = s * 16;
                } while (0);

                s = s + t; }
            r = func_800954BC_h9210(((En_h9210 *)s)->w0, 0);
            D_1F800004_h9210->wDC = r;
            func_800961A4_h9210(r, 0x200);
            func_800961E4_h9210(D_1F800004_h9210->wDC, 1, 0, ((En_h9210 *)s)->h8, ((En_h9210 *)s)->hA);
            func_80096238_h9210(D_1F800004_h9210->wDC, ((En_h9210 *)s)->hC, ((En_h9210 *)s)->hE);
        }
        D_1F800004_h9210->b11 = 1;
        switch (D_800E14B8_h9210[D_1F800004_h9210->w228 + 1]) {
        case 0:
            D_1F800004_h9210->h25E = 4;
            break;
        case 1:
            D_1F800004_h9210->h25E = 8;
            break;
        case 2:
            D_1F800004_h9210->h25E = 0x10;
            break;
        }
        func_80096190_h9210(D_1F800004_h9210->wDC, D_1F800004_h9210->h25E);
        func_80096354_h9210(D_1F800004_h9210->wDC, 0x80);
        func_8009635C_h9210(D_1F800004_h9210->wDC, func_800B74B0_h9210(D_1F800004_h9210, D_1F800004_h9210->hE0), 0);
        func_80096888_h9210(D_1F800004_h9210->wDC);
        func_80094140_h9210(D_1F800004_h9210->wDC);
        D_800A1258_h9210 = D_1F800004_h9210;
        func_80094318_h9210(D_1F800004_h9210->wDC);
        D_1F800004_h9210->h244 = func_800B5C54_h9210(2, D_800E14B8_h9210[D_1F800004_h9210->w228 + 4], 0x80) * 2;
    }
end:
    D_1F800004_h9210->w228 += 5;
}

void func_800C9468(void) {
    D_800E3A50_f.b8 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s16 D_800E3D52;
void func_800C94BC(void) {
    D_800E3D52 = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800C94FC(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) |= 0x2000;
    } else {
        *(u32 *)(c + 0x38) &= ~0x2000;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x228]; s32 pc; u8 q[0x240 - 0x22C]; u16 h240; u8 r[0x24E - 0x242]; u16 h24E; u8 s[0x270 - 0x250]; u32 lo : 13; u32 b13 : 1; u32 b14 : 1; u32 b15 : 1; u32 hi : 16; } C800C9564;
extern C800C9564 *D_1F800004_e asm("D_1F800004");
void func_800C9564(void) {
    C800C9564 *c = D_1F800004_e;
    c->b13 = D_800E14B8[c->pc + 1];
    if (!c->b13) {
        if (c->b15 == 1) {
            c->h24E = c->h240;
        }
        D_1F800004_e->b15 = 0;
        D_1F800004_e->b14 = 0;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct {
    u8 p[0x240]; u16 f240; u8 q[0x24E - 0x242]; u16 f24E; u8 r[0x270 - 0x250];
    u32 b0 : 13; u32 b13 : 1; u32 b14 : 1; u32 b15 : 1; u32 b16 : 16; s32 f274;
} A_c96;
typedef struct { u8 p[0x74]; A_c96 *a; } G_c96;
extern G_c96 D_800E2508_c96 asm("D_800E2508");
typedef struct { u8 p[0x228]; s32 pc; } C_c96;
extern C_c96 *D_1F800004_c96 asm("D_1F800004");
s32 func_800C6BA4(s32);
void func_800C9608(void) {
    s32 n = func_800C6BA4(2);
    if (n != 0xFF) {
        G_c96 *g = &D_800E2508_c96;
        g->a[n].b13 = D_800E14B8[D_1F800004_c96->pc + 1] & 1;
        if (!g->a[n].b13) {
            if (g->a[n].b15 == 1) {
                g->a[n].f24E = g->a[n].f240;
            }
            g->a[n].b15 = 0;
            g->a[n].b14 = 0;
        }
    }
    D_1F800004_c96->pc += 3;
}

typedef struct { s16 a; s16 b; } S800E6428;
extern S800E6428 D_800E6428[32];
extern s32 D_800E6468;
void func_800C9728(void) {
    s16 m;
    s32 i;
    D_800E6468 = 0;
    m = -1;
    for (i = 15; i >= 0; i--) {
        D_800E6428[i].a = m;
    }
}

void func_800C975C(s32 arg0, s32 arg1) {
    D_800E6428[D_800E6468].a = arg0;
    D_800E6428[D_800E6468].b = arg1;
    D_800E6468 = (D_800E6468 + 1) & 0x1F;
}

typedef struct { s16 a; s16 b; } S800E6428b;
extern S800E6428b D_800E6428_b[] asm("D_800E6428");
typedef struct { u8 p[0xD8]; s32 fD8; u8 q[0x278 - 0xDC]; } A800C978C;
typedef struct { u8 p[0x74]; A800C978C *a; } S800E2508_d;
extern S800E2508_d D_800E2508_d asm("D_800E2508");
void func_80095C28(s32, s32, s32, s32);
void func_800C978C(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_800E6428_b[i].a != -1) {
            func_80095C28(D_800E2508_d.a[D_800E6428_b[i].a].fD8, 0, 0x100, D_800E6428_b[i].b + 0xF5);
            D_800E6428_b[i].a = -1;
        }
    }
}

typedef struct { u8 p[0x38]; u32 f38; u8 q[0xD8 - 0x3C]; s32 fD8; u8 r[0x278 - 0xDC]; } A_c98;
typedef struct { u8 p[0x74]; A_c98 *a; } S_c98;
typedef struct { u8 p[0x270]; u32 f270; u8 q[4]; } B_c98;
extern S_c98 D_800E2508_c98 asm("D_800E2508");
extern B_c98 *D_800E257C_c98 asm("D_800E257C");
extern u8 D_800E546C_c98 asm("D_800E546C");
s32 func_800C6BA4(s32);
void func_800C975C(); void func_80095C28();
void func_800C982C(void) {
    s32 a = func_800C6BA4(2);
    if (a != 0xFF) {
        if (!(D_800E2508_c98.a[a].f38 & 0x4000) && D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] != 0) {
            s32 v = func_800B5C1C(3);
            if (D_800E546C_c98 != 0) {
                func_800C975C(a, v);
            } else {
                func_80095C28(D_800E2508_c98.a[a].fD8, 0, 0x100, v + 0xF5);
            }
        }
        D_800E257C_c98[a].f270 = (D_800E257C_c98[a].f270 & 0xF7FFFFFF) | ((D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] & 1) << 27);
    }
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] != 0) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) += 3;
    }
}

typedef struct { u8 p[0x664]; u8 a[6]; u8 b[6]; u8 c[6]; } S800E3A50_664;
extern S800E3A50_664 D_800E3A50_664 asm("D_800E3A50");
void func_800C99AC(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        D_800E3A50_664.c[func_800B5C1C(2)] = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800C9A14(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        D_800E3A50_664.a[func_800B5C1C(2)] = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800C9A7C(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        D_800E3A50_664.b[func_800B5C1C(2)] = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800A66A0(u8);
void func_800C9AE4(void) {
    func_800A66A0(D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1]);
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s32 D_800E6470;
extern u8 D_800E575A;
void func_800C9B40(void) {
    D_800E6470 += 0x40;
    if (D_800E575A == 0) {
        (*(s32 *)(D_1F800004 + 0x228))++;
        *(u32 *)(D_1F800004 + 0x270) &= ~1;
    } else {
        D_800E6480 = 1;
        D_1F800004_c->pc--;
    }
}

void func_800C9BB0(void) {
    D_800E3A50_f.b9 = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x6C]; s32 f6C; s32 f70; s32 f74; u8 q[0x278 - 0x78]; } A800C9C0C;
typedef struct { u8 p[0x70]; s32 n; A800C9C0C *a; } S800E2508_e;
extern S800E2508_e D_800E2508_e asm("D_800E2508");
void func_800C9C0C(void) {
    s32 v = func_800B5C1C(1);
    s32 i;
    for (i = 0; i < D_800E2508_e.n; i++) {
        D_800E2508_e.a[i].f6C = v;
        D_800E2508_e.a[i].f70 = v;
        D_800E2508_e.a[i].f74 = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800C9CB0(void) {
    u8 *c = D_1F800004;
    if ((*(u32 *)(c + 0x7C) & 0xC000) || ((*(u16 *)(c + 0xFC) + 0x400) & 0xFFF) == (*(u16 *)(c + 0xFA) & 0xFFF)) {
        (*(s32 *)(c + 0x228))++;
    }
    D_800E6480 = 1;
}

typedef struct { u8 p[0x7C]; u32 f7C; u8 q[0xFA - 0x80]; u16 hFA; u16 hFC; u8 r[0x278 - 0xFE]; } S800E257Ch;
void func_800C9D0C(void) {
    s32 v = func_800C6BA4(1);
    if (v == 0xFF || (((S800E257Ch *)D_800E257C)[v].f7C & 0xC000) ||
        ((((S800E257Ch *)D_800E257C)[v].hFC + 0x400) & 0xFFF) == (((S800E257Ch *)D_800E257C)[v].hFA & 0xFFF)) {
        *(s32 *)(D_1F800004 + 0x228) += 2;
    }
    D_800E6480 = 1;
}

typedef struct { s32 f0; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; s16 h10; s16 h12; } SL_c9d;
typedef struct { u8 p[0x3E]; s16 h3E; u8 q[0x46 - 0x40]; s16 h46; u8 r[0xFA - 0x48]; s16 hFA; u8 r2[0x118 - 0xFC]; SL_c9d s[8]; u8 s2[0x228 - 0x1B8]; s32 pc; s32 idx; u8 t[0x24E - 0x230]; s16 h24E; u8 u[0x270 - 0x250]; u32 f270; } C_c9d;
extern C_c9d *D_1F800004_c9d asm("D_1F800004");
extern s32 D_800E6480;
void func_800C9DAC(void) {
    if (!((D_1F800004_c9d->f270 >> 14) & 1)) {
        s32 x = func_800B5C54(4, D_800E14B8[D_1F800004_c9d->pc + 8], 0x80);
        s32 z = func_800B5C54(6, D_800E14B8[D_1F800004_c9d->pc + 8], 0x40);
        if (D_800E14B8[D_1F800004_c9d->pc + 3] == 2) {
            x += D_1F800004_c9d->h3E;
            z += D_1F800004_c9d->h46;
        }
        if (D_1F800004_c9d->s[D_1F800004_c9d->idx].hE == 0 && D_1F800004_c9d->h24E != 0) {
            D_1F800004_c9d->hFA = (-func_80027684(z - D_1F800004_c9d->h46, x - D_1F800004_c9d->h3E) & 0xFFF) | 0x8000;
        }
        D_1F800004_c9d->f270 |= 0x6000;
    } else {
        D_1F800004_c9d->pc += 1;
    }
    D_800E6480 = 1;
}

typedef struct { s32 a; s32 b; s32 c; } S800E40C8;
extern S800E40C8 D_800E40C8;
void func_800C9F08(void) {
    D_800E40C8.a = func_800B5C1C(1);
    D_800E40C8.b = func_800B5C1C(3);
    D_800E40C8.c = func_800B5C1C(5);
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

typedef struct { s16 a; s16 b; s16 c; } S800E40D8;
extern S800E40D8 D_800E40D8;
void func_800C9F68(void) {
    D_800E40D8.a = func_800B5C1C(1);
    D_800E40D8.b = func_800B5C1C(3);
    D_800E40D8.c = func_800B5C1C(5);
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

void func_800C9FC8(void) {
    D_800E3A50_f.b10 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s32 D_800E40E0;
void func_800CA01C(void) {
    D_800E40E0 = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800CA05C(void) {
}

void func_800CA064(void) {
    D_800E3A50_f.b11 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800CA0B8(void) {
    D_800E3A50_f.b12 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800CA0B8(void);
void func_800CA10C(void) {
    func_800CA0B8();
}

void func_800CA12C(void) {
    D_800E3A50_f.b13 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x6CC]; u32 lo : 19; u32 b : 1; u32 hi : 12; } S800E3A50_19;
extern S800E3A50_19 D_800E3A50_19 asm("D_800E3A50");
void func_800CA180(void) {
    D_800E3A50_19.b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u32 lo : 19; u32 b : 1; u32 hi : 12; } F800CA1D8;
void func_800CA1D8(void) {
    ((F800CA1D8 *)(D_1F800004 + 0x270))->b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x2E]; s16 a; s16 b; } S800E5760;
extern S800E5760 D_800E5760;
void func_800CA224(void) {
    S800E5760 *s = &D_800E5760;
    u8 *c = D_1F800004;
    s32 v = D_800E14B8[*(s32 *)(c + 0x228) + 1];
    s->a = 1;
    s->b = v;
    *(s32 *)(c + 0x228) += 2;
}

extern s16 D_800E5792;
void func_800CA268(void) {
    D_800E5792 = 1;
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { u32 lo : 22; u32 b : 1; u32 hi : 9; } F800CA290;
void func_800CA290(void) {
    ((F800CA290 *)(D_1F800004 + 0x270))->b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u32 lo : 23; u32 b : 1; u32 hi : 8; } F800CA2DC;
void func_800CA2DC(void) {
    ((F800CA2DC *)(D_1F800004 + 0x270))->b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s16 D_800E4110;
extern s16 D_800E4112;
extern s16 D_800E4118;
void func_800CA328(void) {
    switch (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1]) {
    case 0x10:
        D_800E4118 = func_800B5C1C(2);
        break;
    case 0x11:
        D_800E4110 = func_800B5C1C(2);
        break;
    case 0x12:
        D_800E4112 = func_800B5C1C(2);
        break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800CA3EC(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x114) = v;
    *(u32 *)(D_1F800004 + 0x270) |= 0x2000000;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

void func_800CA434(void) {
    *(u32 *)(D_1F800004 + 0x270) &= ~0x02000000;
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { u32 lo : 21; u32 b : 1; u32 hi : 10; } F800CA460;
void func_800CA460(void) {
    ((F800CA460 *)(D_1F800004 + 0x270))->b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u32 lo : 26; u32 b : 1; u32 hi : 5; } F800CA4AC;
void func_800CA4AC(void) {
    ((F800CA4AC *)(D_1F800004 + 0x270))->b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_8001B50C(void);
void func_800CA4F8(void) {
    func_8001B50C();
    (*(s32 *)(D_1F800004 + 0x228))++;
}

extern s32 D_800E6480;
extern u8 D_800E5799;
extern s32 D_8007E7A4;
extern s32 D_80072518;
s32 func_800BDC54(void);
typedef struct { u8 p[0x228]; s32 pc; } C_ca5;
extern C_ca5 *D_1F800004_ca5 asm("D_1F800004");
void func_800CA534(void) {
    if (func_800BDC54() == -1) {
        C_ca5 *c = D_1F800004_ca5;
        s32 pc = c->pc;
        D_800E6480 = 1;
        c->pc = pc - 1;
        return;
    }
    func_80044EE0(0);
    D_800E5799 = 1;
    func_800B5B98(0x44, D_8007E7A4 = func_800B5C1C(1));
    func_8004582C(5);
    func_80045F14(D_8007E7A4 + 0x725, D_80072518 = func_8003D8F4(func_80044924(D_8007E7A4 + 0x725), 1, 2), 0);
    D_1F800004_ca5->pc += 3;
}

s32 func_80044EE0_i(s32) asm("func_80044EE0");
extern s32 D_80072518;
extern u8 D_800E5799;
void func_800CF088(void);
void func_800CA60C(void) {
    if (func_80044EE0_i(1) != 0) {
        D_800E6480 = 1;
        D_1F800004_c->pc--;
    } else {
        func_80044EE0(0);
        func_800A54D4(D_80072518, 0x380, 0, 0x100, 0xFD);
        func_8003D504(D_80072518);
        func_800CF088();
        D_800E5799 = 0;
        D_1F800004_c->pc++;
    }
}

void func_8004A87C(s32, s32, s32);
void func_800CA6B4(void) {
    s32 a = func_800B5C1C(1);
    s32 b = func_800B5C1C(3);
    func_8004A87C(0, a, b);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_8004AAB4(s32, s32);
void func_800CA710(void) {
    s32 a = func_800B5C1C(1);
    s32 b = func_800B5C1C(3);
    func_8004AAB4(a, b);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_8004AA18(s32, s32);
void func_800CA768(void) {
    s32 a = func_800B5C1C(1);
    s32 b = func_800B5C1C(3);
    func_8004AA18(a, b);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_8004A928(s32, s32, s32);
void func_800CA7C0(void) {
    s32 a = func_800B5C1C(1);
    s32 b = func_800B5C1C(3);
    func_8004A928(0, a, b);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { s16 a; s16 b; s16 c; s16 d; } S80072530e;
extern S80072530e D_80072530_e[] asm("D_80072530");
void func_8004A714(s32, s32, s32, s32);
void func_800CA81C(void) {
    s32 ch = func_800B5C1C(1);
    s32 a;
    D_80072530_e[ch].c = func_800B5C1C(5);
    a = func_800B5C1C(3);
    func_8004A714(0, 1 << (ch + 8), a, func_800B5C1C(5));
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

void func_8004A800(s32, s32, s32, s32);
void func_800CA8B4(void) {
    s32 ch = func_800B5C1C(1);
    s32 a;
    D_80072530_e[ch].d = func_800B5C1C(5);
    a = func_800B5C1C(3);
    func_8004A800(0, 1 << (ch + 8), a, func_800B5C1C(5));
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

extern s32 D_800E5780;
extern s32 D_800E6728;
void func_800CA94C(void) {
    u16 v = func_800B5BEC(1);
    func_800B5B98(v, D_800E5780 - D_800E6728);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct {
    u8 a[0x694];
    s32 f694;
    s32 f698;
    s32 f69C;
    s32 f6A0;
    u8 b[0x14];
    s16 f6B8;
    s16 f6BA;
    s16 f6BC;
} S800E3A50;
extern S800E3A50 D_800E3A50_q asm("D_800E3A50");
void func_800CA9A4(void) {
    s16 t;
    s32 u;
    u8 *p;

    D_800E3A50_q.f6BC = t = func_800B5C1C(5) + 1;
    u = t;
    D_800E3A50_q.f69C = ((func_800B5C1C(1) << 16) - D_800E3A50_q.f694) / u;
    D_800E3A50_q.f6A0 = ((func_800B5C1C(3) << 16) - D_800E3A50_q.f698) / u;
    D_800E3A50_q.f6B8 = func_800B5C1C(1);
    D_800E3A50_q.f6BA = func_800B5C1C(3);
    p = *(u8 **)0x1F800004;
    *(s32 *)(p + 0x228) += 7;
}

typedef struct { u8 p[0x6A4]; u32 f; } S800E3A50_6A4;
extern S800E3A50_6A4 D_800E3A50_6A4 asm("D_800E3A50");
void func_800CAA58(void) {
    s32 v = func_800B5C1C(1);
    D_800E3A50_6A4.f |= 1 << ((v & 7) + 8);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x228]; s32 w228; } Ct_hAAB4;
typedef struct { s16 x, y, z; } Tv_hAAB4;
typedef struct { u8 p[0x6A8]; Tv_hAAB4 v; s32 w6B0, w6B4; } Sc_hAAB4;
extern Ct_hAAB4 *D_1F800004_hAAB4 asm("D_1F800004");
extern s32 D_800E14B8_hAAB4 asm("D_800E14B8");
extern Sc_hAAB4 D_800E3A50_hAAB4 asm("D_800E3A50");
extern Tv_hAAB4 D_800E40F8_hAAB4 asm("D_800E40F8");
extern s32 func_800B5C54_hAAB4(s32, u8, s32) asm("func_800B5C54");
void func_800CAAB4(void) {
    Tv_hAAB4 *v;
    Sc_hAAB4 *s;

    D_800E40F8_hAAB4.x = func_800B5C54_hAAB4(1, ((u8 *)(D_1F800004_hAAB4->w228 + D_800E14B8_hAAB4))[0xB], 0x80);
    v = &D_800E40F8_hAAB4;
    v->y = func_800B5C54_hAAB4(5, ((u8 *)(D_1F800004_hAAB4->w228 + D_800E14B8_hAAB4))[0xB], 0x20);
    v->z = func_800B5C54_hAAB4(3, ((u8 *)(D_1F800004_hAAB4->w228 + D_800E14B8_hAAB4))[0xB], 0x40);
    s = (Sc_hAAB4 *)((u8 *)v - 0x6A8);
    s->w6B0 = func_800B5C54_hAAB4(7, ((u8 *)(D_1F800004_hAAB4->w228 + D_800E14B8_hAAB4))[0xB], 0x10);
    s->w6B4 = func_800B5C54_hAAB4(9, ((u8 *)(D_1F800004_hAAB4->w228 + D_800E14B8_hAAB4))[0xB], 8);
    D_1F800004_hAAB4->w228 += 0xC;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cab;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cab *m0; M_cab *m1; u8 p1b[0xFC - 0xE0]; u16 hFC; u8 p2[0x228 - 0xFE]; s32 pc; u8 p3[0x244 - 0x22C]; s16 h244; u8 p4[0x258 - 0x246]; s16 h258; u8 p5[0x25E - 0x25A]; s16 h25E; u8 p6[0x270 - 0x260]; u32 f270; u32 f274; } A_cab;
extern A_cab *D_1F800004_cab asm("D_1F800004");
void func_800CABBC(void) {
    s32 v[3];
    s32 ang;
    if (!(D_1F800004_cab->f38 & 0x4000)) {
        ang = (func_800B5C54(3, D_800E14B8[D_1F800004_cab->pc + 5], 0x40) + D_1F800004_cab->hFC + 0x400) & 0xFFF;
        v[0] = (func_80025114(ang) << 12) >> 12;
        v[1] = func_800B5C54(1, D_800E14B8[D_1F800004_cab->pc + 5], 0x80);
        v[2] = -(func_80025044(ang) << 12) >> 12;
        D_1F800004_cab->m0->v[0] = v[0];
        D_1F800004_cab->m0->v[1] = v[1];
        D_1F800004_cab->m0->v[2] = v[2];
        func_80097D28(D_1F800004_cab->m0, D_1F800004_cab, D_1F800004_cab->h258);
        if ((D_1F800004_cab->f270 >> 11) & 1) {
            switch (D_1F800004_cab->h25E) {
            case 4:
                v[0] = D_1F800004_cab->h244 - v[0];
                break;
            case 16:
                v[2] = D_1F800004_cab->h244 - v[2];
                break;
            case 8:
                v[1] = D_1F800004_cab->h244 - v[1];
                break;
            }
            D_1F800004_cab->m1->v[0] = v[0];
            D_1F800004_cab->m1->v[1] = v[1];
            D_1F800004_cab->m1->v[2] = v[2];
            func_80097D28(D_1F800004_cab->m1, D_1F800004_cab, D_1F800004_cab->h258);
        }
    }
    D_1F800004_cab->pc += 6;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cad;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cad *m0; M_cad *m1; u8 p1b[0xFC - 0xE0]; u16 hFC; u8 p2[0x244 - 0xFE]; s16 h244; u8 p3[0x258 - 0x246]; s16 h258; u8 p4[0x25E - 0x25A]; s16 h25E; u8 p5[0x270 - 0x260]; u32 f270; u8 p6[0x278 - 0x274]; } A_cad;
typedef struct { u8 p0[0x74]; A_cad *a; } W_cad;
extern W_cad D_800E2508_cad asm("D_800E2508");
void func_800CADD8(void) {
    s32 v[3];
    s32 i;
    s32 ang;
    i = func_800C6BA4(6);
    if (i != 0xFF && !(D_800E2508_cad.a[i].f38 & 0x4000)) {
        ang = (func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x40) + D_800E2508_cad.a[i].hFC + 0x400) & 0xFFF;
        v[0] = (func_80025114(ang) << 12) >> 12;
        v[1] = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x80);
        v[2] = -(func_80025044(ang) << 12) >> 12;
        D_800E2508_cad.a[i].m0->v[0] = v[0];
        D_800E2508_cad.a[i].m0->v[1] = v[1];
        D_800E2508_cad.a[i].m0->v[2] = v[2];
        func_80097D28(D_800E2508_cad.a[i].m0, &D_800E2508_cad.a[i], D_800E2508_cad.a[i].h258);
        if ((D_800E2508_cad.a[i].f270 >> 11) & 1) {
            switch (D_800E2508_cad.a[i].h25E) {
            case 4:
                v[0] = D_800E2508_cad.a[i].h244 - v[0];
                break;
            case 0x10:
                v[2] = D_800E2508_cad.a[i].h244 - v[2];
                break;
            case 8:
                v[1] = D_800E2508_cad.a[i].h244 - v[1];
                break;
            }
            D_800E2508_cad.a[i].m1->v[0] = v[0];
            D_800E2508_cad.a[i].m1->v[1] = v[1];
            D_800E2508_cad.a[i].m1->v[2] = v[2];
            func_80097D28(D_800E2508_cad.a[i].m1, &D_800E2508_cad.a[i], D_800E2508_cad.a[i].h258);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 7;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cb0;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cb0 *m0; M_cb0 *m1; u8 p1b[0xFC - 0xE0]; u16 hFC; u8 p2[0x228 - 0xFE]; s32 pc; u8 p3[0x244 - 0x22C]; s16 h244; u8 p4[0x258 - 0x246]; s16 h258; u8 p5[0x25E - 0x25A]; s16 h25E; u8 p6[0x270 - 0x260]; u32 f270; u32 f274; } A_cb0;
extern A_cb0 *D_1F800004_cb0 asm("D_1F800004");
void func_800CB0B4(void) {
    s32 v[3];
    s32 ang;
    if (!(D_1F800004_cb0->f38 & 0x4000)) {
        ang = (D_1F800004_cb0->hFC + 0x400) & 0xFFF;
        v[0] = (func_80025114(ang) << 12) >> 12;
        v[1] = func_800B5C54(1, D_800E14B8[D_1F800004_cb0->pc + 3], 0x80);
        v[2] = -(func_80025044(ang) << 12) >> 12;
        D_1F800004_cb0->m0->v[0] = v[0];
        D_1F800004_cb0->m0->v[1] = v[1];
        D_1F800004_cb0->m0->v[2] = v[2];
        func_80097D28(D_1F800004_cb0->m0, D_1F800004_cb0, D_1F800004_cb0->h258);
        if ((D_1F800004_cb0->f270 >> 11) & 1) {
            switch (D_1F800004_cb0->h25E) {
            case 4:
                v[0] = D_1F800004_cb0->h244 - v[0];
                break;
            case 16:
                v[2] = D_1F800004_cb0->h244 - v[2];
                break;
            case 8:
                v[1] = D_1F800004_cb0->h244 - v[1];
                break;
            }
            D_1F800004_cb0->m1->v[0] = v[0];
            D_1F800004_cb0->m1->v[1] = v[1];
            D_1F800004_cb0->m1->v[2] = v[2];
            func_80097D28(D_1F800004_cb0->m1, D_1F800004_cb0, D_1F800004_cb0->h258);
        }
    }
    D_1F800004_cb0->pc += 4;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cb2;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cb2 *m0; M_cb2 *m1; u8 p1b[0xFC - 0xE0]; u16 hFC; u8 p2[0x244 - 0xFE]; s16 h244; u8 p3[0x258 - 0x246]; s16 h258; u8 p4[0x25E - 0x25A]; s16 h25E; u8 p5[0x270 - 0x260]; u32 f270; u8 p6[0x278 - 0x274]; } A_cb2;
typedef struct { u8 p0[0x74]; A_cb2 *a; } W_cb2;
extern W_cb2 D_800E2508_cb2 asm("D_800E2508");
void func_800CB2A0(void) {
    s32 v[3];
    s32 i;
    s32 ang;
    i = func_800C6BA4(4);
    if (i != 0xFF && !(D_800E2508_cb2.a[i].f38 & 0x4000)) {
        ang = (D_800E2508_cb2.a[i].hFC + 0x400) & 0xFFF;
        v[0] = (func_80025114(ang) << 12) >> 12;
        v[1] = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 3], 0x80);
        v[2] = -(func_80025044(ang) << 12) >> 12;
        D_800E2508_cb2.a[i].m0->v[0] = v[0];
        D_800E2508_cb2.a[i].m0->v[1] = v[1];
        D_800E2508_cb2.a[i].m0->v[2] = v[2];
        func_80097D28(D_800E2508_cb2.a[i].m0, &D_800E2508_cb2.a[i], D_800E2508_cb2.a[i].h258);
        if ((D_800E2508_cb2.a[i].f270 >> 11) & 1) {
            switch (D_800E2508_cb2.a[i].h25E) {
            case 4:
                v[0] = D_800E2508_cb2.a[i].h244 - v[0];
                break;
            case 0x10:
                v[2] = D_800E2508_cb2.a[i].h244 - v[2];
                break;
            case 8:
                v[1] = D_800E2508_cb2.a[i].h244 - v[1];
                break;
            }
            D_800E2508_cb2.a[i].m1->v[0] = v[0];
            D_800E2508_cb2.a[i].m1->v[1] = v[1];
            D_800E2508_cb2.a[i].m1->v[2] = v[2];
            func_80097D28(D_800E2508_cb2.a[i].m1, &D_800E2508_cb2.a[i], D_800E2508_cb2.a[i].h258);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cb5;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cb5 *m0; M_cb5 *m1; u8 p2[0x244 - 0xE0]; s16 h244; u8 p3[0x258 - 0x246]; s16 h258; u8 p4[0x25E - 0x25A]; s16 h25E; u8 p5[0x270 - 0x260]; u32 f270; u8 p6[0x278 - 0x274]; } A_cb5;
typedef struct { u8 p0[0x74]; A_cb5 *a; } W_cb5;
extern W_cb5 D_800E2508_cb5 asm("D_800E2508");
void func_800CB53C(void) {
    s32 v[3];
    s32 i;
    i = func_800C6BA4(8);
    if (i != 0xFF && !(D_800E2508_cb5.a[i].f38 & 0x4000)) {
        v[0] = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x80);
        v[1] = func_800B5C54(5, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x20);
        v[2] = func_800B5C54(3, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 7], 0x40);
        D_800E2508_cb5.a[i].m0->v[0] = v[0];
        D_800E2508_cb5.a[i].m0->v[1] = v[1];
        D_800E2508_cb5.a[i].m0->v[2] = v[2];
        func_80097D28(D_800E2508_cb5.a[i].m0, &D_800E2508_cb5.a[i], *(s16 *)(D_1F800004 + 0x258));
        if ((D_800E2508_cb5.a[i].f270 >> 11) & 1) {
            switch (D_800E2508_cb5.a[i].h25E) {
            case 4:
                v[0] = D_800E2508_cb5.a[i].h244 - v[0];
                break;
            case 0x10:
                v[2] = D_800E2508_cb5.a[i].h244 - v[2];
                break;
            case 8:
                v[1] = D_800E2508_cb5.a[i].h244 - v[1];
                break;
            }
            D_800E2508_cb5.a[i].m1->v[0] = v[0];
            D_800E2508_cb5.a[i].m1->v[1] = v[1];
            D_800E2508_cb5.a[i].m1->v[2] = v[2];
            func_80097D28(D_800E2508_cb5.a[i].m1, &D_800E2508_cb5.a[i], D_800E2508_cb5.a[i].h258);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 9;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cb7;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cb7 *m0; M_cb7 *m1; u8 p2[0x228 - 0xE0]; s32 pc; u8 p3[0x244 - 0x22C]; s16 h244; u8 p4[0x258 - 0x246]; s16 h258; u8 p5[0x25E - 0x25A]; s16 h25E; u8 p6[0x270 - 0x260]; u32 f270; u32 f274; } A_cb7;
extern A_cb7 *D_1F800004_cb7 asm("D_1F800004");
void func_800CB7EC(void) {
    s32 v[3];
    if (!(D_1F800004_cb7->f38 & 0x4000)) {
        v[0] = func_800B5C54(1, D_800E14B8[D_1F800004_cb7->pc + 7], 0x80);
        v[1] = func_800B5C54(5, D_800E14B8[D_1F800004_cb7->pc + 7], 0x20);
        v[2] = func_800B5C54(3, D_800E14B8[D_1F800004_cb7->pc + 7], 0x40);
        D_1F800004_cb7->m0->v[0] = v[0];
        D_1F800004_cb7->m0->v[1] = v[1];
        D_1F800004_cb7->m0->v[2] = v[2];
        func_80097D28(D_1F800004_cb7->m0, D_1F800004_cb7, D_1F800004_cb7->h258);
        if ((D_1F800004_cb7->f270 >> 11) & 1) {
            switch (D_1F800004_cb7->h25E) {
            case 4:
                v[0] = D_1F800004_cb7->h244 - v[0];
                break;
            case 16:
                v[2] = D_1F800004_cb7->h244 - v[2];
                break;
            case 8:
                v[1] = D_1F800004_cb7->h244 - v[1];
                break;
            }
            D_1F800004_cb7->m1->v[0] = v[0];
            D_1F800004_cb7->m1->v[1] = v[1];
            D_1F800004_cb7->m1->v[2] = v[2];
            func_80097D28(D_1F800004_cb7->m1, D_1F800004_cb7, D_1F800004_cb7->h258);
        }
    }
    D_1F800004_cb7->pc += 8;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cb9;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cb9 *m0; M_cb9 *m1; u8 p2[0x244 - 0xE0]; s16 h244; u8 p3[0x258 - 0x246]; s16 h258; u8 p4[0x25E - 0x25A]; s16 h25E; u8 p5[0x270 - 0x260]; u32 f270; u8 p6[0x278 - 0x274]; } A_cb9;
typedef struct { u8 p0[0x74]; A_cb9 *a; } W_cb9;
extern W_cb9 D_800E2508_cb9 asm("D_800E2508");
void func_800CB9E0(void) {
    s32 v[3];
    s32 a;
    s32 b;
    a = func_800C6BA4(1);
    b = func_800C6BA4(2);
    if (b != 0xFF && a != 0xFF && !(D_800E2508_cb9.a[b].f38 & 0x4000) && !(D_800E2508_cb9.a[a].f38 & 0x4000)) {
        func_8009789C(D_800E2508_cb9.a[a].m0, 1, v);
        D_800E2508_cb9.a[b].m0->v[0] = v[0];
        D_800E2508_cb9.a[b].m0->v[1] = v[1];
        D_800E2508_cb9.a[b].m0->v[2] = v[2];
        func_80097D28(D_800E2508_cb9.a[b].m0, &D_800E2508_cb9.a[b], D_800E2508_cb9.a[b].h258);
        if ((D_800E2508_cb9.a[b].f270 >> 11) & 1) {
            switch (D_800E2508_cb9.a[b].h25E) {
            case 4:
                v[0] = D_800E2508_cb9.a[b].h244 - v[0];
                break;
            case 0x10:
                v[2] = D_800E2508_cb9.a[b].h244 - v[2];
                break;
            case 8:
                v[1] = D_800E2508_cb9.a[b].h244 - v[1];
                break;
            }
            D_800E2508_cb9.a[b].m1->v[0] = v[0];
            D_800E2508_cb9.a[b].m1->v[1] = v[1];
            D_800E2508_cb9.a[b].m1->v[2] = v[2];
            func_80097D28(D_800E2508_cb9.a[b].m1, &D_800E2508_cb9.a[b], D_800E2508_cb9.a[b].h258);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x1C4]; s32 v[3]; } M_cbc;
typedef struct { u8 p0[0x38]; u32 f38; u8 p1[0xD8 - 0x3C]; M_cbc *m0; M_cbc *m1; u8 p2[0x228 - 0xE0]; s32 pc; u8 p3[0x244 - 0x22C]; s16 h244; u8 p4[0x258 - 0x246]; s16 h258; u8 p5[0x25E - 0x25A]; s16 h25E; u8 p6[0x270 - 0x260]; u32 f270; u32 f274; u8 p7[0x278 - 0x278]; } A_cbc;
extern A_cbc *D_1F800004_cbc asm("D_1F800004");
extern A_cbc *D_800E257C_cbc asm("D_800E257C");
void func_8009789C_cbc(M_cbc *, s32, s32 *) asm("func_8009789C");
void func_800CBC68(void) {
    s32 v[3];
    s32 id = func_800C6BA4(1);
    if (id != 0xFF && !(D_1F800004_cbc->f38 & 0x4000) && !(D_800E257C_cbc[id].f38 & 0x4000)) {
        func_8009789C_cbc(D_800E257C_cbc[id].m0, 1, v);
        D_1F800004_cbc->m0->v[0] = v[0];
        D_1F800004_cbc->m0->v[1] = v[1];
        D_1F800004_cbc->m0->v[2] = v[2];
        func_80097D28(D_1F800004_cbc->m0, D_1F800004_cbc, D_1F800004_cbc->h258);
        if ((D_1F800004_cbc->f270 >> 11) & 1) {
            switch (D_1F800004_cbc->h25E) {
            case 4:
                v[0] = D_1F800004_cbc->h244 - v[0];
                break;
            case 16:
                v[2] = D_1F800004_cbc->h244 - v[2];
                break;
            case 8:
                v[1] = D_1F800004_cbc->h244 - v[1];
                break;
            }
            D_1F800004_cbc->m1->v[0] = v[0];
            D_1F800004_cbc->m1->v[1] = v[1];
            D_1F800004_cbc->m1->v[2] = v[2];
            func_80097D28(D_1F800004_cbc->m1, D_1F800004_cbc, D_1F800004_cbc->h258);
        }
    }
    D_1F800004_cbc->pc += 2;
}

s32 func_80097F80(s32, u8 *);

/* C: the pointer global reached through a real global symbol */
extern u8 *D_1F800004 asm("D_1F800004");

void func_800CBE44(void) {
    u8 *p = D_1F800004;

    if (!(*(s32 *)(p + 0x38) & 0x4000)) {
        func_80097F80(*(s32 *)(p + 0xD8), p);
        if ((*(u32 *)(D_1F800004 + 0x270) >> 11) & 1)
            func_80097F80(*(s32 *)(D_1F800004 + 0xDC), D_1F800004);
    }
    *(s32 *)(D_1F800004 + 0x228) += 1;
}

extern s16 D_800E410E;
void func_800CBED0(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        D_800E410E = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern u8 *D_1F800004_z_b11 asm("D_1F800004");
void func_800CBF20(void)
{
  s32 temp_s0;
  int new_var2;
  s32 temp_v0;
  u8 *temp_a1;
  u8 *temp_a1_2;
  u8 *temp_v1;
  u8 *temp;
  temp_v0 = func_800C6BA4(1);
  if (temp_v0 != 0xFF)
  {
    temp = (u8 *) (&D_800E2508);
    temp_s0 = temp_v0 * 0x278;
    temp_a1 = temp_s0 + (*((s32 *) (temp + 0x74)));
    if (!((*((s32 *) (temp_a1 + 0x38))) & 0x4000))
    {
      func_80097F80(*((s32 *) (temp_a1 + 0xD8)), temp_a1);
      new_var2 = 0x270;
      temp_a1_2 = temp_s0 + (*((s32 *) (((u8 *) (&D_800E2508)) + 0x74)));
      if ((((u32) (*((u32 *) (temp_a1_2 + new_var2)))) >> 0xB) & 1)
      {
        func_80097F80(*((s32 *) ((temp_s0 + (*((s32 *) (((u8 *) (&D_800E2508)) + 0x74)))) + 0xDC)), temp_s0 + (*((s32 *) (((u8 *) (&D_800E2508)) + 0x74))));
      }
    }
  }
  temp_v1 = D_1F800004_z_b11;
  *((s32 *) (temp_v1 + 0x228)) = (s32) (*((s32 *) (temp_v1 + 0x228)) + 2);
}

typedef struct { u8 p[0x16]; u16 a; u8 q[0xB8 - 0x18]; u16 b; u8 r[0xCC - 0xBA]; } S8006EBC8x;
extern S8006EBC8x D_8006EBC8_x[] asm("D_8006EBC8");
void func_800CBFE8(s32 arg0) {
    s32 v = D_8007E6C0[arg0];
    if (v != 0xFF) {
        D_8006EBC8_x[v].b = D_8006EBC8_x[v].a;
    }
}

typedef struct { u8 p[0x16]; u16 h16; u8 q[0xB8 - 0x18]; u16 hB8; u8 r[0xCC - 0xBA]; } R_cc0;
typedef struct { R_cc0 r[0x2C]; u8 p[0x2DD8 - 0x2C * 0xCC]; u32 b1[2]; } S_cc0;
extern S_cc0 D_8006EBC8_cc0 asm("D_8006EBC8");
void func_800CBFE8(s32);
void func_800CC038(void) {
    s32 k = func_800B5C1C(1);
    s32 i;
    switch (k) {
    case 0xF9: {
        u32 a = D_8006EBC8_cc0.b1[0];
        u32 b = D_8006EBC8_cc0.b1[1];
        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                D_8006EBC8_cc0.r[i].hB8 = D_8006EBC8_cc0.r[i].h16;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                D_8006EBC8_cc0.r[i + 0x20].hB8 = D_8006EBC8_cc0.r[i + 0x20].h16;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            func_800CBFE8(i);
        }
        break;
    case 0xFD:
        func_800CBFE8(0);
        break;
    case 0xFE:
        func_800CBFE8(1);
        break;
    case 0xFF:
        func_800CBFE8(2);
        break;
    default:
        if (k < 0x2C) {
            D_8006EBC8_cc0.r[k].hB8 = D_8006EBC8_cc0.r[k].h16;
        }
        break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0xB0]; s32 f; u8 r[0xCC - 0xB4]; } S8006EBC8y;
extern S8006EBC8y D_8006EBC8_y[] asm("D_8006EBC8");
void func_800CC1B0(s32 arg0, s32 arg1) {
    s32 v = D_8007E6C0[arg0];
    if (v != 0xFF) {
        D_8006EBC8_y[v].f |= arg1;
    }
}

void func_800CC204(s32 arg0, s32 arg1) {
    s32 v = D_8007E6C0[arg0];
    if (v != 0xFF) {
        D_8006EBC8_y[v].f &= (arg1 ^ 0xFF) | ~0xFF;
    }
}

__asm__(".section .rodata\n.align 3\n.section .text");
typedef struct { u8 p[0xB0]; u32 fB0; u8 r[0xCC - 0xB4]; } R_cc2;
typedef struct { R_cc2 r[0x2C]; u8 p[0x2DD8 - 0x2C * 0xCC]; u32 b1[2]; } S_cc2;
extern S_cc2 D_8006EBC8_cc2 asm("D_8006EBC8");
void func_800CC260(void) {
    s32 k = func_800B5C1C(1);
    s32 v = func_800B5C1C(3);
    s32 i;
    switch (k) {
    case 0xF9: {
        u32 a = D_8006EBC8_cc2.b1[0];
        u32 b = D_8006EBC8_cc2.b1[1];
        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                D_8006EBC8_cc2.r[i].fB0 |= v;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                D_8006EBC8_cc2.r[i + 0x20].fB0 |= v;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            func_800CC1B0(i, v);
        }
        break;
    case 0xFD:
        func_800CC1B0(0, v);
        break;
    case 0xFE:
        func_800CC1B0(1, v);
        break;
    case 0xFF:
        func_800CC1B0(2, v);
        break;
    default:
        if (k < 0x2C) {
            D_8006EBC8_cc2.r[k].fB0 |= v;
        }
        break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

__asm__(".section .rodata\n.align 3\n.section .text");
typedef struct { u8 p[0xB0]; u32 fB0; u8 r[0xCC - 0xB4]; } R_cc3;
typedef struct { R_cc3 r[0x2C]; u8 p[0x2DD8 - 0x2C * 0xCC]; u32 b1[2]; } S_cc3;
extern S_cc3 D_8006EBC8_cc3 asm("D_8006EBC8");
void func_800CC3F0(void) {
    s32 k = func_800B5C1C(1);
    s32 v = func_800B5C1C(3);
    s32 i;
    switch (k) {
    case 0xF9: {
        u32 a = D_8006EBC8_cc3.b1[0];
        u32 b = D_8006EBC8_cc3.b1[1];
        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                D_8006EBC8_cc3.r[i].fB0 &= (v ^ 0xFF) | ~0xFF;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                D_8006EBC8_cc3.r[i + 0x20].fB0 &= (v ^ 0xFF) | ~0xFF;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            func_800CC204(i, v);
        }
        break;
    case 0xFD:
        func_800CC204(0, v);
        break;
    case 0xFE:
        func_800CC204(1, v);
        break;
    case 0xFF:
        func_800CC204(2, v);
        break;
    default:
        if (k < 0x2C) {
            D_8006EBC8_cc3.r[k].fB0 &= (v ^ 0xFF) | ~0xFF;
        }
        break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0xB8]; s16 hB8; u8 q[0xCC - 0xBA]; } S8006EBC8_cf;
extern S8006EBC8_cf D_8006EBC8_cf[] asm("D_8006EBC8");
void func_800CC594(void) {
    s32 i = func_800BAA90(func_800B5C1C(3));
    if (i != 0xFF) {
        func_800B5B98(func_800B5BEC(1), D_8006EBC8_cf[i].hB8);
    } else {
        func_800B5B98(func_800B5BEC(1), 0);
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x16]; s16 h16; u8 q[0xB8 - 0x18]; s16 hB8; u8 r[0xCC - 0xBA]; } P_cc5;
extern P_cc5 D_8006EBC8_cc5[] asm("D_8006EBC8");
void func_800CC638(void) {
    s32 m = func_800BAA90(func_800B5C1C(3));
    if (m != 0xFF) {
        s32 v = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x80);
        if (v <= 0) {
            v = 1;
        }
        if (D_8006EBC8_cc5[m].h16 < v) {
            v = D_8006EBC8_cc5[m].h16;
        }
        D_8006EBC8_cc5[m].hB8 = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

typedef struct { u8 p[0x16]; s16 h16; u8 q[0xB8 - 0x18]; s16 hB8; u8 r[0xCC - 0xBA]; } P_cc6;
extern P_cc6 D_8006EBC8_cc6[] asm("D_8006EBC8");
void func_800CC6FC(void) {
    s32 m = func_800BAA90(func_800B5C1C(3));
    if (m != 0xFF) {
        s32 v = func_800B5C54(1, D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 5], 0x80) + D_8006EBC8_cc6[m].hB8;
        if (D_8006EBC8_cc6[m].h16 < v) {
            v = D_8006EBC8_cc6[m].h16;
        }
        D_8006EBC8_cc6[m].hB8 = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 6;
}

typedef struct { s32 w; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Gs_hC7B8;
typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z; u8 p1[0xB6]; u16 hFE; u8 p1b[0x16]; u16 h116; Gs_hC7B8 e[13]; u8 p2[0xC]; s32 st, cur; u8 p3[0x2A]; u16 h25A[9]; u8 b26C, b26D, b26E, b26F; u32 f270, f274; } G_hC7B8;
extern G_hC7B8 *Gp_hC7B8 asm("D_1F800004");
extern G_hC7B8 *D_800E257C_hC7B8 asm("D_800E257C");
extern s16 D_800E3C6C_hC7B8 asm("D_800E3C6C");
extern u8 *D_800E14B8_hC7B8 asm("D_800E14B8");
extern s32 D_800E6470_hC7B8 asm("D_800E6470");
typedef struct { u8 b0, b1; u8 p0[0x2E]; u16 h30[8]; u16 h40[0x34]; u32 wA8, wAC, wB0, wB4; s16 hB8; u8 p1[0x12]; } Ch_hC7B8;
typedef union { Ch_hC7B8 c[1]; struct { u8 p[0x2354]; u16 h2354; } b; struct { u8 p[0x2B98]; u16 id[1]; } i; struct { u8 p[0x2DE4]; u8 k[1]; } k; struct { u8 p[0x30B0]; u32 f; } f; } Sv_hC7B8;
extern Sv_hC7B8 D_8006EBC8_hC7B8 asm("D_8006EBC8");
s32 func_800B5BEC_hC7B8(s32) asm("func_800B5BEC");
s32 func_800B5C1C_hC7B8(s32) asm("func_800B5C1C");
s32 func_800BAA90_hC7B8(s32) asm("func_800BAA90");
s32 func_800C6BA4_hC7B8(s32) asm("func_800C6BA4");
s32 func_800B5C54_hC7B8(s32, s32, s32) asm("func_800B5C54");
/* Event op: take HP from a party member (double with status 8), leaving at least 1. */
void func_800CC7B8(void) {
    s32 n = func_800BAA90_hC7B8(func_800B5C1C_hC7B8(3));
    s32 hp;

    if (n != 0xFF) {
        if ((D_8006EBC8_hC7B8.c[n].wA8 | D_8006EBC8_hC7B8.c[n].wB0) & 8) {
            hp = D_8006EBC8_hC7B8.c[n].hB8 - func_800B5C54_hC7B8(1, D_800E14B8_hC7B8[Gp_hC7B8->st + 5], 0x80) * 2;
        } else {
            hp = D_8006EBC8_hC7B8.c[n].hB8 - func_800B5C54_hC7B8(1, D_800E14B8_hC7B8[Gp_hC7B8->st + 5], 0x80);
        }
        if (hp <= 0) {
            hp = 1;
        }
        D_8006EBC8_hC7B8.c[n].hB8 = hp;
    }
    Gp_hC7B8->st += 6;
}

typedef struct { u8 p[0xA8]; s32 fA8; s32 fAC; s32 fB0; u8 q[0xCC - 0xB4]; } S8006EBC8_cd;
extern S8006EBC8_cd D_8006EBC8_cd[] asm("D_8006EBC8");
void func_800CC8DC(void) {
    s32 i = func_800BAA90(func_800B5C1C(3));
    if (i != 0xFF) {
        func_800B5B98(func_800B5BEC(1), (D_8006EBC8_cd[i].fA8 | D_8006EBC8_cd[i].fB0) & 0xFF);
    }
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x274]; u32 lo : 10; u32 b : 1; u32 hi : 21; } S800E257Ci;
void func_800CC974(void) {
    s32 v = func_800C6BA4(2);
    if (v != 0xFF) {
        ((S800E257Ci *)D_800E257C)[v].b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

extern s32 D_8007257C;
void func_800CCA14(void) {
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        D_1F800004_c->pc--;
    } else {
        D_8007257C = 1;
        D_1F800004_c->pc++;
    }
}

typedef struct { u8 p[0x258]; s16 h258; u8 r[0x278 - 0x25A]; } S800E257Cc;
void func_800CCA80(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        ((S800E257Cc *)D_800E257C)[v].h258 = func_800B5C1C(2);
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800CCAFC(void) {
    s16 v = func_800B5C1C(1);
    *(s16 *)(D_1F800004 + 0x258) = v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x2344]; u16 a; u8 q[0x2352 - 0x2346]; u16 b; } S_ccb;
extern S_ccb D_8006EBC8_ccb asm("D_8006EBC8");
extern s16 D_800E57A0_ccb[] asm("D_800E57A0");
extern u8 D_8006B47A;
extern s32 D_8007E6E8;
void func_80019FE4(void);
void func_800221E0(void);
void func_8001B5A0(void);
void func_800CCB38(void) {
    u16 s = D_800E57A0_ccb[0x1A];
    s32 i;
    s32 v;
    func_80019FE4();
    func_800221E0();
    D_8007E6E8 = 8;
    func_800B5B98(6, 8);
    func_8001B5A0();
    for (i = 0x1E7; i >= 0; i--) {
        D_800E57A0_ccb[i] = 0;
    }
    for (i = 0; i < 0x200; i++) {
        D_800E57A0_ccb[i + 0x200] = 0;
    }
    D_800E57A0_ccb[0x1A] = s;
    D_8006EBC8_ccb.a = s;
    v = D_8006B47A - 1;
    D_800E57A0_ccb[0x21] = v;
    D_8006EBC8_ccb.b = v;
    *(s32 *)(D_1F800004 + 0x228) += 1;
}

typedef struct { u8 p[0x238E]; u16 h238E; u8 q[0x2714 - 0x2390]; u32 f2714; u8 r[0x37C4 - 0x2718]; s16 h37C4; } S8006EBC8_q;
extern S8006EBC8_q D_8006EBC8_q asm("D_8006EBC8");
void func_8001A06C(void);
void func_8001B53C(void);
void func_800CCC18(void) {
    if (D_8006EBC8_q.h238E == 0) {
        func_8001A06C();
        func_8001B53C();
        D_8006EBC8_q.h37C4 = 0x203;
    } else {
        func_8001B53C();
        D_8006EBC8_q.f2714 |= 0x30000000;
    }
    *(s32 *)(D_1F800004 + 0x228) += 1;
}

typedef struct { u8 p[0x270]; u32 lo : 24; u32 b : 1; u32 hi : 7; u8 q[0x278 - 0x274]; } A800CCC9C;
typedef struct { u8 p[0x74]; A800CCC9C *a; } S800E2508_g;
extern S800E2508_g D_800E2508_g asm("D_800E2508");
void func_800CCC9C(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] != 0xFF) {
            D_800E2508_g.a[D_800724F0[i]].b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { s32 w; s16 h4, h6, h8, hA, hC, hE, h10, h12; } Gs_hCD48;
typedef struct { u8 p[0x38]; u32 f38; s32 x, y, z; u8 p1[0xB6]; u16 hFE; u8 p1b[0x16]; u16 h116; Gs_hCD48 e[13]; u8 p2[0xC]; s32 st, cur; u8 p3[0x2A]; u16 h25A[9]; u8 b26C, b26D, b26E, b26F; u32 f270, f274; } G_hCD48;
extern G_hCD48 *Gp_hCD48 asm("D_1F800004");
extern G_hCD48 *D_800E257C_hCD48 asm("D_800E257C");
extern s16 D_800E3C6C_hCD48 asm("D_800E3C6C");
extern u8 *D_800E14B8_hCD48 asm("D_800E14B8");
extern s32 D_800E6470_hCD48 asm("D_800E6470");
s32 func_800B5BEC_hCD48(s32) asm("func_800B5BEC");
s32 func_800B5C1C_hCD48(s32) asm("func_800B5C1C");
s32 func_800BAA90_hCD48(s32) asm("func_800BAA90");
s32 func_800C6BA4_hCD48(s32) asm("func_800C6BA4");
s32 func_800B5C54_hCD48(s32, s32, s32) asm("func_800B5C54");
void func_800CCD48(void) {
    s32 n = func_800C6BA4_hCD48(2);
    s32 v;

    if (n != 0xFF) {
        v = func_800B5C1C_hCD48(3);
        D_800E257C_hCD48[n].h25A[D_800E14B8_hCD48[Gp_hCD48->st + 1]] = v;
        if (v == 0xFF) {
            Gp_hCD48->f270 &= ~0x1000000;
        } else {
            Gp_hCD48->f270 |= 0x1000000;
        }
    }
    Gp_hCD48->st += 5;
}

void func_800CCE18(void) {
    if (!(*(u32 *)(D_1F800004 + 0x38) & 0x400000)) {
        *(s16 *)(D_1F800004 + 0x116) = func_800B5C1C(1);
        *(u32 *)(D_1F800004 + 0x270) |= 0x1000000;
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

extern s32 D_800E6474;
void func_800AB328(s32, s32, s32);
void func_800CCE8C(void) {
    s32 a = func_800B5C1C(1);
    s32 b = func_800B5C1C(3);
    func_800AB328(D_800E6474, a, b);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x6CC]; u32 lo : 14; u32 b : 1; u32 hi : 17; } S800E3A50_14;
extern S800E3A50_14 D_800E3A50_14 asm("D_800E3A50");
void func_800CCEEC(void) {
    D_800E3A50_14.b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern u8 D_8006B43D;
extern u8 *D_1F800004_q40 asm("D_1F800004");

void func_800CCF40(void) {
    u8 *a0 = D_1F800004_q40;
    s32 idx = *(volatile s32 *)(a0 + 0x228);
    u8 val = D_800E14B8[idx + 1];
    *(volatile s32 *)(a0 + 0x228) += 2;
    D_8006B43D = val;
}

void func_800CCF78(s32 arg0, s32 arg1, s32 arg2) {
    if (!(arg0 & 1)) {
        D_8006EBC8_h.t[(arg0 >> 1) + arg1 * 22] = arg2 | (D_8006EBC8_h.t[(arg0 >> 1) + arg1 * 22] & 0xF0);
    } else {
        D_8006EBC8_h.t[(arg0 >> 1) + arg1 * 22] = (D_8006EBC8_h.t[(arg0 >> 1) + arg1 * 22] & 0xF) | (arg2 << 4);
    }
}

s32 func_800CD004(s32 arg0, s32 arg1) {
    if (!(arg0 & 1)) {
        return D_8006EBC8_h.t[(arg0 >> 1) + arg1 * 22] & 0xF;
    }
    return D_8006EBC8_h.t[(arg0 >> 1) + arg1 * 22] >> 4;
}

typedef struct { u8 p[0x40]; u16 h40[0x30]; u8 q[0xCC - 0xA0]; } P_cd0;
extern P_cd0 D_8006EBC8_cd0[] asm("D_8006EBC8");
s32 func_800CD004(s32, s32);
void func_800CD074(s32 m) {
    s32 i;
    for (i = 0; i < 0x30; i++) {
        if ((D_8006EBC8_cd0[m].h40[i] & 0x1FF) < 0x80) {
            u8 x = func_800CD004(i, m);
            func_800BB3EC(D_8006EBC8_cd0[m].h40[i] & 0x1FF, x, 1);
            D_8006EBC8_cd0[m].h40[i] &= 0xC000;
            func_800CCF78(i, m, 0);
        }
    }
}

typedef struct { u8 p[0x20]; u16 h20; u16 h22; u16 h24[3]; u8 q[0xCC - 0x2A]; } R_cd1;
typedef struct { R_cd1 r[0x2C]; u8 p[0x2DD8 - 0x2C * 0xCC]; u32 b1[2]; u8 q[0x3794 - 0x2DE0]; u32 w3794; u32 w3798; u32 w379C; u32 w37A0; u8 q2[0x37BC - 0x37A4]; u32 b2[2]; } S_cd1;
extern S_cd1 D_8006EBC8_cd1 asm("D_8006EBC8");
void func_800CD074();
void func_800BB614();
void func_800CD138(void) {
    s32 i;
    s32 j;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        u32 a;
        u32 b;
        for (i = 0; i < 0x2C; i++) {
            if (D_8006EBC8_cd1.b1[i >> 5] & (1 << (i & 0x1F))) {
                func_800CD074(i);
                for (j = 0; j < 3; j++) {
                    if (D_8006EBC8_cd1.r[i].h24[j] != 0) {
                        func_800BB614(D_8006EBC8_cd1.r[i].h24[j]);
                        D_8006EBC8_cd1.r[i].h24[j] = 0;
                    }
                }
            }
        }
        a = D_8006EBC8_cd1.b1[0];
        b = D_8006EBC8_cd1.b1[1];
        D_8006EBC8_cd1.b1[0] = 1;
        D_8006EBC8_cd1.b1[1] = 0;
        D_8006EBC8_cd1.w3798 = 0;
        D_8006EBC8_cd1.w379C = 0;
        D_8006EBC8_cd1.w37A0 = 0;
        D_8006EBC8_cd1.w3794 = 1;
        D_8006EBC8_cd1.b2[0] = a;
        D_8006EBC8_cd1.b2[1] = b;
    } else {
        D_8006EBC8_cd1.b1[0] |= D_8006EBC8_cd1.b2[0];
        D_8006EBC8_cd1.b1[1] |= D_8006EBC8_cd1.b2[1];
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x6CC]; u32 lo : 16; u32 b : 1; u32 hi : 15; } S800E3A50_16;
extern S800E3A50_16 D_800E3A50_16 asm("D_800E3A50");
void func_800CD2A4(void) {
    D_800E3A50_16.b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800CD2FC(void) {
    func_800B5B98(func_800B5BEC(1), D_8007E774);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x26E2]; u16 f; } S8006EBC8e;
extern S8006EBC8e D_8006EBC8_e asm("D_8006EBC8");
typedef struct { u8 p[0x3D2]; u16 f; } S800E57A0;
extern S800E57A0 D_800E57A0;
void func_800CD348(void) {
    D_8006EBC8_e.f &= ~0x20;
    D_800E57A0.f &= ~0x20;
    (*(s32 *)(D_1F800004 + 0x228))++;
}

extern s16 D_80071C74;
void func_800CD38C(void) {
    func_800B5B98(func_800B5BEC(1), D_80071C74);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 pad[0x30AC]; u16 a; u16 b; } S8006EBC8;
extern S8006EBC8 D_8006EBC8_s asm("D_8006EBC8");
void func_800CD3D8(void) {
    D_8006EBC8_s.b = D_8006EBC8_s.a;
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { u8 p[0x6CC]; u32 lo : 17; u32 b : 1; u32 hi : 14; } S800E3A50_17;
extern S800E3A50_17 D_800E3A50_17 asm("D_800E3A50");
void func_800CD404(void) {
    D_800E3A50_17.b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800CD45C(void) {
    DrawSync(0);
    (*(s32 *)(D_1F800004 + 0x228))++;
}

typedef struct { u8 p[0x28]; s16 h28; s16 h2A; s16 h2C; u8 q[0x228 - 0x2E]; s32 pc; } C800CD498;
extern C800CD498 *D_1F800004_f asm("D_1F800004");
void func_800CD498(void) {
    D_1F800004_f->h28 = func_800B5C54(1, D_800E14B8[D_1F800004_f->pc + 7], 0x80);
    D_1F800004_f->h2A = func_800B5C54(5, D_800E14B8[D_1F800004_f->pc + 7], 0x20);
    D_1F800004_f->h2C = func_800B5C54(3, D_800E14B8[D_1F800004_f->pc + 7], 0x40);
    D_1F800004_f->pc += 8;
}

typedef struct { u8 p[0x30]; s16 h30; s16 h32; s16 h34; u8 q[0x228 - 0x36]; s32 pc; } C800CD544;
extern C800CD544 *D_1F800004_g asm("D_1F800004");
void func_800CD544(void) {
    D_1F800004_g->h30 = func_800B5C54(1, D_800E14B8[D_1F800004_g->pc + 7], 0x80);
    D_1F800004_g->h32 = func_800B5C54(5, D_800E14B8[D_1F800004_g->pc + 7], 0x20);
    D_1F800004_g->h34 = func_800B5C54(3, D_800E14B8[D_1F800004_g->pc + 7], 0x40);
    D_1F800004_g->pc += 8;
}

typedef struct { u8 p[0xD8]; s32 fD8; u8 q[0x278 - 0xDC]; } A_cd5;
extern A_cd5 *D_800E257C_cd5 asm("D_800E257C");
void func_8009789C(s32, s32, s32 *);
void func_800CD5F0(void) {
    s32 out[3];
    s32 i = func_800C6BA4(1);
    if (i != 0xFF) {
        func_8009789C(D_800E257C_cd5[i].fD8, func_800B5C1C(2), out);
        func_800B5B98(func_800B5BEC(4), out[0]);
        func_800B5B98(func_800B5BEC(6), out[2]);
        func_800B5B98(func_800B5BEC(8), out[1]);
    } else {
        func_800B5B98(func_800B5BEC(4), 0);
        func_800B5B98(func_800B5BEC(6), 0);
        func_800B5B98(func_800B5BEC(8), 0);
    }
    *(s32 *)(D_1F800004 + 0x228) += 10;
}

extern s32 D_800E6418;
extern s16 *D_800E39E4;
void func_800CD6F4(void) {
    D_800E6418 = 0;
    D_800E39E4[0] = func_800B5B34(0x330);
    D_800E39E4[1] = func_800B5B34(0x332);
    (*(s32 *)(D_1F800004 + 0x228))++;
}

extern s16 D_800E3A50_s16[] asm("D_800E3A50");
void func_800CD754(void) {
    s32 v = func_800C6BA4(1);
    if (v != 0xFF) {
        D_800E3A50_s16[func_800B5C1C(2) & 7] = v;
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { s16 v; s16 p[9]; } Gs_hD7C4;
typedef struct { u8 p[0x124]; Gs_hD7C4 e[13]; s32 st; s32 cur; } G_hD7C4;
extern G_hD7C4 *Gp_hD7C4 asm("D_1F800004");
typedef struct { u8 p[0x38]; u32 b0 : 1; u32 b1 : 31; u8 p2[6]; s16 h42; u8 p3[0xBE]; s16 h102; u8 p4[0x174]; } Ob_hD7C4;
typedef struct { u8 p[0x70]; s32 n; Ob_hD7C4 *o; } W_hD7C4;
extern W_hD7C4 D_800E2508_hD7C4 asm("D_800E2508");
extern Ob_hD7C4 *D_800E257C_hD7C4 asm("D_800E257C");
extern struct { s16 v; } D_800E3C6C_s_hD7C4 asm("D_800E3C6C");
s32 func_800C6BA4_hD7C4(s32) asm("func_800C6BA4");
void func_800CD7C4(void) {
    s32 n = func_800C6BA4_hD7C4(1);
    s32 i;

    if (n != 0xFF) {
        for (i = 0; i < D_800E2508_hD7C4.n; i++) {
            D_800E2508_hD7C4.o[i].b0 = 0;
        }
        D_800E3C6C_s_hD7C4.v = n;
        ((Ob_hD7C4 *)(n * sizeof(Ob_hD7C4) + (s32)D_800E257C_hD7C4))->b0 = 1;
    }
    Gp_hD7C4->st += 2;
}

void func_800CD898(void) {
    u8 *c = D_1F800004;
    if (D_800E14B8[*(s32 *)(c + 0x228) + 1] == 0) {
        *(u32 *)(c + 0x38) &= ~0x100000;
    } else {
        *(u32 *)(c + 0x38) |= 0x100000;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

extern s32 D_8007E6C0[];
void func_800CD908(void) {
    s32 a = func_800B5C1C(1);
    s32 i;
    s32 t;
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == a) {
            break;
        }
    }
    if ((u32)(i - 1) < 2) {
        func_800C08F4(i);
        func_800C08F4(0);
        func_800C0A78(i, 0);
        func_800C08AC(0);
        func_800C08AC(i);
        t = D_8007E6C0[0];
        D_8007E6C0[0] = D_8007E6C0[i];
        D_8007E6C0[i] = t;
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

extern s16 D_800E411A;
void func_800CD9E0(void) {
    D_800E411A = func_800B5C1C(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u16 v[0x200]; } K_cda;
typedef struct { u8 p0[0x10C]; u16 h10C[0x30]; u8 p1[0x2310 - 0x16C]; K_cda k; } S_cda;
extern S_cda D_8006EBC8_cda asm("D_8006EBC8");
extern K_cda D_800E57A0_cda asm("D_800E57A0");
void func_800CDA20(void) {
    s32 i;
    u16 v;
    s32 r;
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        for (i = 0; i < 0x18; i++) {
            D_8006EBC8_cda.k.v[0x1CA + i] = D_800E57A0_cda.v[0x1CA + i] = 0;
            D_8006EBC8_cda.k.v[0x19A + i] = D_800E57A0_cda.v[0x19A + i] = 0;
        }
        for (i = 0; i < 0x30; i++) {
            v = D_8006EBC8_cda.h10C[i] & 0x1FF;
            if (v < 0x80) {
                D_800E57A0_cda.v[0x19A + i] = v;
                D_8006EBC8_cda.k.v[0x19A + i] = v;
                D_8006EBC8_cda.h10C[i] &= 0xC000;
                r = func_800CD004(i, 1);
                func_800CCF78(i, 1, 0);
                if (!(i & 1)) {
                    D_8006EBC8_cda.k.v[0x1CA + (i >> 1)] = D_800E57A0_cda.v[0x1CA + (i >> 1)] |= (r & 0xFF);
                } else {
                    D_8006EBC8_cda.k.v[0x1CA + (i >> 1)] = D_800E57A0_cda.v[0x1CA + (i >> 1)] |= (r & 0xFF) << 4;
                }
            }
        }
    } else {
        for (i = 0; i < 0x30; i++) {
            func_800BB3EC(D_8006EBC8_cda.k.v[0x19A + i], (D_8006EBC8_cda.k.v[0x1CA + i] >> ((i & 1) << 2)) & 0xF, 1);
            D_8006EBC8_cda.k.v[0x19A + i] = 0;
            D_800E57A0_cda.v[0x19A + i] = 0;
        }
        for (i = 0; i < 0x18; i++) {
            D_800E57A0_cda.v[0x1CA + i] = D_8006EBC8_cda.k.v[0x1CA + i] = 0;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

s32 func_800CDC78(void) {
    D_800E6480 = 1;
    if (func_800BDC54() == -1 || func_800CF354() != 0) {
        (*(s32 *)(D_1F800004 + 0x228))--;
        return 1;
    }
    return 0;
}

extern s32 D_800E21E8;
extern u8 D_800E41D3;
void func_800CDCDC(void) {
    if (func_800CDC78() == 0) {
        D_800E21E8 = func_800B5C1C(1);
        D_800E41D3 = 1;
        func_800A8A30(0x1);
        *(s32 *)(D_1F800004 + 0x228) += 3;
    }
}

extern s32 D_800E21EC;
extern u8 D_800E41D9;
void func_800CDD44(void) {
    if (func_800CDC78() == 0) {
        D_800E21EC = func_800B5C1C(1);
        D_800E41D9 = 1;
        func_800A8A30(0xBD);
        *(s32 *)(D_1F800004 + 0x228) += 3;
    }
}

extern s32 D_800E21EC;
extern u8 D_800E5049;
void func_800CDDAC(void) {
    if (func_800CDC78() == 0) {
        D_800E21EC = func_800B5C1C(1);
        D_800E5049 = 1;
        func_800A8A30(0xBD);
        *(s32 *)(D_1F800004 + 0x228) += 3;
    }
}

extern s32 D_800E21EC;
extern u8 D_800E5460;
void func_800CDE14(void) {
    if (func_800CDC78() == 0) {
        D_800E21EC = func_800B5C1C(1);
        D_800E5460 = 1;
        func_800A8A30(0xBD);
        *(s32 *)(D_1F800004 + 0x228) += 3;
    }
}

extern u8 D_800E39E0;
void func_800CDE7C(void) {
    if (func_800CDC78() == 0) {
        D_800E39E0 = 1;
        func_800A8A30(3);
        (*(s32 *)(D_1F800004 + 0x228))++;
    }
}

typedef struct { u8 p[0x20]; u16 h20; u16 h22; u16 h24[3]; u8 q[0xCC - 0x2A]; } R_cde;
typedef struct { R_cde r[0x2C]; u8 p[0x2DD8 - 0x2C * 0xCC]; u32 b1[2]; u8 q[0x37BC - 0x2DE0]; u32 b2[2]; } S_cde;
extern S_cde D_8006EBC8_cde asm("D_8006EBC8");
extern s16 D_800E581E_cde asm("D_800E581E");
extern s16 D_80070F56_cde asm("D_80070F56");
extern u8 D_800E3A1A_cde asm("D_800E3A1A");
s32 func_800CDC78();
void func_800CD074();
void func_800BB614();
void func_800A8A30();
void func_800CDED0(void) {
    s32 i;
    s32 j;
    if (func_800CDC78() == 0) {
        for (i = 0; i < 0x2C; i++) {
            if ((D_8006EBC8_cde.b1[i >> 5] | D_8006EBC8_cde.b2[i >> 5]) & (1 << (i & 0x1F))) {
                func_800CD074(i);
                if (D_8006EBC8_cde.r[i].h20 != 0) {
                    func_800BB614(D_8006EBC8_cde.r[i].h20);
                    D_8006EBC8_cde.r[i].h20 = 0;
                }
                if (D_8006EBC8_cde.r[i].h22 != 0) {
                    func_800BB614(D_8006EBC8_cde.r[i].h22);
                    D_8006EBC8_cde.r[i].h22 = 0;
                }
                for (j = 0; j < 3; j++) {
                    if (D_8006EBC8_cde.r[i].h24[j] != 0) {
                        func_800BB614(D_8006EBC8_cde.r[i].h24[j]);
                        D_8006EBC8_cde.r[i].h24[j] = 0;
                    }
                }
            }
        }
        D_800E581E_cde = 3;
        D_80070F56_cde = 3;
        func_800A8A30(3);

        { u8 *c = D_1F800004; s32 pc = *(s32 *)(c + 0x228); D_800E3A1A_cde = 1; *(s32 *)(c + 0x228) = pc + 1; }
    }
}

typedef struct { s32 w[0x37D0 / 4]; } B8006EBC8;
extern B8006EBC8 D_8006EBC8_blk asm("D_8006EBC8");
extern u8 D_800E39E1;
extern B8006EBC8 *D_800E4184;
B8006EBC8 *func_8003CD38(s32, s32);
void func_800A8A30(s32);
void func_800CE030(void) {
    if (func_800CDC78() == 0) {
        B8006EBC8 *p;
        u8 *c;
        s32 t;
        D_800E39E1 = 1;
        p = func_8003CD38(0x37D0, 0);
        D_800E4184 = p;
        *p = D_8006EBC8_blk;
        func_800A8A30(3);
        c = D_1F800004;
        t = *(s32 *)(c + 0x228);
        D_800E41D2 = 1;
        *(s32 *)(c + 0x228) = t + 1;
    }
}

s32 func_800CDC78(void);
void func_800A8A30(s32);
void func_800CE0D8(void) {
    if (func_800CDC78() == 0) {
        func_800A8A30(3);
        D_800E41A4 = 1;
        D_1F800004_c->pc++;
    }
}

typedef struct { u8 p[0x6CC]; u32 lo : 15; u32 b : 1; u32 hi : 16; } S800E3A50_15;
extern S800E3A50_15 D_800E3A50_15 asm("D_800E3A50");
void func_800CE128(void) {
    D_800E3A50_15.b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800CE180(void) {
    ((F800C8ECC *)(D_1F800004 + 0x274))->b9 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

void func_800CE1C8(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        func_800B9614(func_800B5C1C(2));
    } else {
        func_800B9654(func_800B5C1C(2));
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

void func_800CE250(void) {
    if (D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1] == 0) {
        func_800B9590(func_800B5C1C(2));
    } else {
        func_800B95D0(func_800B5C1C(2));
    }
    *(s32 *)(D_1F800004 + 0x228) += 4;
}

typedef struct { u8 p[0x228]; s32 pc; } C_ce2;
extern C_ce2 *D_1F800004_ce2 asm("D_1F800004");
extern u8 D_800E61F0, D_800E3A00, D_800E41D3, D_800E41D9, D_800E5049, D_800E39E0, D_800E3A1A, D_800E5460, D_800E41A4, D_800E41D2;
extern s32 D_800E6480;
void func_800CE2D8(void) {
    if (D_800E61F0 == 0 && D_800E3A00 == 0 && D_800E41D3 == 0 && D_800E41D9 == 0 && D_800E5049 == 0 &&
        D_800E39E0 == 0 && D_800E3A1A == 0 && D_800E5460 == 0 && D_800E41A4 == 0 && D_800E41D2 == 0) {
        D_1F800004_ce2->pc += 1;
    } else {
        D_800E6480 = 1;
        D_1F800004_ce2->pc -= 1;
    }
}

typedef struct { u8 p[0x21C]; s16 h21C; } S800E3A50_21Cb;
extern S800E3A50_21Cb D_800E3A50_21Cb asm("D_800E3A50");
void func_800B569C(s32, s32);
void func_800CE3DC(void) {
    s32 i;
    if (D_800724F0[0] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            func_800B569C(D_800E3A50_21Cb.h21C, 0);
        }
    }
    if (D_800724F0[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            func_800B569C(D_800724F0[1], 1);
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 1;
}

s32 func_800CE48C(s32 arg0, s32 arg1) {
    s32 n = 0;
    u16 x = arg0 & arg1;
    s32 i;
    for (i = 15; i >= 0; i--) {
        if (x & 1) {
            n++;
        }
        x >>= 1;
    }
    return n;
}

typedef struct { u8 p[0x24]; u16 h24[3]; u8 q[0xCC - 0x2A]; } S8006EBC8_ce4;
extern S8006EBC8_ce4 D_8006EBC8_ce4[] asm("D_8006EBC8");
void func_800CD074(s32);
void func_800CE4BC(void) {
    s32 m = func_800B5C1C(1);
    s32 i;
    func_800CD074(m);
    for (i = 0; i < 3; i++) {
        if (D_8006EBC8_ce4[m].h24[i] != 0) {
            func_800BB614(D_8006EBC8_ce4[m].h24[i]);
            D_8006EBC8_ce4[m].h24[i] = 0;
        }
    }
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 p[0x20]; u16 h20; u8 q[0xCC - 0x22]; } S8006EBC8_ce;
extern S8006EBC8_ce D_8006EBC8_ce[] asm("D_8006EBC8");
void func_800CE570(void) {
    s32 v = func_800B5C1C(3);
    func_800BB58C(D_8006EBC8_ce[func_800B5C1C(1)].h20, 1);
    D_8006EBC8_ce[func_800B5C1C(1)].h20 = v;
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

typedef struct { u8 p[0x30]; u16 h30[8]; u16 h40[0x46]; } R_ce6;
extern R_ce6 D_8006EBC8_ce6[] asm("D_8006EBC8");
s32 func_800CE48C();
void func_800BB3EC(s32, s32, s32);
void func_800CE610(s32 n) {
    s32 i;
    s32 sum;
    s32 c = func_800B5C1C(1);
    s32 v;
    i = 0;
    sum = 0;
    for (; i < n; i++) {
        if (i == n - 1) {
            sum += func_800CE48C(D_8006EBC8_ce6[c].h30[i], 0xFF);
        } else {
            sum += func_800CE48C(D_8006EBC8_ce6[c].h30[i], 0xFFFF);
        }
    }
    sum--;
    v = D_8006EBC8_ce6[c].h40[sum] & 0x1FF;
    if (v != 0 && v < 0x80) {
        func_800BB3EC(v, 1, 1);
    }
    D_8006EBC8_ce6[c].h40[sum] = (func_800B5C1C(3) - 0x200) | (D_8006EBC8_ce6[c].h40[sum] & 0xC000);
    *(s32 *)(D_1F800004 + 0x228) += 5;
}

void func_800CE610(s32);
void func_800CE774(void) {
    func_800CE610(7);
}

void func_800CE794(void) {
    func_800CE610(5);
}

void func_800CE7B4(void) {
    func_800CE610(3);
}

extern u8 D_800E491A;
void func_800CE7D4(void) {
    u8 *c = D_1F800004;
    s32 pc = *(s32 *)(c + 0x228);
    D_800E6480 = 1;
    if (D_800E14B8[pc + 1] == 0) {
        D_800E491A = 1;
        func_800B5B98(0x42, func_800B5C1C(2));
        *(s32 *)(D_1F800004 + 0x228) += 4;
    } else {
        *(s32 *)(c + 0x228) = D_800E491A ? pc - 1 : pc + 2;
    }
}

extern s16 D_800E3C70;
void func_800CE870(void) {
    D_800E3C70 = func_800B5BEC(1);
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

s32 func_800BC4E4(void);
void func_800CE8B0(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    func_800B5B98(v, func_800BC4E4());
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

typedef struct { u8 a; u8 b; } S8006EBC8_1;
extern S8006EBC8_1 D_8006EBC8_1 asm("D_8006EBC8");
void func_800CE904(void) {
    s32 v = func_800B5C1C(1);
    D_8006EBC8_1.b = (D_8006EBC8_1.b & 7) | (1 << (v + 3));
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

extern u16 D_8007238C;
void func_800CE960(void) {
    s32 v = func_800B5C1C(1);
    if ((D_8007238C >> v) & 1) {
        *(s32 *)(D_1F800004 + 0x228) += 5;
    } else {
        *(s32 *)(D_1F800004 + 0x228) = func_800B5BEC(3);
    }
}

typedef struct { u8 p[0x37C4]; u16 f; } S8006EBC8z;
extern S8006EBC8z D_8006EBC8_z asm("D_8006EBC8");
void func_800CE9C8(void) {
    s32 v = func_800B5C1C(1);
    D_8006EBC8_z.f |= 1 << v;
    *(s32 *)(D_1F800004 + 0x228) += 3;
}

extern u8 D_800724E5;
void func_800CEA1C(void) {
    if (func_800BDC54() == -1) {
        D_1F800004_c->pc--;
    } else {
        u8 *c;
        s32 t;
        D_800724E5 = func_800B5C1C(1);
        c = D_1F800004;
        t = *(s32 *)(c + 0x228);
        D_800E3A00 = 1;
        *(s32 *)(c + 0x228) = t + 3;
    }
    D_800E6480 = 1;
}

extern u8 D_800E61F0;
void func_800CEA9C(void) {
    if (func_800BDC54() == -1) {
        D_1F800004_c->pc--;
    } else {
        D_800E61F0 = 1;
        D_1F800004_c->pc++;
    }
    D_800E6480 = 1;
}

typedef struct { u8 p[0x6CC]; u32 lo : 18; u32 b : 1; u32 hi : 13; } S800E3A50_18;
extern S800E3A50_18 D_800E3A50_18 asm("D_800E3A50");
void func_800CEB08(void) {
    D_800E3A50_18.b = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u32 rest : 31; u32 b31 : 1; } F800CEB60;
void func_800CEB60(void) {
    ((F800CEB60 *)(D_1F800004 + 0x270))->b31 = D_800E14B8[*(s32 *)(D_1F800004 + 0x228) + 1];
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x228]; s32 pc; u8 q[0x270 - 0x22C]; u32 f270; u8 b274; } C800CEBA8;
extern C800CEBA8 *D_1F800004_h asm("D_1F800004");
void func_800CEBA8(void) {
    u8 *c = D_1F800004;
    switch (D_800E14B8[*(s32 *)(c + 0x228) + 1]) {
    case 0:
        *(u32 *)(c + 0x270) &= ~0x40000000;
        break;
    case 1:
        *(u32 *)(c + 0x270) |= 0x40000000;
        break;
    default:
        D_1F800004_h->f270 |= 0x40000000;
        D_1F800004_h->b274 = D_800E14B8[D_1F800004_h->pc + 1];
        break;
    }
    *(s32 *)(D_1F800004 + 0x228) += 2;
}

typedef struct { u8 p[0x2F98]; u8 b[6]; } S8006EBC8_2F98;
extern S8006EBC8_2F98 D_8006EBC8_2F98 asm("D_8006EBC8");
extern u8 D_800E16B0[];
void func_800CEC5C(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_8006EBC8_2F98.b[i] != D_800E16B0[i]) {
            D_1F800004_c->pc++;
            return;
        }
    }
    D_8006EBC8_2F98.b[4] = 100;
    D_8006EBC8_2F98.b[5] = 0;
    *(s32 *)(D_1F800004 + 0x228) += 1;
}

extern void (*D_800E16B8[])(void);
void func_800CECE4(void) {
    s32 pc = ++*(s32 *)(D_1F800004 + 0x228);
    D_800E16B8[D_800E14B8[pc]]();
}

typedef struct { s32 f0; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; s16 h10; s16 h12; } SL_ced;
typedef struct { u8 p[0x118]; SL_ced s[8]; u8 q[0x228 - 0x1B8]; s32 pc; s32 idx; } C_ced;
extern C_ced *D_1F800004_ced asm("D_1F800004");
extern u8 *D_800E14B8_ced asm("D_800E14B8");
extern s32 D_800E6480;
extern s32 D_800E6470;
extern s32 D_800E6478;
extern void (*D_800E18D0[])(void);
void func_800CED44(s32 n) {
    s32 i;
    D_800E6480 = 0;
    D_800E6470 = n;
    func_800BD9F0();
    for (i = 0; i < D_800E6470; i++) {
        C_ced *c = D_1F800004_ced;
        u8 *p = D_800E14B8_ced;
        p += c->pc;
        if (*p == 0) {
            c->s[c->idx].h4 = 0xF;
            c->s[c->idx].h6 = 0xFF;
            return;
        }
        D_800E18D0[*p]();
        if (D_800E6478 == 0) {
            i = 0;
            D_800E6470 = 0xFFFF;
        } else if (i >= 0x41) {
            return;
        }
        if (D_800E6480 == 1 && D_800E6478 == 1) {
            return;
        }
    }
}

extern u8 D_800E1D10_2[][8] asm("D_800E1D10");
extern u8 D_800E1D10[];
void func_800CF664(s32 v, u8 *out);
u8 *func_800CEE8C(s32 a, s32 b) {
    s32 x = func_800B5B34(a * 2 + 0x1A);
    s32 add, c, i, j;
    func_800CF664(x, D_800E1D10_2[a + b]);
    if (b == 0) {
        add = 0xD0;
        c = 0xF6;
    } else {
        add = 0x28;
        c = 0x23;
    }
    j = 0;
    for (i = 0; i < 4; i++) {
        if (D_800E1D10_2[a + b][i + 1] != 0) {
            break;
        }
        j++;
    }
    for (i = 0; i < 5; i++) {
        D_800E1D10_2[a + b][i + 1] += add;
    }
    if (x < 0) {
        D_800E1D10_2[a + b][j] = c;
        return &D_800E1D10_2[a + b][j];
    }
    return &D_800E1D10_2[a + b][j + 1];
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } PFT4_cef;
extern PFT4_cef D_800E6510_cef[] asm("D_800E6510");
void func_800CEFC4(s32 x, s32 y, u32 *ot, s32 n, s32 col, s32 row) {
    PFT4_cef *p = &D_800E6510_cef[n + row];
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 16;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 16;
    p->x3 = x + 16;
    p->y3 = y + 16;
    p->u0 = col * 16 + row * 32;
    p->v0 = 0x50;
    p->u1 = col * 16 + 16 + row * 32;
    p->v1 = 0x50;
    p->u2 = col * 16 + row * 32;
    p->v2 = 0x60;
    p->u3 = col * 16 + 16 + row * 32;
    p->v3 = 0x60;
    p->tag = (p->tag & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

u8 *func_8003D8F4(s32, s32, s32);
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p);
void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p);
void func_800CF088(void) {
    u16 *buf = (u16 *)func_8003D8F4(0x200, 0, 2);
    s32 i;
    func_800D6C58(0x100, 0xFD, 0x100, 1, buf);
    for (i = 0; i < 0x100; i++) {
        if (buf[i] != 0) {
            buf[i] = 0xFFFF;
        }
    }
    func_800D6C94(0x100, 0xFE, 0x100, 1, buf);
    func_8003D504((s32)buf);
}

typedef struct { u8 p[0xE]; u16 clut; u8 q[0x28 - 0x10]; } S800E6510;
extern S800E6510 D_800E6510[];
u16 GetClut(s32, s32);
void func_800CF120(s32 arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_800E6510[i].clut = GetClut(arg0, arg1);
    }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; u8 rest[0x28 - 0x18]; } P_cf1;
extern P_cf1 D_800E6510_cf1[] asm("D_800E6510");
extern u8 D_800E3A04[];
extern u8 D_800E4188_cf1[] asm("D_800E4188");
extern u8 D_800E39B0_cf1[] asm("D_800E39B0");
extern u8 D_800E4178_cf1[] asm("D_800E4178");
extern s32 D_800E64EC_cf1 asm("D_800E64EC");
void func_800CF088(void);
void func_800CF188(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        D_800E3A04[i] = 0;
        D_800E4188_cf1[i] = 0;
        D_800E39B0_cf1[i] = 0;
        D_800E4178_cf1[i] = 0;
    }
    func_800CF088();
    for (i = 0; i < 4; i++) {
        func_80011574(&D_800E6510_cf1[i]);
        D_800E6510_cf1[i].r0 = 0x80;
        D_800E6510_cf1[i].g0 = 0x80;
        D_800E6510_cf1[i].b0 = 0x80;
        D_800E6510_cf1[i].clut = GetClut(0x100, 0xFD);
        D_800E6510_cf1[i].tpage = GetTPage(1, 0, 0x380, 0x50);
    }
    D_800E64EC_cf1 = 0;
}

typedef struct { u8 p[0x548]; u32 lo : 23; u32 b : 1; u32 hi : 8; } A800CF26C;
s32 func_800CF26C(void) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0) {
            r = 1;
            if (((A800CF26C *)D_800E4190[i])->b == 1) {
                return r;
            }
        }
    }
    if (r == 1) {
        return 0;
    }
    return -1;
}

typedef struct { u8 p[0x548]; u32 lo : 22; u32 b : 1; u32 hi : 9; } A800CF2E8;
s32 func_800CF2E8(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && ((A800CF2E8 *)D_800E4190[i])->b == 1) {
            return 1;
        }
    }
    return 0;
}

s32 func_800CF354(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0) {
            return 1;
        }
    }
    return 0;
}

typedef struct { u8 p[0x28]; s32 f28; s32 f2C; u8 q[0x498 - 0x30]; s32 f498; } O_cf3;
extern O_cf3 *D_800E4190_cf3[] asm("D_800E4190");
extern u8 D_800E3A04_cf3[] asm("D_800E3A04");
extern u8 D_800E4188_cf3[] asm("D_800E4188");
extern u8 D_800E39B0_cf3[] asm("D_800E39B0");
extern u8 D_800E4178_cf3[] asm("D_800E4178");
void func_800CF390(s32 i) {
    func_8003D504(D_800E4190_cf3[i]->f498);
    func_8003D504(D_800E4190_cf3[i]->f28);
    func_8003D504(D_800E4190_cf3[i]->f2C);
    func_8003D504((s32)D_800E4190_cf3[i]);
    D_800E3A04_cf3[i] = 0;
    D_800E4188_cf3[i] = 0;
    D_800E39B0_cf3[i] = 0;
    D_800E4178_cf3[i] = 0;
}

void func_800CF390(s32);
void func_800CF450(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_800E3A04[i] != 0) {
            func_800CF390(i);
        }
    }
}

void func_800CF4AC(u8 *arg0) {
    if (*(s16 *)(arg0 + 0x494) >= *(s16 *)(arg0 + 0x486)) {
        *(s16 *)(arg0 + 0x4B4) = 6;
        *(u32 *)(arg0 + 0x548) |= 0x8000;
    }
}

s32 func_800CF4DC(s32 arg0) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && *(s16 *)(D_800E4190[i] + 0x4C4) == arg0) {
            return i;
        }
    }
    return -1;
}

s32 func_800CF53C(s32 arg0) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && *(s16 *)(D_800E4190[i] + 0x4C4) == arg0) {
            return 0;
        }
    }
    return -1;
}

s32 func_800CF59C(s32 arg0) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && *(s16 *)(D_800E4190[i] + 0x4C4) == arg0) {
            return i;
        }
    }
    return -1;
}

void func_8004A18C(s32, s32, s32, s32);
void func_800CF5FC(s32 arg0) {
    func_8004A18C(arg0, 1, 0x80, 0x7F);
}

s32 func_800CF624(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] == 0) {
            return i;
        }
    }
    return -1;
}

void func_800CF664(s32 v, u8 *out) {
    s32 a, b, c, d;
    out[0] = 0;
    if (v < 0) {
        v = -v;
    }
    a = v / 10000;
    v -= a * 10000;
    b = v / 1000;
    v -= b * 1000;
    c = v / 100;
    v -= c * 100;
    d = v / 10;
    v -= d * 10;
    out[6] = 0;
    out[1] = a;
    out[2] = b;
    out[3] = c;
    out[4] = d;
    out[5] = v;
}

extern u8 *volatile D_8007E6B4_hF764 asm("D_8007E6B4");
extern u8 D_800E1D8C_hF764[] asm("D_800E1D8C");
extern u8 D_800719B0_hF764[][16] asm("D_800719B0");
/* Address of string n in text group k. */
u8 *func_800CF764(s32 k, s32 n) {
    u8 *p, *q;
    s32 base;
    if (k == 0 && n >= 0x200) {
        if (n < 0x400) {
            k = 4;
            n -= 0x200;
        } else {
            n -= 0x400;
            k = 5;
        }
    }
    if (k == 1) {
        if (n < 0x2C) {
            return D_800719B0_hF764[n];
        }
        n = 0x31;
    } else if (k >= 7) {
        if (k == 0x26) {
            n++;
        } else {
            n = D_800E1D8C_hF764[n] + 1;
        }
    }
    q = D_8007E6B4_hF764;
    base = (s32)D_8007E6B4_hF764; /* FAKE: the integer copy keeps the two loads apart */
    p = (u8 *)base;
    q += k * 4 + 4;
    p += *(s32 *)q;
    return p + *(u16 *)(n * 2 + p);
}

u8 *func_800CF764(s32, s32);
void func_800CF834(s32 arg0) {
    func_800CF764(5, arg0);
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_hF858;
typedef struct { u8 p[0x28]; Sp_hF858 *w28; u8 p1[0x3F0]; u8 b41C[0x60]; u8 p2[4]; s16 h480, h482; u8 p3[4]; s16 h488, h48A; u8 p4[4]; s16 h490; u16 h492; u8 p5[2]; s16 h496; u8 p6[4]; u8 *w49C; u8 p7[0x1C]; s16 h4BC, h4BE, h4C0; } Tx_hF858;
typedef struct { u8 p[0x10]; Tx_hF858 *w; } Tv_hF858;
typedef struct { s16 x, y, w, h; } Rc_hF858;
extern void func_800CF858_hF858(s32) asm("func_800CF858");
extern Tv_hF858 D_800E4190_hF858 asm("D_800E4190");
extern u8 D_80072580_hF858[] asm("D_80072580");
extern u16 *D_8007E6D0_hF858 asm("D_8007E6D0");
extern u8 D_800E64E8_hF858 asm("D_800E64E8");
extern void func_800D65C4_hF858(u8 *, u16 *, s32) asm("func_800D65C4");
extern void LoadImage_hF858(Rc_hF858 *, u8 *) asm("LoadImage");
extern void DrawSync_hF858(s32) asm("DrawSync");
extern u16 GetClut_hF858(s32, s32) asm("GetClut");
void func_800CF858_hF858(s32 a0) {
    Rc_hF858 r;
    s32 i, j, w, k;
    u32 c;
    u16 *src;

    for (i = 0; i < 16; i++) {
        w = 0;
        if ((D_800E4190_hF858.w->h492 & 3) == 0) {
            for (j = 0; j < 0x60; j++) {
                D_800E4190_hF858.w->b41C[j] = 0;
            }
        }
        if (*D_800E4190_hF858.w->w49C < 0x20) {
            src = D_8007E6D0_hF858;
        } else {
            src = (u16 *)D_800E4190_hF858.w->w49C;
            c = *(u8 *)src;
            w = D_80072580_hF858[(u8)(c - 0x20)];
            if (c < 0xF8) {
                D_800E4190_hF858.w->w49C = (u8 *)src + 1;
                src = D_8007E6D0_hF858 + (c - 0x20) * 11;
            } else {
                k = ((u8 *)src)[1] - 0x20;
                D_800E4190_hF858.w->w49C = (u8 *)src + 2;
                src = D_8007E6D0_hF858 + (((c - 0xF7) << 8) + k) * 11;
            }
        }
        func_800D65C4_hF858(D_800E4190_hF858.w->b41C, src, D_800E4190_hF858.w->h492 & 3);
        r.x = D_800E4190_hF858.w->h488;
        r.y = D_800E4190_hF858.w->h48A;
        r.w = 4;
        r.h = 0xC;
        LoadImage_hF858(&r, D_800E4190_hF858.w->b41C);
        if ((D_800E4190_hF858.w->h492 & 3) == 3) {
            DrawSync_hF858(0);
        }
        D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].u = D_800E4190_hF858.w->h488 * 4;
        D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].v = D_800E4190_hF858.w->h48A;
        D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].clut = GetClut_hF858((D_800E4190_hF858.w->h492 & 3) << 4 | 0x380, 0xF8);
        D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].x = D_800E4190_hF858.w->h480;
        D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].y = D_800E4190_hF858.w->h482;
        D_800E4190_hF858.w->h480 += w;
        D_800E4190_hF858.w->h492++;
        if ((D_800E4190_hF858.w->h492 & 3) == 0) {
            D_800E4190_hF858.w->h488 += 3;
        }
        if (D_800E4190_hF858.w->h496 + 0x3B < D_800E4190_hF858.w->h488) {
            D_800E4190_hF858.w->h488 = D_800E4190_hF858.w->h496;
            D_800E4190_hF858.w->h48A += 0xC;
        }
        if ((a0 == 0 || a0 == 0x3E || a0 == 0x3C) && D_800E64E8_hF858 == 0) {
            D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].r = 0x40;
            D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].g = 0x40;
            D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].b = 0x40;
        } else {
            D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].r = D_800E4190_hF858.w->h4BC;
            D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].g = D_800E4190_hF858.w->h4BE;
            D_800E4190_hF858.w->w28[D_800E4190_hF858.w->h490].b = D_800E4190_hF858.w->h4C0;
        }
        D_800E4190_hF858.w->h490++;
    }
}

s32 func_800CFCE8(s32 arg0) {
    if (arg0 == 0xFF) {
        return 0;
    }
    return arg0 + 1;
}

typedef struct { u8 p[0x2710]; u32 f[1]; } S8006EBC8d;
extern S8006EBC8d D_8006EBC8_d asm("D_8006EBC8");
s32 func_800CFD04(s32 arg0) {
    if (!(D_8006EBC8_d.f[arg0 >> 5] & (1 << (arg0 & 0x1F)))) {
        return 0;
    }
    return arg0 + 1;
}

typedef struct { u8 p[0x2710]; u32 f[1]; } S8006EBC8_2710;
extern S8006EBC8_2710 D_8006EBC8_2710 asm("D_8006EBC8");
void func_800CFD44(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        arg0--;
        D_8006EBC8_2710.f[arg0 >> 5] &= ~(1 << (arg0 & 0x1F));
    } else {
        arg0--;
        D_8006EBC8_2710.f[arg0 >> 5] |= 1 << (arg0 & 0x1F);
    }
}

s32 func_800CFDB8(s32 arg0, u8 *arg1) {
    s32 i;
    for (i = 0; i < 0x40; i++) {
        if (arg1[i] == arg0) {
            return 1;
        }
    }
    return 0;
}

typedef struct { u8 p0[0x47C]; u16 h47C; u8 p1[2]; u16 h480; u16 h482; u8 p2[0x49C - 0x484]; s32 f49C; } W_cfd;
typedef struct { u8 p[0x10]; W_cfd *w; } V_cfd;
typedef struct { u8 p[0x2710]; u32 bits[2]; } P_cfd;
extern u8 D_800E64A8_cfd[] asm("D_800E64A8");
extern P_cfd D_8006EBC8_cfd asm("D_8006EBC8");
extern u8 D_800E1CD0_cfd[] asm("D_800E1CD0");
extern V_cfd D_800E4190_cfd asm("D_800E4190");
s32 func_800CF834_cfd(s32) asm("func_800CF834");
void func_800CFDEC(void) {
    u8 buf[64];
    s32 i;
    s32 j;
    for (i = 0; i < 64; i++) {
        buf[i] = 0xFF;
        D_800E64A8_cfd[i] = 0xFF;
    }
    i = j = 0;
    for (; j < 64; j++) {
        if (D_8006EBC8_cfd.bits[j >> 5] & (1 << (j & 0x1F))) {
            buf[i++] = j;
        }
    }
    j = 0;
    for (i = 0; i < 64; i++) {
        if (func_800CFDB8(D_800E1CD0_cfd[i], buf) == 1) {
            D_800E64A8_cfd[j++] = D_800E1CD0_cfd[i];
        }
    }
    for (j = 0; j < 32; j++) {
        D_800E4190_cfd.w->h480 += 0x14;
        D_800E4190_cfd.w->f49C = func_800CF834_cfd(func_800CFCE8(D_800E64A8_cfd[j * 2]));
        func_800CF858(D_800E64A8_cfd[j * 2]);
        D_800E4190_cfd.w->h480 = 0xB2;
        D_800E4190_cfd.w->f49C = func_800CF834_cfd(func_800CFCE8(D_800E64A8_cfd[j * 2 + 1]));
        func_800CF858(D_800E64A8_cfd[j * 2 + 1]);
        D_800E4190_cfd.w->h480 = D_800E4190_cfd.w->h47C;
        D_800E4190_cfd.w->h482 += 0xD;
    }
    DrawSync(0);
}

typedef struct { s16 vx, vy, vz, pad; } Sv_hFFE0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hFFE0;
typedef struct { u32 tag, c[2]; } Dm_hFFE0;
typedef struct { unsigned addr : 24; unsigned len : 8; } Tg_hFFE0;
typedef struct { s16 x, y, w, h; } Rc_hFFE0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp_hFFE0;
typedef struct { Sp_hFFE0 s[224]; } Pg_hFFE0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_hFFE0;
typedef struct { Sv_hFFE0 v[4]; Dm_hFFE0 dm; Ft_hFFE0 ft; u8 p[8]; } Rk_hFFE0;
typedef struct { Dm_hFFE0 dm0, dm1; u8 p18[0x10]; Sp_hFFE0 (*w28)[32]; u8 p2C[4]; Rc_hFFE0 r30[2], r40[2]; Rk_hFFE0 k[10]; u8 p3E8[0x94]; s16 h47C, h47E; u8 p480[6]; s16 h486; u8 p488[4]; s16 h48C; u8 p48E[0x3A]; s32 w4C8, w4CC, w4D0; union { s32 w; s16 h[2]; } x4D4, x4D8; } Wk_hFFE0;
typedef struct { u8 p[0x10]; Wk_hFFE0 *w10; } Wn_hFFE0;
extern Wn_hFFE0 D_800E4190_hFFE0 asm("D_800E4190");
extern u8 *D_1F800014_hFFE0 asm("D_1F800014");
extern s16 D_1F800010_hFFE0 asm("D_1F800010");
extern u8 D_800E64A8_hFFE0[] asm("D_800E64A8");
extern s16 D_800E65B6_hFFE0 asm("D_800E65B4+2");
extern u8 D_800E64E8_hFFE0 asm("D_800E64E8");
extern u8 D_800E3A08_hFFE0 asm("D_800E3A08");
extern u8 D_800E4910_hFFE0 asm("D_800E4910");
extern u8 D_800E579B_hFFE0 asm("D_800E579B");
extern u16 D_800E5620_hFFE0 asm("D_800E5620");
extern u16 D_800E5758_hFFE0 asm("D_800E5758");
extern s16 D_800E65B8_hFFE0 asm("D_800E65B8");
extern s16 D_800E64F0_hFFE0 asm("D_800E64F0");
extern s16 D_800E65B4_hFFE0 asm("D_800E65B4");
extern s16 D_800E64F2_hFFE0 asm("D_800E64F2");
extern s16 D_800E64F4_hFFE0 asm("D_800E64F4");
extern s16 D_800E650C_hFFE0 asm("D_800E650C");
extern s16 D_800E61F2_hFFE0 asm("D_800E61F2");
extern s16 D_8006B230_hFFE0 asm("D_8006B230");
extern s32 D_800E64EC_hFFE0 asm("D_800E64EC");
extern s32 D_8006B3E4_hFFE0 asm("D_8006B3E4");
extern s32 D_8006B3E8_hFFE0 asm("D_8006B3E8");
extern s32 D_800E65B0_hFFE0 asm("D_800E65B0");
extern s32 D_8007E7A4_hFFE0 asm("D_8007E7A4");
extern s32 func_800B5B34_hFFE0(s32) asm("func_800B5B34");
extern s32 func_8003D8F4_hFFE0(s32, s32, s32) asm("func_8003D8F4");
extern void func_800D6C58_hFFE0(s32, s32, s32, s32, s32) asm("func_800D6C58");
extern void func_800D6C94_hFFE0(s32, s32, s32, s32, s32) asm("func_800D6C94");
extern void func_800CFDEC_hFFE0(void) asm("func_800CFDEC");
extern void func_800B5B98_hFFE0(s32, s32) asm("func_800B5B98");
extern void func_800CF5FC_hFFE0(s32) asm("func_800CF5FC");
extern void DrawSync_hFFE0(s32) asm("DrawSync");
extern void VSync_hFFE0(s32) asm("VSync");
extern void func_8003D504_hFFE0(s32) asm("func_8003D504");
extern void func_800CF390_hFFE0(s32) asm("func_800CF390");
extern void func_800A7164_hFFE0(void) asm("func_800A7164");
extern void func_800267A4_hFFE0(s32) asm("func_800267A4");
extern void func_800CEFC4_hFFE0(s32, s32, u32 *, s32, s32, s32) asm("func_800CEFC4");
extern void SetDrawArea_hFFE0(void *, Rc_hFFE0 *) asm("SetDrawArea");
extern void func_800B0FD4_hFFE0(Sv_hFFE0 *) asm("func_800B0FD4");
extern void RotMatrix_gte_hFFE0(Sv_hFFE0 *, Mt_hFFE0 *) asm("RotMatrix_gte");
extern void SetRotMatrix_hFFE0(Mt_hFFE0 *) asm("SetRotMatrix");
extern void SetTransMatrix_hFFE0(Mt_hFFE0 *) asm("SetTransMatrix");
extern void RotTransPers4_hFFE0(Sv_hFFE0 *, Sv_hFFE0 *, Sv_hFFE0 *, Sv_hFFE0 *, s16 *, s16 *, s16 *, s16 *, s32 *, s32 *) asm("RotTransPers4");
extern u16 GetTPage_hFFE0(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_hFFE0(s32, s32) asm("GetClut");
extern void func_8001B7D4_hFFE0(s32, u8 *, u8 *, u8 *) asm("func_8001B7D4");
/* Scrolling two-column list screen: input, cursor and scroll state, then the list, cursor and frame primitives. */
void func_800CFFE0(u32 *ot, s32 buf) {
    s32 unused[4]; /* FAKE: unused stack slot */
    Mt_hFFE0 m;
    Sv_hFFE0 rot;
    s32 unused2[2]; /* FAKE: unused stack slot */
    s32 pz, flag;
    s32 i, n;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 *p, *c;
    u8 *sp2;

    if (func_800B5B34_hFFE0(0x46) == 1 && func_800B5B34_hFFE0(0x3C) == 1) {
        D_800E64E8_hFFE0 = 1;
    } else {
        D_800E64E8_hFFE0 = 0;
    }
    D_800E64EC_hFFE0++;
    if (D_800E64EC_hFFE0 >= 32) {
        D_800E64EC_hFFE0 = 0;
    }
    if (D_800E3A08_hFFE0 == 0) {
        return;
    }
    if (D_800E4910_hFFE0 == 0) {
        D_8006B3E4_hFFE0 = 20;
        D_8006B3E8_hFFE0 = 3;
        D_800E65B8_hFFE0 = 0;
        D_800E64F0_hFFE0 = 0;
        D_800E65B6_hFFE0 = 0;
        D_800E65B4_hFFE0 = 0;
        D_800E64F2_hFFE0 = 0;
        D_800E65B0_hFFE0 = func_8003D8F4_hFFE0(0x28000, 0, 2);
        func_800D6C58_hFFE0(((buf + 1) & 1) * 320, 0, 320, 224, D_800E65B0_hFFE0);
        func_800D6C94_hFFE0((buf & 1) * 320, 0, 320, 224, D_800E65B0_hFFE0);
        D_800E4910_hFFE0 = 1;
        func_800CFDEC_hFFE0();
        D_800E64F4_hFFE0 = 0x68;
        D_800E650C_hFFE0 = 0x13;
    }
    D_1F800010_hFFE0 = 1;
    for (i = 0; i < D_1F800010_hFFE0; i++) {
        Wn_hFFE0 *w = &D_800E4190_hFFE0;
        u8 *tbl = D_800E64A8_hFFE0;

        if (w->w10->w4C8 != 0x1000) {
            w->w10->w4C8 += 0x100;
            w->w10->x4D4.w += w->w10->w4CC;
            w->w10->x4D8.w += w->w10->w4D0;
        } else if (D_800E5620_hFFE0 & 0xE0) {
            if (D_800E5620_hFFE0 & 0x20) {
                c = &tbl[D_800E65B4_hFFE0 + D_800E65B6_hFFE0 * 2 + D_800E64F0_hFFE0 * 2];
                if (*c != 0xFF) {
                    D_800E579B_hFFE0 = 1;
                    func_800B5B98_hFFE0(0x2A, *c + 0x401);
                    if ((func_800B5B34_hFFE0(0x2A) != 0x401 && func_800B5B34_hFFE0(0x2A) != 0x43F && func_800B5B34_hFFE0(0x2A) != 0x43D) || D_800E64E8_hFFE0 == 1) {
                        func_800CF5FC_hFFE0(8);
                        goto done;
                    }
                }
                func_800CF5FC_hFFE0(24);
            } else {
                func_800CF5FC_hFFE0(6);
done:
                D_800E4910_hFFE0 = 0;
                DrawSync_hFFE0(0);
                func_8003D504_hFFE0(D_800E65B0_hFFE0);
                func_800CF390_hFFE0(4);
                func_800A7164_hFFE0();
                D_800E61F2_hFFE0 = 8;
                D_1F800010_hFFE0 = -1;
                D_8006B3E4_hFFE0 = 20;
                D_8006B3E8_hFFE0 = 0;
                return;
            }
        }
    }
    func_800267A4_hFFE0(0x80);
    if (D_800E64F4_hFFE0 > 0) {
        D_800E64F4_hFFE0 -= D_800E650C_hFFE0;
        if (D_800E650C_hFFE0 >= 2) {
            D_800E650C_hFFE0 -= 2;
        }
    } else {
        func_800CEFC4_hFFE0(D_800E4190_hFFE0.w10->h47C + D_800E65B4_hFFE0 * 120, D_800E4190_hFFE0.w10->h47E + D_800E65B6_hFFE0 * 13 - 2, ot, buf, D_800E64EC_hFFE0 >> 3, 0);
    }
    D_8006B3E8_hFFE0 = 3;
    for (i = 0; i < 2; i++) {
        switch (D_800E64F2_hFFE0) {
        case 0:
            if ((D_800E5758_hFFE0 & 0x8000) && i == 0) {
                if (D_800E65B4_hFFE0 != 0) {
                    func_800CF5FC_hFFE0(1);
                    D_800E65B4_hFFE0--;
                } else if (D_800E64F0_hFFE0 != 0) {
                    func_800CF5FC_hFFE0(1);
                    D_800E65B4_hFFE0 = 1;
                    goto up;
                } else if (D_800E65B6_hFFE0 != 0) {
                    func_800CF5FC_hFFE0(1);
                    D_800E65B4_hFFE0 = 1;
                    D_800E65B6_hFFE0--;
                }
            }
            if ((D_800E5758_hFFE0 & 0x2000) && i == 0) {
                if (D_800E65B4_hFFE0 != 1) {
                    func_800CF5FC_hFFE0(1);
                    D_800E65B4_hFFE0++;
                } else if (D_800E64F0_hFFE0 != 26) {
                    func_800CF5FC_hFFE0(1);
                    D_800E65B4_hFFE0 = 0;
                    goto down;
                } else if (D_800E65B6_hFFE0 != 5) {
                    func_800CF5FC_hFFE0(1);
                    D_800E65B4_hFFE0 = 0;
                    D_800E65B6_hFFE0++;
                }
            }
            if (D_800E5758_hFFE0 & 0x4000) {
down:
                if (D_800E65B6_hFFE0 == 5) {
                    if (D_800E64F0_hFFE0 < 26) {
                        func_800CF5FC_hFFE0(1);
                        D_800E64F2_hFFE0 = 1;
                        goto scroll;
                    }
                } else {
                    D_800E5758_hFFE0 = 0;
                    func_800CF5FC_hFFE0(1);
                    if (i == 0) {
                        D_800E65B6_hFFE0++;
                    }
                }
            }
            if (D_800E5758_hFFE0 & 0x1000) {
up:
                if (D_800E65B6_hFFE0 == 0) {
                    if (D_800E64F0_hFFE0 != 0) {
                        func_800CF5FC_hFFE0(1);
                        D_800E64F0_hFFE0--;
                        D_800E65B8_hFFE0 = 12;
                        D_800E64F2_hFFE0 = 2;
                        goto back;
                    }
                } else {
                    D_800E5758_hFFE0 = 0;
                    func_800CF5FC_hFFE0(1);
                    if (i == 0) {
                        D_800E65B6_hFFE0--;
                    }
                }
            }
            break;
        case 1:
scroll:
            D_800E65B8_hFFE0++;
            if (D_800E65B8_hFFE0 >= 13) {
                D_800E65B8_hFFE0 = 0;
                D_800E64F2_hFFE0 = 0;
                D_800E64F0_hFFE0++;
            } else {
                D_8006B3E8_hFFE0 = 0;
            }
            break;
        case 2:
back:
            if (D_800E65B8_hFFE0 <= 0) {
                D_800E65B8_hFFE0 = 0;
                D_800E64F2_hFFE0 = 0;
            } else {
                D_8006B3E8_hFFE0 = 0;
            }
            D_800E65B8_hFFE0--;
            break;
        }
    }
    p = D_1F800014_hFFE0;
    D_1F800014_hFFE0 = p + 0xC;
    SetDrawArea_hFFE0(p, &D_800E4190_hFFE0.w10->r40[buf]);
    ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
    ((Tg_hFFE0 *)ot)->addr = (u32)p;
    p = D_1F800014_hFFE0;
    sp2 = p + 0x1180;
    D_1F800014_hFFE0 = p + 0x2300;
    *(Pg_hFFE0 *)p = *(Pg_hFFE0 *)D_800E4190_hFFE0.w10->w28[D_800E64F0_hFFE0];
    *(Pg_hFFE0 *)sp2 = *(Pg_hFFE0 *)D_800E4190_hFFE0.w10->w28[D_800E64F0_hFFE0];
    n = 192;
    if (D_800E64F4_hFFE0 == 0) {
        n = 224;
    }
    for (i = 0; i < n; i++, p += 20) {
        ((Sp_hFFE0 *)p)->y0 -= (D_800E64F0_hFFE0 * 13 + D_800E65B8_hFFE0 - D_800E64F4_hFFE0);
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
    }
    p = D_1F800014_hFFE0;
    D_1F800014_hFFE0 = p + 0xC;
    *(Dm_hFFE0 *)p = D_800E4190_hFFE0.w10->dm0;
    ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
    ((Tg_hFFE0 *)ot)->addr = (u32)p;
    for (i = 0; i < n; i++, sp2 += 20) {
        ((Sp_hFFE0 *)sp2)->x0++;
        ((Sp_hFFE0 *)sp2)->y0++;
        ((Sp_hFFE0 *)sp2)->y0 -= (D_800E64F0_hFFE0 * 13 + D_800E65B8_hFFE0 - D_800E64F4_hFFE0);
        ((Sp_hFFE0 *)sp2)->r0 = 0;
        ((Sp_hFFE0 *)sp2)->g0 = 0;
        ((Sp_hFFE0 *)sp2)->b0 = 0;
        ((Tg_hFFE0 *)sp2)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)sp2;
    }
    p = D_1F800014_hFFE0;
    D_1F800014_hFFE0 = p + 0xC;
    *(Dm_hFFE0 *)p = D_800E4190_hFFE0.w10->dm1;
    ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
    ((Tg_hFFE0 *)ot)->addr = (u32)p;
    p = D_1F800014_hFFE0;
    D_1F800014_hFFE0 = p + 0xC;
    if (D_800E64F4_hFFE0 == 0) {
        SetDrawArea_hFFE0(p, &D_800E4190_hFFE0.w10->r30[buf]);
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
    }
    func_800B0FD4_hFFE0(&rot);
    RotMatrix_gte_hFFE0(&rot, &m);
    m.t[0] = D_800E4190_hFFE0.w10->h47C + (dx = D_800E4190_hFFE0.w10->h48C / 2 - 160) + D_800E4190_hFFE0.w10->x4D4.h[1];
    m.t[1] = D_800E4190_hFFE0.w10->h47E + (dy = D_800E4190_hFFE0.w10->h486 * 13 / 2 - 120) + D_800E4190_hFFE0.w10->x4D8.h[1];
    m.t[2] = 128;
    SetRotMatrix_hFFE0(&m);
    SetTransMatrix_hFFE0(&m);
    for (i = 0; i < 10; i++) {
        (D_800E4190_hFFE0.w10->k + i)->ft.r0 = 0x80;
        (D_800E4190_hFFE0.w10->k + i)->ft.g0 = 0x80;
        (D_800E4190_hFFE0.w10->k + i)->ft.b0 = 0x80;
    }
    for (i = 0; i < 8; i++) {
        RotTransPers4_hFFE0(&D_800E4190_hFFE0.w10->k[i].v[0], &D_800E4190_hFFE0.w10->k[i].v[1], &D_800E4190_hFFE0.w10->k[i].v[2], &D_800E4190_hFFE0.w10->k[i].v[3], &D_800E4190_hFFE0.w10->k[i].ft.x0, &D_800E4190_hFFE0.w10->k[i].ft.x1, &D_800E4190_hFFE0.w10->k[i].ft.x2, &D_800E4190_hFFE0.w10->k[i].ft.x3, &pz, &flag);
        D_800E4190_hFFE0.w10->k[i].ft.y0 += D_800E64F4_hFFE0;
        D_800E4190_hFFE0.w10->k[i].ft.y1 += D_800E64F4_hFFE0;
        D_800E4190_hFFE0.w10->k[i].ft.y2 += D_800E64F4_hFFE0;
        D_800E4190_hFFE0.w10->k[i].ft.y3 += D_800E64F4_hFFE0;
        p = D_1F800014_hFFE0;
        D_1F800014_hFFE0 = p + 0x28;
        *(Ft_hFFE0 *)p = (D_800E4190_hFFE0.w10->k + i)->ft;
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
        p = D_1F800014_hFFE0;
        D_1F800014_hFFE0 = p + 0x28;
        *(Ft_hFFE0 *)p = (D_800E4190_hFFE0.w10->k + i)->ft;
        ((Ft_hFFE0 *)p)->tpage = GetTPage_hFFE0(1, 2, 0x380, 0);
        ((Ft_hFFE0 *)p)->clut = GetClut_hFFE0(0x100, 0xFE);
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
        p = D_1F800014_hFFE0;
        D_1F800014_hFFE0 = p + 0xC;
        *(Dm_hFFE0 *)p = (D_800E4190_hFFE0.w10->k + i)->dm;
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
    }
    for (i = 8; i < 10; i++) {
        RotTransPers4_hFFE0(&D_800E4190_hFFE0.w10->k[i].v[0], &D_800E4190_hFFE0.w10->k[i].v[1], &D_800E4190_hFFE0.w10->k[i].v[2], &D_800E4190_hFFE0.w10->k[i].v[3], &D_800E4190_hFFE0.w10->k[i].ft.x0, &D_800E4190_hFFE0.w10->k[i].ft.x1, &D_800E4190_hFFE0.w10->k[i].ft.x2, &D_800E4190_hFFE0.w10->k[i].ft.x3, &pz, &flag);
        D_800E4190_hFFE0.w10->k[i].ft.y0 += D_800E64F4_hFFE0;
        D_800E4190_hFFE0.w10->k[i].ft.y1 += D_800E64F4_hFFE0;
        D_800E4190_hFFE0.w10->k[i].ft.y2 += D_800E64F4_hFFE0;
        D_800E4190_hFFE0.w10->k[i].ft.y3 += D_800E64F4_hFFE0;
        p = D_1F800014_hFFE0;
        D_1F800014_hFFE0 = p + 0x28;
        *(Ft_hFFE0 *)p = (D_800E4190_hFFE0.w10->k + i)->ft;
        func_8001B7D4_hFFE0(D_8007E7A4_hFFE0, &((Ft_hFFE0 *)p)->r0, &((Ft_hFFE0 *)p)->g0, &((Ft_hFFE0 *)p)->b0);
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
        p = D_1F800014_hFFE0;
        D_1F800014_hFFE0 = p + 0x28;
        *(Ft_hFFE0 *)p = (D_800E4190_hFFE0.w10->k + i)->ft;
        ((Ft_hFFE0 *)p)->tpage = GetTPage_hFFE0(1, 2, 0x380, 0);
        ((Ft_hFFE0 *)p)->clut = GetClut_hFFE0(0x100, 0xFE);
        func_8001B7D4_hFFE0(D_8007E7A4_hFFE0, &((Ft_hFFE0 *)p)->r0, &((Ft_hFFE0 *)p)->g0, &((Ft_hFFE0 *)p)->b0);
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
        p = D_1F800014_hFFE0;
        D_1F800014_hFFE0 = p + 0xC;
        *(Dm_hFFE0 *)p = (D_800E4190_hFFE0.w10->k + i)->dm;
        ((Tg_hFFE0 *)p)->addr = ((Tg_hFFE0 *)ot)->addr;
        ((Tg_hFFE0 *)ot)->addr = (u32)p;
    }
    DrawSync_hFFE0(0);
    VSync_hFFE0(0);
    func_800D6C94_hFFE0((buf & 1) * 320, 0, 320, 224, D_800E65B0_hFFE0);
    func_800267A4_hFFE0(D_8006B230_hFFE0);
}

void func_800D1164(u8 *p, s32 x, s32 y, s32 w, s32 h) {
    s32 dx = *(s16 *)(p + 0x20) - *(s16 *)(p + 8);
    s32 dy = *(s16 *)(p + 0x22) - *(s16 *)(p + 0xA);
    if (dx < 0) {
        x--;
        if (x < 0) {
            x = 0;
            w--;
        }
    }
    if (dy < 0) {
        y--;
        if (y < 0) {
            y = 0;
            h--;
        }
    }
    if (x + w >= 0x100) {
        w--;
    }
    if (x + h >= 0x100) {
        h--;
    }
    p[0xC] = x;
    p[0xD] = y;
    p[0x14] = x + w;
    p[0x15] = y;
    p[0x1C] = x;
    p[0x1D] = y + h;
    p[0x24] = x + w;
    p[0x25] = y + h;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_h1208;
typedef struct { s32 vx, vy, vz; } Vc_h1208;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1208;
typedef struct { u32 tag, c[2]; } Dm_h1208;
typedef struct { unsigned addr : 24; unsigned len : 8; } Tg_h1208;
typedef struct { s16 x, y, w, h; } Rc_h1208;
typedef struct { u8 c[16]; } Nm_h1208;
typedef struct { u16 u, v; s32 clut; } Dg_h1208;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp_h1208;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_h1208;
typedef struct { Sv_h1208 v[4]; Dm_h1208 dm; Ft_h1208 ft; u8 p[8]; } Rk_h1208;
typedef struct {
    Dm_h1208 dm0, dm1; u8 p18[0x10]; Sp_h1208 *w28; u16 *w2C; Rc_h1208 r30[2], r40[2]; Rk_h1208 k[10]; Ft_h1208 ft3E8; Dm_h1208 dm410; u8 b41C[0x60];
    s16 h47C, h47E, h480, h482; u8 p484[2]; s16 h486, h488, h48A, h48C; u8 p48E[2]; s16 h490; u16 h492; s16 h494, h496, *w498;
    u8 *w49C, *w4A0, *w4A4, *w4A8, *w4AC, *w4B0; s16 h4B4, h4B6, h4B8, h4BA, h4BC, h4BE, h4C0, h4C2, h4C4, h4C6;
    s32 w4C8, w4CC, w4D0; union { s32 w; s16 h[2]; } x4D4, x4D8; u8 b4DC[8]; s16 h4E4, h4E6, h4E8, h4EA; Dg_h1208 x4EC[10];
    s16 h53C, h53E, h540; u8 p542[2]; u8 b544, b545, b546, b547;
    union { u32 w; struct { unsigned b0 : 1; signed sel : 9; unsigned nest : 2; unsigned b12 : 1, b13 : 1, b14 : 1, b15 : 1, b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1; } b; } x548;
} Wk_h1208;
typedef struct {
    Sv_h1208 rot; Vc_h1208 sc; u8 p14[4]; Mt_h1208 m; s32 w38, w3C, w40; Rc_h1208 r44; s32 w4C; u8 *p50, *p54; s32 w58, w5C; Sv_h1208 v60[4];
    s32 w80, w84; u16 *w88; u8 *w8C; s32 w90, w94; s16 h98, h9A; u8 b9C[8];
} Sw_h1208;
typedef struct { u8 p[0x6CC]; unsigned l : 2; unsigned b2 : 1; unsigned m : 13; unsigned b16 : 1; } Fs_h1208;
typedef struct { u8 p[0x2D]; u8 b2D; u8 q[0x9E]; } Ch_h1208;
typedef struct { u8 p[0xFE]; s16 hFE; u8 q[0x16C]; u8 b26C; u8 r[0xB]; } Ob_h1208;
extern Wk_h1208 *D_800E4190_h1208[] asm("D_800E4190");
extern u8 D_800E3A04_h1208[] asm("D_800E3A04");
extern u8 D_800E39B0_h1208[] asm("D_800E39B0");
extern u8 D_800E4178_h1208[] asm("D_800E4178");
extern u8 D_800E4188_h1208[] asm("D_800E4188");
extern u8 D_800E64F8_h1208[] asm("D_800E64F8");
extern Fs_h1208 D_800E3A50_h1208 asm("D_800E3A50");
extern Ch_h1208 D_8006EBC8_h1208[] asm("D_8006EBC8");
extern Ob_h1208 *D_800E257C_h1208 asm("D_800E257C");
extern s32 D_800E64EC_h1208 asm("D_800E64EC");
extern s32 D_800E1D6C_h1208[] asm("D_800E1D6C");
extern u8 D_800E1D50_h1208[][3] asm("D_800E1D50");
extern s32 D_8007E6C0_h1208[] asm("D_8007E6C0");
extern u16 *D_8007E6D0_h1208 asm("D_8007E6D0");
extern u8 D_80072580_h1208[] asm("D_80072580");
extern s32 D_8007E7A4_h1208 asm("D_8007E7A4");
extern u16 D_800E5758_h1208 asm("D_800E5758");
extern u16 D_800E5620_h1208 asm("D_800E5620");
extern s16 D_8006B230_h1208 asm("D_8006B230");
extern s16 D_1F800010_h1208 asm("D_1F800010");
extern u8 *D_1F800014_h1208 asm("D_1F800014");
extern u8 *D_1F80000C_h1208 asm("D_1F80000C");
extern void *memcpy_h1208(void *, void *, s32) asm("memcpy");
extern void func_800267A4_h1208(s32) asm("func_800267A4");
extern s32 func_800B5B34_h1208(s32) asm("func_800B5B34");
extern void func_800B5B98_h1208(s32, s32) asm("func_800B5B98");
extern s32 func_80022238_h1208(s32, s32) asm("func_80022238");
extern void func_800CF390_h1208(s32) asm("func_800CF390");
extern void func_800CF4AC_h1208(Wk_h1208 *) asm("func_800CF4AC");
extern u8 *func_800CF764_h1208(s32, s32) asm("func_800CF764");
extern u8 *func_800CEE8C_h1208(s32, s16) asm("func_800CEE8C");
extern void func_800CF664_h1208(s32, u8 *) asm("func_800CF664");
extern void func_800CEFC4_h1208(s32, s32, u32 *, s32, s32, s32) asm("func_800CEFC4");
extern s32 func_800D5CF0_h1208(u8 *, s32) asm("func_800D5CF0");
extern s32 func_800D5D3C_h1208(s32) asm("func_800D5D3C");
extern void func_800D65C4_h1208(u8 *, u16 *, s32) asm("func_800D65C4");
extern void func_800D1164_h1208(Ft_h1208 *, s32, s32, s32, s32) asm("func_800D1164");
extern void LoadImage_h1208(Rc_h1208 *, u8 *) asm("LoadImage");
extern void DrawSync_h1208(s32) asm("DrawSync");
extern void SetDrawArea_h1208(void *, Rc_h1208 *) asm("SetDrawArea");
extern void func_800B0FD4_h1208(Sv_h1208 *) asm("func_800B0FD4");
extern void RotMatrix_gte_h1208(Sv_h1208 *, Mt_h1208 *) asm("RotMatrix_gte");
extern void ScaleMatrix_h1208(Mt_h1208 *, Vc_h1208 *) asm("ScaleMatrix");
extern void SetRotMatrix_h1208(Mt_h1208 *) asm("SetRotMatrix");
extern void SetTransMatrix_h1208(Mt_h1208 *) asm("SetTransMatrix");
extern void RotTransPers4_h1208(Sv_h1208 *, Sv_h1208 *, Sv_h1208 *, Sv_h1208 *, s16 *, s16 *, s16 *, s16 *, s32 *, s32 *) asm("RotTransPers4");
extern u16 GetTPage_h1208(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h1208(s32, s32) asm("GetClut");
extern void func_8001B7D4_h1208(s32, u8 *, u8 *, u8 *) asm("func_8001B7D4");
/* Draw and run the field text windows: input, control codes, glyph upload, then the text and frame primitives. */
void func_800D1208(u32 *ot, s32 buf) {
    Sw_h1208 *s = (Sw_h1208 *)0x1F800100;
    s32 i, j, num;
    s32 n, k, id, off;
    s32 ch;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 c;

    s->w3C = s->w40 = 0;
    D_800E3A50_h1208.b2 = 0;
    func_800267A4_h1208(0x80);
    for (i = 0; i < D_1F800010_h1208; i++) {
        D_800E64EC_h1208++;
        if (D_800E64EC_h1208 >= 32) {
            D_800E64EC_h1208 = 0;
        }
    }
    num = D_1F800010_h1208;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            s->w84 = 0;
            if (D_800E3A04_h1208[i] == 0 || D_800E4190_h1208[i]->h4C2 != j) {
                continue;
            }
            if (!D_800E4190_h1208[i]->x548.b.b13 && D_800E4190_h1208[i]->h4C2 == 0) {
                D_800E3A50_h1208.b2 = 1;
            }
            if (D_800E4190_h1208[i]->x548.b.b20 == 1 && D_800E4190_h1208[i]->h4C2 == 0) {
                D_800E3A50_h1208.b2 = 1;
            }
            if (D_800E4190_h1208[i]->w4C8 == 0x1000) {
                if (D_800E4190_h1208[i]->x548.b.b20 == 1 && D_800E4190_h1208[i]->h4C2 == 0) {
                    if (D_800E5758_h1208 & 0x1000) {
                        if (D_800E4190_h1208[i]->b4DC[D_800E4190_h1208[i]->b544] < 9) {
                            D_800E4190_h1208[i]->b4DC[D_800E4190_h1208[i]->b544]++;
                        } else {
                            D_800E4190_h1208[i]->b4DC[D_800E4190_h1208[i]->b544] = 0;
                        }
                    }
                    if (D_800E5758_h1208 & 0x4000) {
                        if (D_800E4190_h1208[i]->b4DC[D_800E4190_h1208[i]->b544] == 0) {
                            D_800E4190_h1208[i]->b4DC[D_800E4190_h1208[i]->b544] = 9;
                        } else {
                            D_800E4190_h1208[i]->b4DC[D_800E4190_h1208[i]->b544]--;
                        }
                    }
                    if (D_800E5758_h1208 & 0x8000) {
                        if (D_800E4190_h1208[i]->b544 == 0) {
                            D_800E4190_h1208[i]->b544 = D_800E4190_h1208[i]->h4E6 - 1;
                        } else {
                            D_800E4190_h1208[i]->b544--;
                        }
                    }
                    if (D_800E5758_h1208 & 0x2000) {
                        if (D_800E4190_h1208[i]->b544 < D_800E4190_h1208[i]->h4E6 - 1) {
                            D_800E4190_h1208[i]->b544++;
                        } else {
                            D_800E4190_h1208[i]->b544 = 0;
                        }
                    }
                    D_800E4190_h1208[i]->h4EA = D_800E4190_h1208[i]->h4E8 + D_800E4190_h1208[i]->b544;
                    s->w94 = 0;
                    for (k = 0; k < D_800E4190_h1208[i]->h4E6; k++) {
                        s->w94 += D_800E4190_h1208[i]->b4DC[k] * D_800E1D6C_h1208[k + (8 - D_800E4190_h1208[i]->h4E6)];
                    }
                    func_800B5B98_h1208(0x18, s->w94);
                }
                if (!D_800E4190_h1208[i]->x548.b.b13 && D_800E4190_h1208[i]->h4C2 == 0 && !D_800E4190_h1208[i]->x548.b.b14) {
                    if (D_800E5758_h1208 & 0x1000) {
                        D_800E4190_h1208[i]->x548.b.sel--;
                        if (D_800E4190_h1208[i]->x548.b.sel < D_800E4190_h1208[i]->b546) {
                            D_800E4190_h1208[i]->x548.b.sel = D_800E4190_h1208[i]->b547;
                        }
                    }
                    if (D_800E5758_h1208 & 0x4000) {
                        D_800E4190_h1208[i]->x548.b.sel++;
                        if (D_800E4190_h1208[i]->x548.b.sel > D_800E4190_h1208[i]->b547) {
                            D_800E4190_h1208[i]->x548.b.sel = D_800E4190_h1208[i]->b546;
                        }
                    }
                }
                if (D_800E4190_h1208[i]->x548.b.b18) {
                    if (D_800E4190_h1208[i]->h4E4 < 0x80) {
                        D_800E4190_h1208[i]->h4E4 += D_1F800010_h1208 * 2;
                    }
                }
                for (n = 0; n < D_1F800010_h1208; n++) {
                    if (D_800E4190_h1208[i]->x548.b.b15) {
                        if (D_800E4190_h1208[i]->h4B4 != 0) {
                            for (k = 0; k < D_800E4190_h1208[i]->h490; k++) {
                                D_800E4190_h1208[i]->w28[k].y0 -= 2;
                            }
                            D_800E4190_h1208[i]->h4B4--;
                            break;
                        }
                        D_800E4190_h1208[i]->h490 -= D_800E4190_h1208[i]->w498[0];
                        memcpy_h1208(D_800E4190_h1208[i]->w28, (Sp_h1208 *)(D_800E4190_h1208[i]->w498[0] * sizeof(Sp_h1208) + (s32)D_800E4190_h1208[i]->w28), D_800E4190_h1208[i]->h490 * sizeof(Sp_h1208));
                        memcpy_h1208(D_800E4190_h1208[i]->w2C, (u16 *)(D_800E4190_h1208[i]->w498[0] * sizeof(u16) + (s32)D_800E4190_h1208[i]->w2C), D_800E4190_h1208[i]->h490 * sizeof(u16));
                        s->w38 = D_800E4190_h1208[i]->w498[0];
                        for (k = 0; k < D_800E4190_h1208[i]->h486 - 1; k++) {
                            D_800E4190_h1208[i]->w498[k] = D_800E4190_h1208[i]->w498[k + 1] - s->w38;
                        }
                        D_800E4190_h1208[i]->h494--;
                        D_800E4190_h1208[i]->h482 -= 13;
                        D_800E4190_h1208[i]->x548.b.b15 = 0;
                        break;
                    }
                    if (D_800E4190_h1208[i]->h4B6 > 0) {
                        if (D_800E4190_h1208[i]->h4B6 != 0xFF) {
                            D_800E4190_h1208[i]->h4B6 -= D_1F800010_h1208;
                        }
                        if (!D_800E4190_h1208[i]->x548.b.b14) {
                            goto wait;
                        }
                        break;
                    }
                    if (D_800E4190_h1208[i]->w49C >= D_800E4190_h1208[i]->w4A0) {
                        if (D_800E4190_h1208[i]->x548.b.b19) {
                            D_800E4190_h1208[i]->x548.b.b18 = 0;
                            D_800E4190_h1208[i]->h4E4 += D_1F800010_h1208 * 2;
                            if (D_800E4190_h1208[i]->h4E4 < 0x100) {
                                break;
                            }
                        }
                        func_800CF390_h1208(i);
                        goto next;
                    }
                    if (*D_800E4190_h1208[i]->w49C < 0x20) {
                        switch (*D_800E4190_h1208[i]->w49C) {
                        case 0x00: /* end of text, or wait for a button */
                            n--;
wait:
                            if (D_800E4190_h1208[i]->x548.b.nest != 0) {
                                if (D_800E4190_h1208[i]->x548.b.nest == 1) {
                                    D_800E4190_h1208[i]->w49C = D_800E4190_h1208[i]->w4A4;
                                    D_800E4190_h1208[i]->w4A0 = D_800E4190_h1208[i]->w4A8;
                                    D_800E4190_h1208[i]->x548.b.nest = 0;
                                    D_800E39B0_h1208[i] = 0;
                                    D_800E4178_h1208[i] = 0;
                                } else {
                                    D_800E4190_h1208[i]->w49C = D_800E4190_h1208[i]->w4AC;
                                    D_800E4190_h1208[i]->w4A0 = D_800E4190_h1208[i]->w4B0;
                                    D_800E4190_h1208[i]->x548.b.nest = 1;
                                }
                                break;
                            }
                            if (D_800E4190_h1208[i]->h4C2 != 0) {
                                goto out;
                            }
                            if (D_800E4190_h1208[i]->x548.b.b20) {
                                for (k = 0; k < D_800E4190_h1208[i]->h4E6; k++) {
                                    D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h4E8 + k].u0 = D_800E4190_h1208[i]->x4EC[D_800E4190_h1208[i]->b4DC[k]].u;
                                    D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h4E8 + k].v0 = D_800E4190_h1208[i]->x4EC[D_800E4190_h1208[i]->b4DC[k]].v;
                                    D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h4E8 + k].clut = D_800E4190_h1208[i]->x4EC[D_800E4190_h1208[i]->b4DC[k]].clut;
                                }
                            }
                            D_800E4190_h1208[i]->x548.b.b14 = 0;
                            s->w84 = 1;
                            if (!(D_800E5620_h1208 & 0x20)) {
                                goto out;
                            }
                            if (!D_800E4190_h1208[i]->x548.b.b13 && D_800E4190_h1208[i]->h4C2 == 0 && !D_800E4190_h1208[i]->x548.b.b14) {
                                D_800E257C_h1208[D_800E4190_h1208[i]->h4C4].b26C = D_800E4190_h1208[i]->x548.b.sel;
                            }
                            D_800E4190_h1208[i]->h4B6 = 0;
                            s->w84 = 0;
                            D_800E4190_h1208[i]->w4A0 = D_800E4190_h1208[i]->w49C;
                            goto out;
                        case 0x01: /* new line */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h480 = D_800E4190_h1208[i]->h47C;
                            D_800E4190_h1208[i]->h482 += 13;
                            D_800E4190_h1208[i]->w498[D_800E4190_h1208[i]->h494] = D_800E4190_h1208[i]->h490;
                            D_800E4190_h1208[i]->h494++;
                            func_800CF4AC_h1208(D_800E4190_h1208[i]);
                            break;
                        case 0x02: /* wait, then clear the window */
                            if (D_800E4190_h1208[i]->h4C2 != 0) {
                                goto out;
                            }
                            s->w84 = 1;
                            if (!(D_800E5620_h1208 & 0x20)) {
                                goto out;
                            }
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h480 = D_800E4190_h1208[i]->h47C;
                            D_800E4190_h1208[i]->h482 = D_800E4190_h1208[i]->h47E;
                            D_800E4190_h1208[i]->w498[0] = 0;
                            D_800E4190_h1208[i]->h490 = 0;
                            D_800E4190_h1208[i]->h494 = 0;
                            s->w84 = 0;
                            goto out;
                        case 0x03: /* wait */
                            if (D_800E4190_h1208[i]->h4C2 != 0) {
                                goto out;
                            }
                            s->w84 = 1;
                            if (!(D_800E5620_h1208 & 0x20)) {
                                goto out;
                            }
                            D_800E4190_h1208[i]->w49C++;
                            s->w84 = 0;
                            goto out;
                        case 0x16: /* wait for a variable */
                            D_800E4190_h1208[i]->w49C++;
                            s->h9A = func_800B5B34_h1208(0x22);
                            if (*D_800E4190_h1208[i]->w49C == s->h9A) {
                                D_800E4190_h1208[i]->w49C++;
                            } else {
                                D_800E4190_h1208[i]->w49C--;
                            }
                            goto out;
                        case 0x17: /* set the variable */
                            D_800E4190_h1208[i]->w49C++;
                            func_800B5B98_h1208(0x22, *D_800E4190_h1208[i]->w49C);
                            D_800E4190_h1208[i]->w49C++;
                            n--;
                            break;
                        case 0x04: /* pause */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h4B6 = *D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w49C++;
                            n = 0xFF;
                            break;
                        case 0x05: /* speed */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h4B8 = *D_800E4190_h1208[i]->w49C;
                            n--;
                            if (D_800E4190_h1208[i]->h4B8 == -1) {
                                D_800E4190_h1208[i]->h4B8 = 0xFF;
                            }
                            if (D_800E4190_h1208[i]->h4B8 == 0xFF) {
                                D_1F800010_h1208 = 0xFF;
                            }
                            D_800E4190_h1208[i]->w49C++;
                            break;
                        case 0x06: /* pause, then close */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h4B6 = *D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w49C = D_800E4190_h1208[i]->w4A0 + 1;
                            D_800E4190_h1208[i]->w49C++;
                            n = 0xFF;
                            if (!D_800E4190_h1208[i]->x548.b.b13) {
                                D_800E4190_h1208[i]->x548.b.b14 = 0;
                            } else {
                                D_800E4190_h1208[i]->x548.b.b22 = 0;
                            }
                            break;
                        case 0x1B:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            s->w8C = func_800CF764_h1208(3, func_80022238_h1208(0, *D_800E4190_h1208[i]->w49C));
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            n--;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x19:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            s->w8C = func_800CF764_h1208(0, func_800B5B34_h1208(*D_800E4190_h1208[i]->w49C * 2 + 0x1A));
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            n--;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x07:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            s->w8C = func_800CF764_h1208(0, D_800E4190_h1208[i]->w49C[0] | D_800E4190_h1208[i]->w49C[1] << 8);
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            n--;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x08: /* character name */
                            D_800E4190_h1208[i]->w49C++;
                            id = *D_800E4190_h1208[i]->w49C;
                            c = id;
                            n--;
                            if (id & 0x80) {
                                if (c == 0x83) {
                                    s->w8C = func_800CF764_h1208(1, 0xD);
                                    *(Nm_h1208 *)D_800E64F8_h1208 = *(Nm_h1208 *)s->w8C;
                                    D_800E64F8_h1208[func_800D5CF0_h1208(s->w8C, 3)] = 0;
                                    s->w8C = D_800E64F8_h1208;
                                } else {
                                    if (D_8006EBC8_h1208[0].b2D == 0x31 && D_800E3A50_h1208.b16 == 0) {
                                        s->w8C = func_800CF764_h1208(1, 0x31);
                                    } else {
                                        s->w8C = func_800CF764_h1208(1, 0);
                                    }
                                    *(Nm_h1208 *)D_800E64F8_h1208 = *(Nm_h1208 *)s->w8C;
                                    D_800E64F8_h1208[func_800D5CF0_h1208(s->w8C, *D_800E4190_h1208[i]->w49C - 0x80)] = 0;
                                    s->w8C = D_800E64F8_h1208;
                                }
                            } else
                            if (id < 0x2C) {
                                if (D_8006EBC8_h1208[id].b2D == 0x31 && D_800E3A50_h1208.b16 == 0) {
                                    s->w8C = func_800CF764_h1208(1, 0x31);
                                } else {
                                    s->w8C = func_800CF764_h1208(1, id);
                                }
                            } else {
                                s->w8C = func_800CF764_h1208(1, 0);
                            }
                            if (D_800E4178_h1208[i] != 0) {
                                *(Nm_h1208 *)D_800E64F8_h1208 = *(Nm_h1208 *)s->w8C;
                                off = func_800D5CF0_h1208(s->w8C, 6);
                                ch = D_800E64F8_h1208[off - 1];
                                if ((u8)ch != 0x3A && (u8)ch != 0x4A && (u8)ch != 0x54 && (u8)ch != 0x64) {
                                    if ((u32)(ch - 0x32) < 0x1A) {
                                        if (D_800E4178_h1208[i] == 1) {
                                            D_800E64F8_h1208[off] = 0x4A;
                                        } else {
                                            D_800E64F8_h1208[off] = 0x3A;
                                        }
                                    } else {
                                        if (D_800E4178_h1208[i] == 1) {
                                            D_800E64F8_h1208[off] = 0x64;
                                        } else {
                                            D_800E64F8_h1208[off] = 0x54;
                                        }
                                    }
                                    D_800E64F8_h1208[off + 1] = 0;
                                    s->w8C = D_800E64F8_h1208;
                                }
                            }
                            D_800E4190_h1208[i]->w49C++;
                            if (D_800E4190_h1208[i]->x548.b.nest == 0) {
                                D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                                D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                                D_800E4190_h1208[i]->x548.b.nest = 1;
                                D_800E4190_h1208[i]->w49C = s->w8C;
                                D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            } else {
                                D_800E4190_h1208[i]->w4AC = D_800E4190_h1208[i]->w49C;
                                D_800E4190_h1208[i]->w4B0 = D_800E4190_h1208[i]->w4A0;
                                D_800E4190_h1208[i]->x548.b.nest = 2;
                                D_800E4190_h1208[i]->w49C = s->w8C;
                                D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            }
                            break;
                        case 0x15:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            n--;
                            id = func_800B5B34_h1208(*D_800E4190_h1208[i]->w49C * 2 + 0x1A);
                            if (id < 0x2C) {
                                if (D_8006EBC8_h1208[id].b2D == 0x31 && D_800E3A50_h1208.b16 == 0) {
                                    s->w8C = func_800CF764_h1208(1, 0x31);
                                } else {
                                    s->w8C = func_800CF764_h1208(1, id);
                                }
                            } else {
                                s->w8C = func_800CF764_h1208(1, 0);
                            }
                            if (D_800E4178_h1208[i] != 0) {
                                *(Nm_h1208 *)D_800E64F8_h1208 = *(Nm_h1208 *)s->w8C;
                                off = func_800D5CF0_h1208(s->w8C, 6);
                                ch = D_800E64F8_h1208[off - 1];
                                if ((u8)ch != 0x3A && (u8)ch != 0x4A && (u8)ch != 0x54 && (u8)ch != 0x64) {
                                    if ((u32)(ch - 0x32) < 0x1A) {
                                        if (D_800E4178_h1208[i] == 1) {
                                            D_800E64F8_h1208[off] = 0x4A;
                                        } else {
                                            D_800E64F8_h1208[off] = 0x3A;
                                        }
                                    } else {
                                        if (D_800E4178_h1208[i] == 1) {
                                            D_800E64F8_h1208[off] = 0x64;
                                        } else {
                                            D_800E64F8_h1208[off] = 0x54;
                                        }
                                    }
                                    D_800E64F8_h1208[off + 1] = 0;
                                    s->w8C = D_800E64F8_h1208;
                                }
                            }
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x18: /* party member name */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            n--;
                            id = D_8007E6C0_h1208[*D_800E4190_h1208[i]->w49C];
                            if (id == 0xFF) {
                                id = 0;
                            }
                            if (D_8006EBC8_h1208[id].b2D == 0x31 && D_800E3A50_h1208.b16 == 0) {
                                s->w8C = func_800CF764_h1208(1, 0x31);
                            } else {
                                s->w8C = func_800CF764_h1208(1, id);
                            }
                            if (D_800E4178_h1208[i] != 0) {
                                *(Nm_h1208 *)D_800E64F8_h1208 = *(Nm_h1208 *)s->w8C;
                                off = func_800D5CF0_h1208(s->w8C, 6);
                                ch = D_800E64F8_h1208[off - 1];
                                if ((u8)ch != 0x3A && (u8)ch != 0x4A && (u8)ch != 0x54 && (u8)ch != 0x64) {
                                    if ((u32)(ch - 0x32) < 0x1A) {
                                        if (D_800E4178_h1208[i] == 1) {
                                            D_800E64F8_h1208[off] = 0x4A;
                                        } else {
                                            D_800E64F8_h1208[off] = 0x3A;
                                        }
                                    } else {
                                        if (D_800E4178_h1208[i] == 1) {
                                            D_800E64F8_h1208[off] = 0x64;
                                        } else {
                                            D_800E64F8_h1208[off] = 0x54;
                                        }
                                    }
                                    D_800E64F8_h1208[off + 1] = 0;
                                    s->w8C = D_800E64F8_h1208;
                                }
                            }
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x1C:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E39B0_h1208[i] = *D_800E4190_h1208[i]->w49C + 1;
                            D_800E4190_h1208[i]->w49C++;
                            n--;
                            break;
                        case 0x1E:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4178_h1208[i] = *D_800E4190_h1208[i]->w49C + 1;
                            D_800E4190_h1208[i]->w49C++;
                            n--;
                            break;
                        case 0x0A: /* number */
                        case 0x0B:
                            n--;
                            if (*D_800E4190_h1208[i]->w49C == 0xA) {
                                s->h98 = 0;
                            } else {
                                s->h98 = 4;
                            }
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            s->w8C = func_800CEE8C_h1208(*D_800E4190_h1208[i]->w49C, s->h98);
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x12:
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->x548.b.nest = 1;
                            s->w8C = func_800CF764_h1208(*D_800E4190_h1208[i]->w49C + 6, D_800E257C_h1208[D_800E4190_h1208[i]->h4BA].hFE);
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->w4A4 = D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w4A8 = D_800E4190_h1208[i]->w4A0;
                            n--;
                            D_800E4190_h1208[i]->w49C = s->w8C;
                            D_800E4190_h1208[i]->w4A0 = s->w8C + 0x100;
                            break;
                        case 0x0E: /* colour */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h4BC = D_800E1D50_h1208[*D_800E4190_h1208[i]->w49C][0];
                            D_800E4190_h1208[i]->h4BE = D_800E1D50_h1208[*D_800E4190_h1208[i]->w49C][1];
                            D_800E4190_h1208[i]->h4C0 = D_800E1D50_h1208[*D_800E4190_h1208[i]->w49C][2];
                            D_800E4190_h1208[i]->w49C++;
                            n--;
                            break;
                        case 0x1F:
                            D_800E4190_h1208[i]->w49C++;
                            n--;
                            break;
                        case 0x10: /* number entry */
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->h4E6 = *D_800E4190_h1208[i]->w49C;
                            D_800E4190_h1208[i]->w49C++;
                            D_800E4190_h1208[i]->b545 = 10;
                            D_800E4190_h1208[i]->b544 = D_800E4190_h1208[i]->h4E6 - 1;
                            D_800E4190_h1208[i]->h4E8 = D_800E4190_h1208[i]->h490;
                            n--;
                            D_800E4190_h1208[i]->x548.b.b20 = 1;
                            for (k = 0; k < 8; k++) {
                                D_800E4190_h1208[i]->b4DC[k] = 0;
                            }
                            func_800CF664_h1208(func_800B5B34_h1208(0x18), s->b9C);
                            for (k = 0; k < D_800E4190_h1208[i]->h4E6; k++) {
                                D_800E4190_h1208[i]->b4DC[k] = s->b9C[k + (6 - D_800E4190_h1208[i]->h4E6)];
                                D_800E4190_h1208[i]->w49C[k + 10] = D_800E4190_h1208[i]->b4DC[k] + 0x28;
                            }
                            D_800E4190_h1208[i]->h4EA = D_800E4190_h1208[i]->h490;
                            break;
                        }
                    } else {
                        D_800E4190_h1208[i]->h540 += D_800E4190_h1208[i]->h4B8;
                        if (D_800E4190_h1208[i]->h540 >= 0x80) {
                            D_800E4190_h1208[i]->h540 -= 0x80;
                            if ((D_800E4190_h1208[i]->h492 & 3) == 0) {
                                for (k = 0; k < 0x60; k++) {
                                    D_800E4190_h1208[i]->b41C[k] = 0;
                                }
                            }
                            if (D_800E4188_h1208[i] == 1) {
                                s->w90 = D_80072580_h1208[(u8)(func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20)];
                                s->w88 = D_8007E6D0_h1208 + (func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20) * 11;
                                D_800E4190_h1208[i]->w49C++;
                            } else {
                                switch (D_800E39B0_h1208[i]) {
                                case 0:
plain:
                                    s->w90 = D_80072580_h1208[(u8)(*D_800E4190_h1208[i]->w49C - 0x20)];
                                    s->w88 = D_8007E6D0_h1208 + (*D_800E4190_h1208[i]->w49C - 0x20) * 11;
                                    D_800E4190_h1208[i]->w49C++;

                                    break;
                                case 1:
                                    s->w90 = D_80072580_h1208[(u8)(func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20)];
                                    s->w88 = D_8007E6D0_h1208 + (func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20) * 11;
                                    D_800E39B0_h1208[i] = 0;
                                    D_800E4190_h1208[i]->w49C++;
                                    break;
                                case 2:
                                    s->w90 = D_80072580_h1208[(u8)(func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20)];
                                    s->w88 = D_8007E6D0_h1208 + (func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20) * 11;
                                    D_800E4190_h1208[i]->w49C++;
                                    break;
                                case 3:
                                    if (D_800E257C_h1208[D_800E4190_h1208[i]->h4BA].hFE != 0x23) {
                                        goto plain;
                                    }
                                    s->w90 = D_80072580_h1208[(u8)(func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20)];
                                    s->w88 = D_8007E6D0_h1208 + (func_800D5D3C_h1208(*D_800E4190_h1208[i]->w49C) - 0x20) * 11;
                                    D_800E39B0_h1208[i] = 0;
                                    D_800E4190_h1208[i]->w49C++;
                                    break;
                                }
                            }
                            func_800D65C4_h1208(D_800E4190_h1208[i]->b41C, s->w88, D_800E4190_h1208[i]->h492 & 3);
                            s->r44.x = D_800E4190_h1208[i]->h488;
                            s->r44.y = D_800E4190_h1208[i]->h48A;
                            s->r44.w = 4;
                            s->r44.h = 0xC;
                            LoadImage_h1208(&s->r44, D_800E4190_h1208[i]->b41C);
                            if ((D_800E4190_h1208[i]->h492 & 3) == 3) {
                                DrawSync_h1208(0);
                            }
                            if (D_800E4190_h1208[i]->b545 != 0) {
                                D_800E4190_h1208[i]->x4EC[10 - D_800E4190_h1208[i]->b545].u = D_800E4190_h1208[i]->h488 * 4;
                                D_800E4190_h1208[i]->x4EC[10 - D_800E4190_h1208[i]->b545].v = D_800E4190_h1208[i]->h48A;
                                D_800E4190_h1208[i]->x4EC[10 - D_800E4190_h1208[i]->b545].clut = GetClut_h1208((D_800E4190_h1208[i]->h492 & 3) << 4 | 0x380, 0xF8);
                                n--;
                                D_800E4190_h1208[i]->b545--;
                            } else {
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].u0 = D_800E4190_h1208[i]->h488 * 4;
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].v0 = D_800E4190_h1208[i]->h48A;
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].clut = GetClut_h1208((D_800E4190_h1208[i]->h492 & 3) << 4 | 0x380, 0xF8);
                                D_800E4190_h1208[i]->w2C[D_800E4190_h1208[i]->h490] = 0;
                                if (D_800E4190_h1208[i]->x548.b.b0 == 1 && D_800E4190_h1208[i]->x548.b.b12 == 0) {
                                    D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].x0 = D_800E4190_h1208[i]->h480 + 0x40;
                                } else {
                                    D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].x0 = D_800E4190_h1208[i]->h480;
                                }
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].y0 = D_800E4190_h1208[i]->h482;
                                D_800E4190_h1208[i]->h480 += s->w90;
                                if (D_800E4190_h1208[i]->h47C + D_800E4190_h1208[i]->h48C < D_800E4190_h1208[i]->h480) {
                                    if (*D_800E4190_h1208[i]->w49C == 1) {
                                        D_800E4190_h1208[i]->w49C++;
                                    }
                                    D_800E4190_h1208[i]->h480 = D_800E4190_h1208[i]->h47C;
                                    D_800E4190_h1208[i]->h482 += 13;
                                    D_800E4190_h1208[i]->w498[D_800E4190_h1208[i]->h494] = D_800E4190_h1208[i]->h490 + 1;
                                    D_800E4190_h1208[i]->h494++;
                                    func_800CF4AC_h1208(D_800E4190_h1208[i]);
                                }
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].r0 = D_800E4190_h1208[i]->h4BC;
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].g0 = D_800E4190_h1208[i]->h4BE;
                                D_800E4190_h1208[i]->w28[D_800E4190_h1208[i]->h490].b0 = D_800E4190_h1208[i]->h4C0;
                                D_800E4190_h1208[i]->h490++;
                            }
                            D_800E4190_h1208[i]->h492++;
                            if ((D_800E4190_h1208[i]->h492 & 3) == 0) {
                                D_800E4190_h1208[i]->h488 += 3;
                            }
                            if (D_800E4190_h1208[i]->h496 + 0x3B < D_800E4190_h1208[i]->h488) {
                                D_800E4190_h1208[i]->h488 = D_800E4190_h1208[i]->h496;
                                D_800E4190_h1208[i]->h48A += 0xC;
                            }
                        }
                    }
                }
out:
                if (!D_800E4190_h1208[i]->x548.b.b13 && D_800E4190_h1208[i]->h4C2 == 0 && !D_800E4190_h1208[i]->x548.b.b14) {
                    if (D_800E4190_h1208[i]->x548.b.b0 == 1 && D_800E4190_h1208[i]->x548.b.b12 == 0) {
                        func_800CEFC4_h1208(D_800E4190_h1208[i]->h47C + 0x51, D_800E4190_h1208[i]->h47E + D_800E4190_h1208[i]->x548.b.sel * 13 - 2, ot, buf, D_800E64EC_h1208 >> 3, 0);
                    } else {
                        func_800CEFC4_h1208(D_800E4190_h1208[i]->h47C + 0x11, D_800E4190_h1208[i]->h47E + D_800E4190_h1208[i]->x548.b.sel * 13 - 2, ot, buf, D_800E64EC_h1208 >> 3, 0);
                    }
                } else if (s->w84 != 0 && !D_800E4190_h1208[i]->x548.b.b17) {
                    if (D_800E4190_h1208[i]->x548.b.b0 == 1 && D_800E4190_h1208[i]->x548.b.b12 == 0) {
                        func_800CEFC4_h1208(D_800E4190_h1208[i]->h480 + 0x40, D_800E4190_h1208[i]->h482 + 4, ot, buf, D_800E64EC_h1208 >> 3, 2);
                    } else {
                        func_800CEFC4_h1208(D_800E4190_h1208[i]->h480, D_800E4190_h1208[i]->h482 + 4, ot, buf, D_800E64EC_h1208 >> 3, 2);
                    }
                }
                D_800E4190_h1208[i]->w498[D_800E4190_h1208[i]->h494] = D_800E4190_h1208[i]->h490;
                s->p50 = D_1F800014_h1208;
                D_1F800014_h1208 += 0xC;
                if (D_1F80000C_h1208 < s->p50 + (D_800E4190_h1208[i]->h490 * 40 + 0x754)) {
                    continue;
                }
                SetDrawArea_h1208(s->p50, &D_800E4190_h1208[i]->r40[buf]);
                ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                s->p50 = D_1F800014_h1208;
                D_1F800014_h1208 += D_800E4190_h1208[i]->h490 * 40;
                s->p54 = s->p50 + D_800E4190_h1208[i]->h490 * 20;
                memcpy_h1208(s->p50, D_800E4190_h1208[i]->w28, D_800E4190_h1208[i]->h490 * 20);
                memcpy_h1208(s->p54, D_800E4190_h1208[i]->w28, D_800E4190_h1208[i]->h490 * 20);
                if (D_800E4190_h1208[i]->x548.b.b16) {
                    if (!(D_800E4190_h1208[i]->x548.w & 0x3FE)) {
                        s->w3C = 0;
                    } else {
                        s->w3C = D_800E4190_h1208[i]->w498[D_800E4190_h1208[i]->x548.b.sel - 1];
                    }
                    s->w40 = D_800E4190_h1208[i]->w498[D_800E4190_h1208[i]->x548.b.sel];
                }
                if (!(D_800E4190_h1208[i]->h4E4 & 0x80)) {
                    s->w4C = D_800E4190_h1208[i]->h4E4;
                } else {
                    s->w4C = 0x80 - (D_800E4190_h1208[i]->h4E4 & 0x7F);
                }
                for (k = 0; k < D_800E4190_h1208[i]->h490; k++) {
                    if (D_800E4190_h1208[i]->x548.b.b19) {
                        ((Sp_h1208 *)s->p50)->r0 = s->w4C;
                        ((Sp_h1208 *)s->p50)->g0 = s->w4C;
                        ((Sp_h1208 *)s->p50)->b0 = s->w4C;
                    }
                    if ((D_800E4190_h1208[i]->x548.b.b13 ? 1 : !D_800E4190_h1208[i]->x548.b.b14) && D_800E4190_h1208[i]->x548.b.b16 && k >= s->w3C && k < s->w40 && (u32)(s->w4C - 0x7D) < 7) {
                        ((Sp_h1208 *)s->p50)->r0 = 0x80;
                        ((Sp_h1208 *)s->p50)->g0 = 0x50;
                        ((Sp_h1208 *)s->p50)->b0 = 0x28;
                    }
                    if (D_800E4190_h1208[i]->h4EA == k) {
                        ((Sp_h1208 *)s->p50)->r0 = 0x80;
                        ((Sp_h1208 *)s->p50)->g0 = 0x50;
                        ((Sp_h1208 *)s->p50)->b0 = 0x28;
                    }
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 += 20;
                }
                s->p50 = D_1F800014_h1208;
                D_1F800014_h1208 += 0xC;
                *(Dm_h1208 *)s->p50 = D_800E4190_h1208[i]->dm0;
                ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                if (D_800E4190_h1208[i]->x548.b.b21) {
                    s->w4C = 0;
                }
                for (k = 0; k < D_800E4190_h1208[i]->h490; k++) {
                    ((Sp_h1208 *)s->p54)->x0++;
                    ((Sp_h1208 *)s->p54)->y0++;
                    ((Sp_h1208 *)s->p54)->r0 = s->w4C;
                    ((Sp_h1208 *)s->p54)->g0 = s->w4C;
                    ((Sp_h1208 *)s->p54)->b0 = s->w4C;
                    ((Tg_h1208 *)s->p54)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p54;
                    s->p54 += 20;
                }
                s->p50 = D_1F800014_h1208;
                D_1F800014_h1208 += 0xC;
                *(Dm_h1208 *)s->p50 = D_800E4190_h1208[i]->dm1;
                ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                s->p50 = D_1F800014_h1208;
                D_1F800014_h1208 += 0xC;
                SetDrawArea_h1208(s->p50, &D_800E4190_h1208[i]->r30[buf]);
                ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                ((Tg_h1208 *)ot)->addr = (u32)s->p50;
            }
            for (k = 0; k < D_1F800010_h1208; k++) {
                if (D_800E4190_h1208[i]->w4C8 != 0x1000) {
                    D_800E4190_h1208[i]->w4C8 += 0x100;
                    D_800E4190_h1208[i]->x4D4.w += D_800E4190_h1208[i]->w4CC;
                    D_800E4190_h1208[i]->x4D8.w += D_800E4190_h1208[i]->w4D0;
                }
            }
            if (!D_800E4190_h1208[i]->x548.b.b17) {
                s->sc.vx = D_800E4190_h1208[i]->w4C8;
                s->sc.vy = D_800E4190_h1208[i]->w4C8;
                s->sc.vz = 0x1000;
                func_800B0FD4_h1208(&s->rot);
                RotMatrix_gte_h1208(&s->rot, &s->m);
                s->m.t[0] = D_800E4190_h1208[i]->h47C + (dx = D_800E4190_h1208[i]->h48C / 2 - 160) + D_800E4190_h1208[i]->x4D4.h[1];
                s->m.t[1] = D_800E4190_h1208[i]->h47E + (dy = D_800E4190_h1208[i]->h486 * 13 / 2 - 120) + D_800E4190_h1208[i]->x4D8.h[1];
                s->m.t[2] = 128;
                ScaleMatrix_h1208(&s->m, &s->sc);
                SetRotMatrix_h1208(&s->m);
                SetTransMatrix_h1208(&s->m);
                for (k = 0; k < 10; k++) {
                    if (D_800E4190_h1208[i]->k[k].ft.r0 + D_1F800010_h1208 * 6 < 0x80) {
                        D_800E4190_h1208[i]->k[k].ft.r0 += D_1F800010_h1208 * 6;
                        D_800E4190_h1208[i]->k[k].ft.g0 += D_1F800010_h1208 * 6;
                        D_800E4190_h1208[i]->k[k].ft.b0 += D_1F800010_h1208 * 6;
                    } else {
                        (D_800E4190_h1208[i]->k + k)->ft.r0 = 0x80;
                        (D_800E4190_h1208[i]->k + k)->ft.g0 = 0x80;
                        (D_800E4190_h1208[i]->k + k)->ft.b0 = 0x80;
                    }
                }
                for (k = 0; k < 8; k++) {
                    RotTransPers4_h1208(&D_800E4190_h1208[i]->k[k].v[0], &D_800E4190_h1208[i]->k[k].v[1], &D_800E4190_h1208[i]->k[k].v[2], &D_800E4190_h1208[i]->k[k].v[3], &D_800E4190_h1208[i]->k[k].ft.x0, &D_800E4190_h1208[i]->k[k].ft.x1, &D_800E4190_h1208[i]->k[k].ft.x2, &D_800E4190_h1208[i]->k[k].ft.x3, &s->w5C, &s->w58);
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0x28;
                    *(Ft_h1208 *)s->p50 = (D_800E4190_h1208[i]->k + k)->ft;
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0x28;
                    *(Ft_h1208 *)s->p50 = (D_800E4190_h1208[i]->k + k)->ft;
                    ((Ft_h1208 *)s->p50)->tpage = GetTPage_h1208(1, 2, 0x380, 0);
                    ((Ft_h1208 *)s->p50)->clut = GetClut_h1208(0x100, 0xFE);
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0xC;
                    *(Dm_h1208 *)s->p50 = (D_800E4190_h1208[i]->k + k)->dm;
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                }
                if (D_800E4190_h1208[i]->x548.b.b0 == 1 && D_800E4190_h1208[i]->x548.b.b12 == 0) {
                    s->w80 = -D_800E4190_h1208[i]->h48C / 2 + 0x1A;
                    s->v60[0].vx = s->w80 + 0x20;
                    s->v60[0].vy = -0x20;
                    s->v60[0].vz = 0;
                    s->v60[1].vx = s->w80 - 0x20;
                    s->v60[1].vy = -0x20;
                    s->v60[1].vz = 0;
                    s->v60[2].vx = s->w80 + 0x20;
                    s->v60[2].vy = 0x20;
                    s->v60[2].vz = 0;
                    s->v60[3].vx = s->w80 - 0x20;
                    s->v60[3].vy = 0x20;
                    s->v60[3].vz = 0;
                } else {
                    s->w80 = D_800E4190_h1208[i]->h48C / 2 - 0x1B;
                    s->v60[0].vx = s->w80 - 0x20;
                    s->v60[0].vy = -0x20;
                    s->v60[0].vz = 0;
                    s->v60[1].vx = s->w80 + 0x20;
                    s->v60[1].vy = -0x20;
                    s->v60[1].vz = 0;
                    s->v60[2].vx = s->w80 - 0x20;
                    s->v60[2].vy = 0x20;
                    s->v60[2].vz = 0;
                    s->v60[3].vx = s->w80 + 0x20;
                    s->v60[3].vy = 0x20;
                    s->v60[3].vz = 0;
                }
                func_800D1164_h1208(&D_800E4190_h1208[i]->ft3E8, D_800E4190_h1208[i]->h53C, D_800E4190_h1208[i]->h53E, 0x40, 0x40);
                if (D_800E4190_h1208[i]->x548.b.b0) {
                    RotTransPers4_h1208(&s->v60[0], &s->v60[1], &s->v60[2], &s->v60[3], &D_800E4190_h1208[i]->ft3E8.x0, &D_800E4190_h1208[i]->ft3E8.x1, &D_800E4190_h1208[i]->ft3E8.x2, &D_800E4190_h1208[i]->ft3E8.x3, &s->w5C, &s->w58);
                    if (D_800E4190_h1208[i]->ft3E8.r0 + D_1F800010_h1208 * 6 < 0x80) {
                        D_800E4190_h1208[i]->ft3E8.r0 += D_1F800010_h1208 * 6;
                        D_800E4190_h1208[i]->ft3E8.g0 += D_1F800010_h1208 * 6;
                        D_800E4190_h1208[i]->ft3E8.b0 += D_1F800010_h1208 * 6;
                    } else {
                        D_800E4190_h1208[i]->ft3E8.r0 = 0x80;
                        D_800E4190_h1208[i]->ft3E8.g0 = 0x80;
                        D_800E4190_h1208[i]->ft3E8.b0 = 0x80;
                    }
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0x28;
                    *(Ft_h1208 *)s->p50 = D_800E4190_h1208[i]->ft3E8;
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0x28;
                    *(Ft_h1208 *)s->p50 = D_800E4190_h1208[i]->ft3E8;
                    ((Ft_h1208 *)s->p50)->tpage = GetTPage_h1208(1, 2, 0x300, 0);
                    ((Ft_h1208 *)s->p50)->clut = GetClut_h1208(0, D_800E4190_h1208[i]->h4C6 + 0xF7);
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0xC;
                    *(Dm_h1208 *)s->p50 = D_800E4190_h1208[i]->dm410;
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                }
                for (k = 8; k < 10; k++) {
                    RotTransPers4_h1208(&D_800E4190_h1208[i]->k[k].v[0], &D_800E4190_h1208[i]->k[k].v[1], &D_800E4190_h1208[i]->k[k].v[2], &D_800E4190_h1208[i]->k[k].v[3], &D_800E4190_h1208[i]->k[k].ft.x0, &D_800E4190_h1208[i]->k[k].ft.x1, &D_800E4190_h1208[i]->k[k].ft.x2, &D_800E4190_h1208[i]->k[k].ft.x3, &s->w5C, &s->w58);
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0x28;
                    *(Ft_h1208 *)s->p50 = (D_800E4190_h1208[i]->k + k)->ft;
                    func_8001B7D4_h1208(D_8007E7A4_h1208, &((Ft_h1208 *)s->p50)->r0, &((Ft_h1208 *)s->p50)->g0, &((Ft_h1208 *)s->p50)->b0);
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0x28;
                    *(Ft_h1208 *)s->p50 = (D_800E4190_h1208[i]->k + k)->ft;
                    ((Ft_h1208 *)s->p50)->tpage = GetTPage_h1208(1, 2, 0x380, 0);
                    ((Ft_h1208 *)s->p50)->clut = GetClut_h1208(0x100, 0xFE);
                    func_8001B7D4_h1208(D_8007E7A4_h1208, &((Ft_h1208 *)s->p50)->r0, &((Ft_h1208 *)s->p50)->g0, &((Ft_h1208 *)s->p50)->b0);
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                    s->p50 = D_1F800014_h1208;
                    D_1F800014_h1208 += 0xC;
                    *(Dm_h1208 *)s->p50 = (D_800E4190_h1208[i]->k + k)->dm;
                    ((Tg_h1208 *)s->p50)->addr = ((Tg_h1208 *)ot)->addr;
                    ((Tg_h1208 *)ot)->addr = (u32)s->p50;
                }
            }
next:;
        }
    }
    func_800267A4_h1208(D_8006B230_h1208);
    D_1F800010_h1208 = num;
}

typedef struct { s16 x, y, w, h; } R_d48;
void func_800D489C(R_d48 *a, R_d48 *b) {
    if (a->x >= b->x + b->w) {
        a->x = b->x;
        a->y = b->y;
        a->w = 0;
        a->h = 0;
        return;
    }
    if (a->y >= b->y + b->h) {
        a->x = b->x;
        a->y = b->y;
        a->w = 0;
        a->h = 0;
        return;
    }
    if (a->x < b->x) {
        a->w -= b->x - a->x;
        a->x = b->x;
    }
    if (a->y < b->y) {
        a->h -= b->y - a->y;
        a->y = b->y;
    }
    if (a->x + a->w > b->x + b->w) {
        a->w = b->x + b->w - a->x;
    }
    if (a->y + a->h > b->y + b->h) {
        a->h = b->y + b->h - a->y;
    }
}

typedef struct { s16 x, y, z, pad; } SV800D49D0;
void func_800D49D0(SV800D49D0 *p, s16 x, s16 y, s16 w, s16 h) {
    p[0].x = x;
    p[0].y = y;
    p[0].z = 0;
    p[1].x = x + w;
    p[1].y = y;
    p[1].z = 0;
    p[2].x = x;
    p[2].y = y + h;
    p[2].z = 0;
    p[3].x = x + w;
    p[3].y = y + h;
    p[3].z = 0;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_h4A10;
typedef struct { u32 a[3]; } Dr_h4A10;
typedef struct { s16 x, y, w, h; } Rc_h4A10;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp_h4A10;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_h4A10;
typedef struct { Sv_h4A10 v[4]; Dr_h4A10 dr; Ft_h4A10 ft; Rc_h4A10 tw; } Pc_h4A10;
typedef struct {
Dr_h4A10 d0, dC; Rc_h4A10 r18, r20; Sp_h4A10 *w28; s16 *w2C; Rc_h4A10 r30[2], r40[2]; Pc_h4A10 k[10]; Ft_h4A10 q3E8; Dr_h4A10 d410; u8 p41C[0x60];
s16 h47C, h47E, h480, h482, h484, h486, h488, h48A, h48C, h48E, h490, h492, h494, h496; s16 *w498; u8 *w49C, *w4A0; u8 p4A4[0x12];
s16 h4B6, h4B8, h4BA, h4BC, h4BE, h4C0, h4C2, h4C4, h4C6; s32 w4C8, w4CC, w4D0, w4D4, w4D8; u8 p4DC[8]; s16 h4E4, h4E6, h4E8, h4EA; u8 p4EC[0x50];
s16 h53C, h53E, h540; u8 p542[3], b545, p546[2];
u32 b0 : 1, z1 : 9, b10 : 2, b12 : 1, b13 : 1, b14 : 1, b15 : 1, b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1, b24 : 1, z25 : 7;
} Wn_h4A10;
typedef struct { u8 p[0x26C]; u8 b26C, p26D[11]; } En_h4A10;
extern Wn_h4A10 *D_800E4190_h4A10[] asm("D_800E4190");
extern u8 D_800E3A04_h4A10[] asm("D_800E3A04");
extern s16 D_800E1DC4_h4A10[] asm("D_800E1DC4");
extern s32 D_800E6474_h4A10 asm("D_800E6474");
extern En_h4A10 *D_800E257C_h4A10 asm("D_800E257C");
extern u8 *D_800E41B8_h4A10 asm("D_800E41B8");
extern void func_800D5BF4_h4A10(void) asm("func_800D5BF4");
extern void * func_8003D8F4_h4A10(s32, s32, s32) asm("func_8003D8F4");
extern u16 GetTPage_h4A10(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h4A10(s32, s32) asm("GetClut");
extern void SetDrawMode_h4A10(Dr_h4A10 *, s32, s32, s32, Rc_h4A10 *) asm("SetDrawMode");
extern void SetTexWindow_h4A10(Dr_h4A10 *, Rc_h4A10 *) asm("SetTexWindow");
extern void func_800D489C_h4A10(Rc_h4A10 *, Rc_h4A10 *) asm("func_800D489C");
extern void func_80011574_h4A10(Ft_h4A10 *) asm("func_80011574");
extern void func_80011474_h4A10(void *, s32) asm("func_80011474");
extern void func_80011614_h4A10(Sp_h4A10 *) asm("func_80011614");
extern void func_800D49D0_h4A10(Sv_h4A10 *, s32, s32, s32, s32) asm("func_800D49D0");
/* Open message window `win` with text `msg`: allocate it, set its state flags, then build the text sprites and the ten frame pieces. */
void func_800D4A10(s16 win, s16 msg, s16 x, s16 y, s16 w, s16 h, s16 tx, s16 ty, u16 fl, s16 a9, s16 tw, s32 fx, s32 fy, s32 slot, s32 tail, s32 up, s32 side) {
    s32 i, j, n, vx, vy;
    s32 du, dv, px, py, dw, dh;
    Rc_h4A10 rc;
    Ft_h4A10 *q;

    if (win != 4) {
        func_800D5BF4_h4A10();
        for (i = 0; i < 4; i++) {
            if (D_800E3A04_h4A10[i] != 0) {
                D_800E4190_h4A10[i]->h4C2++;
            }
        }
    }
    D_800E3A04_h4A10[win] = 1;
    D_800E4190_h4A10[win] = func_8003D8F4_h4A10(0x54C, 0, 2);
    if (win != 4) {
        D_800E4190_h4A10[win]->w28 = func_8003D8F4_h4A10(w * ((h * 5) << 2) * 4, 0, 2);
        D_800E4190_h4A10[win]->w2C = func_8003D8F4_h4A10(w * (h << 1) * 4, 0, 2);
        n = w * h * 2;
    } else {
        D_800E4190_h4A10[4]->w28 = func_8003D8F4_h4A10(0x5280, 0, 2);
        D_800E4190_h4A10[4]->w2C = func_8003D8F4_h4A10(0x840, 0, 2);
        n = 0x420;
    }
    D_800E4190_h4A10[win]->w498 = func_8003D8F4_h4A10((h + 2) * 2, 0, 2);
    for (j = 0; j < h + 1; j++) {
        D_800E4190_h4A10[win]->w498[j] = 0;
    }
    D_800E4190_h4A10[win]->h480 = D_800E4190_h4A10[win]->h47C = x;
    D_800E4190_h4A10[win]->h482 = D_800E4190_h4A10[win]->h47E = y;
    D_800E4190_h4A10[win]->h484 = w;
    D_800E4190_h4A10[win]->h486 = h;
    D_800E4190_h4A10[win]->h488 = D_800E4190_h4A10[win]->h496 = tx;
    D_800E4190_h4A10[win]->h48A = ty;
    D_800E4190_h4A10[win]->h494 = D_800E4190_h4A10[win]->b545 = D_800E4190_h4A10[win]->h540 = D_800E4190_h4A10[win]->b15 = D_800E4190_h4A10[win]->b16 = D_800E4190_h4A10[win]->h4B6 = D_800E4190_h4A10[win]->b20 = D_800E4190_h4A10[win]->b21 = D_800E4190_h4A10[win]->b10 = 0;
    D_800E4190_h4A10[win]->b23 = up;
    D_800E4190_h4A10[win]->h4EA = -1;
    D_800E4190_h4A10[win]->h4B8 = 0x80;
    D_800E4190_h4A10[win]->h4BA = a9;
    D_800E4190_h4A10[win]->h4C4 = D_800E6474_h4A10;
    D_800E4190_h4A10[win]->h48C = tw;
    D_800E4190_h4A10[win]->b13 = 1;
    D_800E4190_h4A10[win]->b14 = 1;
    D_800E4190_h4A10[win]->b0 = tail;
    D_800E4190_h4A10[win]->b12 = side;
    if (fl & 0x1000) {
        D_800E4190_h4A10[win]->b12 = 0;
    }
    if (fl & 0x800) {
        D_800E4190_h4A10[win]->b12 = 1;
    }
    D_800E4190_h4A10[win]->h4BC = D_800E4190_h4A10[win]->h4BE = D_800E4190_h4A10[win]->h4C0 = 0x80;
    D_800E4190_h4A10[win]->b22 = 1;
    D_800E4190_h4A10[win]->h4C2 = 0;
    if (!(fl & 0x400)) {
        D_800E4190_h4A10[win]->b24 = 0;
    } else {
        D_800E4190_h4A10[win]->b24 = 1;
    }
    D_800E4190_h4A10[win]->r18.x = 0;
    D_800E4190_h4A10[win]->r18.y = 0;
    D_800E4190_h4A10[win]->r18.w = 0xFF;
    D_800E4190_h4A10[win]->r18.h = 0xFF;
    D_800E4190_h4A10[win]->r20.x = 0;
    D_800E4190_h4A10[win]->r20.y = 0;
    D_800E4190_h4A10[win]->r20.w = 0xFF;
    D_800E4190_h4A10[win]->r20.h = 0xFF;
    if (fl & 0x300) {
        SetDrawMode_h4A10(&D_800E4190_h4A10[win]->d0, 0, 0, GetTPage_h4A10(0, 1, tx, 0), &D_800E4190_h4A10[win]->r18);
        SetDrawMode_h4A10(&D_800E4190_h4A10[win]->dC, 0, 0, GetTPage_h4A10(0, 2, tx, 0), &D_800E4190_h4A10[win]->r20);
    } else {
        SetDrawMode_h4A10(&D_800E4190_h4A10[win]->d0, 0, 0, GetTPage_h4A10(0, 0, tx, 0), &D_800E4190_h4A10[win]->r18);
        SetDrawMode_h4A10(&D_800E4190_h4A10[win]->dC, 0, 0, GetTPage_h4A10(0, 0, tx, 0), &D_800E4190_h4A10[win]->r20);
        D_800E4190_h4A10[win]->b21 = 1;
    }
    D_800E4190_h4A10[win]->r30[0].x = x;
    D_800E4190_h4A10[win]->r30[0].y = y;
    D_800E4190_h4A10[win]->r30[0].w = tw;
    D_800E4190_h4A10[win]->r30[0].h = h * 13;
    D_800E4190_h4A10[win]->r30[1].x = x + 0x140;
    D_800E4190_h4A10[win]->r30[1].y = y;
    D_800E4190_h4A10[win]->r30[1].w = tw;
    D_800E4190_h4A10[win]->r30[1].h = h * 13;
    D_800E4190_h4A10[win]->r40[0].x = 0;
    D_800E4190_h4A10[win]->r40[0].y = 0;
    D_800E4190_h4A10[win]->r40[0].w = 0x140;
    D_800E4190_h4A10[win]->r40[0].h = 0xE0;
    D_800E4190_h4A10[win]->r40[1].x = 0x140;
    D_800E4190_h4A10[win]->r40[1].y = 0;
    D_800E4190_h4A10[win]->r40[1].w = 0x140;
    D_800E4190_h4A10[win]->r40[1].h = 0xE0;
    func_800D489C_h4A10(&D_800E4190_h4A10[win]->r30[0], &D_800E4190_h4A10[win]->r40[0]);
    func_800D489C_h4A10(&D_800E4190_h4A10[win]->r30[1], &D_800E4190_h4A10[win]->r40[1]);
    if (!(fl & 0x20)) {
        D_800E4190_h4A10[win]->w4C8 = 0;
        vx = (fx - x) << 16;
        D_800E4190_h4A10[win]->w4D4 = vx;
        vy = (fy - y) << 16;
        D_800E4190_h4A10[win]->w4D8 = vy;
        D_800E4190_h4A10[win]->w4CC = -vx / 16;
        D_800E4190_h4A10[win]->w4D0 = -vy / 16;
    } else {
        D_800E4190_h4A10[win]->w4C8 = 0x1000;
        D_800E4190_h4A10[win]->w4D4 = D_800E4190_h4A10[win]->w4D8 = D_800E4190_h4A10[win]->w4CC = D_800E4190_h4A10[win]->w4D0 = 0;
    }
    D_800E4190_h4A10[win]->h4E4 = 0x7F;
    D_800E4190_h4A10[win]->h4C6 = slot;
    q = &D_800E4190_h4A10[win]->q3E8;
    func_80011574_h4A10(q);
    q->r0 = 0;
    q->g0 = 0;
    q->b0 = 0;
    q->tpage = GetTPage_h4A10(1, 1, 0x300, 0);
    q->clut = GetClut_h4A10(0, slot + 0xF3);
    func_80011474_h4A10(q, 1);
    D_800E4190_h4A10[win]->h53C = (slot & 1) << 6;
    D_800E4190_h4A10[win]->h53E = (slot >> 1) << 6;
    rc.x = 0;
    rc.y = 0;
    rc.w = 0xFF;
    rc.h = 0xFF;
    SetTexWindow_h4A10(&D_800E4190_h4A10[win]->d410, &rc);
    if (!(fl & 0x100)) {
        D_800E4190_h4A10[win]->b18 = 0;
    } else {
        D_800E4190_h4A10[win]->b18 = 1;
        D_800E4190_h4A10[win]->h4E4 = 0;
    }
    if (!(fl & 0x200)) {
        D_800E4190_h4A10[win]->b19 = 0;
    } else {
        D_800E4190_h4A10[win]->b19 = 1;
    }
    if (!(fl & 0x10)) {
        D_800E4190_h4A10[win]->b17 = 0;
    } else {
        D_800E4190_h4A10[win]->b17 = 1;
    }
    D_800E257C_h4A10[D_800E6474_h4A10].b26C = 0xFF;
    for (j = 0; j < n; j++) {
        func_80011614_h4A10(&D_800E4190_h4A10[win]->w28[j]);
        (D_800E4190_h4A10[win]->w28 + j)->r0 = 0;
        (D_800E4190_h4A10[win]->w28 + j)->g0 = 0;
        (D_800E4190_h4A10[win]->w28 + j)->b0 = 0;
        D_800E4190_h4A10[win]->w2C[j] = 0;
        (D_800E4190_h4A10[win]->w28 + j)->w = (D_800E4190_h4A10[win]->w28 + j)->h = 0xB;
        if (fl & 0x300) {
            func_80011474_h4A10(&D_800E4190_h4A10[win]->w28[j], 1);
        }
    }
    tw += 8;
    D_800E4190_h4A10[win]->w49C = D_800E41B8_h4A10 + ((u16 *)D_800E41B8_h4A10)[msg * 4];
    D_800E4190_h4A10[win]->w4A0 = D_800E41B8_h4A10 + ((u16 *)D_800E41B8_h4A10)[msg * 4 + 4];
    D_800E4190_h4A10[win]->h490 = 0;
    D_800E4190_h4A10[win]->h492 = 0;
    for (i = 0; i < 10; i++) {
        dv = 0;
        du = 0;
        j = i * 7;
        (D_800E4190_h4A10[win]->k + i)->tw.x = D_800E1DC4_h4A10[j];
        (D_800E4190_h4A10[win]->k + i)->tw.y = D_800E1DC4_h4A10[j + 1];
        (D_800E4190_h4A10[win]->k + i)->tw.w = D_800E1DC4_h4A10[j + 2];
        (D_800E4190_h4A10[win]->k + i)->tw.h = D_800E1DC4_h4A10[j + 3];
        func_80011574_h4A10(&(D_800E4190_h4A10[win]->k + i)->ft);
        (D_800E4190_h4A10[win]->k + i)->ft.r0 = 0;
        (D_800E4190_h4A10[win]->k + i)->ft.g0 = 0;
        (D_800E4190_h4A10[win]->k + i)->ft.b0 = 0;
        D_800E4190_h4A10[win]->k[i].ft.clut = GetClut_h4A10(0x100, 0xFD);
        D_800E4190_h4A10[win]->k[i].ft.tpage = GetTPage_h4A10(1, 1, 0x380, 0);
        func_80011474_h4A10(&(D_800E4190_h4A10[win]->k + i)->ft, 1);
        px = 0;
        dh = 0;
        dw = 0;
        py = -4;
        switch (D_800E1DC4_h4A10[j + 6]) {
        case 0:
            (D_800E4190_h4A10[win]->k + i)->tw.x = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.y = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.w = 0xFF;
            (D_800E4190_h4A10[win]->k + i)->tw.h = 0xFF;
            if (h == 1) {
                dh -= 5;
            }
            break;
        case 1:
            (D_800E4190_h4A10[win]->k + i)->tw.x = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.y = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.w = 0xFF;
            (D_800E4190_h4A10[win]->k + i)->tw.h = 0xFF;
            px = tw;
            if (h == 1) {
                dh -= 5;
            }
            break;
        case 2:
            (D_800E4190_h4A10[win]->k + i)->tw.x = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.y = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.w = 0xFF;
            (D_800E4190_h4A10[win]->k + i)->tw.h = 0xFF;
            py = h * 13 + 4;
            if (h == 1) {
                py += 6;
                dh -= 6;
                dv = 6;
            }
            break;
        case 3:
            (D_800E4190_h4A10[win]->k + i)->tw.x = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.y = 0;
            (D_800E4190_h4A10[win]->k + i)->tw.w = 0xFF;
            (D_800E4190_h4A10[win]->k + i)->tw.h = 0xFF;
            px = tw;
            py = h * 13 + 4;
            if (h == 1) {
                py += 6;
                dh -= 6;
                dv = 6;
            }
            break;
        case 4:
            px += 0x10;
            dw = tw - D_800E1DC4_h4A10[j + 2] - 0x20;
            break;
        case 5:
            px += 0x10;
            py = h * 13 + 4;
            dw = tw - D_800E1DC4_h4A10[j + 2] - 0x20;
            break;
        case 6:
            py += 0x10;
            dh = h * 13 - D_800E1DC4_h4A10[j + 3] - 0x18;
            if (h == 1) {
                dh = -0x10;
            }
            break;
        case 7:
            py += 0x10;
            px = tw;
            dh = h * 13 - D_800E1DC4_h4A10[j + 3] - 0x18;
            if (h == 1) {
                dh = -0x10;
            }
            break;
        case 8:
            px -= 4;
            py -= 4;
            dw = (tw + 8) / 2 - D_800E1DC4_h4A10[j + 2];
            dh = h * 13 - D_800E1DC4_h4A10[j + 3] + 0x10;
            break;
        case 9:
            py -= 4;
            px = (tw + 8) / 2 - 4;
            du = (tw + 8) / 2;
            dw = du - D_800E1DC4_h4A10[j + 2];
            dh = h * 13 - D_800E1DC4_h4A10[j + 3] + 0x10;
            break;
        default:
            px = 0;
            py = 0;
            break;
        }
        SetTexWindow_h4A10(&D_800E4190_h4A10[win]->k[i].dr, &D_800E4190_h4A10[win]->k[i].tw);
        func_800D49D0_h4A10(D_800E4190_h4A10[win]->k[i].v, px + (D_800E1DC4_h4A10[j] - D_800E1DC4_h4A10[j + 4]) - tw / 2, py + (D_800E1DC4_h4A10[j + 1] - D_800E1DC4_h4A10[j + 5]) - h * 13 / 2, D_800E1DC4_h4A10[j + 2] + dw, D_800E1DC4_h4A10[j + 3] + dh);
        (D_800E4190_h4A10[win]->k + i)->ft.u0 = D_800E1DC4_h4A10[j] + du;
        (D_800E4190_h4A10[win]->k + i)->ft.v0 = D_800E1DC4_h4A10[j + 1] + dv;
        (D_800E4190_h4A10[win]->k + i)->ft.u1 = D_800E1DC4_h4A10[j] + D_800E1DC4_h4A10[j + 2] + dw + du;
        (D_800E4190_h4A10[win]->k + i)->ft.v1 = D_800E1DC4_h4A10[j + 1] + dv;
        (D_800E4190_h4A10[win]->k + i)->ft.u2 = D_800E1DC4_h4A10[j] + du;
        (D_800E4190_h4A10[win]->k + i)->ft.v2 = D_800E1DC4_h4A10[j + 1] + D_800E1DC4_h4A10[j + 3] + dh + dv;
        (D_800E4190_h4A10[win]->k + i)->ft.u3 = D_800E1DC4_h4A10[j] + D_800E1DC4_h4A10[j + 2] + dw + du;
        (D_800E4190_h4A10[win]->k + i)->ft.v3 = D_800E1DC4_h4A10[j + 1] + D_800E1DC4_h4A10[j + 3] + dh + dv;
    }
}

typedef struct { u8 p[0x4C2]; s16 h4C2; } O_d5b;
extern O_d5b *D_800E4190_d5b[] asm("D_800E4190");
extern u8 D_800E3A04_d5b[] asm("D_800E3A04");
void func_800D5BF4(void) {
    s16 buf[4];
    s32 n = 0;
    s32 k, j;
    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            if (D_800E3A04_d5b[j] != 0 && D_800E4190_d5b[j]->h4C2 == k) {
                buf[n++] = j;
            }
        }
    }
    for (k = 0; k < n; k++) {
        D_800E4190_d5b[buf[k]]->h4C2 = k;
    }
}

typedef struct { u16 h0; u16 h2; u16 h4; u16 h6; } S800E41B8b;
extern S800E41B8b *D_800E41B8_b asm("D_800E41B8");
s32 func_800D5CC0(s32 arg0) {
    s32 v = D_800E41B8_b[arg0].h2;
    if (v >= 0x17) {
        v = 0x16;
    }
    return v;
}

s32 func_800D5CF0(u8 *p, s32 n) {
    s32 off = 0;
    s32 i = 0;
    do {
        u8 c = p[off];
        if (c < 0x20) {
            break;
        }
        if (c < 0xF8) {
            off++;
        } else {
            off += 2;
        }
    } while (++i < n);
    return off;
}

s32 func_800D5D3C(s32 a) {
    if ((u32)(a - 0x4C) < 0x1A) {
        a -= 0x1A;
    } else {
        switch (a) {
        case 0x90:
            a = 0x85;
            break;
        case 0x9D:
            a = 0x8C;
            break;
        case 0xA1:
            a = 0x8A;
            break;
        case 0x95:
            a = 0x88;
            break;
        case 0x99:
            a = 0xA6;
            break;
        }
    }
    return a;
}

typedef struct { s8 b[18]; } C18_h5DA8;
typedef struct { s8 b[16]; } C16_h5DA8;
extern s32 func_800D5DA8_h5DA8(s32, s32, s32, s32) asm("func_800D5DA8");
extern u8 *func_800CF764_h5DA8(s32, s32) asm("func_800CF764");
extern u8 D_8006EBF5_h5DA8 asm("D_8006EBF5");
extern u16 D_800E411E_h5DA8 asm("D_800E411E");
extern u8 D_800E64F8_h5DA8[] asm("D_800E64F8");
extern s32 func_800D5CF0_h5DA8(u8 *, s32) asm("func_800D5CF0");
extern u8 D_800E4178[], D_800E39B0[], D_800E4188[], D_80072580_h5DA8[] asm("D_80072580");
extern s32 func_800D5D3C_h5DA8(s32) asm("func_800D5D3C");
extern void *memcpy_h5DA8(void *, const void *, u32) asm("memcpy");
static inline void Cut_h5DA8(u8 *p, s32 n) {
    *(C18_h5DA8 *)D_800E64F8_h5DA8 = *(C18_h5DA8 *)p;
    D_800E64F8_h5DA8[func_800D5CF0_h5DA8(p, n)] = 0;
}
#define CUT(s, n) Cut_h5DA8(s, n)
s32 func_800D5DA8_h5DA8(s32 a, s32 ch, s32 idx, s32 d) {
    s32 w = 0;
    u8 *s;
    s32 e, c;

    if (a == 1) {
        if (ch & 0x80) {
            if (ch == 0x83) {
                s = func_800CF764_h5DA8(a, 0xD);
                CUT(s, 3);
            } else {
                if (D_8006EBF5_h5DA8 == 0x31 && !(D_800E411E_h5DA8 & 1)) {
                    s = func_800CF764_h5DA8(a, 0x31);
                } else {
                    s = func_800CF764_h5DA8(a, 0);
                }
                CUT(s, ch - 0x80);
            }
            s = D_800E64F8_h5DA8;
        } else {
            s = func_800CF764_h5DA8(a, ch);
        }
        if (D_800E4178[idx] != 0) {
            *(C16_h5DA8 *)D_800E64F8_h5DA8 = *(C16_h5DA8 *)s;
            e = func_800D5CF0_h5DA8(s, 6);
            c = D_800E64F8_h5DA8[e - 1];
            if ((u8)c != 0x3A && (u8)c != 0x4A && (u8)c != 0x54 && (u8)c != 0x64) {
                if ((u32)(c - 0x32) < 0x1A) {
                    if (D_800E4178[idx] == 1) {
                        D_800E64F8_h5DA8[e] = 0x4A;
                    } else {
                        D_800E64F8_h5DA8[e] = 0x3A;
                    }
                } else {
                    if (D_800E4178[idx] == 1) {
                        D_800E64F8_h5DA8[e] = 0x64;
                    } else {
                        D_800E64F8_h5DA8[e] = 0x54;
                    }
                }
                D_800E64F8_h5DA8[e + 1] = 0;
                s = D_800E64F8_h5DA8;
            }
            D_800E4178[idx] = 0;
        }
    } else {
        s = func_800CF764_h5DA8(a, ch);
    }
    while (1) {
        if (*s < 0x20) {
            switch (*s) {
            case 8:
                s++;
                w += func_800D5DA8_h5DA8(1, *s, idx, d);
                s++;
                break;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            case 0x1C:
            case 0x1E:
                s += 2;
                break;
            default:
                D_800E39B0[idx] = 0;
                D_800E4178[idx] = 0;
                return w;
            }
        } else {
            if (D_800E4188[idx] == 1) {
                goto kana;
            }
            switch (D_800E39B0[idx]) {
            case 0:
            plain:
                w += D_80072580_h5DA8[(*s - 0x20) & 0xFF];
                s++;
                break;
            case 2:
            kana:
                w += D_80072580_h5DA8[(func_800D5D3C_h5DA8(*s) - 0x20) & 0xFF];
                s++;
                break;
            case 3:
                if (d != 0x23) {
                    goto plain;
                }
            case 1:
                w += D_80072580_h5DA8[(func_800D5D3C_h5DA8(*s++) - 0x20) & 0xFF];
                D_800E39B0[idx] = 0;
                break;
            }
        }
    }
}

const s32 jtbl_800A3738_pad = 0;

typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Un_h6194;
typedef struct { u8 p[0x6CE]; u16 h6CE; } Ev_h6194;
extern s32 func_800D6194_h6194(s32, s32, s32) asm("func_800D6194");
extern u8 *D_800E41B8_h6194 asm("D_800E41B8");
extern u8 D_800E39B0[], D_800E4178[], D_800E4188[], D_80072580_h6194[] asm("D_80072580");
extern Un_h6194 D_8006EBC8_h6194[] asm("D_8006EBC8");
extern Ev_h6194 D_800E3A50_h6194 asm("D_800E3A50");
extern s32 D_8007E6C0_h6194[] asm("D_8007E6C0");
extern s32 func_800D5D3C_h6194(s32) asm("func_800D5D3C");
extern s32 func_800D5DA8_h6194(s32, s32, s32, s32) asm("func_800D5DA8");
extern s32 func_800B5B34_h6194(s32) asm("func_800B5B34");
extern s32 func_80022238_h6194(s32, s32) asm("func_80022238");
s32 func_800D6194_h6194(s32 a, s32 b, s32 idx) {
    u8 *s, *end;
    s32 max, w, c;

    s = D_800E41B8_h6194 + *(u16 *)(D_800E41B8_h6194 + a * 8);
    end = D_800E41B8_h6194 + *(u16 *)(D_800E41B8_h6194 + a * 8 + 8);
    D_800E39B0[idx] = 0;
    D_800E4178[idx] = 0;
    if (b == 8) {
        D_800E4188[idx] = 1;
    } else {
        D_800E4188[idx] = 0;
    }
    max = 0;
    w = 0;
    do {
        if (*s < 0x20) {
            switch (*s) {
            case 0:
            case 2:
                w += 12;
            case 1:
                if (w >= max) {
                    max = w;
                }
                w = 0;
                s++;
                break;
            case 3:
            case 0x1F:
                s++;
                break;
            case 6:
                if (w >= max) {
                    max = w;
                }
                w = 0;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            skip2:
                s += 2;
                break;
            case 7:
                s++;
                w += func_800D5DA8_h6194(0, s[0] | (s[1] << 8), idx, b);
                s += 2;
                break;
            case 0x19:
                s++;
                w += func_800D5DA8_h6194(0, func_800B5B34_h6194(*s * 2 + 0x1A), idx, b);
                s++;
                break;
            case 0x1B:
                s++;
                w += func_800D5DA8_h6194(3, func_80022238_h6194(0, *s), idx, b);
                s++;
                break;
            case 8:
                s++;
                w += func_800D5DA8_h6194(1, *s, idx, b);
                s++;
                break;
            case 0x15:
                s++;
                c = func_800B5B34_h6194(*s * 2 + 0x1A);
                if (c < 0x2C) {
                    if (D_8006EBC8_h6194[c].b2D == 0x31 && !(D_800E3A50_h6194.h6CE & 1)) {
                        c = 0x31;
                    }
                } else {
                    c = 0;
                }
                w += func_800D5DA8_h6194(1, c, idx, b);
                s++;
                break;
            case 0x18:
                s++;
                c = D_8007E6C0_h6194[*s];
                if (c == 0xFF) {
                    c = 0;
                }
                if (D_8006EBC8_h6194[c].b2D == 0x31 && !(D_800E3A50_h6194.h6CE & 1)) {
                    w += func_800D5DA8_h6194(1, 0x31, idx, b);
                } else {
                    w += func_800D5DA8_h6194(1, D_8007E6C0_h6194[*s], idx, b);
                }
                s++;
                break;
            case 9:
                s += 3;
                break;
            case 0xA:
                w += 0x48;
                goto skip2;
            case 0xB:
                w += 0x30;
                goto skip2;
            case 0x10:
                w -= 0x50;
                goto skip2;
            case 0x1C:
                s++;
                D_800E39B0[idx] = *s++ + 1;
                break;
            case 0x1E:
                s++;
                D_800E4178[idx] = *s++ + 1;
                break;
            case 0x12:
                s++;
                w += func_800D5DA8_h6194(*s + 6, b, idx, b);
                s++;
                break;
            }
        } else {
            if (D_800E4188[idx] == 1) {
                w += D_80072580_h6194[(func_800D5D3C_h6194(*s) - 0x20) & 0xFF];
            } else {
                w += D_80072580_h6194[(*s - 0x20) & 0xFF];
            }
            s++;
        }
    } while (s < end);
    return max;
}

typedef struct { u8 pad0[4]; u16 h4; u16 h6; } S800D65A8;
extern S800D65A8 *D_800E41B8;
u16 func_800D65A8(s32 arg0) {
    return D_800E41B8[arg0].h4;
}

void func_800D65C4(u8 *dst, u16 *src, s32 sh) {
    s32 hi = 0x10 << sh;
    s32 lo = 1 << sh;
    s32 i, j;
    for (i = 0; i < 12; i++) {
        u32 bits = *src;
        for (j = 0; j < 11; j++) {
            if (bits & 0x8000) {
                if (j & 1) {
                    dst[i * 8 + (j >> 1)] |= hi;
                } else {
                    dst[i * 8 + (j >> 1)] |= lo;
                }
            }
            bits <<= 1;
        }
        src++;
    }
}

extern u8 D_800E39E0_d66 asm("D_800E39E0");
extern u8 D_800E3A1A_d66 asm("D_800E3A1A");
extern u8 D_800E41D8_d66 asm("D_800E41D8");
extern u8 D_800E41D3_d66 asm("D_800E41D3");
extern u8 D_800E41D9_d66 asm("D_800E41D9");
extern u8 D_800E5049_d66 asm("D_800E5049");
extern u8 D_800E5460_d66 asm("D_800E5460");
extern u8 D_800E41D2_d66 asm("D_800E41D2");
extern u8 D_800E41A4_d66 asm("D_800E41A4");
extern u16 D_800E5620_d66 asm("D_800E5620");
extern u8 D_800E3A08_d66 asm("D_800E3A08");
extern u32 D_800E411C_d66 asm("D_800E411C");
s32 func_800CF2E8();
s32 func_800CF354(void);
void func_800D4A10();
void func_800D664C(void) {
    if (D_800E3A08_d66 == 0 && func_800CF2E8() == 0 && func_800CF354() == 0 && !((D_800E411C_d66 >> 1) & 1) && D_800E39E0_d66 == 0 && D_800E3A1A_d66 == 0 && D_800E41D8_d66 == 0 && D_800E41D3_d66 == 0 && D_800E41D9_d66 == 0 && D_800E5049_d66 == 0 && D_800E5460_d66 == 0 && D_800E41D2_d66 == 0 && D_800E41A4_d66 == 0 && (D_800E5620_d66 & 0x80)) {
        func_800D4A10(4, 0, 0x28, 0x78, 0x14, 6, 0x280, 0x4E, 0, 0, 0xF0, 0x28, 0x78, 0xFF, 0, 0, 0);
    }
}

extern s32 D_800E1E50;
void func_80029F58(s32);
void func_800D67B0(void) {
    if (D_800E1E50 != 0) {
        func_80029F58(D_800E1E50);
    }
}

extern s32 D_800E1E50;
extern u8 D_8006B47A;
extern s32 D_800E576C;
extern s16 D_1F800010;
void func_8002A200(s32, s32);
void func_800D67DC(void) {
    s32 tag = 0x61326F6D;
    s32 p;
    D_800E1E50 = 0;
    if (D_8006B47A == 1) {
        tag = 0x61316F6D;
    }
    p = func_80041F0C(0x10, tag + (D_800E576C << 24));
    D_800E1E50 = p;
    if (p != 0) {
        D_1F800010 = 4;
        func_8002A200(func_80041F6C(p), *(s32 *)(p + 4));
    }
}

s32 func_8003BE00(s32, void (*)(s32));
void func_8002A300(s32);
void func_800D686C(void) {
    s32 p = 0;
    if (D_800E1E50 != 0) {
        D_1F800010 = 4;
        while ((p = func_8003BE00(p, func_8002A300)) != 0) {
            if (*(s32 *)(p + 4) == func_80041F6C(D_800E1E50)) {
                func_8002A300(p);
            }
        }
    }
}

void DrawSync(s32);
void func_800D6900(void) {
    DrawSync(0);
    VSync(0);
}

typedef struct { s32 a[8]; } B800D6928;
typedef struct { u8 p[0x20]; s32 f20; u8 q[0x10]; B800D6928 b; } S800E2508_b;
extern S800E2508_b D_800E2508_b asm("D_800E2508");
extern s32 D_800E6804;
extern B800D6928 D_800E6708;
void func_80033074(s32);
void func_800D6928(void) {
    S800E2508_b *s = &D_800E2508_b;
    s32 v = D_800E6804;
    s->b = D_800E6708;
    s->f20 = v;
    func_800267A4(v);
    func_80033074(s->f20);
}

typedef struct { u8 p0[0x20]; s32 f20; u8 p1[0x28 - 0x24]; s16 h28; u8 p2[0x2E - 0x2A]; s16 h2E; s16 h30; } E_d69;
typedef struct { u8 p0[8]; s16 h8; s16 hA; u8 p1[0x5C - 0xC]; s16 h5C; u8 p2[0x6D - 0x5E]; u8 b6D; u8 p3[0x4090 - 0x6E]; } V_d69;
typedef struct { u16 h0; u16 h2; } P_d69;
extern u8 D_800E41B4_d69 asm("D_800E41B4");
extern E_d69 D_800E5760_d69 asm("D_800E5760");
extern s16 D_1F800010_d69 asm("D_1F800010");
extern s32 D_800E673C_d69 asm("D_800E673C");
extern s32 D_800E6728_d69 asm("D_800E6728");
extern s16 D_800E5788_d69 asm("D_800E5788");
extern s32 D_800E1E58_d69 asm("D_800E1E58");
extern s32 D_800E1E54_d69 asm("D_800E1E54");
extern s16 D_800E14C0_d69 asm("D_800E14C0");
extern V_d69 D_8007EE88_d69[] asm("D_8007EE88");
extern s32 D_800E3A44_d69 asm("D_800E3A44");
extern P_d69 *D_800E39E4_d69 asm("D_800E39E4");
s32 func_800D69B0(s32 mode) {
    s32 s;
    s32 w;
    s32 unused[2];
    if (D_800E41B4_d69 == 0) {
        return;
    }
    switch (mode) {
    case 0:
        if (D_800E5760_d69.h28 != 1) {
            return;
        }
        if (D_1F800010_d69) {
            func_800DB70C();
        }
        func_800D6928();
        if (D_800E5760_d69.h2E) {
            func_800DAB50(D_800E5760_d69.h30, 0, 0, 0x140, 0);
            D_800E5760_d69.h2E = 0;
        } else if ((D_800E673C_d69 & 1) && !(D_800E6728_d69 < D_800E5760_d69.f20 - 8)) {
            func_800DAB50(0, 0, 0, 0x140, 0);
        }
        break;
    case 3:
        s = D_800E5788_d69;
        if (s != 1) {
            return;
        }
        if (D_800E1E58_d69) {
            w = 0x1E0;
        } else {
            w = 0x140;
        }
        D_800E14C0_d69 = w;
        if (D_800E1E54_d69 == 0) {
            D_8007EE88_d69[D_800E3A44_d69].b6D = D_800E673C_d69 & 1;
            SetDefDrawEnv(&D_8007EE88_d69[D_800E3A44_d69], w * D_800E3A44_d69, 0, 0x140, 0xE0);
            D_8007EE88_d69[D_800E3A44_d69].h8 = D_800E39E4_d69->h0 + w * D_800E3A44_d69;
            D_8007EE88_d69[D_800E3A44_d69].hA = D_800E39E4_d69->h2;
            D_8007EE88_d69[D_800E3A44_d69].h5C = (s - D_800E3A44_d69) * w;
        } else {
            D_800E1E54_d69--;
        }
        break;
    }
}

typedef struct { s16 x; s16 y; s16 w; s16 h; } R800D6BD4;
void ClearImage(R800D6BD4 *, s32, s32, s32);
void func_800D6BD4(s32 x, s32 y, s32 w, s32 h) {
    R800D6BD4 r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
}

typedef struct { s16 x; s16 y; s16 w; s16 h; } R800D6C18;
void MoveImage(R800D6C18 *, s32, s32);
void func_800D6C18(s32 x, s32 y, s32 w, s32 h, s32 dx, s32 dy) {
    R800D6C18 r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    MoveImage(&r, dx, dy);
    DrawSync(0);
}

typedef struct { s16 x; s16 y; s16 w; s16 h; } R800D6C58;
void StoreImage(R800D6C58 *, void *);
void LoadImage(R800D6C58 *, void *);
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p) {
    R800D6C58 r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    StoreImage(&r, p);
    DrawSync(0);
}

void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p) {
    R800D6C58 r;
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, p);
    DrawSync(0);
}

extern u16 D_800E5784;
void func_8004582C(s32);
void func_800D6CD0(void) {
    if (D_800E5784 == 0) {
        func_8004582C(2);
    } else {
        func_8004582C(3);
    }
}

extern s32 D_800E65C0;
extern u32 D_800E65C4;
extern u32 *D_800E65C8;
u32 func_800D6D04(void) {
    s32 n = D_800E65C0;
    u32 v;
    u32 r;
    if (!(n & 3)) {
        D_800E65C4 = *D_800E65C8++;
    }
    v = D_800E65C4;
    D_800E65C0 = n + 1;
    r = v & 0xFF;
    D_800E65C4 = v >> 8;
    if (r != 0) {
        r >>= 3;
    }
    return r;
}

typedef struct { s16 x; s16 y; s16 w; s16 h; } R_d6d;
typedef struct { u32 tag; u32 code[2]; } STP_d6d;
extern u32 *D_800E65C8_d6d asm("D_800E65C8");
extern u32 *D_800E65CC_d6d asm("D_800E65CC");
extern s32 D_800E65C0_d6d asm("D_800E65C0");
void SetDrawStp(); void DrawPrim(); u32 func_800D6D04();
void func_800D6D68(void) {
    R_d6d r;
    STP_d6d stp;
    u32 *a;
    u32 *b;
    s32 i;
    s32 j;
    SetDrawStp(&stp, 0);
    DrawPrim(&stp);
    DrawSync(0);
    a = (u32 *)func_8003D8F4(0xA800, 0, 2);
    b = (u32 *)func_8003D8F4(0x7000, 0, 2);
    for (i = 0; i < 5; i++) {
        r.x = i * 0x60 + 0x1E0;
        r.y = 0;
        r.w = 0x60;
        r.h = 0xE0;
        StoreImage((void *)&r, a);
        DrawSync(0);
        D_800E65C8_d6d = a;
        D_800E65CC_d6d = b;
        D_800E65C0_d6d = 0;
        for (j = 0; j < 0x1C00; j++) {
            u32 v = func_800D6D04();
            v |= func_800D6D04() << 5;
            v |= func_800D6D04() << 10;
            v |= func_800D6D04() << 16;
            v |= func_800D6D04() << 21;
            v |= func_800D6D04() << 26;
            *D_800E65CC_d6d = v;
            D_800E65CC_d6d++;
        }
        r.x = i << 6;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        LoadImage((void *)&r, b);
        DrawSync(0);
    }
    func_8003D504((s32)a);
    func_8003D504((s32)b);
}

typedef struct { s16 x, y, w, h; } Rc_h6F08;
typedef struct { s32 w[8]; } W8_h6F08;
typedef struct { u8 p[0x20]; s32 w20; u8 p1[0x10]; W8_h6F08 s34; } Es_h6F08;
typedef struct { s32 w0, w4, w8, wC; u16 h10, h12, h14, h16; s32 w18, w1C, w20, w24; } Gx_h6F08;
typedef struct { s32 w0, w4, w8, wC; s16 h10, h12, h14, h16; s32 w18, w1C, w20; u16 h24; s16 h26, h28, h2A; u16 h2C, h2E, h30; s16 h32, h34, h36; } Gs_h6F08;
typedef struct { u8 p[0x6CC]; s32 w6CC; } Sc_h6F08;
typedef struct { u8 p[0x5C]; Rc_h6F08 r5C; u8 p1[9]; u8 b6D; u8 p2[0x4090 - 0x6E]; } Vb_h6F08;
extern void func_800D6900_h6F08(void) asm("func_800D6900");
extern void func_8004B138_h6F08(s32) asm("func_8004B138");
extern void func_8004B16C_h6F08(s32) asm("func_8004B16C");
extern void func_800D6CD0_h6F08(void) asm("func_800D6CD0");
extern void func_800D6C58_h6F08(s32, s32, s32, s32, void *) asm("func_800D6C58");
extern void func_800D6C94_h6F08(s32, s32, s32, s32, void *) asm("func_800D6C94");
extern void func_800DA9BC_h6F08(void) asm("func_800DA9BC");
extern void func_800DB300_h6F08(s32, s32, u16, u16, s32, u16, s32, u16, u16, u16, u16, u16, s32) asm("func_800DB300");
extern void func_800D67DC_h6F08(void) asm("func_800D67DC");
extern s32 VSync_h6F08(s32) asm("VSync");
extern void func_800A77C4_h6F08(void) asm("func_800A77C4");
extern void func_8004AFC4_h6F08(s32, s32) asm("func_8004AFC4");
extern void func_800DAB50_h6F08(s32, s32, s32, s32, s32) asm("func_800DAB50");
extern void func_800DBEE0_h6F08(void) asm("func_800DBEE0");
extern void func_800A748C_h6F08(void) asm("func_800A748C");
extern void func_800A5188_h6F08(void) asm("func_800A5188");
extern void MoveImage_h6F08(Rc_h6F08 *, s32, s32) asm("MoveImage");
extern void MoveImage2_h6F08(Rc_h6F08 *, s32, s32) asm("MoveImage2");
extern void ClearImage_h6F08(Rc_h6F08 *, s32, s32, s32) asm("ClearImage");
extern void func_8003CCB0_h6F08(void) asm("func_8003CCB0");
extern void func_800DB70C_h6F08(void) asm("func_800DB70C");
extern void func_800D686C_h6F08(void) asm("func_800D686C");
extern void func_8002B6C0_h6F08(void) asm("func_8002B6C0");
extern void func_800A71F0_h6F08(void) asm("func_800A71F0");
extern void DrawSync_h6F08(s32) asm("DrawSync");
extern void func_8004A26C_h6F08(s32, s32) asm("func_8004A26C");
extern void func_8003CB78_h6F08(s32, s32) asm("func_8003CB78");
extern void func_800A7164_h6F08(void) asm("func_800A7164");
extern void func_800D67B0_h6F08(void) asm("func_800D67B0");
extern void func_8003F63C_h6F08(void) asm("func_8003F63C");
extern void PutDispEnv_h6F08(Rc_h6F08 *) asm("PutDispEnv");
extern void func_800D6D68_h6F08(void) asm("func_800D6D68");
extern void func_800B5B98_h6F08(s32, s32) asm("func_800B5B98");
extern s32 func_800A565C_h6F08(s32) asm("func_800A565C");
extern void func_8001B0F8_h6F08(s32) asm("func_8001B0F8");
extern void func_800D8FB4_h6F08(s32, s32, s32) asm("func_800D8FB4");
extern void func_800AA3C8_h6F08(void) asm("func_800AA3C8");
extern void func_800AD420_h6F08(s32) asm("func_800AD420");
extern void func_800AD3C0_h6F08(s32) asm("func_800AD3C0");
extern void func_8004582C_h6F08(s32) asm("func_8004582C");
extern void func_800267A4_h6F08(s32) asm("func_800267A4");
extern void func_80033074_h6F08(s32) asm("func_80033074");
extern Es_h6F08 D_800E2508_h6F08 asm("D_800E2508");
extern W8_h6F08 D_800E6708_h6F08 asm("D_800E6708");
extern Gs_h6F08 D_800E5760_h6F08 asm("D_800E5760");
extern Sc_h6F08 D_800E3A50_h6F08 asm("D_800E3A50");
extern s32 D_800E6728_h6F08 asm("D_800E6728");
extern s32 D_800E6804_h6F08 asm("D_800E6804");
extern s32 D_800E673C_h6F08 asm("D_800E673C");
extern s32 D_800E1E58_h6F08 asm("D_800E1E58");
extern s32 D_800E1E54_h6F08 asm("D_800E1E54");
extern u8 D_800E41B4_h6F08 asm("D_800E41B4");
extern u8 D_800E418D_h6F08 asm("D_800E418D");
extern u8 D_80076698_h6F08[] asm("D_80076698");
extern s16 D_1F800010_h6F08 asm("D_1F800010");
extern s32 D_8007EE10_h6F08 asm("D_8007EE10");
extern u8 D_8006B3F4_h6F08 asm("D_8006B3F4");
extern u16 D_800E5620_h6F08 asm("D_800E5620");
extern s32 D_800E3A44_h6F08 asm("D_800E3A44");
extern s16 D_800E14C0_h6F08 asm("D_800E14C0");
extern volatile s32 D_800E66F8_h6F08 asm("D_800E66F8");
extern s32 D_800E6760_h6F08 asm("D_800E6760");
extern u16 D_8007E9F0_h6F08 asm("D_8007E9F0");
extern s32 D_8007E6E8_h6F08 asm("D_8007E6E8");
extern Vb_h6F08 D_8007EE88_h6F08[] asm("D_8007EE88");
extern Vb_h6F08 *D_80086FB4_h6F08 asm("D_80086FB4");
extern u8 D_800E39E8_h6F08 asm("D_800E39E8");
extern u8 D_800E3A19_h6F08 asm("D_800E3A19");
extern s32 D_800724FC_h6F08 asm("D_800724FC");
extern s16 D_800E3D50_h6F08 asm("D_800E3D50");
void func_800D6F08(void) {
    Rc_h6F08 r;
    W8_h6F08 save;
    s32 old;
    s32 flag;
    s32 cnt;

    func_800D6900_h6F08();
    func_8004B138_h6F08(0x20);
    flag = 0;
    cnt = 8;
    D_800E6728_h6F08 = 0;
    D_800E6804_h6F08 = D_800E2508_h6F08.w20;
    save = D_800E2508_h6F08.s34;
    D_800E6708_h6F08 = D_800E2508_h6F08.s34;
    D_800E5760_h6F08.h26 = 0;
    old = D_800E2508_h6F08.w20;
    func_800D6CD0_h6F08();
    D_800E673C_h6F08 = 1;
    D_800E1E58_h6F08 = 0;
    if (D_800E5760_h6F08.h34 != 0) {
        D_800E5760_h6F08.h2C |= 8;
    }
    switch (D_800E5760_h6F08.h28) {
    case 1:
            D_800E673C_h6F08 = 0;
            D_800E5760_h6F08.h2A = 0;
            func_800D6900_h6F08();
            func_800D6C58_h6F08(0x380, 0, 0x40, 0x100, D_80076698_h6F08);
            D_800E5760_h6F08.h10 = 0;
            D_800E5760_h6F08.h12 = 0;
            D_800E5760_h6F08.h14 = 0x140;
            D_800E5760_h6F08.h16 = 0;
            func_800DA9BC_h6F08();
            func_800D6CD0_h6F08();
            D_800E1E58_h6F08 = 1;
            func_800DB300_h6F08(D_800E5760_h6F08.w8 + 2, D_800E5760_h6F08.w18, D_800E5760_h6F08.w1C, D_800E5760_h6F08.w20, 1, D_800E5760_h6F08.h24, D_800E5760_h6F08.h2A, D_800E5760_h6F08.h26, D_800E5760_h6F08.h10, D_800E5760_h6F08.h12, D_800E5760_h6F08.h14, D_800E5760_h6F08.h16, D_800E5760_h6F08.h36);
            D_800E41B4_h6F08 = 1;
            D_800E1E54_h6F08 = 1;
            func_800D67DC_h6F08();
            if (!(D_800E5760_h6F08.h2C & 0x40)) {
                D_800E3A50_h6F08.w6CC |= 0x20;
            } else {
                D_800E3A50_h6F08.w6CC &= ~0x20;
            }
            if (!(D_800E5760_h6F08.h2C & 4)) {
                D_800E418D_h6F08 = 1;
            } else {
                D_800E418D_h6F08 = 0;
            }
            D_1F800010_h6F08 = -1;
            do {
                D_8007EE10_h6F08 = VSync_h6F08(-1) - 4;
                func_800A77C4_h6F08();
                if (flag != 0) {
                    if (cnt != 0) {
                        cnt--;
                    } else {
                        D_800E5760_h6F08.h32 = 1;
                    }
                }
                if (((D_800E5760_h6F08.h2C & 0x200) || D_8006B3F4_h6F08) && D_800E5620_h6F08 != 0 && flag == 0) {
                    flag = 1;
                    func_8004AFC4_h6F08(0x14, 0);
                }
                if (D_800E5760_h6F08.h32 != 0) {
                    if (!(D_800E673C_h6F08 & 1)) {
                        func_800A77C4_h6F08();
                        break;
                    }
                    func_800DAB50_h6F08(0, 0, 0, 0x140, 0);
                }
            } while (D_800E6728_h6F08 < D_800E5760_h6F08.w20 - 2);
            func_800D6900_h6F08();
            func_800DBEE0_h6F08();
            func_800D6900_h6F08();
            if (D_800E1E58_h6F08 != 0) {
                r.x = 0;
                r.y = 0;
                r.w = 0x3C0;
                r.h = 0xE0;
            } else {
                r.x = 0;
                r.y = 0;
                r.w = 0x280;
                r.h = 0xE0;
            }
            func_800D6900_h6F08();
            D_800E3A44_h6F08 = 0;
            func_800A748C_h6F08();
            D_800E14C0_h6F08 = 0x140;
            func_800A5188_h6F08();
            r.x = 0;
            r.y = 0;
            r.w = 0x140;
            r.h = 0xE0;
            MoveImage_h6F08(&r, 0x140, 0);
            func_800D6C94_h6F08(0x380, 0, 0x40, 0x100, D_80076698_h6F08);
            D_800E41B4_h6F08 = 0;
            D_800E418D_h6F08 = 0;
            D_800E3A50_h6F08.w6CC &= ~0x20;
            func_8004B16C_h6F08(0x20);
        break;
    case 0:
        func_800D6C58_h6F08(0x380, 0, 0x40, 0x100, D_80076698_h6F08);
        func_8003CCB0_h6F08();
        D_800E5760_h6F08.h10 = 0x140;
        D_800E5760_h6F08.h12 = 0;
        D_800E5760_h6F08.h14 = 0;
        D_800E5760_h6F08.h16 = 0;
        D_800E1E58_h6F08 = 1;
        D_800E5760_h6F08.h2A = 1;
        func_800DA9BC_h6F08();
        D_1F800010_h6F08 = -1;
        func_800D67DC_h6F08();
        func_800DB300_h6F08(D_800E5760_h6F08.w8 + 2, D_800E5760_h6F08.w18, D_800E5760_h6F08.w1C, D_800E5760_h6F08.w20, 1, D_800E5760_h6F08.h24, D_800E5760_h6F08.h2A, D_800E5760_h6F08.h26, D_800E5760_h6F08.h10, D_800E5760_h6F08.h12, D_800E5760_h6F08.h14, D_800E5760_h6F08.h16, D_800E5760_h6F08.h36);
        while (1) {
            func_800DB70C_h6F08();
            if (D_800E6760_h6F08 != 2) {
                func_800D686C_h6F08();
            }
            func_8002B6C0_h6F08();
            func_800A71F0_h6F08();
            DrawSync_h6F08(0);
            D_800E66F8_h6F08 = 1;
            while (D_800E66F8_h6F08 != 0) {
            }
            if (flag != 0) {
                if (cnt == 0) {
                    break;
                }
                cnt--;
            }
            if (((D_800E5760_h6F08.h2C & 0x200) || D_8006B3F4_h6F08) && D_800E5620_h6F08 != 0 && flag == 0) {
                flag = 1;
                func_8004AFC4_h6F08(0x14, 0);
            }
            if (D_800E6728_h6F08 >= D_800E5760_h6F08.w20 - 2) {
                break;
            }
            if ((D_8007E9F0_h6F08 & 0x90F) == 0x90F) {
                func_8004B16C_h6F08(0);
                func_800D6900_h6F08();
                func_8004A26C_h6F08(0, 0xFFFFFF);
                func_800DBEE0_h6F08();
                func_8003CB78_h6F08(0x1C000, 0);
                func_800A7164_h6F08();
                func_800D6900_h6F08();
                func_800D67B0_h6F08();
                func_8003F63C_h6F08();
            }
        }
        func_800D6900_h6F08();
        func_800DBEE0_h6F08();
        if (D_8007E6E8_h6F08 == 8) {
            func_8003CB78_h6F08(0x20000, 0);
        } else {
            func_8003CB78_h6F08(0x1C000, 0);
        }
        func_800D6900_h6F08();
        if (!(D_800E5760_h6F08.h2C & 8)) {
            func_8004B16C_h6F08(0x20);
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
            ClearImage_h6F08(&r, 0, 0, 0);
            func_800D6900_h6F08();
            func_800A5188_h6F08();
            func_800D6C94_h6F08(0x380, 0, 0x40, 0x100, D_80076698_h6F08);
        } else {
            if (D_800E3A44_h6F08 == 1) {
                r.x = 0;
                r.y = 0;
                r.w = 0x1E0;
                r.h = 0xE0;
                MoveImage2_h6F08(&r, 0x1E0, 0);
                func_800D6900_h6F08();
                func_800A748C_h6F08();
                D_8007EE88_h6F08[D_800E3A44_h6F08].b6D = D_800E673C_h6F08 & 1;
                D_8007EE88_h6F08[D_800E3A44_h6F08].r5C.x = ((D_800E3A44_h6F08 + 1) & 1) * 480;
                PutDispEnv_h6F08(&D_80086FB4_h6F08->r5C);
            }
            func_800D6D68_h6F08();
            func_800D6900_h6F08();
            func_800A748C_h6F08();
            func_800D6900_h6F08();
            func_800A5188_h6F08();
            r.x = 0;
            r.y = 0;
            r.w = 0x140;
            r.h = 0xE0;
            MoveImage2_h6F08(&r, 0x140, 0);
            MoveImage2_h6F08(&r, 0x280, 0);
            if (D_800E5760_h6F08.h34 != 0) {
                func_8004B16C_h6F08(0);
                func_800D6900_h6F08();
                func_8004A26C_h6F08(0, 0xFFFFFF);
                func_800B5B98_h6F08(8, D_8007E6E8_h6F08);
                D_800E39E8_h6F08 = 1;
                D_8007E6E8_h6F08 = D_800E5760_h6F08.w0;
                D_800E3A19_h6F08 = D_800E5760_h6F08.w4;
                func_800B5B98_h6F08(2, D_800E5760_h6F08.w4);
                while (func_800A565C_h6F08(D_8007E6E8_h6F08) != 0) {
                }
                func_8001B0F8_h6F08(1);
                func_800D8FB4_h6F08(1, 1, 0xA0);
                D_800724FC_h6F08 = 1;
                D_800E3D50_h6F08 = 0;
                func_800AA3C8_h6F08();
            } else {
                func_8004B16C_h6F08(0x20);
                func_8001B0F8_h6F08(1);
                func_800D8FB4_h6F08(1, 1, 0x60);
                D_800724FC_h6F08 = 1;
                func_800AD420_h6F08(0);
                func_800AD3C0_h6F08(0x60);
            }
        }
        break;
    default:
        func_8004B16C_h6F08(0x20);
        break;
    }
    func_800D6900_h6F08();
    func_800D67B0_h6F08();
    func_800A7164_h6F08();
    func_8004582C_h6F08(5);
    D_800E2508_h6F08.s34 = save;
    D_800E2508_h6F08.w20 = old;
    func_800267A4_h6F08(old);
    func_80033074_h6F08(D_800E2508_h6F08.w20);
}

s32 func_8004A33C(s32);
s32 func_8004A2D4(void);
void func_8004A628(s32, s32, s32, s32);
void func_800D78BC(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (func_8004A33C(1 << (i + 8)) == 0) {
            D_80072530[i].a = 0xFF;
            D_80072530[i].b = 0;
        }
    }
    func_8004A628(0, func_8004A2D4(), 0x20, 0);
}

typedef struct { s16 a; s16 b; s16 c; s16 d; } S80072530b;
extern S80072530b D_80072530_b[] asm("D_80072530");
s32 func_8004A2D4(void);
void func_800AB5A8(s32, s32, s32, s32);
void func_800D794C(void) {
    s32 i;
    func_8004A26C(0, func_8004A2D4());
    for (i = 0; i < 8; i++) {
        if (D_80072530_b[i].a != 0xFF) {
            func_800AB5A8(D_80072530_b[i].a, 1 << (i + 8), D_80072530_b[i].c, D_80072530_b[i].b);
        }
    }
}

void func_8004A628(s32, s32, s32, s32);
void func_800D79C0(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (D_80072530_b[i].a != 0xFF) {
            func_8004A628(0, 1 << (i + 8), 0x1E, D_80072530_b[i].b);
        }
    }
}

typedef struct { u8 p0[0xD8]; s32 fD8; s32 fDC; s16 hE0; u8 p1[0xF4 - 0xE2]; s16 hF4; u8 p2[0x254 - 0xF6]; s32 f254; u8 p3[0x270 - 0x258]; u32 f270; u32 f274; } A_d7a;
typedef struct { u8 p[0x70]; s32 n; A_d7a *a; } S_d7a;
extern S_d7a D_800E2508_d7a asm("D_800E2508");
void func_800D7A34(void) {
    s32 i;
    for (i = 0; i < D_800E2508_d7a.n; i++) {
        if ((D_800E2508_d7a.a[i].f270 >> 12) & 1) {
            func_8009635C(D_800E2508_d7a.a[i].fD8, func_800B74B0((u8 *)&D_800E2508_d7a.a[i], D_800E2508_d7a.a[i].hE0), 0);
            func_80096888(D_800E2508_d7a.a[i].fD8);
            func_80097800(D_800E2508_d7a.a[i].fD8);
            if (D_800E2508_d7a.a[i].hE0 & 0x80) {
                D_800E2508_d7a.a[i].hE0 = 1;
            }
            D_800E2508_d7a.a[i].hF4 = D_800E2508_d7a.a[i].hE0;
            D_800E2508_d7a.a[i].f274 |= 0x100;
            D_800E2508_d7a.a[i].f270 &= ~0x1000;
            if ((D_800E2508_d7a.a[i].f270 >> 11) & 1) {
                func_8009635C(D_800E2508_d7a.a[i].fDC, func_800B74B0((u8 *)&D_800E2508_d7a.a[i], D_800E2508_d7a.a[i].hE0), 0);
                func_80096888(D_800E2508_d7a.a[i].fDC);
                func_80097800(D_800E2508_d7a.a[i].fDC);
            }
            func_8003D504(D_800E2508_d7a.a[i].f254);
        }
    }
}

typedef struct { u8 b[0x800]; } B800_h7C10;
typedef struct { u8 b[0x200]; } B200_h7C10;
typedef struct { u8 b[0xA00]; } BA00_h7C10;
typedef struct { u8 b[0x6D0]; } B6D0_h7C10;
typedef struct { u8 b[0x120]; } B120_h7C10;
typedef struct { u8 b[0x4]; } B4_h7C10;
typedef struct { u8 b[0x278]; } B278_h7C10;
typedef struct { u8 p[0x70]; s32 w70; B278_h7C10 *w74; u8 p1[0x20]; void *w98; s16 h9C, h9E; } Mh_h7C10;
extern void *memcpy_h7C10(void *, void *, u32) asm("memcpy");
extern void func_800D7A34_h7C10(void) asm("func_800D7A34");
extern u8 *D_800E65F0_h7C10 asm("D_800E65F0");
extern u8 D_80076698_h7C10[] asm("D_80076698");
extern B800_h7C10 D_800E57A0_h7C10 asm("D_800E57A0");
extern B200_h7C10 *D_800E256C_h7C10 asm("D_800E256C");
extern Mh_h7C10 D_800E2508_h7C10 asm("D_800E2508");
extern BA00_h7C10 D_800E25B0_h7C10 asm("D_800E25B0");
extern BA00_h7C10 D_800E2FB0_h7C10 asm("D_800E2FB0");
extern B6D0_h7C10 D_800E3A50_h7C10 asm("D_800E3A50");
extern B120_h7C10 D_800E5638_h7C10 asm("D_800E5638");
extern B4_h7C10 D_800E41B0_h7C10 asm("D_800E41B0");
extern u8 D_8006417C_h7C10 asm("D_8006417C");
/* Save the field's state, so that it can be restored after a battle or menu. */
void func_800D7C10(void) {
    s32 i;

    D_800E65F0_h7C10 = D_80076698_h7C10;
    __builtin_memcpy(D_800E65F0_h7C10, &D_800E57A0_h7C10, sizeof(B800_h7C10));
    D_800E65F0_h7C10 += sizeof(B800_h7C10);
    __builtin_memcpy(D_800E65F0_h7C10, D_800E256C_h7C10, sizeof(B200_h7C10));
    D_800E65F0_h7C10 += sizeof(B200_h7C10);
    memcpy_h7C10(D_800E65F0_h7C10, D_800E2508_h7C10.w98, D_800E2508_h7C10.h9E * 12);
    D_800E65F0_h7C10 += D_800E2508_h7C10.h9E * 12;
    __builtin_memcpy(D_800E65F0_h7C10, &D_800E25B0_h7C10, sizeof(BA00_h7C10));
    D_800E65F0_h7C10 += sizeof(BA00_h7C10);
    __builtin_memcpy(D_800E65F0_h7C10, &D_800E2FB0_h7C10, sizeof(BA00_h7C10));
    D_800E65F0_h7C10 += sizeof(BA00_h7C10);
    __builtin_memcpy(D_800E65F0_h7C10, &D_800E3A50_h7C10, sizeof(B6D0_h7C10));
    D_800E65F0_h7C10 += sizeof(B6D0_h7C10);
    __builtin_memcpy(D_800E65F0_h7C10, &D_800E5638_h7C10, sizeof(B120_h7C10));
    D_800E65F0_h7C10 += sizeof(B120_h7C10);
    __builtin_memcpy(D_800E65F0_h7C10, &D_800E41B0_h7C10, sizeof(B4_h7C10));
    D_800E65F0_h7C10 += sizeof(B4_h7C10);
    func_800D7A34_h7C10();
    for (i = 0; i < D_800E2508_h7C10.w70; i++) {
        s32 o = i * sizeof(B278_h7C10);
        B278_h7C10 *src = (B278_h7C10 *)(o + (s32)D_800E2508_h7C10.w74);

        __builtin_memcpy(D_800E65F0_h7C10, src, sizeof(B278_h7C10));
        D_800E65F0_h7C10 += sizeof(B278_h7C10);
    }
    D_8006417C_h7C10 = 1;
}

typedef struct { u8 p[0xD8]; s32 fD8; s32 fDC; u8 q[0x254 - 0xE0]; s32 f254; u8 r[0x270 - 0x258]; u32 lo:12; u32 b12:1; u32 hi:19; u8 s[0x278 - 0x274]; } A_d81;
typedef struct { u8 p[0x74]; A_d81 *a; } S_d81;
extern A_d81 *D_800E257C_d81 asm("D_800E257C");
extern S_d81 D_800E2508_d81 asm("D_800E2508");
extern A_d81 *D_1F800004_d81 asm("D_1F800004");
extern u8 D_800E546C_d81 asm("D_800E546C");
extern s32 D_800E6478;
extern s32 D_800E6474_d81 asm("D_800E6474");
void func_800CED44(s32);
void func_800D81DC(s32 script) {
    A_d81 save;
    A_d81 *a = D_800E257C_d81;
    s32 f254 = a->f254;
    s32 fD8 = a->fD8;
    s32 fDC = a->fDC;
    s32 bit = a->b12;
    save = *a;
    D_800E6478 = 0;
    D_800E6474_d81 = 0;
    D_800E546C_d81 = 1;
    D_1F800004_d81 = D_800E2508_d81.a;
    *(s32 *)((u8 *)D_1F800004_d81 + 0x228) = func_800B5AD0(0, script);
    func_800CED44(0xFFFF);
    D_800E546C_d81 = 0;
    *D_800E2508_d81.a = save;
    D_800E2508_d81.a->fD8 = fD8;
    D_800E2508_d81.a->fDC = fDC;
    D_800E2508_d81.a->b12 = bit;
    D_800E2508_d81.a->f254 = f254;
}

typedef struct { u16 h[0x400]; } B8_h8378;
typedef struct { u8 b[0x200]; } B2_h8378;
typedef struct { u8 b[0xA00]; } BA_h8378;
typedef struct { u8 b[4]; } B4_h8378;
typedef struct { u8 r, g, b, c; } Cl_h8378;
typedef struct { u8 p[0x6C]; Cl_h8378 c[0x199]; } B6_h8378;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[0xC]; } Tt_h8378;
typedef struct { Tt_h8378 t[9]; } T9_h8378;
typedef struct { u8 p[0x2310]; u16 h2310[0x200]; } Gg_h8378;
typedef struct { u8 p[0x100]; s32 w100; } Md_h8378;
typedef struct { u8 p[0x38]; s32 w38; u8 p1[0x9C]; Md_h8378 *wD8, *wDC; u8 p2[0x14]; s16 hF4; u8 p3[0x15E]; s32 w254; u8 p4[0x18]; u32 b0 : 11; u32 b11 : 1; u32 b12 : 1; u32 b13 : 19; s32 w274; } Ob_h8378;
typedef struct { u8 p[0x10]; u8 r0, g0, b0, c0; u8 p1[0x18]; u8 r1, g1, b1, c1; u8 p2[8]; } Pr_h8378;
typedef struct { u8 p[0x6C]; Pr_h8378 *w6C; s32 w70; Ob_h8378 *w74; s32 w78; u16 *w7C; s32 w80; u16 *w84; u8 p1[0x10]; void *w98; u16 h9C; s16 h9E; } Es_h8378;
extern u8 D_8006417C_h8378 asm("D_8006417C");
extern u8 *D_800E65F0_h8378 asm("D_800E65F0");
extern u8 D_80076698_h8378[] asm("D_80076698");
extern B8_h8378 D_800E57A0_h8378 asm("D_800E57A0");
extern Gg_h8378 D_8006EBC8_h8378 asm("D_8006EBC8");
extern B2_h8378 *D_800E256C_h8378 asm("D_800E256C");
extern Es_h8378 D_800E2508_h8378 asm("D_800E2508");
extern void *memcpy_h8378(void *, void *, s32) asm("memcpy");
extern BA_h8378 D_800E25B0_h8378 asm("D_800E25B0");
extern BA_h8378 D_800E2FB0_h8378 asm("D_800E2FB0");
extern B6_h8378 D_800E3A50_h8378 asm("D_800E3A50");
extern Tt_h8378 D_800E5638_h8378[9] asm("D_800E5638");
extern s32 D_800E41B0_h8378 asm("D_800E41B0");
extern s32 func_800B74B0_h8378(Ob_h8378 *, s32) asm("func_800B74B0");
extern void func_8009635C_h8378(Md_h8378 *, s32, s32) asm("func_8009635C");
extern void func_8009B0D8_h8378(Md_h8378 *, s32, s32) asm("func_8009B0D8");
extern u8 D_8006EBC1_h8378 asm("D_8006EBC1");
extern s16 D_800E3D4C_h8378 asm("D_800E3D4C");
extern void func_800B5B98_h8378(s32, s32) asm("func_800B5B98");
extern void func_800D794C_h8378(void) asm("func_800D794C");
extern void func_800D81DC_h8378(s32) asm("func_800D81DC");
extern s32 D_80072570_h8378 asm("D_80072570");
extern s32 D_8007E774_h8378 asm("D_8007E774");
extern u8 D_8007E7B9_h8378 asm("D_8007E7B9");
extern s32 D_8007257C_h8378 asm("D_8007257C");
extern u16 D_8007E7AA_h8378 asm("D_8007E7AA");
extern s32 D_80072574_h8378 asm("D_80072574");
extern void func_8001BF48_h8378(s32, s32, s32, s32) asm("func_8001BF48");
extern s32 func_8001B8B0_h8378(s32) asm("func_8001B8B0");
extern void func_800D6900_h8378(void) asm("func_800D6900");
extern s16 D_800E61F2_h8378 asm("D_800E61F2");
void func_800D8378(void) {
    s32 i, j;

    if (D_8006417C_h8378) {
    D_800E65F0_h8378 = D_80076698_h8378;
    __builtin_memcpy(&D_800E57A0_h8378, D_800E65F0_h8378, sizeof(B8_h8378));
    D_800E65F0_h8378 += sizeof(B8_h8378);
    for (i = 0; i < 24; i++) {
        D_800E57A0_h8378.h[i + 0x1E8] = D_8006EBC8_h8378.h2310[i + 0x1E8];
    }
    __builtin_memcpy(D_800E256C_h8378, D_800E65F0_h8378, sizeof(B2_h8378));
    D_800E65F0_h8378 += sizeof(B2_h8378);
    memcpy_h8378(D_800E2508_h8378.w98, D_800E65F0_h8378, D_800E2508_h8378.h9E * 12);
    D_800E65F0_h8378 += D_800E2508_h8378.h9E * 12;
    __builtin_memcpy(&D_800E25B0_h8378, D_800E65F0_h8378, sizeof(BA_h8378));
    D_800E65F0_h8378 += sizeof(BA_h8378);
    __builtin_memcpy(&D_800E2FB0_h8378, D_800E65F0_h8378, sizeof(BA_h8378));
    D_800E65F0_h8378 += sizeof(BA_h8378);
    __builtin_memcpy(&D_800E3A50_h8378, D_800E65F0_h8378, 0x6D0);
    D_800E65F0_h8378 += 0x6D0;
    __builtin_memcpy(D_800E5638_h8378, D_800E65F0_h8378, sizeof(T9_h8378));
    D_800E65F0_h8378 += sizeof(T9_h8378);
    __builtin_memcpy(&D_800E41B0_h8378, D_800E65F0_h8378, sizeof(B4_h8378));
    D_800E65F0_h8378 += sizeof(B4_h8378);
    for (i = 0; i < D_800E41B0_h8378; i++) {
        D_800E5638_h8378[i].h12 = 0;
    }
    for (i = 0; i < D_800E2508_h8378.w70; i++) {
        s32 n = i * sizeof(Ob_h8378);
        Ob_h8378 *o = (Ob_h8378 *)(n + (s32)D_800E2508_h8378.w74);
        u32 f = o->b12;
        s32 a = o->w254;
        Md_h8378 *b = o->wD8, *c = o->wDC;

        __builtin_memcpy(o, D_800E65F0_h8378, sizeof(Ob_h8378));
        D_800E2508_h8378.w74[i].wD8 = b;
        D_800E2508_h8378.w74[i].wDC = c;
        D_800E2508_h8378.w74[i].b12 = f;
        D_800E65F0_h8378 += sizeof(Ob_h8378);
        D_800E2508_h8378.w74[i].w254 = a;
    }
    for (i = 0; i < D_800E2508_h8378.w70; i++) {
        if (!(D_800E2508_h8378.w74[i].w38 & 0x4000)) {
            D_800E2508_h8378.w74[i].w274 |= 0x100;
            if (D_800E2508_h8378.w74[i].wD8->w100 == 0) {
                    func_8009635C_h8378(D_800E2508_h8378.w74[i].wD8, func_800B74B0_h8378(&D_800E2508_h8378.w74[i], D_800E2508_h8378.w74[i].hF4), 0);
                    if (D_800E2508_h8378.w74[i].b11) {
                        func_8009635C_h8378(D_800E2508_h8378.w74[i].wDC, func_800B74B0_h8378(&D_800E2508_h8378.w74[i], D_800E2508_h8378.w74[i].hF4), 0);
                    }
            } else {
                    func_8009B0D8_h8378(D_800E2508_h8378.w74[i].wD8, func_800B74B0_h8378(&D_800E2508_h8378.w74[i], D_800E2508_h8378.w74[i].hF4), 0);
                    if (D_800E2508_h8378.w74[i].b11) {
                        func_8009B0D8_h8378(D_800E2508_h8378.w74[i].wDC, func_800B74B0_h8378(&D_800E2508_h8378.w74[i], D_800E2508_h8378.w74[i].hF4), 0);
                    }
            }
        }
    }
    D_800E3D4C_h8378 = 1;
    func_800B5B98_h8378(0x32, D_8006EBC1_h8378);
    D_8006417C_h8378 = 0;
    func_800D794C_h8378();
    func_800D81DC_h8378(2);
    D_8007E774_h8378 = D_80072570_h8378;
    if (D_80072570_h8378 == -1) {
        D_8007E774_h8378 = 0xFF;
    } else {
        D_8007E7B9_h8378 = 1;
    }
    D_8007257C_h8378 = 1;
    if (!(D_8007E7AA_h8378 & 0x20)) {
        func_8001BF48_h8378(D_8007E774_h8378, 0, 0, D_80072574_h8378);
    }
    while (func_8001B8B0_h8378(1)) {
        func_800D6900_h8378();
    }
    for (i = 0; i < D_800E2508_h8378.h9C; i++) {
        u8 r = D_800E3A50_h8378.c[D_800E2508_h8378.w7C[i]].r;
        u8 g = D_800E3A50_h8378.c[D_800E2508_h8378.w7C[i]].g;
        u8 b = D_800E3A50_h8378.c[D_800E2508_h8378.w7C[i]].b;

        for (j = D_800E2508_h8378.w84[i]; j < D_800E2508_h8378.w84[i + 1]; j++) {
            D_800E2508_h8378.w6C[j].r0 = r;
            D_800E2508_h8378.w6C[j].g0 = g;
            D_800E2508_h8378.w6C[j].b0 = b;
            D_800E2508_h8378.w6C[j].r1 = r;
            D_800E2508_h8378.w6C[j].g1 = g;
            D_800E2508_h8378.w6C[j].b1 = b;
        }
    }
    D_800E61F2_h8378 = 0;
    }
}

u8 *func_8003D8F4(s32, s32, s32);
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p);
void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p);
void func_8003D504(s32);
void func_800D8D3C(s32 x, s32 y, s32 h) {
    u32 *p = (u32 *)func_8003D8F4(h << 7, 1, 2);
    u32 *q;
    s32 i;
    func_800D6C58(x, y, 0x40, h, p);
    q = p;
    for (i = 0; i < h << 5; i += 8) {
        q[0] |= 0x80008000;
        q[1] |= 0x80008000;
        q[2] |= 0x80008000;
        q[3] |= 0x80008000;
        q[4] |= 0x80008000;
        q[5] |= 0x80008000;
        q[6] |= 0x80008000;
        q[7] |= 0x80008000;
        q += 8;
    }
    func_800D6C94(x, y, 0x40, h, p);
    func_8003D504((s32)p);
}

typedef struct { u8 p[4]; u8 a; u8 b; u8 c; u8 r[33]; } E800E4A6Cb;
extern E800E4A6Cb D_800E4A6C_e[] asm("D_800E4A6C");
void func_800D8E58(u8 v, s32 k) {
    s32 i;
    for (i = 0; i < 5; i++) {
        ((E800E4A6Cb *)((u8 *)D_800E4A6C_e + k * 900 + i * 80))[D_800E3A44].a = v;
        ((E800E4A6Cb *)((u8 *)D_800E4A6C_e + k * 900 + i * 80))[D_800E3A44].b = v;
        ((E800E4A6Cb *)((u8 *)D_800E4A6C_e + k * 900 + i * 80))[D_800E3A44].c = v;
    }
}

typedef struct { s16 clip[4]; s16 ofs[2]; u8 rest[0x4090 - 0xC]; } DE_d8e;
extern DE_d8e D_8007EE88_d8e[2] asm("D_8007EE88");
extern u32 D_800E411C;
extern s32 D_800E3A44;
void func_800D8EF0(void) {
    DrawSync(0);
    VSync(0);
    if (!((D_800E411C >> 5) & 1)) {
        ClearImage(D_80086FB4, 0, 0, 0);
    }
    D_8007EE88_d8e[D_800E3A44 & 1].ofs[0] = (D_800E3A44 & 1) * 320;
    D_8007EE88_d8e[D_800E3A44 & 1].ofs[1] = 0;
    PutDrawEnv(D_80086FB4);
    PutDispEnv((u8 *)D_80086FB4 + 0x5C);
    DrawOTag((u8 *)D_80086FB4 + 0x408C);
}

typedef struct { u8 p[0x37C]; s32 f37C; s32 f380; } S_d8f;
extern S_d8f D_800E4940_d8f asm("D_800E4940");
extern u8 *D_80086FB4_d8f asm("D_80086FB4");
void func_800D90A8(s32, s32, s32, s32, s32, s32, s32);
void func_800A74F0(void);
void func_800D9890(u8 *, s32);
void func_800D8D3C(s32, s32, s32);
void func_800D8FB4(s32 a, s32 b, s32 c) {
    s32 i;
    s32 x;
    func_800D90A8(a, b, 0x280, 0, 0x280, 0, 0);
    c = 0x800000 / c;
    D_800E4940_d8f.f380 = 0x800000;
    D_800E4940_d8f.f37C = c;
    for (i = 0; i < 2; i++) {
        func_800A74F0();
        func_800D9890(D_80086FB4_d8f + 0x4070, 0);
        func_800D8EF0();
    }
    x = 0x280;
    for (i = 0; i < 5; i++) {
        func_800D8D3C(x, 0, 0xE0);
        x += 0x40;
    }
    for (i = 0; i < 2; i++) {
        func_800A74F0();
        func_800D9890(D_80086FB4_d8f + 0x4070, 0);
        func_800D8EF0();
    }
}

typedef struct { u8 p[0xC]; } Dm_h90A8;
typedef struct { s16 x, y, w, h; } Rc_h90A8;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft_h90A8;
typedef struct { s32 w0; Dm_h90A8 d4[2]; Dm_h90A8 d1C[2]; u8 p[0x30]; Dm_h90A8 dm[5][2]; Rc_h90A8 rc[5][2]; Ft_h90A8 ft[5][2]; Rc_h90A8 v[5][4]; s16 r[4]; s32 sc[4]; s16 o[8]; } Bg_h90A8;
extern void func_800D90A8_h90A8(s32, s32, s32, s32, s32, s32, s32) asm("func_800D90A8");
extern Bg_h90A8 D_800E4940_h90A8[] asm("D_800E4940");
extern void func_800B0FD4_h90A8(s16 *) asm("func_800B0FD4");
extern void SetDrawStp_h90A8(Dm_h90A8 *, s32) asm("SetDrawStp");
extern void func_80011574_h90A8(Ft_h90A8 *) asm("func_80011574");
extern u16 GetTPage_h90A8(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMode_h90A8(Dm_h90A8 *, s32, s32, s32, Rc_h90A8 *) asm("SetDrawMode");
extern void func_80011474_h90A8(Ft_h90A8 *, s32) asm("func_80011474");
void func_800D90A8_h90A8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 k) {
    s32 i;
    Ft_h90A8 *t, *u;
    Rc_h90A8 *v, *q, *q2;

    D_800E4940_h90A8[k].w0 = 0;
    func_800B0FD4_h90A8(D_800E4940_h90A8[k].r);
    {
        s32 *s = D_800E4940_h90A8[k].sc;
        s16 *o = D_800E4940_h90A8[k].o;

        s[0] = 0x1000;
        s[1] = 0x1000;
        s[2] = 0x1000;
        o[0] = 0;
        o[1] = 0;
        o[2] = 0x200;
    }
    SetDrawStp_h90A8(&D_800E4940_h90A8[k].d4[0], 1);
    SetDrawStp_h90A8(&D_800E4940_h90A8[k].d4[1], 1);
    SetDrawStp_h90A8(&D_800E4940_h90A8[k].d1C[0], 0);
    SetDrawStp_h90A8(&D_800E4940_h90A8[k].d1C[1], 0);
    for (i = 0; i < 5; i++) {
        t = D_800E4940_h90A8[k].ft[i];
        v = D_800E4940_h90A8[k].v[i];
        func_80011574_h90A8(t);
        u = t + 1;
        func_80011574_h90A8(u);
        v[0].x = i * 0x40 - 0xA0; v[0].y = -0x78; v[0].w = 0;
        v[1].x = i * 0x40 - 0x60; v[1].y = -0x78; v[1].w = 0;
        v[2].x = i * 0x40 - 0xA0; v[2].y = 0x67; v[2].w = 0;
        v[3].x = i * 0x40 - 0x60; v[3].y = 0x67; v[3].w = 0;
        q = (Rc_h90A8 *)((i * 0x10 + k * 0x384) + (s32)&D_800E4940_h90A8[0].rc[0][0]);
        q->x = 0; q->y = 0; q->w = 0xFF; q->h = 0xFF;
        q2 = (Rc_h90A8 *)((i * 0x10 + k * 0x384) + (s32)&D_800E4940_h90A8[0].rc[0][1]);
        q2->x = 0; q2->y = 0; q2->w = 0xFF; q2->h = 0xFF;
        SetDrawMode_h90A8(&D_800E4940_h90A8[k].dm[i][0], 0, 0, GetTPage_h90A8(2, b, c + i * 0x40, d), &D_800E4940_h90A8[k].rc[i][1]);
        SetDrawMode_h90A8(&D_800E4940_h90A8[k].dm[i][1], 0, 0, GetTPage_h90A8(2, b, e + i * 0x40, f), &D_800E4940_h90A8[k].rc[i][0]);
        t->r0 = 0x80; t->g0 = 0x80; t->b0 = 0x80;
        func_80011474_h90A8(t, a);
        if (i == 4) {
            t->u0 = 0; t->v0 = 0; t->u1 = 0x40; t->v1 = 0; t->u2 = 0; t->v2 = 0xDF; t->u3 = 0x40; t->v3 = 0xDF;
            v[1].x = 0xA0; v[1].y = -0x78; v[1].w = 0;
            v[3].x = 0xA0; v[3].y = 0x67; v[3].w = 0;
        } else {
            t->u0 = 0; t->v0 = 0; t->u1 = 0x40; t->v1 = 0; t->u2 = 0; t->v2 = 0xDF; t->u3 = 0x40; t->v3 = 0xDF;
        }
        *u = *t;
        t->tpage = GetTPage_h90A8(2, b, c + i * 0x40, d);
        u->tpage = GetTPage_h90A8(2, b, e + i * 0x40, f);
    }
}

typedef struct { u8 p[0xC]; } Dm_h949C;
typedef struct { s16 x, y, w, h; } Rc_h949C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft_h949C;
typedef struct { s32 w0; Dm_h949C d4[2]; Dm_h949C d1C[2]; u8 p[0x30]; Dm_h949C dm[5][2]; Rc_h949C rc[5][2]; Ft_h949C ft[5][2]; Rc_h949C v[5][4]; s16 r[4]; s32 sc[4]; s16 o[8]; } Bg_h949C;
extern void func_800D949C_h949C(s32, s32, s32, s32, s32, s32, s32) asm("func_800D949C");
extern Bg_h949C D_800E41E0_h949C[] asm("D_800E41E0");
extern void func_800B0FD4_h949C(s16 *) asm("func_800B0FD4");
extern void SetDrawStp_h949C(Dm_h949C *, s32) asm("SetDrawStp");
extern void func_80011574_h949C(Ft_h949C *) asm("func_80011574");
extern u16 GetTPage_h949C(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMode_h949C(Dm_h949C *, s32, s32, s32, Rc_h949C *) asm("SetDrawMode");
extern void func_80011474_h949C(Ft_h949C *, s32) asm("func_80011474");
void func_800D949C_h949C(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 k) {
    s32 i;
    Ft_h949C *t, *u;
    Rc_h949C *v, *q, *q2;

    D_800E41E0_h949C[k].w0 = 0;
    func_800B0FD4_h949C(D_800E41E0_h949C[k].r);
    {
        s32 *s = D_800E41E0_h949C[k].sc;
        s16 *o = D_800E41E0_h949C[k].o;

        s[0] = 0x1000;
        s[1] = 0x1000;
        s[2] = 0x1000;
        o[0] = 0;
        o[1] = 0;
        o[2] = 0x200;
    }
    SetDrawStp_h949C(&D_800E41E0_h949C[k].d4[0], 1);
    SetDrawStp_h949C(&D_800E41E0_h949C[k].d4[1], 1);
    SetDrawStp_h949C(&D_800E41E0_h949C[k].d1C[0], 0);
    SetDrawStp_h949C(&D_800E41E0_h949C[k].d1C[1], 0);
    for (i = 0; i < 5; i++) {
        t = D_800E41E0_h949C[k].ft[i];
        v = D_800E41E0_h949C[k].v[i];
        func_80011574_h949C(t);
        u = t + 1;
        func_80011574_h949C(u);
        v[0].x = i * 0x40 - 0xA0; v[0].y = -0x78; v[0].w = 0;
        v[1].x = i * 0x40 - 0x60; v[1].y = -0x78; v[1].w = 0;
        v[2].x = i * 0x40 - 0xA0; v[2].y = 0x67; v[2].w = 0;
        v[3].x = i * 0x40 - 0x60; v[3].y = 0x67; v[3].w = 0;
        q = (Rc_h949C *)((i * 0x10 + k * 0x384) + (s32)&D_800E41E0_h949C[0].rc[0][0]);
        q->x = 0; q->y = 0; q->w = 0xFF; q->h = 0xFF;
        q2 = (Rc_h949C *)((i * 0x10 + k * 0x384) + (s32)&D_800E41E0_h949C[0].rc[0][1]);
        q2->x = 0; q2->y = 0; q2->w = 0xFF; q2->h = 0xFF;
        SetDrawMode_h949C(&D_800E41E0_h949C[k].dm[i][0], 0, 0, GetTPage_h949C(2, b, c + i * 0x40, d), &D_800E41E0_h949C[k].rc[i][1]);
        SetDrawMode_h949C(&D_800E41E0_h949C[k].dm[i][1], 0, 0, GetTPage_h949C(2, b, e + i * 0x40, f), &D_800E41E0_h949C[k].rc[i][0]);
        t->r0 = 0x80; t->g0 = 0x80; t->b0 = 0x80;
        func_80011474_h949C(t, a);
        if (i == 4) {
            t->u0 = 0; t->v0 = 0; t->u1 = 0x40; t->v1 = 0; t->u2 = 0; t->v2 = 0xDF; t->u3 = 0x40; t->v3 = 0xDF;
            v[1].x = 0xA0; v[1].y = -0x78; v[1].w = 0;
            v[3].x = 0xA0; v[3].y = 0x67; v[3].w = 0;
        } else {
            t->u0 = 0; t->v0 = 0; t->u1 = 0x40; t->v1 = 0; t->u2 = 0; t->v2 = 0xDF; t->u3 = 0x40; t->v3 = 0xDF;
        }
        *u = *t;
        t->tpage = GetTPage_h949C(2, b, c + i * 0x40, d);
        u->tpage = GetTPage_h949C(2, b, e + i * 0x40, f);
    }
}

typedef struct { u32 tag; u32 code[2]; } P12_d98;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_d98;
typedef struct { s16 vx, vy, vz, pad; } SV_d98;
typedef struct { s32 f0; P12_d98 dm4[2]; P12_d98 dm1C[2]; P12_d98 off34[2]; P12_d98 off4C[2]; P12_d98 dm64[5][2]; u8 gapDC[0x50]; F4_d98 poly[5][2]; SV_d98 v[5][4]; SV_d98 rot; s32 scale[4]; s16 h374; s16 h376; s16 h378; u8 p[0x384 - 0x37A]; } E_d98;
typedef struct { s16 x, y; } XY_d98;
typedef struct { s16 m[3][3]; s32 t[3]; } MT_d98;
extern E_d98 D_800E4940_d98[] asm("D_800E4940");
extern XY_d98 D_800E65D0_d98[] asm("D_800E65D0");
extern XY_d98 D_800E65D8_d98[] asm("D_800E65D8");
extern s16 *D_800E39E4_d98 asm("D_800E39E4");
void SetDrawOffset_d98(P12_d98 *, XY_d98 *) asm("SetDrawOffset");
void RotMatrix_gte_d98(SV_d98 *, MT_d98 *) asm("RotMatrix_gte");
typedef struct { unsigned addr : 24; unsigned len : 8; } PT_d98;
#define setaddr_d98(p, a) (((PT_d98 *)(p))->addr = (u32)(a))
#define getaddr_d98(p) (u32)(((PT_d98 *)(p))->addr)
#define addPrim_d98(ot, p) setaddr_d98(p, getaddr_d98(ot)), setaddr_d98(ot, p)
void func_800D9890(u8 *otp, s32 n) {
    MT_d98 m;
    s32 pad[2];
    s32 p;
    s32 flag;
    s32 i;
    P12_d98 *q;
    F4_d98 *f;
    if (D_800E4940_d98[n].f0) {
        addPrim_d98(otp, &D_800E4940_d98[n].dm1C[D_800E3A44]);
    }
    D_800E65D0_d98[D_800E3A44].x = D_800E39E4_d98[0] + D_800E3A44 * 320;
    D_800E65D0_d98[D_800E3A44].y = D_800E39E4_d98[1];
    SetDrawOffset_d98(&D_800E4940_d98[n].off4C[D_800E3A44], &D_800E65D0_d98[D_800E3A44]);
    addPrim_d98(otp, &D_800E4940_d98[n].off4C[D_800E3A44]);
    func_800267A4(0x200);
    RotMatrix_gte_d98(&D_800E4940_d98[n].rot, &m);
    m.t[0] = D_800E4940_d98[n].h374;
    m.t[1] = D_800E4940_d98[n].h376;
    m.t[2] = D_800E4940_d98[n].h378;
    ScaleMatrix(&m, D_800E4940_d98[n].scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&D_800E4940_d98[n].v[i][0], &D_800E4940_d98[n].v[i][1], &D_800E4940_d98[n].v[i][2], &D_800E4940_d98[n].v[i][3], &D_800E4940_d98[n].poly[i][D_800E3A44].x0, &D_800E4940_d98[n].poly[i][D_800E3A44].x1, &D_800E4940_d98[n].poly[i][D_800E3A44].x2, &D_800E4940_d98[n].poly[i][D_800E3A44].x3, &p, &flag);
        addPrim_d98(otp, &D_800E4940_d98[n].poly[i][D_800E3A44]);
        addPrim_d98(otp, &D_800E4940_d98[n].dm64[i][D_800E3A44]);
    }
    if (D_800E4940_d98[n].f0) {
        addPrim_d98(otp, &D_800E4940_d98[n].dm4[D_800E3A44]);
    }
    D_800E65D8_d98[D_800E3A44].x = D_800E3A44 * 320;
    D_800E65D8_d98[D_800E3A44].y = 0;
    SetDrawOffset_d98(&D_800E4940_d98[n].off34[D_800E3A44], &D_800E65D8_d98[D_800E3A44]);
    addPrim_d98(otp, &D_800E4940_d98[n].off34[D_800E3A44]);
    func_800267A4(D_8006B230);
}

typedef struct { u32 tag; u32 code[2]; } P12_d9d;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_d9d;
typedef struct { s16 vx, vy, vz, pad; } SV_d9d;
typedef struct { s32 f0; P12_d9d dm4[2]; P12_d9d dm1C[2]; P12_d9d off34[2]; P12_d9d off4C[2]; P12_d9d dm64[5][2]; u8 gapDC[0x50]; F4_d9d poly[5][2]; SV_d9d v[5][4]; SV_d9d rot; s32 scale[4]; s16 h374; s16 h376; s16 h378; u8 p[0x384 - 0x37A]; } E_d9d;
typedef struct { s16 x, y; } XY_d9d;
typedef struct { s16 m[3][3]; s32 t[3]; } MT_d9d;
extern E_d9d D_800E41E0_d9d[] asm("D_800E41E0");
extern XY_d9d D_800E65E0_d9d[] asm("D_800E65E0");
extern XY_d9d D_800E65E8_d9d[] asm("D_800E65E8");
extern s16 *D_800E39E4_d9d asm("D_800E39E4");
void SetDrawOffset_d9d(P12_d9d *, XY_d9d *) asm("SetDrawOffset");
void RotMatrix_gte_d9d(SV_d9d *, MT_d9d *) asm("RotMatrix_gte");
typedef struct { unsigned addr : 24; unsigned len : 8; } PT_d9d;
#define setaddr_d9d(p, a) (((PT_d9d *)(p))->addr = (u32)(a))
#define getaddr_d9d(p) (u32)(((PT_d9d *)(p))->addr)
#define addPrim_d9d(ot, p) setaddr_d9d(p, getaddr_d9d(ot)), setaddr_d9d(ot, p)
void func_800D9D08(u8 *otp, s32 n) {
    MT_d9d m;
    s32 pad[2];
    s32 p;
    s32 flag;
    s32 i;
    P12_d9d *q;
    F4_d9d *f;
    if (D_800E41E0_d9d[n].f0) {
        addPrim_d9d(otp, &D_800E41E0_d9d[n].dm1C[D_800E3A44]);
    }
    D_800E65E0_d9d[D_800E3A44].x = D_800E39E4_d9d[0] + D_800E3A44 * 320;
    D_800E65E0_d9d[D_800E3A44].y = D_800E39E4_d9d[1];
    SetDrawOffset_d9d(&D_800E41E0_d9d[n].off4C[D_800E3A44], &D_800E65E0_d9d[D_800E3A44]);
    addPrim_d9d(otp, &D_800E41E0_d9d[n].off4C[D_800E3A44]);
    func_800267A4(0x200);
    RotMatrix_gte_d9d(&D_800E41E0_d9d[n].rot, &m);
    m.t[0] = D_800E41E0_d9d[n].h374;
    m.t[1] = D_800E41E0_d9d[n].h376;
    m.t[2] = D_800E41E0_d9d[n].h378;
    ScaleMatrix(&m, D_800E41E0_d9d[n].scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&D_800E41E0_d9d[n].v[i][0], &D_800E41E0_d9d[n].v[i][1], &D_800E41E0_d9d[n].v[i][2], &D_800E41E0_d9d[n].v[i][3], &D_800E41E0_d9d[n].poly[i][D_800E3A44].x0, &D_800E41E0_d9d[n].poly[i][D_800E3A44].x1, &D_800E41E0_d9d[n].poly[i][D_800E3A44].x2, &D_800E41E0_d9d[n].poly[i][D_800E3A44].x3, &p, &flag);
        addPrim_d9d(otp, &D_800E41E0_d9d[n].poly[i][D_800E3A44]);
        addPrim_d9d(otp, &D_800E41E0_d9d[n].dm64[i][D_800E3A44]);
    }
    if (D_800E41E0_d9d[n].f0) {
        addPrim_d9d(otp, &D_800E41E0_d9d[n].dm4[D_800E3A44]);
    }
    D_800E65E8_d9d[D_800E3A44].x = D_800E3A44 * 320;
    D_800E65E8_d9d[D_800E3A44].y = 0;
    SetDrawOffset_d9d(&D_800E41E0_d9d[n].off34[D_800E3A44], &D_800E65E8_d9d[D_800E3A44]);
    addPrim_d9d(otp, &D_800E41E0_d9d[n].off34[D_800E3A44]);
    func_800267A4(D_8006B230);
}

void func_800DA180(void) {
}

void func_800DA188(void) {
}

void func_800DA190(void) {
}

void func_800DA198(void) {
}

typedef struct { s32 a; u32 b; s32 c; u32 d; u8 p[0xC]; s32 e; } S800E6770;
extern S800E6770 D_800E6770;
s32 CdSync(s32, u8 *);
s32 func_800DB230(void);
void func_800DA1A0(void) {
    if (D_800E6770.e == 0 && CdSync(1, 0) == 2 && D_800E6770.b < D_800E6770.d) {
        func_800DB230();
    }
}

void LoadImage2(u8 *, s32);

void func_800DA208(u8 *arg0, s32 arg1) {
    s32 n;
    s32 t;

    n = *(s16 *)(arg0 + 2);
    if (n < 0x3C) {
        t = *(u16 *)(arg0 + 6);
        *(s16 *)(arg0 + 2) = 0x3C;
        t = t - 0x3C;
        t = t + n;
        *(u16 *)(arg0 + 6) = t;
        arg1 += (0x3C - n) * 0x1B0;
        if ((s16)t <= 0)
            return;
    }
    *(s16 *)(arg0 + 2) = *(u16 *)(arg0 + 2) - 0x3C;
    LoadImage2(arg0, arg1);
}

typedef struct { s16 x, y, w, h; } RC_hA288;
typedef struct { u8 p[0x5C]; s16 h5C; u8 p1[0xC]; s16 h6A; u8 b6C, b6D; u8 p2[0x4022]; } Fr_hA288;
typedef struct { u8 p[0x20]; s32 w20; } Mv_hA288;
extern s32 D_800E6730_hA288 asm("D_800E6730");
extern s32 D_800E669C_hA288 asm("D_800E669C");
extern s32 D_800E66F8_hA288 asm("D_800E66F8");
extern void func_800A748C_hA288(void) asm("func_800A748C");
extern s32 D_800E6760_hA288 asm("D_800E6760");
extern Fr_hA288 D_8007EE88_hA288[] asm("D_8007EE88");
extern s32 D_800E3A44_hA288 asm("D_800E3A44");
extern s32 D_800E673C_hA288 asm("D_800E673C");
extern u8 *D_80086FB4_hA288 asm("D_80086FB4");
extern void PutDispEnv_hA288(void *) asm("PutDispEnv");
extern void *GetDispEnv_hA288(void *) asm("GetDispEnv");
extern RC_hA288 D_800E6688_hA288 asm("D_800E6688");
extern volatile s32 D_800E66FC_hA288 asm("D_800E66FC");
extern s32 IsIdleGPU_hA288(s32) asm("IsIdleGPU");
extern volatile s32 D_800E672C_hA288 asm("D_800E672C");
extern RC_hA288 D_800E66A8_hA288 asm("D_800E66A8");
extern RC_hA288 D_800E66B0_hA288 asm("D_800E66B0");
extern s32 D_800E6704_hA288 asm("D_800E6704");
extern void func_800DA208_hA288(RC_hA288 *, s32) asm("func_800DA208");
extern volatile s32 D_800E674C_hA288 asm("D_800E674C");
extern s32 D_800E66B8_hA288 asm("D_800E66B8");
extern volatile Mv_hA288 D_8008E3A8_hA288 asm("D_8008E3A8");
extern u32 D_800E6744_hA288 asm("D_800E6744");
extern volatile s32 D_800E6764_hA288 asm("D_800E6764");
extern volatile s32 D_800E6808_hA288 asm("D_800E6808");
extern void func_8004AF74_hA288(void) asm("func_8004AF74");
extern u8 D_800E6768_hA288[] asm("D_800E6768");
extern volatile s32 D_800E66F4_hA288 asm("D_800E66F4");
extern s32 func_8004B0B4_hA288(void) asm("func_8004B0B4");
extern u8 D_800E66BC_hA288 asm("D_800E66BC");
extern void func_8031A5D8_hA288(void) asm("func_8031A5D8");
extern s32 D_800E1E5C_hA288 asm("D_800E1E5C");
extern void func_800DA1A0_hA288(void) asm("func_800DA1A0");
void func_800DA288(void) {
    s32 i, k;

    if (D_800E6730_hA288 == 0) {
        D_800E6730_hA288 = 1;
        D_800E669C_hA288++;
        if (D_800E66F8_hA288 != 0) {
            func_800A748C_hA288();
            if (D_800E6760_hA288 == 2) {
                D_8007EE88_hA288[D_800E3A44_hA288].h6A = 0xD0;
            }
            D_8007EE88_hA288[D_800E3A44_hA288].b6D = D_800E673C_hA288 & 1;
            D_8007EE88_hA288[D_800E3A44_hA288].h5C = ((D_800E3A44_hA288 + 1) & 1) * 480;
            PutDispEnv_hA288(D_80086FB4_hA288 + 0x5C);
            D_800E66F8_hA288 = 0;
        }
        if (D_800E6760_hA288 == 2) {
            GetDispEnv_hA288(&D_800E6688_hA288);
            k = D_800E6688_hA288.x != 0;
            if (D_800E66FC_hA288 == 0) {
                while (IsIdleGPU_hA288(1) == -1) {
                }
                if (D_800E672C_hA288 != 0x110) {
                    D_800E66A8_hA288.x = k * 480;
                    D_800E66A8_hA288.w = 0xD8;
                    D_800E66A8_hA288.y = 0x110 - D_800E672C_hA288;
                    D_800E66A8_hA288.h = D_800E672C_hA288;
                    func_800DA208_hA288(&D_800E66A8_hA288, D_800E6704_hA288);
                }
                D_800E66B0_hA288.x = k * 480;
                D_800E66B0_hA288.y = 0;
                D_800E66B0_hA288.w = 0xD8;
                D_800E66B0_hA288.h = 0x110 - D_800E672C_hA288;
                func_800DA208_hA288(&D_800E66B0_hA288, D_800E6704_hA288 + D_800E672C_hA288 * 432);
            }
            if (D_800E66FC_hA288 != 0) {
                if (D_800E674C_hA288 >= 5) {
                    D_800E66FC_hA288 = 0;
                }
            } else if (D_800E674C_hA288 == 0) {
                D_800E66FC_hA288 = 1;
            }
            if ((D_800E669C_hA288 & 1) && D_800E66FC_hA288 == 0) {
                D_800E674C_hA288--;
                D_800E672C_hA288++;
                D_800E66B8_hA288++;
                if (D_800E672C_hA288 >= 0x110) {
                    D_800E672C_hA288 = 0;
                }
            }
        }
        if (D_8008E3A8_hA288.w20 * D_800E6760_hA288 >= D_800E6744_hA288) {
            func_8004AF74_hA288();
        } else if (D_800E6764_hA288 - D_8008E3A8_hA288.w20 <= 0) {
            D_800E6808_hA288 = 1;
        } else if ((u32)(D_800E6764_hA288 - D_8008E3A8_hA288.w20) >= 5) {
            D_800E6808_hA288 = 0;
        }
        if (D_800E6808_hA288 == 0) {
            for (i = 0; i < 8; i++) {
                if (D_800E6768_hA288[D_800E66F4_hA288] != 0) {
                    func_8004B0B4_hA288();
                    D_800E6768_hA288[D_800E66F4_hA288] = 0;
                    D_800E66F4_hA288++;
                    if (D_800E66F4_hA288 >= 8) {
                        D_800E66F4_hA288 = 0;
                    }
                    break;
                }
            }
        }
        D_800E6730_hA288 = 0;
    }
    if (D_800E66BC_hA288 != 0) {
        func_8031A5D8_hA288();
    } else if (D_800E1E5C_hA288 == 0) {
        for (i = 0; i < 8; i++) {
            func_800DA1A0_hA288();
        }
    }
}

extern s32 D_800E6798_m2c asm("D_800E6798");
s32 func_800DA6C4(void) {
    s32 *new_var2;
    int new_var3;
    u8 *new_var;
    if (1) {
        if (new_var) {
            new_var2 = &D_800E6798_m2c;
            new_var2 = (u8 *) new_var2;
        } else {
            new_var2 = &D_800E6798_m2c;
            new_var2 = (u8 *) new_var2;
        }
    }
    new_var = new_var2;
    new_var3 = -0x34;
    return (*((u16 *) (new_var - new_var3))) == 2;
}

void CdSyncCallback(void *);
void CdReadyCallback(void *);
s32 CdFlush(void);
s32 CdControl(u8, u8 *, u8 *);
void func_800DA6E0(void) {
    CdSyncCallback(0);
    CdReadyCallback(0);
    CdFlush();
    CdControl(9, 0, 0);
}

typedef struct { s16 h; u8 p[6]; } T_da7;
typedef struct {
    u8 p[8]; s32 f8; void *fC[2]; u8 q[4]; T_da7 t[3]; u8 z[4];
    R800D6C58 r; u8 s[0x44 - 0x3C]; s32 f44;
} S_da7;
extern S_da7 D_800E65F8_da7 asm("D_800E65F8");
extern u8 D_800E66BC;
extern u8 D_800E6758;
extern s32 D_800E6760;
extern s32 D_800E675C;
void func_800DAC58(s32, s32);
void func_800A3C78(void *, s32);
void LoadImage(R800D6C58 *, void *);
void func_800DA720(void) {
    S_da7 *s;
    R800D6C58 r;
    if (D_800E66BC == 0 && D_800E6758 != 0) {
        func_800DAC58(0xFF, 0);
        D_800E6758 = 0;
    }
    if (D_800E6760 == 2) {
        r.x = D_800E65F8_da7.r.x + 0xE4;
        r.y = D_800E65F8_da7.r.y + 0x50;
        r.w = D_800E65F8_da7.r.w;
        r.h = D_800E65F8_da7.r.h;
        LoadImage(&r, D_800E65F8_da7.fC[D_800E65F8_da7.f44]);
    } else {
        LoadImage(&D_800E65F8_da7.r, D_800E65F8_da7.fC[D_800E65F8_da7.f44]);
    }
    s = &D_800E65F8_da7;
    s->r.x += s->r.w;
    s->f44 = 1 - s->f44;
    if (s->r.x >= s->t[s->f8].h) {
        *(volatile s32 *)&D_800E675C = 0;
    } else {
        func_800A3C78(s->fC[s->f44], s->r.w * s->r.h / 2);
    }
}

extern s32 D_800E6754;
extern s32 D_800E6794;
void func_800DA874(void) {
    func_8003D504(D_800E6754);
    D_800E6754 = 0;
    if (D_800E6794 != 0) {
        func_8003D504(D_800E6794);
    }
}

typedef struct { u8 b0; u8 b1; s16 h2; s16 h4; s16 h6; s32 f8; } E_da8;
extern s32 D_800E6750, D_800E67FC, D_800E6734, D_800E66F4, D_800E6764, D_800E66F0, D_800E66C0, D_800E66F8, D_800E6680, D_800E6754;
extern s32 D_800E6794_da8 asm("D_800E6794");
extern u8 D_800E6768[];
extern E_da8 D_800E6798[];
typedef struct { u8 p[0x20]; s32 f20; } S_da8;
extern volatile S_da8 D_8008E3A8_da8 asm("D_8008E3A8");
void func_8004B048(s32, s32);
void func_800DA8BC(void) {
    s32 i;
    s32 p;
    D_800E6794_da8 = 0;
    D_800E6750 = 0;
    D_800E67FC = 0;
    D_800E6734 = 0;
    D_800E66F4 = 0;
    D_800E6764 = 0;
    D_800E66F0 = 0;
    D_800E66C0 = 0;
    D_800E66F8 = 0;
    D_800E6680 = 0;
    D_800E6794_da8 = (s32)func_8003D8F4(0x8000, 0, 2);
    func_8004B048(D_800E6794_da8, 0x8000);
    D_8008E3A8_da8.f20 = 0;
    p = (s32)func_8003CD38(0x20000, 0);
    D_800E6754 = p;
    for (i = 0; i < 8; i++) {
        D_800E6768[i] = 0;
        D_800E6798[i].f8 = p;
        p += 0x4000;
        D_800E6798[i].b0 = 0;
        D_800E6798[i].b1 = 0xFF;
        D_800E6798[i].h2 = 0;
        D_800E6798[i].h4 = 0;
        D_800E6798[i].h6 = 0;
    }
}

typedef struct { s16 x, y, w, h; } Rc_hA9BC;
typedef struct { s32 w0, w4, w8, wC, w10; u8 p[0x30]; s32 w44; } E65_hA9BC;
typedef struct { s32 w0, w4; u8 p[0xC]; s32 w14, w18, w1C; } E67_hA9BC;
extern void func_800DA9BC_hA9BC(void) asm("func_800DA9BC");
extern s32 func_80044D9C_hA9BC(void) asm("func_80044D9C");
extern u8 D_800E66BC_hA9BC asm("D_800E66BC");
extern void func_800A3D34_hA9BC(s32) asm("func_800A3D34");
extern void func_800A3AA4_hA9BC(s32) asm("func_800A3AA4");
extern s32 func_8003D8F4_hA9BC(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_800E6640_hA9BC asm("D_800E6640");
extern void func_800A39B4_hA9BC(s32) asm("func_800A39B4");
extern s32 func_8003CD38_hA9BC(s32, s32) asm("func_8003CD38");
extern E65_hA9BC D_800E65F8_hA9BC asm("D_800E65F8");
extern s32 D_800E6760_hA9BC asm("D_800E6760");
extern s32 *D_800E6704_hA9BC asm("D_800E6704");
extern void ClearImage_hA9BC(Rc_hA9BC *, s32, s32, s32) asm("ClearImage");
extern s32 D_800E674C_hA9BC asm("D_800E674C");
extern s32 D_800E6700_hA9BC asm("D_800E6700");
extern s32 D_800E672C_hA9BC asm("D_800E672C");
extern volatile s32 D_800E66FC_hA9BC asm("D_800E66FC");
extern void func_800DA8BC_hA9BC(void) asm("func_800DA8BC");
extern E67_hA9BC D_800E6770_hA9BC asm("D_800E6770");
extern s32 D_800E6808_hA9BC asm("D_800E6808");
extern s32 D_800E66E8_hA9BC asm("D_800E66E8");
extern u8 D_800E6758_hA9BC asm("D_800E6758");
extern u8 D_800E6790_hA9BC asm("D_800E6790");
void func_800DA9BC_hA9BC(void) {
    Rc_hA9BC r;
    s32 i;
    s32 *p;

    if (func_80044D9C_hA9BC() != 0) {
        D_800E66BC_hA9BC = 0;
    } else {
        D_800E66BC_hA9BC = 1;
    }
    func_800A3D34_hA9BC(0);
    func_800A3AA4_hA9BC(0);
    D_800E6640_hA9BC = func_8003D8F4_hA9BC(0x11000, 0, 2);
    func_800A39B4_hA9BC(D_800E6640_hA9BC);
    D_800E65F8_hA9BC.w0 = func_8003CD38_hA9BC(0x14000, 0);
    D_800E65F8_hA9BC.w4 = func_8003CD38_hA9BC(0x14000, 0);
    D_800E65F8_hA9BC.w8 = 0;
    D_800E65F8_hA9BC.wC = func_8003CD38_hA9BC(0x3000, 0);
    D_800E65F8_hA9BC.w10 = func_8003CD38_hA9BC(0x3000, 0);
    D_800E65F8_hA9BC.w44 = 0;
    if (D_800E6760_hA9BC == 2) {
        p = D_800E6704_hA9BC = (s32 *)func_8003CD38_hA9BC(0x1CB00, 0);
        for (i = 0x72BF; i >= 0; i--) {
            *p++ = 0;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x3C0;
        r.h = 0xE0;
        ClearImage_hA9BC(&r, 0, 0, 0);
    }
    D_800E674C_hA9BC = 0;
    D_800E6700_hA9BC = 0;
    D_800E672C_hA9BC = 0;
    D_800E66FC_hA9BC = 1;
    func_800DA8BC_hA9BC();
    D_800E6770_hA9BC.w0 = 0;
    D_800E6770_hA9BC.w14 = 0;
    D_800E6770_hA9BC.w1C = 0;
    D_800E6770_hA9BC.w4 = 0;
    D_800E6808_hA9BC = 0;
    D_800E66E8_hA9BC = 0;
    D_800E6758_hA9BC = 0;
    D_800E6790_hA9BC = 0;
}

extern s32 D_800E6660;
extern s32 D_800E6678;
extern s32 D_800E6668;
extern s32 D_800E666C;
extern s32 D_800E6670;
extern s32 D_800E6674;
void func_800DAB50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_800E6660 = 1;
    D_800E6678 = arg0;
    D_800E6668 = arg1;
    D_800E666C = arg2;
    D_800E6670 = arg3;
    D_800E6674 = arg4;
}

void func_800DAB8C(void) {
    D_800E6798[D_800E6750].b0 = 0;
    asm volatile ("" : : : "memory");
    D_800E6798[D_800E6750].b1 = 0xFF;
    asm volatile ("" : : : "memory");
    D_800E6798[D_800E6750].h2 = 0;
    asm volatile ("" : : : "memory");
    D_800E6798[D_800E6750].h4 = 0;
    asm volatile ("" : : : "memory");
    D_800E6750 += 1;
    asm volatile ("" : : : "memory");
    if ((u32) D_800E6750 >= 8U) {
        D_800E6750 = 0;
    }
}

void func_800DAB8C(void);
void func_800DAC38(void) {
    func_800DAB8C();
}

typedef struct { u8 *w0; volatile u32 w4, w8, wC, w10, w14, w18; volatile s32 w1C; } St_hAC58;
typedef struct { u16 h0, h2; union { u16 h; u8 b; } u4_hAC58; u8 b6, b7; } Hd_hAC58;
typedef struct { u8 b0, b1, b2, b3; u16 h4; u8 *w8; } Qe_hAC58;
extern volatile u32 D_1F801098_hAC58 asm("D_1F801098");
extern s32 CdReady_hAC58(s32, s32) asm("CdReady");
extern s32 CdGetSector_hAC58(void *, s32) asm("CdGetSector");
extern s32 CdPosToInt_hAC58(void *) asm("CdPosToInt");
extern void func_800DA6E0_hAC58(void) asm("func_800DA6E0");
extern void func_800DB230_hAC58(void) asm("func_800DB230");
extern volatile u8 D_800E6758_hAC58 asm("D_800E6758");
extern St_hAC58 D_800E6770_hAC58 asm("D_800E6770");
extern Hd_hAC58 D_800E66C8_hAC58 asm("D_800E66C8");
extern volatile u8 D_8006B47A_hAC58 asm("D_8006B47A");
extern volatile s32 D_800E6734_hAC58 asm("D_800E6734");
extern u8 *D_800E6794_hAC58 asm("D_800E6794");
extern volatile u8 D_800E6768_hAC58[8] asm("D_800E6768");
extern volatile s32 D_800E6764_hAC58 asm("D_800E6764");
extern volatile s32 D_8008E3DC_hAC58 asm("D_8008E3DC");
extern s32 D_800E66C4_hAC58 asm("D_800E66C4");
extern volatile s32 D_800E6700_hAC58 asm("D_800E6700");
extern u8 *D_800E6704_hAC58 asm("D_800E6704");
extern volatile s32 D_800E66EC_hAC58 asm("D_800E66EC");
extern volatile s32 D_800E674C_hAC58 asm("D_800E674C");
extern volatile Qe_hAC58 D_800E6798_hAC58[8] asm("D_800E6798");
extern volatile u32 D_800E67FC_hAC58 asm("D_800E67FC");
extern volatile s32 D_800E6748_hAC58 asm("D_800E6748");
/* CD data-ready callback: read one sector of the movie or file stream. */
void func_800DAC58(s32 status, s32 result) {
    u8 loc[0xC];

    if (D_1F801098_hAC58 & 0x1000000) {
        D_800E6758_hAC58 = 1;
        return;
    }
    if ((CdReady_hAC58(1, result) & 0xFF) == 1 && D_800E6770_hAC58.w1C != 0) {
        CdGetSector_hAC58(loc, 3);
        if (CdPosToInt_hAC58(loc) != D_800E6770_hAC58.w4) {
            D_800E6770_hAC58.w1C = 0;
        }
        if (D_800E6770_hAC58.w1C != 0) {
            D_800E6770_hAC58.w4++;
            CdGetSector_hAC58(&D_800E66C8_hAC58, 2);
            if (D_8006B47A_hAC58 == 2) {
                if (!(D_800E66C8_hAC58.h2 & 0x100)) {
                    D_800E6770_hAC58.w4--;
                    D_800E6770_hAC58.w1C = 0;
                    goto next;
                }
            } else if (D_800E66C8_hAC58.h2 & 0x100) {
                D_800E6770_hAC58.w4--;
                D_800E6770_hAC58.w1C = 0;
                goto next;
            }
            {
                switch (D_800E66C8_hAC58.h2) {
                case 0:
                case 0x100:
                    CdGetSector_hAC58(D_800E6794_hAC58 + (D_800E6734_hAC58 * 0x1000 + 8), 0x1FE);
                    break;
                case 1:
                case 0x101:
                    CdGetSector_hAC58(D_800E6794_hAC58 + (D_800E6734_hAC58 * 0x1000 + 0x808), 0x1FE);
                    D_800E6768_hAC58[D_800E6734_hAC58] = 1;
                    D_800E6734_hAC58++;
                    if (D_800E6734_hAC58 >= 8) {
                        D_800E6734_hAC58 = 0;
                    }
                    D_800E6764_hAC58++;
                    if (D_800E6768_hAC58[D_800E6734_hAC58] != 0 || D_800E6734_hAC58 == D_8008E3DC_hAC58) {
                        func_800DA6E0_hAC58();
                        D_800E6770_hAC58.w1C = 0;
                        return;
                    }
                    break;
                case 3:
                case 0x103:
                    D_800E66C4_hAC58++;
                    CdGetSector_hAC58(D_800E6704_hAC58 + D_800E6700_hAC58 * 0x1B0, 6);
                    if (D_800E66EC_hAC58) {
                        CdGetSector_hAC58(D_800E6704_hAC58 + D_800E6700_hAC58 * 0x1B0, 0x6C);
                    }
                    CdGetSector_hAC58(D_800E6704_hAC58 + D_800E6700_hAC58 * 0x1B0, 0x6C);
                    D_800E674C_hAC58++;
                    D_800E6700_hAC58++;
                    if (D_800E6700_hAC58 >= 0x110) {
                        D_800E6700_hAC58 = 0;
                    }
                    break;
                case 0x8001:
                case 0x8101:
                    if (D_800E66C8_hAC58.u4_hAC58.h == 0) {
                        CdGetSector_hAC58(D_800E6770_hAC58.w0 + 8, 0x1FE);
                        D_800E6770_hAC58.w0 += 0x800;
                    } else {
                        CdGetSector_hAC58(D_800E6770_hAC58.w0, 6);
                        CdGetSector_hAC58(D_800E6770_hAC58.w0, 0x1F8);
                        D_800E6770_hAC58.w0 += 0x7E0;
                    }
                    D_800E6798_hAC58[D_800E67FC_hAC58].b0 = D_800E66C8_hAC58.u4_hAC58.b;
                    D_800E6798_hAC58[D_800E67FC_hAC58].b1 = D_800E66C8_hAC58.b6 - 1;
                    break;
                default:
                    D_800E6770_hAC58.w4--;
                    D_800E6770_hAC58.w1C = 0;
                    break;
                case 2:
                case 4:
                case 0x102:
                case 0x104:
                    break;
                }
                if (D_800E6798_hAC58[D_800E67FC_hAC58].b0 == D_800E6798_hAC58[D_800E67FC_hAC58].b1) {
                    D_800E6748_hAC58++;
                    D_800E67FC_hAC58; /* FAKE: extra read */
                    D_800E6798_hAC58[D_800E67FC_hAC58].h4 = 2;
                    D_800E67FC_hAC58++;
                    if (D_800E67FC_hAC58 >= 8) {
                        D_800E67FC_hAC58 = 0;
                    }
                    D_800E6770_hAC58.w0 = D_800E6798_hAC58[D_800E67FC_hAC58].w8;
                    if (D_800E6798_hAC58[D_800E67FC_hAC58].h4 != 0) {
                        func_800DA6E0_hAC58();
                        D_800E6770_hAC58.w1C = 0;
                        return;
                    }
                }
            }
        }
    } else {
        D_800E6770_hAC58.w1C = 0;
    }
next:
    if (D_800E6770_hAC58.w1C == 0) {
        func_800DB230_hAC58();
    }
    if (D_800E6770_hAC58.w4 >= D_800E6770_hAC58.wC) {
        func_800DA6E0_hAC58();
    }
}

typedef struct { s32 x0, lba, x8, xC, x10, mode, x18;
    volatile s32 on; } Cd_hB230;
extern Cd_hB230 D_800E6770_hB230 asm("D_800E6770");
void func_800DAC58_hB230(void) asm("func_800DAC58");
void CdSyncCallback_hB230(void *) asm("CdSyncCallback");
void CdReadyCallback_hB230(void *) asm("CdReadyCallback");
s32 CdMode_hB230(void) asm("CdMode");
s32 CdControl_hB230(s32, u8 *, u8 *) asm("CdControl");
void CdFlush_hB230(void) asm("CdFlush");
void CdIntToPos_hB230(s32, u8 *) asm("CdIntToPos");
s32 CdControlF_hB230(s32, u8 *) asm("CdControlF");
/* Seek to the stream and start reading; returns 1 on success. */
s32 func_800DB230(void) {
    u8 par[8];
    u8 loc[4];
    s32 mode;

    D_800E6770_hB230.on = 0;
    CdSyncCallback_hB230(0);
    CdReadyCallback_hB230(0);
    mode = D_800E6770_hB230.mode;
    par[0] = mode;
    if ((mode & 0xFF) != CdMode_hB230()) {
        if (CdControl_hB230(0xE, par, 0) == 0) {
            return 0;
        }
    }
    CdFlush_hB230();
    CdIntToPos_hB230(D_800E6770_hB230.lba, loc);
    if (CdControl_hB230(2, loc, 0) == 0) {
        return 0;
    }
    CdReadyCallback_hB230(func_800DAC58_hB230);
    CdControlF_hB230(6, 0);
    D_800E6770_hB230.on = 1;
    return 1;
}

typedef struct { u8 *w0; volatile s32 w4, w8, wC, w10, w14, w18, w1C; } St_hB300;
typedef struct { u8 b0, b1, b2, b3; u16 h4; u8 *w8; } Qe_hB300;
typedef struct { s32 w0, w4, w8; } Sf_hB300;
typedef struct { u8 p[0x20]; volatile s32 w20; } Mv_hB300;
extern s32 D_800E6650_hB300 asm("D_800E6650");
extern s32 D_800E6600_hB300 asm("D_800E6600");
extern s32 D_800E6648_hB300 asm("D_800E6648");
extern s32 D_800E664C_hB300 asm("D_800E664C");
extern s32 D_800E6728_hB300 asm("D_800E6728");
extern s32 D_800E6660_hB300 asm("D_800E6660");
extern s32 D_800E6664_hB300 asm("D_800E6664");
extern s32 D_800E675C_hB300 asm("D_800E675C");
extern s32 D_800E6800_hB300 asm("D_800E6800");
extern s32 D_800E669C_hB300 asm("D_800E669C");
extern s32 D_800E66B8_hB300 asm("D_800E66B8");
extern s32 D_800E66C4_hB300 asm("D_800E66C4");
extern s32 D_800E6744_hB300 asm("D_800E6744");
extern s32 D_800E665C_hB300 asm("D_800E665C");
extern s32 D_800E6748_hB300 asm("D_800E6748");
extern s32 D_800E6740_hB300 asm("D_800E6740");
extern s32 D_800E6640_hB300 asm("D_800E6640");
extern u32 D_800E667C_hB300 asm("D_800E667C");
extern s32 D_8006B4CC_hB300 asm("D_8006B4CC");
extern volatile s32 D_800E1E5C_hB300 asm("D_800E1E5C");
extern volatile s32 D_800E6764_hB300 asm("D_800E6764");
extern volatile s32 D_800E67FC_hB300 asm("D_800E67FC");
extern volatile s32 D_800E6730_hB300 asm("D_800E6730");
extern St_hB300 D_800E6770_hB300 asm("D_800E6770");
extern Qe_hB300 D_800E6798_hB300[] asm("D_800E6798");
extern Mv_hB300 D_8008E3A8_hB300 asm("D_8008E3A8");
extern Sf_hB300 D_800E65F8_hB300 asm("D_800E65F8");
extern volatile u8 D_800E66BC_hB300 asm("D_800E66BC");
extern u8 D_800E1E60_hB300[] asm("D_800E1E60");
extern s32 func_800458BC_hB300(s32) asm("func_800458BC");
extern void func_800DAB50_hB300(s32, s32, s32, s32, s32) asm("func_800DAB50");
extern void func_8004582C_hB300(s32) asm("func_8004582C");
extern s32 func_800448C8_hB300(s32) asm("func_800448C8");
extern void CdSyncCallback_hB300(s32) asm("CdSyncCallback");
extern void CdReadyCallback_hB300(s32) asm("CdReadyCallback");
extern s32 CdControlB_hB300(s32, void *, void *) asm("CdControlB");
extern s32 VSync_hB300(s32) asm("VSync");
extern s32 func_800DB230_hB300(void) asm("func_800DB230");
extern void func_8004AF94_hB300(s16) asm("func_8004AF94");
extern void func_8004AFC4_hB300(s32, s16) asm("func_8004AFC4");
extern void func_8003F920_hB300(void *) asm("func_8003F920");
extern void func_800DA720_hB300(void) asm("func_800DA720");
extern void func_800A3D34_hB300(void (*)(void)) asm("func_800A3D34");
extern void func_800A4124_hB300(s32) asm("func_800A4124");
extern s32 func_800DA6C4_hB300(void) asm("func_800DA6C4");
extern char *func_80044A88_hB300(s32) asm("func_80044A88");
extern s32 PCopen_hB300(char *, s32, s32) asm("PCopen");
extern s32 PClseek_hB300(s32, s32, s32) asm("PClseek");
extern s32 func_800DBB94_hB300(s32, void *) asm("func_800DBB94");
extern s32 func_800A4154_hB300(s32, s32, s32) asm("func_800A4154");
extern void func_800DAC38_hB300(void) asm("func_800DAC38");
/* Start streaming a file (movie or music) from CD, or from the PC when debugging. */
void func_800DB300(s32 file, s32 a, u16 b, u16 c, s32 a5, u16 a6, s32 d, u16 a8, u16 e, u16 f, u16 g, u16 h, s32 vol) {
    u8 buf[8];
    s16 v;

    D_800E6650_hB300 = func_800458BC_hB300(file);
    D_800E6600_hB300 = 0;
    D_800E6648_hB300 = 0;
    D_800E664C_hB300 = 0;
    D_800E6728_hB300 = 0;
    D_800E6660_hB300 = 0;
    D_800E6664_hB300 = 0;
    D_800E675C_hB300 = 0;
    D_800E6800_hB300 = 0;
    D_800E669C_hB300 = 0;
    D_800E66B8_hB300 = 0;
    D_800E66C4_hB300 = 0;
    D_800E665C_hB300 = b;
    D_800E6744_hB300 = c;
    D_800E6748_hB300 = a;
    func_800DAB50_hB300(d, e, f, g, h);
    D_800E1E5C_hB300 = 0;
    func_8004582C_hB300(D_800E6650_hB300);
    asm volatile (""); /* FAKE: two more insns, steers register allocation */
    asm volatile ("");
    D_800E6770_hB300.w14 = 0xA0;
    D_800E6770_hB300.w0 = D_800E6798_hB300[D_800E67FC_hB300].w8;
    D_800E6770_hB300.w1C = 0;
    D_800E6770_hB300.w4 = func_800448C8_hB300(file) + a * 10;
    D_800E6770_hB300.w10 = a;
    D_800E6770_hB300.w8 = func_800448C8_hB300(file);
    D_800E6770_hB300.wC = D_800E6770_hB300.w4 + c * 10;
    D_800E6764_hB300 = D_800E6770_hB300.w10;
    D_8008E3A8_hB300.w20 = D_800E6764_hB300;
    v = vol;
    if (D_800E66BC_hB300 == 0) {
        CdSyncCallback_hB300(0);
        CdReadyCallback_hB300(0);
        D_800E6730_hB300 = 1;
        while (CdControlB_hB300(9, 0, 0) == 0) {
        }
        while (CdControlB_hB300(0xE, buf, 0) == 0) {
        }
        VSync_hB300(3);
        while (func_800DB230_hB300() == 0) {
        }
        if (D_800E665C_hB300 + D_800E6770_hB300.w10 == 1) {
            func_8004AF94_hB300(v);
        } else {
            func_8004AF94_hB300(0);
            func_8004AFC4_hB300(0x28, v);
        }
        VSync_hB300(0);
        func_8003F920_hB300(D_800E1E60_hB300);
        func_800A3D34_hB300(func_800DA720_hB300);
        func_800A4124_hB300(0);
        while (func_800DA6C4_hB300() == 0) {
        }
        D_800E6730_hB300 = 0;
    } else {
        D_8006B4CC_hB300 = PCopen_hB300(func_80044A88_hB300(file), 0, 0);
        PClseek_hB300(D_8006B4CC_hB300, a * 10 * 2048, 0);
        D_800E6770_hB300.w1C = 1;
        func_800A3D34_hB300(func_800DA720_hB300);
        func_800A4124_hB300(0);
        VSync_hB300(0);
        D_800E6730_hB300 = 0;
        if (D_800E665C_hB300 + D_800E6770_hB300.w10 == 1) {
            do { /* FAKE: only steers register allocation */
                do { /* FAKE: only steers register allocation */
                    do { /* FAKE: only steers register allocation */
                        func_8004AF94_hB300(vol);
                    } while (0);
                } while (0);
            } while (0);
        } else {
            func_8004AF94_hB300(0);
            func_8004AFC4_hB300(0x28, vol);
        }
        func_8003F920_hB300(D_800E1E60_hB300);
    }
again:
    while ((D_800E667C_hB300 = func_800DBB94_hB300(D_800E6744_hB300, &D_800E6740_hB300)) == 0) {
    }
    if (func_800A4154_hB300(D_800E667C_hB300, ((s32 *)&D_800E65F8_hB300)[D_800E65F8_hB300.w8], D_800E6640_hB300) == -1) {
        func_800DAC38_hB300();
        goto again;
    }
    func_800DAC38_hB300();
}

typedef struct { s16 x, y, w, h; } Rc_hB70C;
typedef struct { s32 a, b; } W2_hB70C;
typedef struct { s32 w0[2]; s32 w8; s32 wC[2]; Rc_hB70C r14[2]; Rc_hB70C r24[2]; union { W2_hB70C w; Rc_hB70C r; } u34; W2_hB70C w3C; s32 w44; } Sf_hB70C;
typedef struct { s32 a; } S1x_hB70C;
extern s32 D_800E6664_hB70C asm("D_800E6664");
extern Sf_hB70C D_800E65F8_hB70C asm("D_800E65F8");
extern s32 D_800E6678_hB70C asm("D_800E6678");
extern s32 D_800E6644_hB70C asm("D_800E6644");
extern volatile s32 D_800E675C_hB70C asm("D_800E675C");
extern void func_800A3BFC_hB70C(s32, s32) asm("func_800A3BFC");
extern void func_800A3C78_hB70C(s32, s32) asm("func_800A3C78");
extern s32 D_800E6744_hB70C asm("D_800E6744");
extern s32 D_800E6740_hB70C asm("D_800E6740");
extern S1x_hB70C D_800E667C_hB70C asm("D_800E667C");
extern volatile s32 D_800E1E5C_hB70C asm("D_800E1E5C");
extern void func_800DA1A0_hB70C(void) asm("func_800DA1A0");
extern volatile s32 D_800E6748_hB70C asm("D_800E6748");
extern s32 func_800DBB94_hB70C(s32, void *) asm("func_800DBB94");
extern s32 D_800E6640_hB70C asm("D_800E6640");
extern s32 func_800A4154_hB70C(s32, s32, s32) asm("func_800A4154");
extern void func_800DAC38_hB70C(void) asm("func_800DAC38");
extern void func_800A3AA4_hB70C(s32) asm("func_800A3AA4");
extern s32 VSync_hB70C(s32) asm("VSync");
extern s32 D_800E673C_hB70C asm("D_800E673C");
extern s32 D_800E6728_hB70C asm("D_800E6728");
void func_800DB70C(void) {
    s32 t;
    S1x_hB70C *d;

    if (D_800E6664_hB70C != 0) {
        do { /* FAKE: only steers register allocation */
            D_800E65F8_hB70C.r14[0] = D_800E65F8_hB70C.r24[0];
            D_800E65F8_hB70C.r14[1] = D_800E65F8_hB70C.r24[1];
            D_800E65F8_hB70C.u34.w = D_800E65F8_hB70C.w3C;
            D_800E6664_hB70C = 0;
            D_800E6644_hB70C = D_800E6678_hB70C;
        } while (0);
    }
    D_800E65F8_hB70C.u34.r.x = D_800E65F8_hB70C.r14[D_800E65F8_hB70C.w8].x;
    D_800E65F8_hB70C.u34.r.y = D_800E65F8_hB70C.r14[D_800E65F8_hB70C.w8].y;
    D_800E675C_hB70C = 1;
    func_800A3BFC_hB70C(D_800E65F8_hB70C.w0[D_800E65F8_hB70C.w8], D_800E6644_hB70C);
    func_800A3C78_hB70C(D_800E65F8_hB70C.wC[D_800E65F8_hB70C.w44], D_800E65F8_hB70C.u34.r.w * D_800E65F8_hB70C.u34.r.h / 2);
top:
    while (d = &D_800E667C_hB70C, (d->a = func_800DBB94_hB70C(D_800E6744_hB70C, &D_800E6740_hB70C)) == 0) {
        D_800E1E5C_hB70C = 1;
        func_800DA1A0_hB70C();
        func_800DA1A0_hB70C();
        D_800E1E5C_hB70C = 0;
        if (D_800E6748_hB70C >= D_800E6744_hB70C) {
            goto out;
        }
    }
    if (func_800A4154_hB70C(D_800E667C_hB70C.a, D_800E65F8_hB70C.w0[1 - D_800E65F8_hB70C.w8], D_800E6640_hB70C) == -1) {
        func_800DAC38_hB70C();
        goto top;
    }
    func_800DAC38_hB70C();
out:
    t = VSync_hB70C(-1) + 60;
    while (D_800E675C_hB70C != 0) {
        if (t < VSync_hB70C(-1)) {
            func_800A3AA4_hB70C(1);
            D_800E675C_hB70C = 0;
            break;
        }
        D_800E1E5C_hB70C = 1;
        func_800DA1A0_hB70C();
        D_800E1E5C_hB70C = 0;
    }
    D_800E65F8_hB70C.w8 = 1 - D_800E65F8_hB70C.w8;
    D_800E673C_hB70C = D_800E6644_hB70C;
    D_800E6728_hB70C = D_800E6748_hB70C;
}

typedef struct { s32 w0, w4; u32 w8; u8 p[0x14]; } Hh_hB9A0;
typedef struct { s32 w0; u16 h4, h6; Hh_hB9A0 *w8; } E98_hB9A0;
typedef struct { u8 p[0x20]; u32 w20; } Cs_hB9A0;
typedef struct { u8 p[0x1C]; s32 w1C; } E67_hB9A0;
extern s32 func_800DB9A0_hB9A0(void **, void **) asm("func_800DB9A0");
extern volatile s32 D_800E1E5C_hB9A0 asm("D_800E1E5C");
extern void func_800DA1A0_hB9A0(void) asm("func_800DA1A0");
extern E98_hB9A0 D_800E6798_hB9A0[] asm("D_800E6798");
extern volatile s32 D_800E6750_hB9A0 asm("D_800E6750");
extern volatile Cs_hB9A0 D_8008E3A8_hB9A0 asm("D_8008E3A8");
extern u32 D_800E6760_hB9A0 asm("D_800E6760");
extern u32 D_800E6744_hB9A0 asm("D_800E6744");
extern s32 D_800E6800_hB9A0 asm("D_800E6800");
extern void func_8004AFC4_hB9A0(s32, s32) asm("func_8004AFC4");
extern void func_800DAB8C_hB9A0(void) asm("func_800DAB8C");
extern s32 CdStatus_hB9A0(void) asm("CdStatus");
extern u32 D_800E6764_hB9A0 asm("D_800E6764");
extern volatile s32 D_800E6808_hB9A0 asm("D_800E6808");
extern volatile E67_hB9A0 D_800E6770_hB9A0 asm("D_800E6770");
extern s32 CdControlF_hB9A0(u8, u8 *) asm("CdControlF");
s32 func_800DB9A0_hB9A0(void **a, void **b) {
    Hh_hB9A0 *p;
    u32 k, n;
    D_800E1E5C_hB9A0 = 1;
    func_800DA1A0_hB9A0();
    D_800E1E5C_hB9A0 = 0;
    if (D_800E6798_hB9A0[D_800E6750_hB9A0].h4 == 2) {
        *b = D_800E6798_hB9A0[D_800E6750_hB9A0].w8;
        *a = D_800E6798_hB9A0[D_800E6750_hB9A0].w8 + 1;
        p = D_800E6798_hB9A0[D_800E6750_hB9A0].w8;
        if (D_8008E3A8_hB9A0.w20 * D_800E6760_hB9A0 >= D_800E6744_hB9A0 - 5 && D_800E6800_hB9A0 == 0) {
            D_800E6800_hB9A0 = 1;
            func_8004AFC4_hB9A0(0x14, 0);
        }
        n = p->w8;
        if (n + 1 >= D_8008E3A8_hB9A0.w20) {
            return 0;
        }
        k = D_8008E3A8_hB9A0.w20 - 1;
        if ((s32)(k - n) < 3) {
            return 0;
        }
        func_800DAB8C_hB9A0();
one:
        return 1;
    }
    if (!(CdStatus_hB9A0() & 0x10)) {
        goto one;
    }
    D_8008E3A8_hB9A0.w20 = D_800E6764_hB9A0;
    D_800E6808_hB9A0 = 1;
    D_800E6770_hB9A0.w1C = 0;
    CdControlF_hB9A0(1, 0);
    {
        register s32 r __asm__("$2") = 1; /* FAKE: keeps this return apart from the one at `one` */

        __asm__("" : : "r"(r));
        return r;
    }
}

extern s32 D_800E6734;
extern u8 D_800E6768[];
s32 func_800DBB74(void) {
    return D_800E6768[D_800E6734] != 0;
}

typedef struct { u8 p0[0x24]; s16 h24; s16 h26; s16 h28; s16 h2A; s16 h2C; s16 h2E; s16 h30; s16 h32; u8 p1[0x40 - 0x34]; s16 h40; s16 h42; } E_dbb;
typedef struct { u8 p0[0x10]; u16 h10; u16 h12; } F_dbb;
extern E_dbb D_800E65F8_dbb asm("D_800E65F8");
extern s32 D_800E6808_dbb asm("D_800E6808");
extern volatile s32 D_800E66E8_dbb asm("D_800E66E8");
extern u8 D_800E66BC_dbb asm("D_800E66BC");
extern s32 D_800E6748_dbb asm("D_800E6748");
extern s32 D_800E6648_dbb asm("D_800E6648");
extern s32 D_800E664C_dbb asm("D_800E664C");
extern s32 D_800E6660_dbb asm("D_800E6660");
extern s32 D_800E6678_dbb asm("D_800E6678");
extern s32 D_800E6668_dbb asm("D_800E6668");
extern s32 D_800E6670_dbb asm("D_800E6670");
extern s32 D_800E1E58_dbb asm("D_800E1E58");
extern s32 D_800E6664_dbb asm("D_800E6664");
extern s32 D_800E666C_dbb asm("D_800E666C");
extern s32 D_800E6674_dbb asm("D_800E6674");
s32 func_8031A4DC_dbb(s32 *, F_dbb **) asm("func_8031A4DC");
s32 func_800DB9A0_dbb(s32 *, F_dbb **) asm("func_800DB9A0");
s32 func_800DBB94(s32 arg0, F_dbb **out) {
    s32 a;
    F_dbb *b;
    s32 r;
    s32 t;
    s32 u;
    s32 w;
    if (D_800E6808_dbb == 1) {
        if (D_800E66E8_dbb == 0) {
            func_8004A4AC(3);
            D_800E66E8_dbb = 1;
        }
    } else if (D_800E66E8_dbb == 1) {
        func_8004A518(3);
        D_800E66E8_dbb = 0;
    }
    if (D_800E66BC_dbb) {
        r = func_8031A4DC_dbb(&a, &b);
    } else {
        r = func_800DB9A0_dbb(&a, &b);
    }
    if (r != 0) {
        return 0;
    }
    if (D_800E6748_dbb >= arg0) {
        return 0;
    }
    if (D_800E6648_dbb != b->h10 || D_800E664C_dbb != b->h12 || D_800E6660_dbb == 1) {
        D_800E6648_dbb = b->h10;
        D_800E664C_dbb = b->h12;
        if (D_800E6678_dbb & 1) {
            D_800E65F8_dbb.h40 = 0x18;
            t = D_800E6668_dbb * 3 / 2;
            D_800E65F8_dbb.h24 = t;
            u = D_800E6670_dbb * 3 / 2;
            w = D_800E6648_dbb * 3 / 2;
            D_800E65F8_dbb.h2C = u;
            D_800E65F8_dbb.h28 = t + w;
            D_800E65F8_dbb.h30 = u + w;
        } else {
            if (D_800E1E58_dbb) {
                D_800E65F8_dbb.h24 = D_800E6668_dbb * 3 / 2;
                D_800E65F8_dbb.h2C = D_800E6670_dbb * 3 / 2;
            } else {
                D_800E65F8_dbb.h24 = D_800E6668_dbb;
                D_800E65F8_dbb.h2C = D_800E6670_dbb;
            }
            D_800E65F8_dbb.h40 = 0x10;
            D_800E65F8_dbb.h28 = D_800E65F8_dbb.h24 + D_800E6648_dbb;
            D_800E65F8_dbb.h30 = D_800E65F8_dbb.h2C + D_800E6648_dbb;
        }
        D_800E6664_dbb = 1;
        D_800E6660_dbb = 0;
        D_800E65F8_dbb.h26 = D_800E666C_dbb;
        D_800E65F8_dbb.h2E = D_800E6674_dbb;
        D_800E65F8_dbb.h2A = D_800E666C_dbb + D_800E664C_dbb;
        D_800E65F8_dbb.h32 = D_800E6674_dbb + D_800E664C_dbb;
        D_800E65F8_dbb.h42 = D_800E664C_dbb;
    }
    *out = b;
    return a;
}

extern u8 D_800E1E60[];
extern u8 D_800E66BC;
extern s32 D_8006B4CC;
void func_8003F8C4(u8 *);
void func_800A3D34(s32);
void func_80028614(s32);
void func_800DBE64(void) {
    VSync(0);
    func_8003F8C4(D_800E1E60);
    VSync(0);
    func_800A3D34(0);
    func_800A3AA4(0);
    VSync(0);
    if (D_800E66BC == 0) {
        func_800DA6E0();
    } else {
        func_80028614(D_8006B4CC);
    }
}

typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; } S800E65F8;
extern S800E65F8 D_800E65F8;
extern s32 D_800E6640;
extern s32 D_800E6760;
extern s32 D_800E6704;
void func_8004AF74(void);
void func_800DBEE0(void) {
    func_800DBE64();
    DrawSync(0);
    VSync(0);
    func_8004AF74();
    func_8003D504(D_800E65F8.a);
    func_8003D504(D_800E65F8.b);
    func_8003D504(D_800E65F8.d);
    func_8003D504(D_800E65F8.e);
    func_8003D504(D_800E6640);
    func_800DA874();
    if (D_800E6760 == 2) {
        func_8003D504(D_800E6704);
    }
    D_800E65F8.b = 0;
    D_800E65F8.a = 0;
}

typedef struct { s16 x, y, w, h; } Rc_hBF90;
typedef struct { u8 p[0x2718]; s16 h2718[0x180]; u8 b2A18[0x3CC]; u8 b2DE4, b2DE5; } Em_hBF90;
extern s32 func_800DBF90_hBF90(u32, s32, s32) asm("func_800DBF90");
extern u8 D_8006B479_hBF90 asm("D_8006B479");
extern s32 D_8006B3E8_hBF90 asm("D_8006B3E8");
extern s32 D_800E21F8, D_800E21F0_hBF90 asm("D_800E21F0");
extern u8 D_8006B3F4, D_8006B456_hBF90 asm("D_8006B456");
extern volatile u16 D_8007E9E8_hBF90 asm("D_8007E9E8");
extern Em_hBF90 D_8006EBC8_hBF90 asm("D_8006EBC8");
extern s32 rand_hBF90(void) asm("rand");
extern u16 D_8007238C_hBF90 asm("D_8007238C");
extern void func_800DD6F0_hBF90(s32) asm("func_800DD6F0");
extern void func_80041AEC_hBF90(s32) asm("func_80041AEC");
extern void func_80042004_hBF90(s32) asm("func_80042004");
extern void func_80041C0C_hBF90(s32) asm("func_80041C0C");
extern void func_8003D504_hBF90(s32) asm("func_8003D504");
extern void MoveImage2_hBF90(Rc_hBF90 *, s32, s32) asm("MoveImage2");
extern void func_80042214_hBF90(s32) asm("func_80042214");
extern s32 func_8003BAF0_hBF90(s32) asm("func_8003BAF0");
extern void func_8003FA64_hBF90(void) asm("func_8003FA64");
extern s32 VSync_hBF90(s32) asm("VSync");
extern void SetDispMask_hBF90(s32) asm("SetDispMask");
extern void func_801D3174_hBF90(s32) asm("func_801D3174");
extern s32 D_800E21E8, D_800E21EC_hBF90 asm("D_800E21EC");
extern void func_801D2900_hBF90(s32) asm("func_801D2900");
extern void func_801D2804_hBF90(s32) asm("func_801D2804");
extern void func_801D2C1C_hBF90(s32) asm("func_801D2C1C");
extern void func_801D3034_hBF90(s32) asm("func_801D3034");
extern void ResetGraph_hBF90(s32) asm("ResetGraph");
extern void func_8003BB78_hBF90(s32) asm("func_8003BB78");
s32 func_800DBF90_hBF90(u32 a, s32 b, s32 c) {
    Rc_hBF90 r;
    s32 i, v;
    s32 old;

    D_8006B479_hBF90 = 2;
    old = D_8006B3E8_hBF90;
    D_8006B3E8_hBF90 = 2;
    D_800E21F8 = 0;
    D_800E21F0_hBF90 = 0;
    if (D_8006B3F4 | D_8006B456_hBF90) {
        if (D_8007E9E8_hBF90 & 4) {
            for (i = 0; i < 0x100; i++) {
                D_8006EBC8_hBF90.h2718[i] = i + 1;
                D_8006EBC8_hBF90.b2A18[i] = rand_hBF90() % 100;
            }
        }
        if (D_8007E9E8_hBF90 & 1) {
            D_8007238C_hBF90 = 0xFFFF;
        }
        if (D_8007E9E8_hBF90 & 0x40) {
            func_800DD6F0_hBF90(0x72);
        }
    }
    switch (a) {
    case 1:
        if (!(D_8006B3F4 | D_8006B456_hBF90)) {
            D_800E21F8 = 1;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 0x10:
    case 0x20:
    case 0x21:
    case 0x22:
        break;
    }
    func_80041AEC_hBF90(b);
    func_80042004_hBF90(b);
    func_80041C0C_hBF90(b);
    func_8003D504_hBF90(b);
    if (D_8006EBC8_hBF90.b2DE4 == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2_hBF90(&r, 0x240, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2_hBF90(&r, 0, 0x1C0);
    } else if (D_8006EBC8_hBF90.b2DE5 == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2_hBF90(&r, 0x280, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2_hBF90(&r, 0, 0x1C1);
    }
    func_80041AEC_hBF90(c);
    func_80042004_hBF90(c);
    __asm__(".section .rodata\n.word 0\n.section .text"); /* FAKE: the zero word that pads the first jump table to 8 bytes */
    func_80042214_hBF90(c);
    v = func_8003BAF0_hBF90(0);
    func_8003FA64_hBF90();
    VSync_hBF90(0);
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x30:
        SetDispMask_hBF90(0);
        func_801D3174_hBF90(a);
        break;
    case 0x10:
        func_801D2900_hBF90(D_800E21E8);
        break;
    case 0x20:
        func_801D2804_hBF90(D_800E21EC_hBF90);
        break;
    case 0x21:
        func_801D2C1C_hBF90(D_800E21EC_hBF90);
        break;
    case 0x22:
        func_801D3034_hBF90(D_800E21EC_hBF90);
        break;
    }
    ResetGraph_hBF90(1);
    func_8003BB78_hBF90(v);
    func_80041C0C_hBF90(c);
    func_8003D504_hBF90(c);
    D_8006B3E8_hBF90 = old;
    D_8006B479_hBF90 = 0;
    return D_800E21F0_hBF90;
}

extern s32 D_800E21F4;
void func_800DC308(void) {
    D_800E21F4 = 1;
}

void func_800DC318(void) {
    D_800E21F4 = 0;
}

typedef struct { u8 b0, b1; u8 p0[0x2E]; u16 h30[8]; u16 h40[0x34]; u32 wA8, wAC, wB0, wB4; s16 hB8; u8 p1[0x12]; } Ch_hC324;
typedef union { Ch_hC324 c[1]; struct { u8 p[0x2354]; u16 h2354; } b; struct { u8 p[0x2B98]; u16 id[1]; } i; struct { u8 p[0x2DE4]; u8 k[1]; } k; struct { u8 p[0x30B0]; u32 f; } f; } Sv_hC324;
extern Sv_hC324 D_8006EBC8_hC324 asm("D_8006EBC8");
void func_8002BB70_hC324(s32) asm("func_8002BB70");
void func_8004A428_hC324(s32) asm("func_8004A428");
void func_8004582C_hC324(s32) asm("func_8004582C");
s32 func_80044924_hC324(s32) asm("func_80044924");
void * func_8003D8F4_hC324(s32, s32, s32) asm("func_8003D8F4");
void func_80045F14_hC324(s32, void *, s32) asm("func_80045F14");
void func_80044EE0_hC324(s32) asm("func_80044EE0");
void func_800DC7EC_hC324(void *, s32, s32, s32, s32) asm("func_800DC7EC");
void func_8003D504_hC324(void *) asm("func_8003D504");
extern s32 D_80071C78_hC324 asm("D_80071C78");
extern s32 D_8007E6AC_hC324 asm("D_8007E6AC");
extern s32 D_800641C4_hC324 asm("D_800641C4");
extern s32 D_8007E7A4_hC324 asm("D_8007E7A4");
/* Apply the saved options and, if asked, load the window image. */
void func_800DC324(s32 load) {
    s32 c = D_80071C78_hC324;
    void *p;

    D_8007E6AC_hC324 = 0;
    if (c & 0x200) {
        D_8007E6AC_hC324 = 1;
    }
    if (c & 0x800) {
        D_8007E6AC_hC324 |= 2;
    }
    if (c & 0x400) {
        func_8002BB70_hC324(1);
    } else {
        func_8002BB70_hC324(0);
    }
    if (D_80071C78_hC324 & 4) {
        func_8004A428_hC324(1);
    } else {
        func_8004A428_hC324(0);
    }
    if (D_80071C78_hC324 & 0x100) {
        D_800641C4_hC324 = 0;
    } else {
        D_800641C4_hC324 = 1;
    }
    if (!(D_8006EBC8_hC324.f.f & 8)) {
        D_8007E7A4_hC324 = 0;
    }
    if (load) {
        func_8004582C_hC324(5);
        p = func_8003D8F4_hC324(func_80044924_hC324(D_8007E7A4_hC324 + 0x725), 0, 6);
        func_80045F14_hC324(D_8007E7A4_hC324 + 0x725, p, 0);
        func_80044EE0_hC324(0);
        func_800DC7EC_hC324(p, 0x100, 0x1FD, 0x380, 0);
        func_8003D504_hC324(p);
    }
    D_8006EBC8_hC324.b.h2354 = D_8007E7A4_hC324;
}

void func_800DC498(s32 arg0, u16 arg1) {
    s32 i;
    D_800E6910.h0 = arg1;
    for (i = 0; i < D_800E6910.h0; i++) {
        D_800E6910.a[i] = arg0 + i;
        D_800E6910.b[i] = 0;
    }
}

void func_800DC4DC(s32 arg0, s32 arg1, s32 arg2) {
    D_800E6910.h0 = arg0;
    D_800E6910.a[arg1] = arg2;
    D_800E6910.b[arg1] = 0;
}

void func_800DC4FC(void) {
    u16 a = D_800E6910.a[0];
    u16 b = D_800E6910.b[0];
    s32 i;
    for (i = 0; i < D_800E6910.h0 - 1; i++) {
        D_800E6910.a[i] = D_800E6910.a[i + 1];
        D_800E6910.b[i] = D_800E6910.b[i + 1];
    }
    D_800E6910.a[D_800E6910.h0 - 1] = a;
    D_800E6910.b[D_800E6910.h0 - 1] = b;
    D_800E6910.h52 = 2;
    D_800E6910.h54 = D_800E6910.h0 - 1;
}

typedef struct { u16 n; u16 a[20]; u16 b[20]; u16 h52, h54; } Hs_hC5B0;
extern Hs_hC5B0 D_800E6910_hC5B0 asm("D_800E6910");
/* Rotate the two history lists so the last entry comes first. */
void func_800DC5B0(void) {
    s32 i;
    s32 j;
    u16 a, b;

    j = D_800E6910_hC5B0.n - 1;
    a = D_800E6910_hC5B0.a[j];
    b = D_800E6910_hC5B0.b[j];
    i = j;
    while (i > 0) {
        D_800E6910_hC5B0.a[i] = D_800E6910_hC5B0.a[i - 1];
        D_800E6910_hC5B0.b[i] = D_800E6910_hC5B0.b[i - 1];
        j = i - 1;
        i = j;
    }
    D_800E6910_hC5B0.a[0] = a;
    D_800E6910_hC5B0.b[0] = b;
    D_800E6910_hC5B0.h52 = 1;
    D_800E6910_hC5B0.h54 = 0;
}

void func_800DC624(void) {
    D_800E6910.h52 = 3;
    D_800E6910.h54 = 0;
}

extern u16 D_800E6962;
u16 func_800DC63C(void) {
    return D_800E6962;
}

u16 func_800DC64C(s32 arg0) {
    return D_800E6910.a[arg0];
}

u16 func_800DC668(s32 arg0) {
    return D_800E6910.b[arg0];
}

s32 func_800DC684(void) {
    s32 m = D_800E6910.h52;
    switch (m) {
    case 0:
        return 0;
    case 1:
    case 2:
        D_800E6910.h52 = 0;
        break;
    case 3:
        if (D_800E6910.h54 < D_800E6910.h0) {
            D_800E6910.h52 = m;
        } else {
            D_800E6910.h52 = 0;
        }
        break;
    }
    func_800DC64C(D_800E6910.h54);
    D_800E6910.h54++;
    return D_800E6910.h52;
}

s32 func_800DC738(void) {
    s32 m = D_800E6910.h52;
    switch (m) {
    case 0:
        return 0;
    case 1:
    case 2:
        D_800E6910.h52 = 0;
        break;
    case 3:
        if (D_800E6910.h54 < D_800E6910.h0) {
            D_800E6910.h52 = m;
        } else {
            D_800E6910.h52 = 0;
        }
        break;
    }
    func_800DC64C(D_800E6910.h54);
    D_800E6910.h54++;
    return D_800E6910.h52;
}

typedef struct { s16 x, y, w, h; } Rc_hC7EC;
extern s32 LoadImage_hC7EC(Rc_hC7EC *, s32 *) asm("LoadImage");
extern s32 DrawSync_hC7EC(s32) asm("DrawSync");
void func_800DC7EC(s32 *tim, s32 cx, s32 cy, s32 px, s32 py) {
    Rc_hC7EC r;
    s32 *p = tim + 2;
    if (tim[1] & 8) {
        p = (s32 *)((u8 *)p + tim[2]);
        r = *(Rc_hC7EC *)(tim + 3);
        if (cx | cy) {
            r.x = cx;
            r.y = cy;
        }
        LoadImage_hC7EC(&r, tim + 5);
        DrawSync_hC7EC(0);
    }
    cx = (s32)p;
    r = *(Rc_hC7EC *)((s32 *)cx + 1);
    if (px | py) {
        r.x = px;
        r.y = py;
    }
    LoadImage_hC7EC(&r, (s32 *)cx + 3);
    DrawSync_hC7EC(0);
}

typedef struct { s32 a; s32 b; } S800E6840;
extern S800E6840 D_800E6840_s asm("D_800E6840");
extern s32 D_800E6838;
void func_800DC8C8(void) {
    D_800E6840_s.a = 0;
    D_800E6840_s.b = 0;
    D_800E6838 = 2;
}

typedef struct { s32 a; s32 n; u8 b[0x20]; s32 w[8]; } S800E6840b;
extern S800E6840b D_800E6840_t asm("D_800E6840");
void func_800DC8E8(s32 arg0, s32 arg1) {
    s32 i = D_800E6840_t.n;
    D_800E6840_t.w[i] = arg0;
    D_800E6840_t.b[i] = arg1;
    D_800E6840_t.n++;
}

extern s32 D_800E6840;
s32 func_800DC920(s32 arg0) {
    return arg0 < D_800E6840;
}

s32 func_800DC930(void) {
    return D_800E6840_s.a >= D_800E6840_s.b;
}

typedef struct { s32 a; s32 b; u8 p[0xA0]; u8 c[1]; } S800E6840d;
extern S800E6840d D_800E6840_v asm("D_800E6840");
extern s32 D_800E6838;
s32 func_800DC950(void) {
    if (D_800E6838 != 0) {
        D_800E6838--;
        return 0;
    }
    if (D_800E6840_v.a >= D_800E6840_v.b) {
        return 1;
    }
    D_800E6840_v.c[D_800E6840_v.a] = 0;
    D_800E6840_v.a++;
    return 0;
}

s32 func_800DC920(s32);
s32 func_800DC9B0(s32 arg0, s32 arg1, s32 arg2) {
    return func_800DC920(arg2) != 0;
}

typedef struct { s32 a; s32 b; u8 p[0xA0]; u8 c[1]; } S800E6840c;
extern S800E6840c D_800E6840_u asm("D_800E6840");
s32 func_800DC9D0(void) {
    if (D_800E6840_u.a >= D_800E6840_u.b) {
        return 1;
    }
    D_800E6840_u.c[D_800E6840_u.a] = 0;
    D_800E6840_u.a++;
    return 0;
}

s32 func_800DCA10(s32 arg0, s32 arg1, s32 arg2) {
    return func_800DC920(arg2) != 0;
}

u32 func_800DCA30(s32 arg0) {
    if (arg0 < 0x20) {
        return D_8006EBC8_c.f2DD8[0] & ~D_8006EBC8_c.f379C[0] & (1 << arg0);
    }
    return D_8006EBC8_c.f2DD8[1] & ~D_8006EBC8_c.f379C[1] & (1 << (arg0 - 0x20));
}

s32 func_800DCA94(s32 arg0, s32 arg1) {
    u8 v = D_8006EBC8_h.t[arg0 * 24 + arg1 / 2];
    if (!(arg1 & 1)) {
        return v & 0xF;
    }
    return v >> 4;
}

void func_800DCADC(s32 arg0, s32 arg1, s32 arg2) {
    s32 val;
    if (arg1 & 1) {
        val = arg2 << 4;
        arg2 = 0xF;
    } else {
        val = arg2 & 0xF;
        arg2 = 0xF0;
    }
    D_8006EBC8_h.t[arg0 * 24 + arg1 / 2] = (D_8006EBC8_h.t[arg0 * 24 + arg1 / 2] & arg2) | val;
}

typedef struct { u8 p[0x30]; u16 h30[8], h40[0x46]; } Ch_hCB3C;
typedef struct { u8 p[0x2DE4]; u8 b2DE4[0x590], b3374[0x100]; } Bg_hCB3C;
typedef struct { u32 w0; u8 p[0x28]; } It_hCB3C;
extern s32 func_800DCB3C_hCB3C(s32, It_hCB3C *) asm("func_800DCB3C");
extern Ch_hCB3C D_8006EBC8_hCB3C[] asm("D_8006EBC8");
extern s32 func_800DD68C_hCB3C(s32) asm("func_800DD68C");
s32 func_800DCB3C_hCB3C(s32 a, It_hCB3C *b) {
    s32 k = 0;
    s32 i, j, c;
    u16 *h, *g;
    u16 m;

    c = ((Bg_hCB3C *)D_8006EBC8_hCB3C)->b2DE4[a];
    h = D_8006EBC8_hCB3C[c].h40;
    g = D_8006EBC8_hCB3C[c].h30;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((g[i] >> j) & 1) {
                m = h[k];
                if (!(m & 0x4000) && (b[m & 0xC000].w0 & 0x30) == 0x10) {
                    while (((Bg_hCB3C *)D_8006EBC8_hCB3C)->b3374[k * a] < 10) {
                        if (func_800DD68C_hCB3C(h[k] & 0xC0) == 0) {
                            break;
                        }
                    }
                }
                k++;
            }
        }
    }
    return 0;
}

void func_800DCCE8(u16 *k, u8 *v, s32 n) {
    s32 i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 a = k[i];
            u16 b = k[j];
            if (b < a || a == 0) {
                u8 t;
                k[i] = b;
                k[j] = a;
                t = v[i];
                v[i] = v[j];
                v[j] = t;
            }
        }
    }
}

void func_800DCD7C(u16 *k, u8 *v, s32 n) {
    s32 i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 a = k[i];
            u16 b = k[j];
            if (a < b || a == 0) {
                u8 t;
                k[i] = b;
                k[j] = a;
                t = v[i];
                v[i] = v[j];
                v[j] = t;
            }
        }
    }
}

typedef struct { u8 p[0x2B98]; u16 a[0xC0]; u8 b[0xC0]; } S_dce;
extern S_dce D_8006EBC8_dce asm("D_8006EBC8");
void func_800DCD7C(u16 *, u8 *, s32);
void func_800DCCE8(u16 *, u8 *, s32);
s32 func_800DCE10(u16 *out16, u8 *out8, u16 *buf16, u8 *buf8, s32 lo, s32 hi, s32 mode) {
    s32 i, j, n;
    for (n = i = 0; i < 0xC0; i++) {
        s32 v = D_8006EBC8_dce.a[i];
        if (v >= lo && v <= hi) {
            buf16[n] = v;
            buf8[n] = D_8006EBC8_dce.b[i];
            n++;
            D_8006EBC8_dce.a[i] = 0;
            D_8006EBC8_dce.b[i] = 0;
        }
    }
    if (mode) {
        func_800DCD7C(buf16, buf8, n);
    } else {
        func_800DCCE8(buf16, buf8, n);
    }
    for (j = i = 0; i < n; i++) {
        out16[j] = buf16[i];
        out8[j++] = buf8[i];
    }
    return j;
}

typedef struct { u8 b0, b1; u8 p[0xCA]; } Ch_hCF40;
typedef struct { Ch_hCF40 c[0x36]; u8 p[0x90]; u16 it[0xC0]; u8 cnt[0xC0]; } Gs_hCF40;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } It_hCF40;
extern void *func_8003D8F4_hCF40(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_hCF40(void *) asm("func_8003D504");
extern void func_800DCCE8_hCF40(u16 *, u8 *, s32) asm("func_800DCCE8");
extern s32 func_800DCE10_hCF40(u16 *, u8 *, u16 *, u8 *, s32, s32, s32) asm("func_800DCE10");
extern Gs_hCF40 D_8006EBC8_hCF40 asm("D_8006EBC8");
/* Sort the element inventory: by character chr's colour, by grade or by kind. */
s32 func_800DCF40(s32 mode, s32 chr, It_hCF40 *info) {
    s32 n = 0;
    s32 i, m, c, opp, id;
    u16 *a, *ta;
    u8 *b, *tb;

    c = D_8006EBC8_hCF40.c[chr].b1 & 0xFC;
    switch (c) {
    case 4:
        opp = 0x40;
        break;
    case 8:
        opp = 0x10;
        break;
    case 0x10:
        opp = 8;
        break;
    case 0x20:
        opp = 0x80;
        break;
    case 0x40:
        opp = 4;
        break;
    case 0x80:
        opp = 0x20;
        break;
    }
    a = func_8003D8F4_hCF40(0x180, 0, 6);
    b = func_8003D8F4_hCF40(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        a[i] = 0;
        b[i] = 0;
    }
    ta = func_8003D8F4_hCF40(0x180, 0, 6);
    tb = func_8003D8F4_hCF40(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ta[i] = 0;
        tb[i] = 0;
    }
    switch (mode) {
    case 0:
        for (i = 0, m = 0; i < 0xC0; i++) {
            if (D_8006EBC8_hCF40.it[i] != 0) {
                id = D_8006EBC8_hCF40.it[i];
                if (!(info[id].b5 & c)) continue;
                ta[m] = id;
                tb[m] = D_8006EBC8_hCF40.cnt[i];
                m++;
                D_8006EBC8_hCF40.it[i] = 0;
                D_8006EBC8_hCF40.cnt[i] = 0;
            }
        }
        func_800DCCE8_hCF40(ta, tb, m);
        n = 0;
        for (i = 0; i < m; i++) {
            a[n] = ta[i];
            b[n] = tb[i];
            n++;
        }
        for (i = 0, m = 0; i < 0xC0; i++) {
            if (D_8006EBC8_hCF40.it[i] != 0) {
                id = D_8006EBC8_hCF40.it[i];
                if (!(info[id].b5 & opp)) continue;
                ta[m] = id;
                tb[m] = D_8006EBC8_hCF40.cnt[i];
                m++;
                D_8006EBC8_hCF40.it[i] = 0;
                D_8006EBC8_hCF40.cnt[i] = 0;
            }
        }
        func_800DCCE8_hCF40(D_8006EBC8_hCF40.it, D_8006EBC8_hCF40.cnt, 0xC0);
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8_hCF40.it[i] != 0) {
                a[n] = D_8006EBC8_hCF40.it[i];
                b[n] = D_8006EBC8_hCF40.cnt[i];
                n++;
                D_8006EBC8_hCF40.it[i] = 0;
                D_8006EBC8_hCF40.cnt[i] = 0;
            }
        }
        for (i = 0; i < m; i++) {
            a[n] = ta[i];
            b[n] = tb[i];
            n++;
        }
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 49, 9999, 0);
        break;
    case 1:
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 1, 48, 1);
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 49, 9999, 0);
        break;
    case 2:
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 128, 128, 0);
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 85, 107, 0);
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 49, 84, 0);
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 1, 48, 1);
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 108, 125, 1);
        n += func_800DCE10_hCF40(&a[n], &b[n], ta, tb, 1, 9999, 0);
        break;
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8_hCF40.it[i] = a[i];
        D_8006EBC8_hCF40.cnt[i] = b[i];
    }
    func_8003D504_hCF40(a);
    func_8003D504_hCF40(b);
    func_8003D504_hCF40(ta);
    func_8003D504_hCF40(tb);
    return n;
}

typedef struct { u8 b0, b1; u8 p0[0x2E]; u16 h30[8]; u16 h40[0x34]; u32 wA8, wAC, wB0, wB4; s16 hB8; u8 p1[0x12]; } Ch_hD534;
typedef union { Ch_hD534 c[1]; struct { u8 p[0x2354]; u16 h2354; } b; struct { u8 p[0x2B98]; u16 id[1]; } i; struct { u8 p[0x2DE4]; u8 k[1]; } k; struct { u8 p[0x30B0]; u32 f; } f; } Sv_hD534;
extern Sv_hD534 D_8006EBC8_hD534 asm("D_8006EBC8");
typedef struct { u32 who[2]; u8 p[3]; u8 k; u8 p2[4]; } It_hD534;
typedef struct { s32 w; u8 b4, b5; u8 p[0x26]; } Eq_hD534;
/* List inventory slots usable by `who`; 0x4000 marks the ones that can be equipped. */
s32 func_800DD534(s32 all, s32 who, It_hD534 *it, Eq_hD534 *eq, s16 *out) {
    s32 n = 0;
    s32 mask = 0x80;
    s32 e = -1;
    s32 i;
    u32 bit;

    for (i = 0xBF; i >= 0; i--) {
        out[i] = e;
    }
    if (all) {
        n += 2;
        out[0] = -1;
        out[1] = -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_hD534.i.id[i] != 0) {
            if ((it[D_8006EBC8_hD534.i.id[i]].k & mask) || all) {
                out[n] = i;
                if (who < 0x20) {
                    bit = it[D_8006EBC8_hD534.i.id[i]].who[0] >> who;
                } else {
                    bit = it[D_8006EBC8_hD534.i.id[i]].who[1] >> (who - 0x20);
                }
                if (bit & 1) {
                    out[n] = i | 0x4000;
                }
                if (eq[D_8006EBC8_hD534.i.id[i]].w < 0 && eq[D_8006EBC8_hD534.i.id[i]].b5 != D_8006EBC8_hD534.c[who].b1) {
                    out[n] = i;
                }
                n++;
            }
        }
    }
    return n;
}

typedef struct { u8 p[0x2B98]; u16 h[0xC0]; u8 b[0xC0]; } S8006EBC8_2B98;
extern S8006EBC8_2B98 D_8006EBC8_2B98 asm("D_8006EBC8");
s32 func_800DD68C(s32 arg0) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_2B98.h[i] == arg0) {
            if (D_8006EBC8_2B98.b[i] != 0) {
                D_8006EBC8_2B98.b[i]--;
                r = 1;
                if (D_8006EBC8_2B98.b[i] == 0) {
                    D_8006EBC8_2B98.h[i] = 0;
                }
                break;
            }
        }
    }
    return r;
}

typedef struct { u8 p[0x2B98]; u16 h[0xC0]; u8 b[0xC0]; } S8006EBC8_2B98b;
extern S8006EBC8_2B98b D_8006EBC8_2B98b asm("D_8006EBC8");
s32 func_800DD6F0(s32 id) {
    s32 found = 0;
    s32 i;
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_2B98b.h[i] == id) {
            if (D_8006EBC8_2B98b.b[i] < 99) {
                D_8006EBC8_2B98b.b[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8_2B98b.h[i] == 0) {
                D_8006EBC8_2B98b.h[i] = id;
                D_8006EBC8_2B98b.b[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

typedef struct { u8 b0, b1; u8 p0[0x2E]; u16 h30[8]; u16 h40[0x34]; u32 wA8, wAC, wB0, wB4; s16 hB8; u8 p1[0x12]; } Ch_hD798;
typedef union { Ch_hD798 c[1]; struct { u8 p[0x2354]; u16 h2354; } b; struct { u8 p[0x2B98]; u16 id[1]; } i; struct { u8 p[0x2DE4]; u8 k[1]; } k; struct { u8 p[0x30B0]; u32 f; } f; } Sv_hD798;
extern Sv_hD798 D_8006EBC8_hD798 asm("D_8006EBC8");
/* List the elements of row `row` that slot `who` has free; returns the count. */
s32 func_800DD798(s32 who, s32 row, s16 *out) {
    s32 n = 0;
    s32 cnt = 0;
    s32 e = -1;
    s32 i, b;
    u16 *own, *el;

    
    own = D_8006EBC8_hD798.c[D_8006EBC8_hD798.k.k[who]].h30;
    el = D_8006EBC8_hD798.c[D_8006EBC8_hD798.k.k[who]].h40;
    for (b = 10; b >= 0; b--) {
        out[b] = e;
    }
    for (i = 0; i < 8; i++) {
        for (b = 0; b < 11; b++) {
            if ((own[i] >> b) & 1) {
                if (!(el[n] & 0x4000) && i == row) {
                    out[b] = el[n] & 0x3FFF;
                    cnt++;
                }
                n++;
            }
        }
    }
    return cnt;
}

extern S8006EBC8_2B98b D_8006EBC8_m2c_b12 asm("D_8006EBC8");
s32 func_800DD878(s32 arg0, s32 arg1, s32 arg2)
{
  u8 *base = &D_8006EBC8_m2c_b12.p[arg0];
  u8 *b40;
  u8 *p30;
  u16 *a0;
  s32 off = base[0x2DE4] * 204;
  s32 n = 0;
  s32 best = n;
  s32 i = n;
  s32 j = 0;
  s32 v;

  b40 = &D_8006EBC8_m2c_b12.p[0x40] + off;
  p30 = &D_8006EBC8_m2c_b12.p[0x30] + off;
  for (; i < 8; i++) {
      j = 0;
      v = *(u16 *) p30;
      a0 = (u16 *) (n * 2 + (u32) b40);
      for (; j < 11; j++) {
          if ((v >> j) & 1) {
              if (!(*a0 & 0x4000) && (i == arg1) && (arg2 == j)) {
                  best = n;
              }
              a0 += 1;
              n += 1;
          }
      }
      p30 += 2;
  }
  return best;
}

typedef struct { u8 p[0x2718]; u16 cnt[0x180]; } S_dd9;
extern S_dd9 D_8006EBC8_dd9 asm("D_8006EBC8");
void func_800DD934(s16 *list) {
    s32 n = 0;
    u16 *buf = (u16 *)func_8003D8F4(0x300, n, 6);
    s32 i;
    u16 v = 0x4000;
    for (i = 0x17F; i >= 0; i--) {
        buf[i] = v;
    }
    n++;
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && D_8006EBC8_dd9.cnt[list[i] & 0x3FFF] >= 0x20) {
            buf[n++] = list[i];
        }
    }
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && D_8006EBC8_dd9.cnt[list[i] & 0x3FFF] < 0x20) {
            buf[n++] = list[i];
        }
    }
    for (i = 0; i < 0x180; i++) {
        list[i] = buf[i];
    }
    func_8003D504((s32)buf);
}

typedef struct { u32 w0, w4; u8 p[2]; u8 bA, bB; } Tb_hDA88;
typedef struct { u8 p[0xA]; u16 hA; u8 p1[0x10]; } It_hDA88;
typedef struct { u8 p[0x24]; u16 h24[3]; u8 p1[0xA2]; } Ch_hDA88;
typedef struct { Ch_hDA88 c[48]; u8 pp[0xD8]; u16 h2718[0x180]; } Gm_hDA88;
extern Gm_hDA88 D_8006EBC8_hDA88 asm("D_8006EBC8");
extern void func_800DD934_hDA88(u16 *) asm("func_800DD934");
s32 func_800DDA88(s32 type, s32 side, s32 ch, Tb_hDA88 *tb, It_hDA88 *it, u16 *list, s32 slot) {
    s32 i, j, n;
    s16 e;
    s32 mask = 0;
    switch (side) {
    case 0:
        mask = 0xF;
        break;
    case 1:
        mask = 0xF0;
        break;
    case 2:
        mask = 0xFF;
        break;
    }
    e = 0x4000;
    for (i = 0x17F; i >= 0; i--) {
        list[i] = e;
    }
    slot = D_8006EBC8_hDA88.c[ch].h24[slot];
    for (i = 0, n = 0; i < 0x180; i++) {
        if (D_8006EBC8_hDA88.h2718[i] != 0 && ((type == 2 && D_8006EBC8_hDA88.h2718[i] < 0x20) || (tb[D_8006EBC8_hDA88.h2718[i]].bA & mask) == type)) {
            list[n] = i;
            if (ch < 0x20) {
                if ((tb[D_8006EBC8_hDA88.h2718[i]].w0 >> ch) & 1) {
                    s32 w = -0x8000;
                    list[n] = i | w;
                }
            } else {
                u32 x = tb[D_8006EBC8_hDA88.h2718[i]].w4;
                if ((x >> (ch - 0x20)) & 1) {
                    s32 w = -0x8000;
                    list[n] = i | w;
                }
            }
            if (type == 2) {
                it[0].hA = 0;
                if ((it[slot].hA & it[D_8006EBC8_hDA88.h2718[i]].hA) == 0) {
                    for (j = 0; j < 3; j++) {
                        if (it[D_8006EBC8_hDA88.c[ch].h24[j]].hA & it[D_8006EBC8_hDA88.h2718[i]].hA) {
                            list[n] &= 0x7FFF;
                        }
                    }
                }
            }
            n++;
        }
    }
    if (type == 2) {
        func_800DD934_hDA88(list);
    }
    return n + 1;
}

typedef struct { u8 p[0x2718]; u16 h[0x180]; u8 b[0x180]; } S8006EBC8_2718;
extern S8006EBC8_2718 D_8006EBC8_2718 asm("D_8006EBC8");
s32 func_800DDD44(s32 arg0) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8_2718.h[i] == arg0) {
            if (D_8006EBC8_2718.b[i] != 0) {
                D_8006EBC8_2718.b[i]--;
                r = 1;
                if (D_8006EBC8_2718.b[i] == 0) {
                    D_8006EBC8_2718.h[i] = 0;
                }
                break;
            }
        }
    }
    return r;
}

typedef struct { u8 p[0x2718]; u16 h[0x180]; u8 b[0x180]; } S8006EBC8_2718b;
extern S8006EBC8_2718b D_8006EBC8_2718b asm("D_8006EBC8");
s32 func_800DDDA8(s32 id) {
    s32 found = 0;
    s32 i;
    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8_2718b.h[i] == id) {
            if (D_8006EBC8_2718b.b[i] < 99) {
                D_8006EBC8_2718b.b[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8_2718b.h[i] == 0) {
                D_8006EBC8_2718b.h[i] = id;
                D_8006EBC8_2718b.b[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

typedef struct { s16 lo; s16 hi; } H_dde;
extern s32 D_800E6810[];
extern s32 D_8007EE0C;
extern s16 D_1F800010;
void func_8004257C(s16, s16, s32, s32, s32, s32, s32);
void func_800DDE50(s32 x, s32 y, s32 k, s32 mode, s32 e) {
    s32 h = ((H_dde *)&D_800E6810[k])->hi;
    switch (mode) {
    case 0:
        func_8004257C(x, y - h, e, 5, D_8007EE0C + 0x10, 0, 0x808080);
        break;
    case 1:
        func_8004257C(x, y + h, e, 7, D_8007EE0C + 0x10, 0, 0x808080);
        break;
    }
    if (D_800E6810[k] > 0x40000) {
        D_800E6810[k] = 0;
    } else {
        D_800E6810[k] += D_1F800010 * 0x3000;
    }
}

extern void func_800DDF50_hDF50(s32, s32, void *) asm("func_800DDF50");
extern u8 *D_1F800014_hDF50 asm("D_1F800014");
extern u8 *D_1F80000C_hDF50 asm("D_1F80000C");
extern s8 D_8006B3EF_hDF50 asm("D_8006B3EF");
extern volatile u16 D_8007E9E8_hDF50 asm("D_8007E9E8");
extern s32 D_8007EE0C_hDF50 asm("D_8007EE0C");
extern void func_8004257C_hDF50(s16, s16, void *, s32, s32, s32, s32) asm("func_8004257C");
void func_800DDF50_hDF50(s32 x, s32 y, void *tb) {
    s32 t[14] = { 4, 1, 0x8000, 0x2000, 0x1000, 0x4000, 0x100, 0x800, 0x20, 0x40, 0x80, 0x10, 8, 2 };
    s32 col[14];
    s32 i, sx;

    if (D_1F800014_hDF50 + 0x320 <= D_1F80000C_hDF50 && D_8006B3EF_hDF50 != 0) {
        for (i = 0; i < 14; i++) {
            if (D_8007E9E8_hDF50 & t[i]) {
                col[i] = 0x808080;
            } else {
                col[i] = 0x303030;
            }
        }
        sx = x + 0x10;
        func_8004257C_hDF50(sx, y + 0x20, tb, 0xA9, D_8007EE0C_hDF50, 0, col[0]);
        func_8004257C_hDF50(sx, y + 0x20, tb, 0xAA, D_8007EE0C_hDF50, 0, col[1]);
        func_8004257C_hDF50(sx, y + 0x40, tb, 0xA3, D_8007EE0C_hDF50, 0, col[2]);
        func_8004257C_hDF50(sx, y + 0x40, tb, 0xA4, D_8007EE0C_hDF50, 0, col[3]);
        func_8004257C_hDF50(sx, y + 0x40, tb, 0xA5, D_8007EE0C_hDF50, 0, col[4]);
        func_8004257C_hDF50(sx, y + 0x40, tb, 0xA6, D_8007EE0C_hDF50, 0, col[5]);
        sx = x + 0x2E;
        func_8004257C_hDF50(sx, y + 0x50, tb, 0xA7, D_8007EE0C_hDF50, 0, col[6]);
        func_8004257C_hDF50(x + 0x42, y + 0x50, tb, 0xA8, D_8007EE0C_hDF50, 0, col[7]);
        sx = x + 0x4C;
        func_8004257C_hDF50(x + 0x74, y + 0x34, tb, 0x7C, D_8007EE0C_hDF50, 0, col[8]);
        func_8004257C_hDF50(x + 0x60, y + 0x48, tb, 0x7D, D_8007EE0C_hDF50, 0, col[9]);
        func_8004257C_hDF50(sx, y + 0x34, tb, 0x7E, D_8007EE0C_hDF50, 0, col[10]);
        func_8004257C_hDF50(x + 0x60, y + 0x20, tb, 0x7F, D_8007EE0C_hDF50, 0, col[11]);
        func_8004257C_hDF50(x + 0x6A, y + 0x20, tb, 0xAB, D_8007EE0C_hDF50, 0, col[12]);
        func_8004257C_hDF50(x + 0x6A, y + 0x20, tb, 0xAC, D_8007EE0C_hDF50, 0, col[13]);
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DE330);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DEA18);

#define gte_SetRotMatrix_hF244(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_hF244(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s32 w0; u8 p0[0x7A]; u16 h7E; } Kz_hF244;
typedef struct { s16 x, y, z, w; } Sv_hF244;
typedef struct { s32 x, y, z, w; } V4_hF244;
extern s32 D_800A123C_hF244 asm("D_800A123C");
extern s32 D_800A126C_hF244 asm("D_800A126C");
extern s32 D_800A1270_hF244 asm("D_800A1270");
extern s32 D_800A1240_hF244 asm("D_800A1240");
extern s32 D_800A1224_hF244 asm("D_800A1224");
extern s32 D_800A122C_hF244 asm("D_800A122C");
extern void func_8009789C_hF244(Kz_hF244 *, s32, V4_hF244 *) asm("func_8009789C");
extern void func_80021C38_hF244(Sv_hF244 *, s32) asm("func_80021C38");
extern s32 func_8009580C_hF244(s32) asm("func_8009580C");
extern void func_80020E94_hF244(Kz_hF244 *, s32, s32) asm("func_80020E94");
extern void func_80098BFC_hF244(Kz_hF244 *, s32 *) asm("func_80098BFC");
extern void func_80097918_hF244(Kz_hF244 *, void *, void *) asm("func_80097918");
extern void *D_800A1274_hF244 asm("D_800A1274");
extern void func_800DF3DC_hF244(Kz_hF244 *, s32) asm("func_800DF3DC");
extern void func_800AB82C_hF244(Kz_hF244 *, s32) asm("func_800AB82C");

void func_800DF244(Kz_hF244 *k, s32 ot) {
    V4_hF244 v;
    Sv_hF244 s;
    s32 i, n;
    u8 f;

    D_800A1270_hF244 = D_800A126C_hF244 = D_800A123C_hF244;
    D_800A122C_hF244 = D_800A1224_hF244 = D_800A1240_hF244;
    if (!(k->h7E & 1)) {
        func_8009789C_hF244(k, 9, &v);
        s.x = v.x;
        s.y = v.y;
        s.z = v.z;
        func_80021C38_hF244(&s, 0);
        if (k->h7E & 0x160) {
            func_80020E94_hF244(k, D_800A1270_hF244, D_800A122C_hF244);
        } else {
            n = func_8009580C_hF244(k->w0);
            for (i = 0, f = 0; i < n; i++) {
                f |= ((u8 *)k)[i * 4 + 0x37];
            }
            if (f & 0x60) {
                func_80020E94_hF244(k, D_800A1270_hF244, D_800A122C_hF244);
            } else {
                func_80098BFC_hF244(k, &D_800A1270_hF244);
            }
        }
        gte_SetRotMatrix_hF244(D_800A1274_hF244);
        gte_SetTransMatrix_hF244(D_800A1274_hF244);
        func_800DF3DC_hF244(k, ot);
    }
}

typedef struct { u8 r, g, b, c; } Cv_hF3DC;
typedef struct { s32 *w0; u8 p[0x28]; u8 b2C, b2D, b2E, b2F, b30, b31, b32, b33; Cv_hF3DC c34[16]; u16 h74; u8 p1[8]; u16 h7E; } Od_hF3DC;
typedef struct { u8 r, g, b, c; } Cw_hF3DC;
extern void func_800DF3DC_hF3DC(Od_hF3DC *, s32) asm("func_800DF3DC");
extern Cw_hF3DC D_800A1244_hF3DC asm("D_800A1244");
extern Cw_hF3DC D_800A1250_hF3DC asm("D_800A1250");
extern u16 D_800A1228_hF3DC asm("D_800A1228");
extern u8 *D_1F800014_hF3DC asm("D_1F800014");
extern u8 *D_1F80000C_hF3DC asm("D_1F80000C");
extern void func_8009583C_hF3DC(Od_hF3DC *, s32, s32 *) asm("func_8009583C");
extern void func_800205B0_hF3DC(Od_hF3DC *, s32, s32, s32) asm("func_800205B0");
extern void func_8002096C_hF3DC(Od_hF3DC *, s32, s32, s32) asm("func_8002096C");
extern void func_800DFA74_hF3DC(Od_hF3DC *, s32, s32, s32) asm("func_800DFA74");
extern void func_800DF768_hF3DC(Od_hF3DC *, s32, s32, s32) asm("func_800DF768");
extern void func_800E0148_hF3DC(Od_hF3DC *, s32, s32, s32) asm("func_800E0148");
extern void func_800DFDA8_hF3DC(Od_hF3DC *, s32, s32, s32) asm("func_800DFDA8");
void func_800DF3DC_hF3DC(Od_hF3DC *o, s32 a) {
    s32 i, n, w, h, cnt;
    Cv_hF3DC c;
    s32 *p;

    for (i = *(s32 *)o->w0[1] - 1; i >= 0; i--) {
        func_8009583C_hF3DC(o, i, (s32 *)&p);
        n = *p++;
        c = o->c34[i];
        D_800A1244_hF3DC.r = o->b2C * c.r / 128;
        D_800A1244_hF3DC.g = o->b2D * c.g / 128;
        D_800A1244_hF3DC.b = o->b2E * c.b / 128;
        D_800A1250_hF3DC.r = o->b30 * c.r / 128;
        D_800A1250_hF3DC.g = o->b31 * c.g / 128;
        D_800A1250_hF3DC.b = o->b32 * c.b / 128;
        D_800A1244_hF3DC.c = D_800A1250_hF3DC.c = (c.c | o->h7E) & 2;
        if (o->h7E & 2) {
            D_800A1228_hF3DC = o->h74;
        } else {
            D_800A1228_hF3DC = (o->h74 & 0xFF9F) | ((c.c & 0xC) << 3);
        }
        if (!(c.c & 1)) {
            do {
                w = *p++;
                h = *p++;
                cnt = w >> 16;
                w &= 0xFFFF;
                D_800A1244_hF3DC.c = (c.c | o->h7E) & 2;
                switch (w) {
                case 0x24:
                    if ((o->h7E & 0x160) || (c.c & 0x60)) {
                        D_800A1244_hF3DC.c = c.c;
                        func_800205B0_hF3DC(o, h, cnt, a);
                    } else if (D_1F800014_hF3DC + cnt * 32 < D_1F80000C_hF3DC) {
                        if (c.c & 0x10) {
                            func_800DFA74_hF3DC(o, h, cnt, a);
                        } else {
                            func_800DF768_hF3DC(o, h, cnt, a);
                        }
                    }
                    break;
                case 0x2C:
                    if ((o->h7E & 0x160) || (c.c & 0x60)) {
                        D_800A1244_hF3DC.c = c.c;
                        func_8002096C_hF3DC(o, h, cnt, a);
                    } else if (D_1F800014_hF3DC + cnt * 40 < D_1F80000C_hF3DC) {
                        if (c.c & 0x10) {
                            func_800E0148_hF3DC(o, h, cnt, a);
                        } else {
                            func_800DFDA8_hF3DC(o, h, cnt, a);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DF768);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DFA74);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DFDA8);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800E0148);
