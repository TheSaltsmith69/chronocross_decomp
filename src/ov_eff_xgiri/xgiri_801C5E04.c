#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5FB0_h5E04() asm("func_801C5FB0");
extern void func_801C6040_h5E04() asm("func_801C6040");
extern void func_801C62F0_h5E04() asm("func_801C62F0");
extern s32 func_80041F0C_h5E04(s32, s32) asm("func_80041F0C");
extern void *func_80041F6C_h5E04(s32) asm("func_80041F6C");
extern void func_8003B2B0_h5E04(void *) asm("func_8003B2B0");
extern void func_801C6048_h5E04(s32, Ev_h5E04 *) asm("func_801C6048");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    s32 e;

    switch (mode) {
    case 0x101:
        func_801C6048_h5E04(mode, a);
        break;
    case 0x100:
        e = func_80041F0C_h5E04(0xA, 0x306E6573);
        if (e != 0) {
            func_8003B2B0_h5E04(func_80041F6C_h5E04(e));
            func_8003B2B0_h5E04(func_80041F6C_h5E04(e));
        }
        break;
    case 0:
        func_801C5FB0_h5E04();
        break;
    case 1:
        func_801C6040_h5E04();
        break;
    case 2:
        func_801C62F0_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

typedef struct { s32 x, y, z, w; } V5EFC_h5EFC;
typedef struct { u8 pad[0x84]; V5EFC_h5EFC v; } S5EFC_h5EFC;
typedef struct { s32 x, y, z; u8 pad[0x48]; s16 x54; u8 pad2[8]; s16 x5E; u8 pad3[0x1A]; s16 x7A; } A5EFC_h5EFC;
extern s32 func_8003099C_h5EFC() asm("func_8003099C");
extern s32 SquareRoot0_h5EFC() asm("SquareRoot0");
extern s32 func_80027684_h5EFC() asm("func_80027684");
extern void Square0_h5EFC() asm("Square0");
extern void func_80043B30_h5EFC() asm("func_80043B30");
void func_801C5EFC(A5EFC_h5EFC *a0) {
    V5EFC_h5EFC v, w;
    S5EFC_h5EFC *q;
    s32 d;
    if (func_8003099C_h5EFC(a0->x7A) != 0) {
        v.x = (q->v.x >> 12) - (a0->x >> 16);
        v.y = (q->v.y >> 12) - (a0->y >> 16);
        v.z = (q->v.z >> 12) - (a0->z >> 16);
        Square0_h5EFC(&v, &w);
        d = SquareRoot0_h5EFC(w.x + w.z);
        a0->x5E = -func_80027684_h5EFC(v.z, v.x);
        a0->x54 = d;
    }
    func_80043B30_h5EFC(a0);
}

s32 func_80029C68_b10(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b10() asm("func_8002E5B8");
u8 *func_8003099C_b10(s32) asm("func_8003099C");
s32 func_80041F0C_b10(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b10(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b10(s32) asm("func_800B4058");
s32 func_800B417C_b10() asm("func_800B417C");
extern s32 D_801C6334_b10 asm("D_801C6334");
void func_801C5FB0(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b10(&D_801C6334_b10);
  func_8002E5B8_b10();
  func_800B4058_b10(1);
  func_800B417C_b10();
  if (func_80041F0C_b10(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b10(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b10(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6040(void) {
}

u16 *func_8003C630_b9(s32, s32 *) asm("func_8003C630");
void func_801C6084_b9() asm("func_801C6084");
void func_801C6048(s32 arg0, u8 *arg1)
{
  *func_8003C630_b9(4, func_801C6084_b9) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h6084;
typedef struct { Rect_h5FDC_h6084 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h6084;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h6084;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h6084;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h6084;
extern s32 D_8007EE0C_h6084 asm("D_8007EE0C");
extern u16 D_1F800010_h6084 asm("D_1F800010");
extern u8 *D_1F800014_h6084 asm("D_1F800014");
void GetDispEnv_h5FDC_h6084(DispEnv_h5FDC_h6084 *) asm("GetDispEnv");
void func_80033F20_h6084(s16 *) asm("func_80033F20");
void func_80011574_h6084(void *) asm("func_80011574");
void func_80011554_h6084(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h6084(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h6084(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h6084(void *, Rect_h5FDC_h6084 *, s32, s32) asm("SetDrawMove");
void func_801C6084(s16 *a0) {
    DispEnv_h5FDC_h6084 env;
    Rect_h5FDC_h6084 rc;
    FT4_h5FDC_h6084 *p;
    F4_h5FDC_h6084 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h6084;
    GetDispEnv_h5FDC_h6084(&env);
    a0[0] -= D_1F800010_h6084;
    if (a0[0] < 0) {
        func_80033F20_h6084(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h6084 *)D_1F800014_h6084;
        D_1F800014_h6084 += sizeof(FT4_h5FDC_h6084);
        func_80011574_h6084(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 64;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = env.disp.h;
        p->u3 = 64;
        p->v3 = env.disp.h;
        p->x0 = i * 64;
        p->y0 = 0;
        p->x1 = i * 64 + 64;
        p->y1 = 0;
        p->x2 = i * 64;
        p->y2 = env.disp.h;
        p->x3 = i * 64 + 64;
        p->y3 = env.disp.h;
        p->tpage = GetTPage_h5FDC_h6084(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h6084(ot, p);
        f = (F4_h5FDC_h6084 *)D_1F800014_h6084;
        D_1F800014_h6084 += sizeof(F4_h5FDC_h6084);
        func_80011554_h6084(f);
        f->r0 = 0xFF;
        f->g0 = 0xFF;
        f->b0 = 0xFF;
        f->x0 = i * 64;
        f->y0 = 0;
        f->x1 = i * 64 + 64;
        f->y1 = 0;
        f->x2 = i * 64;
        f->y2 = env.disp.h;
        f->x3 = i * 64 + 64;
        f->y3 = env.disp.h;
        AddPrim_h5FDC_h6084(ot, f);
        {
            Stp_h5FDC_h6084 *s = (Stp_h5FDC_h6084 *)D_1F800014_h6084;
            D_1F800014_h6084 += sizeof(Stp_h5FDC_h6084);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h6084(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h6084;
        D_1F800014_h6084 += 0x18;
        SetDrawMove_h5FDC_h6084(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h6084(ot, m);
        {
            Stp_h5FDC_h6084 *s = (Stp_h5FDC_h6084 *)D_1F800014_h6084;
            D_1F800014_h6084 += sizeof(Stp_h5FDC_h6084);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h6084(ot, s);
        }
    }
}

s32 func_80029C94_b228(s32 *) asm("func_80029C94");
s32 func_800B409C_b228() asm("func_800B409C");
extern s32 D_801C6334_b228 asm("D_801C6334");

void func_801C62F0(void) {
    func_80029C94_b228(&D_801C6334_b228);
    func_800B409C_b228();
}
