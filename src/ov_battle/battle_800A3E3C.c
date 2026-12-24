#include "common.h"

/* ---- shared declarations ---- */
typedef struct {
    u8 * p; u8 pad0[0x48]; u32 w4C; u8 pad1[0x4]; u32 w54; u32 w58;
    u32 w5C; u8 pad2[0x6]; s16 h66; u8 pad2b[0x4]; u8 b6C; u8 pad3[0x1]; u8 b6E; u8 b6F;
    u8 b70; u8 b71; u8 pad4[0x2]; u16 h74; u8 pad5[0x6]; s16 h7C; s16 h7E; u8 pad5b[0x1]; u8 b81;
    u8 pad6[0x1]; u8 b83; u8 b84; u8 b85;
} S800DDC28;
extern S800DDC28 D_800DDC28;
typedef struct {
    u8 pad0[0x6B]; u8 b6B; u8 pad1[0x7A]; u8 bE6; u8 bE7; u8 bE8;
    u8 pad2[0x3]; u8 bEC; u8 bED; u8 bEE; u8 bEF; u8 bF0;
    u8 bF1; u8 bF2; u8 bF3; u8 bF4; u8 bF5; u8 bF6;
    u8 bF7; u8 pad3[0x2]; u8 bFA; u8 pad3b[0x5]; u8 b100; u8 b101; u8 pad4[0x1]; u8 b103; u8 pad4b[0x5]; u8 b109; u8 b10A;
    u8 pad5[0x5]; u16 h110; u8 b112; u8 pad6[0x2]; u8 b115; s16 h116; u8 b118; u8 b119;
    u8 b11A; u8 b11B; u8 pad8[0x7]; u8 b123; u8 pad9[0x4]; u8 b128[7]; u8 b12F; u8 b130; u8 pad9b[0x3]; u8 b134; u8 pad9c[0xE]; u8 b143;
    u8 pad10[0x8]; u16 h14C;
} S800DAF20;
extern S800DAF20 D_800DAF20;
/* 0x30-byte records, indexed by D_800DDC96 / D_800DDC97 */
typedef struct { u8 pad0[0xE]; u16 hE; s16 h10; u16 h12; u32 w14; u8 pad1[0x8]; u32 w20; u8 pad1b[0x6]; u16 h2A; u8 pad2[0x4]; } S800DDD38;
extern S800DDD38 D_800DDD38[];
extern u8 D_800DDC96;
extern u8 D_800DDC97;
extern u8 *D_800DDB30;
extern u8 D_800D9624[];
typedef struct {
    u16 h0; u8 b2; u8 pad1[0x1]; u8 b4; u8 b5; u8 b6; u8 pad2[0x13]; u8 b1A; u8 pad3[0x11];
    u8 b2C;
} S800DA980;
extern S800DA980 D_800DA980;
extern s32 D_800DA620;
extern u8 *D_80086FB4;
void func_80042928(s16, s16, s32, s32, void *, s32, s32);
extern s32 D_800D9B48[];
extern s32 D_800D9C78;
extern s32 D_800D86FC;
void *func_800309D0(s32);
extern u8 D_800DAE54;
s32 func_8003D8F4(s32, s32, s32);
void func_8003DB78(char *);
/* 0x438-byte records */
typedef struct {
    u8 pad0[0x1]; u8 b1; u8 pad0x[0xA6]; u32 wA8; u32 wAC; u32 wB0; u32 wB4; s16 hB8; u8 pad0c[0x12]; u16 hCC[80]; s16 h16C; s16 h16E; u8 pad0a[0x10]; s32 w180; u8 pad0e[0xC]; u8 *p190; u8 pad0d[0xA]; s16 h19E; u8 pad0b[0x10]; u32 w1B0;
    u32 w1B4; u8 pad1[0x4]; s16 h1BC; u8 pad2[0x1]; u8 b1BF; u8 pad2c[0x8]; u16 h1C8; s16 h1CA; u16 h1CC; u8 pad2b[0x1]; u8 b1CF; u8 pad2d[0x4]; u16 h1D4[80]; u8 pad2e[0x1C0]; u8 b434; u8 b435; u8 pad3[0x2];
} S800DB078;
typedef struct { s16 h0; s16 h2; u8 pad1[0x20]; u8 *p24; u8 pad1b[0x7]; u8 b2F; u8 pad1c[0x2]; s16 h32; u8 pad2[0x1F]; u8 b53; u8 pad2b[0x3E4]; } S800DB1E4;
extern S800DB1E4 D_800DB1E4[];
extern S800DB078 D_800DB078[];
/* the same 0x438-byte records, with the 0x16C..0x1D4 block as its own struct
 * (code takes &D_800DB078[i].s and reads fields through it) */
typedef struct {
    s16 h0; s16 h2; u8 pad0[0x10]; s32 w14; u8 pad1[0xC]; u8 *p24; u8 pad2[0xA]; s16 h32;
    u8 pad3[0x10]; u32 w44; u32 w48; u8 pad4[0x1C];
} S800DB078_16C;
typedef struct {
    u8 pad0[0x1]; u8 b1; u8 pad1[0x12]; u16 h14; u8 pad2[0xA]; u16 h20; u8 pad3[0xB]; u8 b2D;
    u8 pad4[0x7A]; u32 wA8; u8 pad5[0x20]; u16 hCC[80]; S800DB078_16C s; u16 h1D4[80];
    u8 pad6[0x1C0]; u8 b434; u8 b435; u8 pad7[0x2];
} S800DB078x;
extern S800DB078x D_800DB078x[] asm("D_800DB078");
/* error report: func_80029DD8(D_800A3364 format, function name, value) */
extern char D_800A3364[];
void func_80029DD8(char *, char *, s32);
extern s32 D_800A0F04;
extern s32 D_800A0F08;
extern u8 *D_1F800014;
typedef struct { u16 a, b, c, d; u8 pad[5]; u8 bD, bE, bF; u8 pad2[0x10]; u16 h20; u8 pad3[2]; } SAC50;
extern SAC50 D_800DAC50[];
typedef struct { u8 pad[4]; u8 b4; u8 b5; u8 b6; u8 pad2; } SA648;
extern SA648 D_800DA648[];
extern u8 D_800DDF4C;
/* ---- end shared declarations ---- */

s32 func_800A40F4(s32, u16, s32, s32);
s32 func_800A4354(s32, u16, s32, s32);
s32 func_800A45E0(s32, u16, s32, s32);
s32 func_800A487C(s32, u16, s32, s32);
s32 func_800A4ADC(s32, s32, s32);
s32 func_800A5C90(s32, s32, s32);
s32 func_800A7018(s32, s32, s32);
s32 func_800A77FC(s32, s32, s32);
void *memset(void *, s32, s32);
extern u8 D_8006B30C;
extern u16 D_800D8688;
extern u16 D_800D9AA8;
extern s16 D_800D9AAA;
extern s16 D_800D9AAC;
extern s32 D_800D9AB0;

void func_800A3E3C(u8 *arg0, s32 arg1) {
    u8 buf[8];
    u8 c[4];
    u16 f;

    memset(buf, 0, 8);
    f = *(u16 *)(arg0 + 0x12);
    if (!(f & 1)) {
        D_800D9AAA = f & 2;
        D_800D9AAC = 0;
        c[0] = arg0[0x14];
        c[1] = arg0[0x15];
        c[2] = arg0[0x16];
        D_800D9AA8 = D_800D8688;
        D_800D9AB0 = *(s32 *)c;
        if (D_8006B30C != 0) {
            func_800A487C(*(s32 *)arg0, *(u16 *)(arg0 + 0x10), *(s32 *)(arg0 + 4), arg1);
            if (*(u16 *)(arg0 + 0x12) & 0x8000) {
                func_800A77FC(*(s32 *)(arg0 + 8), arg1, (s32)buf);
            } else {
                func_800A5C90(*(s32 *)(arg0 + 8), arg1, (s32)buf);
            }
            func_800A45E0(*(s32 *)arg0, *(u16 *)(arg0 + 0x1E), *(s32 *)(arg0 + 0x20), arg1);
            return;
        }
        func_800A40F4(*(s32 *)arg0, *(u16 *)(arg0 + 0x10), *(s32 *)(arg0 + 4), arg1);
        if (*(u16 *)(arg0 + 0x12) & 0x8000) {
            func_800A7018(*(s32 *)(arg0 + 8), arg1, (s32)buf);
        } else {
            func_800A4ADC(*(s32 *)(arg0 + 8), arg1, (s32)buf);
        }
        func_800A4354(*(s32 *)arg0, *(u16 *)(arg0 + 0x1E), *(s32 *)(arg0 + 0x20), arg1);
    }
}

s32 func_800A40F4(s32, u16, s32, s32);
s32 func_800A4354(s32, u16, s32, s32);
s32 func_800A45E0(s32, u16, s32, s32);
s32 func_800A487C(s32, u16, s32, s32);
s32 func_800A4ADC(s32, s32, s32);
s32 func_800A5C90(s32, s32, s32);
s32 func_800A7018(s32, s32, s32);
s32 func_800A77FC(s32, s32, s32);
extern u8 D_8006B30C;
extern u16 D_800D8688;
extern u16 D_800D9AA8;
extern s16 D_800D9AAA;
extern s16 D_800D9AAC;
extern s32 D_800D9AB0;

void func_800A3FA4(u8 *arg0, s32 arg1, s32 arg2) {
    u8 c[4];

    D_800D9AAC = 0;
    D_800D9AAA = *(u16 *)(arg0 + 0x12) & 2;
    c[0] = arg0[0x14];
    c[1] = arg0[0x15];
    c[2] = arg0[0x16];
    D_800D9AA8 = D_800D8688;
    D_800D9AB0 = *(s32 *)c;
    if (D_8006B30C != 0) {
        func_800A487C(*(s32 *)arg0, *(u16 *)(arg0 + 0x10), *(s32 *)(arg0 + 4), arg1);
        if (*(u16 *)(arg0 + 0x12) & 0x8000) {
            func_800A77FC(*(s32 *)(arg0 + 8), arg1, arg2);
        } else {
            func_800A5C90(*(s32 *)(arg0 + 8), arg1, arg2);
        }
        func_800A45E0(*(s32 *)arg0, *(u16 *)(arg0 + 0x1E), *(s32 *)(arg0 + 0x20), arg1);
        return;
    }
    func_800A40F4(*(s32 *)arg0, *(u16 *)(arg0 + 0x10), *(s32 *)(arg0 + 4), arg1);
    if (*(u16 *)(arg0 + 0x12) & 0x8000) {
        func_800A7018(*(s32 *)(arg0 + 8), arg1, arg2);
    } else {
        func_800A4ADC(*(s32 *)(arg0 + 8), arg1, arg2);
    }
    func_800A4354(*(s32 *)arg0, *(u16 *)(arg0 + 0x1E), *(s32 *)(arg0 + 0x20), arg1);
}

