#include "common.h"

extern s32 D_8006EBC8;
s32 func_801EE000(s32 arg0)
{
  u8 *new_var4;
  int new_var3;
  int new_var;
  s32 var_v0;
  new_var = 0;
  new_var3 = 0x1F;
  var_v0 = new_var;
  new_var4 = &D_8006EBC8;
  new_var4 = ((u8 *) (((arg0 >> 5) * 4) + new_var4)) + 0x3794;
  new_var = (*((s32 *) new_var4)) & (1 << (arg0 & new_var3));
  if (new_var) {
    var_v0 = -1;
    return var_v0;
  }
  if (new_var || var_v0) {
  } else {
    return var_v0;
  }
}

extern s32 D_8006EBC8;
s32 func_801EE03C(s32 arg0)
{
    register s32 reg_a1 asm("a1");
    register s32 reg_v1 asm("v1");
    s32 mask;
    s32 val;

    reg_v1 = (s32)&D_8006EBC8;
    reg_a1 = ((arg0 >> 5) * 4) + reg_v1;
    mask = 1 << (arg0 & 0x1F);
    val = *(s32 *)(reg_a1 + 0x379C);
    if (!(val & mask)) {
        return 0;
    }
    return -1;
}

s32 func_800A5490(s32, s32);
s32 func_800D6C94(s32, s32, s32, s32, s32);
void func_801EE078(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 p;

    func_800D6C94(arg1, arg2, 0x20, 0x40, arg0 + 0x220);
    p = arg0 + 0x14;
    func_800A5490(p, 0x100);
    func_800D6C94(arg3, arg4, 0x100, 1, p);
}

