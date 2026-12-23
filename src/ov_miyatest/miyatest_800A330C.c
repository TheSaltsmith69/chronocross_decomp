#include "common.h"

void func_800A330C(void) {
}

typedef struct { s16 x, y, z, w; } S4_h3314;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s32 xy0, xy1; } Ln_h3314;
extern struct { s32 v; } D_8007ED6C_h3314 asm("D_8007ED6C");
extern void SetRotMatrix_h3314(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h3314(s32) asm("SetTransMatrix");
extern void func_800116B4_h3314(void *) asm("func_800116B4");
extern void func_80011474_h3314(void *, s32) asm("func_80011474");
extern void RotTransPers3_h3314(S4_h3314 *, S4_h3314 *, S4_h3314 *, s32 *, s32 *, s32 *, s32 *, s32 *) asm("RotTransPers3");
extern u8 *D_8007EE0C_h3314 asm("D_8007EE0C");
extern void AddPrim_h3314(void *, void *) asm("AddPrim");
extern Ln_h3314 *D_1F800014_h3314 asm("D_1F800014");
void func_800A3314(void) {
    S4_h3314 a, b;
    s32 c, d, e;
    s32 i, j;
    Ln_h3314 *p;
    s16 y = 0;
    s16 z = -0x4000;
    s16 x = -0x4000;

    SetRotMatrix_h3314(D_8007ED6C_h3314.v);
    SetTransMatrix_h3314(D_8007ED6C_h3314.v);
    for (i = 0; i != 32; i++) {
        for (j = 0; j != 8; j++) {
            a.z = z + j * 0x1000;
            p = D_1F800014_h3314;
            D_1F800014_h3314 = p + 1;
            a.x = x + i * 0x400;
            a.y = y;
            b.x = x + i * 0x400;
            b.y = y;
            b.z = z + (j + 1) * 0x1000;
            func_800116B4_h3314(p);
            func_80011474_h3314(p, 0);
            p->r0 = 0x60;
            p->g0 = 0x60;
            p->b0 = 0x60;
            RotTransPers3_h3314(&a, &b, &a, &p->xy0, &p->xy1, &c, &d, &e);
            AddPrim_h3314(D_8007EE0C_h3314 + 0x3FF8, p);
        }
    }
    for (i = 0; i != 32; i++) {
        for (j = 0; j != 8; j++) {
            a.x = x + j * 0x1000;
            p = D_1F800014_h3314;
            D_1F800014_h3314 = p + 1;
            a.y = y;
            a.z = z + i * 0x400;
            b.x = x + (j + 1) * 0x1000;
            b.y = y;
            b.z = z + i * 0x400;
            func_800116B4_h3314(p);
            func_80011474_h3314(p, 0);
            p->r0 = 0x60;
            p->g0 = 0x60;
            p->b0 = 0x60;
            RotTransPers3_h3314(&a, &b, &a, &p->xy0, &p->xy1, &c, &d, &e);
            AddPrim_h3314(D_8007EE0C_h3314 + 0x3FF8, p);
        }
    }
}

/* twin of func_8003DD14 */
void f_3D504_t_0A3314(void) asm("func_800A3314");
void func_800A3534(void) {
    f_3D504_t_0A3314();
}

void func_800A3554(void) {
}

typedef struct { u8 p[0x5C]; u8 d5C[0x14]; u8 b70[8]; u8 b78[1]; } Db_h355C;
extern u8 *D_80086FB4_h355C asm("D_80086FB4");
extern u8 D_8007EE88_h355C[] asm("D_8007EE88");
extern u8 *D_8007EE0C_h355C asm("D_8007EE0C");
extern u8 *D_8007EDFC_h355C asm("D_8007EDFC");
extern void func_800307F8_h355C(void *) asm("func_800307F8");
extern void ClearOTagR_h355C(void *, s32) asm("ClearOTagR");
extern u8 D_8006B43C_h355C asm("D_8006B43C");
extern void func_8003CC2C_h355C(u8) asm("func_8003CC2C");
extern s32 D_8007ED6C_h355C asm("D_8007ED6C");
extern void func_80032FAC_h355C(s32) asm("func_80032FAC");
extern void func_8003E444_h355C(void) asm("func_8003E444");
extern void func_800A3534_h355C(void) asm("func_800A3534");
extern s32 VSync_h355C(s32) asm("VSync");
extern s32 DrawSync_h355C(s32) asm("DrawSync");
extern s16 D_8007EDF8_h355C asm("D_8007EDF8");
extern s16 D_8007EDFA_h355C asm("D_8007EDFA");
extern s8 D_8006B396_h355C asm("D_8006B396");
extern void PutDispEnv_h355C(void *) asm("PutDispEnv");
extern void PutDrawEnv_h355C(void *) asm("PutDrawEnv");
extern void DrawOTag_h355C(void *) asm("DrawOTag");
void func_800A355C(void) {
    s32 n;
    u8 *o = D_80086FB4_h355C;
    u8 *p = D_8007EE88_h355C;

    if (o == p) {
        p += 0x4090;
    }
    D_80086FB4_h355C = p;
    D_8007EDFC_h355C = D_8007EE0C_h355C = p + 0x70;
    func_800307F8_h355C(p + 0x78);
    D_8007EDFC_h355C = D_80086FB4_h355C + 0x4070;
    func_800307F8_h355C(D_80086FB4_h355C + 0x4078);
    ClearOTagR_h355C(D_8007EE0C_h355C, 0x1000);
    ClearOTagR_h355C(D_8007EDFC_h355C, 8);
    D_8006B43C_h355C = 1 - D_8006B43C_h355C;
    func_8003CC2C_h355C(D_8006B43C_h355C);
    func_80032FAC_h355C(D_8007ED6C_h355C);
    func_8003E444_h355C();
    asm("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(0x1F8003FC) : "t0", "memory");
    func_800A3534_h355C();
    asm("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory");
    D_8007EDF8_h355C = VSync_h355C(1);
    DrawSync_h355C(0);
    D_8007EDFA_h355C = VSync_h355C(1);
    if (D_8006B396_h355C > 10) {
        D_8006B396_h355C = 10;
    }
    n = D_8006B396_h355C;
    if (n == 0) {
        VSync_h355C(0);
    } else {
        VSync_h355C(n + 1);
    }
    ;
    PutDispEnv_h355C(D_80086FB4_h355C + 0x5C);
    PutDrawEnv_h355C(D_80086FB4_h355C);
    DrawOTag_h355C(D_80086FB4_h355C + 0x406C);
    DrawOTag_h355C(D_80086FB4_h355C + 0x408C);
}

typedef struct { s16 x, y, w, h; } Rc_h36E0;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_h36E0;
typedef struct { Rc_h36E0 a, b; s32 c; } De_h36E0;
typedef struct { u8 p[0x14]; F4_h36E0 *w14; } Sc1_h36E0;
extern void GetDispEnv_h36E0(De_h36E0 *) asm("GetDispEnv");
extern u8 *D_1F800014_h36E0 asm("D_1F800014");
extern void func_80011574_h36E0(void *) asm("func_80011574");
extern void func_800114A4_h36E0(void *, s32) asm("func_800114A4");
extern u16 GetTPage_h36E0(s32, s32, s32, s32) asm("GetTPage");
extern u8 *D_8007EE0C_h36E0 asm("D_8007EE0C");
extern void AddPrim_h36E0(void *, void *) asm("AddPrim");
void func_800A36E0(void) {
    De_h36E0 e;
    Rc_h36E0 r;
    s32 n, w, h;
    s32 i, j;

    GetDispEnv_h36E0(&e);
    r = e.a;
    n = 0x40;
    w = r.w;
    h = r.h;
    for (i = 0; i < w / n; i++) {
        for (j = 0; j < h / n; j++) {
            F4_h36E0 *p = (F4_h36E0 *)D_1F800014_h36E0;
            s32 x = i * n;
            s32 y = j * n;
            D_1F800014_h36E0 = (u8 *)(p + 1);
            func_80011574_h36E0(p);
            func_800114A4_h36E0(p, 0);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->code |= 2;
            p->u0 = (r.x + x) & 0x3F;
            p->v0 = r.y + y;
            p->u1 = ((r.x + x) & 0x3F) + n;
            p->v1 = r.y + y;
            p->u2 = (r.x + x) & 0x3F;
            p->v2 = r.y + y + n;
            p->u3 = ((r.x + x) & 0x3F) + n;
            p->v3 = r.y + y + n;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + n;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + n;
            p->x3 = x + n;
            p->y3 = y + n;
            p->tpage = GetTPage_h36E0(2, 3, r.x + x, r.y);
            AddPrim_h36E0(D_8007EE0C_h36E0, p);
        }
    }
}

typedef struct { u8 p[0x16]; u8 dtd, dfe, isbg, r, g, b; u8 p1[0x40]; } De_h392C;
typedef struct { s16 dx, dy, dw, dh, sx, sy, sw, sh; u8 p[4]; } Di_h392C;
typedef struct { De_h392C draw; Di_h392C disp; u8 ot[0x4020]; } Db_h392C;
extern Db_h392C D_8007EE88_h392C[] asm("D_8007EE88");
extern void func_80026784_h392C(s32, s32) asm("func_80026784");
extern void func_80033074_h392C(s32) asm("func_80033074");
extern void SetDefDispEnv_h392C(Di_h392C *, s32, s32, s32, s32) asm("SetDefDispEnv");
extern void SetDefDrawEnv_h392C(De_h392C *, s32, s32, s32, s32) asm("SetDefDrawEnv");
void func_800A392C(void) {
    Db_h392C *p, *q;

    func_80026784_h392C(0xA0, 0x70);
    func_80033074_h392C(0x200);
    SetDefDispEnv_h392C(&D_8007EE88_h392C[0].disp, 0x140, 0, 0x140, 0xE0);
    q = &D_8007EE88_h392C[1];
    SetDefDrawEnv_h392C(&q->draw, 0x140, 0, 0x140, 0xE0);
    p = &D_8007EE88_h392C[0];
    SetDefDrawEnv_h392C(&p->draw, 0, 0, 0x140, 0xE0);
    SetDefDispEnv_h392C(&D_8007EE88_h392C[1].disp, 0, 0, 0x140, 0xE0);
    p->draw.isbg = 1;
    p->draw.dtd = 1;
    p->draw.r = 0x3C;
    p->draw.g = 0x78;
    p->draw.b = 0x78;
    p->disp.sx = 0;
    p->disp.sy = 0xA;
    p->disp.sw = 0x100;
    p->disp.sh = 0xD8;
    q->draw.isbg = 1;
    q->draw.dtd = 1;
    q->draw.r = 0x3C;
    q->draw.g = 0x78;
    q->draw.b = 0x78;
    q->disp.sx = 0;
    q->disp.sy = 0xA;
    q->disp.sw = 0x100;
    q->disp.sh = 0xD8;
}

typedef struct { u8 pad[0x16]; u8 x16, x17, x18, x19, x1A, x1B; u8 pad2[0x48]; s16 x64, x66, x68, x6A; } S3A48_h3A48;
extern void SetDispMask_h3A48() asm("SetDispMask");
extern void func_800A355C_h3A48() asm("func_800A355C");
void func_800A3A48(void) {
    s32 pad[2];
    SetDispMask_h3A48(1);
    while (1) {
        func_800A355C_h3A48();
    }
}
void func_800A3A68(S3A48_h3A48 *a0) {
    a0->x18 = 1;
    a0->x16 = 1;
    a0->x19 = 0x3C;
    a0->x1A = 0x78;
    a0->x1B = 0x78;
    a0->x64 = 0;
    a0->x66 = 0xA;
    a0->x68 = 0x100;
    a0->x6A = 0xD8;
}

extern void SetDispMask_h3AA8() asm("SetDispMask");
extern void func_800A355C_h3AA8() asm("func_800A355C");
extern void func_800A392C_h3AA8() asm("func_800A392C");
extern void func_800A3B08_h3AA8() asm("func_800A3B08");
extern void func_800307CC_h3AA8() asm("func_800307CC");
extern void func_8003CB78_h3AA8() asm("func_8003CB78");
extern void func_8003B13C_h3AA8() asm("func_8003B13C");
extern u8 D_1F800000_h3AA8 asm("D_1F800000");
void func_800A3AA8(void) {
    s32 pad[2];
    func_800A392C_h3AA8();
    func_800A3B08_h3AA8();
    func_800307CC_h3AA8(0);
    D_1F800000_h3AA8 = 6;
    func_8003CB78_h3AA8(0x3A980, 0);
    func_8003B13C_h3AA8(0x10000, 0);
    SetDispMask_h3AA8(1);
    while (1) {
        func_800A355C_h3AA8();
    }
}

/* twin of func_8003DD14 */
void f_3D504_t_0A3554(void) asm("func_800A3554");
void func_800A3B08(void) {
    f_3D504_t_0A3554();
}