#define gte_ldv3_h40F4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h40F4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h40F4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h40F4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h40F4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_h40F4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h40F4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h40F4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h40F4;
extern u8 *D_1F800014_h40F4 asm("D_1F800014");
extern u8 *D_1F80000C_h40F4 asm("D_1F80000C");
extern s16 D_801F4288_h40F4 asm("D_801F4288");
extern s32 D_800A1204_h40F4 asm("D_800A1204");
extern void *D_800A1274_h40F4 asm("D_800A1274");
extern s32 D_800A3300_h40F4 asm("D_800A3300");
extern void AddPrim_h40F4(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h40F4(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h40F4(void *) asm("SetTransMatrix");
typedef struct { u8 r, g, b, c; } Col_h40F4;
typedef struct { u8 u, v; u16 c; } Uv_h40F4;
extern s32 D_800D9AB0_h40F4 asm("D_800D9AB0");
extern u16 D_800D9AAA_h40F4 asm("D_800D9AAA");
extern u16 D_800D9AAC_h40F4 asm("D_800D9AAC");
extern s16 D_800D9AA8_h40F4 asm("D_800D9AA8");
extern void func_8001C244_h40F4(Col_h40F4 *, s32 *, Col_h40F4 *) asm("func_8001C244");
extern void func_80011474_h40F4(void *, s32) asm("func_80011474");
extern void DpqColor_h40F4(Col_h40F4 *, s32, Col_h40F4 *) asm("DpqColor");
typedef struct { Col_h40F4 c; u32 uv0, uv1; u16 uv2; u16 v0, v1, v2; } Fc_h40F4;
typedef struct { union { u32 tag; struct { u8 p[3], len; } s; } t; Col_h40F4 c0; s32 x0; Uv_h40F4 uv0; s32 x1; u8 u1, v1; u16 tp; s32 x2; Uv_h40F4 uv2; } Pk_h40F4;
extern void func_800A40F4_h40F4(Sv_h40F4 *, u16, Fc_h40F4 *, s32 *) asm("func_800A40F4");
void func_800A40F4_h40F4(Sv_h40F4 *v, u16 n, Fc_h40F4 *f, s32 *ot) {
    Col_h40F4 o[2];
    s32 pad[18];
    s32 flg, otz, col;
    Pk_h40F4 *p = (Pk_h40F4 *)D_1F800014_h40F4;
    s32 i;
    s16 d;
    s16 h1, h2;
    s32 y;

    d = D_800D9AA8_h40F4;
    col = D_800D9AB0_h40F4;
    h1 = D_800D9AAA_h40F4;
    h2 = D_800D9AAC_h40F4;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3_h40F4(&v[f->v1], &v[f->v2], &v[f->v0]);
        gte_rtpt_h40F4();
        gte_stflg_h40F4(&flg);
        __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */
        gte_nclip_h40F4();
        gte_stopz_h40F4(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_g3_h40F4(p);
        gte_avsz3_h40F4();
        p->t.s.len = 7;
        gte_stotz_h40F4(&otz);
        otz >>= D_800A1204_h40F4;
        if (otz >> (0xE - D_800A1204_h40F4)) continue;
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->u1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        func_8001C244_h40F4(&o[0], &col, &f->c);
        p->c0 = o[0];
        p->t.s.len = 7;
        p->c0.c = 0x24;
        if (h1 & 0xFFFF) {
            func_80011474_h40F4(p, 1);
        }
        p->tp &= 0xFF9F;
        p->tp |= h2;
        {
            u32 *q = (u32 *)((d << 2) + ((otz << 2) + (u32)ot));
            p->t.tag = (*q & 0xFFFFFF) | 0x7000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    D_1F800014_h40F4 = (u8 *)p;
}

#define gte_ldv3_h4354(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h4354() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h4354(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h4354() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h4354(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h4354(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h4354() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h4354(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h4354;
extern u8 *D_1F800014_h4354 asm("D_1F800014");
extern u8 *D_1F80000C_h4354 asm("D_1F80000C");
extern s16 D_801F4288_h4354 asm("D_801F4288");
extern s32 D_800A1204_h4354 asm("D_800A1204");
extern void *D_800A1274_h4354 asm("D_800A1274");
extern s32 D_800A3300_h4354 asm("D_800A3300");
extern void AddPrim_h4354(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h4354(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h4354(void *) asm("SetTransMatrix");
typedef struct { u8 r, g, b, c; } Col_h4354;
typedef struct { u8 u, v; u16 c; } Uv_h4354;
extern s32 D_800D9AB0_h4354 asm("D_800D9AB0");
extern u16 D_800D9AAA_h4354 asm("D_800D9AAA");
extern u16 D_800D9AAC_h4354 asm("D_800D9AAC");
extern s16 D_800D9AA8_h4354 asm("D_800D9AA8");
extern void func_8001C244_h4354(Col_h4354 *, s32 *, Col_h4354 *) asm("func_8001C244");
extern void func_80011474_h4354(void *, s32) asm("func_80011474");
extern void DpqColor_h4354(Col_h4354 *, s32, Col_h4354 *) asm("DpqColor");
typedef struct { Col_h4354 c0, c1, c2; u32 uv0, uv1; u16 uv2; u16 v0, v1, v2; } Fc_h4354;
typedef struct { union { u32 tag; struct { u8 p[3], len; } s; } t; Col_h4354 c0; s32 x0; Uv_h4354 uv0; Col_h4354 c1; s32 x1; u8 u1, v1; u16 tp; Col_h4354 c2; s32 x2; Uv_h4354 uv2; } Pk_h4354;
extern void func_800A4354_h4354(Sv_h4354 *, u16, Fc_h4354 *, s32 *) asm("func_800A4354");
void func_800A4354_h4354(Sv_h4354 *v, u16 n, Fc_h4354 *f, s32 *ot) {
    Col_h4354 o0[2], o1[2], o2[2];
    s32 pad[18];
    s32 flg, otz, col;
    Pk_h4354 *p = (Pk_h4354 *)D_1F800014_h4354;
    s32 i;
    s16 d;
    u16 h1, h2;

    d = D_800D9AA8_h4354;
    col = D_800D9AB0_h4354;
    h1 = D_800D9AAA_h4354;
    h2 = D_800D9AAC_h4354;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3_h4354(&v[f->v1], &v[f->v2], &v[f->v0]);
        gte_rtpt_h4354();
        gte_stflg_h4354(&flg);
        gte_nclip_h4354();
        gte_stopz_h4354(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h4354(p);
        gte_avsz3_h4354();
        p->t.s.len = 7;
        gte_stotz_h4354(&otz);
        otz >>= D_800A1204_h4354;
        if (otz >> (0xE - D_800A1204_h4354)) continue;
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->u1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        func_8001C244_h4354(&o0[0], &col, &f->c0);
        func_8001C244_h4354(&o1[0], &col, &f->c1);
        func_8001C244_h4354(&o2[0], &col, &f->c2);
        p->c0 = o0[0];
        p->c1 = o1[0];
        p->c2 = o2[0];
        p->t.s.len = 9;
        p->c0.c = 0x34;
        AddPrim_h4354(&ot[otz] + d, p);
        if (h1) {
            func_80011474_h4354(p, 1);
        }
        p->tp &= 0xFF9F;
        p->tp |= h2;
        p++;
    }
    D_1F800014_h4354 = (u8 *)p;
}

#define gte_ldv3_h45E0(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h45E0() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h45E0(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h45E0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h45E0(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h45E0(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h45E0() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h45E0(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h45E0(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h45E0;
extern u8 *D_1F800014_h45E0 asm("D_1F800014");
extern u8 *D_1F80000C_h45E0 asm("D_1F80000C");
extern s16 D_801F4288_h45E0 asm("D_801F4288");
extern s32 D_800A1204_h45E0 asm("D_800A1204");
extern void *D_800A1274_h45E0 asm("D_800A1274");
extern s32 D_800A3300_h45E0 asm("D_800A3300");
extern void AddPrim_h45E0(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h45E0(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h45E0(void *) asm("SetTransMatrix");
typedef struct { u8 r, g, b, c; } Col_h45E0;
typedef struct { u8 u, v; u16 c; } Uv_h45E0;
extern s32 D_800D9AB0_h45E0 asm("D_800D9AB0");
extern u16 D_800D9AAA_h45E0 asm("D_800D9AAA");
extern u16 D_800D9AAC_h45E0 asm("D_800D9AAC");
extern s16 D_800D9AA8_h45E0 asm("D_800D9AA8");
extern void func_8001C244_h45E0(Col_h45E0 *, s32 *, Col_h45E0 *) asm("func_8001C244");
extern void func_80011474_h45E0(void *, s32) asm("func_80011474");
extern void DpqColor_h45E0(Col_h45E0 *, s32, Col_h45E0 *) asm("DpqColor");
typedef struct { Col_h45E0 c0, c1, c2; u32 uv0, uv1; u16 uv2; u16 v0, v1, v2; } Fc_h45E0;
typedef struct { union { u32 tag; struct { u8 p[3], len; } s; } t; Col_h45E0 c0; s32 x0; Uv_h45E0 uv0; Col_h45E0 c1; s32 x1; u8 u1, v1; u16 tp; Col_h45E0 c2; s32 x2; Uv_h45E0 uv2; } Pk_h45E0;
extern void func_800A45E0_h45E0(Sv_h45E0 *, u16, Fc_h45E0 *, s32 *) asm("func_800A45E0");
void func_800A45E0_h45E0(Sv_h45E0 *v, u16 n, Fc_h45E0 *f, s32 *ot) {
    Col_h45E0 o0[2], o1[2], o2[2];
    s32 pad[18];
    s32 flg, otz, col, dp;
    Pk_h45E0 *p = (Pk_h45E0 *)D_1F800014_h45E0;
    s32 i;
    s16 d;
    u16 h1, h2;
    s32 y;

    d = D_800D9AA8_h45E0;
    col = D_800D9AB0_h45E0;
    h1 = D_800D9AAA_h45E0;
    h2 = D_800D9AAC_h45E0;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3_h45E0(&v[f->v1], &v[f->v2], &v[f->v0]);
        gte_rtpt_h45E0();
        gte_stflg_h45E0(&flg);
        __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */
        gte_nclip_h45E0();
        gte_stopz_h45E0(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h45E0(p);
        gte_avsz3_h45E0();
        p->t.s.len = 7;
        gte_stotz_h45E0(&otz);
        otz >>= D_800A1204_h45E0;
        if (otz >> (0xE - D_800A1204_h45E0)) continue;
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->u1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        func_8001C244_h45E0(&o0[0], &col, &f->c0);
        func_8001C244_h45E0(&o1[0], &col, &f->c1);
        func_8001C244_h45E0(&o2[0], &col, &f->c2);
        gte_stdp_h45E0(&dp);
        DpqColor_h45E0(&o0[0], dp, &p->c0);
        DpqColor_h45E0(&o1[0], dp, &p->c1);
        DpqColor_h45E0(&o2[0], dp, &p->c2);
        p->t.s.len = 9;
        p->c0.c = 0x34;
        AddPrim_h45E0(&ot[otz] + d, p);
        if (h1) {
            func_80011474_h45E0(p, 1);
        }
        p->tp &= 0xFF9F;
        p->tp |= h2;
        p++;
    }
    D_1F800014_h45E0 = (u8 *)p;
}

#define gte_ldv3_h487C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h487C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h487C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h487C() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h487C(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h487C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h487C() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h487C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h487C(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h487C;
extern u8 *D_1F800014_h487C asm("D_1F800014");
extern u8 *D_1F80000C_h487C asm("D_1F80000C");
extern s16 D_801F4288_h487C asm("D_801F4288");
extern s32 D_800A1204_h487C asm("D_800A1204");
extern void *D_800A1274_h487C asm("D_800A1274");
extern s32 D_800A3300_h487C asm("D_800A3300");
extern void AddPrim_h487C(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h487C(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h487C(void *) asm("SetTransMatrix");
typedef struct { u8 r, g, b, c; } Col_h487C;
typedef struct { u8 u, v; u16 c; } Uv_h487C;
extern s32 D_800D9AB0_h487C asm("D_800D9AB0");
extern u16 D_800D9AAA_h487C asm("D_800D9AAA");
extern u16 D_800D9AAC_h487C asm("D_800D9AAC");
extern s16 D_800D9AA8_h487C asm("D_800D9AA8");
extern void func_8001C244_h487C(Col_h487C *, s32 *, Col_h487C *) asm("func_8001C244");
extern void func_80011474_h487C(void *, s32) asm("func_80011474");
extern void DpqColor_h487C(Col_h487C *, s32, Col_h487C *) asm("DpqColor");
typedef struct { Col_h487C c; u32 uv0, uv1; u16 uv2; u16 v0, v1, v2; } Fc_h487C;
typedef struct { union { u32 tag; struct { u8 p[3], len; } s; } t; Col_h487C c0; s32 x0; Uv_h487C uv0; Col_h487C c1; s32 x1; u8 u1, v1; u16 tp; Col_h487C c2; s32 x2; Uv_h487C uv2; } Pk_h487C;
extern void func_800A487C_h487C(Sv_h487C *, u16, Fc_h487C *, s32 *) asm("func_800A487C");
void func_800A487C_h487C(Sv_h487C *v, u16 n, Fc_h487C *f, s32 *ot) {
    Col_h487C o0[2];
    s32 pad[18];
    s32 flg, otz, col, dp;
    Pk_h487C *p = (Pk_h487C *)D_1F800014_h487C;
    s32 i;
    s16 d;
    u16 h1, h2;
    s32 y;

    d = D_800D9AA8_h487C;
    col = D_800D9AB0_h487C;
    h1 = D_800D9AAA_h487C;
    h2 = D_800D9AAC_h487C;
    for (i = n; i != 0; i--, f++) {
        gte_ldv3_h487C(&v[f->v1], &v[f->v2], &v[f->v0]);
        gte_rtpt_h487C();
        gte_stflg_h487C(&flg);
        __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */
        gte_nclip_h487C();
        gte_stopz_h487C(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h487C(p);
        gte_avsz3_h487C();
        p->t.s.len = 7;
        gte_stotz_h487C(&otz);
        otz >>= D_800A1204_h487C;
        if (otz >> (0xE - D_800A1204_h487C)) continue;
        func_8001C244_h487C(&o0[0], &col, &f->c);
        gte_stdp_h487C(&dp);
        DpqColor_h487C(&o0[0], dp, &p->c0);
        DpqColor_h487C(&o0[0], dp, &p->c1);
        DpqColor_h487C(&o0[0], dp, &p->c2);
        *(u32 *)&p->uv0 = f->uv0;
        *(u32 *)&p->u1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        p->t.s.len = 9;
        p->c0.c = 0x34;
        AddPrim_h487C(&ot[otz] + d, p);
        if (h1) {
            func_80011474_h487C(p, 1);
        }
        p->tp &= 0xFF9F;
        p->tp |= h2;
        p++;
    }
    D_1F800014_h487C = (u8 *)p;
}

#define gte_ldv3_h4ADC(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h4ADC() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h4ADC() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h4ADC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h4ADC(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h4ADC(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0_h4ADC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h4ADC() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h4ADC(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz_h4ADC(r0) __asm__ volatile ("swc2 $19, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h4ADC;
typedef struct { u8 r, g, b, c; } Col_h4ADC;
typedef struct { u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2, u3, v3; Col_h4ADC c[4]; } Cell_h4ADC;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; Col_h4ADC c1; s16 x1, y1; u8 u1, v1; u16 tpage; Col_h4ADC c2; s16 x2, y2; u8 u2, v2; u16 p2; Col_h4ADC c3; s16 x3, y3; u8 u3, v3; u16 p3; } GT_h4ADC;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; Col_h4ADC c1; s16 x1, y1; u8 u1, v1; u16 tpage; Col_h4ADC c2; s16 x2, y2; u8 u2, v2; u16 p2; } GT3_h4ADC;
extern GT_h4ADC * D_1F800014_h4ADC asm("D_1F800014");
extern s32 D_800A1204_h4ADC asm("D_800A1204");
extern s16 D_800D9AA8_h4ADC asm("D_800D9AA8");
extern s16 D_800D9AAA_h4ADC asm("D_800D9AAA");
extern s16 D_800D9AAC_h4ADC asm("D_800D9AAC");
extern s32 D_800D9AB0_h4ADC asm("D_800D9AB0");
extern void func_8001C244_h4ADC(Col_h4ADC *, s32 *, Col_h4ADC *) asm("func_8001C244");
extern void func_80011474_h4ADC(void *, s32) asm("func_80011474");
extern void AddPrim_h4ADC(void *, void *) asm("AddPrim");
extern void func_800A4ADC_h4ADC(Cell_h4ADC *cells, u32 *ot, s16 *box) asm("func_800A4ADC");
void func_800A4ADC_h4ADC(Cell_h4ADC *cells, u32 *ot, s16 *box) {
    Sv_h4ADC v[4];
    Col_h4ADC k0[1], k1[1], k2[1], k3[1];
    s32 sz[4];
    Cell_h4ADC cell;
    s32 sxy[9];
    Col_h4ADC m[5];
    s32 z, col;
    s32 y;
    s32 n;
    u16 semi = D_800D9AAA_h4ADC;
    s16 abr = D_800D9AAC_h4ADC;
    u8 ua, va, ub, vb, uc, vc, ud, vd, ue, ve;
    s16 pri = D_800D9AA8_h4ADC;
    s32 x, i, j, k;
    GT_h4ADC *p;

    n = 0;
    p = D_1F800014_h4ADC;
    col = D_800D9AB0_h4ADC;
    v[0].y = 0;
    v[1].y = 0;
    v[2].y = 0;
    v[3].y = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                    v[0].x = x;
                    v[0].z = y;
                    v[1].x = x + 0x400;
                    v[1].z = y;
                    v[2].x = x;
                    v[2].z = y - 0x400;
                    v[3].x = x + 0x400;
                    v[3].z = y - 0x400;
                    gte_ldv3_h4ADC(&v[0], &v[1], &v[2]);
                    gte_rtpt_h4ADC();
                    gte_nclip_h4ADC();
                    gte_stopz_h4ADC(&z);
                    if (z <= 0) continue;
                    gte_stsz3c_h4ADC(sz);
                    gte_stsxy3_h4ADC(&p->x0, &p->x1, &p->x2);
                    gte_ldv0_h4ADC(&v[3]);
                    gte_rtps_h4ADC();
                    gte_stsxy_h4ADC(&p->x3);
                    if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) continue;
                    if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) continue;
                    gte_stsz_h4ADC(&sz[3]);
                    z = sz[0];
                    if (z < sz[1]) z = sz[1];
                    if (z < sz[2]) z = sz[2];
                    if (z < sz[3]) z = sz[3];
                    z >>= 2;
                    z >>= D_800A1204_h4ADC;
                    if (z >> (0xE - D_800A1204_h4ADC)) continue;
                    if (z < 0) continue;
                    if (z < 0x200) {
                        cell = cells[n];
                        func_8001C244_h4ADC(&cell.c[0], &col, &cell.c[0]);
                        func_8001C244_h4ADC(&cell.c[1], &col, &cell.c[1]);
                        func_8001C244_h4ADC(&cell.c[2], &col, &cell.c[2]);
                        func_8001C244_h4ADC(&cell.c[3], &col, &cell.c[3]);
                        ua = (u32)(cell.u0 + cell.u1) >> 1;
                        va = (u32)(cell.v0 + cell.v1) >> 1;
                        ub = (u32)(cell.u0 + cell.u2) >> 1;
                        vb = (u32)(cell.v0 + cell.v2) >> 1;
                        uc = (u32)(cell.u1 + cell.u3) >> 1;
                        vc = (u32)(cell.v1 + cell.v3) >> 1;
                        ud = (u32)(cell.u2 + cell.u3) >> 1;
                        vd = (u32)(cell.v2 + cell.v3) >> 1;
                        ue = (u32)(ub + uc) >> 1;
                        ve = (u32)(vb + vc) >> 1;
                        m[0].r = (cell.c[0].r + cell.c[1].r) >> 1;
                        m[0].g = (cell.c[0].g + cell.c[1].g) >> 1;
                        m[0].b = (cell.c[0].b + cell.c[1].b) >> 1;
                        m[1].r = (cell.c[0].r + cell.c[2].r) >> 1;
                        m[1].g = (cell.c[0].g + cell.c[2].g) >> 1;
                        m[1].b = (cell.c[0].b + cell.c[2].b) >> 1;
                        m[2].r = (cell.c[1].r + cell.c[3].r) >> 1;
                        m[2].g = (cell.c[1].g + cell.c[3].g) >> 1;
                        m[2].b = (cell.c[1].b + cell.c[3].b) >> 1;
                        m[3].r = (cell.c[2].r + cell.c[3].r) >> 1;
                        m[3].g = (cell.c[2].g + cell.c[3].g) >> 1;
                        m[3].b = (cell.c[2].b + cell.c[3].b) >> 1;
                        m[4].r = (m[1].r + m[2].r) >> 1;
                        m[4].g = (m[1].g + m[2].g) >> 1;
                        m[4].b = (m[1].b + m[2].b) >> 1;
                        k = 0;
                        for (i = 0; i < 3; i++) {
                            for (j = 0; j < 3; j++, k++) {
                                v[0].x = x + j * 0x200;
                                v[0].z = y - i * 0x200;
                                gte_ldv0_h4ADC(&v[0]);
                                gte_rtps_h4ADC();
                                gte_stsxy_h4ADC(&sxy[k]);
                            }
                        }
                        *(s32 *)&p->x0 = sxy[0];
                        *(s32 *)&p->x1 = sxy[1];
                        *(s32 *)&p->x2 = sxy[3];
                        *(s32 *)&p->x3 = sxy[4];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = cell.u0;
                            p->v0 = cell.v0;
                            p->u1 = ua;
                            p->v1 = va;
                            p->u2 = ub;
                            p->v2 = vb;
                            p->u3 = ue;
                            p->v3 = ve;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h4ADC *)&p->r0 = cell.c[0];
                            p->c1 = m[0];
                            p->c2 = m[1];
                            p->c3 = m[4];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h4ADC(ot + z + pri, p);
                            p->tpage &= 0xFF9F;
p->tpage |= abr;
                            if (semi) func_80011474_h4ADC(p, 1);
                            p++;
                        }
                        *(s32 *)&p->x0 = sxy[1];
                        *(s32 *)&p->x1 = sxy[2];
                        *(s32 *)&p->x2 = sxy[4];
                        *(s32 *)&p->x3 = sxy[5];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = ua;
                            p->v0 = va;
                            p->u1 = cell.u1;
                            p->v1 = cell.v1;
                            p->u2 = ue;
                            p->v2 = ve;
                            p->u3 = uc;
                            p->v3 = vc;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h4ADC *)&p->r0 = m[0];
                            p->c1 = cell.c[1];
                            p->c2 = m[4];
                            p->c3 = m[2];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h4ADC(ot + z + pri, p);
                            p->tpage &= 0xFF9F;
p->tpage |= abr;
                            if (semi) func_80011474_h4ADC(p, 1);
                            p++;
                        }
                        *(s32 *)&p->x0 = sxy[3];
                        *(s32 *)&p->x1 = sxy[4];
                        *(s32 *)&p->x2 = sxy[6];
                        *(s32 *)&p->x3 = sxy[7];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = ub;
                            p->v0 = vb;
                            p->u1 = ue;
                            p->v1 = ve;
                            p->u2 = cell.u2;
                            p->v2 = cell.v2;
                            p->u3 = ud;
                            p->v3 = vd;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h4ADC *)&p->r0 = m[1];
                            p->c1 = m[4];
                            p->c2 = cell.c[2];
                            p->c3 = m[3];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h4ADC(ot + z + pri, p);
                            p->tpage &= 0xFF9F;
p->tpage |= abr;
                            if (semi) func_80011474_h4ADC(p, 1);
                            p++;
                        }
                        *(s32 *)&p->x0 = sxy[4];
                        *(s32 *)&p->x1 = sxy[5];
                        *(s32 *)&p->x2 = sxy[7];
                        *(s32 *)&p->x3 = sxy[8];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = ue;
                            p->v0 = ve;
                            p->u1 = uc;
                            p->v1 = vc;
                            p->u2 = ud;
                            p->v2 = vd;
                            p->u3 = cell.u3;
                            p->v3 = cell.v3;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h4ADC *)&p->r0 = m[4];
                            p->c1 = m[2];
                            p->c2 = m[3];
                            p->c3 = cell.c[3];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h4ADC(ot + z + pri, p);
                            if (semi) func_80011474_h4ADC(p, 1);
                            p->tpage &= 0xFF9F;
p->tpage |= abr;
                            p++;
                        }
                        {
                        GT3_h4ADC *t = (GT3_h4ADC *)p;
                        p = (GT_h4ADC *)(t + 1);
                        *(s32 *)&t->x0 = sxy[0];
                        *(s32 *)&t->x1 = sxy[3];
                        *(s32 *)&t->x2 = sxy[6];
                        t->u0 = cell.u0;
                        t->v0 = cell.v0;
                        t->u1 = ub;
                        t->v1 = vb;
                        t->u2 = cell.u2;
                        t->v2 = cell.v2;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h4ADC *)&t->r0 = cell.c[0];
                        t->c1 = m[1];
                        t->c2 = cell.c[2];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h4ADC(ot + z + pri, t);
                        if (semi) func_80011474_h4ADC(t, 1);
                        t->tpage &= 0xFF9F;
t->tpage |= abr;
                        }
                        {
                        GT3_h4ADC *t = (GT3_h4ADC *)p;
                        p = (GT_h4ADC *)(t + 1);
                        *(s32 *)&t->x0 = sxy[2];
                        *(s32 *)&t->x1 = sxy[8];
                        *(s32 *)&t->x2 = sxy[5];
                        t->u0 = cell.u1;
                        t->v0 = cell.v1;
                        t->u1 = cell.u3;
                        t->v1 = cell.v3;
                        t->u2 = uc;
                        t->v2 = vc;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h4ADC *)&t->r0 = cell.c[1];
                        t->c1 = cell.c[3];
                        t->c2 = m[2];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h4ADC(ot + z + pri, t);
                        if (semi) func_80011474_h4ADC(t, 1);
                        t->tpage &= 0xFF9F;
