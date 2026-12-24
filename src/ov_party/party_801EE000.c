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

typedef struct { s16 vx, vy, vz, pad; } SV_hE0F4;
typedef struct { s32 vx, vy, vz, pad; } VV_hE0F4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_hE0F4;
typedef struct { u8 r, g, b, cd; } Co_hE0F4;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_hE0F4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hE0F4;
extern Ft4_hE0F4 D_801F255C_hE0F4[][2][3] asm("D_801F255C");
extern s32 D_800E3A44_hE0F4 asm("D_800E3A44");
void func_800CF664_hE0F4() asm("func_800CF664");
void func_80011574_hE0F4() asm("func_80011574");
u16 GetClut_hE0F4(s32, s32) asm("GetClut");
u16 GetTPage_hE0F4(s32, s32, s32, s32) asm("GetTPage");
/* Draw a level (types 0-1: three large digits) or a small two-digit number, blanking leading zeros. */
void func_801EE0F4(s32 num, s32 type, s32 x, s32 y, u32 *ot) {
    u8 d[8];
    s32 i;
    Ft4_hE0F4 *p;

    func_800CF664_hE0F4(num, d);
    for (i = 0; i < 5; i++) {
        if (d[i] != 0) {
            break;
        }
        d[i] = 10;
    }
    if (type < 2) {
        for (i = 0; i < 3; i++) {
            p = &D_801F255C_hE0F4[type][D_800E3A44_hE0F4][i];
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
            p->clut = GetClut_hE0F4(0x3C0, 0xF2);
            p->tpage = GetTPage_hE0F4(0, 0, 0x3C0, 0);
            ((Tag_hE0F4 *)p)->addr = ((Tag_hE0F4 *)ot)->addr;
            ((Tag_hE0F4 *)ot)->addr = (u32)p;
        }
    } else {
        for (i = 0; i < 2; i++) {
            p = &D_801F255C_hE0F4[type][D_800E3A44_hE0F4][i];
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
            p->clut = GetClut_hE0F4(0x3C0, 0xF2);
            p->tpage = GetTPage_hE0F4(0, 0, 0x3C0, 0);
            ((Tag_hE0F4 *)p)->addr = ((Tag_hE0F4 *)ot)->addr;
            ((Tag_hE0F4 *)ot)->addr = (u32)p;
        }
    }
}

