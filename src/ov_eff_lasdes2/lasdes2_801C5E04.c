#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C5E04);

s32 func_8001AAB8_b163() asm("func_8001AAB8");
s32 func_80033F20_b163(s32) asm("func_80033F20");

void func_801C63B0(s32 arg0) {
    if (func_8001AAB8_b163() != 0) {
        func_80033F20_b163(arg0);
    }
}

typedef struct { u8 r, g, b, c; } Cl_h63E4;
typedef struct { s32 w0; s16 h4, h6; Cl_h63E4 a, b; } Tk_h63E4;
extern s16 D_1F800010_h63E4 asm("D_1F800010");
extern Cl_h63E4 D_801CA8DC_h63E4 asm("D_801CA8DC");
extern void func_80033F20_h63E4(Tk_h63E4 *) asm("func_80033F20");
/* Blend the screen colour from a to b over h6 ticks. */
void func_801C63E4(Tk_h63E4 *t) {
    Cl_h63E4 c;

    if (D_1F800010_h63E4 != 0) {
        if (t->h6 != 0) {
            c.r = t->a.r + (t->b.r - t->a.r) * t->h4 / t->h6;
            c.g = t->a.g + (t->b.g - t->a.g) * t->h4 / t->h6;
            c.b = t->a.b + (t->b.b - t->a.b) * t->h4 / t->h6;
        }
        t->h4 += D_1F800010_h63E4;
        if (t->h6 < t->h4) {
            c = t->b;
            func_80033F20_h63E4(t);
        }
        D_801CA8DC_h63E4 = c;
    }
}

/* near-twin of func_8002E284 (0 immediates changed) */
u8 *f_3C630_a_b5(s32, void *) asm("func_8003C630");
void func_801C63E4_b5(void) asm("func_801C63E4");
void func_801C6518(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = f_3C630_a_b5(0x10, func_801C63E4_b5);
    *(u16 *)(p + 4) = 0;
    p[0xC] = arg0;
    p[0xD] = arg1;
    p[0xE] = arg2;
    *(u16 *)(p + 6) = arg4;
}

typedef struct { u8 r, g, b, a; } C2C334_h6580;
extern C2C334_h6580 D_801CA8DC_h6580 asm("D_801CA8DC");
extern u8 D_801CA8E0_h6580 asm("D_801CA8E0");
void f_2C1C8_h6580(void *) asm("func_801C63E4");
u8 *f_3BE00_h6580(u8 *, void (*)(void *)) asm("func_8003BE00");
u8 *f_2E284_h6580(s32, s32, s32, s32, s32) asm("func_801C6518");
void f_33F20_h6580(void *) asm("func_80033F20");
void func_801C6580(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = NULL;
again:
    while ((p = f_3BE00_h6580(p, f_2C1C8_h6580)) != NULL) {
        if (*(u32 *)p & 1) {
            f_33F20_h6580(p);
            goto again;
        }
    }
    if (D_801CA8DC_h6580.r == arg0 && D_801CA8DC_h6580.g == arg1 && D_801CA8DC_h6580.b == arg2 &&
        (D_801CA8E0_h6580 == arg3 || arg3 == -1)) {
        return;
    }
    p = f_2E284_h6580(arg0, arg1, arg2, arg3, arg4);
    *(u32 *)p |= 1;
    *(C2C334_h6580 *)(p + 8) = D_801CA8DC_h6580;
    if (arg3 != -1) {
        D_801CA8E0_h6580 = arg3;
    }
    f_2C1C8_h6580(p);
}

