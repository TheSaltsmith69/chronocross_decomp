#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b703(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F7C_b703(void) asm("func_801C5F7C");
void func_801CAEC8_b0_b0_1C5EF8_b703(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F20_b703(s32) asm("func_801C5F20");
void func_801CB0C0_b0_b0_1C5F60_b703(s32) asm("func_801C5F60");
void func_801CB134_b0_b0_1C5FC0_b703(void) asm("func_801C5FC0");
void func_801CB4CC_b0_b0_1C632C_b703(void) asm("func_801C632C");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F7C_b703();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b703(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F20_b703(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F60_b703(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C5FC0_b703();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C632C_b703();
        ret = func_8002CEB4_b0_b0_b703(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b703(mode, arg1);
        break;
    }
    return ret;
}

extern s32 D_801C6A84_b95 asm("D_801C6A84");
extern s32 D_801C6A88_b95 asm("D_801C6A88");
extern s32 D_801C6AA0_b95 asm("D_801C6AA0");

void func_801C5EF8(u8 *arg0) {
    D_801C6A88_b95 = 0x180;
    D_801C6AA0_b95 = (s32) *(s16 *)(arg0 + 8);
    D_801C6A84_b95 = (s32) *(s16 *)(arg0 + 4);
}

extern s32 D_801C6A78_b96 asm("D_801C6A78");
extern s32 D_801C6A7C_b96 asm("D_801C6A7C");
extern s32 D_801C6A80_b96 asm("D_801C6A80");
extern s32 D_801C6A84_b96 asm("D_801C6A84");
extern s32 D_801C6A88_b96 asm("D_801C6A88");

void func_801C5F20(u8 *arg0) {
    D_801C6A88_b96 = 0x181;
    D_801C6A80_b96 = (s32) *(s16 *)(arg0 + 0xE);
    D_801C6A78_b96 = (s32) *(s16 *)(arg0 + 0xC);
    D_801C6A7C_b96 = (s32) *(s16 *)(arg0 + 0x10);
    D_801C6A84_b96 = (s32) *(s16 *)(arg0 + 4);
}

extern s32 D_801C6A84_b97 asm("D_801C6A84");
extern s32 D_801C6A88_b97 asm("D_801C6A88");

void func_801C5F60(u8 *arg0) {
    D_801C6A88_b97 = 0x182;
    D_801C6A84_b97 = (s32) *(s16 *)(arg0 + 4);
}

s32 func_80029C68_b98(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b98() asm("func_8002E5B8");
extern s32 D_801C6A0C_b98 asm("D_801C6A0C");
extern s32 D_801C6A6C_b98 asm("D_801C6A6C");
extern s32 D_801C6A70_b98 asm("D_801C6A70");
extern s32 D_801C6A74_b98 asm("D_801C6A74");

void func_801C5F7C(void) {
    D_801C6A6C_b98 = 0;
    D_801C6A70_b98 = 0;
    D_801C6A74_b98 = 0;
    func_80029C68_b98(&D_801C6A0C_b98);
    func_8002E5B8_b98();
}

typedef struct { s32 x, y, z, w; } V4_h5FC0;
typedef struct { u8 r, g, b, c; } Cl_h5FC0;
typedef struct { u8 p[0x2A]; s16 h2A; Cl_h5FC0 c2C; u8 p1[0x54]; V4_h5FC0 t84; } Mo_h5FC0;
extern void func_801C5FC0_h5FC0(void) asm("func_801C5FC0");
extern s16 D_1F800010_h5FC0 asm("D_1F800010");
extern Mo_h5FC0 **func_800309D0_h5FC0(s32) asm("func_800309D0");
extern Mo_h5FC0 **D_801C6A94_h5FC0 asm("D_801C6A94");
extern void func_800961A4_h5FC0(Mo_h5FC0 *, s32) asm("func_800961A4");
extern s32 D_801C6A88_h5FC0 asm("D_801C6A88");
extern s32 D_801C6A84_h5FC0 asm("D_801C6A84");
extern s32 D_801C6A6C_h5FC0 asm("D_801C6A6C");
extern s32 D_801C6AA0_h5FC0 asm("D_801C6AA0");
extern s32 D_801C6A74_h5FC0 asm("D_801C6A74");
extern s32 D_801C6A7C_h5FC0 asm("D_801C6A7C");
extern s32 D_801C6A70_h5FC0 asm("D_801C6A70");
extern s32 D_801C6A78_h5FC0 asm("D_801C6A78");
extern s32 D_8007EE0C_h5FC0 asm("D_8007EE0C");
extern void func_80096888_h5FC0(Mo_h5FC0 *) asm("func_80096888");
extern void func_80094140_h5FC0(Mo_h5FC0 *) asm("func_80094140");
extern void func_80094318_h5FC0(Mo_h5FC0 *) asm("func_80094318");
extern void func_80096190_h5FC0(Mo_h5FC0 *, s32) asm("func_80096190");
extern void func_800961C8_h5FC0(Mo_h5FC0 *, s32) asm("func_800961C8");
extern void func_80094118_h5FC0(Mo_h5FC0 *, s32) asm("func_80094118");
extern void func_801C6924_h5FC0(Mo_h5FC0 *, s32) asm("func_801C6924");
extern void func_80096354_h5FC0(Mo_h5FC0 *, s16) asm("func_80096354");
extern void func_800961B8_h5FC0(Mo_h5FC0 *, s32) asm("func_800961B8");
void func_801C5FC0_h5FC0(void) {
    V4_h5FC0 t;
    Cl_h5FC0 c;
    Cl_h5FC0 k;
    Mo_h5FC0 *m, **q;
    s32 dt, n, r;

    q = func_800309D0_h5FC0(0);
    m = *q;
    D_801C6A94_h5FC0 = q;
    func_800961A4_h5FC0(m, 1);
    switch (D_801C6A88_h5FC0) {
    case 0x180:
        t = m->t84;
        if (D_801C6A6C_h5FC0 < D_801C6A84_h5FC0) D_801C6A6C_h5FC0 += D_1F800010_h5FC0;
        m->h2A = 0;
        m->t84.y += (D_801C6AA0_h5FC0 * D_801C6A6C_h5FC0) << 7;
        func_80096888_h5FC0(m);
        func_80094140_h5FC0(m);
        func_80094318_h5FC0(m);
        func_80096190_h5FC0(m, 2);
        func_800961C8_h5FC0(m, 1);
        func_80094118_h5FC0(m, D_8007EE0C_h5FC0);
        func_800961A4_h5FC0(m, 2);
        m->t84 = t;
        func_80096888_h5FC0(m);
        func_80094140_h5FC0(m);
        func_80094318_h5FC0(m);
        break;
    case 0x181:
        t = m->t84;
        c = m->c2C;
        n = D_801C6A74_h5FC0 + (dt = D_1F800010_h5FC0);
        if (n >= D_801C6A84_h5FC0) {
            m->h2A = 0x40;
            func_80096354_h5FC0(m, dt << 6);
            D_801C6A88_h5FC0 = 0;
            k.r = 0;
            k.g = 0;
            k.b = 0;
        } else {
            r = D_801C6A84_h5FC0 - n;
            k.r = ((c.r * r) << 7) / D_801C6A84_h5FC0 >> 7;
            k.g = ((c.g * r) << 7) / D_801C6A84_h5FC0 >> 7;
            k.b = ((c.b * r) << 7) / D_801C6A84_h5FC0 >> 7;
            D_801C6A74_h5FC0 = n;
            D_801C6A70_h5FC0 += dt << 7;
            D_801C6A78_h5FC0 += D_801C6A7C_h5FC0 * dt;
            m->h2A = 0;
            m->t84.y = m->t84.y + ((D_801C6AA0_h5FC0 * D_801C6A6C_h5FC0) << 7) - n * 0x5000;
            func_80096888_h5FC0(m);
            func_80094140_h5FC0(m);
            func_80094318_h5FC0(m);
            func_800961B8_h5FC0(m, *(s32 *)&k);
            func_80096190_h5FC0(m, 2);
            func_800961C8_h5FC0(m, 1);
            func_801C6924_h5FC0(m, D_8007EE0C_h5FC0);
            func_800961A4_h5FC0(m, 2);
            func_800961B8_h5FC0(m, *(s32 *)&c);
            m->t84 = t;
            func_80096888_h5FC0(m);
            func_80094140_h5FC0(m);
            func_80094318_h5FC0(m);
        }
        break;
    case 0x182:
        break;
    }
}

typedef struct { u8 pad[0x2A]; s16 h; } S632C_h632C;
extern S632C_h632C **D_801C6A94_h632C asm("D_801C6A94");
extern u8 D_801C6A0C_h632C[] asm("D_801C6A0C");
extern s16 D_1F800010_h632C asm("D_1F800010");
extern S632C_h632C **func_800309D0_h632C() asm("func_800309D0");
extern void func_80096354_h632C() asm("func_80096354");
extern void func_80029C94_h632C() asm("func_80029C94");
void func_801C632C(void) {
    S632C_h632C **p = func_800309D0_h632C(0);
    S632C_h632C *q = *p;
    s32 t;
    D_801C6A94_h632C = p;
    t = D_1F800010_h632C;
    q->h = 0x40;
    func_80096354_h632C(q, (s16)(t * 64));
    func_80029C94_h632C(D_801C6A0C_h632C);
}

extern s32 D_801C6A80_h6380 asm("D_801C6A80");
extern s32 D_801C6A70_h6380 asm("D_801C6A70");
extern s32 D_801C6A78_h6380 asm("D_801C6A78");
extern s32 func_80025044_h6380() asm("func_80025044");
void func_801C6380(s16 *a0, s16 *a1) {
    s32 s = D_801C6A80_h6380;
    s32 *q = &D_801C6A70_h6380;
    s32 *r = &D_801C6A78_h6380;
    a1[0] = a0[0] + ((func_80025044_h6380(*q + (a0[1] << s)) * *r) >> 12);
    a1[1] = a0[1];
    a1[2] = a0[2];
}

typedef struct { s16 vx, vy, vz, pad; } SV_h63D8_h6410;
typedef struct { u8 r, g, b, cd; } CV_h63D8_h6410;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h63D8_h6410;
typedef struct { u8 pad[0x24]; Mx_h63D8_h6410 m; u8 pad2[0x6C - 0x44]; } Bone_h63D8_h6410;
typedef struct { s32 *hdr; u8 pad[0xB0]; Bone_h63D8_h6410 *bones; } Obj_h63D8_h6410;
#define gte_ldv0_h63D8_h6410(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h63D8_h6410() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_rt_h63D8_h6410() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stsv_h63D8_h6410(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetRotMatrix_h63D8_h6410(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h63D8_h6410(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
void SetRotMatrix_h63D8_h6410(Mx_h63D8_h6410 *) asm("SetRotMatrix");
void SetTransMatrix_h63D8_h6410(Mx_h63D8_h6410 *) asm("SetTransMatrix");
void func_801C6380_h6410(SV_h63D8_h6410 *, SV_h63D8_h6410 *) asm("func_801C6380");
void LoadAverageShort12_h63D8_h6410(SV_h63D8_h6410 *, SV_h63D8_h6410 *, s32, s32, SV_h63D8_h6410 *) asm("LoadAverageShort12");
/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void func_801C6410(Obj_h63D8_h6410 *obj, SV_h63D8_h6410 *out, CV_h63D8_h6410 *outn) {
    s32 unused[2];
    CV_h63D8_h6410 cv;
    SV_h63D8_h6410 sv, va, vb;
    s32 unused2[4];
    Mx_h63D8_h6410 m0, m1;
    s32 *tbl;
    s32 n, cnt;
    s32 *w, *e;
    CV_h63D8_h6410 *nrm;
    SV_h63D8_h6410 *v;
    Bone_h63D8_h6410 *bones;

    tbl = (s32 *)obj->hdr[1];
    n = *tbl++;
    bones = obj->bones;
    while (--n != -1) {
        e = (s32 *)*tbl++;
        nrm = (CV_h63D8_h6410 *)e[2];
        cnt = e[3];
        v = (SV_h63D8_h6410 *)e[4];
        w = e + 5;
        while (--cnt != -1) {
            s32 num, b;

            num = *w++;
            b = num >> 16;
            num &= 0xFFFF;
            SetRotMatrix_h63D8_h6410(&bones[b].m);
            SetTransMatrix_h63D8_h6410(&bones[b].m);
            do {
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8_h6410(&sv);
                gte_rtv0_h63D8_h6410();
                gte_stsv_h63D8_h6410(&sv);
                nrm += 1;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0_h63D8_h6410(v);
                gte_rt_h63D8_h6410();
                v++;
                gte_stsv_h63D8_h6410(out);
                func_801C6380_h6410(out, out);
                out++;
            } while (--num);
        }
        cnt = *w++;
        v = (SV_h63D8_h6410 *)*w++;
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
                gte_SetRotMatrix_h63D8_h6410(&m0);
                gte_SetTransMatrix_h63D8_h6410(&m0);
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8_h6410(&sv);
                gte_rtv0_h63D8_h6410();
                gte_stsv_h63D8_h6410(&sv);
                nrm += 2;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0_h63D8_h6410(v);
                gte_rt_h63D8_h6410();
                v++;
                gte_stsv_h63D8_h6410(&va);
                gte_SetRotMatrix_h63D8_h6410(&m1);
                gte_SetTransMatrix_h63D8_h6410(&m1);
                gte_ldv0_h63D8_h6410(v);
                gte_rt_h63D8_h6410();
                v++;
                gte_stsv_h63D8_h6410(&vb);
                LoadAverageShort12_h63D8_h6410(&va, &vb, w0, w1, out);
                func_801C6380_h6410(out, out);
                out++;
            } while (--num);
        }
    }
}

s32 func_80094140_b4(s32) asm("func_80094140");
s32 SetRotMatrix_b4(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b4(s32) asm("SetTransMatrix");
s32 func_80094318_b4(s32) asm("func_80094318");
s32 func_8009CDDC_b4(s32, s32) asm("func_8009CDDC");
s32 func_801C6410_b4(s32, s32, s32) asm("func_801C6410");
extern s32 D_800A123C_b4 asm("D_800A123C");
extern s32 D_800A1240_b4 asm("D_800A1240");
extern s32 D_800A1274_b4 asm("D_800A1274");

void func_801C6924(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b4;
    temp_s2 = D_800A1240_b4;
    func_80094140_b4(arg0);
    func_80094318_b4(arg0);
    func_801C6410_b4(arg0, temp_s0, temp_s2);
    SetRotMatrix_b4(D_800A1274_b4);
    SetTransMatrix_b4(D_800A1274_b4);
    func_8009CDDC_b4(arg0, arg1);
}
