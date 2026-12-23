#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b2_b701(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2_1C5FE8_b701(void) asm("func_801C5FE8");
void func_801CAFCC_b2_1C6030_b701(void) asm("func_801C6030");
void func_801CB138_b2_1C61B0_b701(void) asm("func_801C61B0");
void func_801CAE84_b2_1C5EB4_b701(s32) asm("func_801C5EB4");
/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2_1C5FE8_b701();
        break;
    case 0x180:
        func_801CAE84_b2_1C5EB4_b701(arg1);
        break;
    case 1:
        func_801CAFCC_b2_1C6030_b701();
        break;
    case 2:
        func_801CB138_b2_1C61B0_b701();
        ret = func_8002CEB4_b2_b701(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2_b701(mode, arg1);
        break;
    }
    return ret;
}

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5EB4;
typedef struct { s16 x, y, w, h; } Rc_h5EB4;
typedef struct { u8 p[0x76]; u16 h76; } Kz_h5EB4;
typedef struct { Kz_h5EB4 *m; } Ac_h5EB4;
extern s32 D_801C68A0_h5EB4 asm("D_801C68A0");
extern s32 D_801C68A4_h5EB4 asm("D_801C68A4");
extern s32 D_801C68A8_h5EB4 asm("D_801C68A8");
extern s32 D_801C6ACC_h5EB4 asm("D_801C6ACC");
extern s32 D_801C6AD4_h5EB4 asm("D_801C6AD4");
extern Ac_h5EB4 *D_801C68B4_h5EB4 asm("D_801C68B4");
extern u16 D_801C68C0_h5EB4[] asm("D_801C68C0");
extern Ac_h5EB4 *func_8003099C_h5EB4(s32) asm("func_8003099C");
extern void StoreImage_h5EB4(Rc_h5EB4 *, u16 *) asm("StoreImage");
extern void LoadImage_h5EB4(Rc_h5EB4 *, u16 *) asm("LoadImage");
extern void DrawSync_h5EB4(s32) asm("DrawSync");
/* Start: keep the arguments and make an all-white copy of the palette. */
void func_801C5EB4(Ev_h5EB4 *e) {
    Rc_h5EB4 r;
    u16 *p;
    s32 i;
    u32 c;

    D_801C68A0_h5EB4 = 0x180;
    D_801C68A4_h5EB4 = 0;
    D_801C68A8_h5EB4 = e->h[2];
    D_801C6ACC_h5EB4 = e->h[4];
    D_801C6AD4_h5EB4 = e->h[5];
    D_801C68B4_h5EB4 = func_8003099C_h5EB4(0);
    c = D_801C68B4_h5EB4->m->h76;
    r.x = (c & 0x3F) << 4;
    r.y = c >> 6;
    r.w = 0x100;
    r.h = 1;
    StoreImage_h5EB4(&r, D_801C68C0_h5EB4);
    DrawSync_h5EB4(0);
    p = D_801C68C0_h5EB4;
    for (i = 0; i < 0x100; i++) {
        if (*p != 0) {
            *p = 0xFFFF;
        }
        p++;
    }
    r.x = 0x100;
    r.y = 0xEC;
    r.w = 0x100;
    r.h = 1;
    LoadImage_h5EB4(&r, D_801C68C0_h5EB4);
    DrawSync_h5EB4(0);
    r.y++;
    LoadImage_h5EB4(&r, D_801C68C0_h5EB4);
    DrawSync_h5EB4(0);
}