typedef struct { s16 x, y, w, h; } Rect_h66C4;
extern u16 D_1F800010_h66C4 asm("D_1F800010");
extern u16 D_801CA8EC_h66C4[] asm("D_801CA8EC");
extern u16 D_801CAAEC_h66C4[] asm("D_801CAAEC");
void func_80033F20_h66C4(s16 *) asm("func_80033F20");
void LoadImage_h66C4(Rect_h66C4 *, u16 *) asm("LoadImage");
#define gte_lddp_h66C4(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_h66C4(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_h66C4() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_h66C4(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")
/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C66C4(s16 *obj) {
    s32 c[3];
    Rect_h66C4 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_h66C4;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_h66C4(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801CA8EC_h66C4;
    dst = D_801CAAEC_h66C4;
    gte_lddp_h66C4(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_h66C4(c);
        gte_gpf12_h66C4();
        gte_stlvl_h66C4(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_h66C4(&rect, D_801CAAEC_h66C4);
}

typedef struct { s16 t, max; s32 x4; } S6818_h6818;
extern s32 D_801CA668_h6818 asm("D_801CA668");
extern s32 D_801CA670_h6818 asm("D_801CA670");
extern s16 D_1F800010_h6818 asm("D_1F800010");
extern void func_80033F20_h6818() asm("func_80033F20");
void func_801C6818(S6818_h6818 *a0) {
    D_801CA668_h6818 = a0->x4;
    a0->t += D_1F800010_h6818;
    if (a0->t > a0->max) {
        D_801CA670_h6818 = 0x80;
        func_80033F20_h6818(a0);
    } else {
        D_801CA670_h6818 = (a0->t << 7) / a0->max;
    }
}

typedef struct { s16 t, max; s32 x4; } S6898_h6898;
typedef struct { u8 pad[0x18]; s32 x18; } T6898_h6898;
extern T6898_h6898 *D_801CA668_h6898 asm("D_801CA668");
extern s32 D_801CA670_h6898 asm("D_801CA670");
extern s16 D_1F800010_h6898 asm("D_1F800010");
extern void func_80033F20_h6898() asm("func_80033F20");
extern void func_80032D78_h6898() asm("func_80032D78");
void func_801C6898(S6898_h6898 *a0) {
    a0->t += D_1F800010_h6898;
    if (a0->t > a0->max) {
        D_801CA670_h6898 = 0;
        func_80033F20_h6898(a0);
        func_80032D78_h6898(D_801CA668_h6898->x18);
    } else {
        D_801CA670_h6898 = 0x80 - (a0->t << 7) / a0->max;
    }
}

typedef struct { s16 t, max; s32 x4; } S6920_h6920;
typedef struct { u8 pad[0x18]; s32 x18; } T6920_h6920;
extern T6920_h6920 *D_801CA668_h6920 asm("D_801CA668");
extern T6920_h6920 *D_8006B210_h6920 asm("D_8006B210");
extern s32 D_801CA66C_h6920 asm("D_801CA66C");
extern s16 D_1F800010_h6920 asm("D_1F800010");
extern void func_80033F20_h6920() asm("func_80033F20");
extern void func_80032D78_h6920() asm("func_80032D78");
void func_801C6920(S6920_h6920 *a0) {
    a0->t += D_1F800010_h6920;
    if (a0->t > a0->max) {
        D_801CA66C_h6920 = 0xFF;
        func_80033F20_h6920(a0);
        if (D_801CA668_h6920 != 0 && D_8006B210_h6920 != D_801CA668_h6920) {
            func_80032D78_h6920(D_8006B210_h6920->x18);
        }
    } else {
        D_801CA66C_h6920 = (a0->t * 255) / a0->max;
    }
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C69C0);

typedef struct { s16 x, y, w, h; } Rc_h6B0C;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p1[0xC6]; s16 h146; } Kz_h6B0C;
typedef struct { Kz_h6B0C *m; } Ac_h6B0C;
extern Ac_h6B0C *func_80030934_h6B0C(s32) asm("func_80030934");
extern Ac_h6B0C *func_800309D0_h6B0C(s32) asm("func_800309D0");
extern void func_80029C68_h6B0C(void *) asm("func_80029C68");
extern void func_8002E5B8_h6B0C() asm("func_8002E5B8");
extern s32 func_80041F0C_h6B0C(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h6B0C(s32) asm("func_80041F6C");
extern void StoreImage_h6B0C(Rc_h6B0C *, void *) asm("StoreImage");
extern s32 func_8003D8F4_h6B0C(s32, s32, s32) asm("func_8003D8F4");
extern u8 D_801CA6B4_h6B0C[] asm("D_801CA6B4");
extern s32 D_801CA6AC_h6B0C asm("D_801CA6AC");
extern s32 D_801CA6B0_h6B0C asm("D_801CA6B0");
extern u8 D_801CA8EC_h6B0C[] asm("D_801CA8EC");
extern s32 D_801CA8E4_h6B0C asm("D_801CA8E4");
extern u8 D_801CA8E8_h6B0C asm("D_801CA8E8");
extern u8 D_8006B440_h6B0C asm("D_8006B440");
extern u8 D_8006B43E_h6B0C asm("D_8006B43E");
void func_801C6B0C(void) {
    Rc_h6B0C r;
    Rc_h6B0C unused;
    s32 i = 0;
    s32 e;
    Ac_h6B0C *ac;

    while ((ac = func_80030934_h6B0C(i++)) != 0) {
        ac->m->h7E |= 1;
    }
    func_80029C68_h6B0C(D_801CA6B4_h6B0C);
    func_8002E5B8_h6B0C();
    e = func_80041F0C_h6B0C(0xA, 0x3065696B);
    if (e != 0) {
        D_801CA6AC_h6B0C = func_80041F6C_h6B0C(e);
    }
    e = func_80041F0C_h6B0C(0xA, 0x3165696B);
    if (e != 0) {
        D_801CA6B0_h6B0C = func_80041F6C_h6B0C(e);
    }
    func_800309D0_h6B0C(0)->m->h146 = 8;
    r.x = 0;
    r.y = 0xEF;
    r.w = 0x100;
    r.h = 1;
    StoreImage_h6B0C(&r, D_801CA8EC_h6B0C);
    D_801CA8E4_h6B0C = func_8003D8F4_h6B0C(0x8120, 1, 1);
    D_801CA8E8_h6B0C = D_8006B440_h6B0C;
    D_8006B43E_h6B0C = 0;
    D_8006B440_h6B0C = 0;
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6C30);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6DF8);

s32 func_801C72A8(u8 *arg0) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = *(s32 *)(arg0 + 0x10);
    if (var_v0 <= 0) {
        var_v1 = 0;
        if (var_v0 != 0) {
            do {
                var_v0 = *(s32 *)var_v0; /* m2c-fix */
                var_v1 += 1;
            } while (var_v0 != 0);
        }
        var_v0 = var_v1;
    }
    return var_v0;
}

typedef struct { s16 x, y, z, w; } Sv_h72DC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h72DC;
typedef struct { s32 x, y, z, w; } Vc_h72DC;
extern Sv_h72DC D_8006B21C_h72DC asm("D_8006B21C");
extern Sv_h72DC D_8006B214_h72DC asm("D_8006B214");
extern Sv_h72DC D_8006B224_h72DC asm("D_8006B224");
extern u16 D_8006B22C_h72DC asm("D_8006B22C");
extern Mt_h72DC *D_8007ED6C_h72DC asm("D_8007ED6C");
extern s32 func_80027684_h72DC(s32, s32) asm("func_80027684");
extern void RotMatrix_h72DC(Sv_h72DC *, Mt_h72DC *) asm("RotMatrix");
extern void ApplyMatrixSV_h72DC(Mt_h72DC *, Sv_h72DC *, Sv_h72DC *) asm("ApplyMatrixSV");
extern void func_8003276C_h72DC(Mt_h72DC *, Sv_h72DC *, Sv_h72DC *, Sv_h72DC *) asm("func_8003276C");
/* Rebuild the view matrix with the camera rolled by D_8006B22C_h72DC. */
void func_801C72DC(void) {
    Sv_h72DC up;
    Sv_h72DC r;
    Vc_h72DC d;
    Mt_h72DC m;

    d.x = D_8006B21C_h72DC.x - D_8006B214_h72DC.x;
    d.y = D_8006B21C_h72DC.y - D_8006B214_h72DC.y;
    d.z = D_8006B21C_h72DC.z - D_8006B214_h72DC.z;
    r.y = func_80027684_h72DC(-d.x, -d.z);
    r.x = 0;
    r.z = D_8006B22C_h72DC << 2;
    RotMatrix_h72DC(&r, &m);
    up.x = 0;
    up.y = 0x1000;
    up.z = 0;
    ApplyMatrixSV_h72DC(&m, &up, &D_8006B224_h72DC);
    func_8003276C_h72DC(&m, &D_8006B214_h72DC, &D_8006B21C_h72DC, &D_8006B224_h72DC);
    *D_8007ED6C_h72DC = m;
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C7408);

typedef struct { s16 x, y, w, h; } Rc_h78BC;
typedef struct { u8 p[3]; u8 n; u32 c[2]; } Dr_h78BC;
typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } Tl_h78BC;
typedef struct { Rc_h78BC disp; Rc_h78BC screen; u8 p[4]; } De_h78BC;
extern u8 *D_1F800014_h78BC asm("D_1F800014");
extern u32 *D_8007EE0C_h78BC asm("D_8007EE0C");
extern u32 *D_8007EDFC_h78BC asm("D_8007EDFC");
extern void AddPrim_h78BC(void *, void *) asm("AddPrim");
extern void GetDispEnv_h78BC(De_h78BC *) asm("GetDispEnv");
extern void SetDrawMove_h78BC(void *, Rc_h78BC *, s32, s32) asm("SetDrawMove");
extern void func_80011694_h78BC(void *) asm("func_80011694");
/* Copy the shown frame aside, then clear the screen to black. */
void func_801C78BC(void) {
    Rc_h78BC r;
    De_h78BC d;
    Dr_h78BC *p;
    void *q;
    Tl_h78BC *t;

    p = (Dr_h78BC *)D_1F800014_h78BC;
    D_1F800014_h78BC += 0xC;
    p->n = 2;
    p->c[0] = 0xE6000000;
    p->c[1] = 0;
    AddPrim_h78BC(D_8007EE0C_h78BC, p);
    GetDispEnv_h78BC(&d);
    r = d.disp;
    q = D_1F800014_h78BC;
    D_1F800014_h78BC += 0x18;
    SetDrawMove_h78BC(q, &r, 0x1C0, 0x100);
    AddPrim_h78BC(D_8007EE0C_h78BC, q);
    p = (Dr_h78BC *)D_1F800014_h78BC;
    D_1F800014_h78BC += 0xC;
    p->n = 2;
    p->c[0] = 0xE6000001;
    p->c[1] = 0;
    AddPrim_h78BC(D_8007EE0C_h78BC, p);
    t = (Tl_h78BC *)D_1F800014_h78BC;
    D_1F800014_h78BC += 0x10;
    func_80011694_h78BC(t);
    t->r = t->g = t->b = 0;
    t->x = 0;
    t->y = 0;
    t->w = 0x140;
    t->h = 0xE0;
    AddPrim_h78BC(D_8007EDFC_h78BC + 3, t);
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C79EC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C7C64);

