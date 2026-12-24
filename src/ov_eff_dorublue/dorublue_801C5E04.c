#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2, h4, h6; void *w8; s32 wC, w10, w14; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C6314_h5E04() asm("func_801C6314");
extern void func_801C63A4_h5E04() asm("func_801C63A4");
extern void func_801C63AC_h5E04() asm("func_801C63AC");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_8009635C_h5E04(Kz_h5E04 *, s32, s32) asm("func_8009635C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C6244_h5E04() asm("func_801C6244");
extern void func_801C5F9C_h5E04(s32, Ev_h5E04 *) asm("func_801C5F9C");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *b;
    Kz_h5E04 *k;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x59:
        {
        Ac_h5E04 *ac = func_800309D0_h5E04(a->h[5]);

        if (ac != 0) {
            k = ac->m;
            k->h22 = a->u[6];
            k->h2A = a->u[7] + 0x40;
            func_8009635C_h5E04(ac->m, a->h[4], 0x20);
        }
        }
        break;
    case 0x101:
        func_801C5F9C_h5E04(mode, a);
        break;
    case 0x100:
        b = func_800309D0_h5E04(0);
        t = func_8003C630_h5E04(0x18, func_801C6244_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w8 = b;
        t->h4 = a->u[4];
        t->h6 = a->u[5];
        t->wC = a->h[6];
        t->w10 = a->b[14];
        t->w14 = a->b[15];
        break;
    case 0:
        func_801C6314_h5E04();
        break;
    case 1:
        func_801C63A4_h5E04();
        break;
    case 2:
        func_801C63AC_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b12(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FD8_b12() asm("func_801C5FD8");
void func_801C5F9C(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b12(4, func_801C6610_b13_1C5FD8_b12) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h5FD8;
typedef struct { Rect_h5FDC_h5FD8 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h5FD8;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h5FD8;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h5FD8;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h5FD8;
extern s32 D_8007EE0C_h5FD8 asm("D_8007EE0C");
extern u16 D_1F800010_h5FD8 asm("D_1F800010");
extern u8 *D_1F800014_h5FD8 asm("D_1F800014");
void GetDispEnv_h5FDC_h5FD8(DispEnv_h5FDC_h5FD8 *) asm("GetDispEnv");
void func_80033F20_h5FD8(s16 *) asm("func_80033F20");
void func_80011574_h5FD8(void *) asm("func_80011574");
void func_80011554_h5FD8(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h5FD8(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h5FD8(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h5FD8(void *, Rect_h5FDC_h5FD8 *, s32, s32) asm("SetDrawMove");
void func_801C5FD8(s16 *a0) {
    DispEnv_h5FDC_h5FD8 env;
    Rect_h5FDC_h5FD8 rc;
    FT4_h5FDC_h5FD8 *p;
    F4_h5FDC_h5FD8 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h5FD8;
    GetDispEnv_h5FDC_h5FD8(&env);
    a0[0] -= D_1F800010_h5FD8;
    if (a0[0] < 0) {
        func_80033F20_h5FD8(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h5FD8 *)D_1F800014_h5FD8;
        D_1F800014_h5FD8 += sizeof(FT4_h5FDC_h5FD8);
        func_80011574_h5FD8(p);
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
        p->tpage = GetTPage_h5FDC_h5FD8(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h5FD8(ot, p);
        f = (F4_h5FDC_h5FD8 *)D_1F800014_h5FD8;
        D_1F800014_h5FD8 += sizeof(F4_h5FDC_h5FD8);
        func_80011554_h5FD8(f);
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
        AddPrim_h5FDC_h5FD8(ot, f);
        {
            Stp_h5FDC_h5FD8 *s = (Stp_h5FDC_h5FD8 *)D_1F800014_h5FD8;
            D_1F800014_h5FD8 += sizeof(Stp_h5FDC_h5FD8);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h5FD8(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h5FD8;
        D_1F800014_h5FD8 += 0x18;
        SetDrawMove_h5FDC_h5FD8(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h5FD8(ot, m);
        {
            Stp_h5FDC_h5FD8 *s = (Stp_h5FDC_h5FD8 *)D_1F800014_h5FD8;
            D_1F800014_h5FD8 += sizeof(Stp_h5FDC_h5FD8);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h5FD8(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T6244_h6244;
typedef struct { s16 x0, x2, x4, x6; T6244_h6244 **x8; s32 xC, x10, x14; } S6244_h6244;
extern s16 D_1F800010_h6244 asm("D_1F800010");
extern void func_80033F20_h6244() asm("func_80033F20");
extern void func_80096888_h6244() asm("func_80096888");
extern void func_80094140_h6244() asm("func_80094140");
extern void func_80094318_h6244() asm("func_80094318");
extern void func_801C63D0_h6244() asm("func_801C63D0");
void func_801C6244(S6244_h6244 *a0) {
    T6244_h6244 *q = *a0->x8;
    s32 s;
    a0->x0 += D_1F800010_h6244;
    if (a0->x2 < a0->x0) {
        func_80033F20_h6244(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h6244(q);
        func_80094140_h6244(q);
        func_80094318_h6244(q);
        func_801C63D0_h6244(q, s + a0->x6, a0->x6, a0->xC, a0->x10, a0->x14);
    }
}

s32 func_80029C68_b109(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b109() asm("func_8002E5B8");
u8 **func_800309D0_b109(s32) asm("func_800309D0");
s32 func_80041F0C_b109(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b109(s32) asm("func_80041F6C");
extern s32 D_801C7FAC_b109 asm("D_801C7FAC");
extern s32 D_801C7FB0_b109 asm("D_801C7FB0");
extern s32 D_801C7FB4_b109 asm("D_801C7FB4");

void func_801C6314(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b109(&D_801C7FB4_b109);
    func_8002E5B8_b109();
    temp_v0 = func_80041F0C_b109(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C7FAC_b109 = func_80041F6C_b109(temp_v0);
    }
    temp_v0_2 = func_80041F0C_b109(0xA, 0x3165696B);
    if (temp_v0_2 != 0) {
        D_801C7FB0_b109 = func_80041F6C_b109(temp_v0_2);
    }
    *(s16 *)((u8 *)(*func_800309D0_b109(0)) + 0x146) = 8;
}

void func_801C63A4(void) {
}

s32 func_80029C94_b110(s32 *) asm("func_80029C94");
extern s32 D_801C7FB4_b110 asm("D_801C7FB4");

void func_801C63AC(void) {
    func_80029C94_b110(&D_801C7FB4_b110);
}

#define gte_ldv3_h63D0(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h63D0() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h63D0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_nclip_h63D0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h63D0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy3_h63D0(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h63D0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h63D0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h63D0() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h63D0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_avsz4_h63D0() __asm__ volatile ("nop; nop; avsz4")
typedef struct { s16 vx, vy, vz, pad; } Sv_h63D0;
typedef struct { s32 vx, vy, vz, pad; } Vc_h63D0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h63D0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 x1, y1; s16 x2, y2; s16 x3, y3; } F4_h63D0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } Gt_h63D0;
typedef struct { u8 u0, v0, u1, v1, u2, v2; s16 i2, i0, i1; } T3_h63D0;
typedef struct { u32 c; s16 i0, i1, i2, i3; } T4_h63D0;
typedef struct { u8 u0, v0, u1, v1, u2, v2, u3, v3; s16 i0, i1, i2, i3; } T5_h63D0;
typedef struct { u8 p[4]; s32 *w4; } Md_h63D0;
typedef struct { Md_h63D0 *w0; u8 p[0x28]; u8 r2C, g2D, b2E; u8 p2F[0x45]; u16 h74, h76, h78, h7A, h7C, h7E; u8 p80[4]; s32 x84, x88, x8C; u8 p90[0x14]; s16 hA4[4]; u8 pAC[0x116]; s16 h1C2; } Ob_h63D0;
extern s32 D_800A125C_h63D0 asm("D_800A125C");
extern Sv_h63D0 *D_800A123C_h63D0 asm("D_800A123C");
extern s32 D_800A1204_h63D0 asm("D_800A1204");
extern u32 *D_8007EE0C_h63D0 asm("D_8007EE0C");
extern Mt_h63D0 *D_8007ED6C_h63D0 asm("D_8007ED6C");
extern u8 *D_1F800014_h63D0 asm("D_1F800014");
extern Sv_h63D0 *func_8003D8F4_h63D0(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h63D0(Sv_h63D0 *) asm("func_8003D504");
extern void func_80098BFC_h63D0(Ob_h63D0 *, Sv_h63D0 **) asm("func_80098BFC");
extern void func_80031AC0_h63D0(Mt_h63D0 *, s32, s32) asm("func_80031AC0");
extern void SetRotMatrix_h63D0(Mt_h63D0 *) asm("SetRotMatrix");
extern void SetTransMatrix_h63D0(Mt_h63D0 *) asm("SetTransMatrix");
extern void func_8009583C_h63D0(Ob_h63D0 *, s32, u32 **) asm("func_8009583C");
extern void func_80011534_h63D0(void *) asm("func_80011534");
extern void func_800114D4_h63D0(void *) asm("func_800114D4");
extern void func_80011554_h63D0(void *) asm("func_80011554");
extern void func_800115B4_h63D0(void *) asm("func_800115B4");
extern void func_80011474_h63D0(void *, s32) asm("func_80011474");
extern void func_800114A4_h63D0(void *, s32) asm("func_800114A4");
extern void Square0_h63D0(Vc_h63D0 *, Vc_h63D0 *) asm("Square0");
extern s32 SquareRoot0_h63D0(s32) asm("SquareRoot0");
extern void AddPrim_h63D0(void *, void *) asm("AddPrim");
extern s32 rand_h63D0(void) asm("rand");
typedef struct { s32 x, y, z; } Lo_h63D0;
extern s32 func_80026404_h63D0(Mt_h63D0 *, Vc_h63D0 *) asm("func_80026404");
extern s32 RotMatrix_h63D0(void *, Mt_h63D0 *) asm("RotMatrix");
extern s32 CompMatrix_h63D0(Mt_h63D0 *, Mt_h63D0 *, Mt_h63D0 *) asm("CompMatrix");
extern s16 D_1F800010_h63D0 asm("D_1F800010");
extern Lo_h63D0 *func_8003B2B0_h63D0(s32) asm("func_8003B2B0");
extern Lo_h63D0 *func_80034024_h63D0(s32) asm("func_80034024");
typedef struct { u32 w[10]; } G3_h63D0;
typedef struct { u32 w[13]; } G4_h63D0;
extern s32 D_801C7FAC_h63D0 asm("D_801C7FAC");
extern s32 D_801C7FB0_h63D0 asm("D_801C7FB0");
/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void func_801C63D0(Ob_h63D0 *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds) {
    Sv_h63D0 buf[32];
    Mt_h63D0 m;
    Vc_h63D0 d, c, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    Sv_h63D0 *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    s32 n, r, k;
    Sv_h63D0 *v0, *v1, *v2, *v3, *t;
    Gt_h63D0 *pk, *pk2;
    s32 l;
    F4_h63D0 *pf;
    T3_h63D0 *q3;
    T4_h63D0 *q4;
    T5_h63D0 *q5;

    pts = func_8003D8F4_h63D0(D_800A125C_h63D0 * 8, 1, 1);
    o->h7E |= 1;
    func_80098BFC_h63D0(o, &D_800A123C_h63D0);
    d.vx = o->x84 >> 12;
    d.vy = o->x88 >> 12;
    d.vz = o->x8C >> 12;
    RotMatrix_h63D0(&o->hA4, &m);
    func_80026404_h63D0(&m, &d);
    CompMatrix_h63D0(D_8007ED6C_h63D0, &m, &m);
    c.vx = d.vx;
    c.vy = d.vy;
    c.vz = d.vz;
    c.vy = yofs;
    SetRotMatrix_h63D0(&m);
    SetTransMatrix_h63D0(&m);
    SetRotMatrix_h63D0(D_8007ED6C_h63D0);
    SetTransMatrix_h63D0(D_8007ED6C_h63D0);
    cnt = 0;
    num = *o->w0->w4;
    tp = o->h74;
    cl = o->h76;
    i = 0;
    if (num > 0) {
        do { /* FAKE: only steers register allocation */
            func_8009583C_h63D0(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3_h63D0 *)*p++;
                    while (--n != -1) {
                        pk = (void *)D_1F800014_h63D0;
                        D_1F800014_h63D0 += 0x28;
                        func_80011534_h63D0(pk);
                        if (q3->i0 >= 0) {
                            v0 = &D_800A123C_h63D0[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &D_800A123C_h63D0[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &D_800A123C_h63D0[q3->i2 / 8];
                        } else {
                            v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h63D0(v0, v1, v2);
                        gte_rtpt_h63D0();
                        gte_stflg_h63D0(&flg);
                        gte_nclip_h63D0();
                        gte_stopz_h63D0(&opz);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_h63D0(&pk->x0, &pk->x1, &pk->x2);
                            gte_stszotz_h63D0(&otz);
                            otz >>= D_800A1204_h63D0;
                            d.vx = v0->vx - c.vx;
                            d.vy = v0->vy - c.vy;
                            d.vz = v0->vz - c.vz;
                            Square0_h63D0(&d, &d);
                            k = SquareRoot0_h63D0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r0 = k;
                            pk->g0 = k;
                            pk->b0 = k;
                            d.vx = v1->vx - c.vx;
                            d.vy = v1->vy - c.vy;
                            d.vz = v1->vz - c.vz;
                            Square0_h63D0(&d, &d);
                            k = SquareRoot0_h63D0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r1 = k;
                            pk->g1 = k;
                            pk->b1 = k;
                            d.vx = v2->vx - c.vx;
                            d.vy = v2->vy - c.vy;
                            d.vz = v2->vz - c.vz;
                            Square0_h63D0(&d, &d);
                            k = SquareRoot0_h63D0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r2 = k;
                            pk->g2 = k;
                            pk->b2 = k;
                            pk->u0 = q3->u0;
                            pk->u1 = q3->u1;
                            pk->u2 = q3->u2;
                            pk->v0 = q3->v0;
                            pk->v1 = q3->v1;
                            pk->v2 = q3->v2;
                            pk->tpage = tp;
                            pk->clut = cl;
                            if (q3->i0 & 1) {
                                pk->clut = cl + 0x40;
                            }
                            if (q3->i1 & 1) {
                                pk->tpage++;
                            }
                            pk->tpage = (pk->tpage & 0xFF9F) | 0x20;
                            if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0) {
                                if (pk->r0 == 0x80) {
                                    AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pk);
                                } else {
                                    func_80011474_h63D0(pk, 1);
                                    pk2 = (void *)D_1F800014_h63D0;
                                    D_1F800014_h63D0 += 0x34;
                                    *(G3_h63D0 *)pk2 = *(G3_h63D0 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->h7A;
                                    AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pk);
                                    AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pk2);
                                    if (pk->r0 < 0x40) {
                                        t = &pts[cnt];
                                        t->vx = 0;
                                        t->vy = 0;
                                        t->vz = 0;
                                        t->vx += v0->vx;
                                        t->vy += v0->vy;
                                        t->vz += v0->vz;
                                        t->vx += v1->vx;
                                        t->vy += v1->vy;
                                        t->vz += v1->vz;
                                        t->vx += v2->vx;
                                        t->vy += v2->vy;
                                        t->vz += v2->vz;
                                        cnt++;
                                        t->vx /= 3;
                                        t->vy /= 3;
                                        t->vz /= 3;
                                    }
                                }
                            }
                        }
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4_h63D0 *)*p++;
                    while (--n != -1) {
                        pf = (void *)D_1F800014_h63D0;
                        D_1F800014_h63D0 += 0x14;
                        func_800114D4_h63D0(pf);
                        func_80011474_h63D0(pf, 0);
                        func_800114A4_h63D0(pf, 1);
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h63D0[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h63D0[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h63D0[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h63D0(v0, v1, v2);
                        gte_rtpt_h63D0();
                        gte_stflg_h63D0(&flg);
                        gte_nclip_h63D0();
                        gte_stopz_h63D0(&opz);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_h63D0(&pf->x0, &pf->x1, &pf->x2);
                            gte_stszotz_h63D0(&otz);
                            otz >>= D_800A1204_h63D0;
                            AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    p++;
                    q4 = (T4_h63D0 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h63D0[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h63D0[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h63D0[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &D_800A123C_h63D0[q4->i3 / 8];
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pf = (void *)D_1F800014_h63D0;
                        D_1F800014_h63D0 += 0x18;
                        func_80011554_h63D0(pf);
                        func_80011474_h63D0(pf, 0);
                        func_800114A4_h63D0(pf, 1);
                        gte_ldv3_h63D0(v0, v1, v2);
                        gte_rtpt_h63D0();
                        gte_stflg_h63D0(&flg);
                        gte_nclip_h63D0();
                        gte_stopz_h63D0(&opz);
                        gte_stsxy3_h63D0(&pf->x0, &pf->x1, &pf->x2);
                        gte_ldv0_h63D0(v3);
                        gte_rtps_h63D0();
                        gte_nclip_h63D0();
                        gte_stopz_h63D0(&opz2);
                        gte_stsxy_h63D0(&pf->x3);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                        (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                        (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                        if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                            gte_avsz4_h63D0();
                            gte_stszotz_h63D0(&otz);
                            otz >>= D_800A1204_h63D0;
                            AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    p++;
                    q5 = (T5_h63D0 *)*p++;
                    while (--n != -1) {
                        if (q5->i0 >= 0) {
                            v0 = &D_800A123C_h63D0[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &D_800A123C_h63D0[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &D_800A123C_h63D0[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &D_800A123C_h63D0[q5->i3 / 8];
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pk = (void *)D_1F800014_h63D0;
                        D_1F800014_h63D0 += 0x34;
                        func_800115B4_h63D0(pk);
                        gte_ldv3_h63D0(v0, v1, v2);
                        gte_rtpt_h63D0();
                        gte_stflg_h63D0(&flg);
                        gte_nclip_h63D0();
                        gte_stopz_h63D0(&opz);
                        gte_stsxy3_h63D0(&pk->x0, &pk->x1, &pk->x2);
                        gte_ldv0_h63D0(v3);
                        gte_rtps_h63D0();
                        gte_nclip_h63D0();
                        gte_stopz_h63D0(&opz2);
                        gte_stsxy_h63D0(&pk->x3);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                        (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                        (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                        if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                            gte_avsz4_h63D0();
                            gte_stszotz_h63D0(&otz);
                            otz >>= D_800A1204_h63D0;
                            d2.vx = v0->vx - c.vx;
                            d2.vy = v0->vy - c.vy;
                            d2.vz = v0->vz - c.vz;
                            Square0_h63D0(&d2, &d2);
                            k = SquareRoot0_h63D0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r0 = k;
                            pk->g0 = k;
                            pk->b0 = k;
                            d2.vx = v1->vx - c.vx;
                            d2.vy = v1->vy - c.vy;
                            d2.vz = v1->vz - c.vz;
                            Square0_h63D0(&d2, &d2);
                            k = SquareRoot0_h63D0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r1 = k;
                            pk->g1 = k;
                            pk->b1 = k;
                            d2.vx = v2->vx - c.vx;
                            d2.vy = v2->vy - c.vy;
                            d2.vz = v2->vz - c.vz;
                            Square0_h63D0(&d2, &d2);
                            k = SquareRoot0_h63D0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r2 = k;
                            pk->g2 = k;
                            pk->b2 = k;
                            d2.vx = v3->vx - c.vx;
                            d2.vy = v3->vy - c.vy;
                            d2.vz = v3->vz - c.vz;
                            Square0_h63D0(&d2, &d2);
                            k = SquareRoot0_h63D0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r3 = k;
                            pk->g3 = k;
                            pk->b3 = k;
                            pk->u0 = q5->u0;
                            pk->u1 = q5->u1;
                            pk->u2 = q5->u2;
                            pk->u3 = q5->u3;
                            pk->v0 = q5->v0;
                            pk->v1 = q5->v1;
                            pk->v2 = q5->v2;
                            pk->v3 = q5->v3;
                            pk->tpage = tp;
                            pk->clut = cl;
                            if (q5->i0 & 1) {
                                pk->clut = cl + 0x40;
                            }
                            if (q5->i1 & 1) {
                                pk->tpage++;
                            }
                            pk->tpage = (pk->tpage & 0xFF9F) | 0x20;
                            if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0 || pk->r3 != 0) {
                                if (pk->r0 == 0x80) {
                                    AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pk);
                                } else {
                                    func_80011474_h63D0(pk, 1);
                                    pk2 = (void *)D_1F800014_h63D0;
                                    D_1F800014_h63D0 += 0x34;
                                    *(G4_h63D0 *)pk2 = *(G4_h63D0 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->h7A;
                                    AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pk);
                                    AddPrim_h63D0(&D_8007EE0C_h63D0[otz], pk2);
                                    if (pk->r0 < 0x40) {
                                        t = &pts[cnt];
                                        t->vx = 0;
                                        t->vy = 0;
                                        t->vz = 0;
                                        t->vx += v0->vx;
                                        t->vy += v0->vy;
                                        t->vz += v0->vz;
                                        t->vx += v1->vx;
                                        t->vy += v1->vy;
                                        t->vz += v1->vz;
                                        t->vx += v2->vx;
                                        t->vy += v2->vy;
                                        t->vz += v2->vz;
                                        t->vx += v3->vx;
                                        t->vy += v3->vy;
                                        t->vz += v3->vz;
                                        cnt++;
                                        t->vx /= 4;
                                        t->vy /= 4;
                                        t->vz /= 4;
                                    }
                                }
                            }
                        }
                        q5++;
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (D_801C7FAC_h63D0 != 0) {
        for (l = 0; l != rate * D_1F800010_h63D0; l++) {
            k = rand_h63D0() % cnt;
            if (cnt != 0) {
                Lo_h63D0 *e;
                t = &pts[k];
                e = func_80034024_h63D0(D_801C7FAC_h63D0);
                if (e != 0) {
                    e->x = t->vx << 16;
                    e->y = t->vy << 16;
                    e->z = t->vz << 16;
                }
                if (D_801C7FB0_h63D0 != 0) {
                    if (rand_h63D0() % (odds + 1) == 0) {
                        e = func_80034024_h63D0(D_801C7FB0_h63D0);
                        if (e != 0) {
                            e->x = t->vx << 16;
                            e->y = t->vy << 16;
                            e->z = t->vz << 16;
                        }
                    }
                }
            }
        }
    }
    func_8003D504_h63D0(pts);
}
