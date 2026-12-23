#include "common.h"

extern u8 D_801D61B4_hmname[] asm("D_801D61B4");
void func_801D2804(u8 *dst, u8 *src) { while (*src != 0) { *dst++ = D_801D61B4_hmname[*src++ - 0x20]; } *dst = 0; }

void func_801D2848(u8 *dst, u8 *src) { while (*src != 0) { u8 c = *src; if (c == 0x20) { *dst++ = 0x81; *dst = 0x40; } else if (c >= 0x28 && c < 0x32) { *dst++ = 0x82; *dst = *src + 0x27; } else if (c >= 0x32 && c < 0x4C) { *dst++ = 0x82; *dst = *src + 0x2E; } else if (c >= 0x4C && c < 0x66) { *dst++ = 0x82; *dst = *src + 0x35; } src++; dst++; } *dst = 0; }

typedef struct { s16 x, y, w, h; } Rc_h2900;
typedef struct { s16 h0, h2, h4, h6; u8 p[0xE]; u8 b16, b17, b18, r, g, b; u8 p1[0x40]; Rc_h2900 disp, scr; s32 pad; u32 ot[0x1008]; } Db_h2900;
extern void func_801D2900_h2900(s32) asm("func_801D2900");
extern u8 D_8006B43E_h2900 asm("D_8006B43E");
extern Db_h2900 D_8007EE88_h2900[2] asm("D_8007EE88");
extern void SetDefDrawEnv_h2900(void *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_h2900(void *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_80026784_h2900(s32, s32) asm("func_80026784");
extern void func_800267A4_h2900(s32) asm("func_800267A4");
extern void func_8003CB78_h2900(s32, s32) asm("func_8003CB78");
extern void func_801D5D98_h2900(s32) asm("func_801D5D98");
extern s32 func_8004208C_h2900(s32, s32, s32) asm("func_8004208C");
extern s32 func_80041F6C_h2900(s32) asm("func_80041F6C");
extern s32 D_801D6410_h2900 asm("D_801D6410");
extern s32 D_801D6414_h2900 asm("D_801D6414");
extern s32 D_801D6418_h2900 asm("D_801D6418");
extern s32 D_800E6908_h2900 asm("D_800E6908");
extern volatile s32 D_801D61B0_h2900 asm("D_801D61B0");
extern s32 func_801D4588_h2900(char *, s32) asm("func_801D4588");
extern void DrawSync_h2900(s32) asm("DrawSync");
extern void func_801D3024_h2900(s32) asm("func_801D3024");
extern void func_801D32BC_h2900(void) asm("func_801D32BC");
extern void func_801D2D98_h2900(s32) asm("func_801D2D98");
void func_801D2900_h2900(s32 a) {
    s32 p;
    Db_h2900 *q;

    D_8006B43E_h2900 = 0;
    SetDefDrawEnv_h2900(&D_8007EE88_h2900[0], 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h2900(&D_8007EE88_h2900[0].disp, 0, 0, 0x200, 0x1C0);
    q = &D_8007EE88_h2900[1];
    SetDefDrawEnv_h2900(q, 0, 0, 0x200, 0x1C0);
    SetDefDispEnv_h2900(&D_8007EE88_h2900[1].disp, 0, 0, 0x200, 0x1C0);
    D_8007EE88_h2900[1].scr.w = D_8007EE88_h2900[0].scr.w = 0x100;
    D_8007EE88_h2900[1].scr.h = D_8007EE88_h2900[0].scr.h = 0xD8;
    D_8007EE88_h2900[1].scr.y = D_8007EE88_h2900[0].scr.y = 0xA;
    D_8007EE88_h2900[1].scr.x = D_8007EE88_h2900[0].scr.x = 0;
    func_80026784_h2900(0x140, 0xF0);
    func_800267A4_h2900(0x200);
    D_8007EE88_h2900[0].b18 = D_8007EE88_h2900[1].b18 = 0;
    D_8007EE88_h2900[0].b17 = D_8007EE88_h2900[1].b17 = 0;
    D_8007EE88_h2900[0].r = 0x48;
    D_8007EE88_h2900[0].g = 0x40;
    D_8007EE88_h2900[0].b = 0x38;
    q->r = 0x48;
    q->g = 0x40;
    q->b = 0x38;
    func_8003CB78_h2900(0xBB80, 0);
    func_801D5D98_h2900(a);
    p = 0;
    while ((p = func_8004208C_h2900(p, 0xE, 0x6F636564)) != 0) D_801D6410_h2900 = func_80041F6C_h2900(p);
    while ((p = func_8004208C_h2900(p, 0xE, 0x69726168)) != 0) D_801D6414_h2900 = func_80041F6C_h2900(p);
    while ((p = func_8004208C_h2900(p, 3, 0x6E69616D)) != 0) D_801D6418_h2900 = func_80041F6C_h2900(p);
    while ((p = func_8004208C_h2900(p, 3, 0x6F667375)) != 0) D_800E6908_h2900 = func_80041F6C_h2900(p);
    D_801D61B0_h2900 = 1;
    func_801D4588_h2900("\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64", 0x2D);
    func_801D4588_h2900("\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E", 0x2E);
    func_801D4588_h2900("\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78", 0x2F);
    func_801D4588_h2900("\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85", 0x30);
    func_801D4588_h2900("\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F", 0x31);
    func_801D4588_h2900("\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99", 0x32);
    func_801D4588_h2900("\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53", 0x33);
    func_801D4588_h2900("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x34);
    func_801D4588_h2900("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x35);
    func_801D4588_h2900("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x36);
    func_801D4588_h2900("\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69", 0x37);
    func_801D4588_h2900("\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73", 0x38);
    func_801D4588_h2900("\x82\x79\x81\x40\x81\x40\x81\x40\x81\x40", 0x39);
    func_801D4588_h2900("\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A", 0x3A);
    func_801D4588_h2900("\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94", 0x3B);
    func_801D4588_h2900("\x82\x9A\x81\x40\x81\x40\x81\x40\x81\x40", 0x3C);
    func_801D4588_h2900("\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58", 0x3D);
    func_801D4588_h2900("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x3E);
    func_801D4588_h2900("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x3F);
    func_801D4588_h2900("\x81\x40\x81\x40\x81\x40\x81\x40\x81\x40", 0x40);
    DrawSync_h2900(0);
    D_801D61B0_h2900 = 0;
    func_801D3024_h2900(a);
    func_801D32BC_h2900();
    func_801D2D98_h2900(a);
    D_8006B43E_h2900 = 1;
}

s32 DrawOTag_801D2C74(u8 *) asm("DrawOTag");
s32 DrawSync_801D2C74(s32) asm("DrawSync");
s32 GetODE_801D2C74(void) asm("GetODE");
s32 PutDispEnv_801D2C74(u8 *) asm("PutDispEnv");
s32 PutDrawEnv_801D2C74(u8 *) asm("PutDrawEnv");
s32 VSync_801D2C74(s32) asm("VSync");
extern u8 D_8007EE88_801D2C74[] asm("D_8007EE88");
extern s32 D_801D61B0_801D2C74 asm("D_801D61B0");
extern volatile s32 D_801D6208_801D2C74 asm("D_801D6208");
extern s32 D_801D620C_801D2C74 asm("D_801D620C");
extern s32 D_801D6214_801D2C74 asm("D_801D6214");
extern u8 *D_801D63D4_801D2C74 asm("D_801D63D4");

/* Frame flip: unless blocked or the GPU is busy, waits for the field to change, puts the current
 * buffer's display/draw environments and draws an ordering table, then records the VSync count. */
void func_801D2C74(void) {
    s32 field;

    if (D_801D61B0_801D2C74 != 0 || DrawSync_801D2C74(1) != 0) {
        D_801D6208_801D2C74 = 0;
        return;
    }
    do {
        field = GetODE_801D2C74();
    } while (D_801D620C_801D2C74 == field);
    D_801D620C_801D2C74 = field;
    PutDispEnv_801D2C74(D_801D63D4_801D2C74 + 0x5C);
    PutDrawEnv_801D2C74(D_801D63D4_801D2C74);
    if (D_801D6208_801D2C74 != 0) {
        DrawOTag_801D2C74(D_801D63D4_801D2C74 + 0x46C);
        D_801D6214_801D2C74 = VSync_801D2C74(1);
        D_801D6208_801D2C74 = 0;
        return;
    }
    if (D_801D63D4_801D2C74 == D_8007EE88_801D2C74) {
        DrawOTag_801D2C74(D_8007EE88_801D2C74 + 0x44FC);
    } else {
        DrawOTag_801D2C74(D_8007EE88_801D2C74 + 0x46C);
    }
    D_801D6214_801D2C74 = VSync_801D2C74(1);
}

s32 VSync_b57(s32) asm("VSync");
extern s32 D_801D6210_b57 asm("D_801D6210");
extern s32 D_801D6214_b57 asm("D_801D6214");

void func_801D2D68(void) {
    D_801D6210_b57 = VSync_b57(1) - D_801D6214_b57;
}

typedef struct { s32 a[8]; } Ev_h2D98;
typedef struct { s16 x, y; u8 p[0x6C]; u32 ot[2]; u8 p1[0x4018]; } Db_h2D98;
extern Db_h2D98 D_8007EE88_h2D98[] asm("D_8007EE88");
extern Db_h2D98 *D_801D63D4_h2D98 asm("D_801D63D4");
extern u32 *D_8007EE0C_h2D98 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h2D98 asm("D_8007EDFC");
extern s32 D_801D61AC_h2D98 asm("D_801D61AC");
extern volatile s32 D_801D61B0_h2D98 asm("D_801D61B0");
extern volatile s32 D_801D620C_h2D98 asm("D_801D620C");
extern volatile s32 D_801D6208_h2D98 asm("D_801D6208");
extern s32 D_801D6418_h2D98 asm("D_801D6418");
extern void func_801D2C74_h2D98(void) asm("func_801D2C74");
extern void func_801D2D68_h2D98(void) asm("func_801D2D68");
extern void func_801D451C_h2D98(void) asm("func_801D451C");
extern void ClearOTagR_h2D98(u32 *, s32) asm("ClearOTagR");
extern s32 DrawSync_h2D98(s32) asm("DrawSync");
extern s32 DrawSyncCallback_h2D98(s32) asm("DrawSyncCallback");
extern s32 VSync_h2D98(s32) asm("VSync");
extern s32 GetODE_h2D98(void) asm("GetODE");
extern void func_8003F920_h2D98(s32 *) asm("func_8003F920");
extern void SetDispMask_h2D98(s32) asm("SetDispMask");
extern void func_8003CC2C_h2D98(s32) asm("func_8003CC2C");
extern void func_800307F8_h2D98(u32 *) asm("func_800307F8");
extern void func_80032FAC_h2D98(Ev_h2D98 *) asm("func_80032FAC");
extern void func_8003E444_h2D98(void) asm("func_8003E444");
extern void func_801D57F8_h2D98(u32 *) asm("func_801D57F8");
extern void func_801D597C_h2D98(s32, s32, s32, u32 *) asm("func_801D597C");
extern s32 func_801D34D0_h2D98(s32) asm("func_801D34D0");
extern void func_800DDF50_h2D98(s32, s32, s32) asm("func_800DDF50");
extern void func_80030680_h2D98(void) asm("func_80030680");
extern void func_8003F8C4_h2D98(s32 *) asm("func_8003F8C4");
extern void ResetGraph_h2D98(s32) asm("ResetGraph");
extern void func_8003CCB0_h2D98(void) asm("func_8003CCB0");
void func_801D2D98(s32 a0) {
    s32 unused[2];
    Ev_h2D98 e = {{0x1000, 0, 0x1000, 0, 0x1000, 0, 0x1F4, 0x200}};
    s32 cb[2];
    s32 old, n, i, m;

    n = 0;
    m = 0;
    cb[0] = (s32)func_801D2C74_h2D98;
    D_801D61AC_h2D98 = 0;
    func_801D451C_h2D98();
    ClearOTagR_h2D98(D_8007EE88_h2D98[0].ot, 0x1008);
    ClearOTagR_h2D98(D_8007EE88_h2D98[1].ot, 0x1008);
    D_801D63D4_h2D98 = D_8007EE88_h2D98;
    DrawSync_h2D98(0);
    D_801D61B0_h2D98 = 0;
    old = DrawSyncCallback_h2D98((s32)func_801D2D68_h2D98);
    VSync_h2D98(0);
    D_801D620C_h2D98 = GetODE_h2D98() == 0;
    func_8003F920_h2D98(cb);
    while (1) {
        if (n >= 3) {
            SetDispMask_h2D98(1);
        }
        i = n & 1;
        D_801D63D4_h2D98 = &D_8007EE88_h2D98[i];
        ClearOTagR_h2D98(D_801D63D4_h2D98->ot, 0x100);
        func_8003CC2C_h2D98(i);
        D_8007EE0C_h2D98 = D_801D63D4_h2D98->ot;
        D_8007EDFC_h2D98 = D_801D63D4_h2D98->ot;
        func_800307F8_h2D98(&D_801D63D4_h2D98->ot[2]);
        func_80032FAC_h2D98(&e);
        func_8003E444_h2D98();
        func_801D57F8_h2D98(D_8007EE0C_h2D98 + 0xFF);
        if (m != 6) {
            func_801D597C_h2D98(0x48, 0x187, 0x1000, D_8007EE0C_h2D98 + 9);
            func_801D597C_h2D98(0xD9, -0x10, 0xCCC, D_8007EE0C_h2D98 + 9);
        }
        if (func_801D34D0_h2D98(a0) != 0) {
            break;
        }
        func_800DDF50_h2D98(D_8007EE88_h2D98[0].x, D_8007EE88_h2D98[0].y, D_801D6418_h2D98);
        func_80030680_h2D98();
        D_801D6208_h2D98 = 1;
        while (D_801D6208_h2D98 != 0) {
        }
        VSync_h2D98(1);
        n++;
    }
    DrawSync_h2D98(0);
    func_8003F8C4_h2D98(cb);
    DrawSyncCallback_h2D98(old);
    DrawSync_h2D98(0);
    ResetGraph_h2D98(1);
    func_8003CCB0_h2D98();
}

typedef struct { u8 p[0x2DE8]; u8 b[4][16]; } Nm_h3024;
extern Nm_h3024 D_8006EBC8_h3024 asm("D_8006EBC8");
extern u8 D_801D6400_h3024[] asm("D_801D6400");
extern s32 D_801D63E0_h3024[] asm("D_801D63E0");
extern u8 D_800719B0_h3024[][16] asm("D_800719B0");
s32 func_801D3024(s32 a) {
    s32 i, n;
    u8 *p;
    s32 v;
    s32 unused[6];

    for (i = 0; i < 14; i++) {
        D_801D6400_h3024[i] = D_8006EBC8_h3024.b[a][i];
    }
    for (i = 0; i < 6; i++) {
        D_801D63E0_h3024[i] = 0;
    }
    n = 0;
    p = D_800719B0_h3024[a];
    while (*p != 0) {
        if (*p < 0xF8) {
            D_801D63E0_h3024[n++] = *p++;
        } else {
            v = *p++ << 8;
            D_801D63E0_h3024[n++] = v | *p++;
        }
    }
    for (; n < 6; n++) {
        D_801D63E0_h3024[n] = 0x20;
    }
}

typedef struct { u8 p[0x2DE4]; u8 b2DE4[4]; u8 n[8][16]; } Sg_h3134;
extern u8 D_801D6400_h3134[] asm("D_801D6400");
extern Sg_h3134 D_8006EBC8_h3134 asm("D_8006EBC8");
/* Reject the two reserved names, else store the entered name for character a. */
s32 func_801D3134(s32 a) {
    u8 n1[5] = "4]ZYZ";
    u8 n2[6] = "4S]ZYZ";
    u8 unused[0x18];
    s32 i;
    s32 same = 1;

    if (D_801D6400_h3134[0] == 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (D_801D6400_h3134[i] != n1[i]) {
            same = 0;
            break;
        }
    }
    if (same) {
        return 1;
    }
    same = 1;
    for (i = 0; i < 6; i++) {
        if (D_801D6400_h3134[i] != n2[i]) {
            same = 0;
            break;
        }
    }
    if (same) {
        return 1;
    }
    for (i = 0; i < 0xE; i++) {
        D_8006EBC8_h3134.n[a][i] = D_801D6400_h3134[i];
    }
    return 0;
}

extern s32 D_801D63E0_h3278[] asm("D_801D63E0");
void func_801D3278(void) {
    s32 i;
    for (i = 5; i >= 0; i--) {
        if (D_801D63E0_h3278[i] != 0) {
            if (D_801D63E0_h3278[i] != 0x20) {
                break;
            }
            D_801D63E0_h3278[i] = 0;
        }
    }
}

extern u8 D_801D6400_hmname[] asm("D_801D6400"); extern s32 D_801D63E0_hmname[] asm("D_801D63E0"); extern volatile s32 D_801D61B0_hmname asm("D_801D61B0"); extern s32 D_801D6230_hmname asm("D_801D6230");
void func_801D2848_hmname(u8 *, u8 *) asm("func_801D2848"); s32 func_801D4588_hmname(u8 *, s32) asm("func_801D4588"); s32 DrawSync_hmname(s32) asm("DrawSync");
void func_801D32BC(void) { u8 buf[0x18]; s32 i; u8 *p = D_801D6400_hmname; for (i = 0; i < 6; i++) { if (D_801D63E0_hmname[i] < 0xF800) { *p++ = D_801D63E0_hmname[i]; } else { *p++ = (u32)D_801D63E0_hmname[i] >> 8; *p++ = D_801D63E0_hmname[i]; } } *p = 0; func_801D2848_hmname(buf, D_801D6400_hmname); D_801D61B0_hmname = 1; D_801D6230_hmname = func_801D4588_hmname(buf, 0); DrawSync_hmname(0); D_801D61B0_hmname = 0; }

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0, x1, y1; } F2_h3378;
extern s32 D_801D6228_h3378 asm("D_801D6228");
extern F2_h3378 *D_1F800014_h3378 asm("D_1F800014");
extern void AddPrim_h3378(s32, void *) asm("AddPrim");
void func_801D3378(s32 x, s32 y, s32 n, s32 ot) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801D6228_h3378; j++) {
            F2_h3378 *p = D_1F800014_h3378;

            D_1F800014_h3378 = p + 1;
            p->x0 = x + j * 16 + 1;
            p->y0 = y + 0x10;
            p->x1 = x + j * 16 + 0xE;
            p->y1 = y + 0x10;
            p->len = 3;
            p->code = 0x40;
            if (j != n) {
                p->r = 0x80;
                p->g = 0x80;
                p->b = 0x80;
            } else {
                p->r = 0xEE;
                p->g = 0x9C;
                p->b = 0;
            }
            AddPrim_h3378(ot, p);
        }
        y++;
    }
}

extern s32 D_801D622C_b4 asm("D_801D622C");
extern s32 D_801D6230_b4 asm("D_801D6230");
extern s32 D_801D63E0_b4 asm("D_801D63E0");
void func_801D349C(void)
{
  s32 i;

  i = 5;
  do
  {
    (&D_801D63E0_b4)[i] = 0;
    i--;
  }
  while (i >= 0);
  D_801D622C_b4 = 0;
  D_801D6230_b4 = 0;
}

extern s32 D_801D621C_h34D0 asm("D_801D621C");
extern s32 D_801D61AC_h34D0 asm("D_801D61AC");
extern u16 D_8007E9EE_h34D0 asm("D_8007E9EE");
extern u16 D_8007E9EA_h34D0 asm("D_8007E9EA");
extern u32 D_8007E9E8_h34D0 asm("D_8007E9E8");
extern void func_801D5E30_h34D0(s32) asm("func_801D5E30");
extern void func_801D3278_h34D0(void) asm("func_801D3278");
extern void func_801D32BC_h34D0(void) asm("func_801D32BC");
extern s32 func_801D3134_h34D0(s32) asm("func_801D3134");
extern s32 D_801D63E0_h34D0[] asm("D_801D63E0");
extern s32 D_801D6228_h34D0 asm("D_801D6228");
extern void func_801D3024_h34D0(s32) asm("func_801D3024");
extern s32 D_801D6224_h34D0 asm("D_801D6224");
extern s32 D_801D6220_h34D0 asm("D_801D6220");
extern s32 D_801D6418_h34D0 asm("D_801D6418");
extern u8 *D_8007EE0C_h34D0 asm("D_8007EE0C");
extern void func_801D5264_h34D0(s32, s32, s32, s32, u8 *, s32, s32) asm("func_801D5264");
extern s32 D_801D622C_h34D0 asm("D_801D622C");
extern void func_801D5418_h34D0(s32, s32, s32, u8 *, s32) asm("func_801D5418");
extern void func_801D3F40_h34D0(u8 *, s32, s32, s32) asm("func_801D3F40");
extern s32 D_801D6230_h34D0 asm("D_801D6230");
extern void func_801D495C_h34D0(s32, s32, s32, s32, s32) asm("func_801D495C");
extern void func_801D3378_h34D0(s32, s32, s32, u8 *) asm("func_801D3378");
extern void func_801D5648_h34D0(s32, u8 *, s32) asm("func_801D5648");
extern void func_801D4B58_h34D0(s32, s32, s32, s32, s32) asm("func_801D4B58");
s32 func_801D34D0(s32 a) {
    s32 x = 0x38, y = 0x168;
    s32 x1 = 0x78, y1 = 0x130;
    s32 x0 = 0x96, y0 = 0x32;
    s32 i, j, n;

    if (D_801D621C_h34D0 == 1) {
        if (D_8007E9EE_h34D0 & 0x1000) {
            if (--D_801D61AC_h34D0 < 0) {
                D_801D61AC_h34D0 = 2;
            }
            func_801D5E30_h34D0(1);
        }
        if (D_8007E9EE_h34D0 & 0x4000) {
            if (++D_801D61AC_h34D0 >= 3) {
                D_801D61AC_h34D0 = 0;
            }
            func_801D5E30_h34D0(1);
        }
        if (D_8007E9EA_h34D0 & 0x20) {
            if (D_801D61AC_h34D0 == 1) {
                func_801D3278_h34D0();
                func_801D32BC_h34D0();
                if (func_801D3134_h34D0(a) == 0) {
                    func_801D5E30_h34D0(8);
                    return 1;
                }
                func_801D5E30_h34D0(0x18);
                if (D_801D63E0_h34D0[0] == 0) {
                    s32 k;

                    for (k = 0; k < D_801D6228_h34D0; k++) {
                        D_801D63E0_h34D0[k] = 0x20;
                    }
                }
            } else if (D_801D61AC_h34D0 == 2) {
                func_801D3024_h34D0(a);
                func_801D32BC_h34D0();
            } else {
                D_801D621C_h34D0 = 0;
            }
        }
    } else {
        if (D_8007E9EE_h34D0 & 0x1000) {
            if (--D_801D6224_h34D0 < 0) {
                D_801D621C_h34D0 = 1;
                D_801D6224_h34D0 = 0;
            }
            func_801D5E30_h34D0(1);
        }
        if (D_8007E9EE_h34D0 & 0x4000) {
            if (++D_801D6224_h34D0 >= 10) {
                D_801D621C_h34D0 = 1;
                D_801D6224_h34D0 = 9;
            }
            func_801D5E30_h34D0(1);
        }
        if (D_8007E9EE_h34D0 & 0x8000) {
            if (--D_801D6220_h34D0 < 0) {
                D_801D621C_h34D0 = 1;
                D_801D6220_h34D0 = 0;
            }
            func_801D5E30_h34D0(1);
        }
        if (D_8007E9EE_h34D0 & 0x2000) {
            if (++D_801D6220_h34D0 >= 10) {
                D_801D621C_h34D0 = 1;
                D_801D6220_h34D0 = 9;
            }
            func_801D5E30_h34D0(1);
        }
        func_801D5264_h34D0(D_801D6220_h34D0 % 5 * 0x20 + x0 + D_801D6220_h34D0 / 5 * 0xA0, D_801D6224_h34D0 * 0x18 + y0, D_801D6418_h34D0, 0x78, D_8007EE0C_h34D0 + 0x14, 0, 0x808080);
        if (D_8007E9EA_h34D0 & 0x20) {
            func_801D5E30_h34D0(1);
            if (D_801D6224_h34D0 < 3) {
                n = D_801D6224_h34D0 * 10 + D_801D6220_h34D0;
                if (n < 0x1A) {
                    D_801D63E0_h34D0[D_801D622C_h34D0] = n + 0x32;
                } else {
                    D_801D63E0_h34D0[D_801D622C_h34D0] = 0x20;
                }
            } else if (D_801D6224_h34D0 < 6) {
                n = (D_801D6224_h34D0 - 3) * 10 + D_801D6220_h34D0;
                if (n < 0x1A) {
                    D_801D63E0_h34D0[D_801D622C_h34D0] = n + 0x4C;
                } else {
                    D_801D63E0_h34D0[D_801D622C_h34D0] = 0x20;
                }
            } else if (D_801D6224_h34D0 == 6) {
                D_801D63E0_h34D0[D_801D622C_h34D0] = D_801D6220_h34D0 + 0x28;
            } else {
                D_801D63E0_h34D0[D_801D622C_h34D0] = 0x20;
            }
            if (D_801D622C_h34D0 < D_801D6228_h34D0 - 1) {
                D_801D622C_h34D0++;
            }
            func_801D32BC_h34D0();
        }
    }
    if (D_8007E9EA_h34D0 & 4) {
        if (--D_801D622C_h34D0 < 0) {
            D_801D622C_h34D0 = 0;
        }
        func_801D5E30_h34D0(1);
    }
    if (D_8007E9EA_h34D0 & 8) {
        if (++D_801D622C_h34D0 >= D_801D6228_h34D0) {
            D_801D622C_h34D0 = D_801D6228_h34D0 - 1;
        }
        func_801D5E30_h34D0(1);
    }
    if ((D_8007E9E8_h34D0 & 0x400020) == 0x400000 && D_801D61AC_h34D0 <= 0) {
        D_801D63E0_h34D0[D_801D622C_h34D0] = 0x20;
        if (--D_801D622C_h34D0 < 0) {
            D_801D622C_h34D0 = 0;
        }
        func_801D32BC_h34D0();
        func_801D5E30_h34D0(1);
    }
    func_801D5418_h34D0(2, 0x10, 0, D_8007EE0C_h34D0 + 0x28, 0x404040);
    func_801D5264_h34D0(0x82, 0x20, D_801D6418_h34D0, 0x79, D_8007EE0C_h34D0 + 0x14, 0, 0x808080);
    func_801D5264_h34D0(x1, y1, D_801D6418_h34D0, 0x76, D_8007EE0C_h34D0 + 0x14, 0, 0x808080);
    func_801D5264_h34D0(x, y, D_801D6418_h34D0, 0x77, D_8007EE0C_h34D0 + 0x14, 0, 0x808080);
    func_801D3F40_h34D0((u8 *)"Please select a name...", x + 0xC, y + 0x10, 0x808080);
    func_801D495C_h34D0(x1 + 0xC, y1 + 0x10, D_801D6230_h34D0, D_801D622C_h34D0, 0);
    func_801D3378_h34D0(x1 + 0xC, y1 + 0x10, D_801D622C_h34D0, D_8007EE0C_h34D0 + 0x14);
    func_801D5648_h34D0(D_801D61AC_h34D0, D_8007EE0C_h34D0 + 0x10, 1);
    for (i = 0; i < 10; i++) {
        s32 k;

        k = i + 0x2D;
        for (j = 0; j < 5; j++) {
            s32 c = 0x808080;

            if (j == D_801D6220_h34D0 && i == D_801D6224_h34D0 && D_801D621C_h34D0 == 0) {
                c = 0x4E77;
            }
            func_801D4B58_h34D0(j * 0x20 + x0, i * 0x18 + y0, j, k, c);
        }
        k = i + 0x37;
        for (j = 0; j < 5; j++) {
            s32 c = 0x808080;

            if (j == D_801D6220_h34D0 - 5 && i == D_801D6224_h34D0 && D_801D621C_h34D0 == 0) {
                c = 0x4E77;
            }
            func_801D4B58_h34D0(j * 0x20 + x0 + 0xA0, i * 0x18 + y0, j, k, c);
        }
    }
    return 0;
}

/* near-twin of func_801D54F8 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_i;
extern s32 D_800E6908_i_b731 asm("D_800E6908");
u16 *func_8003D8F4_i_b731(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_i_b731(void *) asm("func_8003D504");
s32 StoreImage_i_b731(Rect_i *, u16 *) asm("StoreImage");
s32 LoadImage_i_b731(Rect_i *, u16 *) asm("LoadImage");
s32 DrawSync_i_b731(s32) asm("DrawSync");
/* Read the current model's 16-entry CLUT back from VRAM and write a copy one line below it in
 * which every entry past the first two is flattened to grey (10, 10, 10). */
void func_801D3C94(void) {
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

    clut = *(u16 *)(*(u16 *)(D_800E6908_i_b731 + 0xC) + D_800E6908_i_b731 + 0xA);
    rect.x = (clut & 0x3F) * 16;
    rect.y = clut >> 6;
    src = func_8003D8F4_i_b731(0x20, 1, 6);
    dst = func_8003D8F4_i_b731(0x20, 1, 6);
    rect.w = 16;
    rect.h = 1;
    StoreImage_i_b731(&rect, src);
    DrawSync_i_b731(0);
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
    LoadImage_i_b731(&rect, dst);
    DrawSync_i_b731(0);
    func_8003D504_i_b731(src);
    func_8003D504_i_b731(dst);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_3DC8;
typedef struct { u8 pad[4]; s16 x, y; u8 u, v; u16 clut; u8 w, h; u16 tpage; } ENT_3DC8;
extern PFT4_3DC8 *D_1F800014_hm3dc8 asm("D_1F800014"); void AddPrim_hm3dc8(void *, void *) asm("AddPrim");
void func_801D3DC8(s32 x, s32 y, ENT_3DC8 *e, void *ot, s32 cy, s32 col) { u32 cl = e->clut; PFT4_3DC8 *p = D_1F800014_hm3dc8; D_1F800014_hm3dc8 = p + 1; p->x0 = e->x + x; p->y0 = e->y + y; p->x1 = e->w + (e->x + x); p->y1 = e->y + y; p->x2 = e->x + x; p->y2 = e->h + (e->y + y); p->x3 = e->w + (e->x + x); p->y3 = e->h + (e->y + y); p->u0 = e->u; p->v0 = e->v; p->u1 = e->u + e->w; p->v1 = e->v; p->u2 = e->u; p->v2 = e->v + e->h; p->u3 = e->u + e->w; p->v3 = e->v + e->h; *(s32 *)&p->r0 = col; p->clut = (((cl >> 6) + cy) << 6) | (cl & 0x3F); p->tpage = e->tpage; ((u8 *)p)[3] = 9; p->code = 0x2C; AddPrim_hm3dc8(ot, p); }

typedef struct { u8 pad[0xC]; u16 off[1]; } Font_h3F40;
extern Font_h3F40 *Fnt_h3F40 asm("D_800E6908");
typedef struct { u16 h0, h2; s16 h4, h6, h8, hA; u8 bC; } Gl_h3F40;
extern u8 *D_8007EE0C_h3F40 asm("D_8007EE0C");
extern s32 D_801D63B4_h3F40 asm("D_801D63B4");
void func_801D3DC8_h3F40(s32, s32, Gl_h3F40 *, u8 *, s32, u32) asm("func_801D3DC8");
/* Draw a string with the menu font (tabs, line breaks and the 0x81 xx symbols included). */
s32 func_801D3F40(u8 *s, s32 x, s32 y, u32 col) {
    u8 *c;
    Gl_h3F40 *p;
    s32 w = 0;
    s32 h = 0;
    s32 g, t;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4_h3F40 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4_h3F40 / 128;
    c[2] = c[2] * D_801D63B4_h3F40 / 128;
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
                p = (Gl_h3F40 *)(Fnt_h3F40->off[g - 1] + (u32)Fnt_h3F40);
                if (p->h0 != 0) {
                    func_801D3DC8_h3F40(x + w, y + h, p, D_8007EE0C_h3F40 + 0x10, 0, col);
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

/* near-twin of func_801D4F1C (0 immediates changed) */
/* Expand a 16 x 15 1-bit glyph (big-endian rows in `src`) into a 4-bit texture with 64-byte
 * rows at column `col`: first a colour-2 shadow one pixel right and one row down, then the glyph
 * itself in colour 1. */
void func_801D4294(s32 col, u16 *buf, u16 *src) {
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

typedef struct { s16 x, y, w, h; } Rect_c;
void LoadImage_c_b0(Rect_c *, u16 *) asm("LoadImage");
s32 DrawSync_c_b0(s32) asm("DrawSync");
void func_801D3C94_c_b0(void) asm("func_801D3C94");

/* Upload a 4-colour CLUT to (0x310, 0xC8) and redraw. */
void func_801D451C(void) {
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
    LoadImage_c_b0(&r, clut);
    DrawSync_c_b0(0);
    func_801D3C94_c_b0();
}

typedef struct { s16 x, y, w, h; } Rc_h4588;
extern s32 func_800225A4_h4588(s32) asm("func_800225A4");
extern void func_801D4294_h4588(s32, u16 *, s32) asm("func_801D4294");
extern void LoadImage_h4588(Rc_h4588 *, u16 *) asm("LoadImage");
extern s32 DrawSync_h4588(s32) asm("DrawSync");
s32 func_801D4588(u8 *s, s32 pos) {
    Rc_h4588 r;
    u16 buf[0x200];
    s32 n = 0;
    s32 x, i, g;
    u16 code;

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
            g = func_800225A4_h4588((code >> 8) | ((code & 0xFF) << 8));
            if (g != -1) {
                func_801D4294_h4588(n & 7, buf, g);
            }
            n++;
            if (n == 8 || n == 16) {
                r.x = (n - 8) * 4 + (s32)((u32)x + 0x200);
                r.y = pos * 16;
                r.w = 0x20;
                r.h = 0x10;
                LoadImage_h4588(&r, buf);
                DrawSync_h4588(0);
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
        LoadImage_h4588(&r, buf);
        DrawSync_h4588(0);
    }
    DrawSync_h4588(0);
    return n;
}

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp16_h4784;
typedef struct { u8 tag[3]; u8 len; u32 code; } Mode_h4784;
extern u8 *D_1F800014_h4784 asm("D_1F800014");
extern u8 *D_8007EE0C_h4784 asm("D_8007EE0C");
void AddPrim_h4784(void *, void *) asm("AddPrim");
extern s32 D_801D63B4_h4784 asm("D_801D63B4");
/* Draw a row of `n` 16x16 character tiles, dimmed by the menu fade level. */
void func_801D4784(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    Sp16_h4784 *p;
    Mode_h4784 *m;
    s32 tu, i;
    u32 page;
    s32 w = 16, h = 16;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4_h4784 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4_h4784 / 128;
    c[2] = c[2] * D_801D63B4_h4784 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        p = (Sp16_h4784 *)D_1F800014_h4784;
        D_1F800014_h4784 = (u8 *)(p + 1);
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
        AddPrim_h4784(D_8007EE0C_h4784 + 0x14, p);
    }
    m = (Mode_h4784 *)D_1F800014_h4784;
    D_1F800014_h4784 = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_h4784(D_8007EE0C_h4784 + 0x14, m);
}

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp_h495C;
typedef struct { u8 tag[3]; u8 len; u32 code; } Md_h495C;
extern u8 *D_1F800014_h495C asm("D_1F800014");
extern u8 *D_8007EE0C_h495C asm("D_8007EE0C");
extern s32 D_801D63B4_h495C asm("D_801D63B4");
extern void AddPrim_h495C(void *, void *) asm("AddPrim");
void func_801D495C(s32 x, s32 y, s32 n, s32 sel, s32 tile) {
    Sp_h495C *p;
    Md_h495C *m;
    s32 tu, i;
    u32 page;
    u32 col;

    s32 w = 16, h = 16;


    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    for (i = 0; i < n; i++) {
        col = 0x808080;
        if (i == sel) {
            col = 0x4E77;
        }
        *(u8 *)&col = *(u8 *)&col * D_801D63B4_h495C / 128;
        *((u8 *)&col + 1) = *((u8 *)&col + 1) * D_801D63B4_h495C / 128;
        *((u8 *)&col + 2) = *((u8 *)&col + 2) * D_801D63B4_h495C / 128;
        p = (Sp_h495C *)D_1F800014_h495C;
        D_1F800014_h495C = (u8 *)(p + 1);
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
        AddPrim_h495C(D_8007EE0C_h495C + 0x14, p);
    }
    m = (Md_h495C *)D_1F800014_h495C;
    D_1F800014_h495C = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_h495C(D_8007EE0C_h495C + 0x14, m);
}

typedef struct { u8 tag[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } Sp16_h4B58;
typedef struct { u8 tag[3]; u8 len; u32 code; } Mode_h4B58;
extern u8 *D_1F800014_h4B58 asm("D_1F800014");
extern u8 *D_8007EE0C_h4B58 asm("D_8007EE0C");
void AddPrim_h4B58(void *, void *) asm("AddPrim");
extern s32 D_801D63B4_h4B58 asm("D_801D63B4");
/* Draw one 16x16 character tile, dimmed by the menu fade level. */
void func_801D4B58(s32 x, s32 y, s32 n, s32 tile, u32 col) {
    u8 *c;
    Sp16_h4B58 *p;
    Mode_h4B58 *m;
    s32 tu;
    u32 page;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4_h4B58 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801D63B4_h4B58 / 128;
    c[2] = c[2] * D_801D63B4_h4B58 / 128;
    tu = (tile >> 4) << 7;
    tile &= 0xF;
    page = (tu >> 8) << 6;
    tu &= 0xFF;
    p = (Sp16_h4B58 *)D_1F800014_h4B58;
    D_1F800014_h4B58 = (u8 *)(p + 1);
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
    AddPrim_h4B58(D_8007EE0C_h4B58 + 0x14, p);
    m = (Mode_h4B58 *)D_1F800014_h4B58;
    D_1F800014_h4B58 = (u8 *)(m + 1);
    m->len = 1;
    m->code = 0xE1000200 | (((page + 0x200) & 0x3FF) >> 6);
    AddPrim_h4B58(D_8007EE0C_h4B58 + 0x14, m);
}

extern u8 D_801D6238_h4CC4[] asm("D_801D6238");
/* Convert game text to Shift-JIS. */
void func_801D4CC4(u8 *dst, u8 *src) {
    s32 c, k;

    while (*src != 0) {
        c = *src++;
        if (c >= 0x20) {
            if (c >= 0xF8) {
                c = *src++ + ((c - 0xF7) << 8);
            }
            c -= 0x20;
            k = c * 2;
            if (k < 0xDA2) {
                *dst++ = D_801D6238_h4CC4[k];
                *dst = D_801D6238_h4CC4[k + 1];
            } else {
                *dst++ = 0x81;
                *dst = 0x40;
            }
        } else {
            *dst++ = 0x81;
            *dst = 0x40;
        }
        dst++;
    }
    *dst = 0;
}

typedef struct { u8 r, g, b, c; } Cl_h4D6C;
extern s32 D_801D63B4_h4D6C asm("D_801D63B4");
extern s32 D_801D6418_h4D6C asm("D_801D6418");
extern void func_8004257C_h4D6C(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
void func_801D4D6C(s32 x, s32 y, u8 *s, s32 ot) {
    s32 n;
    s32 col;

    col = 0x808080;
    ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801D63B4_h4D6C / 128;
    ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801D63B4_h4D6C / 128;
    ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801D63B4_h4D6C / 128;
    while (*s != 0) {
        if (*s >= '0' && *s <= '9') {
            n = 0;
            if (*s != '0') {
                n = *s - '0';
            }
            func_8004257C_h4D6C(x, y, D_801D6418_h4D6C, n + 9, ot, 0, col);
        }
        s++;
        x += 0xC;
    }
}

void func_8004257C_801D4EA8(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
extern s32 D_801D63B4_801D4EA8 asm("D_801D63B4");
extern s32 D_801D6418_801D4EA8 asm("D_801D6418");

void func_801D4EA8(s32 x, s32 y, u8 *s, s32 col, s32 arg4) {
    u8 *p;
    s32 c;
    s32 glyph;

    *(u8 *)&col = *(u8 *)&col * D_801D63B4_801D4EA8 / 128;
    p = (u8 *)&col;
    p[1] = p[1] * D_801D63B4_801D4EA8 / 128;
    p[2] = p[2] * D_801D63B4_801D4EA8 / 128;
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
                func_8004257C_801D4EA8(x, y, D_801D6418_801D4EA8, glyph + 0x15, arg4, 0, col);
            }
            s++;
            c = *s;
            x += 8;
        } while (c != 0);
    }
}

s32 func_801D6328_b0(s32, s32, s32, s32, s32) asm("func_801D6328");

void func_801D5010(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801D6328_b0(arg0, arg1, arg2, 0x808080, arg3);
}

typedef struct { u8 r, g, b, c; } Cl_h5038;
typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x, y; u8 u, v; u16 clut; } Sp_h5038;
typedef struct { u8 p[3]; u8 len; s32 w4; } Tp_h5038;
extern s32 D_801D63B4_h5038 asm("D_801D63B4");
extern Sp_h5038 *D_1F800014_h5038 asm("D_1F800014");
extern void AddPrim_h5038(s32, void *) asm("AddPrim");
void func_801D5038(s32 x, s32 y, u8 *s, s32 ot, u32 c) {
    s32 w = 0x10;
    s32 h = 0x10;
    s32 n, row, i;
    Cl_h5038 *q;
    Sp_h5038 *p;
    Tp_h5038 *t;

    ((Cl_h5038 *)&c)->r = ((Cl_h5038 *)&c)->r * D_801D63B4_h5038 / 128;
    q = (Cl_h5038 *)&c;
    q->g = q->g * D_801D63B4_h5038 / 128;
    q->b = q->b * D_801D63B4_h5038 / 128;
    for (i = 0; *s != 0; i++) {
        row = 3;
        if (*s >= '0' && *s <= '9') {
            n = *s - '0';
            if (n >= 5) {
                n = *s - '5';
                row = 4;
            }
            p = D_1F800014_h5038;
            D_1F800014_h5038 = p + 1;
            p->len = 3;
            p->code = 0x7C;
            p->u = n * w;
            p->v = row * h;
            p->r = c;
            p->g = c >> 8;
            p->b = c >> 16;
            p->x = x + i * w;
            p->y = y;
            p->clut = 0x3231;
            AddPrim_h5038(ot, p);
        }
        s++;
    }
    t = (Tp_h5038 *)D_1F800014_h5038;
    D_1F800014_h5038 = (Sp_h5038 *)(t + 1);
    t->len = 1;
    t->w4 = 0xE1000208;
    AddPrim_h5038(ot, t);
}

extern u8 D_8005783C_b4[] asm("D_8005783C");
extern u8 D_800719B0_b4[] asm("D_800719B0");

/* Record B of table A: table 1 is 16-byte records at D_800719B0; the others are offset tables in
 * the D_8005783C archive (offset of table A at +4 + A*4, then u16 offsets of its records). */
u8 *func_801D5208(s32 a, s32 b) {
    u8 *base = D_8005783C_b4;
    u8 *t;

    if (a == 1) {
        return D_800719B0_b4 + b * 16;
    }
    t = base + ((s32 *)base)[a + 1];
    return t + ((u16 *)t)[b];
}

s32 func_801D5250(s32 arg0, s32 arg1)
{
  unsigned short new_var;
  new_var = *((s32 *) ((arg1 * 2) + arg0));
  return arg0 + new_var;
}

/* near-twin of func_801D68BC (0 immediates changed) */
extern s32 D_801F40D4_h_1D63B4_b735 asm("D_801D63B4");
void func_8004257C_h_b735(s16, s16, s32, s32, s32, s32, s32) asm("func_8004257C");
/* Draw with the colour (packed r, g, b bytes) dimmed by the menu fade level (D_801D63B4 / 128). */
void func_801D5264(s16 x, s16 y, s32 a2, s32 a3, s32 a4, s32 a5, s32 col) {
    u8 *c;

    *(u8 *)&col = *(u8 *)&col * D_801F40D4_h_1D63B4_b735 / 128;
    c = (u8 *)&col;
    c[1] = c[1] * D_801F40D4_h_1D63B4_b735 / 128;
    c[2] = c[2] * D_801F40D4_h_1D63B4_b735 / 128;
    func_8004257C_h_b735(x, y, a2, a3, a4, a5, col);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3_531C;
extern PF3_531C *D_1F800014_hmname asm("D_1F800014");
extern s16 D_801D63B8_hmname asm("D_801D63B8"); extern s16 D_801D63BA_hmname asm("D_801D63BA"); void AddPrim_hmname(void *, void *) asm("AddPrim");
void func_801D531C(s32 x, s32 y, s32 flag, void *ot) { PF3_531C *p = D_1F800014_hmname; D_1F800014_hmname = p + 1; ((u8 *)p)[3] = 4; p->code = 0x20; p->x0 = x; p->y0 = y; p->x1 = x; p->y1 = y + 0xC; p->x2 = x + 0x17; p->y2 = y + 6; if (flag != 0) { p->r0 = D_801D63B8_hmname; p->g0 = D_801D63B8_hmname - 0x80; p->b0 = D_801D63B8_hmname - 0x80; if (D_801D63B8_hmname > 0xF0) { D_801D63BA_hmname = -1; } else if (D_801D63B8_hmname < 0x90) { D_801D63BA_hmname = 1; } D_801D63B8_hmname += D_801D63BA_hmname * 2; } else { p->r0 = 0x80; p->g0 = 0; p->b0 = 0; } AddPrim_hmname(ot, p); }

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp4_h5418;
typedef struct { u8 p[3]; u8 len; u32 w4; } Dm_h5418;
typedef struct { u8 r, g, b, c; } Cl_h5418;
extern s32 D_801D63B4_h5418 asm("D_801D63B4");
extern s32 D_801D6478_h5418[] asm("D_801D6478");
extern s32 D_801D6488_h5418[] asm("D_801D6488");
extern u8 *D_1F800014_h5418 asm("D_1F800014");
extern void AddPrim_h5418(void *, void *) asm("AddPrim");
static __inline__ u8 ColG(u32 c) { return c >> 8; }
static __inline__ u8 ColB(u32 c) { return c >> 16; }
void func_801D5418(s32 i, s32 x, s32 y, void *ot, u32 c) {
    Cl_h5418 *q;
    Sp4_h5418 *p, *o;
    Dm_h5418 *m;
    s32 k = i;
    u8 r, g, b;

    ((Cl_h5418 *)&c)->r = ((Cl_h5418 *)&c)->r * D_801D63B4_h5418 / 128;
    q = (Cl_h5418 *)&c;
    q->g = q->g * D_801D63B4_h5418 / 128;
    q->b = q->b * D_801D63B4_h5418 / 128;
    if (i >= 3) {
        k = i - 3;
        i = 1;
    }
    x += D_801D6478_h5418[i];
    y += D_801D6488_h5418[i];
    p = (Sp4_h5418 *)D_1F800014_h5418;
    o = p + 1;
    D_1F800014_h5418 = (u8 *)(p + 2);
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
    AddPrim_h5418(ot, p);
    AddPrim_h5418(ot, o);
    m = (Dm_h5418 *)D_1F800014_h5418;
    D_1F800014_h5418 = (u8 *)(m + 1);
    m->len = 1;
    m->w4 = (((i * 64 + 0x240) & 0x3FF) >> 6) | 0xE1000280;
    AddPrim_h5418(ot, m);
}

s32 func_801D5B64_b1(s32, s32, s32, s16, s32, s32, s32, s32, s32) asm("func_801D5B64");
extern s32 D_801D6414_b1 asm("D_801D6414");

void func_801D55FC(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801D5B64_b1(arg0, arg1, 0x1000, arg2, 0, 0, D_801D6414_b1, arg3, 0x707070);
}

extern s32 D_801D63BC_h5648 asm("D_801D63BC");
extern s32 D_801D63C0_h5648 asm("D_801D63C0");
extern s32 D_801D63C4_h5648 asm("D_801D63C4");
extern s32 D_8007EE0C_h5648 asm("D_8007EE0C");
extern void func_801D55FC_h5648(s32, s32, s16, s32) asm("func_801D55FC");
extern s32 D_801D6418_h5648 asm("D_801D6418");
extern void func_801D5264_h5648(s32, s32, s32, s32, s32, s32, s32) asm("func_801D5264");
extern void func_801D597C_h5648(s32, s32, s32, s32) asm("func_801D597C");
void func_801D5648(s32 sel, s32 ot, s32 f)
{
  s32 t[3] = {-0x3E8, -0x4E0, -0x578};
  s32 i;
  s32 y;
  s32 b;
  s32 n;
  s32 c;
  if (f & 1)
  {
    if (sel != D_801D63BC_h5648)
    {
      y = (((t[sel] - D_801D63C0_h5648) / 10) * D_801D63C4_h5648) + D_801D63C0_h5648;
      D_801D63C0_h5648 = y;
      if (D_801D63C4_h5648 < 10)
      {
        D_801D63C4_h5648++;
      }
      else
      {
        D_801D63C4_h5648 = 0;
        D_801D63BC_h5648 = sel;
      }
    }
    else
    {
      y = t[sel];
    }
    func_801D55FC_h5648(0x1BE, 0x16F, y, D_8007EE0C_h5648 + 0x10);
    b = 0x73;
    n = 3;
    func_801D5264_h5648(0x1BE, 0x16F, D_801D6418_h5648, 0x70, ot, 0, 0x808080);
    func_801D597C_h5648(0x1BE, 0x16F, 0x800, ot);
    for (i = 0; i < n; i++)
    {
      c = 0x808080;
      if (i == sel)
      {
        c = 0x4E77;
      }
      func_801D5264_h5648(0x1BE, 0x16F, D_801D6418_h5648, b + i, ot, 0, c);
    }

  }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_57F8;
typedef struct { u32 tag; u32 code; } DT_57F8;
extern u8 *D_1F800014_hm57F8 asm("D_1F800014"); extern s32 D_801D63B4_hm57F8 asm("D_801D63B4"); void AddPrim_hm57F8(void *, void *) asm("AddPrim"); u16 GetClut_hm57F8(s32, s32) asm("GetClut");
void func_801D57F8(void *ot) { u32 col; s32 i, j; SP_57F8 *p; DT_57F8 *t; col = 0x808080; ((u8 *)&col)[0] = ((u8 *)&col)[0] * D_801D63B4_hm57F8 / 128; ((u8 *)&col)[1] = ((u8 *)&col)[1] * D_801D63B4_hm57F8 / 128; ((u8 *)&col)[2] = ((u8 *)&col)[2] * D_801D63B4_hm57F8 / 128; for (j = 0; j < 7; j++) { for (i = 0; i < 8; i++) { p = (SP_57F8 *)D_1F800014_hm57F8; D_1F800014_hm57F8 = (u8 *)(p + 1); p->y0 = j << 6; p->x0 = i << 6; p->u0 = 0; p->v0 = 0x80; p->w = 0x40; p->h = 0x40; p->clut = GetClut_hm57F8(0x380, 0xC0); *(u32 *)&p->r0 = col; ((u8 *)p)[3] = 4; p->code = 0x64; AddPrim_hm57F8(ot, p); } } t = (DT_57F8 *)D_1F800014_hm57F8; D_1F800014_hm57F8 = (u8 *)(t + 1); ((u8 *)t)[3] = 1; t->code = 0xE100020E; AddPrim_hm57F8(ot, t); }

typedef struct { s16 vx, vy, vz, pad; } SV_h597C;
typedef struct { s32 vx, vy, vz, pad; } VV_h597C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h597C;
typedef struct { u8 r, g, b, cd; } Co_h597C;
extern s32 D_801D63B4_h597C asm("D_801D63B4");
extern s32 D_801D6410_h597C asm("D_801D6410");
void RotMatrix_h597C() asm("RotMatrix");
void ScaleMatrix_h597C() asm("ScaleMatrix");
void func_80026404_h597C() asm("func_80026404");
void SetRotMatrix_h597C() asm("SetRotMatrix");
void SetTransMatrix_h597C() asm("SetTransMatrix");
void func_8008EF24_h597C() asm("func_8008EF24");
void func_8008EF68_h597C() asm("func_8008EF68");
void func_8008EF78_h597C() asm("func_8008EF78");
void func_8008EF4C_h597C() asm("func_8008EF4C");
void func_80090E44_h597C() asm("func_80090E44");
void func_801D597C(s32 x, s32 y, s32 size, void *ot) {
    VV_h597C t;
    SV_h597C rot = {0};
    VV_h597C sc = {0xD99, 0x1000, 0x1000};
    Co_h597C col = {0x80, 0x80, 0x80};
    Mx_h597C m;

    t.vx = x - 0x140;
    t.vy = y - 0xF0;
    t.vz = 0x200;
    sc.vx = sc.vx * size >> 12;
    sc.vy = sc.vy * size >> 12;
    sc.vz = sc.vz * size >> 12;
    RotMatrix_h597C(&rot, &m);
    ScaleMatrix_h597C(&m, &sc);
    func_80026404_h597C(&m, &t);
    SetRotMatrix_h597C(&m);
    SetTransMatrix_h597C(&m);
    func_8008EF24_h597C(D_801D6410_h597C, 2);
    func_8008EF68_h597C(D_801D6410_h597C, 3);
    func_8008EF78_h597C(D_801D6410_h597C, 0xFE00);
    col.r = col.r * D_801D63B4_h597C / 128;
    col.g = col.g * D_801D63B4_h597C / 128;
    col.b = col.b * D_801D63B4_h597C / 128;
    func_8008EF4C_h597C(D_801D6410_h597C, &col);
    func_80090E44_h597C(D_801D6410_h597C, ot);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5B64;
typedef struct { s32 vx, vy, vz, pad; } VV_h5B64;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h5B64;
typedef struct { u8 r, g, b, cd; } Co_h5B64;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h5B64;
extern u8 *D_8007EE0C_h5B64 asm("D_8007EE0C");
extern s32 D_801D63B4_h5B64 asm("D_801D63B4");
void RotMatrix_h5B64() asm("RotMatrix");
void ScaleMatrix_h5B64() asm("ScaleMatrix");
void func_80026404_h5B64() asm("func_80026404");
void SetRotMatrix_h5B64() asm("SetRotMatrix");
void SetTransMatrix_h5B64() asm("SetTransMatrix");
void func_8008EF24_h5B64() asm("func_8008EF24");
void func_8008EF68_h5B64() asm("func_8008EF68");
void func_8008EF78_h5B64() asm("func_8008EF78");
void func_8008EF4C_h5B64() asm("func_8008EF4C");
void func_80090E44_h5B64() asm("func_80090E44");
void func_801D5B64(s32 x, s32 y, s32 size, s32 rz, s32 narrow, s32 anim, s32 model, s32 unused, u32 rgb) {
    VV_h5B64 t;
    SV_h5B64 rot = {0};
    VV_h5B64 sc = {0x1000, 0x1000, 0x1000};
    Co_h5B64 col = *(Co_h5B64 *)&rgb;
    Mx_h5B64 m;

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
    RotMatrix_h5B64(&rot, &m);
    ScaleMatrix_h5B64(&m, &sc);
    func_80026404_h5B64(&m, &t);
    SetRotMatrix_h5B64(&m);
    SetTransMatrix_h5B64(&m);
    if (anim) {
        func_8008EF24_h5B64(model, 2);
    }
    func_8008EF68_h5B64(model, anim - 1);
    func_8008EF78_h5B64(model, 0xFE00);
    col.r = col.r * D_801D63B4_h5B64 / 128;
    col.g = col.g * D_801D63B4_h5B64 / 128;
    col.b = col.b * D_801D63B4_h5B64 / 128;
    func_8008EF4C_h5B64(model, &col);
    func_80090E44_h5B64(model, D_8007EE0C_h5B64 + 0x14);
}

extern volatile s32 D_801D61B0_801D5D98 asm("D_801D61B0");
s32 DrawSync_801D5D98(s32) asm("DrawSync");
void func_8003D504_801D5D98(s32) asm("func_8003D504");
s32 func_8003D8F4_801D5D98(s32, s32, s32) asm("func_8003D8F4");
void func_80044EE0_801D5D98(s32) asm("func_80044EE0");
void func_8004582C_801D5D98(s32) asm("func_8004582C");
void func_80045F14_801D5D98(s32, s32, s32) asm("func_80045F14");
void func_800DC7EC_801D5D98(s32, s32, s32, s32, s32) asm("func_800DC7EC");

/* Allocates a 0x7220-byte buffer, fills it from `arg0 + 0xD`, uploads it (with D_801D61B0 set
 * while the transfer runs), then frees it. */
void func_801D5D98(s32 arg0) {
    s32 buf;

    func_8004582C_801D5D98(9);
    buf = func_8003D8F4_801D5D98(0x7220, 0, 6);
    func_80045F14_801D5D98(arg0 + 0xD, buf, 0);
    func_80044EE0_801D5D98(0);
    D_801D61B0_801D5D98 = 1;
    func_800DC7EC_801D5D98(buf, 0, 0x1C2, 0x2C0, 0);
    DrawSync_801D5D98(0);
    D_801D61B0_801D5D98 = 0;
    func_8003D504_801D5D98(buf);
}

s32 func_8004A18C_b7(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D5E30(s32 arg0) {
    func_8004A18C_b7(arg0, 0x40, 0x80, 0x7F);
}

s32 func_8004A18C_b8(s32, s32, s32, s32) asm("func_8004A18C");
void func_801D5E58(s32 arg0, s32 arg1) {
    func_8004A18C_b8(arg0, arg1, 0x80, 0x7F);
}