s32 func_80029C94_b165(s32 *) asm("func_80029C94");
u8 **func_80030934_b165(s32) asm("func_80030934");
s32 func_8003D504_b165(s32) asm("func_8003D504");
extern s8 D_8006B43E_b165 asm("D_8006B43E");
extern u8 D_8006B440_b165 asm("D_8006B440");
extern s32 D_801CA6B4_b165 asm("D_801CA6B4");
extern s32 D_801CA8E4_b165 asm("D_801CA8E4");
extern u8 D_801CA8E8_b165 asm("D_801CA8E8");

void func_801C8128(void) {
    s32 temp_a0;
    s32 var_s0;
    u8 *temp_v1;
    u8 **temp_v0;

    var_s0 = 0;
loop_1:
    temp_a0 = var_s0;
    var_s0 += 1;
    temp_v0 = func_80030934_b165(temp_a0);
    if (temp_v0 != NULL) {
        temp_v1 = *temp_v0;
        *(u16 *)(temp_v1 + 0x7E) = (u16) (*(u16 *)(temp_v1 + 0x7E) & 0xFFFE);
        goto loop_1;
    }
    func_80029C94_b165(&D_801CA6B4_b165);
    if (D_801CA8E4_b165 != 0) {
        func_8003D504_b165(D_801CA8E4_b165);
        D_801CA8E4_b165 = 0;
    }
    D_8006B43E_b165 = 1;
    D_8006B440_b165 = D_801CA8E8_b165;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h638C_h81BC;
typedef struct { SV_h638C_h81BC v[4]; u8 uv[8]; u16 tpage, clut, clut2; u8 quad; } Def_h638C_h81BC;
typedef struct { u8 pad[0x1C]; Def_h638C_h81BC *def; u8 pad2[0x74 - 0x20]; u32 col; u8 pad3[6]; s16 zofs; } Obj_h638C_h81BC;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; } Ft3_h638C_h81BC;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft4_h638C_h81BC;
extern u8 *D_1F800014_h81BC asm("D_1F800014");
extern u8 *D_1F80000C_h81BC asm("D_1F80000C");
extern u8 D_8006B3EE_h81BC asm("D_8006B3EE");
extern u32 *D_8007EE0C_h81BC asm("D_8007EE0C");
u8 func_80037E68_h81BC(Obj_h638C_h81BC *) asm("func_80037E68");
void func_80011574_h81BC(void *) asm("func_80011574");
void func_800114F4_h81BC(void *) asm("func_800114F4");
void func_80011474_h81BC(void *, s32) asm("func_80011474");
void func_800114A4_h81BC(void *, s32) asm("func_800114A4");
void AddPrim_h638C_h81BC(void *, void *) asm("AddPrim");
#define gte_ldv3_h638C_h81BC(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldv0_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h638C_h81BC() __asm__ volatile ("nop; nop; rtpt")
#define gte_rtps_h638C_h81BC() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy3_h638C_h81BC(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h638C_h81BC;
/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void func_801C81BC(Obj_h638C_h81BC *obj) {
    s32 flag, otz;
    Def_h638C_h81BC *def;
    u32 *ot;

    if (func_80037E68_h81BC(obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4_h638C_h81BC *p, *q;

        p = (Ft4_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft4_h638C_h81BC);
        if (D_1F80000C_h81BC < D_1F800014_h81BC) {
            D_1F800014_h81BC = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_80011574_h81BC(p);
        func_80011474_h81BC(p, 1);
        func_800114A4_h81BC(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->u3 = def->uv[6];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->v3 = def->uv[7];
        gte_ldv3_h638C_h81BC(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h638C_h81BC();
        gte_stsxy3_h638C_h81BC(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h638C_h81BC(&def->v[3]);
        gte_rtps_h638C_h81BC();
        gte_stsxy_h638C_h81BC(&p->x3);
        gte_stflg_h638C_h81BC(&flag);
        if (flag < 0) {
            D_1F800014_h81BC -= sizeof(Ft4_h638C_h81BC);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_h638C_h81BC(&otz);
        otz >>= D_8006B3EE_h81BC;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h638C_h81BC *)p)->addr = ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr;
        ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr = (u32)p;
        q = (Ft4_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft4_h638C_h81BC);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h638C_h81BC(&D_8007EE0C_h81BC[otz], q);
    } else {
        Ft3_h638C_h81BC *p, *q;

        p = (Ft3_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft3_h638C_h81BC);
        if (D_1F80000C_h81BC < D_1F800014_h81BC) {
            D_1F800014_h81BC = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_800114F4_h81BC(p);
        func_80011474_h81BC(p, 1);
        func_800114A4_h81BC(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_h638C_h81BC(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h638C_h81BC();
        gte_stsxy3_h638C_h81BC(&p->x0, &p->x1, &p->x2);
        gte_stflg_h638C_h81BC(&flag);
        if (flag < 0) {
            D_1F800014_h81BC -= sizeof(Ft3_h638C_h81BC);
            return;
        }
        gte_stszotz_h638C_h81BC(&otz);
        otz >>= D_8006B3EE_h81BC;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h638C_h81BC *)p)->addr = ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr;
        ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr = (u32)p;
        q = (Ft3_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft3_h638C_h81BC);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h638C_h81BC(&D_8007EE0C_h81BC[otz], q);
    }
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C8708);
