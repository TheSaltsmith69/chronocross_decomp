#include "common.h"

s32 func_8002CEB4(s32, s32);
void func_801C5E9C(void);
void func_801C6260(void);
void func_801C6274(void);

/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5E9C();
        break;
    case 1:
        func_801C6260();
        break;
    case 2:
        func_801C6274();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { u8 p[0x18]; u16 f; } Pd_h5E9C;
Pd_h5E9C *func_8003099C_h5E9C(s32) asm("func_8003099C");
extern Pd_h5E9C *D_801C62AC_h5E9C asm("D_801C62AC");
extern s32 D_801C627C_h5E9C asm("D_801C627C");
extern s16 D_801C6284_h5E9C asm("D_801C6284");
void func_801C6158_h5E9C() asm("func_801C6158");
void func_8002E5B8_h5E9C() asm("func_8002E5B8");
void func_801C5E9C(void) {
    D_801C627C_h5E9C = 0;
    D_801C62AC_h5E9C = func_8003099C_h5E9C(0);
    if (D_801C62AC_h5E9C->f & 0x8000) {
        D_801C6284_h5E9C = 0x800;
    }
    func_801C6158_h5E9C();
    func_8002E5B8_h5E9C();
}

typedef struct { s16 x, y, z, w; } Sv_h5EF4;
typedef struct { u8 p[0x14]; s32 w14; } Oi_h5EF4;
typedef struct { u16 h0, h2, h4, h6; } Q_h5EF4;
extern Oi_h5EF4 *func_80041F6C_h5EF4(s32) asm("func_80041F6C");
extern Q_h5EF4 *func_80030814_h5EF4(s32, s32) asm("func_80030814");
extern s16 D_801C6284_h5EF4 asm("D_801C6284");
extern s32 func_80025044_h5EF4(s32) asm("func_80025044");
extern s32 func_80025114_h5EF4(s32) asm("func_80025114");
/* Turn vector 8 of the model by angle D_801C6284_h5EF4. */
void func_801C5EF4(s32 e) {
    Sv_h5EF4 a, b;
    Q_h5EF4 *q = func_80030814_h5EF4(func_80041F6C_h5EF4(e)->w14, 8);

    a.x = q->h2;
    a.y = q->h4;
    a.z = q->h6;
    b.x = (a.z * func_80025044_h5EF4(D_801C6284_h5EF4) + a.x * func_80025114_h5EF4(D_801C6284_h5EF4)) >> 12;
    b.z = (a.z * func_80025114_h5EF4(D_801C6284_h5EF4) - a.x * func_80025044_h5EF4(D_801C6284_h5EF4)) >> 12;
    b.y = a.y;
    q->h2 = b.x;
    q->h4 = b.y;
    q->h6 = b.z;
}

typedef struct { u32 a : 26; u32 f : 1; } U6000_h6000;
typedef struct { u8 pad[0x14]; s32 x14; } S6000_h6000;
typedef struct { u16 x, y, z, w; } H6000_h6000;
extern S6000_h6000 *func_80041F6C_h6000() asm("func_80041F6C");
extern u16 *func_80030814_h6000() asm("func_80030814");
extern u16 D_801C6284_h6000 asm("D_801C6284");
void func_801C6000(s32 a0) {
    H6000_h6000 v;
    U6000_h6000 u;
    u8 *d;
    u8 *s = (u8 *)(func_80030814_h6000(func_80041F6C_h6000(a0)->x14, 6) + 2);
    d = (u8 *)&u;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    if (u.f) {
        u16 *q = func_80030814_h6000(func_80041F6C_h6000(a0)->x14, 0x19);
        v.x = q[1];
        v.y = q[2];
        v.z = q[3];
        v.y += D_801C6284_h6000;
        q[1] = v.x;
        q[2] = v.y;
        q[3] = v.z;
    }
}

/* twin of func_801C7288 */
u8 *func_80030814_b21_b18(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b21_b18() asm("func_80041F6C");
void func_801C60D4(s32 arg0, const u8 *arg1)
{
  u8 *temp_v0;
  temp_v0 = func_80030814_b21_b18(*((s32 *) (((u8 *) func_80041F6C_b21_b18(arg0, arg1)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) arg1));
  *((u16 *) (temp_v0 + 4)) = (u16) (*((u16 *) (arg1 + 2)));
  *((u16 *) (temp_v0 + 6)) = (u16) (*((u16 *) (arg1 + 4)));
}

u8 *func_80030814_b83(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b83() asm("func_80041F6C");

void func_801C6128(void) {
    *(s8 *)((u8 *)(func_80030814_b83(*(s32 *)((u8 *)(func_80041F6C_b83()) + 0x14), 0x39)) + 2) = 0;
}

typedef struct { s16 x, y, z, w; } Sv_h6158;
typedef struct { u8 p[8]; s32 w8; u8 bC; } Oi_h6158;
extern Oi_h6158 *D_8006AF4C_h6158 asm("D_8006AF4C");
extern s16 D_801C6284_h6158 asm("D_801C6284");
extern void *memset_h6158(void *, s32, u32) asm("memset");
extern s32 func_800422E8_h6158(s32, s32, s32, s32) asm("func_800422E8");
extern void func_801C6128_h6158(s32) asm("func_801C6128");
extern void func_801C5EF4_h6158(s32) asm("func_801C5EF4");
extern void func_801C6000_h6158(s32) asm("func_801C6000");
extern Oi_h6158 *func_80041F6C_h6158(s32) asm("func_80041F6C");
extern s32 func_80041F0C_h6158(s32, s32) asm("func_80041F0C");
extern void func_801C60D4_h6158(s32, Sv_h6158 *) asm("func_801C60D4");
void func_801C6158(void) {
    s32 e = 0;
    Sv_h6158 r;

    memset_h6158(&r, 0, 8);
    while ((e = func_800422E8_h6158(e, 0xA, 0, D_8006AF4C_h6158->w8 & 0x3F)) != 0) {
        func_801C6128_h6158(e);
        func_801C5EF4_h6158(e);
        func_801C6000_h6158(e);
    }
    e = 0;
    while ((e = func_800422E8_h6158(e, 0xC, 0, D_8006AF4C_h6158->w8 & 0x3F)) != 0) {
        func_80041F6C_h6158(e)->bC = 0xC;
    }
    e = func_80041F0C_h6158(0xA, 0x74656774);
    if (D_801C6284_h6158 != 0) {
        r.x = -1;
    } else {
        r.x = 1;
    }
    func_801C60D4_h6158(e, &r);
}

extern s32 D_801C627C_c asm("D_801C627C"); extern s16 D_1F800010_c asm("D_1F800010");
void func_801C6260(void) { D_801C627C_c = D_1F800010_c; }

void func_801C6274(void) {
}
