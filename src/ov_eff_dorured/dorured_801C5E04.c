#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
void func_801C5F94_r3_b700(s32, u8 *) asm("func_801C5F94");
u8 **func_800309D0_r3_b700(s32) asm("func_800309D0");
s16 *func_8003C630_r3_b700(s32, void *) asm("func_8003C630");
void func_801C623C_r3_b700(void) asm("func_801C623C");
void func_8009635C_r3_b700(u8 *, s32, s32) asm("func_8009635C");
void func_801C6360_r3_1C635C_b700(void) asm("func_801C635C");
void func_801C63F0_r3_1C63EC_b700(void) asm("func_801C63EC");
void func_801C63F8_r3_1C63F4_b700(void) asm("func_801C63F4");
s32 func_8002CEB4_r3_b700(s32, u8 *) asm("func_8002CEB4");
/* Effect entry point: dispatches setup/update/teardown and script commands. */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;
    u8 **h;
    u8 **h2;
    s16 *t;
    u8 *o;

    switch (mode) {
    case 0x101:
        func_801C5F94_r3_b700(mode, arg1);
        break;
    case 0x100:
        h = func_800309D0_r3_b700(0);
        t = func_8003C630_r3_b700(0x14, func_801C623C_r3_b700);
        t[0] = 0;
        t[1] = *(u16 *)(arg1 + 4);
        *(u8 ***)(t + 6) = h;
        t[2] = *(u16 *)(arg1 + 8);
        t[3] = *(u16 *)(arg1 + 0xA);
        t[4] = *(u16 *)(arg1 + 0xC);
        t[5] = arg1[0xE];
        t[8] = arg1[0xF];
        break;
    case 0x59:
        h2 = func_800309D0_r3_b700(*(s16 *)(arg1 + 0xA));
        if (h2 != NULL) {
            o = *h2;
            *(u16 *)(o + 0x22) = *(u16 *)(arg1 + 0xC);
            *(u16 *)(o + 0x2A) = *(u16 *)(arg1 + 0xE) + 0x40;
            func_8009635C_r3_b700(*h2, *(s16 *)(arg1 + 8), 0x20);
        }
        break;
    case 0:
        func_801C6360_r3_1C635C_b700();
        break;
    case 1:
        func_801C63F0_r3_1C63EC_b700();
        break;
    case 2:
        func_801C63F8_r3_1C63F4_b700();
        ret = func_8002CEB4_r3_b700(2, arg1);
        break;
    default:
        ret = func_8002CEB4_r3_b700(mode, arg1);
        break;
    }
    return ret;
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b10(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5FD0_b10() asm("func_801C5FD0");
void func_801C5F94(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b10(4, func_801C6610_b13_1C5FD0_b10) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h5FD0;
typedef struct { Rect_h5FDC_h5FD0 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h5FD0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h5FD0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h5FD0;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h5FD0;
extern s32 D_8007EE0C_h5FD0 asm("D_8007EE0C");
extern u16 D_1F800010_h5FD0 asm("D_1F800010");
extern u8 *D_1F800014_h5FD0 asm("D_1F800014");
void GetDispEnv_h5FDC_h5FD0(DispEnv_h5FDC_h5FD0 *) asm("GetDispEnv");
void func_80033F20_h5FD0(s16 *) asm("func_80033F20");
void func_80011574_h5FD0(void *) asm("func_80011574");
void func_80011554_h5FD0(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h5FD0(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h5FD0(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h5FD0(void *, Rect_h5FDC_h5FD0 *, s32, s32) asm("SetDrawMove");
void func_801C5FD0(s16 *a0) {
    DispEnv_h5FDC_h5FD0 env;
    Rect_h5FDC_h5FD0 rc;
    FT4_h5FDC_h5FD0 *p;
    F4_h5FDC_h5FD0 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h5FD0;
    GetDispEnv_h5FDC_h5FD0(&env);
    a0[0] -= D_1F800010_h5FD0;
    if (a0[0] < 0) {
        func_80033F20_h5FD0(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h5FD0 *)D_1F800014_h5FD0;
        D_1F800014_h5FD0 += sizeof(FT4_h5FDC_h5FD0);
        func_80011574_h5FD0(p);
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
        p->tpage = GetTPage_h5FDC_h5FD0(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h5FD0(ot, p);
        f = (F4_h5FDC_h5FD0 *)D_1F800014_h5FD0;
        D_1F800014_h5FD0 += sizeof(F4_h5FDC_h5FD0);
        func_80011554_h5FD0(f);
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
        AddPrim_h5FDC_h5FD0(ot, f);
        {
            Stp_h5FDC_h5FD0 *s = (Stp_h5FDC_h5FD0 *)D_1F800014_h5FD0;
            D_1F800014_h5FD0 += sizeof(Stp_h5FDC_h5FD0);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h5FD0(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h5FD0;
        D_1F800014_h5FD0 += 0x18;
        SetDrawMove_h5FDC_h5FD0(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h5FD0(ot, m);
        {
            Stp_h5FDC_h5FD0 *s = (Stp_h5FDC_h5FD0 *)D_1F800014_h5FD0;
            D_1F800014_h5FD0 += sizeof(Stp_h5FDC_h5FD0);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h5FD0(ot, s);
        }
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h623C;
typedef struct { Kz_h623C *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h623C;
typedef struct { s16 h0, h2, h4, h6, h8, hA; Ac_h623C *wC; s16 h10; } Tk_h623C;
typedef struct { u8 p[8]; u16 h8; } Q_h623C;
extern s16 D_1F800010_h623C asm("D_1F800010");
extern Q_h623C *D_801C892C_h623C asm("D_801C892C");
extern Q_h623C *D_801C8930_h623C asm("D_801C8930");
extern void func_80033F20_h623C(Tk_h623C *) asm("func_80033F20");
extern void func_80096888_h623C(Kz_h623C *) asm("func_80096888");
extern void func_80094140_h623C(Kz_h623C *) asm("func_80094140");
extern void func_80094318_h623C(Kz_h623C *) asm("func_80094318");
extern void func_801C6964_h623C(Kz_h623C *, s32, s32, s32, s32, s32) asm("func_801C6964");
void func_801C623C(Tk_h623C *t) {
    Kz_h623C *k = t->wC->m;
    s32 b;

    t->h0 += D_1F800010_h623C;
    if (t->h2 < t->h0) {
        func_80033F20_h623C(t);
    } else {
        b = t->h4 * t->h0 / t->h2;
        func_80096888_h623C(k);
        func_80094140_h623C(k);
        func_80094318_h623C(k);
        func_801C6964_h623C(k, b + t->h6, t->h6, t->h8, t->hA, t->h10);
    }
    if (D_801C892C_h623C != 0) {
        D_801C892C_h623C->h8 += D_1F800010_h623C;
    }
    if (D_801C8930_h623C != 0) {
        D_801C8930_h623C->h8 += D_1F800010_h623C;
    }
}

s32 func_80029C68_b111(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b111() asm("func_8002E5B8");
u8 **func_800309D0_b111(s32) asm("func_800309D0");
s32 func_80041F0C_b111(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b111(s32) asm("func_80041F6C");
extern s32 D_801C892C_b111 asm("D_801C892C");
extern s32 D_801C8930_b111 asm("D_801C8930");
extern s32 D_801C8934_b111 asm("D_801C8934");

void func_801C635C(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b111(&D_801C8934_b111);
    func_8002E5B8_b111();
    temp_v0 = func_80041F0C_b111(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C892C_b111 = func_80041F6C_b111(temp_v0);
    }
    temp_v0_2 = func_80041F0C_b111(0xA, 0x3165696B);
    if (temp_v0_2 != 0) {
        D_801C8930_b111 = func_80041F6C_b111(temp_v0_2);
    }
    *(s16 *)((u8 *)(*func_800309D0_b111(0)) + 0x146) = 8;
}

void func_801C63EC(void) {
}

s32 func_80029C94_b112(s32 *) asm("func_80029C94");
extern s32 D_801C8934_b112 asm("D_801C8934");

void func_801C63F4(void) {
    func_80029C94_b112(&D_801C8934_b112);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h638C_h6418;
typedef struct { SV_h638C_h6418 v[4]; u8 uv[8]; u16 tpage, clut, clut2; u8 quad; } Def_h638C_h6418;
typedef struct { u8 pad[0x1C]; Def_h638C_h6418 *def; u8 pad2[0x74 - 0x20]; u32 col; u8 pad3[6]; s16 zofs; } Obj_h638C_h6418;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; } Ft3_h638C_h6418;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft4_h638C_h6418;
extern u8 *D_1F800014_h6418 asm("D_1F800014");
extern u8 *D_1F80000C_h6418 asm("D_1F80000C");
extern u8 D_8006B3EE_h6418 asm("D_8006B3EE");
extern u32 *D_8007EE0C_h6418 asm("D_8007EE0C");
u8 func_80037E68_h6418(Obj_h638C_h6418 *) asm("func_80037E68");
void func_80011574_h6418(void *) asm("func_80011574");
void func_800114F4_h6418(void *) asm("func_800114F4");
void func_80011474_h6418(void *, s32) asm("func_80011474");
void func_800114A4_h6418(void *, s32) asm("func_800114A4");
void AddPrim_h638C_h6418(void *, void *) asm("AddPrim");
#define gte_ldv3_h638C_h6418(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldv0_h638C_h6418(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h638C_h6418() __asm__ volatile ("nop; nop; rtpt")
#define gte_rtps_h638C_h6418() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy3_h638C_h6418(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy_h638C_h6418(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h638C_h6418(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h638C_h6418(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h638C_h6418;
/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void func_801C6418(Obj_h638C_h6418 *obj) {
    s32 flag, otz;
    Def_h638C_h6418 *def;
    u32 *ot;

    if (func_80037E68_h6418(obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4_h638C_h6418 *p, *q;

        p = (Ft4_h638C_h6418 *)D_1F800014_h6418;
        D_1F800014_h6418 += sizeof(Ft4_h638C_h6418);
        if (D_1F80000C_h6418 < D_1F800014_h6418) {
            D_1F800014_h6418 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_80011574_h6418(p);
        func_80011474_h6418(p, 1);
        func_800114A4_h6418(p, 0);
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
        gte_ldv3_h638C_h6418(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h638C_h6418();
        gte_stsxy3_h638C_h6418(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h638C_h6418(&def->v[3]);
        gte_rtps_h638C_h6418();
        gte_stsxy_h638C_h6418(&p->x3);
        gte_stflg_h638C_h6418(&flag);
        if (flag < 0) {
            D_1F800014_h6418 -= sizeof(Ft4_h638C_h6418);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_h638C_h6418(&otz);
        otz >>= D_8006B3EE_h6418;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h638C_h6418 *)p)->addr = ((Tag_h638C_h6418 *)&D_8007EE0C_h6418[otz])->addr;
        ((Tag_h638C_h6418 *)&D_8007EE0C_h6418[otz])->addr = (u32)p;
        q = (Ft4_h638C_h6418 *)D_1F800014_h6418;
        D_1F800014_h6418 += sizeof(Ft4_h638C_h6418);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h638C_h6418(&D_8007EE0C_h6418[otz], q);
    } else {
        Ft3_h638C_h6418 *p, *q;

        p = (Ft3_h638C_h6418 *)D_1F800014_h6418;
        D_1F800014_h6418 += sizeof(Ft3_h638C_h6418);
        if (D_1F80000C_h6418 < D_1F800014_h6418) {
            D_1F800014_h6418 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_800114F4_h6418(p);
        func_80011474_h6418(p, 1);
        func_800114A4_h6418(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_h638C_h6418(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h638C_h6418();
        gte_stsxy3_h638C_h6418(&p->x0, &p->x1, &p->x2);
        gte_stflg_h638C_h6418(&flag);
        if (flag < 0) {
            D_1F800014_h6418 -= sizeof(Ft3_h638C_h6418);
            return;
        }
        gte_stszotz_h638C_h6418(&otz);
        otz >>= D_8006B3EE_h6418;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h638C_h6418 *)p)->addr = ((Tag_h638C_h6418 *)&D_8007EE0C_h6418[otz])->addr;
        ((Tag_h638C_h6418 *)&D_8007EE0C_h6418[otz])->addr = (u32)p;
        q = (Ft3_h638C_h6418 *)D_1F800014_h6418;
        D_1F800014_h6418 += sizeof(Ft3_h638C_h6418);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h638C_h6418(&D_8007EE0C_h6418[otz], q);
    }
}

INCLUDE_ASM("asm/ov_eff_dorured/nonmatchings/dorured_801C5E04", func_801C6964);