extern s32 *D_801C68B4_h5FE8 asm("D_801C68B4");
extern u8 D_801C686C_h5FE8[] asm("D_801C686C");
extern s32 *func_8003099C_h5FE8() asm("func_8003099C");
extern void func_800961A4_h5FE8() asm("func_800961A4");
extern void func_80029C68_h5FE8() asm("func_80029C68");
extern void func_8002E5B8_h5FE8() asm("func_8002E5B8");
void func_801C5FE8(void) {
    s32 *p = func_8003099C_h5FE8(0);
    s32 q = *p;
    D_801C68B4_h5FE8 = p;
    func_800961A4_h5FE8(q, 1);
    func_80029C68_h5FE8(D_801C686C_h5FE8);
    func_8002E5B8_h5FE8();
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h6030;
typedef struct { Kz_h6030 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h6030;
extern s16 D_1F800010_h6030 asm("D_1F800010");
extern s32 D_801C689C_h6030 asm("D_801C689C");
extern Ac_h6030 *func_8003099C_h6030(s32) asm("func_8003099C");
extern Ac_h6030 *D_801C68B4_h6030 asm("D_801C68B4");
extern s32 D_801C68A0_h6030 asm("D_801C68A0");
extern s32 D_801C68A4_h6030 asm("D_801C68A4");
extern s32 D_801C68A8_h6030 asm("D_801C68A8");
extern s32 D_801C6ACC_h6030 asm("D_801C6ACC");
extern s32 D_801C6AD4_h6030 asm("D_801C6AD4");
extern void func_800961A4_h6030(Kz_h6030 *, s32) asm("func_800961A4");
extern s32 D_800A1258_h6030 asm("D_800A1258");
extern s32 D_8007ED6C_h6030 asm("D_8007ED6C");
extern s32 D_800A1274_h6030 asm("D_800A1274");
extern void func_80096888_h6030(Kz_h6030 *) asm("func_80096888");
extern void func_80094140_h6030(Kz_h6030 *) asm("func_80094140");
extern void func_80094318_h6030(Kz_h6030 *) asm("func_80094318");
extern void func_80096190_h6030(Kz_h6030 *, s32) asm("func_80096190");
extern void func_800961C8_h6030(Kz_h6030 *, s32) asm("func_800961C8");
extern void func_801C67D0_h6030(Kz_h6030 *, s32) asm("func_801C67D0");
extern s32 D_8007EE0C_h6030 asm("D_8007EE0C");
void func_801C6030(void) {
    Kz_h6030 *k;
    u16 t;
    s32 unused[2];

    D_801C689C_h6030 += D_1F800010_h6030;
    D_801C68B4_h6030 = func_8003099C_h6030(0);
    k = D_801C68B4_h6030->m;
    if (D_801C68A0_h6030 == 0x180) {
        D_801C68A4_h6030 += D_1F800010_h6030;
        if (D_801C68A4_h6030 > D_801C68A8_h6030) {
            D_801C68A0_h6030 = 0;
            func_800961A4_h6030(k, 2);
            k->y84 = 0;
        } else {
            k->y84 += D_801C6ACC_h6030 * D_1F800010_h6030 << 12;
            func_800961A4_h6030(k, 1);
            D_800A1258_h6030 = 0;
            D_800A1274_h6030 = D_8007ED6C_h6030;
            func_80096888_h6030(k);
            func_80094140_h6030(k);
            func_80094318_h6030(k);
            func_80096190_h6030(k, 2);
            if (D_801C6AD4_h6030 == 0) {
                func_800961C8_h6030(k, 1);
            }
            func_801C67D0_h6030(k, D_8007EE0C_h6030);
            if (D_801C6AD4_h6030 == 0) {
                func_800961C8_h6030(k, 2);
                t = k->h76;
                k->h76 = 0x3B10;
                func_801C67D0_h6030(k, D_8007EE0C_h6030);
                k->h76 = t;
            }
            func_80096190_h6030(k, 1);
        }
    }
}

s32 func_80029C94_b107(s32 *) asm("func_80029C94");
u8 **func_8003099C_b107(s32) asm("func_8003099C");
s32 func_8009635C_b107(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C686C_b107 asm("D_801C686C");
extern u8 **D_801C68B4_b107 asm("D_801C68B4");

void func_801C61B0(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b107(0);
    temp_s0 = *temp_v0;
    D_801C68B4_b107 = temp_v0;
    func_8009635C_b107(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b107(&D_801C686C_b107);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6204;
typedef struct { s32 vx, vy, vz; } V3_h6204;
extern s32 D_801C68A0_h6204 asm("D_801C68A0");
void func_801C6204(SV_h6204 *in, SV_h6204 *out, s8 *nrm) {
    s32 nw;
    V3_h6204 unused;
    s32 d;

    unused.vx = unused.vy = unused.vz = 0;
    if (D_801C68A0_h6204 == 0x180) {
{
        nw = in->vy;
        d = nw;
}
        if (d >= -0xC7) {
            d += 0xC8;
            out->vx = in->vx + (d * nrm[0] >> 8);
            out->vz = in->vz + (d * nrm[2] >> 8);
            out->vy = 0;
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h63D8_h6288;
typedef struct { u8 r, g, b, cd; } CV_h63D8_h6288;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h63D8_h6288;
typedef struct { u8 pad[0x24]; Mx_h63D8_h6288 m; u8 pad2[0x6C - 0x44]; } Bone_h63D8_h6288;
typedef struct { s32 *hdr; u8 pad[0xB0]; Bone_h63D8_h6288 *bones; } Obj_h63D8_h6288;
#define gte_ldv0_h63D8_h6288(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h63D8_h6288() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_rt_h63D8_h6288() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stsv_h63D8_h6288(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetRotMatrix_h63D8_h6288(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h63D8_h6288(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
void SetRotMatrix_h63D8_h6288(Mx_h63D8_h6288 *) asm("SetRotMatrix");
void SetTransMatrix_h63D8_h6288(Mx_h63D8_h6288 *) asm("SetTransMatrix");
void func_801C6204_h6288(SV_h63D8_h6288 *, SV_h63D8_h6288 *, void *) asm("func_801C6204");
void LoadAverageShort12_h63D8_h6288(SV_h63D8_h6288 *, SV_h63D8_h6288 *, s32, s32, SV_h63D8_h6288 *) asm("LoadAverageShort12");
/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void func_801C6288(Obj_h63D8_h6288 *obj, SV_h63D8_h6288 *out, CV_h63D8_h6288 *outn) {
    s32 unused[2];
    CV_h63D8_h6288 cv;
    SV_h63D8_h6288 sv, va, vb;
    s32 unused2[4];
    Mx_h63D8_h6288 m0, m1;
    s32 *tbl;
    s32 n, cnt;
    s32 *w, *e;
    CV_h63D8_h6288 *nrm;
    SV_h63D8_h6288 *v;
    Bone_h63D8_h6288 *bones;

    tbl = (s32 *)obj->hdr[1];
    n = *tbl++;
    bones = obj->bones;
    while (--n != -1) {
        e = (s32 *)*tbl++;
        nrm = (CV_h63D8_h6288 *)e[2];
        cnt = e[3];
        v = (SV_h63D8_h6288 *)e[4];
        w = e + 5;
        while (--cnt != -1) {
            s32 num, b;

            num = *w++;
            b = num >> 16;
            num &= 0xFFFF;
            SetRotMatrix_h63D8_h6288(&bones[b].m);
            SetTransMatrix_h63D8_h6288(&bones[b].m);
            do {
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8_h6288(&sv);
                gte_rtv0_h63D8_h6288();
                gte_stsv_h63D8_h6288(&sv);
                nrm += 1;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn = cv;
                gte_ldv0_h63D8_h6288(v);
                gte_rt_h63D8_h6288();
                v++;
                gte_stsv_h63D8_h6288(out);
                func_801C6204_h6288(out, out, outn);
                out++;
                outn++;
            } while (--num);
        }
        cnt = *w++;
        v = (SV_h63D8_h6288 *)*w++;
        while (--cnt != -1) {
            s32 num, b1, b0, w1, w0;

            num = *w++;
            b1 = *w++;
            b0 = *w++;
            w1 = b1 >> 16;
            b1 &= 0xFFFF;
            w0 = b0 >> 16;
            b0 &= 0xFFFF;
            m0 = bones[b0].m;
            m1 = bones[b1].m;
            do {
                gte_SetRotMatrix_h63D8_h6288(&m0);
                gte_SetTransMatrix_h63D8_h6288(&m0);
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8_h6288(&sv);
                gte_rtv0_h63D8_h6288();
                gte_stsv_h63D8_h6288(&sv);
                nrm++;
                nrm++;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn = cv;
                gte_ldv0_h63D8_h6288(v);
                gte_rt_h63D8_h6288();
                v++;
                gte_stsv_h63D8_h6288(&va);
                gte_SetRotMatrix_h63D8_h6288(&m1);
                gte_SetTransMatrix_h63D8_h6288(&m1);
                gte_ldv0_h63D8_h6288(v);
                gte_rt_h63D8_h6288();
                v++;
                gte_stsv_h63D8_h6288(&vb);
                LoadAverageShort12_h63D8_h6288(&va, &vb, w0, w1, out);
                func_801C6204_h6288(out, out, outn);
                outn++;
                out++;
            } while (--num);
        }
    }
}

void func_801C67A4(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

s32 func_80097918_b2(s32, s32, s32) asm("func_80097918");
s32 SetRotMatrix_b2(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b2(s32) asm("SetTransMatrix");
s32 func_8009CDDC_b2(s32, s32) asm("func_8009CDDC");
s32 func_801C6288_b2(s32, s32, s32) asm("func_801C6288");
extern s32 D_800A123C_b2 asm("D_800A123C");
extern s32 D_800A1240_b2 asm("D_800A1240");
extern s32 D_800A1274_b2 asm("D_800A1274");

void func_801C67D0(s32 arg0, s32 arg1) {
    func_80097918_b2(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_801C6288_b2(arg0, D_800A123C_b2, D_800A1240_b2);
    SetRotMatrix_b2(D_800A1274_b2);
    SetTransMatrix_b2(D_800A1274_b2);
    func_8009CDDC_b2(arg0, arg1);
}