t->tpage |= abr;
                        }
                        {
                        GT3_h4ADC *t = (GT3_h4ADC *)p;
                        p = (GT_h4ADC *)(t + 1);
                        *(s32 *)&t->x0 = sxy[0];
                        *(s32 *)&t->x1 = sxy[2];
                        *(s32 *)&t->x2 = sxy[1];
                        t->u0 = cell.u0;
                        t->v0 = cell.v0;
                        t->u1 = cell.u1;
                        t->v1 = cell.v1;
                        t->u2 = ua;
                        t->v2 = va;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h4ADC *)&t->r0 = cell.c[0];
                        t->c1 = cell.c[1];
                        t->c2 = m[0];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h4ADC(ot + z + pri, t);
                        if (semi) func_80011474_h4ADC(t, 1);
                        t->tpage &= 0xFF9F;
t->tpage |= abr;
                        }
                        {
                        GT3_h4ADC *t = (GT3_h4ADC *)p;
                        p = (GT_h4ADC *)(t + 1);
                        *(s32 *)&t->x0 = sxy[6];
                        *(s32 *)&t->x1 = sxy[7];
                        *(s32 *)&t->x2 = sxy[8];
                        t->u0 = cell.u2;
                        t->v0 = cell.v2;
                        t->u1 = ud;
                        t->v1 = vd;
                        t->u2 = cell.u3;
                        t->v2 = cell.v3;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h4ADC *)&t->r0 = cell.c[2];
                        t->c1 = m[3];
                        t->c2 = cell.c[3];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h4ADC(ot + z + pri, t);
                        if (semi) func_80011474_h4ADC(t, 1);
                        t->tpage &= 0xFF9F;
t->tpage |= abr;
                        }
                    } else {
                        *(u32 *)&p->u0 = *(u32 *)&cells[n].u0;
                        *(u32 *)&p->u1 = *(u32 *)&cells[n].u1;
                        *(u16 *)&p->u2 = *(u16 *)&cells[n].u2;
                        *(u16 *)&p->u3 = *(u16 *)&cells[n].u3;
                        func_8001C244_h4ADC(k0, &col, &cells[n].c[0]);
                        func_8001C244_h4ADC(k1, &col, &cells[n].c[1]);
                        func_8001C244_h4ADC(k2, &col, &cells[n].c[2]);
                        func_8001C244_h4ADC(k3, &col, &cells[n].c[3]);
                        *(Col_h4ADC *)&p->r0 = *k0;
                        p->c1 = *k1;
                        p->c2 = *k2;
                        p->c3 = *k3;
                        p->len = 12;
                        p->code = 0x3C;
                        AddPrim_h4ADC(ot + z + pri, p);
                        if (semi) func_80011474_h4ADC(p, 1);
                        p->tpage &= 0xFF9F;
p->tpage |= abr;
                        p++;
                    }
            }
        }
    }
    {
        GT_h4ADC **pp = &D_1F800014_h4ADC;
        { s32 fk; __asm__ ("" : : "g"(fk)); /* FAKE: unused stack slot */ }
        *pp = p;
    }
}