typedef struct { u32 addr : 24; u32 len : 8; } Tag_hE0F4_hE0F4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hE0F4_hE0F4;
extern Ft4_hE0F4_hE0F4 D_801F23A8_hE0F4[][2][3] asm("D_801F23A8");
extern s32 D_800E3A44_hE0F4 asm("D_800E3A44");
void func_800CF664_hE0F4() asm("func_800CF664");
void func_80011574_hE0F4() asm("func_80011574");
u16 GetClut_hE0F4_hE0F4(s32, s32) asm("GetClut");
u16 GetTPage_hE0F4_hE0F4(s32, s32, s32, s32) asm("GetTPage");
/* Draw a level (types 0-1: three large digits) or a small two-digit number, blanking leading zeros. */
void func_801EE0F4(s32 num, s32 type, s32 x, s32 y, u32 *ot) {
    u8 d[8];
    s32 i;
    Ft4_hE0F4_hE0F4 *p;

    func_800CF664_hE0F4(num, d);
    for (i = 0; i < 5; i++) {
        if (d[i] != 0) {
            break;
        }
        d[i] = 10;
    }
    if (type < 2) {
        for (i = 0; i < 3; i++) {
            p = &D_801F23A8_hE0F4[type][D_800E3A44_hE0F4][i];
            func_80011574_hE0F4(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = x + i * 16;
            p->y0 = y;
            p->x1 = x + i * 16 + 16;
            p->y1 = y;
            p->x2 = x + i * 16;
            p->y2 = y + 12;
            p->x3 = x + i * 16 + 16;
            p->y3 = y + 12;
            p->u0 = d[i + 3] * 16;
            p->v0 = 0x94;
            p->u1 = d[i + 3] * 16 + 16;
            p->v1 = 0x94;
            p->u2 = d[i + 3] * 16;
            p->v2 = 0xA0;
            p->u3 = d[i + 3] * 16 + 16;
            p->v3 = 0xA0;
            p->clut = GetClut_hE0F4_hE0F4(0x3C0, 0xF2);
            p->tpage = GetTPage_hE0F4_hE0F4(0, 0, 0x3C0, 0);
            ((Tag_hE0F4_hE0F4 *)p)->addr = ((Tag_hE0F4_hE0F4 *)ot)->addr;
            ((Tag_hE0F4_hE0F4 *)ot)->addr = (u32)p;
        }
    } else {
        for (i = 0; i < 2; i++) {
            p = &D_801F23A8_hE0F4[type][D_800E3A44_hE0F4][i];
            func_80011574_hE0F4(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = x + i * 14;
            p->y0 = y;
            p->x1 = x + i * 14 + 14;
            p->y1 = y;
            p->x2 = x + i * 14;
            p->y2 = y + 12;
            p->x3 = x + i * 14 + 14;
            p->y3 = y + 12;
            p->u0 = d[i + 4] * 14;
            p->v0 = 0xA2;
            p->u1 = d[i + 4] * 14 + 14;
            p->v1 = 0xA2;
            p->u2 = d[i + 4] * 14;
            p->v2 = 0xAE;
            p->u3 = d[i + 4] * 14 + 14;
            p->v3 = 0xAE;
            p->clut = GetClut_hE0F4_hE0F4(0x3C0, 0xF2);
            p->tpage = GetTPage_hE0F4_hE0F4(0, 0, 0x3C0, 0);
            ((Tag_hE0F4_hE0F4 *)p)->addr = ((Tag_hE0F4_hE0F4 *)ot)->addr;
            ((Tag_hE0F4_hE0F4 *)ot)->addr = (u32)p;
        }
    }
}

INCLUDE_ASM("asm/ov_party2/nonmatchings/party2_801EE000", func_801EE460);

INCLUDE_ASM("asm/ov_party2/nonmatchings/party2_801EE000", func_801EE694);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } LF3_hEB1C_hEB1C;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_hEB1C_hEB1C;
extern LF3_hEB1C_hEB1C D_801F31E8_hEB1C[][2][2] asm("D_801F31E8");
extern s32 D_800E3A44_hEB1C asm("D_800E3A44");
void SetLineF3_hEB1C_hEB1C(LF3_hEB1C_hEB1C *) asm("SetLineF3");
void func_801EEB1C(s32 a0, u32 *ot, s32 x, s32 y) {
    s32 x0 = x - 3;
    s32 y0 = y - 2;

    SetLineF3_hEB1C_hEB1C(D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C);
    SetLineF3_hEB1C_hEB1C(D_801F31E8_hEB1C[a0][1] + D_800E3A44_hEB1C);
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->r0 = 0x40;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->g0 = 0x40;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->b0 = 0x40;
    (D_801F31E8_hEB1C[a0][1] + D_800E3A44_hEB1C)->r0 = 0xFF;
    (D_801F31E8_hEB1C[a0][1] + D_800E3A44_hEB1C)->g0 = 0xFF;
    (D_801F31E8_hEB1C[a0][1] + D_800E3A44_hEB1C)->b0 = 0xFF;
    D_801F31E8_hEB1C[a0][0][D_800E3A44_hEB1C].x0 = x + 0x41;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->y0 = y0;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->x1 = x + 0x41;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->y1 = y + 0x20;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->x2 = x0;
    (D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C)->y2 = y + 0x20;
    D_801F31E8_hEB1C[a0][1][D_800E3A44_hEB1C].x0 = x + 0x41;
    D_801F31E8_hEB1C[a0][1][D_800E3A44_hEB1C].y0 = y0;
    D_801F31E8_hEB1C[a0][1][D_800E3A44_hEB1C].x1 = x0;
    D_801F31E8_hEB1C[a0][1][D_800E3A44_hEB1C].y1 = y0;
    D_801F31E8_hEB1C[a0][1][D_800E3A44_hEB1C].x2 = x0;
    D_801F31E8_hEB1C[a0][1][D_800E3A44_hEB1C].y2 = y + 0x20;
    ((Tag_hEB1C_hEB1C *)(D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C))->addr = ((Tag_hEB1C_hEB1C *)ot)->addr;
    ((Tag_hEB1C_hEB1C *)ot)->addr = (u32)(D_801F31E8_hEB1C[a0][0] + D_800E3A44_hEB1C);
    ((Tag_hEB1C_hEB1C *)(D_801F31E8_hEB1C[a0][1] + D_800E3A44_hEB1C))->addr = ((Tag_hEB1C_hEB1C *)ot)->addr;
    ((Tag_hEB1C_hEB1C *)ot)->addr = (u32)(D_801F31E8_hEB1C[a0][1] + D_800E3A44_hEB1C);
}

typedef struct { s16 vx, vy, vz, pad; } SV_hED54;
typedef struct { s32 vx, vy, vz, pad; } VV_hED54;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_hED54;
typedef struct { u8 r, g, b, cd; } Co_hED54;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_hED54;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hED54;
typedef struct { s32 id; void *p; } Ld_hED54;
typedef struct { u8 pad[0x2D]; u8 icon; u8 pad2[0xCC - 0x2E]; } Ch_hED54;
typedef struct { Ch_hED54 ch[44]; u8 pad[0x2DD8 - 44 * 0xCC]; s32 have[2]; u8 pad2[0x379C - 0x2DE0]; s32 gone[2]; } Sv_hED54;
extern Sv_hED54 D_8006EBC8_hED54[] asm("D_8006EBC8");
extern u8 D_801F4F58_hED54[] asm("D_801F4F58");
extern u8 D_800E157C_hED54[][2] asm("D_800E157C");
extern void *D_801F22E8_hED54[] asm("D_801F22E8");
extern Ld_hED54 D_801F2178_hED54[] asm("D_801F2178");
extern Ft4_hED54 *D_801F2398_hED54[] asm("D_801F2398");
extern void *D_801F23A0_hED54[] asm("D_801F23A0");
extern s32 D_801F4F84_hED54 asm("D_801F4F84");
void func_800A4E0C_hED54() asm("func_800A4E0C");
void func_8004582C_hED54() asm("func_8004582C");
void func_8003D504_hED54() asm("func_8003D504");
void func_80046698_hED54() asm("func_80046698");
void func_80044EE0_hED54() asm("func_80044EE0");
void func_801EE078_hED54() asm("func_801EE078");
void DrawSync_hED54() asm("DrawSync");
void func_80011574_hED54() asm("func_80011574");
void func_800A54D4_hED54() asm("func_800A54D4");
void func_800D6900_hED54() asm("func_800D6900");
void SetDispMask_hED54() asm("SetDispMask");
void func_800D6BD4_hED54() asm("func_800D6BD4");
void func_800A4DE4_hED54() asm("func_800A4DE4");
s32 func_80044924_hED54(s32) asm("func_80044924");
void *func_8003D8F4_hED54(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044DD4_hED54(void) asm("func_80044DD4");
s32 func_800A4F44_hED54(void) asm("func_800A4F44");
u16 GetClut_hED54(s32, s32) asm("GetClut");
u16 GetTPage_hED54(s32, s32, s32, s32) asm("GetTPage");
/* Load the portraits of every recruited character plus the three screen images, and set up their quads. */
void func_801EED54(void) {
    u8 ids[0x2C];
    s32 i, n, j;
    void *a, *b, *c;

    func_800A4E0C_hED54();
    for (n = 0; n < 0x2C; n++) {
        ids[n] = 0xFF;
        D_801F4F58_hED54[n] = 0xFF;
    }
    n = 0;
    for (i = 0; i < 0x2C; i++) {
        s32 m;

        if ((D_8006EBC8_hED54[0].have[i >> 5] & (m = 1 << (i & 0x1F))) && !(D_8006EBC8_hED54[0].gone[i >> 5] & m)) {
            D_801F4F58_hED54[n] = i;
            ids[n] = D_8006EBC8_hED54[0].ch[i].icon;
            if (ids[n] == 0xFF) {
                ids[n] = 0;
            }
            n++;
        }
    }
    D_801F4F84_hED54 = n;
    func_8004582C_hED54(5);
    func_8003D504_hED54(func_8003D8F4_hED54(func_80044924_hED54(0x736) * 44, 1, 2));
    for (i = 0; i < D_801F4F84_hED54; i++) {
        D_801F2178_hED54[i].id = D_800E157C_hED54[ids[i]][0] + 0x736;
        D_801F2178_hED54[i].p = D_801F22E8_hED54[i] = func_8003D8F4_hED54(func_80044924_hED54(D_800E157C_hED54[ids[i]][0] + 0x736), 1, 2);
    }
    D_801F2178_hED54[i].id = 0;
    D_801F2178_hED54[i].p = 0;
    func_80046698_hED54(D_801F2178_hED54, 0);
    while (func_80044DD4_hED54()) {
        func_800A4F44_hED54();
    }
    func_80044EE0_hED54(0);
    for (i = 0; i < D_801F4F84_hED54; i++) {
        func_801EE078_hED54(D_801F22E8_hED54[i], (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100, 0x280, i + 0x80);
        DrawSync_hED54(0);
        func_8003D504_hED54(D_801F22E8_hED54[i]);
    }
    D_801F2398_hED54[0] = func_8003D8F4_hED54(0x6E0, 0, 2);
    D_801F2398_hED54[1] = func_8003D8F4_hED54(0x6E0, 0, 2);
    D_801F23A0_hED54[0] = func_8003D8F4_hED54(0x78, 0, 2);
    D_801F23A0_hED54[1] = func_8003D8F4_hED54(0x78, 0, 2);
    for (i = 0; i < D_801F4F84_hED54; i++) {
        Ft4_hED54 *p = &D_801F2398_hED54[0][i];
        Ft4_hED54 *q = &D_801F2398_hED54[1][i];

        func_80011574_hED54(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->x0 = (i & 3) * 64;
        p->y0 = (i >> 2) * 32;
        p->x1 = (i & 3) * 64 + 0x40;
        p->y1 = (i >> 2) * 32;
        p->x2 = (i & 3) * 64;
        p->y2 = (i >> 2) * 32 + 0x20;
        p->x3 = (i & 3) * 64 + 0x40;
        p->y3 = (i >> 2) * 32 + 0x20;
        p->u0 = ((i >> 2) * 64) & 0x7F;
        p->v0 = (i & 3) * 64;
        p->u1 = (((i >> 2) * 64) & 0x7F) + 0x3F;
        p->v1 = (i & 3) * 64;
        p->u2 = ((i >> 2) * 64) & 0x7F;
        p->v2 = (i & 3) * 64 + 0x3F;
        p->u3 = (((i >> 2) * 64) & 0x7F) + 0x3F;
        p->v3 = (i & 3) * 64 + 0x3F;
        p->clut = GetClut_hED54(0x280, i + 0x80);
        p->tpage = GetTPage_hED54(1, 0, (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100);
        *q = *p;
    }
    D_801F2178_hED54[0].id = 0x716;
    D_801F2178_hED54[0].p = a = func_8003D8F4_hED54(func_80044924_hED54(0x716), 1, 2);
    D_801F2178_hED54[1].id = 0x717;
    D_801F2178_hED54[1].p = b = func_8003D8F4_hED54(func_80044924_hED54(0x717), 1, 2);
    D_801F2178_hED54[2].id = 0x718;
    D_801F2178_hED54[2].p = c = func_8003D8F4_hED54(func_80044924_hED54(0x718), 1, 2);
    D_801F2178_hED54[3].id = 0;
    D_801F2178_hED54[3].p = 0;
    func_80046698_hED54(D_801F2178_hED54, 0);
    while (func_80044DD4_hED54()) {
        func_800A4F44_hED54();
    }
    func_800A54D4_hED54(a, 0x3C0, 0, 0x3C0, 0xF2);
    func_800A54D4_hED54(b, 0x280, 0, 0x280, 0xFF);
    func_800A54D4_hED54(c, 0x380, 0, 0x280, 0x7F);
    func_8003D504_hED54(a);
    func_8003D504_hED54(b);
    func_8003D504_hED54(c);
    while (func_800A4F44_hED54() == -1) {
    }
    func_800A4F44_hED54();
    func_800D6900_hED54();
    SetDispMask_hED54(0);
    func_800D6BD4_hED54(0, 0, 0x280, 0xE0);
    func_800D6BD4_hED54(0, 0x100, 0x280, 0xE0);
    func_800A4DE4_hED54();
}

typedef struct {
    u8 pad[0x2DE4];
    u8 b[4];
} S8006EBC8;

s32 func_801EF31C(s32 arg0) {
    s32 i;

    for (i = 3; i < 4; i++) {
        if (((S8006EBC8 *)&D_8006EBC8)->b[i] == arg0) {
            return -1;
        }
    }
    return 0;
}

/* twin of func_801EF354 */
extern u8 D_801F4F58;
extern s32 D_801F4F84;
s32 func_801EF358(s32 arg0) {
    s32 i;

    for (i = 0; i < D_801F4F84; i++) {
        if ((&D_801F4F58)[i] == arg0) {
            return i;
        }
    }
    return 0;
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hF3A8;
typedef struct { u32 a[3]; } P3_hF3A8;
typedef struct { u8 p[0x2DE7]; u8 b2DE7; } Gg_hF3A8;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_hF3A8;
#define ADDM_hF3A8(o, p) { *(u32 *)(p) = (*(u32 *)(p) & 0xFF000000) | (*(o) & 0xFFFFFF); *(o) = (*(o) & 0xFF000000) | ((u32)(p) & 0xFFFFFF); }
#define ADDT_hF3A8(o, p) { ((Tg_hF3A8 *)(p))->addr = ((Tg_hF3A8 *)(o))->addr; ((Tg_hF3A8 *)(o))->addr = (u32)(p); }
#define XYWH_hF3A8(p, X, Y, W, H) { (p)->x0 = X; (p)->y0 = Y; (p)->x1 = X + W; (p)->y1 = Y; (p)->x2 = X; (p)->y2 = Y + H; (p)->x3 = X + W; (p)->y3 = Y + H; }
#define RGB_hF3A8(p, R, G, B) { (p)->r0 = R; (p)->g0 = G; (p)->b0 = B; }
typedef struct { s16 x, y, w, h; } Rc_hF3A8;
extern u8 D_800E4120_hF3A8 asm("D_800E4120");
extern s32 D_801F4F50_hF3A8 asm("D_801F4F50");
extern s32 D_801F4FF8_hF3A8 asm("D_801F4FF8");
extern u16 D_800E5758_hF3A8 asm("D_800E5758");
extern void func_800CF5FC_hF3A8(s32) asm("func_800CF5FC");
extern s32 D_801F4FEC_hF3A8 asm("D_801F4FEC");
extern s32 D_801F4FF0_hF3A8 asm("D_801F4FF0");
extern s32 D_801F4FF4_hF3A8 asm("D_801F4FF4");
extern s32 D_801F4FFC_hF3A8 asm("D_801F4FFC");
extern s32 D_801F2078_hF3A8 asm("D_801F2078");
extern u8 D_801F4F58_hF3A8[] asm("D_801F4F58");
extern s32 func_801EF31C_hF3A8(s32) asm("func_801EF31C");
extern s32 func_801EF358_hF3A8(s32) asm("func_801EF358");
extern void func_801EE460_hF3A8(s32) asm("func_801EE460");
extern void func_801EEB1C_hF3A8(s32, u32 *, s32, s32) asm("func_801EEB1C");
extern u8 D_800719AF_hF3A8 asm("D_800719AF");
extern s32 D_801F207C_hF3A8 asm("D_801F207C");
extern s32 D_800E3A44_hF3A8 asm("D_800E3A44");
extern P3_hF3A8 D_801F4FA8_hF3A8[] asm("D_801F4FA8");
extern P3_hF3A8 D_801F4F88_hF3A8[] asm("D_801F4F88");
extern Ft4_hF3A8 D_801F32F8_hF3A8[] asm("D_801F32F8");
extern Ft4_hF3A8 D_801F32A8_hF3A8[] asm("D_801F32A8");
extern Ft4_hF3A8 *D_801F2398_hF3A8[] asm("D_801F2398");
extern Ft4_hF3A8 *D_801F23A0_hF3A8[] asm("D_801F23A0");
extern s32 D_801F4F84_hF3A8 asm("D_801F4F84");
extern s32 D_801F4FE8_hF3A8 asm("D_801F4FE8");
extern s16 D_8006B230_hF3A8 asm("D_8006B230");
extern void func_800267A4_hF3A8(s32) asm("func_800267A4");
extern Gg_hF3A8 D_8006EBC8_hF3A8 asm("D_8006EBC8");
void func_801EF3A8(u32 *ot) {
    s32 i, n, k;
    Rc_hF3A8 r;

    if (D_800E4120_hF3A8 == 0) {
        return;
    }
    if (D_801F4F50_hF3A8 != 0) {
        if (D_801F4FF8_hF3A8 == 0) {
            if (D_800E5758_hF3A8 & 0x2000) {
                func_800CF5FC_hF3A8(1);
                if (D_801F4FEC_hF3A8 == 3) {
                    D_801F4FEC_hF3A8 = 0;
                } else {
                    D_801F4FEC_hF3A8++;
                }
            }
            if (D_800E5758_hF3A8 & 0x8000) {
                func_800CF5FC_hF3A8(1);
                if (D_801F4FEC_hF3A8 == 0) {
                    D_801F4FEC_hF3A8 = 3;
                } else {
                    D_801F4FEC_hF3A8--;
                }
            }
            if (D_800E5758_hF3A8 & 0x1000) {
                func_800CF5FC_hF3A8(1);
                if (D_801F4FF0_hF3A8 != 0) {
                    D_801F4FF0_hF3A8--;
                } else if (D_801F4FF4_hF3A8 != 0) {
                    D_801F4FF4_hF3A8--;
                    D_801F4FF8_hF3A8 = 2;
                    D_801F4FFC_hF3A8 = 0x11;
                }
            }
            if (D_800E5758_hF3A8 & 0x4000) {
                func_800CF5FC_hF3A8(1);
                if (D_801F4FF0_hF3A8 != 4) {
                    D_801F4FF0_hF3A8++;
                } else if (D_801F4FF4_hF3A8 != 6) {
                    D_801F4FF4_hF3A8++;
                    D_801F4FF8_hF3A8 = 1;
                    D_801F4FFC_hF3A8 = 0x11;
                }
            }
            D_801F2078_hF3A8 = D_801F4F58_hF3A8[D_801F4FF0_hF3A8 * 4 + D_801F4FEC_hF3A8 + D_801F4FF4_hF3A8 * 4];
            if (D_800E5758_hF3A8 & 0x20) {
                if (D_801F2078_hF3A8 != 0xFF) {
                    if (func_801EF31C_hF3A8(D_801F2078_hF3A8) == 0) {
                        func_800CF5FC_hF3A8(8);
                        D_800719AF_hF3A8 = D_801F2078_hF3A8;
                    } else if (D_801F2078_hF3A8 == D_800719AF_hF3A8) {
                        func_800CF5FC_hF3A8(0x18);
                    }
                } else {
                    func_800CF5FC_hF3A8(0x18);
                }
            }
            if (D_800E5758_hF3A8 & 0x40) {
                func_800CF5FC_hF3A8(6);
                D_801F4F50_hF3A8 = -1;
            }
        } else {
            if (D_801F4FF8_hF3A8 == 1) {
                if (D_801F4FFC_hF3A8 != 0) {
                    D_801F207C_hF3A8 -= 2;
                } else {
                    D_801F4FF8_hF3A8 = 0;
                }
            } else {
                if (D_801F4FFC_hF3A8 != 0) {
                    D_801F207C_hF3A8 += 2;
                } else {
                    D_801F4FF8_hF3A8 = 0;
                }
            }
            D_801F4FFC_hF3A8--;
        }
    }
    ADDT_hF3A8(ot, &D_801F4FA8_hF3A8[D_800E3A44_hF3A8])
    if (D_801F4F50_hF3A8 == 1) {
        n = D_801F4FF0_hF3A8 * 4 + D_801F4FEC_hF3A8 + D_801F4FF4_hF3A8 * 4;
        k = D_801F4F58_hF3A8[n];
        if (k != 0xFF) {
            if (D_801F4FF8_hF3A8 == 0) {
                func_801EE460_hF3A8(k);
            }
            if (func_801EF31C_hF3A8(k) == 0 || D_800719AF_hF3A8 == k) {
                D_801F32F8_hF3A8[D_800E3A44_hF3A8] = D_801F2398_hF3A8[D_800E3A44_hF3A8][n];
                {
                    Ft4_hF3A8 *q = D_801F32F8_hF3A8;

                XYWH_hF3A8(&q[D_800E3A44_hF3A8], (n & 3) * 68 + 0x14A, (n >> 2) * 34 + D_801F207C_hF3A8 + 0x1B, 0x40, 0x20)
                RGB_hF3A8(&q[D_800E3A44_hF3A8], 0x80, 0x80, 0x80)
                ADDT_hF3A8(ot, &q[D_800E3A44_hF3A8])
                }
            }
        }
        func_801EEB1C_hF3A8(1, ot, (n & 3) * 68 + 0x14C, (n >> 2) * 34 + D_801F207C_hF3A8 + 0x1C);
    } else {
        func_801EE460_hF3A8(D_800719AF_hF3A8);
    }
    for (i = 0; i < D_801F4F84_hF3A8; i++) {
        XYWH_hF3A8(&D_801F2398_hF3A8[D_800E3A44_hF3A8][i], (i & 3) * 68 + 0x14C, (i >> 2) * 34 + D_801F207C_hF3A8 + 0x1C, 0x40, 0x20)
        if (i == D_801F4FF0_hF3A8 * 4 + D_801F4FEC_hF3A8 + D_801F4FF4_hF3A8 * 4 && D_801F4F50_hF3A8 == 1) {
            RGB_hF3A8(&D_801F2398_hF3A8[D_800E3A44_hF3A8][i], 0x40, 0, 0)
        } else {
            RGB_hF3A8(&D_801F2398_hF3A8[D_800E3A44_hF3A8][i], 0x40, 0x40, 0x40)
        }
        if (i >> 2 >= D_801F4FF4_hF3A8 - 1 && i >> 2 <= D_801F4FF4_hF3A8 + 5) {
            ADDT_hF3A8(ot, &D_801F2398_hF3A8[D_800E3A44_hF3A8][i])
        }
    }
    ADDT_hF3A8(ot, &D_801F4F88_hF3A8[D_800E3A44_hF3A8])
    func_800267A4_hF3A8(D_8006B230_hF3A8);
    if (D_8006EBC8_hF3A8.b2DE7 != 0xFF) {
        Ft4_hF3A8 *p = D_801F32A8_hF3A8;
        Ft4_hF3A8 *q = &p[D_800E3A44_hF3A8];

        *q = D_801F2398_hF3A8[D_800E3A44_hF3A8][func_801EF358_hF3A8(D_8006EBC8_hF3A8.b2DE7)];
        {
            Ft4_hF3A8 *q = D_801F32A8_hF3A8;

        XYWH_hF3A8(&q[D_800E3A44_hF3A8], D_801F4FE8_hF3A8 * 68 + 0x3E, 0xA4, 0x40, 0x20)
        RGB_hF3A8(&q[D_800E3A44_hF3A8], 0x80, 0x80, 0x80)
        ADDT_hF3A8(ot, &q[D_800E3A44_hF3A8])
        }
    }
    func_801EEB1C_hF3A8(0, ot, D_801F4FE8_hF3A8 * 68 + 0x40, 0xA5);
    *D_801F23A0_hF3A8[D_800E3A44_hF3A8] = *D_801F2398_hF3A8[D_800E3A44_hF3A8];
    RGB_hF3A8(D_801F23A0_hF3A8[D_800E3A44_hF3A8], 0x80, 0x80, 0x80)
    XYWH_hF3A8(D_801F23A0_hF3A8[D_800E3A44_hF3A8], 0x40, 0xA5, 0x40, 0x20)
    ADDT_hF3A8(ot, D_801F23A0_hF3A8[D_800E3A44_hF3A8])
    if (D_8006EBC8_hF3A8.b2DE7 != 0xFF) {
        Ft4_hF3A8 *p = D_801F23A0_hF3A8[D_800E3A44_hF3A8];

        p[2] = D_801F2398_hF3A8[D_800E3A44_hF3A8][func_801EF358_hF3A8(D_8006EBC8_hF3A8.b2DE7)];
        RGB_hF3A8(&D_801F23A0_hF3A8[D_800E3A44_hF3A8][2], 0, 0, 0)
        XYWH_hF3A8(&D_801F23A0_hF3A8[D_800E3A44_hF3A8][2], 0xC8, 0xA5, 0x40, 0x20)
        ADDT_hF3A8(ot, &D_801F23A0_hF3A8[D_800E3A44_hF3A8][2])
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h00DC;
typedef struct { s32 vx, vy, vz, pad; } VV_h00DC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h00DC;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h00DC;
typedef struct { SV_h00DC v[10][4]; u32 dr[2][10][3]; u8 quad[2][10][40]; u8 pad[0xA0]; u32 mode[2][3]; u8 pad2[0x10]; s32 x, y, pad3, pad4; } Ring_h00DC;
extern Ring_h00DC D_801F3388_h00DC[] asm("D_801F3388");
extern s32 D_800E3A44_h00DC asm("D_800E3A44");
void func_80026784_h00DC() asm("func_80026784");
void func_800267A4_h00DC() asm("func_800267A4");
void RotMatrix_gte_h00DC() asm("RotMatrix_gte");
void ScaleMatrix_h00DC() asm("ScaleMatrix");
void SetRotMatrix_h00DC() asm("SetRotMatrix");
void SetTransMatrix_h00DC() asm("SetTransMatrix");
void RotTransPers4_h00DC() asm("RotTransPers4");
void func_801F00DC(u32 *ot, s32 who) {
    SV_h00DC rot;
    VV_h00DC sc;
    Mx_h00DC m;
    s32 p, flag;
    s32 i;

    func_80026784_h00DC(0x140, 0x78);
    func_800267A4_h00DC(0x80);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix_gte_h00DC(&rot, &m);
    m.t[0] = D_801F3388_h00DC[who].x - 0x140;
    m.t[1] = D_801F3388_h00DC[who].y - 0x78;
    m.t[2] = 0x80;
    sc.vx = 0x2000;
    sc.vy = 0x1000;
    sc.vz = 0x1000;
    ScaleMatrix_h00DC(&m, &sc);
    SetRotMatrix_h00DC(&m);
    SetTransMatrix_h00DC(&m);
    ((Tag_h00DC *)(D_801F3388_h00DC[who].mode[D_800E3A44_h00DC]))->addr = ((Tag_h00DC *)ot)->addr;
    ((Tag_h00DC *)ot)->addr = (u32)(D_801F3388_h00DC[who].mode[D_800E3A44_h00DC]);
    for (i = 0; i < 10; i++) {
        RotTransPers4_h00DC(&D_801F3388_h00DC[who].v[i][0], &D_801F3388_h00DC[who].v[i][1], &D_801F3388_h00DC[who].v[i][2], &D_801F3388_h00DC[who].v[i][3],
                        &D_801F3388_h00DC[who].quad[D_800E3A44_h00DC][i][8], &D_801F3388_h00DC[who].quad[D_800E3A44_h00DC][i][16],
                        &D_801F3388_h00DC[who].quad[D_800E3A44_h00DC][i][24], &D_801F3388_h00DC[who].quad[D_800E3A44_h00DC][i][32], &p, &flag);
        ((Tag_h00DC *)(D_801F3388_h00DC[who].quad[D_800E3A44_h00DC][i]))->addr = ((Tag_h00DC *)ot)->addr;
        ((Tag_h00DC *)ot)->addr = (u32)(D_801F3388_h00DC[who].quad[D_800E3A44_h00DC][i]);
        ((Tag_h00DC *)(D_801F3388_h00DC[who].dr[D_800E3A44_h00DC][i]))->addr = ((Tag_h00DC *)ot)->addr;
        ((Tag_h00DC *)ot)->addr = (u32)(D_801F3388_h00DC[who].dr[D_800E3A44_h00DC][i]);
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h03B0;
typedef struct { s32 vx, vy, vz, pad; } VV_h03B0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h03B0;
typedef struct { u8 r, g, b, cd; } Co_h03B0;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h03B0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h03B0;
typedef struct { s16 x, y, w, h; } Rc_h03B0;
typedef struct { SV_h03B0 v[10][4]; u32 dr[2][10][3]; Ft4_h03B0 quad[2][10]; Rc_h03B0 tw[2][10]; u32 mode[2][3]; Rc_h03B0 last[2]; s32 x, y, w, h; } Win_h03B0;
extern Win_h03B0 D_801F3388_h03B0[] asm("D_801F3388");
extern s16 D_800E1DC4_h03B0[] asm("D_800E1DC4");
u16 GetClut_h03B0(s32, s32) asm("GetClut");
u16 GetTPage_h03B0(s32, s32, s32, s32) asm("GetTPage");
void func_80011574_h03B0() asm("func_80011574");
void func_800D49D0_h03B0() asm("func_800D49D0");
void SetTexWindow_h03B0() asm("SetTexWindow");
/* Build the ten pieces (corners, edges, middle, fill) of a party window of the given size. */
void func_801F03B0(s32 who, s32 x, s32 y, s32 w, s32 h) {
    s32 q, q2;
    s32 i, px, py, du, dv, dw, dh;

    D_801F3388_h03B0[who].x = x;
    D_801F3388_h03B0[who].y = y;
    D_801F3388_h03B0[who].w = w;
    D_801F3388_h03B0[who].h = h;
    for (i = 0; i < 10; i++) {
        (D_801F3388_h03B0[who].tw[0] + i)->x = D_800E1DC4_h03B0[i * 7];
        (D_801F3388_h03B0[who].tw[0] + i)->y = D_800E1DC4_h03B0[i * 7 + 1];
        (D_801F3388_h03B0[who].tw[0] + i)->w = D_800E1DC4_h03B0[i * 7 + 2];
        (D_801F3388_h03B0[who].tw[0] + i)->h = D_800E1DC4_h03B0[i * 7 + 3];
        func_80011574_h03B0((D_801F3388_h03B0[who].quad[0] + i));
        du = 0;
        dh = 0;
        dw = 0;
        (D_801F3388_h03B0[who].quad[0] + i)->r0 = 0x80;
        (D_801F3388_h03B0[who].quad[0] + i)->g0 = 0x80;
        (D_801F3388_h03B0[who].quad[0] + i)->b0 = 0x80;
        D_801F3388_h03B0[who].quad[0][i].clut = GetClut_h03B0(0x280, 0x7F);
        D_801F3388_h03B0[who].quad[0][i].tpage = GetTPage_h03B0(1, 1, 0x380, 0);
        px = 0;
        py = -4;
        dv = 0;
        switch (D_800E1DC4_h03B0[i * 7 + 6]) {
        case 0:
            (D_801F3388_h03B0[who].tw[0] + i)->x = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->y = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->w = 0xFF;
            (D_801F3388_h03B0[who].tw[0] + i)->h = 0xFF;
            break;
        case 1:
            du--;
            px = w;
            (D_801F3388_h03B0[who].tw[0] + i)->x = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->y = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->w = 0xFF;
            (D_801F3388_h03B0[who].tw[0] + i)->h = 0xFF;
            break;
        case 2:
            py = h + 4;
            (D_801F3388_h03B0[who].tw[0] + i)->x = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->y = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->w = 0xFF;
            (D_801F3388_h03B0[who].tw[0] + i)->h = 0xFF;
            break;
        case 3:
            du--;
            px = w;
            py = h + 4;
            (D_801F3388_h03B0[who].tw[0] + i)->x = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->y = 0;
            (D_801F3388_h03B0[who].tw[0] + i)->w = 0xFF;
            (D_801F3388_h03B0[who].tw[0] + i)->h = 0xFF;
            break;
        case 4:
            px += 0x10;
            dw = w - D_800E1DC4_h03B0[i * 7 + 2] - 0x20;
            break;
        case 5:
            px += 0x10;
            py = h + 4;
            dw = w - D_800E1DC4_h03B0[i * 7 + 2] - 0x20;
            break;
        case 6:
            py += 0x10;
            dh = h - D_800E1DC4_h03B0[i * 7 + 3] - 0x18;
            break;
        case 7:
            py += 0x10;
            du--;
            px = w;
            dh = h - D_800E1DC4_h03B0[i * 7 + 3] - 0x18;
            break;
        case 8:
            px -= 4;
            py -= 4;
            dw = (w + 8) / 2 - D_800E1DC4_h03B0[i * 7 + 2];
            dh = h - D_800E1DC4_h03B0[i * 7 + 3] + 0x10;
            break;
        case 9:
            py -= 4;
            px = (w + 8) / 2 - 4;
            du = (w + 8) / 2;
            dw = du - D_800E1DC4_h03B0[i * 7 + 2];
            dh = h - D_800E1DC4_h03B0[i * 7 + 3] + 0x10;
            break;
        default:
            px = 0;
            py = 0;
            break;
        }
        func_800D49D0_h03B0(D_801F3388_h03B0[who].v[i], px + (D_800E1DC4_h03B0[i * 7] - D_800E1DC4_h03B0[i * 7 + 4]) - w / 2, py + (D_800E1DC4_h03B0[i * 7 + 1] - D_800E1DC4_h03B0[i * 7 + 5]) - h / 2, D_800E1DC4_h03B0[i * 7 + 2] + dw, D_800E1DC4_h03B0[i * 7 + 3] + dh);
        (D_801F3388_h03B0[who].quad[0] + i)->u0 = D_800E1DC4_h03B0[i * 7] + du;
        (D_801F3388_h03B0[who].quad[0] + i)->v0 = D_800E1DC4_h03B0[i * 7 + 1] + dv;
        (D_801F3388_h03B0[who].quad[0] + i)->u1 = D_800E1DC4_h03B0[i * 7] + D_800E1DC4_h03B0[i * 7 + 2] + dw + du;
        (D_801F3388_h03B0[who].quad[0] + i)->v1 = D_800E1DC4_h03B0[i * 7 + 1] + dv;
        (D_801F3388_h03B0[who].quad[0] + i)->u2 = D_800E1DC4_h03B0[i * 7] + du;
        (D_801F3388_h03B0[who].quad[0] + i)->v2 = D_800E1DC4_h03B0[i * 7 + 1] + D_800E1DC4_h03B0[i * 7 + 3] + dh + dv;
        (D_801F3388_h03B0[who].quad[0] + i)->u3 = D_800E1DC4_h03B0[i * 7] + D_800E1DC4_h03B0[i * 7 + 2] + dw + du;
        (D_801F3388_h03B0[who].quad[0] + i)->v3 = D_800E1DC4_h03B0[i * 7 + 1] + D_800E1DC4_h03B0[i * 7 + 3] + dh + dv;
        *(D_801F3388_h03B0[who].tw[1] + i) = *(D_801F3388_h03B0[who].tw[0] + i);
        *(D_801F3388_h03B0[who].quad[1] + i) = *(D_801F3388_h03B0[who].quad[0] + i);
        q = (D_801F3388_h03B0[who].quad[1] + i)->u3;
        q2 = q; /* q is unused; the original was compiled with a dead reference here */
        q = q2;
        SetTexWindow_h03B0(D_801F3388_h03B0[who].dr[0][i], (D_801F3388_h03B0[who].tw[0] + i));
        SetTexWindow_h03B0(D_801F3388_h03B0[who].dr[1][i], (D_801F3388_h03B0[who].tw[1] + i));
    }
    (D_801F3388_h03B0[who].last + 0)->x = 0;
    (D_801F3388_h03B0[who].last + 0)->y = 0;
    (D_801F3388_h03B0[who].last + 0)->w = 0xFF;
    (D_801F3388_h03B0[who].last + 0)->h = 0xFF;
    (D_801F3388_h03B0[who].last + 1)->x = 0;
    (D_801F3388_h03B0[who].last + 1)->y = 0;
    (D_801F3388_h03B0[who].last + 1)->w = 0xFF;
    (D_801F3388_h03B0[who].last + 1)->h = 0xFF;
    SetTexWindow_h03B0(D_801F3388_h03B0[who].mode[0], (D_801F3388_h03B0[who].last + 0));
    SetTexWindow_h03B0(D_801F3388_h03B0[who].mode[1], (D_801F3388_h03B0[who].last + 1));
}

INCLUDE_ASM("asm/ov_party2/nonmatchings/party2_801EE000", func_801F0A84);
