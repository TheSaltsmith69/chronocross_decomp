#include "common.h"

typedef struct { s16 x, y, w, h; } Rc_h5E04;
typedef struct { u8 p[4]; u16 h4, h6; u16 h8, hA, hC; union { u16 hE; struct { u8 bE, bF; } b; } u; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; } Ac_h5E04;
typedef struct { u16 h0, h2, h4, h6, h8, hA; Ac_h5E04 *wC; u16 h10; } Tk_h5E04;
extern void func_801C6010_h5E04(s32, Ev_h5E04 *) asm("func_801C6010");
extern void func_801C644C_h5E04() asm("func_801C644C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern u8 D_801C8D38_h5E04[] asm("D_801C8D38");
extern void LoadImage_h5E04(Rc_h5E04 *, void *) asm("LoadImage");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_801C62B8_h5E04() asm("func_801C62B8");
extern void func_8009635C_h5E04(Mo_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_801C6388_h5E04(void) asm("func_801C6388");
extern void func_801C6444_h5E04(void) asm("func_801C6444");
extern void func_801C65A0_h5E04(void) asm("func_801C65A0");
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 m, Ev_h5E04 *e) {
    s32 r;
    Rc_h5E04 c;

    switch (m) {
    case 0x101:
        func_801C6010_h5E04(0x101, e);
        break;
    case 0x102: {
        Tk_h5E04 *t = func_8003C630_h5E04(4, func_801C644C_h5E04);
        t->h0 = 0;
        t->h2 = e->h4;
        break;
    }
    case 0x103:
        c.y = 0xEF;
        c.w = 0x100;
        c.x = 0;
        c.h = 1;
        LoadImage_h5E04(&c, D_801C8D38_h5E04);
        break;
    case 0x100: {
        Ac_h5E04 *a = func_800309D0_h5E04(0);
        Tk_h5E04 *t = func_8003C630_h5E04(0x14, func_801C62B8_h5E04);
        t->h0 = 0;
        t->h2 = e->h4;
        t->wC = a;
        t->h4 = e->h8;
        t->h6 = e->hA;
        t->h8 = e->hC;
        t->hA = e->u.b.bE;
        t->h10 = e->u.b.bF;
        break;
    }
    case 0x59: {
        Ac_h5E04 *a = func_800309D0_h5E04((s16)e->hA);
        if (a != 0) {
            Mo_h5E04 *n = a->w0;
            n->h22 = e->hC;
            n->h2A = e->u.hE + 0x40;
            func_8009635C_h5E04(a->w0, (s16)e->h8, 0x20);
        }
        break;
    }
    case 0:
        func_801C6388_h5E04();
        break;
    case 1:
        func_801C6444_h5E04();
        break;
    case 2:
        func_801C65A0_h5E04();
        r = func_8002CEB4_h5E04(2, e);
        break;
    default:
        r = func_8002CEB4_h5E04(m, e);
        break;
    }
    return r;
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b17(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C604C_b17() asm("func_801C604C");
void func_801C6010(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b17(4, func_801C6610_b13_1C604C_b17) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h604C;
typedef struct { Rect_h5FDC_h604C disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h604C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h604C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h604C;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h604C;
extern s32 D_8007EE0C_h604C asm("D_8007EE0C");
extern u16 D_1F800010_h604C asm("D_1F800010");
extern u8 *D_1F800014_h604C asm("D_1F800014");
void GetDispEnv_h5FDC_h604C(DispEnv_h5FDC_h604C *) asm("GetDispEnv");
void func_80033F20_h604C(s16 *) asm("func_80033F20");
void func_80011574_h604C(void *) asm("func_80011574");
void func_80011554_h604C(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h604C(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h604C(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h604C(void *, Rect_h5FDC_h604C *, s32, s32) asm("SetDrawMove");
void func_801C604C(s16 *a0) {
    DispEnv_h5FDC_h604C env;
    Rect_h5FDC_h604C rc;
    FT4_h5FDC_h604C *p;
    F4_h5FDC_h604C *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h604C;
    GetDispEnv_h5FDC_h604C(&env);
    a0[0] -= D_1F800010_h604C;
    if (a0[0] < 0) {
        func_80033F20_h604C(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h604C *)D_1F800014_h604C;
        D_1F800014_h604C += sizeof(FT4_h5FDC_h604C);
        func_80011574_h604C(p);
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
        p->tpage = GetTPage_h5FDC_h604C(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h604C(ot, p);
        f = (F4_h5FDC_h604C *)D_1F800014_h604C;
        D_1F800014_h604C += sizeof(F4_h5FDC_h604C);
        func_80011554_h604C(f);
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
        AddPrim_h5FDC_h604C(ot, f);
        {
            Stp_h5FDC_h604C *s = (Stp_h5FDC_h604C *)D_1F800014_h604C;
            D_1F800014_h604C += sizeof(Stp_h5FDC_h604C);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h604C(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h604C;
        D_1F800014_h604C += 0x18;
        SetDrawMove_h5FDC_h604C(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h604C(ot, m);
        {
            Stp_h5FDC_h604C *s = (Stp_h5FDC_h604C *)D_1F800014_h604C;
            D_1F800014_h604C += sizeof(Stp_h5FDC_h604C);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h604C(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T62B8_h62B8;
typedef struct { s16 x0, x2, x4, x6; s16 x8, xA; T62B8_h62B8 **xC; s16 x10; } S62B8_h62B8;
extern s16 D_1F800010_h62B8 asm("D_1F800010");
extern void func_80033F20_h62B8() asm("func_80033F20");
extern void func_80096888_h62B8() asm("func_80096888");
extern void func_80094140_h62B8() asm("func_80094140");
extern void func_80094318_h62B8() asm("func_80094318");
extern void func_801C6B30_h62B8() asm("func_801C6B30");
void func_801C62B8(S62B8_h62B8 *a0) {
    T62B8_h62B8 *q = *a0->xC;
    s32 s;
    a0->x0 += D_1F800010_h62B8;
    if (a0->x2 < a0->x0) {
        func_80033F20_h62B8(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h62B8(q);
        func_80094140_h62B8(q);
        func_80094318_h62B8(q);
        func_801C6B30_h62B8(q, s + a0->x6, a0->x6, a0->x8, a0->xA, a0->x10);
    }
}

typedef struct { s16 x, y, w, h; } Rect_e3;
extern u8 D_801C8C40_e3[] asm("D_801C8C40");
extern s32 D_801C8C38_e3 asm("D_801C8C38");
extern s32 D_801C8C3C_e3 asm("D_801C8C3C");
extern u16 D_801C8D38_e3[] asm("D_801C8D38");
void func_80029C68_e3(u8 *) asm("func_80029C68");
void func_8002E5B8_e3(void) asm("func_8002E5B8");
s32 func_80041F0C_e3(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_e3(s32) asm("func_80041F6C");
u8 **func_800309D0_e3(s32) asm("func_800309D0");
void StoreImage_e3(Rect_e3 *, u16 *) asm("StoreImage");

/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void func_801C6388(void) {
    Rect_e3 rect;
    s32 res;

    func_80029C68_e3(D_801C8C40_e3);
    func_8002E5B8_e3();
    res = func_80041F0C_e3(10, 0x3065696B);
    if (res != 0) {
        D_801C8C38_e3 = func_80041F6C_e3(res);
    }
    res = func_80041F0C_e3(10, 0x3165696B);
    if (res != 0) {
        D_801C8C3C_e3 = func_80041F6C_e3(res);
    }
    *(s16 *)(*func_800309D0_e3(0) + 0x146) = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage_e3(&rect, D_801C8D38_e3);
}

void func_801C6444(void) {
}

typedef struct { s16 x, y, w, h; } Rect_d3;
extern u16 D_1F800010_d3 asm("D_1F800010");
extern u16 D_801C8D38_d3[] asm("D_801C8D38");
extern u16 D_801C8F38_d3[] asm("D_801C8F38");
void func_80033F20_d3(s16 *) asm("func_80033F20");
void LoadImage_d3(Rect_d3 *, u16 *) asm("LoadImage");

#define gte_lddp_d3(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_d3(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_d3() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_d3(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C644C(s16 *obj) {
    s32 c[3];
    Rect_d3 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_d3;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_d3(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801C8D38_d3;
    dst = D_801C8F38_d3;
    gte_lddp_d3(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_d3(c);
        gte_gpf12_d3();
        gte_stlvl_d3(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_d3(&rect, D_801C8F38_d3);
}

s32 func_80029C94_b108(s32 *) asm("func_80029C94");
extern s32 D_801C8C40_b108 asm("D_801C8C40");

void func_801C65A0(void) {
    func_80029C94_b108(&D_801C8C40_b108);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h65C4;
typedef struct { s16 vx, vy, vz; u16 semi; } SP_h65C4;
typedef struct { SV_h65C4 v[4]; u8 uv[8]; u16 tpage, clut, clut2; u8 quad; } Def_h65C4;
typedef struct { u8 pad[0x1C]; Def_h65C4 *def; u8 pad2[0x74 - 0x20]; u32 col; u8 pad3[6]; s16 zofs; } Obj_h65C4;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; } Ft3_h65C4;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft4_h65C4;
extern u8 *D_1F800014_h65C4 asm("D_1F800014");
extern u8 *D_1F80000C_h65C4 asm("D_1F80000C");
extern u8 D_8006B3EE_h65C4 asm("D_8006B3EE");
extern u32 *D_8007EE0C_h65C4 asm("D_8007EE0C");
u8 func_80037E68_h65C4(Obj_h65C4 *) asm("func_80037E68");
void func_80011574_h65C4(void *) asm("func_80011574");
void func_800114F4_h65C4(void *) asm("func_800114F4");
void func_80011474_h65C4(void *, s32) asm("func_80011474");
void func_800114A4_h65C4(void *, s32) asm("func_800114A4");
void AddPrim_h65C4(void *, void *) asm("AddPrim");
#define gte_ldv3_h65C4(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldv0_h65C4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h65C4() __asm__ volatile ("nop; nop; rtpt")
#define gte_rtps_h65C4() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy3_h65C4(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy_h65C4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h65C4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h65C4(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h65C4;
/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void func_801C65C4(Obj_h65C4 *obj) {
    s32 flag, otz;
    Def_h65C4 *def;
    u32 *ot;

    if (func_80037E68_h65C4(obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4_h65C4 *p, *q;

        p = (Ft4_h65C4 *)D_1F800014_h65C4;
        D_1F800014_h65C4 += sizeof(Ft4_h65C4);
        if (D_1F80000C_h65C4 < D_1F800014_h65C4) {
            D_1F800014_h65C4 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_80011574_h65C4(p);
        func_80011474_h65C4(p, 1);
        func_800114A4_h65C4(p, 0);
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
        gte_ldv3_h65C4(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h65C4();
        gte_stsxy3_h65C4(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h65C4(&def->v[3]);
        gte_rtps_h65C4();
        gte_stsxy_h65C4(&p->x3);
        gte_stflg_h65C4(&flag);
        if (flag < 0) {
            D_1F800014_h65C4 -= sizeof(Ft4_h65C4);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_h65C4(&otz);
        otz >>= D_8006B3EE_h65C4;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h65C4 *)p)->addr = ((Tag_h65C4 *)&D_8007EE0C_h65C4[otz])->addr;
        ((Tag_h65C4 *)&D_8007EE0C_h65C4[otz])->addr = (u32)p;
        q = (Ft4_h65C4 *)D_1F800014_h65C4;
        D_1F800014_h65C4 += sizeof(Ft4_h65C4);
        if (D_1F80000C_h65C4 < D_1F800014_h65C4) {
            D_1F800014_h65C4 = (u8 *)q;
            return;
        }
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h65C4(&D_8007EE0C_h65C4[otz], q);
    } else {
        Ft3_h65C4 *p, *q;

        p = (Ft3_h65C4 *)D_1F800014_h65C4;
        D_1F800014_h65C4 += sizeof(Ft3_h65C4);
        if (D_1F80000C_h65C4 < D_1F800014_h65C4) {
            D_1F800014_h65C4 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_800114F4_h65C4(p);
        func_80011474_h65C4(p, 1);
        func_800114A4_h65C4(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_h65C4(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h65C4();
        gte_stsxy3_h65C4(&p->x0, &p->x1, &p->x2);
        gte_stflg_h65C4(&flag);
        if (flag < 0) {
            D_1F800014_h65C4 -= sizeof(Ft3_h65C4);
            return;
        }
        gte_stszotz_h65C4(&otz);
        otz >>= D_8006B3EE_h65C4;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h65C4 *)p)->addr = ((Tag_h65C4 *)&D_8007EE0C_h65C4[otz])->addr;
        ((Tag_h65C4 *)&D_8007EE0C_h65C4[otz])->addr = (u32)p;
        q = (Ft3_h65C4 *)D_1F800014_h65C4;
        D_1F800014_h65C4 += sizeof(Ft3_h65C4);
        if (D_1F80000C_h65C4 < D_1F800014_h65C4) {
            D_1F800014_h65C4 = (u8 *)q;
            return;
        }
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h65C4(&D_8007EE0C_h65C4[otz], q);
    }
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C6B30);