#define gte_ldv0_h5C90(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h5C90() __asm__ volatile ("nop; nop; rtps")
#define gte_stdp_h5C90(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h5C90() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h5C90(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h5C90(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h5C90(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy_h5C90(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz_h5C90(r0) __asm__ volatile ("swc2 $19, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h5C90;
typedef struct { u8 r, g, b, c; } Col_h5C90;
typedef struct { u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2, u3, v3; Col_h5C90 c[4]; } Cell_h5C90;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; Col_h5C90 c1; s16 x1, y1; u8 u1, v1; u16 tpage; Col_h5C90 c2; s16 x2, y2; u8 u2, v2; u16 p2; Col_h5C90 c3; s16 x3, y3; u8 u3, v3; u16 p3; } GT_h5C90;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; Col_h5C90 c1; s16 x1, y1; u8 u1, v1; u16 tpage; Col_h5C90 c2; s16 x2, y2; u8 u2, v2; u16 p2; } GT3_h5C90;
extern GT_h5C90 * D_1F800014_h5C90 asm("D_1F800014");
extern s32 D_800A1204_h5C90 asm("D_800A1204");
extern s16 D_800D9AA8_h5C90 asm("D_800D9AA8");
extern s16 D_800D9AAA_h5C90 asm("D_800D9AAA");
extern s16 D_800D9AAC_h5C90 asm("D_800D9AAC");
extern s32 D_800D9AB0_h5C90 asm("D_800D9AB0");
extern void func_8001C244_h5C90(Col_h5C90 *, s32 *, Col_h5C90 *) asm("func_8001C244");
extern void func_80011474_h5C90(void *, s32) asm("func_80011474");
extern void AddPrim_h5C90(void *, void *) asm("AddPrim");
extern void DpqColor_h5C90(void *, s32, void *) asm("DpqColor");
extern void func_800A5C90_h5C90(Cell_h5C90 *cells, u32 *ot, s16 *box) asm("func_800A5C90");
void func_800A5C90_h5C90(Cell_h5C90 *cells, u32 *ot, s16 *box) {
    Sv_h5C90 v[4];
    Col_h5C90 k0[1], k1[1], k2[1], k3[1];
    s32 sz[4];
    Cell_h5C90 cell;
    s32 sxy[9];
    Col_h5C90 g[16];
    s32 d0, d1, d2, z, d3, col;
    s32 x, y;
    s32 n;
    u16 semi = D_800D9AAA_h5C90;
    s16 abr = D_800D9AAC_h5C90;
    u8 ua, va, ub, vb, uc, vc, ud, vd, ue, ve;
    s16 pri = D_800D9AA8_h5C90;
    s32 i, j, k;
    GT_h5C90 *p;

    n = 0;
    p = D_1F800014_h5C90;
    col = D_800D9AB0_h5C90;
    v[0].y = 0;
    v[1].y = 0;
    v[2].y = 0;
    v[3].y = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                    v[0].x = x;
                    v[0].z = y;
                    v[1].x = x + 0x400;
                    v[1].z = y;
                    v[2].x = x;
                    v[2].z = y - 0x400;
                    v[3].x = x + 0x400;
                    v[3].z = y - 0x400;
                    gte_ldv0_h5C90(&v[0]);
                    gte_rtps_h5C90();
                    gte_stdp_h5C90(&d0);
                    gte_ldv0_h5C90(&v[1]);
                    gte_rtps_h5C90();
                    gte_stdp_h5C90(&d1);
                    gte_ldv0_h5C90(&v[2]);
                    gte_rtps_h5C90();
                    gte_stdp_h5C90(&d2);
                    gte_nclip_h5C90();
                    gte_stopz_h5C90(&z);
                    if (z <= 0) continue;
                    gte_stsz3c_h5C90(sz);
                    gte_stsxy3_h5C90(&p->x0, &p->x1, &p->x2);
                    gte_ldv0_h5C90(&v[3]);
                    gte_rtps_h5C90();
                    gte_stdp_h5C90(&d3);
                    gte_stsxy_h5C90(&p->x3);
                    if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) continue;
                    if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) continue;
                    gte_stsz_h5C90(&sz[3]);
                    z = sz[0];
                    if (z < sz[1]) z = sz[1];
                    if (z < sz[2]) z = sz[2];
                    if (z < sz[3]) z = sz[3];
                    z >>= 2;
                    z >>= D_800A1204_h5C90;
                    if (z >> (0xE - D_800A1204_h5C90)) continue;
                    if (z < 0) continue;
                    if (z < 0x200) {
                        cell = cells[n];
                        func_8001C244_h5C90(&cell.c[0], &col, &cell.c[0]);
                        func_8001C244_h5C90(&cell.c[1], &col, &cell.c[1]);
                        func_8001C244_h5C90(&cell.c[2], &col, &cell.c[2]);
                        func_8001C244_h5C90(&cell.c[3], &col, &cell.c[3]);
                        ua = (u32)(cell.u0 + cell.u1) >> 1;
                        va = (u32)(cell.v0 + cell.v1) >> 1;
                        ub = (u32)(cell.u0 + cell.u2) >> 1;
                        vb = (u32)(cell.v0 + cell.v2) >> 1;
                        uc = (u32)(cell.u1 + cell.u3) >> 1;
                        vc = (u32)(cell.v1 + cell.v3) >> 1;
                        ud = (u32)(cell.u2 + cell.u3) >> 1;
                        vd = (u32)(cell.v2 + cell.v3) >> 1;
                        ue = (u32)(ub + uc) >> 1;
                        ve = (u32)(vb + vc) >> 1;
                        g[0] = cell.c[0];
                        g[2] = cell.c[1];
                        g[6] = cell.c[2];
                        g[8] = cell.c[3];
                        g[1].r = (cell.c[0].r + cell.c[1].r) >> 1;
                        g[1].g = (cell.c[0].g + cell.c[1].g) >> 1;
                        g[1].b = (cell.c[0].b + cell.c[1].b) >> 1;
                        g[3].r = (cell.c[0].r + cell.c[2].r) >> 1;
                        g[3].g = (cell.c[0].g + cell.c[2].g) >> 1;
                        g[3].b = (cell.c[0].b + cell.c[2].b) >> 1;
                        g[5].r = (cell.c[1].r + cell.c[3].r) >> 1;
                        g[5].g = (cell.c[1].g + cell.c[3].g) >> 1;
                        g[5].b = (cell.c[1].b + cell.c[3].b) >> 1;
                        g[7].r = (cell.c[2].r + cell.c[3].r) >> 1;
                        g[7].g = (cell.c[2].g + cell.c[3].g) >> 1;
                        g[7].b = (cell.c[2].b + cell.c[3].b) >> 1;
                        g[4].r = (g[1].r + g[2].r) >> 1;
                        g[4].g = (g[1].g + g[2].g) >> 1;
                        g[4].b = (g[1].b + g[2].b) >> 1;
                        k = 0;
                        for (i = 0; i < 3; i++) {
                            for (j = 0; j < 3; j++, k++) {
                                v[0].x = x + j * 0x200;
                                v[0].z = y - i * 0x200;
                                gte_ldv0_h5C90(&v[0]);
                                gte_rtps_h5C90();
                                gte_stsxy_h5C90(&sxy[k]);
                                gte_stdp_h5C90(&d0);
                                DpqColor_h5C90(&g[k], d0, &g[k]);
                            }
                        }
                        *(s32 *)&p->x0 = sxy[0];
                        *(s32 *)&p->x1 = sxy[1];
                        *(s32 *)&p->x2 = sxy[3];
                        *(s32 *)&p->x3 = sxy[4];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = cell.u0;
                            p->v0 = cell.v0;
                            p->u1 = ua;
                            p->v1 = va;
                            p->u2 = ub;
                            p->v2 = vb;
                            p->u3 = ue;
                            p->v3 = ve;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h5C90 *)&p->r0 = g[0];
                            p->c1 = g[1];
                            p->c2 = g[3];
                            p->c3 = g[4];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h5C90(ot + z + pri, p);
                            if (semi) func_80011474_h5C90(p, 1);
                            p->tpage &= 0xFF9F;
                            p->tpage |= abr;
                            p++;
                        }
                        *(s32 *)&p->x0 = sxy[1];
                        *(s32 *)&p->x1 = sxy[2];
                        *(s32 *)&p->x2 = sxy[4];
                        *(s32 *)&p->x3 = sxy[5];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = ua;
                            p->v0 = va;
                            p->u1 = cell.u1;
                            p->v1 = cell.v1;
                            p->u2 = ue;
                            p->v2 = ve;
                            p->u3 = uc;
                            p->v3 = vc;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h5C90 *)&p->r0 = g[1];
                            p->c1 = g[2];
                            p->c2 = g[4];
                            p->c3 = g[5];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h5C90(ot + z + pri, p);
                            if (semi) func_80011474_h5C90(p, 1);
                            p->tpage &= 0xFF9F;
                            p->tpage |= abr;
                            p++;
                        }
                        *(s32 *)&p->x0 = sxy[3];
                        *(s32 *)&p->x1 = sxy[4];
                        *(s32 *)&p->x2 = sxy[6];
                        *(s32 *)&p->x3 = sxy[7];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = ub;
                            p->v0 = vb;
                            p->u1 = ue;
                            p->v1 = ve;
                            p->u2 = cell.u2;
                            p->v2 = cell.v2;
                            p->u3 = ud;
                            p->v3 = vd;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h5C90 *)&p->r0 = g[3];
                            p->c1 = g[4];
                            p->c2 = g[6];
                            p->c3 = g[7];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h5C90(ot + z + pri, p);
                            if (semi) func_80011474_h5C90(p, 1);
                            p->tpage &= 0xFF9F;
                            p->tpage |= abr;
                            p++;
                        }
                        *(s32 *)&p->x0 = sxy[4];
                        *(s32 *)&p->x1 = sxy[5];
                        *(s32 *)&p->x2 = sxy[7];
                        *(s32 *)&p->x3 = sxy[8];
                        if (!(p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) && !(p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0)) {
                            p->u0 = ue;
                            p->v0 = ve;
                            p->u1 = uc;
                            p->v1 = vc;
                            p->u2 = ud;
                            p->v2 = vd;
                            p->u3 = cell.u3;
                            p->v3 = cell.v3;
                            p->clut = cell.clut;
                            p->tpage = cell.tpage;
                            *(Col_h5C90 *)&p->r0 = g[4];
                            p->c1 = g[5];
                            p->c2 = g[7];
                            p->c3 = g[8];
                            p->len = 12;
                            p->code = 0x3C;
                            AddPrim_h5C90(ot + z + pri, p);
                            if (semi) func_80011474_h5C90(p, 1);
                            p->tpage &= 0xFF9F;
                            p->tpage |= abr;
                            p++;
                        }
                        {
                        GT3_h5C90 *t = (GT3_h5C90 *)p;
                        p = (GT_h5C90 *)(t + 1);
                        *(s32 *)&t->x0 = sxy[0];
                        *(s32 *)&t->x1 = sxy[3];
                        *(s32 *)&t->x2 = sxy[6];
                        t->u0 = cell.u0;
                        t->v0 = cell.v0;
                        t->u1 = ub;
                        t->v1 = vb;
                        t->u2 = cell.u2;
                        t->v2 = cell.v2;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h5C90 *)&t->r0 = g[0];
                        t->c1 = g[3];
                        t->c2 = g[6];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h5C90(ot + z + pri, t);
                        if (semi) func_80011474_h5C90(t, 1);
                        t->tpage &= 0xFF9F;
                        t->tpage |= abr;
                        }
                        {
                        GT3_h5C90 *t = (GT3_h5C90 *)p;
                        p = (GT_h5C90 *)(t + 1);
                        *(s32 *)&t->x0 = sxy[2];
                        *(s32 *)&t->x1 = sxy[8];
                        *(s32 *)&t->x2 = sxy[5];
                        t->u0 = cell.u1;
                        t->v0 = cell.v1;
                        t->u1 = cell.u3;
                        t->v1 = cell.v3;
                        t->u2 = uc;
                        t->v2 = vc;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h5C90 *)&t->r0 = g[2];
                        t->c1 = g[8];
                        t->c2 = g[5];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h5C90(ot + z + pri, t);
                        if (semi) func_80011474_h5C90(t, 1);
                        t->tpage &= 0xFF9F;
                        t->tpage |= abr;
                        }
                        {
                        GT3_h5C90 *t = (GT3_h5C90 *)p;
                        p = (GT_h5C90 *)(t + 1);
                        *(s32 *)&t->x0 = sxy[0];
                        *(s32 *)&t->x1 = sxy[2];
                        *(s32 *)&t->x2 = sxy[1];
                        t->u0 = cell.u0;
                        t->v0 = cell.v0;
                        t->u1 = cell.u1;
                        t->v1 = cell.v1;
                        t->u2 = ua;
                        t->v2 = va;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h5C90 *)&t->r0 = g[0];
                        t->c1 = g[2];
                        t->c2 = g[1];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h5C90(ot + z + pri, t);
                        if (semi) func_80011474_h5C90(t, 1);
                        t->tpage &= 0xFF9F;
                        t->tpage |= abr;
                        }
                        {
                        GT3_h5C90 *t = (GT3_h5C90 *)p;
                        p = (GT_h5C90 *)(t + 1);
                        *(s32 *)&t->x0 = sxy[6];
                        *(s32 *)&t->x1 = sxy[7];
                        *(s32 *)&t->x2 = sxy[8];
                        t->u0 = cell.u2;
                        t->v0 = cell.v2;
                        t->u1 = ud;
                        t->v1 = vd;
                        t->u2 = cell.u3;
                        t->v2 = cell.v3;
                        t->clut = cell.clut;
                        t->tpage = cell.tpage;
                        *(Col_h5C90 *)&t->r0 = g[6];
                        t->c1 = g[7];
                        t->c2 = g[8];
                        t->len = 9;
                        t->code = 0x34;
                        AddPrim_h5C90(ot + z + pri, t);
                        if (semi) func_80011474_h5C90(t, 1);
                        t->tpage &= 0xFF9F;
                        t->tpage |= abr;
                        }
                    } else {
                        func_8001C244_h5C90(k0, &col, &cells[n].c[0]);
                        func_8001C244_h5C90(k1, &col, &cells[n].c[1]);
                        func_8001C244_h5C90(k2, &col, &cells[n].c[2]);
                        func_8001C244_h5C90(k3, &col, &cells[n].c[3]);
                        DpqColor_h5C90(k0, d0, &p->r0);
                        DpqColor_h5C90(k1, d1, &p->c1);
                        DpqColor_h5C90(k2, d2, &p->c2);
                        DpqColor_h5C90(k3, d3, &p->c3);
                        *(u32 *)&p->u0 = *(u32 *)&cells[n].u0;
                        *(u32 *)&p->u1 = *(u32 *)&cells[n].u1;
                        *(u16 *)&p->u2 = *(u16 *)&cells[n].u2;
                        *(u16 *)&p->u3 = *(u16 *)&cells[n].u3;
                        p->tpage = cells[n].tpage;
                        p->clut = cells[n].clut;
                        p->len = 12;
                        p->code = 0x3C;
                        AddPrim_h5C90(ot + z + pri, p);
                        if (semi) func_80011474_h5C90(p, 1);
                        p->tpage &= 0xFF9F;
                            p->tpage |= abr;
                        p++;
                    }
            }
        }
    }
    {
        GT_h5C90 **pp = &D_1F800014_h5C90;
        { s32 fk; __asm__ ("" : : "g"(fk)); /* FAKE: unused stack slot */ }
        *pp = p;
    }
}

