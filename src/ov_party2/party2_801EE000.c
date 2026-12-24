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

typedef struct { s16 x, y, w, h; } Rc_hE460;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Eq_hE460;
typedef struct { u8 b[22]; } Gl_hE460;
extern Eq_hE460 D_8006EBC8_hE460[] asm("D_8006EBC8");
extern u8 *func_800CF764_hE460(s32, s32) asm("func_800CF764");
extern s32 D_801F51BC_hE460[] asm("D_801F5008");
extern u8 D_80072580_hE460[] asm("D_80072580");
extern Gl_hE460 *D_8007E6D0_hE460 asm("D_8007E6D0");
extern u8 D_801F4DDC_hE460[][0x60] asm("D_801F4C28");
extern void func_800D65C4_hE460(void *, void *, s32) asm("func_800D65C4");
extern void LoadImage_hE460(Rc_hE460 *, void *) asm("LoadImage");
void func_801EE460(s32 a) {
    Rc_hE460 r;
    s32 i;
    s32 j;
    u8 *s;

    i = 0;
    if (a < 0x2C) {
        if (D_8006EBC8_hE460[a].b2D == 0x31) {
            s = func_800CF764_hE460(1, 0x31);
        } else {
            s = func_800CF764_hE460(1, a);
        }
        for (i = 0; i < 6; i++) {
            Gl_hE460 *g;
            s32 t;
            if (*s < 0x20) {
                break;
            }
            D_801F51BC_hE460[i] = D_80072580_hE460[*s - 0x20];
            t = *s++ - 0x20;
            g = &D_8007E6D0_hE460[t];
            for (j = 0; j < 0x60; j++) {
                D_801F4DDC_hE460[i][j] = 0;
            }
            func_800D65C4_hE460(D_801F4DDC_hE460[i], g, 0);
            r.x = i * 3 + 0x3C0;
            r.y = 0xF3;
            r.w = 4;
            r.h = 12;
            LoadImage_hE460(&r, D_801F4DDC_hE460[i]);
        }
    }
    for (; i < 6; i++) {
        D_801F51BC_hE460[i] = 0;
        for (j = 0; j < 0x60; j++) {
            D_801F4DDC_hE460[i][j] = 0;
        }
        r.x = i * 3 + 0x3C0;
        r.y = 0xF3;
        r.w = 4;
        r.h = 12;
        LoadImage_hE460(&r, D_801F4DDC_hE460[i]);
    }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hE694;
typedef struct { s16 x, y, w, h; } Rc_hE694;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sp_hE694;
typedef struct { u32 mode[3]; Sp_hE694 s; Rc_hE694 r; u8 pad[0x1C]; } Bg_hE694;
extern Sp_hE694 D_801F2B28_hE694[2][7] asm("D_801F2B28");
extern Ft4_hE694 D_801F2C48_hE694[2][18] asm("D_801F2C48");
extern s16 D_801F2080_hE694[] asm("D_801F2080");
extern s16 D_801F211C_hE694[] asm("D_801F211C");
extern Bg_hE694 D_801F4EC8_hE694[2] asm("D_801F4ED4-12");
extern Sp_hE694 D_801F4ED4_hE694 asm("D_801F4ED4");
void func_80011614_hE694() asm("func_80011614");
void func_80011574_hE694() asm("func_80011574");
void SetDrawMode_hE694() asm("SetDrawMode");
u16 GetClut_hE694(s32, s32) asm("GetClut");
u16 GetTPage_hE694(s32, s32, s32, s32) asm("GetTPage");
/* Build the double-buffered sprites and quads of the party screen from their layout tables. */
void func_801EE694(void) {
    s32 i, n;
    Sp_hE694 *s;
    Bg_hE694 *w;
    Rc_hE694 *r, *r2;

    for (i = 0; i < 7; i++) {
        Sp_hE694 *p = &D_801F2B28_hE694[0][i];
        Sp_hE694 *q = &D_801F2B28_hE694[1][i];

        func_80011614_hE694(p);
        p->x0 = D_801F2080_hE694[i * 11];
        p->y0 = D_801F2080_hE694[i * 11 + 1];
        p->w = D_801F2080_hE694[i * 11 + 2];
        p->h = D_801F2080_hE694[i * 11 + 3];
        p->u0 = D_801F2080_hE694[i * 11 + 4];
        p->v0 = D_801F2080_hE694[i * 11 + 5];
        p->r0 = D_801F2080_hE694[i * 11 + 10];
        p->g0 = D_801F2080_hE694[i * 11 + 10];
        p->b0 = D_801F2080_hE694[i * 11 + 10];
        p->clut = GetClut_hE694(D_801F2080_hE694[i * 11 + 8], D_801F2080_hE694[i * 11 + 9]);
        *q = *p;
    }
    for (i = 0; i < 18; i++) {
        Ft4_hE694 *p = &D_801F2C48_hE694[0][i];
        Ft4_hE694 *q = &D_801F2C48_hE694[1][i];

        func_80011574_hE694(p);
        p->x0 = D_801F211C_hE694[0];
        p->y0 = D_801F211C_hE694[1];
        p->x1 = D_801F211C_hE694[0] + D_801F211C_hE694[2];
        p->y1 = D_801F211C_hE694[1];
        p->x2 = D_801F211C_hE694[0];
        p->y2 = D_801F211C_hE694[1] + D_801F211C_hE694[3];
        p->x3 = D_801F211C_hE694[0] + D_801F211C_hE694[2];
        p->y3 = D_801F211C_hE694[1] + D_801F211C_hE694[3];
        p->u0 = D_801F211C_hE694[4];
        p->v0 = D_801F211C_hE694[5];
        p->u1 = D_801F211C_hE694[4] + D_801F211C_hE694[6];
        p->v1 = D_801F211C_hE694[5];
        p->u2 = D_801F211C_hE694[4];
        p->v2 = D_801F211C_hE694[5] + D_801F211C_hE694[7];
        p->u3 = D_801F211C_hE694[4] + D_801F211C_hE694[6];
        p->v3 = D_801F211C_hE694[5] + D_801F211C_hE694[7];
        p->r0 = D_801F211C_hE694[10];
        p->g0 = D_801F211C_hE694[10];
        p->b0 = D_801F211C_hE694[10];
        p->clut = GetClut_hE694(D_801F211C_hE694[8], D_801F211C_hE694[9]);
        p->tpage = GetTPage_hE694(0, 0, 0x3C0, 0);
        *q = *p;
    }
    s = &D_801F4EC8_hE694[0].s;
    func_80011614_hE694(s);
    /* FAKE: w is the first entry, the start of the struct that holds s, written as -(12 - s) so that gcc does not fold later addresses into s */
    n = 12 - (s32)s;
    w = (Bg_hE694 *)-n;
    s->r0 = 0x80;
    s->g0 = 0x80;
    s->b0 = 0x80;
    w->s.v0 = 0;
    w->s.u0 = 0;
    w->s.x0 = 0;
    w->s.y0 = 0;
    w->s.w = 0x280;
    w->s.h = 0xDC;
    w->s.clut = GetClut_hE694(0x280, 0xFF);
    w[1].s = D_801F4EC8_hE694[0].s;
    r = (Rc_hE694 *)(s + 1); /* &w->r */
    w->r.x = 0;
    r->y = 0;
    r->w = 0x40;
    r->h = 0x20;
    SetDrawMode_hE694(w->mode, 0, 0, GetTPage_hE694(0, 0, 0x280, 0), r);
    r2 = (Rc_hE694 *)((u8 *)s + 88); /* &w[1].r */
    w[1].r.x = 0;
    r2->y = 0;
    r2->w = 0x40;
    r2->h = 0x20;
    /* w[1].mode */
    SetDrawMode_hE694((u8 *)s + 56, 0, 0, GetTPage_hE694(0, 0, 0x280, 0), r2);
}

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

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h0A84;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, w, h; } Ti_h0A84;
typedef struct { u32 tag; u8 r0, g0, b0, code; u8 p[12]; } Sp_h0A84;
typedef struct { u32 a[3]; } P3_h0A84;
typedef struct { P3_h0A84 a; u32 b[14]; } Pd_h0A84;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_h0A84;
typedef struct { s16 x, y, w, h; } Rc_h0A84;
typedef struct { u8 draw[0x5C]; u8 disp[0x4034]; } Db_h0A84;
typedef struct { u8 b0, b1; u8 p[0x14]; s16 h16; u8 b18, b19, b1A, b1B, b1C, b1D; u8 q[0x9A]; s16 hB8; u8 t[0x12]; } Pc_h0A84;
typedef struct { void *p; s32 w4; s16 x, y, w, h; } Im_h0A84;
typedef struct { u8 b[0x8800]; } Big_h0A84;
typedef struct { s32 w[0x2200]; } Bw_h0A84;
#define ADDT_h0A84(o, p) { ((Tg_h0A84 *)(p))->addr = ((Tg_h0A84 *)(o))->addr; ((Tg_h0A84 *)(o))->addr = (u32)(p); }
#define RGB_h0A84(p, R, G, B) { (p)->r0 = R; (p)->g0 = G; (p)->b0 = B; }
#define XYWH_h0A84(p, X, Y, W, H) { (p)->x0 = X; (p)->y0 = Y; (p)->x1 = X + W; (p)->y1 = Y; (p)->x2 = X; (p)->y2 = Y + H; (p)->x3 = X + W; (p)->y3 = Y + H; }
#define UVWH_h0A84(p, U, V, W, H) { (p)->u0 = U; (p)->v0 = V; (p)->u1 = U + W; (p)->v1 = V; (p)->u2 = U; (p)->v2 = V + H; (p)->u3 = U + W; (p)->v3 = V + H; }
#define RECT_h0A84(r, X, Y, W, H) { (r)->x = X; (r)->y = Y; (r)->w = W; (r)->h = H; }
#define SetSpad_h0A84(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad_h0A84() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
extern s32 D_800724F0_h0A84[] asm("D_800724F0");
extern s16 D_800E3C6C_h0A84 asm("D_800E3C6C");
extern s32 D_8007E6C0_h0A84[] asm("D_8007E6C0");
extern u8 D_800E4120_h0A84 asm("D_800E4120");
extern Db_h0A84 D_8007EE88_h0A84[] asm("D_8007EE88");
extern P3_h0A84 D_801F4F88_h0A84[] asm("D_801F4F88");
extern Rc_h0A84 D_801F4FC8_h0A84[] asm("D_801F4FC8");
extern P3_h0A84 D_801F4FA8_h0A84[] asm("D_801F4FA8");
extern Rc_h0A84 D_801F4FD8_h0A84[] asm("D_801F4FD8");
extern Ti_h0A84 D_801F3348_h0A84[] asm("D_801F3348");
extern P3_h0A84 D_801F3368_h0A84[] asm("D_801F3368");
extern u8 *D_80086FB4_h0A84 asm("D_80086FB4");
extern s32 D_800E3A44_h0A84 asm("D_800E3A44");
extern s32 D_801F2078_h0A84 asm("D_801F2078");
extern s32 D_801F4FEC_h0A84 asm("D_801F4FEC");
extern s32 D_801F4FF0_h0A84 asm("D_801F4FF0");
extern s32 D_801F4FF4_h0A84 asm("D_801F4FF4");
extern s32 D_801F207C_h0A84 asm("D_801F207C");
extern s32 D_801F4FE8_h0A84 asm("D_801F4FE8");
extern s32 D_801F4F50_h0A84 asm("D_801F4F50");
extern s32 D_8006B3E8_h0A84 asm("D_8006B3E8");
extern Sp_h0A84 D_801F2B28_h0A84[2][7] asm("D_801F2B28");
typedef union { Pc_h0A84 c[44]; struct { u8 p[0x2DE7]; u8 b2DE7; } s; } Sv_h0A84;
extern Sv_h0A84 D_8006EBC8_h0A84 asm("D_8006EBC8");
extern u8 D_801F2160_h0A84[] asm("D_801F2160");
extern Ft4_h0A84 D_801F2C48_h0A84[2][3][6] asm("D_801F2C48");
extern s32 D_801F5008_h0A84[] asm("D_801F5008");
extern Pd_h0A84 D_801F4EC8_h0A84[] asm("D_801F4ED4-12");
extern void *D_801F2398_h0A84[] asm("D_801F2398");
extern void *D_801F23A0_h0A84[] asm("D_801F23A0");
extern Im_h0A84 D_800E5598_h0A84[] asm("D_800E5598");
extern s32 D_800E647C_h0A84 asm("D_800E647C");
extern void *D_8007E6D8_h0A84[] asm("D_8007E6D8");
extern void *D_8007E778_h0A84[] asm("D_8007E778");
extern u8 D_800E5464_h0A84 asm("D_800E5464");
extern s32 D_800E6490_h0A84 asm("D_800E6490");
extern s32 D_8007E6E8_h0A84 asm("D_8007E6E8");
extern void DrawSync_h0A84(s32) asm("DrawSync");
extern void func_8003CCB0_h0A84(void) asm("func_8003CCB0");
extern void func_800C0658_h0A84(s32) asm("func_800C0658");
extern void func_800C08F4_h0A84(s32) asm("func_800C08F4");
extern void *func_8003D8F4_h0A84(s32, s32, s32) asm("func_8003D8F4");
extern void func_800D6C58_h0A84(s32, s32, s32, s32, void *) asm("func_800D6C58");
extern void func_801EED54_h0A84(void) asm("func_801EED54");
extern void SetDefDrawEnv_h0A84(void *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_h0A84(void *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_800A5150_h0A84(void) asm("func_800A5150");
extern void SetDrawArea_h0A84(void *, void *) asm("SetDrawArea");
extern void func_801F03B0_h0A84(s32, s32, s32, s32, s32) asm("func_801F03B0");
extern void func_80011694_h0A84(void *) asm("func_80011694");
extern void func_80011474_h0A84(void *, s32) asm("func_80011474");
extern u16 GetTPage_h0A84(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMode_h0A84(void *, s32, s32, s32, void *) asm("SetDrawMode");
extern void func_801EE694_h0A84(void) asm("func_801EE694");
extern void func_800A748C_h0A84(void) asm("func_800A748C");
extern void ClearOTagR_h0A84(void *, s32) asm("ClearOTagR");
extern void func_8002B6C0_h0A84(void) asm("func_8002B6C0");
extern void func_800A71F0_h0A84(void) asm("func_800A71F0");
extern void func_801F00DC_h0A84(void *, s32) asm("func_801F00DC");
extern void func_801EE0F4_h0A84(s32, s32, s32, s32, void *) asm("func_801EE0F4");
extern void func_801EF3A8_h0A84(void *) asm("func_801EF3A8");
extern void func_800D6900_h0A84(void) asm("func_800D6900");
extern void PutDrawEnv_h0A84(void *) asm("PutDrawEnv");
extern void PutDispEnv_h0A84(void *) asm("PutDispEnv");
extern void SetDispMask_h0A84(s32) asm("SetDispMask");
extern void DrawOTag_h0A84(void *) asm("DrawOTag");
extern void func_8003D504_h0A84(void *) asm("func_8003D504");
extern void func_800D6C94_h0A84(s32, s32, s32, s32, void *) asm("func_800D6C94");
extern void func_8004582C_h0A84(s32) asm("func_8004582C");
extern void func_800BF798_h0A84(s32, s32) asm("func_800BF798");
extern void func_80044EE0_h0A84(s32) asm("func_80044EE0");
extern void func_800A54D4_h0A84(void *, s32, s32, s32, s32) asm("func_800A54D4");
extern void func_800C08AC_h0A84(s32) asm("func_800C08AC");
extern void func_800BFC20_h0A84(s32) asm("func_800BFC20");
extern void func_800B6C28_h0A84(void) asm("func_800B6C28");
extern void func_800A550C_h0A84(s32) asm("func_800A550C");
extern void func_800D6BD4_h0A84(s32, s32, s32, s32) asm("func_800D6BD4");
extern s32 func_800A5578_h0A84(void) asm("func_800A5578");
extern void func_800AB060_h0A84(void) asm("func_800AB060");
extern void func_8003CB78_h0A84(s32, s32) asm("func_8003CB78");
extern void func_80026784_h0A84(s32, s32) asm("func_80026784");
extern void func_800267A4_h0A84(s32) asm("func_800267A4");
extern void func_800A74F0_h0A84(void) asm("func_800A74F0");
extern void func_800A5188_h0A84(void) asm("func_800A5188");
extern void func_800AD420_h0A84(s32) asm("func_800AD420");
extern void func_800AD3C0_h0A84(s32) asm("func_800AD3C0");
extern s32 func_8001C09C_h0A84(s32) asm("func_8001C09C");
extern void func_800CF120_h0A84(s32, s32) asm("func_800CF120");
extern void func_800CEFC4_h0A84(s32, s32, void *, s32, s32, s32) asm("func_800CEFC4");
/* Party screen with a fixed leader: set up, main loop, then load the chosen members and fade out. */
void func_801F0A84(void) {
    Rc_h0A84 unused; /* FAKE: unused stack slot */
    s32 tmp[3];
    s32 save[3];
    s32 i, j;
    void *hp;
    s32 st, sv, n, br, bits, x, x2;

    for (i = 0; i < 3; i++) {
        save[i] = D_800724F0_h0A84[i];
    }
    sv = D_800E3C6C_h0A84;
    DrawSync_h0A84(0);
    func_8003CCB0_h0A84();
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_h0A84[i] != 0xFF) {
            func_800C0658_h0A84(i);
            func_800C08F4_h0A84(i);
        }
    }
    hp = func_8003D8F4_h0A84(0x10000, 0, 2);
    func_800D6C58_h0A84(0x380, 0, 0x80, 0x100, hp);
    func_801EED54_h0A84();
    D_800E4120_h0A84 = 1;
    SetDefDrawEnv_h0A84(D_8007EE88_h0A84[0].draw, 0, 0, 0x280, 0xE0);
    SetDefDrawEnv_h0A84(D_8007EE88_h0A84[1].draw, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv_h0A84(D_8007EE88_h0A84[0].disp, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv_h0A84(D_8007EE88_h0A84[1].disp, 0, 0, 0x280, 0xE0);
    func_800A5150_h0A84();
    RECT_h0A84(&D_801F4FC8_h0A84[0], 0x146, 0x1A, 0x114, 0xAC)
    RECT_h0A84(&D_801F4FC8_h0A84[1], 0x146, 0x11A, 0x114, 0xAC)
    SetDrawArea_h0A84(&D_801F4F88_h0A84[0], &D_801F4FC8_h0A84[0]);
    SetDrawArea_h0A84(&D_801F4F88_h0A84[1], &D_801F4FC8_h0A84[1]);
    RECT_h0A84(&D_801F4FD8_h0A84[0], 0, 0, 0x280, 0xE0)
    RECT_h0A84(&D_801F4FD8_h0A84[1], 0, 0, 0x280, 0x1E0)
    SetDrawArea_h0A84(&D_801F4FA8_h0A84[0], &D_801F4FD8_h0A84[0]);
    SetDrawArea_h0A84(&D_801F4FA8_h0A84[1], &D_801F4FD8_h0A84[1]);
    func_801F03B0_h0A84(0, 0x1D0, 0x70, 0x88, 0xAA);
    func_801F03B0_h0A84(1, 0xA0, 0x40, 0x66, 0x4A);
    func_801F03B0_h0A84(2, 0xA0, 0xB5, 0x66, 0x20);
    func_80011694_h0A84(&D_801F3348_h0A84[0]);
    RGB_h0A84(&D_801F3348_h0A84[0], 0xFF, 0xFF, 0xFF)
    D_801F3348_h0A84[0].x0 = D_801F3348_h0A84[0].y0 = 0;
    D_801F3348_h0A84[0].w = 0x280;
    D_801F3348_h0A84[0].h = 0xE0;
    func_80011474_h0A84(&D_801F3348_h0A84[0], 1);
    D_801F3348_h0A84[1] = D_801F3348_h0A84[0];
    SetDrawMode_h0A84(&D_801F3368_h0A84[0], 0, 0, GetTPage_h0A84(0, 2, 0, 0), 0);
    SetDrawMode_h0A84(&D_801F3368_h0A84[1], 0, 0, GetTPage_h0A84(0, 2, 0, 0), 0);
    func_801EE694_h0A84();
    br = 0x100;
    D_801F4FEC_h0A84 = 0;
    D_801F4FF0_h0A84 = 0;
    D_801F4FF4_h0A84 = 0;
    D_801F207C_h0A84 = 0;
    D_8006B3E8_h0A84 = 3;
    D_801F4FE8_h0A84 = 2;
    D_801F4F50_h0A84 = 1;
    st = 0;
    n = 0;
    if (func_8001C09C_h0A84(D_8006EBC8_h0A84.s.b2DE7) != 0) {
        D_8006EBC8_h0A84.s.b2DE7 = 0xFF;
    }
    if (D_8006EBC8_h0A84.s.b2DE7 != 0xFF) {
        D_801F2078_h0A84 = D_8006EBC8_h0A84.s.b2DE7;
    } else {
        D_801F2078_h0A84 = 0;
    }
    func_800CF120_h0A84(0x280, 0x7F);
    while (1) {
        func_800A748C_h0A84();
        ClearOTagR_h0A84(D_80086FB4_h0A84 + 0x4070, 8);
        func_8002B6C0_h0A84();
        func_800A71F0_h0A84();
        switch (st) {
        case 0:
            br -= 0x20;
            if (br == 0) {
                st = 1;
            }
            RGB_h0A84(&D_801F3348_h0A84[D_800E3A44_h0A84], br, br, br)
            ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F3348_h0A84[D_800E3A44_h0A84])
            ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F3368_h0A84[D_800E3A44_h0A84])
            break;
        case 2:
            if (br == 0) {
                st = 1;
            }
            break;
        }
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2B28_h0A84[D_800E3A44_h0A84][6 - D_801F4F50_h0A84])
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2B28_h0A84[D_800E3A44_h0A84][0])
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2B28_h0A84[D_800E3A44_h0A84][2])
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2B28_h0A84[D_800E3A44_h0A84][3])
        if (D_801F2078_h0A84 != 0xFF) {
            bits = D_8006EBC8_h0A84.c[D_801F2078_h0A84].b1 >> 2;
            for (i = 0; i < 6; i++) {
                if (bits & 1) {
                    break;
                }
                bits >>= 1;
            }
            RGB_h0A84(&D_801F2B28_h0A84[D_800E3A44_h0A84][4], D_801F2160_h0A84[i * 3], D_801F2160_h0A84[i * 3 + 1], D_801F2160_h0A84[i * 3 + 2])
            ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2B28_h0A84[D_800E3A44_h0A84][4])
            x = 0x42;
            for (i = 0; i < 6; i++) {
                XYWH_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][0][i], x, 0x1D, 0x16, 0xB)
                UVWH_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][0][i], i * 12, 0xF3, 0xB, 0xB)
                ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2C48_h0A84[D_800E3A44_h0A84][0][i])
                XYWH_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][1][i], x + 1, 0x1D, 0x16, 0xB)
                UVWH_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][1][i], i * 12, 0xF3, 0xB, 0xB)
                ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2C48_h0A84[D_800E3A44_h0A84][1][i])
                XYWH_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][2][i], x + 3, 0x1D, 0x16, 0xB)
                UVWH_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][2][i], i * 12, 0xF3, 0xB, 0xB)
                RGB_h0A84(&D_801F2C48_h0A84[D_800E3A44_h0A84][2][i], 0x40, 0x40, 0x40)
                ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F2C48_h0A84[D_800E3A44_h0A84][2][i])
                x2 = x + 2;
                x = x2 + D_801F5008_h0A84[i] * 2;
            }
        }
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4080, &D_801F4EC8_h0A84[D_800E3A44_h0A84].b)
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4080, &D_801F4EC8_h0A84[D_800E3A44_h0A84].a)
        func_801F00DC_h0A84(D_80086FB4_h0A84 + 0x4074, 0);
        func_801F00DC_h0A84(D_80086FB4_h0A84 + 0x4074, 1);
        func_801F00DC_h0A84(D_80086FB4_h0A84 + 0x4074, 2);
        if (D_801F2078_h0A84 == 0xFF) {
            func_801EE0F4_h0A84(0, 0, 114, 46, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 1, 186, 46, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 2, 130, 57, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 3, 230, 57, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 4, 130, 69, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 5, 230, 69, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 6, 130, 81, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(0, 7, 230, 81, D_80086FB4_h0A84 + 0x4070);
        } else {
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].hB8, 0, 114, 46, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].h16, 1, 186, 46, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].b18, 2, 130, 57, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].b1A, 3, 230, 57, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].b19, 4, 130, 69, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].b1B, 5, 230, 69, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].b1C, 6, 130, 81, D_80086FB4_h0A84 + 0x4070);
            func_801EE0F4_h0A84(D_8006EBC8_h0A84.c[D_801F2078_h0A84].b1D, 7, 230, 81, D_80086FB4_h0A84 + 0x4070);
        }
        func_801EF3A8_h0A84(D_80086FB4_h0A84 + 0x4070);
        func_800CEFC4_h0A84((n & 0x1F) + 0x84, 0xAD, D_80086FB4_h0A84 + 0x4070, D_800E3A44_h0A84, ~(n >> 3) & 3, 0);
        func_800D6900_h0A84();
        PutDrawEnv_h0A84(D_80086FB4_h0A84);
        n++;
        PutDispEnv_h0A84(D_80086FB4_h0A84 + 0x5C);
        SetDispMask_h0A84(1);
        if (D_801F4F50_h0A84 == -1) {
            break;
        }
        DrawOTag_h0A84(D_80086FB4_h0A84 + 0x408C);
    }
    func_800D6900_h0A84();
    func_8003D504_h0A84(D_801F2398_h0A84[0]);
    func_8003D504_h0A84(D_801F2398_h0A84[1]);
    func_8003D504_h0A84(D_801F23A0_h0A84[0]);
    func_8003D504_h0A84(D_801F23A0_h0A84[1]);

    func_800D6C94_h0A84(0x380, 0, 0x80, 0x100, hp);
    func_8003D504_h0A84(hp);
    func_8004582C_h0A84(5);
    for (i = 0, j = 0; i < 3; i++) {
        tmp[i] = 0xFF;
        if (D_8007E6C0_h0A84[i] != 0xFF) {
            tmp[j++] = D_8007E6C0_h0A84[i];
        }
    }
    for (i = 0; i < 3; i++) {
        D_8007E6C0_h0A84[i] = tmp[i];
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_h0A84[i] == 0xFF) {
            break;
        }
        func_800BF798_h0A84(D_8007E6C0_h0A84[i], i);
        func_80044EE0_h0A84(0);
        *(Bw_h0A84 *)D_800E5598_h0A84[D_800E647C_h0A84].p = *(Bw_h0A84 *)D_8007E6D8_h0A84[D_800E647C_h0A84];
        func_8003D504_h0A84(D_8007E6D8_h0A84[D_800E647C_h0A84]);
        func_800A54D4_h0A84(D_8007E778_h0A84[D_800E647C_h0A84], D_800E5598_h0A84[D_800E647C_h0A84].x, D_800E5598_h0A84[D_800E647C_h0A84].y, D_800E5598_h0A84[D_800E647C_h0A84].w, D_800E5598_h0A84[D_800E647C_h0A84].h);
        func_8003D504_h0A84(D_8007E778_h0A84[D_800E647C_h0A84]);
        func_800C08AC_h0A84(D_800E647C_h0A84);
        D_800E5464_h0A84 = 0;
        func_800BFC20_h0A84(D_800E6490_h0A84);
        func_800B6C28_h0A84();
    }
    br = 0;
    func_800A550C_h0A84(D_8007E6E8_h0A84);
    for (; br < 0x41; br++) {
        func_800A748C_h0A84();
        ClearOTagR_h0A84(D_80086FB4_h0A84 + 0x4070, 8);
        RGB_h0A84(&D_801F3348_h0A84[D_800E3A44_h0A84], 8, 8, 8)
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F3348_h0A84[D_800E3A44_h0A84])
        ADDT_h0A84(D_80086FB4_h0A84 + 0x4070, &D_801F3368_h0A84[D_800E3A44_h0A84])
        func_800D6900_h0A84();
        PutDrawEnv_h0A84(D_80086FB4_h0A84);
        PutDispEnv_h0A84(D_80086FB4_h0A84 + 0x5C);
        DrawOTag_h0A84(D_80086FB4_h0A84 + 0x408C);
    }
    func_800D6900_h0A84();

    SetDispMask_h0A84(0);
    func_800D6BD4_h0A84(0, 0, 0x280, 0xE0);
    func_800D6BD4_h0A84(0, 0x100, 0x280, 0xE0);
    D_8006B3E8_h0A84 = 0;
    D_800E4120_h0A84 = 0;
    while (func_800A5578_h0A84() == -1) {
    }
    SetSpad_h0A84(0x1F8003FC);
    func_800AB060_h0A84();
    ResetSpad_h0A84();
    func_8003CB78_h0A84(0x1C000, 0);
    func_80026784_h0A84(0xA0, 0x78);
    func_800267A4_h0A84(0x80);
    func_800A74F0_h0A84();
    func_800A5188_h0A84();
    D_800E3C6C_h0A84 = sv;
    func_800CF120_h0A84(0x100, 0xFD);
    func_800AD420_h0A84(0);
    func_800AD3C0_h0A84(0x20);
}
