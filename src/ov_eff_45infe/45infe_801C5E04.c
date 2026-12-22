#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b704(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C60F4_b704(void) asm("func_801C60F4");
void func_801CAEC8_b0_b0_1C5EF8_b704(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F54_b704(s32) asm("func_801C5F54");
void func_801CB0C0_b0_b0_1C6000_b704(s32) asm("func_801C6000");
void func_801CB134_b0_b0_1C6190_b704(void) asm("func_801C6190");
void func_801CB4CC_b0_b0_1C626C_b704(void) asm("func_801C626C");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C60F4_b704();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b704(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F54_b704(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C6000_b704(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C6190_b704();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C626C_b704();
        ret = func_8002CEB4_b0_b0_b704(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b704(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 w0; s16 h4, h6, h8; } A_h5EF8;
extern void *D_801C6A40_h5EF8 asm("D_801C6A40");
extern s32 D_801C6A18_h5EF8 asm("D_801C6A18");
extern s32 D_801C6A4C_h5EF8 asm("D_801C6A4C");
extern s32 D_801C6A1C_h5EF8 asm("D_801C6A1C");
extern s32 D_801C6A48_h5EF8 asm("D_801C6A48");
extern void *func_800309D0_h5EF8(s32) asm("func_800309D0");
void func_801C5EF8(A_h5EF8 *a) {
    D_801C6A40_h5EF8 = func_800309D0_h5EF8(0);
    D_801C6A18_h5EF8 = 0x180;
    D_801C6A4C_h5EF8 = 0;
    D_801C6A1C_h5EF8 = a->h8;
    D_801C6A48_h5EF8 = a->h4;
}

extern s32 *D_801C6A40_h5F54 asm("D_801C6A40");
extern s32 *func_80030934_h5F54() asm("func_80030934");
extern s32 *func_800309D0_h5F54() asm("func_800309D0");
extern s32 D_801C6A18_h5F54 asm("D_801C6A18");
extern s32 D_801C6A4C_h5F54 asm("D_801C6A4C");
extern s32 D_801C6A44_h5F54 asm("D_801C6A44");
extern s32 D_801C6A48_h5F54 asm("D_801C6A48");
extern void func_80096190_h5F54() asm("func_80096190");
void func_801C5F54(s16 *a0) {
    s32 i = 0;
    s32 q;
    while ((D_801C6A40_h5F54 = func_80030934_h5F54(i)) != 0) {
        q = *D_801C6A40_h5F54;
        if (D_801C6A40_h5F54 != func_800309D0_h5F54(0)) {
            func_80096190_h5F54(q, 1);
        }
        i++;
    }
    D_801C6A18_h5F54 = 0x181;
    D_801C6A4C_h5F54 = 0;
    D_801C6A44_h5F54 = -a0[4];
    D_801C6A48_h5F54 = a0[2];
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h6000;
typedef struct { Kz_h6000 *m; s16 h4, h6, h8, hA, hC, hE; u8 p10[4]; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h6000;
extern Ac_h6000 *D_801C6A40_h6000 asm("D_801C6A40");
extern s32 D_801C6A18_h6000 asm("D_801C6A18");
extern Ac_h6000 *func_80030934_h6000(s32) asm("func_80030934");
extern Ac_h6000 *func_800309D0_h6000(s32) asm("func_800309D0");
extern void func_800961A4_h6000(Kz_h6000 *, s32) asm("func_800961A4");
extern s32 func_8004208C_h6000(s32, s32, s32) asm("func_8004208C");
extern s32 func_80041F6C_h6000(s32) asm("func_80041F6C");
extern void func_8009B098_h6000(Kz_h6000 *, s32) asm("func_8009B098");
extern void func_8009B0D8_h6000(Kz_h6000 *, s32, s32) asm("func_8009B0D8");
void func_801C6000(void) {
    s32 e = 0;
    s32 i = 0;
    s32 x;
    Kz_h6000 *k;

    while ((D_801C6A40_h6000 = func_80030934_h6000(i)) != 0) {
        Ac_h6000 *c = D_801C6A40_h6000;
        u32 f = (c->w14 >> 8) & 1;
        Kz_h6000 *m = c->m;

        if (!f) {
            func_800961A4_h6000(m, 1);
        }
        i++;
    }
    D_801C6A40_h6000 = func_800309D0_h6000(0);
    k = D_801C6A40_h6000->m;
    func_800961A4_h6000(k, 1);
    k->y84 = 0;
    while ((e = func_8004208C_h6000(e, 0x1A, 0x64616564)) != 0) {
        x = func_80041F6C_h6000(e);
    }
    func_8009B098_h6000(k, x);
    func_8009B0D8_h6000(k, 0x80, 7);
    D_801C6A18_h6000 = 0x182;
}

typedef struct { s32 x, y, z, w; } V60F4_h60F4;
typedef struct { s16 x, y, z, w; } H60F4_h60F4;
typedef struct { u8 pad[0x84]; V60F4_h60F4 v; u8 pad2[0x10]; H60F4_h60F4 h; } S60F4_h60F4;
extern S60F4_h60F4 **D_801C6A40_h60F4 asm("D_801C6A40");
extern S60F4_h60F4 **func_800309D0_h60F4() asm("func_800309D0");
extern V60F4_h60F4 D_801C6A2C_h60F4 asm("D_801C6A2C");
extern s32 D_801C6A14_h60F4 asm("D_801C6A14");
extern u8 D_801C69B4_h60F4[] asm("D_801C69B4");
extern void func_80029C68_h60F4() asm("func_80029C68");
extern void func_8002E5B8_h60F4() asm("func_8002E5B8");
void func_801C60F4(void) {
    S60F4_h60F4 **p = func_800309D0_h60F4(0);
    D_801C6A40_h60F4 = p;
    D_801C6A2C_h60F4 = (*p)->v;
    D_801C6A14_h60F4 = 0;
    D_801C6A2C_h60F4.x >>= 12;
    D_801C6A2C_h60F4.y >>= 12;
    D_801C6A2C_h60F4.z >>= 12;
    func_80029C68_h60F4(D_801C69B4_h60F4);
    func_8002E5B8_h60F4();
}

extern s32 *D_801C6A40_h6190 asm("D_801C6A40");
extern s32 *func_800309D0_h6190() asm("func_800309D0");
extern s32 D_801C6A18_h6190 asm("D_801C6A18");
extern s32 D_801C6A4C_h6190 asm("D_801C6A4C");
extern s32 D_8007ED6C_h6190 asm("D_8007ED6C");
extern s32 D_8007EE0C_h6190 asm("D_8007EE0C");
extern s32 D_800A1274_h6190 asm("D_800A1274");
extern s32 D_800A1258_h6190 asm("D_800A1258");
extern s16 D_1F800010_h6190 asm("D_1F800010");
extern void func_800961A4_h6190() asm("func_800961A4");
extern void func_80096354_h6190() asm("func_80096354");
extern void func_80096888_h6190() asm("func_80096888");
extern void func_801C68EC_h6190() asm("func_801C68EC");
extern void func_80096190_h6190() asm("func_80096190");
void func_801C6190(void) {
    s32 *p = func_800309D0_h6190(0);
    s32 q = *p;
    s32 t;
    D_801C6A40_h6190 = p;
    func_800961A4_h6190(q, 1);
    switch (D_801C6A18_h6190) {
    case 0x181:
        t = 0;
    case 0x180:
        D_801C6A4C_h6190 += D_1F800010_h6190;
        func_800961A4_h6190(q, 1);
        D_800A1274_h6190 = D_8007ED6C_h6190;
        t = D_1F800010_h6190;
        func_80096354_h6190(q, (s16)(t * 64));
        func_80096888_h6190(q);
        D_800A1258_h6190 = 0;
        func_801C68EC_h6190(q, D_8007EE0C_h6190);
        func_80096190_h6190(q, 1);
        break;
    case 0x182:
        break;
    }
}

s32 func_80029C94_b99(s32 *) asm("func_80029C94");
extern s32 D_801C69B4_b99 asm("D_801C69B4");

void func_801C626C(void) {
    func_80029C94_b99(&D_801C69B4_b99);
}

typedef struct { s16 x, y, z, w; } Sv_h6290;
typedef struct { s32 x, y, z; } V3_h6290;
extern s32 D_801C6A18_h6290 asm("D_801C6A18");
extern s32 D_801C6A4C_h6290 asm("D_801C6A4C");
extern s32 D_801C6A48_h6290 asm("D_801C6A48");
extern V3_h6290 D_801C6A2C_h6290 asm("D_801C6A2C");
extern s32 D_801C6A1C_h6290 asm("D_801C6A1C");
void func_801C6290(Sv_h6290 *a, Sv_h6290 *b) {
    V3_h6290 d;
    s32 r;

    d.x = d.y = d.z = 0;
    if (D_801C6A18_h6290 == 0x181) {
        if (D_801C6A4C_h6290 > -(b->y >> 3)) {
            r = D_801C6A4C_h6290 + (b->y >> 3);
            if (r > D_801C6A48_h6290) {
                r = D_801C6A48_h6290;
            }
            d.x = (b->x - D_801C6A2C_h6290.x) * r / D_801C6A48_h6290;
            d.y = (b->y + D_801C6A1C_h6290 - D_801C6A2C_h6290.y) * r / D_801C6A48_h6290;
            d.z = (b->z - D_801C6A2C_h6290.z) * r / D_801C6A48_h6290;
        }
    }
    b->x = a->x - d.x;
    b->y = D_801C6A1C_h6290 + (a->y - d.y);
    b->z = a->z - d.z;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h63D8;
typedef struct { s32 vx, vy, vz, pad; } VV_h63D8;
typedef struct { u8 r, g, b, cd; } CV_h63D8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h63D8;
typedef struct { u8 pad[0x24]; Mx_h63D8 m; u8 pad2[0x6C - 0x44]; } Bone_h63D8;
typedef struct { s32 *hdr; u8 pad[0xB0]; Bone_h63D8 *bones; } Obj_h63D8;
#define gte_ldv0_h63D8(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h63D8() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_rt_h63D8() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stsv_h63D8(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetRotMatrix_h63D8(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h63D8(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
void SetRotMatrix_h63D8(Mx_h63D8 *) asm("SetRotMatrix");
void SetTransMatrix_h63D8(Mx_h63D8 *) asm("SetTransMatrix");
void func_801C6290_h63D8(SV_h63D8 *, SV_h63D8 *) asm("func_801C6290");
void LoadAverageShort12_h63D8(SV_h63D8 *, SV_h63D8 *, s32, s32, SV_h63D8 *) asm("LoadAverageShort12");
/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void func_801C63D8(Obj_h63D8 *obj, SV_h63D8 *out, CV_h63D8 *outn) {
    s32 unused[2];
    CV_h63D8 cv;
    SV_h63D8 sv, va, vb;
    s32 unused2[4];
    Mx_h63D8 m0, m1;
    s32 *tbl;
    s32 n, cnt;
    s32 *w, *e;
    CV_h63D8 *nrm;
    SV_h63D8 *v;
    Bone_h63D8 *bones;

    tbl = (s32 *)obj->hdr[1];
    n = *tbl++;
    bones = obj->bones;
    while (--n != -1) {
        e = (s32 *)*tbl++;
        nrm = (CV_h63D8 *)e[2];
        cnt = e[3];
        v = (SV_h63D8 *)e[4];
        w = e + 5;
        while (--cnt != -1) {
            s32 num, b;

            num = *w++;
            b = num >> 16;
            num &= 0xFFFF;
            SetRotMatrix_h63D8(&bones[b].m);
            SetTransMatrix_h63D8(&bones[b].m);
            do {
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8(&sv);
                gte_rtv0_h63D8();
                gte_stsv_h63D8(&sv);
                nrm += 1;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0_h63D8(v);
                gte_rt_h63D8();
                v++;
                gte_stsv_h63D8(out);
                func_801C6290_h63D8(out, out);
                out++;
            } while (--num);
        }
        cnt = *w++;
        v = (SV_h63D8 *)*w++;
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
                gte_SetRotMatrix_h63D8(&m0);
                gte_SetTransMatrix_h63D8(&m0);
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0_h63D8(&sv);
                gte_rtv0_h63D8();
                gte_stsv_h63D8(&sv);
                nrm += 2;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0_h63D8(v);
                gte_rt_h63D8();
                v++;
                gte_stsv_h63D8(&va);
                gte_SetRotMatrix_h63D8(&m1);
                gte_SetTransMatrix_h63D8(&m1);
                gte_ldv0_h63D8(v);
                gte_rt_h63D8();
                v++;
                gte_stsv_h63D8(&vb);
                LoadAverageShort12_h63D8(&va, &vb, w0, w1, out);
                func_801C6290_h63D8(out, out);
                out++;
            } while (--num);
        }
    }
}

s32 func_80094140_b3(s32) asm("func_80094140");
s32 SetRotMatrix_b3(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b3(s32) asm("SetTransMatrix");
s32 func_80094318_b3(s32) asm("func_80094318");
s32 func_8009CDDC_b3(s32, s32) asm("func_8009CDDC");
s32 func_801C63D8_b3(s32, s32, s32) asm("func_801C63D8");
extern s32 D_800A123C_b3 asm("D_800A123C");
extern s32 D_800A1240_b3 asm("D_800A1240");
extern s32 D_800A1274_b3 asm("D_800A1274");

void func_801C68EC(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b3;
    temp_s2 = D_800A1240_b3;
    func_80094140_b3(arg0);
    func_80094318_b3(arg0);
    func_801C63D8_b3(arg0, temp_s0, temp_s2);
    SetRotMatrix_b3(D_800A1274_b3);
    SetTransMatrix_b3(D_800A1274_b3);
    func_8009CDDC_b3(arg0, arg1);
}