#define gte_ldv3_h7018(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h7018() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h7018(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h7018() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h7018(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h7018(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0_h7018(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h7018() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h7018(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h7018() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h7018(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7018;
typedef struct { u8 r, g, b, c; } Col_h7018;
typedef struct { u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2, u3, v3; Col_h7018 c[4]; } Cell_h7018;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; Col_h7018 c1; s16 x1, y1; u8 u1, v1; u16 tpage; Col_h7018 c2; s16 x2, y2; u8 u2, v2; u16 p2; Col_h7018 c3; s16 x3, y3; u8 u3, v3; u16 p3; } GT_h7018;
extern GT_h7018 * D_1F800014_h7018 asm("D_1F800014");
extern s32 D_800A1204_h7018 asm("D_800A1204");
extern s16 D_800D9AA8_h7018 asm("D_800D9AA8");
extern s16 D_800D9AAA_h7018 asm("D_800D9AAA");
extern s16 D_800D9AAC_h7018 asm("D_800D9AAC");
extern s32 D_800D9AB0_h7018 asm("D_800D9AB0");
extern void func_8001C244_h7018(Col_h7018 *, s32 *, Col_h7018 *) asm("func_8001C244");
extern void func_80011474_h7018(void *, s32) asm("func_80011474");
extern void AddPrim_h7018(void *, void *) asm("AddPrim");
extern void DpqColor_h7018(void *, s32, void *) asm("DpqColor");
extern void func_800A7018_h7018(Cell_h7018 *cells, u32 *ot, s16 *box) asm("func_800A7018");
void func_800A7018_h7018(Cell_h7018 *cells, u32 *ot, s16 *box) {
    Sv_h7018 v[4];
    Col_h7018 k0[1], k1[1], k2[1], k3[1];
    s32 ua[5], va[5], ub[5], vb[5];
    Col_h7018 ca[5], cb[5];
    s32 col, flg, z;
    s32 y;
    Cell_h7018 *c;
    s32 n;
    s16 pri = D_800D9AA8_h7018;
    u16 semi = D_800D9AAA_h7018;
    s16 abr = D_800D9AAC_h7018;
    s32 x, i;
    s32 w;
    GT_h7018 *p;

    n = 0;
    p = D_1F800014_h7018;
    col = D_800D9AB0_h7018;
    v[0].y = 0;
    v[1].y = 0;
    v[2].y = 0;
    v[3].y = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            w = 0x400;
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                c = &cells[n];
                ua[0] = c->u0;
                va[0] = c->v0;
                ub[0] = c->u1;
                vb[0] = c->v1;
                ua[4] = c->u2;
                va[4] = c->v2;
                ub[4] = c->u3;
                vb[4] = c->v3;
                ua[1] = (u32)(ua[4] + ua[0] * 3) >> 2;
                va[1] = (u32)(va[4] + va[0] * 3) >> 2;
                ub[1] = (u32)(ub[4] + ub[0] * 3) >> 2;
                vb[1] = (u32)(vb[4] + vb[0] * 3) >> 2;
                ua[2] = (u32)(ua[4] + ua[0]) >> 1;
                va[2] = (u32)(va[4] + va[0]) >> 1;
                ub[2] = (u32)(ub[4] + ub[0]) >> 1;
                vb[2] = (u32)(vb[4] + vb[0]) >> 1;
                ua[3] = (u32)(ua[4] * 3 + ua[0]) >> 2;
                va[3] = (u32)(va[4] * 3 + va[0]) >> 2;
                ub[3] = (u32)(ub[4] * 3 + ub[0]) >> 2;
                vb[3] = (u32)(vb[4] * 3 + vb[0]) >> 2;
                func_8001C244_h7018(k0, &col, &c->c[0]);
                func_8001C244_h7018(k1, &col, &c->c[1]);
                func_8001C244_h7018(k2, &col, &c->c[2]);
                func_8001C244_h7018(k3, &col, &c->c[3]);
                ca[0] = *k0;
                cb[0] = *k1;
                ca[4] = *k2;
                cb[4] = *k3;
                ca[1].r = (u32)(ca[4].r + ca[0].r * 3) >> 2;
                ca[1].g = (u32)(ca[4].g + ca[0].g * 3) >> 2;
                ca[1].b = (u32)(ca[4].b + ca[0].b * 3) >> 2;
                cb[1].r = (u32)(cb[4].r + cb[0].r * 3) >> 2;
                cb[1].g = (u32)(cb[4].g + cb[0].g * 3) >> 2;
                cb[1].b = (u32)(cb[4].b + cb[0].b * 3) >> 2;
                ca[2].r = (u32)(ca[4].r + ca[0].r) >> 1;
                ca[2].g = (u32)(ca[4].g + ca[0].g) >> 1;
                ca[2].b = (u32)(ca[4].b + ca[0].b) >> 1;
                cb[2].r = (u32)(cb[4].r + cb[0].r) >> 1;
                cb[2].g = (u32)(cb[4].g + cb[0].g) >> 1;
                cb[2].b = (u32)(cb[4].b + cb[0].b) >> 1;
                ca[3].r = (u32)(ca[0].r + ca[4].r * 3) >> 2;
                ca[3].g = (u32)(ca[0].g + ca[4].g * 3) >> 2;
                ca[3].b = (u32)(ca[0].b + ca[4].b * 3) >> 2;
                cb[3].r = (u32)(cb[0].r + cb[4].r * 3) >> 2;
                cb[3].g = (u32)(cb[0].g + cb[4].g * 3) >> 2;
                cb[3].b = (u32)(cb[0].b + cb[4].b * 3) >> 2;
                for (i = 0; i < 4; i++) {
                    v[0].x = x;
                    v[0].z = y - i * 0x100;
                    v[1].x = x + w;
                    v[1].z = y - i * 0x100;
                    v[2].x = x;
                    v[2].z = y - (i + 1) * 0x100;
                    v[3].x = x + w;
                    v[3].z = y - (i + 1) * 0x100;
                    gte_ldv3_h7018(&v[0], &v[1], &v[2]);
                    gte_rtpt_h7018();
                    gte_stflg_h7018(&flg);
                    if (flg < 0) continue;
                    gte_nclip_h7018();
                    gte_stopz_h7018(&z);
                    if (z <= 0) continue;
                    gte_stsxy3_h7018(&p->x0, &p->x1, &p->x2);
                    gte_ldv0_h7018(&v[3]);
                    gte_rtps_h7018();
                    gte_stsxy_h7018(&p->x3);
                    if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) continue;
                    if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) continue;
                    gte_avsz3_h7018();
                    gte_stotz_h7018(&z);
                    z >>= D_800A1204_h7018;
                    if (z >> (0xE - D_800A1204_h7018)) continue;
                    p->u0 = ua[i];
                    p->v0 = va[i];
                    p->u1 = ub[i];
                    p->v1 = vb[i];
                    p->u2 = ua[i + 1];
                    p->v2 = va[i + 1];
                    p->u3 = ub[i + 1];
                    p->v3 = vb[i + 1];
                    p->tpage = c->tpage;
                    p->clut = c->clut;
                    *(Col_h7018 *)&p->r0 = ca[i];
                    p->c1 = cb[i];
                    p->c2 = ca[i + 1];
                    p->c3 = cb[i + 1];
                    p->len = 12;
                    p->code = 0x3C;
                    AddPrim_h7018(ot + z + pri, p);
                    if (semi) func_80011474_h7018(p, 1);
                    p->tpage &= 0xFF9F;
                    p->tpage |= abr;
                    p++;
                }
            }
        }
    }
    {
        GT_h7018 **pp = &D_1F800014_h7018;
        { s32 fk; __asm__ ("" : : "g"(fk)); /* FAKE: unused stack slot */ }
        *pp = p;
    }
}