typedef struct { s16 x, y, w, h; } Rc_hE460;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Eq_hE460;
typedef struct { u8 b[22]; } Gl_hE460;
extern Eq_hE460 D_8006EBC8_hE460[] asm("D_8006EBC8");
extern u8 *func_800CF764_hE460(s32, s32) asm("func_800CF764");
extern s32 D_801F51BC_hE460[] asm("D_801F51BC");
extern u8 D_80072580_hE460[] asm("D_80072580");
extern Gl_hE460 *D_8007E6D0_hE460 asm("D_8007E6D0");
extern u8 D_801F4DDC_hE460[][0x60] asm("D_801F4DDC");
extern void func_800D65C4_hE460(void *, void *, s32) asm("func_800D65C4");
extern void LoadImage_hE460(Rc_hE460 *, void *) asm("LoadImage");
static __inline__ u8 *nm_hE460(s32 a) {
    if (D_8006EBC8_hE460[a].b2D == 0x31) {
        a = 0x31;
    }
    return func_800CF764_hE460(1, a);
}
static __inline__ u8 *nm2_hE460(s32 a) {
    if (D_8006EBC8_hE460[a].b2D == 0x31) {
        return func_800CF764_hE460(1, 0x31);
    }
    return func_800CF764_hE460(1, a);
}
static __inline__ s32 fx_hE460(s32 a) {
    if (D_8006EBC8_hE460[a].b2D == 0x31) {
        return 0x31;
    }
    return a;
}
void func_801EE460(s32 a) {
    Rc_hE460 r;
    s32 i = 0;
    s32 j, b;
    u8 *s;

    if (a < 0x2C) {
if (D_8006EBC8_hE460[a].b2D == 0x31) {
i = 0;
s = func_800CF764_hE460(1, 0x31);
} else {
i = 0;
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
extern Sp_hE694 D_801F2CDC_hE694[2][7] asm("D_801F2CDC");
extern Ft4_hE694 D_801F2DFC_hE694[2][18] asm("D_801F2DFC");
extern s16 D_801F2234_hE694[] asm("D_801F2234");
extern s16 D_801F22D0_hE694[] asm("D_801F22D0");
extern Bg_hE694 D_801F507C_hE694[2] asm("D_801F5088-12");
extern Sp_hE694 D_801F5088_hE694 asm("D_801F5088");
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
        Sp_hE694 *p = &D_801F2CDC_hE694[0][i];
        Sp_hE694 *q = &D_801F2CDC_hE694[1][i];

        func_80011614_hE694(p);
        p->x0 = D_801F2234_hE694[i * 11];
        p->y0 = D_801F2234_hE694[i * 11 + 1];
        p->w = D_801F2234_hE694[i * 11 + 2];
        p->h = D_801F2234_hE694[i * 11 + 3];
        p->u0 = D_801F2234_hE694[i * 11 + 4];
        p->v0 = D_801F2234_hE694[i * 11 + 5];
        p->r0 = D_801F2234_hE694[i * 11 + 10];
        p->g0 = D_801F2234_hE694[i * 11 + 10];
        p->b0 = D_801F2234_hE694[i * 11 + 10];
        p->clut = GetClut_hE694(D_801F2234_hE694[i * 11 + 8], D_801F2234_hE694[i * 11 + 9]);
        *q = *p;
    }
    for (i = 0; i < 18; i++) {
        Ft4_hE694 *p = &D_801F2DFC_hE694[0][i];
        Ft4_hE694 *q = &D_801F2DFC_hE694[1][i];

        func_80011574_hE694(p);
        p->x0 = D_801F22D0_hE694[0];
        p->y0 = D_801F22D0_hE694[1];
        p->x1 = D_801F22D0_hE694[0] + D_801F22D0_hE694[2];
        p->y1 = D_801F22D0_hE694[1];
        p->x2 = D_801F22D0_hE694[0];
        p->y2 = D_801F22D0_hE694[1] + D_801F22D0_hE694[3];
        p->x3 = D_801F22D0_hE694[0] + D_801F22D0_hE694[2];
        p->y3 = D_801F22D0_hE694[1] + D_801F22D0_hE694[3];
        p->u0 = D_801F22D0_hE694[4];
        p->v0 = D_801F22D0_hE694[5];
        p->u1 = D_801F22D0_hE694[4] + D_801F22D0_hE694[6];
        p->v1 = D_801F22D0_hE694[5];
        p->u2 = D_801F22D0_hE694[4];
        p->v2 = D_801F22D0_hE694[5] + D_801F22D0_hE694[7];
        p->u3 = D_801F22D0_hE694[4] + D_801F22D0_hE694[6];
        p->v3 = D_801F22D0_hE694[5] + D_801F22D0_hE694[7];
        p->r0 = D_801F22D0_hE694[10];
        p->g0 = D_801F22D0_hE694[10];
        p->b0 = D_801F22D0_hE694[10];
        p->clut = GetClut_hE694(D_801F22D0_hE694[8], D_801F22D0_hE694[9]);
        p->tpage = GetTPage_hE694(0, 0, 0x3C0, 0);
        *q = *p;
    }
    s = &D_801F507C_hE694[0].s;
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
    w[1].s = D_801F507C_hE694[0].s;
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

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } LF3_hEB1C;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_hEB1C;
extern LF3_hEB1C D_801F339C_hEB1C[][2][2] asm("D_801F339C");
extern s32 D_800E3A44_hEB1C asm("D_800E3A44");
void SetLineF3_hEB1C(LF3_hEB1C *) asm("SetLineF3");
void func_801EEB1C(s32 a0, u32 *ot, s32 x, s32 y) {
    s32 x0 = x - 3;
    s32 y0 = y - 2;

    SetLineF3_hEB1C(D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C);
    SetLineF3_hEB1C(D_801F339C_hEB1C[a0][1] + D_800E3A44_hEB1C);
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->r0 = 0x40;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->g0 = 0x40;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->b0 = 0x40;
    (D_801F339C_hEB1C[a0][1] + D_800E3A44_hEB1C)->r0 = 0xFF;
    (D_801F339C_hEB1C[a0][1] + D_800E3A44_hEB1C)->g0 = 0xFF;
    (D_801F339C_hEB1C[a0][1] + D_800E3A44_hEB1C)->b0 = 0xFF;
    D_801F339C_hEB1C[a0][0][D_800E3A44_hEB1C].x0 = x + 0x41;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->y0 = y0;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->x1 = x + 0x41;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->y1 = y + 0x20;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->x2 = x0;
    (D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C)->y2 = y + 0x20;
    D_801F339C_hEB1C[a0][1][D_800E3A44_hEB1C].x0 = x + 0x41;
    D_801F339C_hEB1C[a0][1][D_800E3A44_hEB1C].y0 = y0;
    D_801F339C_hEB1C[a0][1][D_800E3A44_hEB1C].x1 = x0;
    D_801F339C_hEB1C[a0][1][D_800E3A44_hEB1C].y1 = y0;
    D_801F339C_hEB1C[a0][1][D_800E3A44_hEB1C].x2 = x0;
    D_801F339C_hEB1C[a0][1][D_800E3A44_hEB1C].y2 = y + 0x20;
    ((Tag_hEB1C *)(D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C))->addr = ((Tag_hEB1C *)ot)->addr;
    ((Tag_hEB1C *)ot)->addr = (u32)(D_801F339C_hEB1C[a0][0] + D_800E3A44_hEB1C);
    ((Tag_hEB1C *)(D_801F339C_hEB1C[a0][1] + D_800E3A44_hEB1C))->addr = ((Tag_hEB1C *)ot)->addr;
    ((Tag_hEB1C *)ot)->addr = (u32)(D_801F339C_hEB1C[a0][1] + D_800E3A44_hEB1C);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hED54_hED54;
typedef struct { s32 id; void *p; } Ld_hED54_hED54;
typedef struct { u8 pad[0x2D]; u8 icon; u8 pad2[0xCC - 0x2E]; } Ch_hED54_hED54;
typedef struct { Ch_hED54_hED54 ch[44]; u8 pad[0x2DD8 - 44 * 0xCC]; s32 have[2]; u8 pad2[0x379C - 0x2DE0]; s32 gone[2]; } Sv_hED54_hED54;
extern Sv_hED54_hED54 D_8006EBC8_hED54[] asm("D_8006EBC8");
extern u8 D_801F510C_hED54[] asm("D_801F510C");
extern u8 D_800E157C_hED54[][2] asm("D_800E157C");
extern void *D_801F249C_hED54[] asm("D_801F249C");
extern Ld_hED54_hED54 D_801F232C_hED54[] asm("D_801F232C");
extern Ft4_hED54_hED54 *D_801F254C_hED54[] asm("D_801F254C");
extern void *D_801F2554_hED54[] asm("D_801F2554");
extern s32 D_801F5138_hED54 asm("D_801F5138");
void func_800A4E0C_hED54() asm("func_800A4E0C");
void func_8004582C_hED54() asm("func_8004582C");
void func_8003D504_hED54() asm("func_8003D504");
void func_80046698_hED54() asm("func_80046698");
void func_80044EE0_hED54() asm("func_80044EE0");
void func_801EE078_hED54() asm("func_801EE078");
void DrawSync_hED54_hED54() asm("DrawSync");
void func_80011574_hED54() asm("func_80011574");
void func_800A54D4_hED54() asm("func_800A54D4");
void func_800D6900_hED54() asm("func_800D6900");
void SetDispMask_hED54_hED54() asm("SetDispMask");
void func_800D6BD4_hED54() asm("func_800D6BD4");
void func_800A4DE4_hED54() asm("func_800A4DE4");
s32 func_80044924_hED54(s32) asm("func_80044924");
void *func_8003D8F4_hED54(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044DD4_hED54(void) asm("func_80044DD4");
s32 func_800A4F44_hED54(void) asm("func_800A4F44");
u16 GetClut_hED54_hED54(s32, s32) asm("GetClut");
u16 GetTPage_hED54_hED54(s32, s32, s32, s32) asm("GetTPage");
/* Load the portraits of every recruited character plus the three screen images, and set up their quads. */
void func_801EED54(void) {
    u8 ids[0x2C];
    s32 i, n, j;
    void *a, *b, *c;

    func_800A4E0C_hED54();
    for (n = 0; n < 0x2C; n++) {
        ids[n] = 0xFF;
        D_801F510C_hED54[n] = 0xFF;
    }
    n = 0;
    for (i = 0; i < 0x2C; i++) {
        s32 m;

        if ((D_8006EBC8_hED54[0].have[i >> 5] & (m = 1 << (i & 0x1F))) && !(D_8006EBC8_hED54[0].gone[i >> 5] & m)) {
            D_801F510C_hED54[n] = i;
            ids[n] = D_8006EBC8_hED54[0].ch[i].icon;
            if (ids[n] == 0xFF) {
                ids[n] = 0;
            }
            n++;
        }
    }
    D_801F5138_hED54 = n;
    func_8004582C_hED54(5);
    func_8003D504_hED54(func_8003D8F4_hED54(func_80044924_hED54(0x736) * 44, 1, 2));
    for (i = 0; i < D_801F5138_hED54; i++) {
        D_801F232C_hED54[i].id = D_800E157C_hED54[ids[i]][0] + 0x736;
        D_801F232C_hED54[i].p = D_801F249C_hED54[i] = func_8003D8F4_hED54(func_80044924_hED54(D_800E157C_hED54[ids[i]][0] + 0x736), 1, 2);
    }
    D_801F232C_hED54[i].id = 0;
    D_801F232C_hED54[i].p = 0;
    func_80046698_hED54(D_801F232C_hED54, 0);
    while (func_80044DD4_hED54()) {
        func_800A4F44_hED54();
    }
    func_80044EE0_hED54(0);
    for (i = 0; i < D_801F5138_hED54; i++) {
        func_801EE078_hED54(D_801F249C_hED54[i], (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100, 0x280, i + 0x80);
        DrawSync_hED54_hED54(0);
        func_8003D504_hED54(D_801F249C_hED54[i]);
    }
    D_801F254C_hED54[0] = func_8003D8F4_hED54(0x6E0, 0, 2);
    D_801F254C_hED54[1] = func_8003D8F4_hED54(0x6E0, 0, 2);
    D_801F2554_hED54[0] = func_8003D8F4_hED54(0x78, 0, 2);
    D_801F2554_hED54[1] = func_8003D8F4_hED54(0x78, 0, 2);
    for (i = 0; i < D_801F5138_hED54; i++) {
        Ft4_hED54_hED54 *p = &D_801F254C_hED54[0][i];
        Ft4_hED54_hED54 *q = &D_801F254C_hED54[1][i];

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
        p->clut = GetClut_hED54_hED54(0x280, i + 0x80);
        p->tpage = GetTPage_hED54_hED54(1, 0, (i >> 2) * 32 + 0x280, (i & 3) * 64 + 0x100);
        *q = *p;
    }
    D_801F232C_hED54[0].id = 0x716;
    D_801F232C_hED54[0].p = a = func_8003D8F4_hED54(func_80044924_hED54(0x716), 1, 2);
    D_801F232C_hED54[1].id = 0x717;
    D_801F232C_hED54[1].p = b = func_8003D8F4_hED54(func_80044924_hED54(0x717), 1, 2);
    D_801F232C_hED54[2].id = 0x718;
    D_801F232C_hED54[2].p = c = func_8003D8F4_hED54(func_80044924_hED54(0x718), 1, 2);
    D_801F232C_hED54[3].id = 0;
    D_801F232C_hED54[3].p = 0;
    func_80046698_hED54(D_801F232C_hED54, 0);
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
    SetDispMask_hED54_hED54(0);
    func_800D6BD4_hED54(0, 0, 0x280, 0xE0);
    func_800D6BD4_hED54(0, 0x100, 0x280, 0xE0);
    func_800A4DE4_hED54();
}

extern s32 D_8007E6C0;
s32 func_801EF31C(unsigned int arg0)
{
  int new_var;
  s32 *var_v1;
  s32 var_a1;
  var_a1 = 0;
  new_var = 4;
  var_v1 = &D_8007E6C0;
  loop_1:
  var_a1 += (new_var = 1);
  if ((*var_v1) == arg0) {
    return -new_var;
  }
  if (arg0) {
    var_v1 += new_var;
  } else {
    var_v1 += new_var;
  }
  if (var_a1 >= 3) {
    return 0;
  }
  goto loop_1;
}

extern u8 D_801F510C;
extern s32 D_801F5138;
s32 func_801EF354(s32 arg0) {
    s32 i;

    for (i = 0; i < D_801F5138; i++) {
        if ((&D_801F510C)[i] == arg0) {
            return i;
        }
    }
    return 0;
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_hF3A4;
typedef struct { u32 a[3]; } P3_hF3A4;
typedef struct { u8 p[0x2DD8]; u32 have[2]; u8 p1[0x379C - 0x2DE0]; u32 gone[2]; } Gg_hF3A4;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_hF3A4;
#define ADDM_hF3A4(o, p) { *(u32 *)(p) = (*(u32 *)(p) & 0xFF000000) | (*(o) & 0xFFFFFF); *(o) = (*(o) & 0xFF000000) | ((u32)(p) & 0xFFFFFF); }
#define ADDT_hF3A4(o, p) { ((Tg_hF3A4 *)(p))->addr = ((Tg_hF3A4 *)(o))->addr; ((Tg_hF3A4 *)(o))->addr = (u32)(p); }
#define XYWH_hF3A4(p, X, Y, W, H) { (p)->x0 = X; (p)->y0 = Y; (p)->x1 = X + W; (p)->y1 = Y; (p)->x2 = X; (p)->y2 = Y + H; (p)->x3 = X + W; (p)->y3 = Y + H; }
#define RGB_hF3A4(p, R, G, B) { (p)->r0 = R; (p)->g0 = G; (p)->b0 = B; }
typedef struct { s16 x, y, w, h; } Rc_hF3A4;
extern u8 D_800E4120_hF3A4 asm("D_800E4120");
extern s32 D_801F5104_hF3A4 asm("D_801F5104");
extern s32 D_801F51AC_hF3A4 asm("D_801F51AC");
extern u16 D_800E5758_hF3A4 asm("D_800E5758");
extern void func_800CF5FC_hF3A4(s32) asm("func_800CF5FC");
extern s32 D_801F51A0_hF3A4 asm("D_801F51A0");
extern s32 D_801F51A4_hF3A4 asm("D_801F51A4");
extern s32 D_801F51A8_hF3A4 asm("D_801F51A8");
extern s32 D_801F51B0_hF3A4 asm("D_801F51B0");
extern s32 D_801F222C_hF3A4 asm("D_801F222C");
extern u8 D_801F510C_hF3A4[] asm("D_801F510C");
extern s32 func_801EF31C_hF3A4(s32) asm("func_801EF31C");
extern s32 func_801EF354_hF3A4(s32) asm("func_801EF354");
extern void func_801EE460_hF3A4(s32) asm("func_801EE460");
extern void func_801EEB1C_hF3A4(s32, u32 *, s32, s32) asm("func_801EEB1C");
extern s32 D_8007E6C0_hF3A4[] asm("D_8007E6C0");
extern s32 func_801EE000_hF3A4(s32) asm("func_801EE000");
extern s32 D_801F2230_hF3A4 asm("D_801F2230");
extern s32 D_800E3A44_hF3A4 asm("D_800E3A44");
extern P3_hF3A4 D_801F515C_hF3A4[] asm("D_801F515C");
extern P3_hF3A4 D_801F513C_hF3A4[] asm("D_801F513C");
extern Ft4_hF3A4 D_801F34AC_hF3A4[] asm("D_801F34AC");
extern Ft4_hF3A4 D_801F345C_hF3A4[] asm("D_801F345C");
extern Ft4_hF3A4 *D_801F254C_hF3A4[] asm("D_801F254C");
extern Ft4_hF3A4 *D_801F2554_hF3A4[] asm("D_801F2554");
extern s32 D_801F5138_hF3A4 asm("D_801F5138");
extern s32 D_801F519C_hF3A4 asm("D_801F519C");
extern s16 D_8006B230_hF3A4 asm("D_8006B230");
extern void func_800267A4_hF3A4(s32) asm("func_800267A4");
extern Gg_hF3A4 D_8006EBC8_hF3A4 asm("D_8006EBC8");
void func_801EF3A4(u32 *ot) {
    s32 i, n, k;
    Rc_hF3A4 r;

    if (D_800E4120_hF3A4 == 0) {
        return;
    }
    if (D_801F5104_hF3A4 == 0) {
        if (D_800E5758_hF3A4 & 0x8000) {
            func_800CF5FC_hF3A4(1);
            if (D_801F519C_hF3A4 == 0) {
                D_801F519C_hF3A4 = 2;
            } else {
                D_801F519C_hF3A4--;
            }
        }
        if (D_800E5758_hF3A4 & 0x2000) {
            func_800CF5FC_hF3A4(1);
            if (D_801F519C_hF3A4 == 2) {
                D_801F519C_hF3A4 = 0;
            } else {
                D_801F519C_hF3A4++;
            }
        }
        if (D_800E5758_hF3A4 & 0x20) {
            if (D_8007E6C0_hF3A4[D_801F519C_hF3A4] == 0xFF || func_801EE000_hF3A4(D_8007E6C0_hF3A4[D_801F519C_hF3A4]) == 0) {
                D_801F5104_hF3A4 = 1;
                D_801F51AC_hF3A4 = 0;
                func_800CF5FC_hF3A4(8);
            } else {
                func_800CF5FC_hF3A4(0x18);
            }
        }
        if (D_800E5758_hF3A4 & 0x40) {
            if (D_8007E6C0_hF3A4[0] != 0xFF && D_8007E6C0_hF3A4[1] != 0xFF && D_8007E6C0_hF3A4[2] != 0xFF) {
            ok:
                func_800CF5FC_hF3A4(6);
                D_801F5104_hF3A4 = -1;
            } else {
                s32 c = 0, d = 0;
                u32 a = D_8006EBC8_hF3A4.have[0] & ~D_8006EBC8_hF3A4.gone[0];
                u32 b = D_8006EBC8_hF3A4.have[1] & ~D_8006EBC8_hF3A4.gone[0];

                for (i = 0; i < 32; i++) {
                    if (a & 1) {
                        c++;
                    }
                    if (b & 1) {
                        c++;
                    }
                    a >>= 1;
                    b >>= 1;
                }
                for (i = 0; i < 3; i++) {
                    if (D_8007E6C0_hF3A4[i] != 0xFF) {
                        d++;
                    }
                }
                if (c == d) {
                    goto ok;
                }
                func_800CF5FC_hF3A4(0x18);
            }
        }
        D_801F222C_hF3A4 = D_8007E6C0_hF3A4[D_801F519C_hF3A4];
    } else {
        if (D_801F51AC_hF3A4 == 0) {
            if (D_800E5758_hF3A4 & 0x2000) {
                func_800CF5FC_hF3A4(1);
                if (D_801F51A0_hF3A4 == 3) {
                    D_801F51A0_hF3A4 = 0;
                } else {
                    D_801F51A0_hF3A4++;
                }
            }
            if (D_800E5758_hF3A4 & 0x8000) {
                func_800CF5FC_hF3A4(1);
                if (D_801F51A0_hF3A4 == 0) {
                    D_801F51A0_hF3A4 = 3;
                } else {
                    D_801F51A0_hF3A4--;
                }
            }
            if (D_800E5758_hF3A4 & 0x1000) {
                func_800CF5FC_hF3A4(1);
                if (D_801F51A4_hF3A4 != 0) {
                    D_801F51A4_hF3A4--;
                } else if (D_801F51A8_hF3A4 != 0) {
                    D_801F51A8_hF3A4--;
                    D_801F51AC_hF3A4 = 2;
                    D_801F51B0_hF3A4 = 0x11;
                }
            }
            if (D_800E5758_hF3A4 & 0x4000) {
                func_800CF5FC_hF3A4(1);
                if (D_801F51A4_hF3A4 != 4) {
                    D_801F51A4_hF3A4++;
                } else if (D_801F51A8_hF3A4 != 6) {
                    D_801F51A8_hF3A4++;
                    D_801F51AC_hF3A4 = 1;
                    D_801F51B0_hF3A4 = 0x11;
                }
            }
            D_801F222C_hF3A4 = k = D_801F510C_hF3A4[D_801F51A4_hF3A4 * 4 + D_801F51A0_hF3A4 + D_801F51A8_hF3A4 * 4];
            if (D_800E5758_hF3A4 & 0x20) {
                if (k != 0xFF) {
                    if (func_801EF31C_hF3A4(k) == 0) {
                        func_800CF5FC_hF3A4(8);
                        D_8007E6C0_hF3A4[D_801F519C_hF3A4] = D_801F222C_hF3A4;
                    } else if (D_801F222C_hF3A4 == D_8007E6C0_hF3A4[D_801F519C_hF3A4]) {
                        func_800CF5FC_hF3A4(0x18);
                    } else {
                        for (i = 0; i < 3; i++) {
                            if (D_8007E6C0_hF3A4[i] == D_801F222C_hF3A4) {
                                s32 t = D_8007E6C0_hF3A4[D_801F519C_hF3A4];

                                D_8007E6C0_hF3A4[D_801F519C_hF3A4] = D_8007E6C0_hF3A4[i];
                                D_8007E6C0_hF3A4[i] = t;
                                D_801F519C_hF3A4 = i;
                                break;
                            }
                        }
                        func_800CF5FC_hF3A4(8);
                    }
                } else {
                    func_800CF5FC_hF3A4(0x18);
                }
            }
            if (D_800E5758_hF3A4 & 0x40) {
                func_800CF5FC_hF3A4(6);
                D_801F5104_hF3A4 = 0;
            }
        } else {
            if (D_801F51AC_hF3A4 == 1) {
                if (D_801F51B0_hF3A4 != 0) {
                    D_801F2230_hF3A4 -= 2;
                } else {
                    D_801F51AC_hF3A4 = 0;
                }
            } else {
                if (D_801F51B0_hF3A4 != 0) {
                    D_801F2230_hF3A4 += 2;
                } else {
                    D_801F51AC_hF3A4 = 0;
                }
            }
            D_801F51B0_hF3A4--;
        }
    }
    ADDT_hF3A4(ot, &D_801F515C_hF3A4[D_800E3A44_hF3A4])
    if (D_801F5104_hF3A4 == 1) {
        n = D_801F51A4_hF3A4 * 4 + D_801F51A0_hF3A4 + D_801F51A8_hF3A4 * 4;
        k = D_801F510C_hF3A4[n];
        if (k != 0xFF) {
            if (D_801F51AC_hF3A4 == 0) {
                func_801EE460_hF3A4(k);
            }
            if (func_801EF31C_hF3A4(k) == 0 || D_8007E6C0_hF3A4[D_801F519C_hF3A4] == k) {
                D_801F34AC_hF3A4[D_800E3A44_hF3A4] = D_801F254C_hF3A4[D_800E3A44_hF3A4][n];
                {
                    Ft4_hF3A4 *q = D_801F34AC_hF3A4;

                XYWH_hF3A4(&q[D_800E3A44_hF3A4], (n & 3) * 68 + 0x14A, (n >> 2) * 34 + D_801F2230_hF3A4 + 0x1B, 0x40, 0x20)
                }
                RGB_hF3A4(&D_801F34AC_hF3A4[D_800E3A44_hF3A4], 0x80, 0x80, 0x80)
                ADDT_hF3A4(ot, &D_801F34AC_hF3A4[D_800E3A44_hF3A4])
            }
        }
        func_801EEB1C_hF3A4(1, ot, (n & 3) * 68 + 0x14C, (n >> 2) * 34 + D_801F2230_hF3A4 + 0x1C);
    } else {
        func_801EE460_hF3A4(D_8007E6C0_hF3A4[D_801F519C_hF3A4]);
    }
    for (i = 0; i < D_801F5138_hF3A4; i++) {
        XYWH_hF3A4(&D_801F254C_hF3A4[D_800E3A44_hF3A4][i], (i & 3) * 68 + 0x14C, (i >> 2) * 34 + D_801F2230_hF3A4 + 0x1C, 0x40, 0x20)
        if (i == D_801F51A4_hF3A4 * 4 + D_801F51A0_hF3A4 + D_801F51A8_hF3A4 * 4 && D_801F5104_hF3A4 == 1) {
            RGB_hF3A4(&D_801F254C_hF3A4[D_800E3A44_hF3A4][i], 0x40, 0, 0)
        } else {
            RGB_hF3A4(&D_801F254C_hF3A4[D_800E3A44_hF3A4][i], 0x40, 0x40, 0x40)
        }
        if (i >> 2 >= D_801F51A8_hF3A4 - 1 && i >> 2 <= D_801F51A8_hF3A4 + 5) {
            ADDT_hF3A4(ot, &D_801F254C_hF3A4[D_800E3A44_hF3A4][i])
        }
    }
    ADDT_hF3A4(ot, &D_801F513C_hF3A4[D_800E3A44_hF3A4])
    func_800267A4_hF3A4(D_8006B230_hF3A4);
    if (D_8007E6C0_hF3A4[D_801F519C_hF3A4] != 0xFF) {
        Ft4_hF3A4 *p = D_801F345C_hF3A4;
        Ft4_hF3A4 *q = &p[D_800E3A44_hF3A4];

        *q = D_801F254C_hF3A4[D_800E3A44_hF3A4][func_801EF354_hF3A4(D_8007E6C0_hF3A4[D_801F519C_hF3A4])];
        {
            Ft4_hF3A4 *q = D_801F345C_hF3A4;

        XYWH_hF3A4(&q[D_800E3A44_hF3A4], D_801F519C_hF3A4 * 68 + 0x3E, 0xA4, 0x40, 0x20)
        RGB_hF3A4(&q[D_800E3A44_hF3A4], 0x80, 0x80, 0x80)
        ADDT_hF3A4(ot, &q[D_800E3A44_hF3A4])
        }
    }
    func_801EEB1C_hF3A4(0, ot, D_801F519C_hF3A4 * 68 + 0x40, 0xA5);
    for (k = 0; k < 3; k++) {
        if (D_8007E6C0_hF3A4[k] != 0xFF) {
            Ft4_hF3A4 *p = (Ft4_hF3A4 *)(k * sizeof(Ft4_hF3A4) + (u32)D_801F2554_hF3A4[D_800E3A44_hF3A4]);

            *p = D_801F254C_hF3A4[D_800E3A44_hF3A4][func_801EF354_hF3A4(D_8007E6C0_hF3A4[k])];
            if (k == D_801F519C_hF3A4) {
                RGB_hF3A4(&D_801F2554_hF3A4[D_800E3A44_hF3A4][k], 0, 0, 0)
            } else {
                RGB_hF3A4(&D_801F2554_hF3A4[D_800E3A44_hF3A4][k], 0x40, 0x40, 0x40)
            }
            XYWH_hF3A4(&D_801F2554_hF3A4[D_800E3A44_hF3A4][k], k * 68 + 0x40, 0xA5, 0x40, 0x20)
            ADDT_hF3A4(ot, &D_801F2554_hF3A4[D_800E3A44_hF3A4][k])
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h0330;
typedef struct { s32 vx, vy, vz, pad; } VV_h0330;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h0330;
typedef struct { u8 r, g, b, cd; } Co_h0330;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h0330;
typedef struct { SV_h0330 v[10][4]; u32 dr[2][10][3]; u8 quad[2][10][40]; u8 pad[0xA0]; u32 mode[2][3]; u8 pad2[0x10]; s32 x, y, pad3, pad4; } Ring_h0330;
extern Ring_h0330 D_801F353C_h0330[] asm("D_801F353C");
extern s32 D_800E3A44_h0330 asm("D_800E3A44");
void func_80026784_h0330() asm("func_80026784");
void func_800267A4_h0330() asm("func_800267A4");
void RotMatrix_gte_h0330() asm("RotMatrix_gte");
void ScaleMatrix_h0330() asm("ScaleMatrix");
void SetRotMatrix_h0330() asm("SetRotMatrix");
void SetTransMatrix_h0330() asm("SetTransMatrix");
void RotTransPers4_h0330() asm("RotTransPers4");
void func_801F0330(u32 *ot, s32 who) {
    SV_h0330 rot;
    VV_h0330 sc;
    Mx_h0330 m;
    s32 p, flag;
    s32 i;

    func_80026784_h0330(0x140, 0x78);
    func_800267A4_h0330(0x80);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix_gte_h0330(&rot, &m);
    m.t[0] = D_801F353C_h0330[who].x - 0x140;
    m.t[1] = D_801F353C_h0330[who].y - 0x78;
    m.t[2] = 0x80;
    sc.vx = 0x2000;
    sc.vy = 0x1000;
    sc.vz = 0x1000;
    ScaleMatrix_h0330(&m, &sc);
    SetRotMatrix_h0330(&m);
    SetTransMatrix_h0330(&m);
    ((Tag_h0330 *)(D_801F353C_h0330[who].mode[D_800E3A44_h0330]))->addr = ((Tag_h0330 *)ot)->addr;
    ((Tag_h0330 *)ot)->addr = (u32)(D_801F353C_h0330[who].mode[D_800E3A44_h0330]);
    for (i = 0; i < 10; i++) {
        RotTransPers4_h0330(&D_801F353C_h0330[who].v[i][0], &D_801F353C_h0330[who].v[i][1], &D_801F353C_h0330[who].v[i][2], &D_801F353C_h0330[who].v[i][3],
                        &D_801F353C_h0330[who].quad[D_800E3A44_h0330][i][8], &D_801F353C_h0330[who].quad[D_800E3A44_h0330][i][16],
                        &D_801F353C_h0330[who].quad[D_800E3A44_h0330][i][24], &D_801F353C_h0330[who].quad[D_800E3A44_h0330][i][32], &p, &flag);
        ((Tag_h0330 *)(D_801F353C_h0330[who].quad[D_800E3A44_h0330][i]))->addr = ((Tag_h0330 *)ot)->addr;
        ((Tag_h0330 *)ot)->addr = (u32)(D_801F353C_h0330[who].quad[D_800E3A44_h0330][i]);
        ((Tag_h0330 *)(D_801F353C_h0330[who].dr[D_800E3A44_h0330][i]))->addr = ((Tag_h0330 *)ot)->addr;
        ((Tag_h0330 *)ot)->addr = (u32)(D_801F353C_h0330[who].dr[D_800E3A44_h0330][i]);
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h03B0_h0604;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h03B0_h0604;
typedef struct { s16 x, y, w, h; } Rc_h03B0_h0604;
typedef struct { SV_h03B0_h0604 v[10][4]; u32 dr[2][10][3]; Ft4_h03B0_h0604 quad[2][10]; Rc_h03B0_h0604 tw[2][10]; u32 mode[2][3]; Rc_h03B0_h0604 last[2]; s32 x, y, w, h; } Win_h03B0_h0604;
extern Win_h03B0_h0604 D_801F353C_h0604[] asm("D_801F353C");
extern s16 D_800E1DC4_h0604[] asm("D_800E1DC4");
u16 GetClut_h03B0_h0604(s32, s32) asm("GetClut");
u16 GetTPage_h03B0_h0604(s32, s32, s32, s32) asm("GetTPage");
void func_80011574_h0604() asm("func_80011574");
void func_800D49D0_h0604() asm("func_800D49D0");
void SetTexWindow_h03B0_h0604() asm("SetTexWindow");
/* Build the ten pieces (corners, edges, middle, fill) of a party window of the given size. */
void func_801F0604(s32 who, s32 x, s32 y, s32 w, s32 h) {
    s32 q, q2;
    s32 i, px, py, du, dv, dw, dh;

    D_801F353C_h0604[who].x = x;
    D_801F353C_h0604[who].y = y;
    D_801F353C_h0604[who].w = w;
    D_801F353C_h0604[who].h = h;
    for (i = 0; i < 10; i++) {
        (D_801F353C_h0604[who].tw[0] + i)->x = D_800E1DC4_h0604[i * 7];
        (D_801F353C_h0604[who].tw[0] + i)->y = D_800E1DC4_h0604[i * 7 + 1];
        (D_801F353C_h0604[who].tw[0] + i)->w = D_800E1DC4_h0604[i * 7 + 2];
        (D_801F353C_h0604[who].tw[0] + i)->h = D_800E1DC4_h0604[i * 7 + 3];
        func_80011574_h0604((D_801F353C_h0604[who].quad[0] + i));
        du = 0;
        dh = 0;
        dw = 0;
        (D_801F353C_h0604[who].quad[0] + i)->r0 = 0x80;
        (D_801F353C_h0604[who].quad[0] + i)->g0 = 0x80;
        (D_801F353C_h0604[who].quad[0] + i)->b0 = 0x80;
        D_801F353C_h0604[who].quad[0][i].clut = GetClut_h03B0_h0604(0x280, 0x7F);
        D_801F353C_h0604[who].quad[0][i].tpage = GetTPage_h03B0_h0604(1, 1, 0x380, 0);
        px = 0;
        py = -4;
        dv = 0;
        switch (D_800E1DC4_h0604[i * 7 + 6]) {
        case 0:
            (D_801F353C_h0604[who].tw[0] + i)->x = 0;
            (D_801F353C_h0604[who].tw[0] + i)->y = 0;
            (D_801F353C_h0604[who].tw[0] + i)->w = 0xFF;
            (D_801F353C_h0604[who].tw[0] + i)->h = 0xFF;
            break;
        case 1:
            du--;
            px = w;
            (D_801F353C_h0604[who].tw[0] + i)->x = 0;
            (D_801F353C_h0604[who].tw[0] + i)->y = 0;
            (D_801F353C_h0604[who].tw[0] + i)->w = 0xFF;
            (D_801F353C_h0604[who].tw[0] + i)->h = 0xFF;
            break;
        case 2:
            py = h + 4;
            (D_801F353C_h0604[who].tw[0] + i)->x = 0;
            (D_801F353C_h0604[who].tw[0] + i)->y = 0;
            (D_801F353C_h0604[who].tw[0] + i)->w = 0xFF;
            (D_801F353C_h0604[who].tw[0] + i)->h = 0xFF;
            break;
        case 3:
            du--;
            px = w;
            py = h + 4;
            (D_801F353C_h0604[who].tw[0] + i)->x = 0;
            (D_801F353C_h0604[who].tw[0] + i)->y = 0;
            (D_801F353C_h0604[who].tw[0] + i)->w = 0xFF;
            (D_801F353C_h0604[who].tw[0] + i)->h = 0xFF;
            break;
        case 4:
            px += 0x10;
            dw = w - D_800E1DC4_h0604[i * 7 + 2] - 0x20;
            break;
        case 5:
            px += 0x10;
            py = h + 4;
            dw = w - D_800E1DC4_h0604[i * 7 + 2] - 0x20;
            break;
        case 6:
            py += 0x10;
            dh = h - D_800E1DC4_h0604[i * 7 + 3] - 0x18;
            break;
        case 7:
            py += 0x10;
            du--;
            px = w;
            dh = h - D_800E1DC4_h0604[i * 7 + 3] - 0x18;
            break;
        case 8:
            px -= 4;
            py -= 4;
            dw = (w + 8) / 2 - D_800E1DC4_h0604[i * 7 + 2];
            dh = h - D_800E1DC4_h0604[i * 7 + 3] + 0x10;
            break;
        case 9:
            py -= 4;
            px = (w + 8) / 2 - 4;
            du = (w + 8) / 2;
            dw = du - D_800E1DC4_h0604[i * 7 + 2];
            dh = h - D_800E1DC4_h0604[i * 7 + 3] + 0x10;
            break;
        default:
            px = 0;
            py = 0;
            break;
        }
        func_800D49D0_h0604(D_801F353C_h0604[who].v[i], px + (D_800E1DC4_h0604[i * 7] - D_800E1DC4_h0604[i * 7 + 4]) - w / 2, py + (D_800E1DC4_h0604[i * 7 + 1] - D_800E1DC4_h0604[i * 7 + 5]) - h / 2, D_800E1DC4_h0604[i * 7 + 2] + dw, D_800E1DC4_h0604[i * 7 + 3] + dh);
        (D_801F353C_h0604[who].quad[0] + i)->u0 = D_800E1DC4_h0604[i * 7] + du;
        (D_801F353C_h0604[who].quad[0] + i)->v0 = D_800E1DC4_h0604[i * 7 + 1] + dv;
        (D_801F353C_h0604[who].quad[0] + i)->u1 = D_800E1DC4_h0604[i * 7] + D_800E1DC4_h0604[i * 7 + 2] + dw + du;
        (D_801F353C_h0604[who].quad[0] + i)->v1 = D_800E1DC4_h0604[i * 7 + 1] + dv;
        (D_801F353C_h0604[who].quad[0] + i)->u2 = D_800E1DC4_h0604[i * 7] + du;
        (D_801F353C_h0604[who].quad[0] + i)->v2 = D_800E1DC4_h0604[i * 7 + 1] + D_800E1DC4_h0604[i * 7 + 3] + dh + dv;
        (D_801F353C_h0604[who].quad[0] + i)->u3 = D_800E1DC4_h0604[i * 7] + D_800E1DC4_h0604[i * 7 + 2] + dw + du;
        (D_801F353C_h0604[who].quad[0] + i)->v3 = D_800E1DC4_h0604[i * 7 + 1] + D_800E1DC4_h0604[i * 7 + 3] + dh + dv;
        *(D_801F353C_h0604[who].tw[1] + i) = *(D_801F353C_h0604[who].tw[0] + i);
        *(D_801F353C_h0604[who].quad[1] + i) = *(D_801F353C_h0604[who].quad[0] + i);
        q = (D_801F353C_h0604[who].quad[1] + i)->u3;
        q2 = q; /* q is unused; the original was compiled with a dead reference here */
        q = q2;
        SetTexWindow_h03B0_h0604(D_801F353C_h0604[who].dr[0][i], (D_801F353C_h0604[who].tw[0] + i));
        SetTexWindow_h03B0_h0604(D_801F353C_h0604[who].dr[1][i], (D_801F353C_h0604[who].tw[1] + i));
    }
    (D_801F353C_h0604[who].last + 0)->x = 0;
    (D_801F353C_h0604[who].last + 0)->y = 0;
    (D_801F353C_h0604[who].last + 0)->w = 0xFF;
    (D_801F353C_h0604[who].last + 0)->h = 0xFF;
    (D_801F353C_h0604[who].last + 1)->x = 0;
    (D_801F353C_h0604[who].last + 1)->y = 0;
    (D_801F353C_h0604[who].last + 1)->w = 0xFF;
    (D_801F353C_h0604[who].last + 1)->h = 0xFF;
    SetTexWindow_h03B0_h0604(D_801F353C_h0604[who].mode[0], (D_801F353C_h0604[who].last + 0));
    SetTexWindow_h03B0_h0604(D_801F353C_h0604[who].mode[1], (D_801F353C_h0604[who].last + 1));
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft4_h0CD8;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, w, h; } Ti_h0CD8;
typedef struct { u32 tag; u8 r0, g0, b0, code; u8 p[12]; } Sp_h0CD8;
typedef struct { u32 a[3]; } P3_h0CD8;
typedef struct { P3_h0CD8 a; u32 b[14]; } Pd_h0CD8;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_h0CD8;
typedef struct { s16 x, y, w, h; } Rc_h0CD8;
typedef struct { u8 draw[0x5C]; u8 disp[0x4034]; } Db_h0CD8;
typedef struct { u8 b0, b1; u8 p[0x14]; s16 h16; u8 b18, b19, b1A, b1B, b1C, b1D; u8 q[0x9A]; s16 hB8; u8 t[0x12]; } Pc_h0CD8;
typedef struct { void *p; s32 w4; s16 x, y, w, h; } Im_h0CD8;
typedef struct { u8 b[0x8800]; } Big_h0CD8;
typedef struct { s32 w[0x2200]; } Bw_h0CD8;
#define ADDT_h0CD8(o, p) { ((Tg_h0CD8 *)(p))->addr = ((Tg_h0CD8 *)(o))->addr; ((Tg_h0CD8 *)(o))->addr = (u32)(p); }
#define RGB_h0CD8(p, R, G, B) { (p)->r0 = R; (p)->g0 = G; (p)->b0 = B; }
#define XYWH_h0CD8(p, X, Y, W, H) { (p)->x0 = X; (p)->y0 = Y; (p)->x1 = X + W; (p)->y1 = Y; (p)->x2 = X; (p)->y2 = Y + H; (p)->x3 = X + W; (p)->y3 = Y + H; }
#define UVWH_h0CD8(p, U, V, W, H) { (p)->u0 = U; (p)->v0 = V; (p)->u1 = U + W; (p)->v1 = V; (p)->u2 = U; (p)->v2 = V + H; (p)->u3 = U + W; (p)->v3 = V + H; }
#define RECT_h0CD8(r, X, Y, W, H) { (r)->x = X; (r)->y = Y; (r)->w = W; (r)->h = H; }
#define SetSpad_h0CD8(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad_h0CD8() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
extern s32 D_800724F0_h0CD8[] asm("D_800724F0");
extern s16 D_800E3C6C_h0CD8 asm("D_800E3C6C");
extern s32 D_8007E6C0_h0CD8[] asm("D_8007E6C0");
extern u8 D_800E4120_h0CD8 asm("D_800E4120");
extern Db_h0CD8 D_8007EE88_h0CD8[] asm("D_8007EE88");
extern P3_h0CD8 D_801F513C_h0CD8[] asm("D_801F513C");
extern Rc_h0CD8 D_801F517C_h0CD8[] asm("D_801F517C");
extern P3_h0CD8 D_801F515C_h0CD8[] asm("D_801F515C");
extern Rc_h0CD8 D_801F518C_h0CD8[] asm("D_801F518C");
extern Ti_h0CD8 D_801F34FC_h0CD8[] asm("D_801F34FC");
extern P3_h0CD8 D_801F351C_h0CD8[] asm("D_801F351C");
extern u8 *D_80086FB4_h0CD8 asm("D_80086FB4");
extern s32 D_800E3A44_h0CD8 asm("D_800E3A44");
extern s32 D_801F222C_h0CD8 asm("D_801F222C");
extern s32 D_801F51A0_h0CD8 asm("D_801F51A0");
extern s32 D_801F51A4_h0CD8 asm("D_801F51A4");
extern s32 D_801F51A8_h0CD8 asm("D_801F51A8");
extern s32 D_801F2230_h0CD8 asm("D_801F2230");
extern s32 D_801F519C_h0CD8 asm("D_801F519C");
extern s32 D_801F5104_h0CD8 asm("D_801F5104");
extern s32 D_8006B3E8_h0CD8 asm("D_8006B3E8");
extern Sp_h0CD8 D_801F2CDC_h0CD8[2][7] asm("D_801F2CDC");
extern Pc_h0CD8 D_8006EBC8_h0CD8[] asm("D_8006EBC8");
extern u8 D_801F2314_h0CD8[] asm("D_801F2314");
extern Ft4_h0CD8 D_801F2DFC_h0CD8[2][3][6] asm("D_801F2DFC");
extern s32 D_801F51BC_h0CD8[] asm("D_801F51BC");
extern Pd_h0CD8 D_801F507C_h0CD8[] asm("D_801F5088-12");
extern void *D_801F254C_h0CD8[] asm("D_801F254C");
extern void *D_801F2554_h0CD8[] asm("D_801F2554");
extern Im_h0CD8 D_800E5598_h0CD8[] asm("D_800E5598");
extern s32 D_800E647C_h0CD8 asm("D_800E647C");
extern void *D_8007E6D8_h0CD8[] asm("D_8007E6D8");
extern void *D_8007E778_h0CD8[] asm("D_8007E778");
extern u8 D_800E5464_h0CD8 asm("D_800E5464");
extern s32 D_800E6490_h0CD8 asm("D_800E6490");
extern s32 D_8007E6E8_h0CD8 asm("D_8007E6E8");
extern void DrawSync_h0CD8(s32) asm("DrawSync");
extern void func_8003CCB0_h0CD8(void) asm("func_8003CCB0");
extern void func_800C0658_h0CD8(s32) asm("func_800C0658");
extern void func_800C08F4_h0CD8(s32) asm("func_800C08F4");
extern void *func_8003D8F4_h0CD8(s32, s32, s32) asm("func_8003D8F4");
extern void func_800D6C58_h0CD8(s32, s32, s32, s32, void *) asm("func_800D6C58");
extern void func_801EED54_h0CD8(void) asm("func_801EED54");
extern void SetDefDrawEnv_h0CD8(void *, s32, s32, s32, s32) asm("SetDefDrawEnv");
extern void SetDefDispEnv_h0CD8(void *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void func_800A5150_h0CD8(void) asm("func_800A5150");
extern void SetDrawArea_h0CD8(void *, void *) asm("SetDrawArea");
extern void func_801F0604_h0CD8(s32, s32, s32, s32, s32) asm("func_801F0604");
extern void func_80011694_h0CD8(void *) asm("func_80011694");
extern void func_80011474_h0CD8(void *, s32) asm("func_80011474");
extern u16 GetTPage_h0CD8(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMode_h0CD8(void *, s32, s32, s32, void *) asm("SetDrawMode");
extern void func_801EE694_h0CD8(void) asm("func_801EE694");
extern void func_800A748C_h0CD8(void) asm("func_800A748C");
extern void ClearOTagR_h0CD8(void *, s32) asm("ClearOTagR");
extern void func_8002B6C0_h0CD8(void) asm("func_8002B6C0");
extern void func_800A71F0_h0CD8(void) asm("func_800A71F0");
extern void func_801F0330_h0CD8(void *, s32) asm("func_801F0330");
extern void func_801EE0F4_h0CD8(s32, s32, s32, s32, void *) asm("func_801EE0F4");
extern void func_801EF3A4_h0CD8(void *) asm("func_801EF3A4");
extern void func_800D6900_h0CD8(void) asm("func_800D6900");
extern void PutDrawEnv_h0CD8(void *) asm("PutDrawEnv");
extern void PutDispEnv_h0CD8(void *) asm("PutDispEnv");
extern void SetDispMask_h0CD8(s32) asm("SetDispMask");
extern void DrawOTag_h0CD8(void *) asm("DrawOTag");
extern void func_8003D504_h0CD8(void *) asm("func_8003D504");
extern void func_800D6C94_h0CD8(s32, s32, s32, s32, void *) asm("func_800D6C94");
extern void func_8004582C_h0CD8(s32) asm("func_8004582C");
extern void func_800BF798_h0CD8(s32, s32) asm("func_800BF798");
extern void func_80044EE0_h0CD8(s32) asm("func_80044EE0");
extern void func_800A54D4_h0CD8(void *, s32, s32, s32, s32) asm("func_800A54D4");
extern void func_800C08AC_h0CD8(s32) asm("func_800C08AC");
extern void func_800BFC20_h0CD8(s32) asm("func_800BFC20");
extern void func_800B6C28_h0CD8(void) asm("func_800B6C28");
extern void func_800A550C_h0CD8(s32) asm("func_800A550C");
extern void func_800D6BD4_h0CD8(s32, s32, s32, s32) asm("func_800D6BD4");
extern s32 func_800A5578_h0CD8(void) asm("func_800A5578");
extern void func_800AB060_h0CD8(void) asm("func_800AB060");
extern void func_8003CB78_h0CD8(s32, s32) asm("func_8003CB78");
extern void func_80026784_h0CD8(s32, s32) asm("func_80026784");
extern void func_800267A4_h0CD8(s32) asm("func_800267A4");
extern void func_800A74F0_h0CD8(void) asm("func_800A74F0");
extern void func_800A5188_h0CD8(void) asm("func_800A5188");
extern void func_800AD420_h0CD8(s32) asm("func_800AD420");
extern void func_800AD3C0_h0CD8(s32) asm("func_800AD3C0");
/* Party screen: set up, main loop, then load the chosen members and fade out. */
void func_801F0CD8(void) {
    Rc_h0CD8 unused; /* FAKE: unused stack slot */
    s32 tmp[3];
    s32 save[3];
    s32 i, j;
    void *hp;
    s32 st, sv, br, bits, x, x2, k;

    for (i = 0; i < 3; i++) {
        save[i] = D_800724F0_h0CD8[i];
    }
    sv = D_800E3C6C_h0CD8;
    DrawSync_h0CD8(0);
    func_8003CCB0_h0CD8();
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_h0CD8[i] != 0xFF) {
            func_800C0658_h0CD8(i);
            func_800C08F4_h0CD8(i);
        }
    }
    hp = func_8003D8F4_h0CD8(0x10000, 0, 2);
    func_800D6C58_h0CD8(0x380, 0, 0x80, 0x100, hp);
    func_801EED54_h0CD8();
    D_800E4120_h0CD8 = 1;
    SetDefDrawEnv_h0CD8(D_8007EE88_h0CD8[0].draw, 0, 0, 0x280, 0xE0);
    SetDefDrawEnv_h0CD8(D_8007EE88_h0CD8[1].draw, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv_h0CD8(D_8007EE88_h0CD8[0].disp, 0, 0x100, 0x280, 0xE0);
    SetDefDispEnv_h0CD8(D_8007EE88_h0CD8[1].disp, 0, 0, 0x280, 0xE0);
    func_800A5150_h0CD8();
    RECT_h0CD8(&D_801F517C_h0CD8[0], 0x146, 0x1A, 0x114, 0xAC)
    RECT_h0CD8(&D_801F517C_h0CD8[1], 0x146, 0x11A, 0x114, 0xAC)
    SetDrawArea_h0CD8(&D_801F513C_h0CD8[0], &D_801F517C_h0CD8[0]);
    SetDrawArea_h0CD8(&D_801F513C_h0CD8[1], &D_801F517C_h0CD8[1]);
    RECT_h0CD8(&D_801F518C_h0CD8[0], 0, 0, 0x280, 0xE0)
    RECT_h0CD8(&D_801F518C_h0CD8[1], 0, 0, 0x280, 0x1E0)
    SetDrawArea_h0CD8(&D_801F515C_h0CD8[0], &D_801F518C_h0CD8[0]);
    SetDrawArea_h0CD8(&D_801F515C_h0CD8[1], &D_801F518C_h0CD8[1]);
    func_801F0604_h0CD8(0, 0x1D0, 0x70, 0x88, 0xAA);
    func_801F0604_h0CD8(1, 0xA0, 0x40, 0x66, 0x4A);
    func_801F0604_h0CD8(2, 0xA0, 0xB5, 0x66, 0x20);
    func_80011694_h0CD8(&D_801F34FC_h0CD8[0]);
    RGB_h0CD8(&D_801F34FC_h0CD8[0], 0xFF, 0xFF, 0xFF)
    D_801F34FC_h0CD8[0].x0 = D_801F34FC_h0CD8[0].y0 = 0;
    D_801F34FC_h0CD8[0].w = 0x280;
    D_801F34FC_h0CD8[0].h = 0xE0;
    func_80011474_h0CD8(&D_801F34FC_h0CD8[0], 1);
    D_801F34FC_h0CD8[1] = D_801F34FC_h0CD8[0];
    SetDrawMode_h0CD8(&D_801F351C_h0CD8[0], 0, 0, GetTPage_h0CD8(0, 2, 0, 0), 0);
    SetDrawMode_h0CD8(&D_801F351C_h0CD8[1], 0, 0, GetTPage_h0CD8(0, 2, 0, 0), 0);
    func_801EE694_h0CD8();
    br = 0x100;
    D_801F51A0_h0CD8 = 0;
    D_801F51A4_h0CD8 = 0;
    D_801F51A8_h0CD8 = 0;
    D_801F2230_h0CD8 = 0;
    D_801F519C_h0CD8 = 0;
    D_801F5104_h0CD8 = 0;
    st = 0;
    D_8006B3E8_h0CD8 = 3;
    D_801F222C_h0CD8 = D_8007E6C0_h0CD8[0];
    while (1) {
        func_800A748C_h0CD8();
        ClearOTagR_h0CD8(D_80086FB4_h0CD8 + 0x4070, 8);
        func_8002B6C0_h0CD8();
        func_800A71F0_h0CD8();
        switch (st) {
        case 0:
            br -= 0x20;
            if (br == 0) {
                st = 1;
            }
            RGB_h0CD8(&D_801F34FC_h0CD8[D_800E3A44_h0CD8], br, br, br)
            ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F34FC_h0CD8[D_800E3A44_h0CD8])
            ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F351C_h0CD8[D_800E3A44_h0CD8])
            break;
        case 2:
            if (br == 0) {
                st = 1;
            }
            break;
        }
        ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F2CDC_h0CD8[D_800E3A44_h0CD8][6 - D_801F5104_h0CD8])
        for (i = 0; i < 4; i++) {
            ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F2CDC_h0CD8[D_800E3A44_h0CD8][i])
        }
        if (D_801F222C_h0CD8 != 0xFF) {
            bits = D_8006EBC8_h0CD8[D_801F222C_h0CD8].b1 >> 2;
            for (i = 0; i < 6; i++) {
                if (bits & 1) {
                    break;
                }
                bits >>= 1;
            }
            k = i * 3;
            RGB_h0CD8(&D_801F2CDC_h0CD8[D_800E3A44_h0CD8][4], D_801F2314_h0CD8[k], D_801F2314_h0CD8[k + 1], D_801F2314_h0CD8[k + 2])
            ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F2CDC_h0CD8[D_800E3A44_h0CD8][4])
            x = 0x42;
            for (i = 0; i < 6; i++) {
                XYWH_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][0][i], x, 0x1D, 0x16, 0xB)
                UVWH_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][0][i], i * 12, 0xF3, 0xB, 0xB)
                ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F2DFC_h0CD8[D_800E3A44_h0CD8][0][i])
                XYWH_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][1][i], x + 1, 0x1D, 0x16, 0xB)
                UVWH_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][1][i], i * 12, 0xF3, 0xB, 0xB)
                ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F2DFC_h0CD8[D_800E3A44_h0CD8][1][i])
                XYWH_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][2][i], x + 3, 0x1D, 0x16, 0xB)
                UVWH_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][2][i], i * 12, 0xF3, 0xB, 0xB)
                RGB_h0CD8(&D_801F2DFC_h0CD8[D_800E3A44_h0CD8][2][i], 0x40, 0x40, 0x40)
                ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F2DFC_h0CD8[D_800E3A44_h0CD8][2][i])
                x2 = x + 2;
                x = x2 + D_801F51BC_h0CD8[i] * 2;
            }
        }
        ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4080, &D_801F507C_h0CD8[D_800E3A44_h0CD8].b)
        ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4080, &D_801F507C_h0CD8[D_800E3A44_h0CD8].a)
        func_801F0330_h0CD8(D_80086FB4_h0CD8 + 0x4074, 0);
        func_801F0330_h0CD8(D_80086FB4_h0CD8 + 0x4074, 1);
        func_801F0330_h0CD8(D_80086FB4_h0CD8 + 0x4074, 2);
        if (D_801F222C_h0CD8 == 0xFF) {
            func_801EE0F4_h0CD8(0, 0, 114, 46, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 1, 186, 46, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 2, 130, 57, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 3, 230, 57, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 4, 130, 69, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 5, 230, 69, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 6, 130, 81, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(0, 7, 230, 81, D_80086FB4_h0CD8 + 0x4070);
        } else {
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].hB8, 0, 114, 46, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].h16, 1, 186, 46, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].b18, 2, 130, 57, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].b1A, 3, 230, 57, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].b19, 4, 130, 69, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].b1B, 5, 230, 69, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].b1C, 6, 130, 81, D_80086FB4_h0CD8 + 0x4070);
            func_801EE0F4_h0CD8(D_8006EBC8_h0CD8[D_801F222C_h0CD8].b1D, 7, 230, 81, D_80086FB4_h0CD8 + 0x4070);
        }
        func_801EF3A4_h0CD8(D_80086FB4_h0CD8 + 0x4070);
        func_800D6900_h0CD8();
        PutDrawEnv_h0CD8(D_80086FB4_h0CD8);
        PutDispEnv_h0CD8(D_80086FB4_h0CD8 + 0x5C);
        SetDispMask_h0CD8(1);
        if (D_801F5104_h0CD8 == -1) {
            break;
        }
        DrawOTag_h0CD8(D_80086FB4_h0CD8 + 0x408C);
    }
    func_800D6900_h0CD8();
    func_8003D504_h0CD8(D_801F254C_h0CD8[0]);
    func_8003D504_h0CD8(D_801F254C_h0CD8[1]);
    func_8003D504_h0CD8(D_801F2554_h0CD8[0]);
    func_8003D504_h0CD8(D_801F2554_h0CD8[1]);

    func_800D6C94_h0CD8(0x380, 0, 0x80, 0x100, hp);
    func_8003D504_h0CD8(hp);
    func_8004582C_h0CD8(5);
    for (i = 0, j = 0; i < 3; i++) {
        tmp[i] = 0xFF;
        if (D_8007E6C0_h0CD8[i] != 0xFF) {
            tmp[j++] = D_8007E6C0_h0CD8[i];
        }
    }
    for (i = 0; i < 3; i++) {
        D_8007E6C0_h0CD8[i] = tmp[i];
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_h0CD8[i] == 0xFF) {
            break;
        }
        func_800BF798_h0CD8(D_8007E6C0_h0CD8[i], i);
        func_80044EE0_h0CD8(0);
        *(Bw_h0CD8 *)D_800E5598_h0CD8[D_800E647C_h0CD8].p = *(Bw_h0CD8 *)D_8007E6D8_h0CD8[D_800E647C_h0CD8];
        func_8003D504_h0CD8(D_8007E6D8_h0CD8[D_800E647C_h0CD8]);
        func_800A54D4_h0CD8(D_8007E778_h0CD8[D_800E647C_h0CD8], D_800E5598_h0CD8[D_800E647C_h0CD8].x, D_800E5598_h0CD8[D_800E647C_h0CD8].y, D_800E5598_h0CD8[D_800E647C_h0CD8].w, D_800E5598_h0CD8[D_800E647C_h0CD8].h);
        func_8003D504_h0CD8(D_8007E778_h0CD8[D_800E647C_h0CD8]);
        func_800C08AC_h0CD8(D_800E647C_h0CD8);
        D_800E5464_h0CD8 = 0;
        func_800BFC20_h0CD8(D_800E6490_h0CD8);
        func_800B6C28_h0CD8();
    }
    br = 0;
    func_800A550C_h0CD8(D_8007E6E8_h0CD8);
    for (; br < 0x41; br++) {
        func_800A748C_h0CD8();
        ClearOTagR_h0CD8(D_80086FB4_h0CD8 + 0x4070, 8);
        RGB_h0CD8(&D_801F34FC_h0CD8[D_800E3A44_h0CD8], 8, 8, 8)
        ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F34FC_h0CD8[D_800E3A44_h0CD8])
        ADDT_h0CD8(D_80086FB4_h0CD8 + 0x4070, &D_801F351C_h0CD8[D_800E3A44_h0CD8])
        func_800D6900_h0CD8();
        PutDrawEnv_h0CD8(D_80086FB4_h0CD8);
        PutDispEnv_h0CD8(D_80086FB4_h0CD8 + 0x5C);
        DrawOTag_h0CD8(D_80086FB4_h0CD8 + 0x408C);
    }
    func_800D6900_h0CD8();

    SetDispMask_h0CD8(0);
    func_800D6BD4_h0CD8(0, 0, 0x280, 0xE0);
    func_800D6BD4_h0CD8(0, 0x100, 0x280, 0xE0);
    D_8006B3E8_h0CD8 = 0;
    D_800E4120_h0CD8 = 0;
    while (func_800A5578_h0CD8() == -1) {
    }
    SetSpad_h0CD8(0x1F8003FC);
    func_800AB060_h0CD8();
    ResetSpad_h0CD8();
    func_8003CB78_h0CD8(0x1C000, 0);
    func_80026784_h0CD8(0xA0, 0x78);
    func_800267A4_h0CD8(0x80);
    func_800A74F0_h0CD8();
    func_800A5188_h0CD8();
    D_800E3C6C_h0CD8 = sv;
    func_800AD420_h0CD8(0);
    func_800AD3C0_h0CD8(0x20);
}
