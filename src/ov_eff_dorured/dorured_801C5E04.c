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

#define gte_ldv3_h6964(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h6964() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6964(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_nclip_h6964() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h6964(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy3_h6964(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h6964(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h6964(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h6964() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h6964(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_avsz4_h6964() __asm__ volatile ("nop; nop; avsz4")
typedef struct { s16 vx, vy, vz, pad; } Sv_h6964;
typedef struct { s32 vx, vy, vz, pad; } Vc_h6964;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h6964;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 x1, y1; s16 x2, y2; s16 x3, y3; } F4_h6964;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } Gt_h6964;
typedef struct { u8 u0, v0, u1, v1, u2, v2; s16 i2, i0, i1; } T3_h6964;
typedef struct { u32 c; s16 i0, i1, i2, i3; } T4_h6964;
typedef struct { u8 u0, v0, u1, v1, u2, v2, u3, v3; s16 i0, i1, i2, i3; } T5_h6964;
typedef struct { u8 p[4]; s32 *w4; } Md_h6964;
typedef struct { Md_h6964 *w0; u8 p[0x28]; u8 r2C, g2D, b2E; u8 p2F[0x45]; u16 h74, h76, h78, h7A, h7C, h7E; u8 p80[4]; s32 x84, x88, x8C; u8 p90[0x14]; s16 hA4[4]; u8 pAC[0x116]; s16 h1C2; } Ob_h6964;
typedef struct { Sv_h6964 v[4]; u8 u0, v0, u1, v1, u2, v2, u3, v3; u16 tpage, clut, clut2; u8 quad, used; } Sh_h6964;
extern s32 D_800A125C_h6964 asm("D_800A125C");
extern Sv_h6964 *D_800A123C_h6964 asm("D_800A123C");
extern s32 D_800A1204_h6964 asm("D_800A1204");
extern u32 *D_8007EE0C_h6964 asm("D_8007EE0C");
extern Mt_h6964 *D_8007ED6C_h6964 asm("D_8007ED6C");
extern u8 *D_1F800014_h6964 asm("D_1F800014");
extern Sh_h6964 *func_8003D8F4_h6964(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h6964(Sh_h6964 *) asm("func_8003D504");
extern void func_80098BFC_h6964(Ob_h6964 *, Sv_h6964 **) asm("func_80098BFC");
extern void func_80031AC0_h6964(Mt_h6964 *, s32, s32) asm("func_80031AC0");
extern void SetRotMatrix_h6964(Mt_h6964 *) asm("SetRotMatrix");
extern void SetTransMatrix_h6964(Mt_h6964 *) asm("SetTransMatrix");
extern void func_8009583C_h6964(Ob_h6964 *, s32, u32 **) asm("func_8009583C");
extern void func_80011534_h6964(void *) asm("func_80011534");
extern void func_800114D4_h6964(void *) asm("func_800114D4");
extern void func_80011554_h6964(void *) asm("func_80011554");
extern void func_800115B4_h6964(void *) asm("func_800115B4");
extern void func_80011474_h6964(void *, s32) asm("func_80011474");
extern void func_800114A4_h6964(void *, s32) asm("func_800114A4");
extern void Square0_h6964(Vc_h6964 *, Vc_h6964 *) asm("Square0");
extern s32 SquareRoot0_h6964(s32) asm("SquareRoot0");
extern void AddPrim_h6964(void *, void *) asm("AddPrim");
extern s32 rand_h6964(void) asm("rand");
typedef struct { s32 x, y, z, wC, w10, w14, w18; Sh_h6964 *w1C; } Lo_h6964;
extern s32 func_80026404_h6964(Mt_h6964 *, Vc_h6964 *) asm("func_80026404");
extern s32 RotMatrix_h6964(void *, Mt_h6964 *) asm("RotMatrix");
extern s32 CompMatrix_h6964(Mt_h6964 *, Mt_h6964 *, Mt_h6964 *) asm("CompMatrix");
extern s16 D_1F800010_h6964 asm("D_1F800010");
extern Lo_h6964 *func_8003B2B0_h6964(s32) asm("func_8003B2B0");
extern Lo_h6964 *func_80034024_h6964(s32) asm("func_80034024");
typedef struct { u32 w[10]; } G3_h6964;
typedef struct { u32 w[13]; } G4_h6964;
extern void func_801C6418_h6964(void) asm("func_801C6418");
extern void D_80043B30_h6964(void) asm("D_80043B30");
extern u32 *D_1F800008_h6964 asm("D_1F800008");
extern Lo_h6964 *func_80033D80_h6964(s32, void (*)(void)) asm("func_80033D80");
extern void func_80033F20_h6964(void *) asm("func_80033F20");
extern void *memcpy_h6964(void *, void *, u32) asm("memcpy");
extern void func_8003B12C_h6964(Lo_h6964 *, void (*)(void)) asm("func_8003B12C");
extern void func_800324F0_h6964(Ob_h6964 *, s32, Sv_h6964 *, Mt_h6964 *) asm("func_800324F0");
extern s32 D_801C892C_h6964 asm("D_801C892C");
extern s32 D_801C8930_h6964 asm("D_801C8930");
/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void func_801C6964(Ob_h6964 *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds) {
    Sv_h6964 buf[32];
    Mt_h6964 m; /* not used in this version */
    Vc_h6964 d, c, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    Sh_h6964 *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    s32 n, r, k;
    Sv_h6964 *v0, *v1, *v2, *v3;
    Gt_h6964 *pk, *pk2;
    s32 l;
    Lo_h6964 *e;
    Sh_h6964 *s, *h;
    F4_h6964 *pf;
    T3_h6964 *q3;
    T4_h6964 *q4;
    T5_h6964 *q5;

    pts = func_8003D8F4_h6964(D_800A125C_h6964 * 16, 1, 1);
    o->h7E |= 1;
    func_80098BFC_h6964(o, &D_800A123C_h6964);
    d.vx = o->x84 >> 12;
    d.vy = o->x88 >> 12;
    d.vz = o->x8C >> 12;
    c.vx = d.vx;
    c.vy = d.vy;
    c.vz = d.vz;
    c.vy += yofs;
    SetRotMatrix_h6964(D_8007ED6C_h6964);
    SetTransMatrix_h6964(D_8007ED6C_h6964);
    cnt = 0;
    num = *o->w0->w4;
    tp = o->h74;
    cl = o->h76;
    i = 0;
    if (num > 0) {
        do {
            func_8009583C_h6964(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3_h6964 *)*p++;
                    while (--n != -1) {
                        pk = (void *)D_1F800014_h6964;
                        D_1F800014_h6964 += 0x28;
                        func_80011534_h6964(pk);
                        if (q3->i0 >= 0) {
                            v0 = &D_800A123C_h6964[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &D_800A123C_h6964[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &D_800A123C_h6964[q3->i2 / 8];
                        } else {
                            v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h6964(v0, v1, v2);
                        gte_rtpt_h6964();
                        gte_stflg_h6964(&flg);
                        gte_nclip_h6964();
                        gte_stopz_h6964(&opz);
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
                            gte_stsxy3_h6964(&pk->x0, &pk->x1, &pk->x2);
                            gte_stszotz_h6964(&otz);
                            otz >>= D_800A1204_h6964;
                            d.vx = v0->vx - c.vx;
                            d.vy = v0->vy - c.vy;
                            d.vz = v0->vz - c.vz;
                            Square0_h6964(&d, &d);
                            k = SquareRoot0_h6964(d.vx + d.vy + d.vz) - near;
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
                            Square0_h6964(&d, &d);
                            k = SquareRoot0_h6964(d.vx + d.vy + d.vz) - near;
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
                            Square0_h6964(&d, &d);
                            k = SquareRoot0_h6964(d.vx + d.vy + d.vz) - near;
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
                                if (pk->r0 == 0x80 && pk->r1 == 0x80 && pk->r2 == 0x80) {
                                    AddPrim_h6964(&D_8007EE0C_h6964[otz], pk);
                                } else {
                                    func_80011474_h6964(pk, 1);
                                    pk2 = (void *)D_1F800014_h6964;
                                    D_1F800014_h6964 += 0x34;
                                    *(G3_h6964 *)pk2 = *(G3_h6964 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->h7A;
                                    AddPrim_h6964(&D_8007EE0C_h6964[otz], pk);
                                    AddPrim_h6964(&D_8007EE0C_h6964[otz], pk2);
                                    if (pk->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Sh_h6964 *h = &pts[cnt++];
                                            h->v[0].vx = v0->vx;
                                            h->v[0].vy = v0->vy;
                                            h->v[0].vz = v0->vz;
                                            h->v[1].vx = v1->vx;
                                            h->v[1].vy = v1->vy;
                                            h->v[1].vz = v1->vz;
                                            h->v[2].vx = v2->vx;
                                            h->v[2].vy = v2->vy;
                                            h->v[2].vz = v2->vz;
                                            h->quad = 0;
                                            h->tpage = pk->tpage;
                                            h->clut = pk->clut;
                                            h->clut2 = o->h7A;
                                            h->u0 = q3->u0;
                                            h->u1 = q3->u1;
                                            h->u2 = q3->u2;
                                            h->v0 = q3->v0;
                                            h->v1 = q3->v1;
                                            h->v2 = q3->v2;
                                            h->used = 0;
                                        } while (0);
                                    }
                                }
                            }
                        }
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4_h6964 *)*p++;
                    while (--n != -1) {
                        pf = (void *)D_1F800014_h6964;
                        D_1F800014_h6964 += 0x14;
                        func_800114D4_h6964(pf);
                        func_80011474_h6964(pf, 0);
                        func_800114A4_h6964(pf, 1);
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h6964[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h6964[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h6964[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h6964(v0, v1, v2);
                        gte_rtpt_h6964();
                        gte_stflg_h6964(&flg);
                        gte_nclip_h6964();
                        gte_stopz_h6964(&opz);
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
                            gte_stsxy3_h6964(&pf->x0, &pf->x1, &pf->x2);
                            gte_stszotz_h6964(&otz);
                            otz >>= D_800A1204_h6964;
                            AddPrim_h6964(&D_8007EE0C_h6964[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    p++;
                    q4 = (T4_h6964 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h6964[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h6964[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h6964[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &D_800A123C_h6964[q4->i3 / 8];
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pf = (void *)D_1F800014_h6964;
                        D_1F800014_h6964 += 0x18;
                        func_80011554_h6964(pf);
                        func_80011474_h6964(pf, 0);
                        func_800114A4_h6964(pf, 1);
                        gte_ldv3_h6964(v0, v1, v2);
                        gte_rtpt_h6964();
                        gte_stflg_h6964(&flg);
                        gte_nclip_h6964();
                        gte_stopz_h6964(&opz);
                        gte_stsxy3_h6964(&pf->x0, &pf->x1, &pf->x2);
                        gte_ldv0_h6964(v3);
                        gte_rtps_h6964();
                        gte_nclip_h6964();
                        gte_stopz_h6964(&opz2);
                        gte_stsxy_h6964(&pf->x3);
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
                            gte_avsz4_h6964();
                            gte_stszotz_h6964(&otz);
                            otz >>= D_800A1204_h6964;
                            AddPrim_h6964(&D_8007EE0C_h6964[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    p++;
                    q5 = (T5_h6964 *)*p++;
                    while (--n != -1) {
                        if (q5->i0 >= 0) {
                            v0 = &D_800A123C_h6964[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &D_800A123C_h6964[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &D_800A123C_h6964[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &D_800A123C_h6964[q5->i3 / 8];
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pk = (void *)D_1F800014_h6964;
                        D_1F800014_h6964 += 0x34;
                        func_800115B4_h6964(pk);
                        gte_ldv3_h6964(v0, v1, v2);
                        gte_rtpt_h6964();
                        gte_stflg_h6964(&flg);
                        gte_nclip_h6964();
                        gte_stopz_h6964(&opz);
                        gte_stsxy3_h6964(&pk->x0, &pk->x1, &pk->x2);
                        gte_ldv0_h6964(v3);
                        gte_rtps_h6964();
                        gte_nclip_h6964();
                        gte_stopz_h6964(&opz2);
                        gte_stsxy_h6964(&pk->x3);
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
                            gte_avsz4_h6964();
                            gte_stszotz_h6964(&otz);
                            otz >>= D_800A1204_h6964;
                            d2.vx = v0->vx - c.vx;
                            d2.vy = v0->vy - c.vy;
                            d2.vz = v0->vz - c.vz;
                            Square0_h6964(&d2, &d2);
                            k = SquareRoot0_h6964(d2.vx + d2.vy + d2.vz) - near;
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
                            Square0_h6964(&d2, &d2);
                            k = SquareRoot0_h6964(d2.vx + d2.vy + d2.vz) - near;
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
                            Square0_h6964(&d2, &d2);
                            k = SquareRoot0_h6964(d2.vx + d2.vy + d2.vz) - near;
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
                            Square0_h6964(&d2, &d2);
                            k = SquareRoot0_h6964(d2.vx + d2.vy + d2.vz) - near;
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
                                if (pk->r0 == 0x80 && pk->r1 == 0x80 && pk->r2 == 0x80 && pk->r3 == 0x80) {
                                    AddPrim_h6964(&D_8007EE0C_h6964[otz], pk);
                                } else {
                                    func_80011474_h6964(pk, 1);
                                    pk2 = (void *)D_1F800014_h6964;
                                    D_1F800014_h6964 += 0x34;
                                    *(G4_h6964 *)pk2 = *(G4_h6964 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->h7A;
                                    AddPrim_h6964(&D_8007EE0C_h6964[otz], pk);
                                    AddPrim_h6964(&D_8007EE0C_h6964[otz], pk2);
                                    if (pk->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Sh_h6964 *h = &pts[cnt++];
                                            h->v[0].vx = v0->vx;
                                            h->v[0].vy = v0->vy;
                                            h->v[0].vz = v0->vz;
                                            h->v[1].vx = v1->vx;
                                            h->v[1].vy = v1->vy;
                                            h->v[1].vz = v1->vz;
                                            h->v[2].vx = v2->vx;
                                            h->v[2].vy = v2->vy;
                                            h->v[2].vz = v2->vz;
                                            h->v[3].vx = v3->vx;
                                            h->v[3].vy = v3->vy;
                                            h->v[3].vz = v3->vz;
                                            h->tpage = pk->tpage;
                                            h->clut = pk->clut;
                                            h->clut2 = o->h7A;
                                            h->quad = 1;
                                            h->u0 = q5->u0;
                                            h->u1 = q5->u1;
                                            h->u2 = q5->u2;
                                            h->u3 = q5->u3;
                                            h->v0 = q5->v0;
                                            h->v1 = q5->v1;
                                            h->v2 = q5->v2;
                                            h->v3 = q5->v3;
                                            h->used = 0;
                                        } while (0);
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
    if (D_1F800010_h6964 != 0 && D_801C892C_h6964 != 0) {
        for (l = 0; l != rate * D_1F800010_h6964; l++) {
            s32 n;
            n = rand_h6964() % cnt;
            if (cnt != 0) {
                s = &pts[n];
                if (s->used == 0) {
                    e = func_80034024_h6964(D_801C892C_h6964);
                    if (e != 0) {
                        s32 size;
                        Lo_h6964 *e2;
                        size = ((u16 *)e)[-6] * 4 + (s32)D_1F800008_h6964 - (s32)e;
                        e2 = func_80033D80_h6964(size + sizeof(Sh_h6964), D_80043B30_h6964);
                        if (e2 == 0) {
                            func_80033F20_h6964(e);
                            break;
                        }
                        memcpy_h6964(e2, e, size);
                        func_80033F20_h6964(e);
                        e = e2;
                        e->w1C = (Sh_h6964 *)((u8 *)e + size);
                        d2.vx = 0;
                        d2.vy = 0;
                        d2.vz = 0;
                        if (s->quad != 0) {
                            d2.vx += s->v[0].vx;
                            d2.vy += s->v[0].vy;
                            d2.vz += s->v[0].vz;
                            d2.vx += s->v[1].vx;
                            d2.vy += s->v[1].vy;
                            d2.vz += s->v[1].vz;
                            d2.vx += s->v[2].vx;
                            d2.vy += s->v[2].vy;
                            d2.vz += s->v[2].vz;
                            d2.vx += s->v[3].vx;
                            d2.vy += s->v[3].vy;
                            d2.vz += s->v[3].vz;
                            d2.vx /= 4;
                            d2.vy /= 4;
                            d2.vz /= 4;
                        } else {
                            d2.vx += s->v[0].vx;
                            d2.vy += s->v[0].vy;
                            d2.vz += s->v[0].vz;
                            d2.vx += s->v[1].vx;
                            d2.vy += s->v[1].vy;
                            d2.vz += s->v[1].vz;
                            d2.vx += s->v[2].vx;
                            d2.vy += s->v[2].vy;
                            d2.vz += s->v[2].vz;
                            d2.vx /= 3;
                            d2.vy /= 3;
                            d2.vz /= 3;
                        }
                        s->v[0].vx -= d2.vx;
                        s->v[0].vy -= d2.vy;
                        s->v[0].vz -= d2.vz;
                        s->v[1].vx -= d2.vx;
                        s->v[1].vy -= d2.vy;
                        s->v[1].vz -= d2.vz;
                        s->v[2].vx -= d2.vx;
                        s->v[2].vy -= d2.vy;
                        s->v[2].vz -= d2.vz;
                        s->v[3].vx -= d2.vx;
                        s->v[3].vy -= d2.vy;
                        s->v[3].vz -= d2.vz;
                        s->used = 1;
                        *e->w1C = *s;
                        e->x = d2.vx << 16;
                        e->y = d2.vy << 16;
                        e->z = d2.vz << 16;
                        func_8003B12C_h6964(e, func_801C6418_h6964);
                        if (D_801C8930_h6964 != 0 && rand_h6964() % (odds + 1) == 0) {
                            e = func_80034024_h6964(D_801C8930_h6964);
                            if (e != 0) {
                                e->x = d2.vx << 16;
                                e->y = d2.vy << 16;
                                e->z = d2.vz << 16;
                            }
                        }
                    }
                }
            }
        }
    }
    func_8003D504_h6964(pts);
}