#define gte_ldv0_h77FC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h77FC() __asm__ volatile ("nop; nop; rtps")
#define gte_stflg_h77FC(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stdp_h77FC(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h77FC() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h77FC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h77FC(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy_h77FC(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h77FC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h77FC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h77FC;
typedef struct { u8 r, g, b, c; } Col_h77FC;
typedef struct { u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2, u3, v3; Col_h77FC c[4]; } Cell_h77FC;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; Col_h77FC c1; s16 x1, y1; u8 u1, v1; u16 tpage; Col_h77FC c2; s16 x2, y2; u8 u2, v2; u16 p2; Col_h77FC c3; s16 x3, y3; u8 u3, v3; u16 p3; } GT_h77FC;
extern GT_h77FC * D_1F800014_h77FC asm("D_1F800014");
extern s32 D_800A1204_h77FC asm("D_800A1204");
extern s16 D_800D9AA8_h77FC asm("D_800D9AA8");
extern s16 D_800D9AAA_h77FC asm("D_800D9AAA");
extern s16 D_800D9AAC_h77FC asm("D_800D9AAC");
extern s32 D_800D9AB0_h77FC asm("D_800D9AB0");
extern void func_8001C244_h77FC(Col_h77FC *, s32 *, Col_h77FC *) asm("func_8001C244");
extern void func_80011474_h77FC(void *, s32) asm("func_80011474");
extern void AddPrim_h77FC(void *, void *) asm("AddPrim");
extern void DpqColor_h77FC(void *, s32, void *) asm("DpqColor");
extern void func_800A77FC_h77FC(Cell_h77FC *cells, u32 *ot, s16 *box) asm("func_800A77FC");
void func_800A77FC_h77FC(Cell_h77FC *cells, u32 *ot, s16 *box) {
    Sv_h77FC v[4];
    Col_h77FC k0[1], k1[1], k2[1], k3[1];
    s32 ua[5], va[5], ub[5], vb[5];
    Col_h77FC ca[5], cb[5];
    s32 col, flg, dp0, dp1, dp2, z, dp3;
    s32 y;
    Cell_h77FC *c;
    s32 n;
    s16 pri = D_800D9AA8_h77FC;
    u16 semi = D_800D9AAA_h77FC;
    s16 abr = D_800D9AAC_h77FC;
    s32 x, i;
    GT_h77FC *p;

    n = 0;
    p = D_1F800014_h77FC;
    col = D_800D9AB0_h77FC;
    v[0].y = 0;
    v[1].y = 0;
    v[2].y = 0;
    v[3].y = 0;
    for (y = 0x1400; y > -0x1400; y -= 0x400) {
        for (x = -0x1400; x < 0x1400; x += 0x400, n++) {
            if (x < box[0] || x >= box[2] || y > box[1] || y <= box[3]) {
                c = &cells[n];
                ua[0] = c->u0;
                va[0] = c->v0;
                ub[0] = c->u1;
                vb[0] = c->v1;
                ua[4] = c->u2;
                va[4] = c->v2;
                ub[4] = c->u3;
                vb[4] = c->v3;
                ua[1] = (u32)(ua[4] + ua[0] * 3) >> 2;
                va[1] = (u32)(va[4] + va[0] * 3) >> 2;
                ub[1] = (u32)(ub[4] + ub[0] * 3) >> 2;
                vb[1] = (u32)(vb[4] + vb[0] * 3) >> 2;
                ua[2] = (u32)(ua[4] + ua[0]) >> 1;
                va[2] = (u32)(va[4] + va[0]) >> 1;
                ub[2] = (u32)(ub[4] + ub[0]) >> 1;
                vb[2] = (u32)(vb[4] + vb[0]) >> 1;
                ua[3] = (u32)(ua[4] * 3 + ua[0]) >> 2;
                va[3] = (u32)(va[4] * 3 + va[0]) >> 2;
                ub[3] = (u32)(ub[4] * 3 + ub[0]) >> 2;
                vb[3] = (u32)(vb[4] * 3 + vb[0]) >> 2;
                func_8001C244_h77FC(k0, &col, &c->c[0]);
                func_8001C244_h77FC(k1, &col, &c->c[1]);
                func_8001C244_h77FC(k2, &col, &c->c[2]);
                func_8001C244_h77FC(k3, &col, &c->c[3]);
                ca[0] = *k0;
                cb[0] = *k1;
                ca[4] = *k2;
                cb[4] = *k3;
                ca[1].r = (u32)(ca[4].r + ca[0].r * 3) >> 2;
                ca[1].g = (u32)(ca[4].g + ca[0].g * 3) >> 2;
                ca[1].b = (u32)(ca[4].b + ca[0].b * 3) >> 2;
                cb[1].r = (u32)(cb[4].r + cb[0].r * 3) >> 2;
                cb[1].g = (u32)(cb[4].g + cb[0].g * 3) >> 2;
                cb[1].b = (u32)(cb[4].b + cb[0].b * 3) >> 2;
                ca[2].r = (u32)(ca[4].r + ca[0].r) >> 1;
                ca[2].g = (u32)(ca[4].g + ca[0].g) >> 1;
                ca[2].b = (u32)(ca[4].b + ca[0].b) >> 1;
                cb[2].r = (u32)(cb[4].r + cb[0].r) >> 1;
                cb[2].g = (u32)(cb[4].g + cb[0].g) >> 1;
                cb[2].b = (u32)(cb[4].b + cb[0].b) >> 1;
                ca[3].r = (u32)(ca[0].r + ca[4].r * 3) >> 2;
                ca[3].g = (u32)(ca[0].g + ca[4].g * 3) >> 2;
                ca[3].b = (u32)(ca[0].b + ca[4].b * 3) >> 2;
                cb[3].r = (u32)(cb[0].r + cb[4].r * 3) >> 2;
                cb[3].g = (u32)(cb[0].g + cb[4].g * 3) >> 2;
                cb[3].b = (u32)(cb[0].b + cb[4].b * 3) >> 2;
                for (i = 0; i < 4; i++) {
                    v[0].x = x;
                    v[0].z = y - i * 0x100;
                    v[1].x = x + 0x400;
                    v[1].z = y - i * 0x100;
                    v[2].x = x;
                    v[2].z = y - (i + 1) * 0x100;
                    v[3].x = x + 0x400;
                    v[3].z = y - (i + 1) * 0x100;
                    gte_ldv0_h77FC(&v[0]);
                    gte_rtps_h77FC();
                    gte_stflg_h77FC(&flg);
                    if (flg & 0x80000000) continue;
                    gte_stdp_h77FC(&dp0);
                    gte_ldv0_h77FC(&v[1]);
                    gte_rtps_h77FC();
                    gte_stflg_h77FC(&flg);
                    if (flg & 0x80000000) continue;
                    gte_stdp_h77FC(&dp1);
                    gte_ldv0_h77FC(&v[2]);
                    gte_rtps_h77FC();
                    gte_stflg_h77FC(&flg);
                    if (flg & 0x80000000) continue;
                    gte_stdp_h77FC(&dp2);
                    gte_nclip_h77FC();
                    gte_stopz_h77FC(&z);
                    if (z <= 0) continue;
                    gte_stsxy3_h77FC(&p->x0, &p->x1, &p->x2);
                    gte_ldv0_h77FC(&v[3]);
                    gte_rtps_h77FC();
                    gte_stdp_h77FC(&dp3);
                    gte_stsxy_h77FC(&p->x3);
                    if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) continue;
                    if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) continue;
                    gte_avsz3_h77FC();
                    gte_stotz_h77FC(&z);
                    z >>= D_800A1204_h77FC;
                    if (z >> (0xE - D_800A1204_h77FC)) continue;
                    p->u0 = ua[i];
                    p->v0 = va[i];
                    p->u1 = ub[i];
                    p->v1 = vb[i];
                    p->u2 = ua[i + 1];
                    p->v2 = va[i + 1];
                    p->u3 = ub[i + 1];
                    p->v3 = vb[i + 1];
                    p->tpage = c->tpage;
                    p->clut = c->clut;
                    DpqColor_h77FC(&ca[i], dp0, &p->r0);
                    DpqColor_h77FC(&cb[i], dp1, &p->c1);
                    DpqColor_h77FC(&ca[i + 1], dp2, &p->c2);
                    DpqColor_h77FC(&cb[i + 1], dp3, &p->c3);
                    p->len = 12;
                    p->code = 0x3C;
                    AddPrim_h77FC(ot + z + pri, p);
                    if (semi) func_80011474_h77FC(p, 1);
                    p->tpage &= 0xFF9F;
                    p->tpage |= abr;
                    p++;
                }
            }
        }
    }
    {
        GT_h77FC **pp = &D_1F800014_h77FC;
        { s32 fk; __asm__ ("" : : "g"(fk)); /* FAKE: unused stack slot */ }
        *pp = p;
    }
}

void func_800A8048(void **p) {
    func_8003D504((s32)p[0]);
    if (p[1]) {
        func_8003D504((s32)p[1]);
    }
    if (p[8]) {
        func_8003D504((s32)p[8]);
    }
    func_8003D504((s32)p[2]);
    func_8003D504((s32)p);
}

typedef struct { s32 a[2]; } E8_h80B8;
typedef struct { u8 a[4]; } Cl_h80B8;
typedef struct { u16 h0, h2; void *w4; } En_h80B8;
typedef struct { s32 *w0; void *w4; u8 p[0xC]; u16 h14, h16, h18, h1A; Cl_h80B8 c1C; } Sr_h80B8;
typedef struct { void *w0, *w4, *w8; u16 hC, hE, h10, h12; Cl_h80B8 c14; u8 p[6]; u16 h1E; void *w20; } Ds_h80B8;
extern void *func_8003D8F4_h80B8(s32, s32, s32) asm("func_8003D8F4");
extern void *memcpy_h80B8(void *, void *, s32) asm("memcpy");
extern void func_800A82C4_h80B8(void *, s32, void *, void *) asm("func_800A82C4");
extern void func_800A852C_h80B8(void *, s32, void *, void *) asm("func_800A852C");
Ds_h80B8 *func_800A80B8(Sr_h80B8 *s, s32 h) {
    s32 *l = s->w0;
    void *v = s->w4;
    Ds_h80B8 *o = func_8003D8F4_h80B8(0x24, h, 6);
    s32 n;

    o->w0 = func_8003D8F4_h80B8(s->h14 * 8, h, 6);
    memcpy_h80B8(o->w0, v, s->h14 * 8);
    o->hC = s->h14;
    o->hE = s->h16;
    o->h12 = s->h1A;
    o->c14 = s->c1C;
    o->w8 = func_8003D8F4_h80B8(0xAF0, h, 6);
    o->h1E = 0;
    o->w20 = 0;
    o->h10 = 0;
    o->w4 = 0;
    n = *l++;
    while (n != 0) {
        switch (((En_h80B8 *)l)->h0) {
        case 0x24:
            o->h10 = ((En_h80B8 *)l)->h2;
            o->w4 = func_8003D8F4_h80B8(((En_h80B8 *)l)->h2 * 20, h, 6);
            memcpy_h80B8(o->w4, ((En_h80B8 *)l)->w4, ((En_h80B8 *)l)->h2 * 20);
            break;
        case 0x2C:
            func_800A82C4_h80B8(v, ((En_h80B8 *)l)->h2, ((En_h80B8 *)l)->w4, o->w8);
            break;
        case 0x34:
            o->h1E = ((En_h80B8 *)l)->h2;
            o->w20 = func_8003D8F4_h80B8(((En_h80B8 *)l)->h2 * 28, h, 6);
            memcpy_h80B8(o->w20, ((En_h80B8 *)l)->w4, ((En_h80B8 *)l)->h2 * 28);
            break;
        case 0x3C:
            func_800A852C_h80B8(v, ((En_h80B8 *)l)->h2, ((En_h80B8 *)l)->w4, o->w8);
            break;
        }
        l += 2;
        n--;
    }
    return o;
}

typedef struct { s16 x, y, z, w; } S4_h82C4;
typedef struct { u8 r, g, b, c; } Cl_h82C4;
typedef struct { Cl_h82C4 c; s32 w[3]; u16 i[4]; } Fc_h82C4;
typedef struct { s32 w0, w4, w8; Cl_h82C4 c[4]; } Ot_h82C4;
/* Sort flat ground quads into a map grid, 10 cells wide. */
void func_800A82C4(S4_h82C4 *v, u16 n, Fc_h82C4 *f, Ot_h82C4 *o) {
    S4_h82C4 a, b, c, d;
    s32 x, z, k, i;
    Ot_h82C4 *q;

    k = n;
    while (k != 0) {
        a = v[f->i[0]];
        b = v[f->i[1]];
        c = v[f->i[2]];
        d = v[f->i[3]];
        a.x += 0x1400;
        a.z -= 0x1400;
        b.x += 0x1400;
        b.z -= 0x1400;
        c.x += 0x1400;
        c.z -= 0x1400;
        d.x += 0x1400;
        d.z -= 0x1400;
        x = ((a.x + b.x + c.x + d.x) >> 2) / 1024;
        z = -(((a.z + b.z + c.z + d.z) >> 2) / 1024);
        q = &o[x + z * 10];
        q->w0 = f->w[0];
        q->w4 = f->w[1];
        q->w8 = f->w[2];
        q->c[0] = f->c;
        q->c[1] = f->c;
        q->c[2] = f->c;
        q->c[3] = f->c;
        f++;
        k--;
    }
}

typedef struct { s16 x, y, z, w; } S4_h852C;
typedef struct { u8 r, g, b, c; } Cl_h852C;
typedef struct { Cl_h852C c[4]; s32 w[3]; u16 i[4]; } Fc_h852C;
typedef struct { s32 w0, w4, w8; Cl_h852C c[4]; } Ot_h852C;
/* Sort shaded ground quads into a map grid, 10 cells wide. */
void func_800A852C(S4_h852C *v, u16 n, Fc_h852C *f, Ot_h852C *o) {
    S4_h852C a, b, c, d;
    s32 x, z, k, i;
    Ot_h852C *q;

    for (k = n; k != 0; k--, f++) {
        a = v[f->i[0]];
        b = v[f->i[1]];
        c = v[f->i[2]];
        d = v[f->i[3]];
        a.x += 0x1400;
        a.z -= 0x1400;
        b.x += 0x1400;
        b.z -= 0x1400;
        c.x += 0x1400;
        c.z -= 0x1400;
        d.x += 0x1400;
        d.z -= 0x1400;
        x = ((a.x + b.x + c.x + d.x) >> 2) / 1024;
        z = -(((a.z + b.z + c.z + d.z) >> 2) / 1024);
        q = &o[x + z * 10];
        q->w0 = f->w[0];
        q->w4 = f->w[1];
        q->w8 = f->w[2];
        q->c[0] = f->c[0];
        q->c[1] = f->c[1];
        q->c[2] = f->c[2];
        q->c[3] = f->c[3];
    }
}

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800A3E3C", func_800A8798);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800A3E3C", func_800A8D98);

typedef struct N94F4 { struct N94F4 *next; } N94F4;
extern N94F4 *D_800D8690;
void func_80033F20(N94F4 *);
void func_800A94F4(u8 *a) {
    N94F4 *n = (N94F4 *)a;
    N94F4 *p = D_800D8690;
    N94F4 *prev = 0;
    while (p) {
        if (p == n) {
            if (prev) {
                prev->next = n->next;
            } else {
                D_800D8690 = n->next;
            }
        }
        p = p->next;
    }
    func_80033F20(n);
}

extern s16 D_1F800010;
void func_800A94F4(u8 *);
void func_800A9560(u8 *p) {
    s32 v = *(s32 *)(p + 4) - D_1F800010;
    *(s32 *)(p + 4) = v;
    if (v < 0) {
        func_800A94F4(p);
    }
}

