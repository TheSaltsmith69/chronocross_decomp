#include "common.h"

typedef struct { s16 x, y, w, h; } Rc_hDD74;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_hDD74;
typedef struct { Rc_hDD74 a; u8 p[0x54]; } De_hDD74;
typedef struct { u8 t0, t1, t2, len; u32 w4, w8; } Dm_hDD74;
extern u8 *D_1F800014_hDD74 asm("D_1F800014");
extern u8 *D_1F80000C_hDD74 asm("D_1F80000C");
extern void GetDrawEnv_hDD74(De_hDD74 *) asm("GetDrawEnv");
extern s32 D_8007EDFC_hDD74 asm("D_8007EDFC");
extern void func_80011574_hDD74(void *) asm("func_80011574");
extern void func_800114A4_hDD74(void *, s32) asm("func_800114A4");
extern u16 GetTPage_hDD74(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hDD74(s32, void *) asm("AddPrim");
void func_8003DD74(void) {
    De_hDD74 d;
    Rc_hDD74 r;
    s32 n = 0x40;
    s32 w, h, m, i, j;
    Dm_hDD74 *t;

    GetDrawEnv_hDD74(&d);
    r = d.a;
    w = r.w;
    h = r.h;
    m = h;
    if (D_1F800014_hDD74 + sizeof(F4_hDD74) * w / n * h / m < D_1F80000C_hDD74) {
        t = (Dm_hDD74 *)D_1F800014_hDD74;
        D_1F800014_hDD74 = (u8 *)(t + 1);
        t->len = 2;
        t->w4 = 0xE6000000;
        t->w8 = 0;
        AddPrim_hDD74(D_8007EDFC_hDD74, t);
        for (i = 0; i < w / n; i++) {
            for (j = 0; j < h / m; j++) {
                s32 x = i * n;
                s32 y = j * m;
                F4_hDD74 *p = (F4_hDD74 *)D_1F800014_hDD74;
                D_1F800014_hDD74 = (u8 *)(p + 1);
                func_80011574_hDD74(p);
                func_800114A4_hDD74(p, 1);
                p->code |= 2;
                p->u0 = (r.x + x) & 0x3F;
                p->v0 = r.y + y;
                p->u1 = ((r.x + x) & 0x3F) + n;
                p->v1 = r.y + y;
                p->u2 = (r.x + x) & 0x3F;
                p->v2 = r.y + y + m;
                p->u3 = ((r.x + x) & 0x3F) + n;
                p->v3 = r.y + y + m;
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + n;
                p->y1 = y;
                p->x2 = x;
                p->y2 = y + m;
                p->x3 = x + n;
                p->y3 = y + m;
                p->tpage = GetTPage_hDD74(2, 0, r.x + x, r.y);
                AddPrim_hDD74(D_8007EDFC_hDD74, p);
            }
        }
        t = (Dm_hDD74 *)D_1F800014_hDD74;
        D_1F800014_hDD74 = (u8 *)(t + 1);
        t->len = 2;
        t->w4 = 0xE6000001;
        t->w8 = 0;
        AddPrim_hDD74(D_8007EDFC_hDD74, t);
    }
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_hE074;
typedef struct { s16 x, y, w, h; } RC_hE074;
typedef struct { s16 x, y, z, p; } SV_hE074;
typedef struct { s32 x, y, z, p; } VE_hE074;
typedef struct { s16 m[3][3]; s32 t[3]; } MX_hE074;
typedef struct { RC_hE074 clip; u8 p[0x54]; } DE_hE074;
typedef struct { u8 r, g, b, c; } CV_hE074;
extern u8 *D_1F800014_hE074 asm("D_1F800014");
extern u8 *D_1F80000C_hE074 asm("D_1F80000C");
extern s32 D_8007EE60_hE074 asm("D_8007EE60");
extern s32 D_8007EE64_hE074 asm("D_8007EE64");
extern s16 D_8006B470_hE074[2] asm("D_8006B470");
extern SV_hE074 D_8006B45C_hE074 asm("D_8006B45C");
extern SV_hE074 D_8006B464_hE074 asm("D_8006B464");
extern CV_hE074 D_8006B46C_hE074 asm("D_8006B46C");
extern u8 D_8006B478_hE074 asm("D_8006B478");
extern s32 D_8007EDFC_hE074 asm("D_8007EDFC");
extern void GetDrawEnv_hE074(DE_hE074 *) asm("GetDrawEnv");
extern void func_80026784_hE074(s32, s32) asm("func_80026784");
extern s32 func_80026734_hE074(void) asm("func_80026734");
extern void func_800267A4_hE074(s32) asm("func_800267A4");
extern void RotMatrixZYX_hE074(SV_hE074 *, MX_hE074 *) asm("RotMatrixZYX");
extern void func_80026404_hE074(MX_hE074 *, VE_hE074 *) asm("func_80026404");
extern void SetRotMatrix_hE074(MX_hE074 *) asm("SetRotMatrix");
extern void SetTransMatrix_hE074(MX_hE074 *) asm("SetTransMatrix");
extern void func_80011574_hE074(void *) asm("func_80011574");
extern void func_800114A4_hE074(void *, s32) asm("func_800114A4");
extern void RotTransPers4_hE074(SV_hE074 *, SV_hE074 *, SV_hE074 *, SV_hE074 *, s16 *, s16 *, s16 *, s16 *, s32 *, s32 *) asm("RotTransPers4");
extern u16 GetTPage_hE074(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hE074(s32, void *) asm("AddPrim");
void func_8003E074(void) {
    DE_hE074 env;
    RC_hE074 r;
    MX_hE074 m;
    VE_hE074 t;
    SV_hE074 v0, v1, v2, v3;
    s32 pp, flg;
    s32 old, i, j, w, h, tw, th;
    Ft_hE074 *p;

    GetDrawEnv_hE074(&env);
    r = env.clip;
    w = r.w;
    h = r.h;
    func_80026784_hE074(D_8007EE60_hE074 + D_8006B470_hE074[0], D_8007EE64_hE074 + D_8006B470_hE074[1]);
    old = func_80026734_hE074();
    tw = 0x50;
    func_800267A4_hE074(0x400);
    RotMatrixZYX_hE074(&D_8006B45C_hE074, &m);
    t.x = D_8006B464_hE074.x;
    t.y = D_8006B464_hE074.y;
    t.z = D_8006B464_hE074.z + 0x1000;
    func_80026404_hE074(&m, &t);
    SetRotMatrix_hE074(&m);
    SetTransMatrix_hE074(&m);
    th = h;
    if (D_1F800014_hE074 + w * sizeof(Ft_hE074) / tw * h / th < D_1F80000C_hE074) {
        for (i = 0; i < w / tw; i++) {
            for (j = 0; j < h / th; j++) {
                p = (Ft_hE074 *)D_1F800014_hE074;
                D_1F800014_hE074 += sizeof(Ft_hE074);
                func_80011574_hE074(p);
                func_800114A4_hE074(p, 0);
                p->code |= 2;
                p->r = D_8006B46C_hE074.r;
                p->g = D_8006B46C_hE074.g;
                p->b = D_8006B46C_hE074.b;
                p->u0 = (r.x + i * tw) & 0x3F;
                p->v0 = r.y + j * th;
                p->u1 = ((r.x + i * tw) & 0x3F) + tw;
                p->v1 = r.y + j * th;
                p->u2 = (r.x + i * tw) & 0x3F;
                p->v2 = r.y + j * th + th;
                p->u3 = ((r.x + i * tw) & 0x3F) + tw;
                p->v3 = r.y + j * th + th;
                v0.x = (i * tw - D_8007EE60_hE074) * 4;
                v0.y = (j * th - D_8007EE64_hE074) * 4;
                v0.z = 0;
                v1.x = (i * tw - D_8007EE60_hE074 + tw) * 4;
                v1.y = (j * th - D_8007EE64_hE074) * 4;
                v1.z = 0;
                v2.x = (i * tw - D_8007EE60_hE074) * 4;
                v2.y = (j * th - D_8007EE64_hE074 + th) * 4;
                v2.z = 0;
                v3.x = (i * tw - D_8007EE60_hE074 + tw) * 4;
                v3.y = (j * th - D_8007EE64_hE074 + th) * 4;
                v3.z = 0;
                RotTransPers4_hE074(&v0, &v1, &v2, &v3, &p->x0, &p->x1, &p->x2, &p->x3, &pp, &flg);
                p->tpage = GetTPage_hE074(2, D_8006B478_hE074, r.x + i * tw, r.y);
                AddPrim_hE074(D_8007EDFC_hE074 + 4, p);
            }
        }
        func_800267A4_hE074(old);
        func_80026784_hE074(D_8007EE60_hE074, D_8007EE64_hE074);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/unk_8003DD74", func_8003E444);

typedef struct {
    u8 pad0[0x2A];
    u16 unk2A;
    u8 pad2C[0x7E - 0x2C];
    u16 unk7E;
} Unk8003EC44_0;
typedef struct {
    Unk8003EC44_0 *unk0;
    u8 pad4[0x10];
    u32 unk14;
} Unk8003EC44;
extern s16 D_1F800010;
extern s32 D_8006B480;
s32 func_80030934(s32);

void func_8003EC44(void) {
    s32 i;
    Unk8003EC44 *p;
    Unk8003EC44_0 *o;
    i = 0;
    func_8009C718();
    while ((p = (Unk8003EC44 *)func_80030934(i++)) != NULL) {
        if (!(p->unk0->unk7E & 1) && ((p->unk14 >> 1) & 1)) {
            func_80096888(p->unk0);
        }
    }
    i = 0;
    while ((p = (Unk8003EC44 *)func_80030934(i++)) != NULL) {
        if (!(p->unk0->unk7E & 1) && ((p->unk14 >> 1) & 1)) {
            func_80094140(p->unk0);
        }
    }
    i = 0;
    while ((p = (Unk8003EC44 *)func_80030934(i++)) != NULL) {
        if (!(p->unk0->unk7E & 1) && ((p->unk14 >> 1) & 1)) {
            func_80094318(p->unk0);
        }
    }
    o = (Unk8003EC44_0 *)D_8006B480;
    if (o != NULL) {
        func_8009B1A0(o);
        func_80096354(D_8006B480, (s16)((u16)D_1F800010 * ((Unk8003EC44_0 *)D_8006B480)->unk2A));
        if (!(o->unk7E & 1)) {
            func_80096888(D_8006B480);
            func_80094140(D_8006B480);
            func_80094318(D_8006B480);
            func_800B42B8(D_8006B480);
        }
    }
}

#define gte_ldv3_hEE10(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_hEE10() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy3_hEE10(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_hEE10(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { s16 x, y, z, w; } Sv_hEE10;
typedef struct { s16 x, y; } Xy_hEE10;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hEE10;
typedef struct { u8 p[0x18]; s32 x18, y1C, z20; } Bn_hEE10;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p0[4]; s32 x84, y88, z8C; u8 p1[0x14]; Sv_hEE10 hA4; u8 p2[8]; Bn_hEE10 *wB4; u8 p3[0x12C]; Sv_hEE10 lo, hi; } Kz_hEE10;
typedef struct { Kz_hEE10 *w0; u8 p[0x10]; u32 w14; } En_hEE10;
extern Mt_hEE10 D_8006B3C0_hEE10 asm("D_8006B3C0");
extern Mt_hEE10 *D_800A1274_hEE10 asm("D_800A1274");
extern s32 D_8007EE0C_hEE10 asm("D_8007EE0C");
extern Kz_hEE10 *D_8006B480_hEE10 asm("D_8006B480");
extern En_hEE10 *func_80030934_hEE10(s32) asm("func_80030934");
extern void RotMatrix_hEE10(Sv_hEE10 *, Mt_hEE10 *) asm("RotMatrix");
extern void CompMatrix_hEE10(Mt_hEE10 *, Mt_hEE10 *, Mt_hEE10 *) asm("CompMatrix");
extern void SetRotMatrix_hEE10(Mt_hEE10 *) asm("SetRotMatrix");
extern void SetTransMatrix_hEE10(Mt_hEE10 *) asm("SetTransMatrix");
extern void func_8009950C_hEE10(Kz_hEE10 *, s32) asm("func_8009950C");
extern void func_80094118_hEE10(Kz_hEE10 *, s32) asm("func_80094118");
void func_8003EE10(void) {
    Kz_hEE10 *list[16];
    Mt_hEE10 m;
    s32 pad[4];
    Sv_hEE10 v[3];
    s32 pad2[18];
    Xy_hEE10 sxy[3];
    s32 pad3[8];
    s32 flg;
    s32 i, j, k;
    s16 cnt;
    En_hEE10 *e;
    Kz_hEE10 *o;

    i = 0;
    cnt = 0;
    while ((e = func_80030934_hEE10(i++)) != 0) {
        if (!((e->w14 >> 1) & 1)) continue;
        o = e->w0;
        if (o->h7E & 1) continue;
        D_8006B3C0_hEE10.t[0] = o->wB4->x18;
        D_8006B3C0_hEE10.t[1] = 0;
        D_8006B3C0_hEE10.t[2] = o->wB4->z20;
        RotMatrix_hEE10(&o->hA4, &m);
        m.t[0] = o->x84 >> 12;
        m.t[1] = o->y88 >> 12;
        m.t[2] = o->z8C >> 12;
        CompMatrix_hEE10(&m, &D_8006B3C0_hEE10, &m);
        CompMatrix_hEE10(D_800A1274_hEE10, &m, &m);
do {
do {
        SetRotMatrix_hEE10(&m);
        SetTransMatrix_hEE10(&m);
} while (0);
} while (0);
        for (j = 0; j != 4; j++) {
            switch (j) {
            case 0:
                v[0].x = o->hi.x;
                v[0].y = 0;
                v[0].z = o->lo.z;
                v[1].x = o->lo.x;
                v[1].y = 0;
                v[1].z = o->lo.z;
                v[2].x = o->hi.x;
                v[2].y = 0;
                v[2].z = o->hi.z;
                break;
            case 1:
                v[0].x = o->lo.x;
                v[0].y = 0;
                v[0].z = o->hi.z;
                v[1].x = o->hi.x;
                v[1].y = o->lo.y;
                v[1].z = o->hi.z;
                v[2].x = o->lo.x;
                v[2].y = o->lo.y;
                v[2].z = o->hi.z;
                break;
            case 2:
                v[0].x = o->hi.x;
                v[0].y = o->lo.y;
                v[0].z = o->lo.z;
                v[1].x = o->lo.x;
                v[1].y = o->lo.y;
                v[1].z = o->lo.z;
                v[2].x = 0;
                v[2].y = o->lo.y / 2;
                v[2].z = 0;
                break;
            case 3:
                v[0].x = o->hi.x;
                v[0].y = o->lo.y / 2;
                v[0].z = 0;
                v[1].x = o->lo.x;
                v[1].y = o->lo.y / 2;
                v[1].z = 0;
                v[2].x = 0;
                v[2].y = o->lo.y / 2;
                v[2].z = o->lo.z;
                break;
            }
            gte_ldv3_hEE10(&v[0], &v[1], &v[2]);
            gte_rtpt_hEE10();
            gte_stsxy3_hEE10(&sxy[0], &sxy[1], &sxy[2]);
            gte_stflg_hEE10(&flg);
            if (flg & 0x40000000) continue;
            for (k = 0; k != 3; k++) {
                if ((sxy[k].x > -0x20 && sxy[k].x < 0x160) && (sxy[k].y > -0x20 && sxy[k].y < 0x100)) {
                    list[cnt++] = o;
                    goto next;
                }
            }
        }
    next:;
    }
    for (i = 0; i != cnt; i++) {
        func_8009950C_hEE10(list[i], D_8007EE0C_hEE10);
    }
    for (i = 0; i != cnt; i++) {
        o = list[i];
        func_80094118_hEE10(o, D_8007EE0C_hEE10);
    }
    if (D_8006B480_hEE10 != 0) {
        func_80094118_hEE10(D_8006B480_hEE10, D_8007EE0C_hEE10);
    }
}

typedef struct {
    s16 x, y, w, h;
} RECT_8003F2A8;
typedef struct {
    RECT_8003F2A8 disp;
    RECT_8003F2A8 screen;
    u8 isinter, isrgb24, pad0, pad1;
} DISPENV_8003F2A8;
extern s16 D_1F800010;
extern s32 D_80086FA8;
extern u16 D_80086FAC[];
extern u16 D_80086FB8_[] asm("D_80086FB8");
extern u16 D_80086FBC_[] asm("D_80086FBC");

void func_8003F2A8(void) {
    DISPENV_8003F2A8 env;
    s32 t, t2;
    if (D_1F800010 != 0) {
        if (D_80086FA8 != 0) {
            D_80086FA8--;
            D_80086FBC_[1] += D_80086FB8_[1];
            D_80086FBC_[0] += D_80086FB8_[0];
            if (D_80086FA8 == 0) {
                D_80086FBC_[1] = D_80086FAC[1];
                D_80086FBC_[0] = D_80086FAC[0];
            }
        }
        if ((D_80086FBC_[1] >> 8) != 0 || (D_80086FBC_[0] >> 8) != 0) {
            GetDispEnv(&env);
            env.screen.x = ((rand() & 0xFFFF) * ((s16)D_80086FBC_[0] >> 8)) / 0x10000 + (s16)D_80086FBC_[0] / 512;
            t = ((rand() & 0xFFFF) * ((s16)D_80086FBC_[1] >> 8)) / 0x10000;
            env.screen.y = t + (s16)((s16)D_80086FBC_[1] / 512 + 10);
            PutDispEnv(&env);
        }
    }
}

typedef struct Task8003F414 {
    void (*fn)(struct Task8003F414 *);
    struct Task8003F414 *next;
} Task8003F414;
extern u8 D_8006B394;
extern s32 D_8006B488;
extern u8 D_8006B3F4;
extern u8 D_8007EAA8[];
extern u8 D_8006B458;
extern u8 D_8007E9FD;
extern u16 D_8007EE08;
extern u16 D_8007EAAA;
extern s32 *D_8006B48C;

void func_8003F414(void) {
    Task8003F414 *t;
    if (D_8006B394 == 0) {
        D_8006B488++;
        func_8003F2A8();
        for (t = (Task8003F414 *)D_8006B48C; t != NULL; t = t->next) {
            t->fn(t);
        }
        if (D_8006B3F4 != 0 && D_8007EAA8[0x24] == 0 && (D_8007EAA8[0x25] >> 4) == 1) {
            func_80029B8C(&D_8007EAA8[0x24]);
        }
    }
    if (D_8006B458 != 0) {
        if (PadGetState(0) < 2) {
            D_8007E9FD = 0;
            D_8007EE08 = 0;
        } else {
            D_8007EE08 |= ~((D_8007EAAA >> 8) | ((D_8007EAAA & 0xFF) << 8));
        }
    }
}

typedef struct { s16 x, y, w, h; } Rc_hF528;
typedef struct { u16 h0, h2; } Kp_hF528;
extern s16 D_8006B476_hF528 asm("D_8006B476");
extern u8 D_80043A20_hF528[] asm("D_80043A20");
extern u8 D_8006B3F7_hF528 asm("D_8006B3F7");
extern void SetDispMask_hF528(s32) asm("SetDispMask");
extern void ClearImage_hF528(Rc_hF528 *, s32, s32, s32) asm("ClearImage");
extern void DrawSync_hF528(s32) asm("DrawSync");
extern Kp_hF528 D_8007E9E8_hF528 asm("D_8007E9E8");
extern void VSync_hF528(s32) asm("VSync");
extern void func_8002B6C0_hF528(void) asm("func_8002B6C0");
void func_8003F528(void) {
    Rc_hF528 r;

    if (D_8006B476_hF528 == 0) {
        asm("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0"
            : : "r"(D_80043A20_hF528) : "t0", "memory");
    }
    D_8006B476_hF528++;
    SetDispMask_hF528(1);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    ClearImage_hF528(&r, 0xFF, 0, 0);
    DrawSync_hF528(0);
    while (1) {
        if (D_8007E9E8_hF528.h2 & 0x800) {
            break;
        }
        if (D_8006B3F7_hF528 == 0) {
            asm volatile(".word 0x1000D");
        }
        VSync_hF528(0);
        func_8002B6C0_hF528();
    }
    D_8006B476_hF528--;
    if (D_8006B476_hF528 == 0) {
        asm("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory");
    }
    if (D_8006B476_hF528 < 0) {
        D_8006B476_hF528 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/unk_8003DD74", .L8003F63C);

extern u8 D_8007E9FD;
extern s32 D_8006B480;
extern u8 D_8006B455;
extern u8 D_8006B47E;
extern u8 D_8006B47B;
extern u8 D_8006B47C;
extern s16 D_8006B476;
extern u8 D_8006B3F4;

void func_8003F7D4(void) {
    D_8007E9FD = 0;
    D_8006B480 = 0;
    D_8006B455 = 0;
    D_8006B47E = 0;
    D_8006B47B = 0;
    D_8006B47C = 0;
    D_8006B476 = 0;
    func_8003F934();
    func_8003B420();
    func_80042364();
    if (D_8006B3F4 != 0) {
        func_80336CD8();
        func_803356C8();
    }
    func_800328F0();
    func_80029F04();
    func_8002B400();
    func_8002BE30();
    func_800308A4();
}

void func_8003F884(u8 *arg0, u32 arg1) {
    while (arg1 > 4) {
        *(s32 *)arg0 = 0;
        arg1 -= 4;
        arg0 += 4;
    }
    while (arg1 != 0) {
        *arg0 = 0;
        arg1--;
        arg0++;
    }
}

extern s32 *D_8006B48C;
void func_8003F8C4(s32 *arg0) {
    s32 *prev = NULL;
    s32 *n;
    for (n = D_8006B48C; n != NULL; n = (s32 *)n[1]) {
        if (n == arg0) {
            if (prev != NULL) {
                prev[1] = n[1];
            } else {
                D_8006B48C = (s32 *)n[1];
            }
        }
        prev = n;
    }
}

extern s32 *D_8006B48C;
void func_8003F920(s32 *arg0) {
    arg0[1] = (s32)D_8006B48C;
    D_8006B48C = arg0;
}

void func_8003F934(void) {
    D_8006B48C = 0;
}

void *f_41F0C_a(s32, s32) asm("func_80041F0C");
void f_4A1DC_a(void *, s32, s32, s32) asm("func_8004A1DC");
void func_8003F940(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *p = f_41F0C_a(0x16, arg0);
    if (p != NULL) {
        f_4A1DC_a(func_80041F6C(p), arg1, arg2, arg3);
    }
}

extern s16 D_80086FBC[];
extern s16 D_80086FB8[];
extern s32 D_80086FA8;
void func_8003F9AC(void) {
    D_80086FBC[1] = 0;
    D_80086FBC[0] = 0;
    D_80086FB8[1] = 0;
    D_80086FB8[0] = 0;
    D_80086FA8 = 0;
}

typedef struct { s16 x, y; } V2_3F9D8;
extern V2_3F9D8 D_80086FBC_v asm("D_80086FBC");
extern V2_3F9D8 D_80086FAC_v asm("D_80086FAC");
extern V2_3F9D8 D_80086FB8_v asm("D_80086FB8");
extern s32 D_80086FA8_w asm("D_80086FA8");
void func_8003F9D8(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        s32 sy, sx;
        arg1 <<= 8;
        sy = (arg1 - D_80086FBC_v.y) / arg2;
        arg0 <<= 8;
        sx = (arg0 - D_80086FBC_v.x) / arg2;
        D_80086FAC_v.y = arg1;
        D_80086FAC_v.x = arg0;
        D_80086FA8_w = arg2;
        D_80086FB8_v.y = sy;
        D_80086FB8_v.x = sx;
    } else {
        D_80086FBC_v.y = arg1 << 8;
        D_80086FBC_v.x = arg0 << 8;
        D_80086FA8_w = 0;
    }
}

void func_80022964(void);
void func_80022974(void);
void func_80042B20(void);
void func_8003FA64(void) {
    s32 *p = (s32 *)func_80042B20;
    s32 i;
    func_80022964();
    for (i = 0; i != 0x400; i++) {
        *p++ = 0;
    }
    func_80042B20();
    func_80022974();
}

typedef struct { s16 x, y, w, h; } RectFAB4;
extern u16 D_8007E9E8_z8[] asm("D_8007E9E8");
extern u8 D_8006B3F7_z8 asm("D_8006B3F7");
s32 SetDispMask_z8(s32) asm("SetDispMask");
s32 ClearImage_z8(RectFAB4 *, s32, s32, s32) asm("ClearImage");
s32 DrawSync_z8(s32) asm("DrawSync");
s32 VSync_z8(s32) asm("VSync");
void f_2B6C0_z8(void) asm("func_8002B6C0");
void func_8003FAB4(void) {
    RectFAB4 r;
    SetDispMask_z8(1);
    r.w = 640;
    r.x = 0;
    r.y = 0;
    r.h = 224;
    ClearImage_z8(&r, 0xFF, 0, 0);
    DrawSync_z8(0);
    while (1) {
        if (D_8007E9E8_z8[1] & 0x800) {
            break;
        }
        if (D_8006B3F7_z8 == 0) {
            __asm__ volatile(".word 0x0001000D");
        }
        VSync_z8(0);
        f_2B6C0_z8();
    }
}

typedef struct Obj8003FB60 {
    u8 pad[0x1F4];
    s16 unk1F4;
    s16 unk1F6;
} Obj8003FB60;
void func_80095A08(Obj8003FB60 *, s16 *);
s32 SquareRoot0(s32);
void func_8003FB60(Obj8003FB60 *o) {
    s16 v[12];
    s32 t;
    func_80095A08(o, v);
    t = (v[1] << 12) / 1067;
    t -= 0x1000;
    t /= 2;
    t += 0x1000;
    if (t > 0x10000) {
        t = 0x8000;
    }
    if (t < 0x300) {
        t = 0x300;
    }
    o->unk1F4 = t;
    t = (SquareRoot0(v[0] * v[0] + v[2] * v[2]) << 12) / 572;
    t -= 0x1000;
    t /= 2;
    t += 0x1000;
    if (t > 0x10000) {
        t = 0x8000;
    }
    if (t < 0x300) {
        t = 0x300;
    }
    o->unk1F6 = t;
}
