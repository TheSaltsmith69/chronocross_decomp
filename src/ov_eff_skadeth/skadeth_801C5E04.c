#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2, h4, h6; void *w8; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C62B0_h5E04() asm("func_801C62B0");
extern void func_801C6304_h5E04() asm("func_801C6304");
extern void func_801C630C_h5E04() asm("func_801C630C");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Ac_h5E04 *func_8003099C_h5E04(s32) asm("func_8003099C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C61E8_h5E04() asm("func_801C61E8");
extern void func_801C7BF4_h5E04(Kz_h5E04 *, s32) asm("func_801C7BF4");
extern void func_801C5F40_h5E04(s32, Ev_h5E04 *) asm("func_801C5F40");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *ac;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x102:
        func_801C7BF4_h5E04(func_8003099C_h5E04(0)->m, a->w[2]);
        break;
    case 0x101:
        func_801C5F40_h5E04(mode, a);
        break;
    case 0x100:
        ac = func_800309D0_h5E04(0);
        t = func_8003C630_h5E04(0xC, func_801C61E8_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w8 = ac;
        t->h4 = a->u[4];
        t->h6 = a->u[5];
        break;
    case 0:
        func_801C62B0_h5E04();
        break;
    case 1:
        func_801C6304_h5E04();
        break;
    case 2:
        func_801C630C_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

u16 *func_8003C630_b6(s32, s32 *) asm("func_8003C630");
void func_801C5F7C_b6() asm("func_801C5F7C");
void func_801C5F40(s32 arg0, u8 *arg1)
{
  *func_8003C630_b6(4, func_801C5F7C_b6) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h5F7C;
typedef struct { Rect_h5FDC_h5F7C disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h5F7C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h5F7C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h5F7C;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h5F7C;
extern s32 D_8007EE0C_h5F7C asm("D_8007EE0C");
extern u16 D_1F800010_h5F7C asm("D_1F800010");
extern u8 *D_1F800014_h5F7C asm("D_1F800014");
void GetDispEnv_h5FDC_h5F7C(DispEnv_h5FDC_h5F7C *) asm("GetDispEnv");
void func_80033F20_h5F7C(s16 *) asm("func_80033F20");
void func_80011574_h5F7C(void *) asm("func_80011574");
void func_80011554_h5F7C(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h5F7C(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h5F7C(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h5F7C(void *, Rect_h5FDC_h5F7C *, s32, s32) asm("SetDrawMove");
void func_801C5F7C(s16 *a0) {
    DispEnv_h5FDC_h5F7C env;
    Rect_h5FDC_h5F7C rc;
    FT4_h5FDC_h5F7C *p;
    F4_h5FDC_h5F7C *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h5F7C;
    GetDispEnv_h5FDC_h5F7C(&env);
    a0[0] -= D_1F800010_h5F7C;
    if (a0[0] < 0) {
        func_80033F20_h5F7C(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h5F7C *)D_1F800014_h5F7C;
        D_1F800014_h5F7C += sizeof(FT4_h5FDC_h5F7C);
        func_80011574_h5F7C(p);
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
        p->tpage = GetTPage_h5FDC_h5F7C(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F7C(ot, p);
        f = (F4_h5FDC_h5F7C *)D_1F800014_h5F7C;
        D_1F800014_h5F7C += sizeof(F4_h5FDC_h5F7C);
        func_80011554_h5F7C(f);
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
        AddPrim_h5FDC_h5F7C(ot, f);
        {
            Stp_h5FDC_h5F7C *s = (Stp_h5FDC_h5F7C *)D_1F800014_h5F7C;
            D_1F800014_h5F7C += sizeof(Stp_h5FDC_h5F7C);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F7C(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h5F7C;
        D_1F800014_h5F7C += 0x18;
        SetDrawMove_h5FDC_h5F7C(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F7C(ot, m);
        {
            Stp_h5FDC_h5F7C *s = (Stp_h5FDC_h5F7C *)D_1F800014_h5F7C;
            D_1F800014_h5F7C += sizeof(Stp_h5FDC_h5F7C);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F7C(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T61E8_h61E8;
typedef struct { s16 x0, x2, x4, x6; T61E8_h61E8 **x8; } S61E8_h61E8;
extern s16 D_1F800010_h61E8 asm("D_1F800010");
extern void func_80033F20_h61E8() asm("func_80033F20");
extern void func_80096888_h61E8() asm("func_80096888");
extern void func_80094140_h61E8() asm("func_80094140");
extern void func_80094318_h61E8() asm("func_80094318");
extern void func_801C6330_h61E8() asm("func_801C6330");
void func_801C61E8(S61E8_h61E8 *a0) {
    T61E8_h61E8 *q = *a0->x8;
    s32 s;
    a0->x0 += D_1F800010_h61E8;
    if (a0->x2 < a0->x0) {
        q->x7E &= 0xFFFE;
        func_80033F20_h61E8(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h61E8(q);
        func_80094140_h61E8(q);
        func_80094318_h61E8(q);
        func_801C6330_h61E8(q, s + a0->x6, a0->x6);
    }
}

s32 func_80029C68_b199(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b199() asm("func_8002E5B8");
s32 func_80041F0C_b199(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b199(s32) asm("func_80041F6C");
extern s32 D_801C8B38_b199 asm("D_801C8B38");
extern s32 D_801C8B3C_b199 asm("D_801C8B3C");

void func_801C62B0(void) {
    s32 temp_v0;

    func_80029C68_b199(&D_801C8B3C_b199);
    func_8002E5B8_b199();
    temp_v0 = func_80041F0C_b199(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C8B38_b199 = func_80041F6C_b199(temp_v0);
    }
}

void func_801C6304(void) {
}

s32 func_80029C94_b200(s32 *) asm("func_80029C94");
extern s32 D_801C8B3C_b200 asm("D_801C8B3C");

void func_801C630C(void) {
    func_80029C94_b200(&D_801C8B3C_b200);
}

#define gte_ldv3_h6330(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h6330() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6330(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_nclip_h6330() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h6330(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy3_h6330(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h6330(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h6330(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h6330() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h6330(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_avsz4_h6330() __asm__ volatile ("nop; nop; avsz4")
typedef struct { s16 vx, vy, vz, pad; } Sv_h6330;
typedef struct { s32 vx, vy, vz, pad; } Vc_h6330;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h6330;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 x1, y1; s16 x2, y2; s16 x3, y3; } F4_h6330;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } Gt_h6330;
typedef struct { u8 u0, v0, u1, v1, u2, v2; s16 i2, i0, i1; } T3_h6330;
typedef struct { u32 c; s16 i0, i1, i2, i3; } T4_h6330;
typedef struct { u8 u0, v0, u1, v1, u2, v2, u3, v3; s16 i0, i1, i2, i3; } T5_h6330;
typedef struct { u8 p[4]; s32 *w4; } Md_h6330;
typedef struct { Md_h6330 *w0; u8 p[0x70]; u16 h74, h76; u8 p1[6]; u16 h7E; } Ob_h6330;
extern s32 D_800A125C_h6330 asm("D_800A125C");
extern Sv_h6330 *D_800A123C_h6330 asm("D_800A123C");
extern s32 D_800A1204_h6330 asm("D_800A1204");
extern u32 *D_8007EE0C_h6330 asm("D_8007EE0C");
extern Mt_h6330 *D_8007ED6C_h6330 asm("D_8007ED6C");
extern u8 *D_1F800014_h6330 asm("D_1F800014");
extern Sv_h6330 *func_8003D8F4_h6330(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h6330(Sv_h6330 *) asm("func_8003D504");
extern void func_80098BFC_h6330(Ob_h6330 *, Sv_h6330 **) asm("func_80098BFC");
extern void func_80031AC0_h6330(Mt_h6330 *, s32, s32) asm("func_80031AC0");
extern void SetRotMatrix_h6330(Mt_h6330 *) asm("SetRotMatrix");
extern void SetTransMatrix_h6330(Mt_h6330 *) asm("SetTransMatrix");
extern void func_8009583C_h6330(Ob_h6330 *, s32, u32 **) asm("func_8009583C");
extern void func_80011534_h6330(void *) asm("func_80011534");
extern void func_800114D4_h6330(void *) asm("func_800114D4");
extern void func_80011554_h6330(void *) asm("func_80011554");
extern void func_800115B4_h6330(void *) asm("func_800115B4");
extern void func_80011474_h6330(void *, s32) asm("func_80011474");
extern void func_800114A4_h6330(void *, s32) asm("func_800114A4");
extern void Square0_h6330(Vc_h6330 *, Vc_h6330 *) asm("Square0");
extern s32 SquareRoot0_h6330(s32) asm("SquareRoot0");
extern void AddPrim_h6330(void *, void *) asm("AddPrim");
extern s32 rand_h6330(void) asm("rand");
typedef struct { s32 x, y, z; } Lo_h6330;
extern s32 D_801C8B38_h6330 asm("D_801C8B38");
extern Lo_h6330 *func_8003B2B0_h6330(s32) asm("func_8003B2B0");
/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void func_801C6330(Ob_h6330 *o, s32 near, s32 range) {
    Sv_h6330 buf[32];
    Mt_h6330 m;
    Vc_h6330 d, c, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    Sv_h6330 *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    s32 n, r, k;
    Sv_h6330 *v0, *v1, *v2, *v3, *t;
    Gt_h6330 *pk;
    F4_h6330 *pf;
    T3_h6330 *q3;
    T4_h6330 *q4;
    T5_h6330 *q5;

    pts = func_8003D8F4_h6330(D_800A125C_h6330 * 8, 1, 1);
    o->h7E |= 1;
    func_80098BFC_h6330(o, &D_800A123C_h6330);
    func_80031AC0_h6330(&m, 1, 0xB);
    c.vx = m.t[0];
    c.vy = m.t[1];
    c.vz = m.t[2];
    SetRotMatrix_h6330(&m);
    SetTransMatrix_h6330(&m);
    SetRotMatrix_h6330(D_8007ED6C_h6330);
    SetTransMatrix_h6330(D_8007ED6C_h6330);
    cnt = 0;
    num = *o->w0->w4;
    tp = o->h74;
    cl = o->h76;
    i = 0;
    if (num <= 0) {
        goto end;
    }
    do { /* FAKE: only steers register allocation */
        func_8009583C_h6330(o, i, &hdr);
        p = hdr + 1;
        for (j = 0; j < *hdr; j++) {
            n = *p >> 16;
            r = 0;
            switch (*p & 0xFF) {
            case 0x24: /* textured triangles */
                p++;
                q3 = (T3_h6330 *)*p++;
                while (--n != -1) {
                    pk = (void *)D_1F800014_h6330;
                    D_1F800014_h6330 += 0x28;
                    func_80011534_h6330(pk);
                    if (q3->i0 >= 0) {
                        v0 = &D_800A123C_h6330[(q3->i0 >> 1) / 8];
                    } else {
                        v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q3->i1 >= 0) {
                        v1 = &D_800A123C_h6330[(q3->i1 >> 1) / 8];
                    } else {
                        v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q3->i2 >= 0) {
                        v2 = &D_800A123C_h6330[q3->i2 / 8];
                    } else {
                        v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                    }
                    r += 2;
                    r &= 0x1F;
                    gte_ldv3_h6330(v0, v1, v2);
                    gte_rtpt_h6330();
                    gte_stflg_h6330(&flg);
                    gte_nclip_h6330();
                    gte_stopz_h6330(&opz);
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
                        gte_stsxy3_h6330(&pk->x0, &pk->x1, &pk->x2);
                        gte_stszotz_h6330(&otz);
                        otz >>= D_800A1204_h6330;
                        d.vx = v0->vx - c.vx;
                        d.vy = v0->vy - c.vy;
                        d.vz = v0->vz - c.vz;
                        Square0_h6330(&d, &d);
                        k = SquareRoot0_h6330(d.vx + d.vy + d.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        Square0_h6330(&d, &d);
                        k = SquareRoot0_h6330(d.vx + d.vy + d.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        Square0_h6330(&d, &d);
                        k = SquareRoot0_h6330(d.vx + d.vy + d.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        if (pk->r0 == 0x80) {
                            AddPrim_h6330(&D_8007EE0C_h6330[otz], pk);
                        } else {
                            AddPrim_h6330(&D_8007EE0C_h6330[otz], pk);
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
                    q3++;
                }
                break;
            case 0x20: /* flat triangles */
                p++;
                q4 = (T4_h6330 *)*p++;
                while (--n != -1) {
                    pf = (void *)D_1F800014_h6330;
                    D_1F800014_h6330 += 0x14;
                    func_800114D4_h6330(pf);
                    func_80011474_h6330(pf, 0);
                    func_800114A4_h6330(pf, 1);
                    if (q4->i0 >= 0) {
                        v0 = &D_800A123C_h6330[q4->i0 / 8];
                    } else {
                        v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q4->i1 >= 0) {
                        v1 = &D_800A123C_h6330[q4->i1 / 8];
                    } else {
                        v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q4->i2 >= 0) {
                        v2 = &D_800A123C_h6330[q4->i2 / 8];
                    } else {
                        v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                    }
                    r += 2;
                    r &= 0x1F;
                    gte_ldv3_h6330(v0, v1, v2);
                    gte_rtpt_h6330();
                    gte_stflg_h6330(&flg);
                    gte_nclip_h6330();
                    gte_stopz_h6330(&opz);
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
                        gte_stsxy3_h6330(&pf->x0, &pf->x1, &pf->x2);
                        gte_stszotz_h6330(&otz);
                        otz >>= D_800A1204_h6330;
                        AddPrim_h6330(&D_8007EE0C_h6330[otz], pf);
                    }
                    q4++;
                }
                break;
            case 0x28: /* flat quads */
                n -= 2;
                p++;
                q4 = (T4_h6330 *)*p++;
                while (--n != -1) {
                    if (q4->i0 >= 0) {
                        v0 = &D_800A123C_h6330[q4->i0 / 8];
                    } else {
                        v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q4->i1 >= 0) {
                        v1 = &D_800A123C_h6330[q4->i1 / 8];
                    } else {
                        v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q4->i2 >= 0) {
                        v2 = &D_800A123C_h6330[q4->i2 / 8];
                    } else {
                        v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q4->i3 >= 0) {
                        v3 = &D_800A123C_h6330[q4->i3 / 8];
                    } else {
                        v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    pf = (void *)D_1F800014_h6330;
                    D_1F800014_h6330 += 0x18;
                    func_80011554_h6330(pf);
                    func_80011474_h6330(pf, 0);
                    func_800114A4_h6330(pf, 1);
                    gte_ldv3_h6330(v0, v1, v2);
                    gte_rtpt_h6330();
                    gte_stflg_h6330(&flg);
                    gte_nclip_h6330();
                    gte_stopz_h6330(&opz);
                    gte_stsxy3_h6330(&pf->x0, &pf->x1, &pf->x2);
                    gte_ldv0_h6330(v3);
                    gte_rtps_h6330();
                    gte_nclip_h6330();
                    gte_stopz_h6330(&opz2);
                    gte_stsxy_h6330(&pf->x3);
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
                        gte_avsz4_h6330();
                        gte_stszotz_h6330(&otz);
                        otz >>= D_800A1204_h6330;
                        AddPrim_h6330(&D_8007EE0C_h6330[otz], pf);
                    }
                    q4++;
                }
                break;
            case 0x2C: /* textured quads */
                n -= 2;
                p++;
                q5 = (T5_h6330 *)*p++;
                while (--n != -1) {
                    if (q5->i0 >= 0) {
                        v0 = &D_800A123C_h6330[(q5->i0 >> 1) / 8];
                    } else {
                        v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q5->i1 >= 0) {
                        v1 = &D_800A123C_h6330[(q5->i1 >> 1) / 8];
                    } else {
                        v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q5->i2 >= 0) {
                        v2 = &D_800A123C_h6330[q5->i2 / 8];
                    } else {
                        v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    if (q5->i3 >= 0) {
                        v3 = &D_800A123C_h6330[q5->i3 / 8];
                    } else {
                        v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                    }
                    r++;
                    r &= 0x1F;
                    pk = (void *)D_1F800014_h6330;
                    D_1F800014_h6330 += 0x34;
                    func_800115B4_h6330(pk);
                    gte_ldv3_h6330(v0, v1, v2);
                    gte_rtpt_h6330();
                    gte_stflg_h6330(&flg);
                    gte_nclip_h6330();
                    gte_stopz_h6330(&opz);
                    gte_stsxy3_h6330(&pk->x0, &pk->x1, &pk->x2);
                    gte_ldv0_h6330(v3);
                    gte_rtps_h6330();
                    gte_nclip_h6330();
                    gte_stopz_h6330(&opz2);
                    gte_stsxy_h6330(&pk->x3);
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
                        gte_avsz4_h6330();
                        gte_stszotz_h6330(&otz);
                        otz >>= D_800A1204_h6330;
                        d2.vx = v0->vx - c.vx;
                        d2.vy = v0->vy - c.vy;
                        d2.vz = v0->vz - c.vz;
                        Square0_h6330(&d2, &d2);
                        k = SquareRoot0_h6330(d2.vx + d2.vy + d2.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        Square0_h6330(&d2, &d2);
                        k = SquareRoot0_h6330(d2.vx + d2.vy + d2.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        Square0_h6330(&d2, &d2);
                        k = SquareRoot0_h6330(d2.vx + d2.vy + d2.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        Square0_h6330(&d2, &d2);
                        k = SquareRoot0_h6330(d2.vx + d2.vy + d2.vz) - near;
                        if (k < 0) {
                            k += range;
                            if (k < 0x10) {
                                k = 0x10;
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
                        if (pk->r0 == 0x80) {
                            AddPrim_h6330(&D_8007EE0C_h6330[otz], pk);
                        } else {
                            AddPrim_h6330(&D_8007EE0C_h6330[otz], pk);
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
                    q5++;
                }
                break;
            }
        }
        i++;
    } while (i < num);
end:
    if (D_801C8B38_h6330 != 0) {
        for (r = 0; r != 2; r++) {
            k = rand_h6330() % cnt;
            if (cnt != 0) {
                Lo_h6330 *e;
                t = &pts[k];
                e = func_8003B2B0_h6330(D_801C8B38_h6330);
                e->x = t->vx << 16;
                e->y = t->vy << 16;
                e->z = t->vz << 16;
            }
        }
    }
    func_8003D504_h6330(pts);
}

#define gte_ldv3_h7BF4(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h7BF4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h7BF4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_nclip_h7BF4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h7BF4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h7BF4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h7BF4() __asm__ volatile ("nop; nop; rtps")
#define gte_avsz4_h7BF4() __asm__ volatile ("nop; nop; avsz4")
#define gte_stszotz_h7BF4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { s16 vx, vy, vz, pad; } Sv_h7BF4;
typedef struct { s32 vx, vy, vz, pad; } Vc_h7BF4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7BF4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 x1, y1; s16 x2, y2; s16 x3, y3; } F4_h7BF4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } Gt_h7BF4;
typedef struct { u8 u0, v0, u1, v1, u2, v2; s16 i2, i0, i1; } T3_h7BF4;
typedef struct { u32 c; s16 i0, i1, i2, i3; } T4_h7BF4;
typedef struct { u8 u0, v0, u1, v1, u2, v2, u3, v3; s16 i0, i1, i2, i3; } T5_h7BF4;
typedef struct { u8 p[4]; s32 *w4; } Md_h7BF4;
typedef struct { Md_h7BF4 *w0; u8 p[0x70]; u16 h74, h76; u8 p1[6]; u16 h7E; } Ob_h7BF4;
extern s32 D_800A125C_h7BF4 asm("D_800A125C");
extern Sv_h7BF4 *D_800A123C_h7BF4 asm("D_800A123C");
extern s32 D_800A1204_h7BF4 asm("D_800A1204");
extern u32 *D_8007EE0C_h7BF4 asm("D_8007EE0C");
extern Mt_h7BF4 *D_8007ED6C_h7BF4 asm("D_8007ED6C");
extern u8 *D_1F800014_h7BF4 asm("D_1F800014");
extern Sv_h7BF4 *func_8003D8F4_h7BF4(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h7BF4(Sv_h7BF4 *) asm("func_8003D504");
extern void func_80098BFC_h7BF4(Ob_h7BF4 *, Sv_h7BF4 **) asm("func_80098BFC");
extern void func_80031AC0_h7BF4(Mt_h7BF4 *, s32, s32) asm("func_80031AC0");
extern void SetRotMatrix_h7BF4(Mt_h7BF4 *) asm("SetRotMatrix");
extern void SetTransMatrix_h7BF4(Mt_h7BF4 *) asm("SetTransMatrix");
extern void func_8009583C_h7BF4(Ob_h7BF4 *, s32, u32 **) asm("func_8009583C");
extern void func_80011534_h7BF4(void *) asm("func_80011534");
extern void func_800114D4_h7BF4(void *) asm("func_800114D4");
extern void func_80011554_h7BF4(void *) asm("func_80011554");
extern void func_800115B4_h7BF4(void *) asm("func_800115B4");
extern void func_80011474_h7BF4(void *, s32) asm("func_80011474");
extern void func_800114A4_h7BF4(void *, s32) asm("func_800114A4");
extern void Square0_h7BF4(Vc_h7BF4 *, Vc_h7BF4 *) asm("Square0");
extern s32 SquareRoot0_h7BF4(s32) asm("SquareRoot0");
extern void AddPrim_h7BF4(void *, void *) asm("AddPrim");
extern s32 rand_h7BF4(void) asm("rand");
typedef struct { s32 x, y, z; } Lo_h7BF4;
extern s32 func_80041F0C_h7BF4(s32) asm("func_80041F0C");
extern s32 func_80041F6C_h7BF4(s32) asm("func_80041F6C");
extern Lo_h7BF4 *func_80034024_h7BF4(s32) asm("func_80034024");
/* Put a particle at the middle of every visible textured polygon of a model. Nothing is drawn. */
void func_801C7BF4(Ob_h7BF4 *o) {
    Sv_h7BF4 buf[32];
    Mt_h7BF4 m;
    Vc_h7BF4 d, c, d2;
    u32 *hdr;
    s32 flg, opz, opz2;
    u32 otz;
    s32 h;
    s32 i;
    s32 num;
    Sv_h7BF4 *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    s32 n, r, l;
    Sv_h7BF4 *v0, *v1, *v2, *v3, *t;
    Lo_h7BF4 *e;
    T3_h7BF4 *q3;
    T4_h7BF4 *q4;
    T5_h7BF4 *q5;

    h = func_80041F6C_h7BF4(func_80041F0C_h7BF4(0xA));
    pts = func_8003D8F4_h7BF4(D_800A125C_h7BF4 * 8, 1, 1);
    o->h7E |= 1;
    func_80098BFC_h7BF4(o, &D_800A123C_h7BF4);
    SetRotMatrix_h7BF4(&m);
    SetTransMatrix_h7BF4(&m);
    SetRotMatrix_h7BF4(D_8007ED6C_h7BF4);
    SetTransMatrix_h7BF4(D_8007ED6C_h7BF4);
    cnt = 0;
    num = *o->w0->w4;
    i = 0;
    if (num > 0) {
        do {
            func_8009583C_h7BF4(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3_h7BF4 *)*p++;
                    while (--n != -1) {
                        if (q3->i0 >= 0) {
                            v0 = &D_800A123C_h7BF4[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &D_800A123C_h7BF4[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &D_800A123C_h7BF4[q3->i2 / 8];
                        } else {
                            v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h7BF4(v0, v1, v2);
                        gte_rtpt_h7BF4();
                        gte_stflg_h7BF4(&flg);
                        gte_nclip_h7BF4();
                        gte_stopz_h7BF4(&opz);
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
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4_h7BF4 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h7BF4[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h7BF4[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h7BF4[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h7BF4(v0, v1, v2);
                        gte_rtpt_h7BF4();
                        gte_stflg_h7BF4(&flg);
                        gte_nclip_h7BF4();
                        gte_stopz_h7BF4(&opz);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    p++;
                    q4 = (T4_h7BF4 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h7BF4[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h7BF4[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h7BF4[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &D_800A123C_h7BF4[q4->i3 / 8];
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        gte_ldv3_h7BF4(v0, v1, v2);
                        gte_rtpt_h7BF4();
                        gte_stflg_h7BF4(&flg);
                        gte_nclip_h7BF4();
                        gte_stopz_h7BF4(&opz);
                        gte_ldv0_h7BF4(v3);
                        gte_rtps_h7BF4();
                        gte_nclip_h7BF4();
                        gte_stopz_h7BF4(&opz2);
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
                            gte_avsz4_h7BF4();
                            gte_stszotz_h7BF4(&otz);
                            otz >>= D_800A1204_h7BF4;
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    p++;
                    q5 = (T5_h7BF4 *)*p++;
                    while (--n != -1) {
                        if (q5->i0 >= 0) {
                            v0 = &D_800A123C_h7BF4[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &D_800A123C_h7BF4[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &D_800A123C_h7BF4[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &D_800A123C_h7BF4[q5->i3 / 8];
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        gte_ldv3_h7BF4(v0, v1, v2);
                        gte_rtpt_h7BF4();
                        gte_stflg_h7BF4(&flg);
                        gte_nclip_h7BF4();
                        gte_stopz_h7BF4(&opz);
                        gte_ldv0_h7BF4(v3);
                        gte_rtps_h7BF4();
                        gte_nclip_h7BF4();
                        gte_stopz_h7BF4(&opz2);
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
                            gte_avsz4_h7BF4();
                            gte_stszotz_h7BF4(&otz);
                            otz >>= D_800A1204_h7BF4;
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
                        q5++;
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (h != 0) {
        for (l = 0; l != cnt; l++) {
            t = &pts[l];
            e = func_80034024_h7BF4(h);
            if (e == 0) {
                break;
            }
            e->x = t->vx << 16;
            e->y = t->vy << 16;
            e->z = t->vz << 16;
        }
    }
    func_8003D504_h7BF4(pts);
}