typedef struct { s16 x, y, z, w; } S4_h959C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h959C;
typedef struct { s32 x, y, z, w; } V4_h959C;
typedef struct { s16 x, y, w, h; } Rc_h959C;
typedef struct Nd_h959C { struct Nd_h959C *w0; s32 w4; Rc_h959C r; } Nd_h959C;
typedef struct { s16 x, y; } S2_h959C;
extern void func_800324F0_h959C(s32, s32, S4_h959C *, Mt_h959C *) asm("func_800324F0");
extern void ApplyMatrix_h959C(Mt_h959C *, S4_h959C *, V4_h959C *) asm("ApplyMatrix");
extern Mt_h959C *D_8007ED6C_h959C asm("D_8007ED6C");
extern s16 D_8006B230_h959C asm("D_8006B230");
extern u8 D_1F800000_h959C asm("D_1F800000");
extern Nd_h959C *D_800D8690_h959C asm("D_800D8690");
extern Nd_h959C *func_8003C630_h959C(s32, void *) asm("func_8003C630");
extern void func_800A9560_h959C(void) asm("func_800A9560");
s32 func_800A959C(s32 *a, S2_h959C *o, s32 len) {
    S4_h959C v[3];
    V4_h959C w;
    Mt_h959C m;
    Rc_h959C r;
    Nd_h959C *p, *q;
    s16 h;
    s32 y = 0, t;

    func_800324F0_h959C(*a, 0xB, v, &m);
    ApplyMatrix_h959C(D_8007ED6C_h959C, v, &w);
    w.x += D_8007ED6C_h959C->t[0];
    w.y += D_8007ED6C_h959C->t[1];
    w.z += D_8007ED6C_h959C->t[2];
    h = D_8006B230_h959C;
    if (__builtin_abs(w.z) < h >> 2) {
        w.z = h >> 2;
    }
    v[0].x = w.x * h / __builtin_abs(w.z);
    v[0].y = w.y * h / __builtin_abs(w.z);
    if (v[0].x > 0x82) {
        v[0].x = 0x82;
    }
    if (v[0].x < -0x82) {
        v[0].x = -0x82;
    }
    if (v[0].y > 0x28) {
        v[0].y = 0x28;
    }
    if (v[0].y < -0x5A) {
        v[0].y = -0x5A;
    }
    o->x = v[0].x << D_1F800000_h959C;
    o->y = v[0].y << D_1F800000_h959C;
    r.w = len * 11;
    r.h = 12;
    r.x = v[0].x - r.w;
    r.y = v[0].y;
    for (p = D_800D8690_h959C; p != 0; p = p->w0) {
        if (r.x < p->r.x + p->r.w && p->r.x < r.x + r.w && r.y < p->r.y + p->r.h && p->r.y < r.y + r.h) {
            y += 0x10;
        }
    }
    q = func_8003C630_h959C(0x10, func_800A9560_h959C);
    q->w0 = D_800D8690_h959C;
    q->w4 = 0x40;
    q->r = r;
    D_800D8690_h959C = q;
    return y;
}

typedef struct { s16 x, y; } S2_h9838;
typedef struct { u8 p[0x10]; s16 h10; u8 p1[0x18]; u16 h2A; } Q_h9838;
typedef struct { s32 w0, w4; u8 p[0x72]; s16 h7A; u8 p1[6]; s16 h82; } Nd_h9838;
typedef struct { u8 p[0x14]; s32 w14; } Hd_h9838;
typedef struct { s16 h0, h2; } Fe_h9838;
typedef struct { u8 p[8]; s32 w8; } Tg_h9838;
extern void func_800A9838_h9838(Q_h9838 *) asm("func_800A9838");
extern Tg_h9838 *D_800DDF38_h9838 asm("D_800DDF38");
extern s32 func_8004227C_h9838(s32, s32, s32) asm("func_8004227C");
extern Hd_h9838 *func_80041F6C_h9838(s32) asm("func_80041F6C");
extern Fe_h9838 *func_80030814_h9838(s32, s32) asm("func_80030814");
extern Nd_h9838 *func_80034024_h9838(Hd_h9838 *) asm("func_80034024");
extern void func_800A9BF0_h9838(void) asm("func_800A9BF0");
extern void func_8003B134_h9838(Nd_h9838 *, void *) asm("func_8003B134");
extern u8 D_800D868C_h9838 asm("D_800D868C");
extern s32 func_800A959C_h9838(Q_h9838 *, S2_h9838 *, s32) asm("func_800A959C");
extern void func_80029AA4_h9838(s32, u8 *, s32, s32, s32) asm("func_80029AA4");
void func_800A9838_h9838(Q_h9838 *a) {
    u8 b[8];
    S2_h9838 v;
    s32 t = 0;
    s32 k, h, i, x;
    s32 c;
    Hd_h9838 *o;
    Fe_h9838 *e;
    Nd_h9838 *q;

    switch (a->h10) {
    case 3:
        k = func_8004227C_h9838(10, 0x76696167, D_800DDF38_h9838->w8 & 0x3F);
        break;
    case 1:
        k = func_8004227C_h9838(10, 0x76727567, D_800DDF38_h9838->w8 & 0x3F);
        break;
    default:
        k = func_8004227C_h9838(10, 0x766D6164, D_800DDF38_h9838->w8 & 0x3F);
        break;
    }
    o = func_80041F6C_h9838(k);
    e = func_80030814_h9838(o->w14, 0xF);
    c = a->h2A;
    h = e->h2;
    v.x = 0;
    v.y = 0;
    if (a->h10 == 2) {
        q = func_80034024_h9838(o);
        if (q != 0) {
            func_8003B134_h9838(q, func_800A9BF0_h9838);
            q->h7A = 0xB;
            if (D_800D868C_h9838 != 0) {
                t = func_800A959C_h9838(a, &v, 3);
            }
            q->w0 += v.x << 16;
            q->w4 += v.y << 16;
            q->h82 = t;
        }
    } else if (c != 0xFFFF) {
        func_80029AA4_h9838(c, b, 4, 0, 0);
        if (D_800D868C_h9838 != 0) {
            t = func_800A959C_h9838(a, &v, b[0]);
        }
        x = -(b[0] * 0xC0);
        i = b[0];
        for (; i != 0; i--) {
            c = b[i];
            q = func_80034024_h9838(o);
            if (q == 0) {
                break;
            }
            q->h7A = c + 1;
            q->w0 -= x << 16;
            func_8003B134_h9838(q, func_800A9BF0_h9838);
            q->w0 += v.x << 16;
            q->w4 += v.y << 16;
            q->h82 = i * 4 + t;
            x += 0x180;
        }
        e->h2 = h;
    }
}

extern u8 D_800D868C;
void *func_800309D0(s32);
void func_800A9838_p(u8 *) asm("func_800A9838");
void func_800A9A98(u8 *p) {
    if (func_800309D0(1)) {
        D_800D868C = 1;
    } else {
        D_800D868C = 0;
    }
    func_800A9838_p(p);
}

extern u8 D_800D868C;
void func_800A9838(void);
void func_800A9AE4(void) {
    D_800D868C = 1;
    func_800A9838();
}

u8 func_8003B9A8(u8 *);
extern u8 *D_800DDF38;
u8 *func_80041F6C_a9(s32) asm("func_80041F6C");
u8 *func_80034024(u8 *);
void func_8003B210(u8 *);
void func_80043B30(u8 *);
typedef struct { s16 a[3]; } S6A9;
void func_800A9B0C(u8 *a0) {
    if (func_8003B9A8(a0)) {
        u8 *p = func_80034024(func_80041F6C_a9(func_8004227C(0xA, 0x326D6164, *(s32 *)(D_800DDF38 + 8) & 0x3F)));
        if (p) {
            *(s32 *)(p + 0) = 0;
            *(s32 *)(p + 4) = 0;
            *(s32 *)(p + 8) = 0;
            *(s16 *)(p + 0x50) = 0x1000;
            *(s16 *)(p + 0x52) = 0x1000;
            *(s16 *)(p + 0x54) = 0x1000;
            *(s32 *)(p + 0) = *(s32 *)(a0 + 0);
            *(s32 *)(p + 4) = *(s32 *)(a0 + 4);
            *(s32 *)(p + 8) = *(s32 *)(a0 + 8);
            *(s32 *)(p + 0x1C) = *(s32 *)(a0 + 0x1C);
            *(s16 *)(p + 0x7A) = *(s16 *)(a0 + 0x7A);
            *(S6A9 *)(p + 0x68) = *(S6A9 *)(a0 + 0x68);
            func_8003B210(p);
        }
    }
    func_80043B30(a0);
}

void func_8003B134(u8 *, void (*)(u8 *));
extern s16 D_1F800010_s asm("D_1F800010");
void func_800A9BF0(u8 *a0) {
    s16 t = *(s16 *)(a0 + 0x82);
    if (t > 0) {
        t -= D_1F800010_s;
        if (t < 0) t = 0;
        *(s16 *)(a0 + 0x82) = t;
        return;
    }
    if (func_8003B9A8(a0)) {
        u8 *p = func_80034024(func_80041F6C_a9(func_8004227C(0xA, 0x316D6164, *(s32 *)(D_800DDF38 + 8) & 0x3F)));
        if (p) {
            *(s32 *)(p + 0) = *(s32 *)(a0 + 0);
            *(s32 *)(p + 4) = *(s32 *)(a0 + 4);
            *(s32 *)(p + 8) = 0;
            *(s16 *)(p + 0x50) = 0x1000;
            *(s16 *)(p + 0x52) = 0x1000;
            *(s16 *)(p + 0x54) = 0x1000;
            *(s32 *)(p + 0x1C) = *(s32 *)(a0 + 0x1C);
            *(s16 *)(p + 0x7A) = *(s16 *)(a0 + 0x7A);
            *(S6A9 *)(p + 0x68) = *(S6A9 *)(a0 + 0x68);
            func_8003B134(p, func_800A9B0C);
            func_8003B210(p);
        }
    }
    func_80043B30(a0);
}

s32 func_8004208C(s32, s32, s32);
u8 *func_80041F6C_(s32) asm("func_80041F6C");
void func_8003BEC4(u8 *, s32);
void func_8002CA14(s32);
extern u8 D_8006B440;
extern u8 D_800D8698;
void func_800A9D10(void) {
    s32 h;
    func_8002CA14(0x30697462);
    h = 0;
    while ((h = func_8004208C(h, 10, 0x30697462)) != 0) {
        u8 *e = func_80041F6C_(h);
        if (!(*(s32 *)(e + 0x10) & 1)) {
            func_8003BEC4(e, 1);
        }
    }
    D_8006B440 = 1;
    D_800D8698 = 0;
}

s32 func_8004208C(s32, s32, s32);
u8 *func_80041F6C_(s32) asm("func_80041F6C");
void func_8003BEC4(u8 *, s32);
void func_8002CA80(s32);
extern u8 D_8006B440;
void func_800A9D9C(void) {
    s32 h;
    func_8002CA80(0x30697462);
    h = 0;
    while ((h = func_8004208C(h, 10, 0x30697462)) != 0) {
        u8 *e = func_80041F6C_(h);
        if (*(s32 *)(e + 0x10) & 1) {
            func_8003BEC4(e, 0);
        }
    }
    D_8006B440 = 0;
}

s32 func_800A9E1C(void) {
    return 0;
}

extern s32 D_800D9AE8[];
s32 *func_800A9E24(void) {
    if (D_800D9AE8[0] == 0) {
        return 0;
    }
    return D_800D9AE8;
}

extern s32 D_800D9AB8[];
s32 *func_800A9E48(void) {
    if (D_800D9AB8[0] == 0) {
        return 0;
    }
    return D_800D9AB8;
}

void func_8003F884_(void *, s32) asm("func_8003F884");
void func_800A9E6C(s32 a0, s32 a1) {
    s32 *s = D_800D9AE8;
    func_8003F884_(s, 0x30);
    D_800D9AE8[0] = a0;
    if (a1) {
        s[5] |= 0x80;
    } else {
        s[5] &= ~0x80;
    }
}

void func_8003F884_(void *, s32) asm("func_8003F884");
void func_800A9EE0(s32 a0, s32 a1) {
    s32 *s = D_800D9AB8;
    func_8003F884_(s, 0x30);
    D_800D9AB8[0] = a0;
    if (a1) {
        s[5] |= 0x80;
    } else {
        s[5] &= ~0x80;
    }
}

typedef struct { s16 x, y, z, w; } S4_h9F54;
typedef struct { s32 x, y, z, w; } V4_h9F54;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h9F54;
typedef struct { u8 p[0xA6]; s16 hA6; } Mo_h9F54;
extern u16 D_8006B22C_h9F54 asm("D_8006B22C");
extern void func_800324F0_h9F54(Mo_h9F54 *, s32, S4_h9F54 *, Mt_h9F54 *) asm("func_800324F0");
extern s32 func_80025114_h9F54(s32) asm("func_80025114");
extern s32 func_80025044_h9F54(s32) asm("func_80025044");
extern void Square0_h9F54(V4_h9F54 *, V4_h9F54 *) asm("Square0");
extern s32 SquareRoot0_h9F54(s32) asm("SquareRoot0");
extern s32 func_80027684_h9F54(s32, s32) asm("func_80027684");
extern void func_80032E60_h9F54(S4_h9F54 *, S4_h9F54 *, s32, s32) asm("func_80032E60");
extern S4_h9F54 D_8006B21C_h9F54 asm("D_8006B21C");
extern S4_h9F54 D_8006B214_h9F54 asm("D_8006B214");
extern void func_800318BC_h9F54(void) asm("func_800318BC");
void func_800A9F54(Mo_h9F54 **a, Mo_h9F54 **b, s32 f)
{
  S4_h9F54 p;
  S4_h9F54 q;
  Mt_h9F54 m;
  V4_h9F54 d;
  V4_h9F54 e;
  Mo_h9F54 *o = *a;
  Mo_h9F54 *t = *b;
  s32 r;
  D_8006B22C_h9F54 = 0;
  func_800324F0_h9F54(t, 3, &q, &m);
  if (t == o)
  {
    func_800324F0_h9F54(o, 2, &p, &m);
 do { p.z += (func_80025114_h9F54(o->hA6 + 0x800) * 0x900) / 4096; p.x += (func_80025044_h9F54(o->hA6 + 0x800) * 0x900) / 4096; } while (0);
  }
  else
  {
    func_800324F0_h9F54(o, 2, &p, &m);
  }
  d.x = q.x - p.x;
  d.y = q.y - p.y;
  d.z = q.z - p.z;
  Square0_h9F54(&d, &e);
  if (SquareRoot0_h9F54((e.x + e.y) + e.z) < 0xA00)
  {
    r = func_80027684_h9F54(p.z - q.z, p.x - q.x);
    p.x = q.x + ((func_80025114_h9F54(r) * 0x900) / 4096);
    p.z = q.z + ((func_80025044_h9F54(r) * 0x900) / 4096);
  }
  if (f != 0)
  {
    func_80032E60_h9F54(&p, &q, 0x200, f);
  }
  else
  {
    D_8006B21C_h9F54.x = q.x;
    D_8006B21C_h9F54.y = q.y;
    D_8006B21C_h9F54.z = q.z;
    D_8006B214_h9F54.x = p.x;
    D_8006B214_h9F54.y = p.y;
    D_8006B214_h9F54.z = p.z;
    func_800318BC_h9F54();
  }
}

extern s8 D_8006B47C;
extern s8 D_8006B47D;
void VSync(s32);
void func_800AA188(void) {
    s32 m;
    if (D_8006B47C == 0 || (m = D_8006B47D) == 1) {
        m = 0;
    }
    VSync(m);
}

extern s32 D_800D8694;
void func_80041C0C(s32);
void func_800AA1CC(void) {
    if (D_800D8694) {
        func_80041C0C(D_800D8694);
        D_800D8694 = 0;
    }
}

typedef struct { s32 x, y, z, w; } V4_hA204;
typedef struct { s16 x, y, z, w; } Sv_hA204;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hA204;
typedef struct { u8 p[0x84]; V4_hA204 v84; u8 p1[0x12]; s16 hA6; } Kz_hA204;
typedef struct { Kz_hA204 *m; } Ac_hA204;
extern void func_800AA204_hA204(void) asm("func_800AA204");
extern void func_80031AC0_hA204(Mt_hA204 *, s32, s32) asm("func_80031AC0");
extern Ac_hA204 *func_800309D0_hA204(s32) asm("func_800309D0");
extern Ac_hA204 *func_8003099C_hA204(s32) asm("func_8003099C");
extern s32 func_80027684_hA204(s32, s32) asm("func_80027684");
void func_800AA204_hA204(void) {
    Mt_hA204 m4, m3;
    Sv_hA204 a, b;
    Ac_hA204 *o;
    Kz_hA204 *k;
    s32 i;

    func_80031AC0_hA204(&m3, 3, 0);
    func_80031AC0_hA204(&m4, 4, 0);
    a.x = m3.t[0];
    a.y = m3.t[1];
    a.z = m3.t[2];
    b.x = m4.t[0];
    b.y = m4.t[1];
    b.z = m4.t[2];
    for (i = 0; ; i++) {
        o = func_800309D0_hA204(i);
        if (o == 0) {
            break;
        }
        k = o->m;
        if (a.z == k->v84.z >> 12 && a.x == k->v84.x >> 12) {
            k->hA6 = -func_80027684_hA204(-a.z, -a.x) - 0x400;
        } else {
            k->hA6 = -func_80027684_hA204(a.z - (k->v84.z >> 12), a.x - (k->v84.x >> 12)) - 0x400;
        }
    }
    for (i = 0; ; i++) {
        o = func_8003099C_hA204(i);
        if (o == 0) {
            break;
        }
        k = o->m;
        if (b.z == k->v84.z >> 12 && b.x == k->v84.x >> 12) {
            k->hA6 = -func_80027684_hA204(-b.z, -b.x) - 0x400;
        } else {
            k->hA6 = -func_80027684_hA204(b.z - (k->v84.z >> 12), b.x - (k->v84.x >> 12)) - 0x400;
        }
    }
}

typedef struct { u8 p[0x7E]; u16 h7E; } W7_hA380;
typedef struct { W7_hA380 *w0; u8 p[0xA]; s16 hE; u8 p0[4]; u32 w14; u16 h18; u8 p1[0x15]; u8 b2F; } Ac_hA380;
extern Ac_hA380 *func_8003099C_hA380(s32) asm("func_8003099C");
extern s16 *func_80030968_hA380() asm("func_80030968");
extern Ac_hA380 *func_80030934_hA380(s32) asm("func_80030934");
extern void func_80029F58_hA380(s32) asm("func_80029F58");
extern void func_80032D78_hA380(s32) asm("func_80032D78");
extern u8 D_800D8698_hA380 asm("D_800D8698");
extern void func_8004A87C_hA380(s32, s32, s32) asm("func_8004A87C");
extern u8 D_800D9B18_hA380 asm("D_800D9B18");
extern s32 func_80041F0C_hA380(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_hA380(s32) asm("func_80041F6C");
extern s32 func_80033974_hA380(s32, s32) asm("func_80033974");
extern s32 D_8006AF54_hA380 asm("D_8006AF54");
extern void func_8003F940_hA380(s32, s32, s32, s32) asm("func_8003F940");
extern void func_8002B41C_hA380() asm("func_8002B41C");
extern s32 D_800A125C_hA380 asm("D_800A125C");
extern s32 D_800D9B1C_hA380 asm("D_800D9B1C");
void func_800AA380(void) {
    Ac_hA380 *p, *o;
    W7_hA380 *w;
    s32 i, t;

    p = func_8003099C_hA380(0);
    if (func_80030968_hA380() != 0 && *func_80030968_hA380() == 2 && p != 0 && p->hE != 0) {
        for (i = 0; (o = func_80030934_hA380(i)) != 0; i++) {
            w = o->w0;
            if (w->h7E & 1) {
                o->w14 |= 0x100;
            } else {
                o->w14 &= ~0x100;
            }
            if (w->h7E & 0x200) {
                o->w14 |= 0x1000000;
            } else {
                o->w14 &= ~0x1000000;
            }
        }
        func_80029F58_hA380(0);
        func_80032D78_hA380(0);
        if (D_800D8698_hA380 == 0) {
            func_8004A87C_hA380(0, 0x6D, 0xE6);
        }
        if (p->b2F != 0x3F && p->b2F != 0) {
            t = func_80041F0C_hA380(0x25, (D_800D9B18_hA380 << 24) + 0x30306863);
            if (t != 0) {
                D_8006AF54_hA380 = func_80033974_hA380(func_80041F6C_hA380(t), 1);
                if (p->h18 > 0x40) {
                    func_8003F940_hA380(0x6E69736D, 0x100, 0x80, 0x7F);
                } else {
                    func_8003F940_hA380(0x676E6973, 0x100, 0x80, 0x7F);
                }
            }
        }
        func_8002B41C_hA380();
        D_800D9B1C_hA380 = D_800A125C_hA380;
    }
}

s32 func_8002A1DC(u8 *, s32);
s32 func_8002A228(s32);
s32 func_8002AAAC(s32, s32);
s32 func_8002AD1C(u8 *, s32, s32);
s32 func_8002BC6C();
s32 func_8002E660(s32);
s16 *func_80030968();
u8 *func_8003099C(s32);
s32 func_80041AEC(s32);
s32 func_80041F0C(s32, s32);
s32 func_80042004(s32);
s32 func_800AA204();
s32 func_800B600C();
extern s32 D_8006AF54;
extern u8 D_800D9B18;

void func_800AA544(void) {
    s32 key;
    s32 h;
    s32 e;
    s32 i;
    u8 c;

    if (D_8006AF54 != 0) {
        key = 0x30306863;
        key += D_800D9B18 << 24;
        func_80041AEC(D_8006AF54);
        i = 1;
        func_80042004(D_8006AF54);
        func_8002A228(key);
        func_800AA204();
        h = func_80041F0C(0x10, key);
        while (func_8003099C(i) != NULL) {
            e = func_8002AAAC(h, 1);
            func_8002AD1C(func_80041F6C(e), i, 0);
            func_8002A1DC(func_80041F6C(e), *(s32 *)(e + 4));
            i++;
        }
        c = func_8003099C(0)[0x2F];
        if (c != 0x3F && c != 0) {
            func_800B600C();
        }
    }
    if (func_80030968() != NULL && *func_80030968() == 2) {
        func_8002E660(*(s16 *)(func_8003099C(0) + 0xE) - 1);
        if (D_8006AF54 == 0) {
            func_8002BC6C();
        }
    }
}

extern u8 *func_8003099C_hA698(s32) asm("func_8003099C");
extern u8 D_800D9B18_hA698 asm("D_800D9B18");
extern s16 D_8006B476_hA698 asm("D_8006B476");
extern void func_800AA380_hA698(void) asm("func_800AA380");
extern void func_800AA544_hA698(void) asm("func_800AA544");
extern void func_8003BC80_hA698(s32) asm("func_8003BC80");
extern u8 D_80043A20_hA698[] asm("D_80043A20");
#define SetStack_hA698(addr) __asm__ volatile("addu $8, %0, $0" : : "r"(addr) : "$8"); __asm__ volatile("sw $29, 0($8)"); __asm__ volatile("addiu $8, $8, -4" : : : "memory"); __asm__ volatile("addu $29, $8, $0")
#define ResetStack_hA698() __asm__ volatile("addiu $29, $29, 4"); __asm__ volatile("lw $29, 0($29)" : : : "memory")
void func_800AA698(void) {
    u8 *p = func_8003099C_hA698(0);
    s32 bit;
    register s32 sp asm("$29");

    D_800D9B18_hA698 = 0;
    bit = 1;
    do {
        if (p[0x2F] & bit) goto found; /* FAKE: a break here would rotate the loop */
        bit <<= 1;
    } while (++D_800D9B18_hA698 < 5);
found:
    if (sp < 0) {
        SetStack_hA698(0x1F800380);
        func_800AA380_hA698();
        ResetStack_hA698();
    } else {
        func_800AA380_hA698();
    }
    if (D_8006B476_hA698 == 0) {
        SetStack_hA698(D_80043A20_hA698);
    }
    D_8006B476_hA698++;
    func_800AA544_hA698();
    if (--D_8006B476_hA698 == 0) {
        ResetStack_hA698();
    }
    if (D_8006B476_hA698 < 0) {
        D_8006B476_hA698 = 0;
    }
    func_8003BC80_hA698(0);
}

extern u8 D_8006B3F4;
extern s32 D_800A125C;
extern s32 D_800D9B1C;
extern u8 D_803483BC;

void func_800AA7BC(void) {
    s32 i;
    u8 *e;
    u8 *o;
    u8 *p;

    if (D_8006B3F4 == 0 || D_803483BC == 0) {
        func_8002C130();
    }
    e = (u8 *)func_8003099C(0);
    if (func_80030968() != NULL && *(s16 *)func_80030968() == 2) {
        D_800D8688 = 100;
        D_800A125C = D_800D9B1C;
        if (D_800D8698 == 0) {
            func_8004A87C(0, 0x60, 0x7F);
        }
        if (e != NULL) {
            func_8009B0D8(*(u8 **)e, 0xB, 0);
        }
    }
    i = 0;
    if (*(s16 *)func_80030968() == 2) {
        while ((e = (u8 *)func_80030934(i)) != NULL) {
            o = *(u8 **)e;
            if (e[0x17] & 1) {
                *(u16 *)(o + 0x7E) = *(u16 *)(o + 0x7E) | 0x200;
            } else {
                *(u16 *)(o + 0x7E) = *(u16 *)(o + 0x7E) & 0xFDFF;
            }
            if (*(s32 *)(o + 0x1FC) != 0) {
                func_800957BC(o);
            }
            if (!(*(s32 *)(e + 0x14) & 1)) {
                func_8009B0D8(o, 1, 0);
            }
            p = *(u8 **)(o + 0xBC);
            if (p != NULL) *(s16 *)(p + 0x26) = 0;
            p = *(u8 **)(o + 0xE0);
            if (p != NULL) *(s16 *)(p + 0x26) = 0;
            i++;
        }
    }
}

#define SetSpad_hA94C(a) { __asm__ volatile("addu $8,%0,$0" : : "r"(a) : "$8", "memory"); __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); __asm__ volatile("addu $29,$8,$0" : : : "$8", "memory"); }
#define ResetSpad_hA94C() { __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); __asm__ volatile("lw $29,0($29)" : : : "$8", "memory"); }
extern s16 D_8006B476_hA94C asm("D_8006B476");
extern u32 D_80043A20_hA94C asm("D_80043A20");
void func_800AA7BC_hA94C(void) asm("func_800AA7BC");
/* Run func_800AA7BC on its own stack; nested calls keep the current one. */
void func_800AA94C(void) {
    if (D_8006B476_hA94C == 0) {
        SetSpad_hA94C(&D_80043A20_hA94C);
    }
    D_8006B476_hA94C++;
    func_800AA7BC_hA94C();
    D_8006B476_hA94C--;
    if (D_8006B476_hA94C == 0) {
        ResetSpad_hA94C();
    }
    if (D_8006B476_hA94C < 0) {
        D_8006B476_hA94C = 0;
    }
}
