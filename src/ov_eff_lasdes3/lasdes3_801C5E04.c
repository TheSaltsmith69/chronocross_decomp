#include "common.h"

typedef struct { u8 p[4]; u16 h4; u8 p1[2]; s16 h8, hA, hC; u8 bE, bF; s16 h10, h12; } Ms_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; } Mo_h5E04;
typedef struct { Mo_h5E04 *w0; } Ob_h5E04;
typedef struct { s16 x, y, w, h; } Rc_h5E04;
typedef struct { s16 h0, h2, h4, h6, h8, hA; Ob_h5E04 *wC; s16 h10, h12, h14; } Tk_h5E04;
extern s32 D_801C8DF0_h5E04 asm("D_801C8DF0");
extern s32 D_801C8F3C_h5E04[] asm("D_801C8F3C");
extern Ob_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern void func_800962E0_h5E04(Mo_h5E04 *, s32, s32) asm("func_800962E0");
extern void func_800962C4_h5E04(Mo_h5E04 *, s32, s32) asm("func_800962C4");
extern void func_801C6084_h5E04(s32, Ms_h5E04 *) asm("func_801C6084");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C64D8_h5E04(void) asm("func_801C64D8");
extern void func_801C632C_h5E04(void) asm("func_801C632C");
extern void LoadImage_h5E04(Rc_h5E04 *, s32 *) asm("LoadImage");
extern void func_8009635C_h5E04(Mo_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_801C6414_h5E04(void) asm("func_801C6414");
extern void func_801C64D0_h5E04(void) asm("func_801C64D0");
extern void func_801C662C_h5E04(void) asm("func_801C662C");
extern s32 func_8002CEB4_h5E04(s32, Ms_h5E04 *) asm("func_8002CEB4");
s32 func_801C5E04(s32 msg, Ms_h5E04 *a) {
    s32 res;
    Rc_h5E04 r;
    Ob_h5E04 *o, *o2;
    Mo_h5E04 *q;
    Tk_h5E04 *t, *t2;

    switch (msg) {
    case 0x106:
        D_801C8DF0_h5E04 = a->h8;
        break;
    case 0x105:
        func_800962E0_h5E04(func_800309D0_h5E04(0)->w0, a->h8, 1);
        break;
    case 0x104:
        func_800962C4_h5E04(func_800309D0_h5E04(0)->w0, a->h8, 1);
        break;
    case 0x101:
        func_801C6084_h5E04(0x101, a);
        break;
    case 0x102:
        t = func_8003C630_h5E04(4, func_801C64D8_h5E04);
        t->h0 = 0;
        t->h2 = a->h4;
        break;
    case 0x103:
        r.x = 0;
        r.y = 0xEF;
        r.w = 0x100;
        r.h = 1;
        LoadImage_h5E04(&r, D_801C8F3C_h5E04);
        break;
    case 0x100:
        o = func_800309D0_h5E04(0);
        t2 = func_8003C630_h5E04(0x18, func_801C632C_h5E04);
        t2->h0 = 0;
        t2->h2 = a->h4;
        t2->wC = o;
        t2->h4 = a->h8;
        t2->h6 = a->hA;
        t2->h8 = a->hC;
        t2->hA = a->bE;
        t2->h10 = a->bF;
        t2->h12 = a->h10;
        t2->h14 = a->h12;
        break;
    case 0x59:
        o2 = func_800309D0_h5E04(a->hA);
        if (o2 != 0) {
            q = o2->w0;
            q->h22 = a->hC;
            q->h2A = *(s16 *)&a->bE + 0x40;
            func_8009635C_h5E04(o2->w0, a->h8, 0x20);
        }
        break;
    case 0:
        func_801C6414_h5E04();
        break;
    case 1:
        func_801C64D0_h5E04();
        break;
    case 2:
        func_801C662C_h5E04();
        res = func_8002CEB4_h5E04(2, a);
        break;
    default:
        res = func_8002CEB4_h5E04(msg, a);
        break;
    }
    return res;
}

u16 *func_8003C630_b10(s32, s32 *) asm("func_8003C630");
void func_801C60C0_b10() asm("func_801C60C0");
void func_801C6084(s32 arg0, u8 *arg1)
{
  *func_8003C630_b10(4, func_801C60C0_b10) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h60C0;
typedef struct { Rect_h5FDC_h60C0 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h60C0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h60C0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h60C0;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h60C0;
extern s32 D_8007EE0C_h60C0 asm("D_8007EE0C");
extern u16 D_1F800010_h60C0 asm("D_1F800010");
extern u8 *D_1F800014_h60C0 asm("D_1F800014");
void GetDispEnv_h5FDC_h60C0(DispEnv_h5FDC_h60C0 *) asm("GetDispEnv");
void func_80033F20_h60C0(s16 *) asm("func_80033F20");
void func_80011574_h60C0(void *) asm("func_80011574");
void func_80011554_h60C0(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h60C0(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h60C0(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h60C0(void *, Rect_h5FDC_h60C0 *, s32, s32) asm("SetDrawMove");
void func_801C60C0(s16 *a0) {
    DispEnv_h5FDC_h60C0 env;
    Rect_h5FDC_h60C0 rc;
    FT4_h5FDC_h60C0 *p;
    F4_h5FDC_h60C0 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h60C0;
    GetDispEnv_h5FDC_h60C0(&env);
    a0[0] -= D_1F800010_h60C0;
    if (a0[0] < 0) {
        func_80033F20_h60C0(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h60C0 *)D_1F800014_h60C0;
        D_1F800014_h60C0 += sizeof(FT4_h5FDC_h60C0);
        func_80011574_h60C0(p);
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
        p->tpage = GetTPage_h5FDC_h60C0(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h60C0(ot, p);
        f = (F4_h5FDC_h60C0 *)D_1F800014_h60C0;
        D_1F800014_h60C0 += sizeof(F4_h5FDC_h60C0);
        func_80011554_h60C0(f);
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
        AddPrim_h5FDC_h60C0(ot, f);
        {
            Stp_h5FDC_h60C0 *s = (Stp_h5FDC_h60C0 *)D_1F800014_h60C0;
            D_1F800014_h60C0 += sizeof(Stp_h5FDC_h60C0);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h60C0(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h60C0;
        D_1F800014_h60C0 += 0x18;
        SetDrawMove_h5FDC_h60C0(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h60C0(ot, m);
        {
            Stp_h5FDC_h60C0 *s = (Stp_h5FDC_h60C0 *)D_1F800014_h60C0;
            D_1F800014_h60C0 += sizeof(Stp_h5FDC_h60C0);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h60C0(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T632C_h632C;
typedef struct { s16 x0, x2, x4, x6; s16 x8, xA; T632C_h632C **xC; s16 x10, x12, x14; } S632C_h632C;
extern s16 D_1F800010_h632C asm("D_1F800010");
extern void func_80033F20_h632C() asm("func_80033F20");
extern void func_80096888_h632C() asm("func_80096888");
extern void func_80094140_h632C() asm("func_80094140");
extern void func_80094318_h632C() asm("func_80094318");
extern void func_801C6BBC_h632C() asm("func_801C6BBC");
void func_801C632C(S632C_h632C *a0) {
    T632C_h632C *q = *a0->xC;
    s32 s;
    a0->x0 += D_1F800010_h632C;
    if (a0->x2 < a0->x0) {
        func_80033F20_h632C(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h632C(q);
        func_80094140_h632C(q);
        func_80094318_h632C(q);
        func_801C6BBC_h632C(q, s + a0->x6, a0->x6, a0->x8, a0->xA, a0->x10, a0->x12, a0->x14);
    }
}

/* near-twin of func_801C6388 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_e3;
extern u8 D_801C8C40_e3_1C8DFC_b709[] asm("D_801C8DFC");
extern s32 D_801C8C38_e3_1C8DF4_b709 asm("D_801C8DF4");
extern s32 D_801C8C3C_e3_1C8DF8_b709 asm("D_801C8DF8");
extern u16 D_801C8D38_e3_1C8F3C_b709[] asm("D_801C8F3C");
void func_80029C68_e3_b709(u8 *) asm("func_80029C68");
void func_8002E5B8_e3_b709(void) asm("func_8002E5B8");
s32 func_80041F0C_e3_b709(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_e3_b709(s32) asm("func_80041F6C");
u8 **func_800309D0_e3_b709(s32) asm("func_800309D0");
void StoreImage_e3_b709(Rect_e3 *, u16 *) asm("StoreImage");
/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void func_801C6414(void) {
    Rect_e3 rect;
    s32 res;

    func_80029C68_e3_b709(D_801C8C40_e3_1C8DFC_b709);
    func_8002E5B8_e3_b709();
    res = func_80041F0C_e3_b709(10, 0x3065696B);
    if (res != 0) {
        D_801C8C38_e3_1C8DF4_b709 = func_80041F6C_e3_b709(res);
    }
    res = func_80041F0C_e3_b709(10, 0x3165696B);
    if (res != 0) {
        D_801C8C3C_e3_1C8DF8_b709 = func_80041F6C_e3_b709(res);
    }
    *(s16 *)(*func_800309D0_e3_b709(0) + 0x146) = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage_e3_b709(&rect, D_801C8D38_e3_1C8F3C_b709);
}

void func_801C64D0(void) {
}

typedef struct { s16 x, y, w, h; } Rect_h64D8;
extern u16 D_1F800010_h64D8 asm("D_1F800010");
extern u16 D_801C8F3C_h64D8[] asm("D_801C8F3C");
extern u16 D_801C913C_h64D8[] asm("D_801C913C");
void func_80033F20_h64D8(s16 *) asm("func_80033F20");
void LoadImage_h64D8(Rect_h64D8 *, u16 *) asm("LoadImage");
#define gte_lddp_h64D8(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_h64D8(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_h64D8() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_h64D8(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")
/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C64D8(s16 *obj) {
    s32 c[3];
    Rect_h64D8 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_h64D8;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_h64D8(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801C8F3C_h64D8;
    dst = D_801C913C_h64D8;
    gte_lddp_h64D8(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_h64D8(c);
        gte_gpf12_h64D8();
        gte_stlvl_h64D8(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_h64D8(&rect, D_801C913C_h64D8);
}

s32 func_80029C94_b166(s32 *) asm("func_80029C94");
extern s32 D_801C8DFC_b166 asm("D_801C8DFC");

void func_801C662C(void) {
    func_80029C94_b166(&D_801C8DFC_b166);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h65C4_h6650;
typedef struct { SV_h65C4_h6650 v[4]; u8 uv[8]; u16 tpage, clut, clut2; u8 quad; } Def_h65C4_h6650;
typedef struct { u8 pad[0x1C]; Def_h65C4_h6650 *def; u8 pad2[0x74 - 0x20]; u32 col; u8 pad3[6]; s16 zofs; } Obj_h65C4_h6650;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; } Ft3_h65C4_h6650;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft4_h65C4_h6650;
extern u8 *D_1F800014_h6650 asm("D_1F800014");
extern u8 *D_1F80000C_h6650 asm("D_1F80000C");
extern u8 D_8006B3EE_h6650 asm("D_8006B3EE");
extern u32 *D_8007EE0C_h6650 asm("D_8007EE0C");
u8 func_80037E68_h6650(Obj_h65C4_h6650 *) asm("func_80037E68");
void func_80011574_h6650(void *) asm("func_80011574");
void func_800114F4_h6650(void *) asm("func_800114F4");
void func_80011474_h6650(void *, s32) asm("func_80011474");
void func_800114A4_h6650(void *, s32) asm("func_800114A4");
void AddPrim_h65C4_h6650(void *, void *) asm("AddPrim");
#define gte_ldv3_h65C4_h6650(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldv0_h65C4_h6650(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h65C4_h6650() __asm__ volatile ("nop; nop; rtpt")
#define gte_rtps_h65C4_h6650() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy3_h65C4_h6650(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy_h65C4_h6650(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h65C4_h6650(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h65C4_h6650(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h65C4_h6650;
/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void func_801C6650(Obj_h65C4_h6650 *obj) {
    s32 flag, otz;
    Def_h65C4_h6650 *def;
    u32 *ot;

    if (func_80037E68_h6650(obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4_h65C4_h6650 *p, *q;

        p = (Ft4_h65C4_h6650 *)D_1F800014_h6650;
        D_1F800014_h6650 += sizeof(Ft4_h65C4_h6650);
        if (D_1F80000C_h6650 < D_1F800014_h6650) {
            D_1F800014_h6650 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_80011574_h6650(p);
        func_80011474_h6650(p, 1);
        func_800114A4_h6650(p, 0);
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
        gte_ldv3_h65C4_h6650(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h65C4_h6650();
        gte_stsxy3_h65C4_h6650(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h65C4_h6650(&def->v[3]);
        gte_rtps_h65C4_h6650();
        gte_stsxy_h65C4_h6650(&p->x3);
        gte_stflg_h65C4_h6650(&flag);
        if (flag < 0) {
            D_1F800014_h6650 -= sizeof(Ft4_h65C4_h6650);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_h65C4_h6650(&otz);
        otz >>= D_8006B3EE_h6650;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h65C4_h6650 *)p)->addr = ((Tag_h65C4_h6650 *)&D_8007EE0C_h6650[otz])->addr;
        ((Tag_h65C4_h6650 *)&D_8007EE0C_h6650[otz])->addr = (u32)p;
        q = (Ft4_h65C4_h6650 *)D_1F800014_h6650;
        D_1F800014_h6650 += sizeof(Ft4_h65C4_h6650);
        if (D_1F80000C_h6650 < D_1F800014_h6650) {
            D_1F800014_h6650 = (u8 *)q;
            return;
        }
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h65C4_h6650(&D_8007EE0C_h6650[otz], q);
    } else {
        Ft3_h65C4_h6650 *p, *q;

        p = (Ft3_h65C4_h6650 *)D_1F800014_h6650;
        D_1F800014_h6650 += sizeof(Ft3_h65C4_h6650);
        if (D_1F80000C_h6650 < D_1F800014_h6650) {
            D_1F800014_h6650 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_800114F4_h6650(p);
        func_80011474_h6650(p, 1);
        func_800114A4_h6650(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_h65C4_h6650(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h65C4_h6650();
        gte_stsxy3_h65C4_h6650(&p->x0, &p->x1, &p->x2);
        gte_stflg_h65C4_h6650(&flag);
        if (flag < 0) {
            D_1F800014_h6650 -= sizeof(Ft3_h65C4_h6650);
            return;
        }
        gte_stszotz_h65C4_h6650(&otz);
        otz >>= D_8006B3EE_h6650;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h65C4_h6650 *)p)->addr = ((Tag_h65C4_h6650 *)&D_8007EE0C_h6650[otz])->addr;
        ((Tag_h65C4_h6650 *)&D_8007EE0C_h6650[otz])->addr = (u32)p;
        q = (Ft3_h65C4_h6650 *)D_1F800014_h6650;
        D_1F800014_h6650 += sizeof(Ft3_h65C4_h6650);
        if (D_1F80000C_h6650 < D_1F800014_h6650) {
            D_1F800014_h6650 = (u8 *)q;
            return;
        }
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h65C4_h6650(&D_8007EE0C_h6650[otz], q);
    }
}

#define gte_ldv3_h6BBC(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h6BBC() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6BBC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_nclip_h6BBC() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h6BBC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy3_h6BBC(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h6BBC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h6BBC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h6BBC() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h6BBC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_avsz4_h6BBC() __asm__ volatile ("nop; nop; avsz4")
typedef struct { s16 vx, vy, vz, pad; } Sv_h6BBC;
typedef struct { s32 vx, vy, vz, pad; } Vc_h6BBC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h6BBC;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 x1, y1; s16 x2, y2; s16 x3, y3; } F4_h6BBC;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } Gt_h6BBC;
typedef struct { u8 u0, v0, u1, v1, u2, v2; s16 i2, i0, i1; } T3_h6BBC;
typedef struct { u32 c; s16 i0, i1, i2, i3; } T4_h6BBC;
typedef struct { u8 u0, v0, u1, v1, u2, v2, u3, v3; s16 i0, i1, i2, i3; } T5_h6BBC;
typedef struct { u8 p[4]; s32 *w4; } Md_h6BBC;
typedef struct { Md_h6BBC *w0; u8 p[0x30]; struct { u8 p[3], b3; } r34[16]; u16 h74, h76, h78, h7A, h7C, h7E; u8 p80[4]; s32 x84, x88, x8C; u8 p90[0x14]; s16 hA4[4]; u8 pAC[0x116]; s16 h1C2; } Ob_h6BBC;
typedef struct { Sv_h6BBC v[4]; u8 u0, v0, u1, v1, u2, v2, u3, v3; u16 tpage, clut, clut2; u8 quad, used; } Sh_h6BBC;
extern u8 D_801C8EBC_h6BBC[] asm("D_801C8EBC");
extern u8 *D_1F80000C_h6BBC asm("D_1F80000C");
extern s32 D_801C8DF0_h6BBC asm("D_801C8DF0");
extern u8 D_1F800000_h6BBC asm("D_1F800000");
extern s32 D_800A125C_h6BBC asm("D_800A125C");
extern Sv_h6BBC *D_800A123C_h6BBC asm("D_800A123C");
extern s32 D_800A1204_h6BBC asm("D_800A1204");
extern u32 *D_8007EE0C_h6BBC asm("D_8007EE0C");
extern Mt_h6BBC *D_8007ED6C_h6BBC asm("D_8007ED6C");
extern u8 *D_1F800014_h6BBC asm("D_1F800014");
extern Sh_h6BBC *func_8003D8F4_h6BBC(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h6BBC(Sh_h6BBC *) asm("func_8003D504");
extern void func_80098BFC_h6BBC(Ob_h6BBC *, Sv_h6BBC **) asm("func_80098BFC");
extern void func_80031AC0_h6BBC(Mt_h6BBC *, s32, s32) asm("func_80031AC0");
extern void SetRotMatrix_h6BBC(Mt_h6BBC *) asm("SetRotMatrix");
extern void SetTransMatrix_h6BBC(Mt_h6BBC *) asm("SetTransMatrix");
extern void func_8009583C_h6BBC(Ob_h6BBC *, s32, u32 **) asm("func_8009583C");
extern void func_80011534_h6BBC(void *) asm("func_80011534");
extern void func_800114D4_h6BBC(void *) asm("func_800114D4");
extern void func_80011554_h6BBC(void *) asm("func_80011554");
extern void func_800115B4_h6BBC(void *) asm("func_800115B4");
extern void func_80011474_h6BBC(void *, s32) asm("func_80011474");
extern void func_800114A4_h6BBC(void *, s32) asm("func_800114A4");
extern void Square0_h6BBC(Vc_h6BBC *, Vc_h6BBC *) asm("Square0");
extern s32 SquareRoot0_h6BBC(s32) asm("SquareRoot0");
extern void AddPrim_h6BBC(void *, void *) asm("AddPrim");
extern s32 rand_h6BBC(void) asm("rand");
typedef struct { s32 x, y, z, wC, w10, w14, w18; Sh_h6BBC *w1C; } Lo_h6BBC;
extern s32 func_80026404_h6BBC(Mt_h6BBC *, Vc_h6BBC *) asm("func_80026404");
extern s32 RotMatrix_h6BBC(void *, Mt_h6BBC *) asm("RotMatrix");
extern s32 CompMatrix_h6BBC(Mt_h6BBC *, Mt_h6BBC *, Mt_h6BBC *) asm("CompMatrix");
extern s16 D_1F800010_h6BBC asm("D_1F800010");
extern Lo_h6BBC *func_8003B2B0_h6BBC(s32) asm("func_8003B2B0");
extern Lo_h6BBC *func_80034024_h6BBC(s32) asm("func_80034024");
typedef struct { u32 w[10]; } G3_h6BBC;
typedef struct { u32 w[13]; } G4_h6BBC;
extern void func_801C6650_h6BBC(void) asm("func_801C6650");
extern void D_80043B30_h6BBC(void) asm("D_80043B30");
extern u32 *D_1F800008_h6BBC asm("D_1F800008");
extern Lo_h6BBC *func_80033D80_h6BBC(s32, void (*)(void)) asm("func_80033D80");
extern void func_80033F20_h6BBC(void *) asm("func_80033F20");
extern void *memcpy_h6BBC(void *, void *, u32) asm("memcpy");
extern void func_8003B12C_h6BBC(Lo_h6BBC *, void (*)(void)) asm("func_8003B12C");
extern void func_800324F0_h6BBC(Ob_h6BBC *, s32, Sv_h6BBC *, Mt_h6BBC *) asm("func_800324F0");
extern s32 D_801C8DF4_h6BBC asm("D_801C8DF4");
extern s32 D_801C8DF8_h6BBC asm("D_801C8DF8");
/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void func_801C6BBC(Ob_h6BBC *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx) {
    Sv_h6BBC buf[32];
    Mt_h6BBC m; /* not used in this version */
    Vc_h6BBC d, c, org, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    Sh_h6BBC *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    u8 semi;
    s32 n, r, k;
    Sv_h6BBC *v0, *v1, *v2, *v3;
    Gt_h6BBC *pk, *pk2;
    s32 l;
    Lo_h6BBC *e;
    Sh_h6BBC *s, *h;
    F4_h6BBC *pf;
    T3_h6BBC *q3;
    T4_h6BBC *q4;
    T5_h6BBC *q5;

    pts = func_8003D8F4_h6BBC(D_800A125C_h6BBC * 16, 1, 1);
    o->h7E |= 1;
    func_80098BFC_h6BBC(o, &D_800A123C_h6BBC);
    d.vx = o->x84 >> 12;
    d.vy = o->x88 >> 12;
    d.vz = o->x8C >> 12;
    c.vx = d.vx;
    c.vy = d.vy;
    c.vz = d.vz;
    org.vx = d.vx;
    org.vy = d.vy;
    org.vz = d.vz;
    c.vy += yofs;
    c.vx += dx;
    c.vz += dz;
    SetRotMatrix_h6BBC(D_8007ED6C_h6BBC);
    SetTransMatrix_h6BBC(D_8007ED6C_h6BBC);
    cnt = 0;
    num = *o->w0->w4;
    i = 0;
    if (num > 0) {
        do {
            semi = o->r34[i].b3 & 2;
            tp = o->h74;
            tp |= (o->r34[i].b3 & 0xC) << 3;
            cl = o->h76;
            func_8009583C_h6BBC(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3_h6BBC *)*p++;
                    while (n-- > 0) {
                        pk = (void *)D_1F800014_h6BBC;
                        D_1F800014_h6BBC += 0x28;
                        if (D_1F80000C_h6BBC < D_1F800014_h6BBC) {
                            D_1F800014_h6BBC = (void *)pk;
                            pk = (void *)&D_801C8EBC_h6BBC;
                        }
                        func_80011534_h6BBC(pk);
                        if (q3->i0 >= 0) {
                            v0 = &D_800A123C_h6BBC[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &D_800A123C_h6BBC[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &D_800A123C_h6BBC[q3->i2 / 8];
                        } else {
                            v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h6BBC(v0, v1, v2);
                        gte_rtpt_h6BBC();
                        gte_stflg_h6BBC(&flg);
                        gte_nclip_h6BBC();
                        gte_stopz_h6BBC(&opz);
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
                            gte_stsxy3_h6BBC(&pk->x0, &pk->x1, &pk->x2);
                            gte_stszotz_h6BBC(&otz);
                            otz >>= D_800A1204_h6BBC;
                            d.vx = v0->vx - c.vx;
                            d.vy = v0->vy - c.vy;
                            d.vz = v0->vz - c.vz;
                            Square0_h6BBC(&d, &d);
                            k = SquareRoot0_h6BBC(d.vx + d.vy + d.vz) - near;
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
                            Square0_h6BBC(&d, &d);
                            k = SquareRoot0_h6BBC(d.vx + d.vy + d.vz) - near;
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
                            Square0_h6BBC(&d, &d);
                            k = SquareRoot0_h6BBC(d.vx + d.vy + d.vz) - near;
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
                                    if (semi != 0) {
                                        func_80011474_h6BBC(pk, 1);
                                    }
                                    if (pk != (void *)&D_801C8EBC_h6BBC) {
                                        AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pk);
                                    }
                                } else {
                                    func_80011474_h6BBC(pk, 1);
                                    pk2 = (void *)D_1F800014_h6BBC;
                                    D_1F800014_h6BBC += 0x34;
                                    if (D_1F80000C_h6BBC < D_1F800014_h6BBC) {
                                        D_1F800014_h6BBC = (void *)pk2;
                                        pk2 = (void *)&D_801C8EBC_h6BBC;
                                    }
                                    *(G3_h6BBC *)pk2 = *(G3_h6BBC *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->h7A;
                                    if (pk != (void *)&D_801C8EBC_h6BBC) {
                                        AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pk);
                                    }
                                    if (pk2 != (void *)&D_801C8EBC_h6BBC) {
                                        AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pk2);
                                    }
                                    if (pk->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Sh_h6BBC *h = &pts[cnt++];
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
                    q4 = (T4_h6BBC *)*p++;
                    while (n-- > 0) {
                        pf = (void *)D_1F800014_h6BBC;
                        D_1F800014_h6BBC += 0x14;
                        if (D_1F80000C_h6BBC < D_1F800014_h6BBC) {
                            D_1F800014_h6BBC = (void *)pf;
                            pf = (void *)&D_801C8EBC_h6BBC;
                        }
                        func_800114D4_h6BBC(pf);
                        func_80011474_h6BBC(pf, 0);
                        func_800114A4_h6BBC(pf, 1);
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h6BBC[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h6BBC[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h6BBC[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_h6BBC(v0, v1, v2);
                        gte_rtpt_h6BBC();
                        gte_stflg_h6BBC(&flg);
                        gte_nclip_h6BBC();
                        gte_stopz_h6BBC(&opz);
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
                            gte_stsxy3_h6BBC(&pf->x0, &pf->x1, &pf->x2);
                            gte_stszotz_h6BBC(&otz);
                            otz >>= D_800A1204_h6BBC;
                            if (pf != (void *)&D_801C8EBC_h6BBC) {
                                AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pf);
                            }
                        }
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    p++;
                    q4 = (T4_h6BBC *)*p++;
                    while (n-- > 0) {
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C_h6BBC[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C_h6BBC[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C_h6BBC[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &D_800A123C_h6BBC[q4->i3 / 8];
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pf = (void *)D_1F800014_h6BBC;
                        D_1F800014_h6BBC += 0x18;
                        if (D_1F80000C_h6BBC < D_1F800014_h6BBC) {
                            D_1F800014_h6BBC = (void *)pf;
                            pf = (void *)&D_801C8EBC_h6BBC;
                        }
                        func_80011554_h6BBC(pf);
                        func_80011474_h6BBC(pf, 0);
                        func_800114A4_h6BBC(pf, 1);
                        gte_ldv3_h6BBC(v0, v1, v2);
                        gte_rtpt_h6BBC();
                        gte_stflg_h6BBC(&flg);
                        gte_nclip_h6BBC();
                        gte_stopz_h6BBC(&opz);
                        gte_stsxy3_h6BBC(&pf->x0, &pf->x1, &pf->x2);
                        gte_ldv0_h6BBC(v3);
                        gte_rtps_h6BBC();
                        gte_nclip_h6BBC();
                        gte_stopz_h6BBC(&opz2);
                        gte_stsxy_h6BBC(&pf->x3);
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
                            gte_avsz4_h6BBC();
                            gte_stszotz_h6BBC(&otz);
                            otz >>= D_800A1204_h6BBC;
                            if (pf != (void *)&D_801C8EBC_h6BBC) {
                                AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pf);
                            }
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    p++;
                    q5 = (T5_h6BBC *)*p++;
                    while (n-- > 0) {
                        if (q5->i0 >= 0) {
                            v0 = &D_800A123C_h6BBC[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &D_800A123C_h6BBC[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &D_800A123C_h6BBC[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &D_800A123C_h6BBC[q5->i3 / 8];
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pk = (void *)D_1F800014_h6BBC;
                        D_1F800014_h6BBC += 0x34;
                        if (D_1F80000C_h6BBC < D_1F800014_h6BBC) {
                            D_1F800014_h6BBC = (void *)pk;
                            pk = (void *)&D_801C8EBC_h6BBC;
                        }
                        func_800115B4_h6BBC(pk);
                        gte_ldv3_h6BBC(v0, v1, v2);
                        gte_rtpt_h6BBC();
                        gte_stflg_h6BBC(&flg);
                        gte_nclip_h6BBC();
                        gte_stopz_h6BBC(&opz);
                        gte_stsxy3_h6BBC(&pk->x0, &pk->x1, &pk->x2);
                        gte_ldv0_h6BBC(v3);
                        gte_rtps_h6BBC();
                        gte_nclip_h6BBC();
                        gte_stopz_h6BBC(&opz2);
                        gte_stsxy_h6BBC(&pk->x3);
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
                            gte_avsz4_h6BBC();
                            gte_stszotz_h6BBC(&otz);
                            otz >>= D_800A1204_h6BBC;
                            d2.vx = v0->vx - c.vx;
                            d2.vy = v0->vy - c.vy;
                            d2.vz = v0->vz - c.vz;
                            Square0_h6BBC(&d2, &d2);
                            k = SquareRoot0_h6BBC(d2.vx + d2.vy + d2.vz) - near;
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
                            Square0_h6BBC(&d2, &d2);
                            k = SquareRoot0_h6BBC(d2.vx + d2.vy + d2.vz) - near;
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
                            Square0_h6BBC(&d2, &d2);
                            k = SquareRoot0_h6BBC(d2.vx + d2.vy + d2.vz) - near;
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
                            Square0_h6BBC(&d2, &d2);
                            k = SquareRoot0_h6BBC(d2.vx + d2.vy + d2.vz) - near;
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
                                    if (semi != 0) {
                                        func_80011474_h6BBC(pk, 1);
                                    }
                                    if (pk != (void *)&D_801C8EBC_h6BBC) {
                                        AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pk);
                                    }
                                } else {
                                    func_80011474_h6BBC(pk, 1);
                                    pk2 = (void *)D_1F800014_h6BBC;
                                    D_1F800014_h6BBC += 0x34;
                                    if (D_1F80000C_h6BBC < D_1F800014_h6BBC) {
                                        D_1F800014_h6BBC = (void *)pk2;
                                        pk2 = (void *)&D_801C8EBC_h6BBC;
                                    }
                                    *(G4_h6BBC *)pk2 = *(G4_h6BBC *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->h7A;
                                    if (pk != (void *)&D_801C8EBC_h6BBC) {
                                        AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pk);
                                    }
                                    if (pk2 != (void *)&D_801C8EBC_h6BBC) {
                                        AddPrim_h6BBC(&D_8007EE0C_h6BBC[otz], pk2);
                                    }
                                    if (pk->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Sh_h6BBC *h = &pts[cnt++];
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
    if (D_1F800010_h6BBC != 0 && D_801C8DF4_h6BBC != 0) {
        for (l = 0; l != rate * D_1F800010_h6BBC; l++) {
            s32 n;
            n = rand_h6BBC() % cnt;
            if (cnt != 0) {
                s = &pts[n];
                if (s->used == 0) {
                    e = func_80034024_h6BBC(D_801C8DF4_h6BBC);
                    if (e != 0) {
                        s32 size;
                        Lo_h6BBC *e2;
                        size = ((u16 *)e)[-6] * 4 + (s32)D_1F800008_h6BBC - (s32)e;
                        e2 = func_80033D80_h6BBC(size + sizeof(Sh_h6BBC), D_80043B30_h6BBC);
                        if (e2 == 0) {
                            func_80033F20_h6BBC(e);
                            break;
                        }
                        memcpy_h6BBC(e2, e, size);
                        func_80033F20_h6BBC(e);
                        e = e2;
                        e->w1C = (Sh_h6BBC *)((u8 *)e + size);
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
                        e->w10 = (org.vx - d2.vx) << (16 - D_1F800000_h6BBC);
                        e->w18 = (org.vz - d2.vz) << (16 - D_1F800000_h6BBC);
                        e->w10 /= D_801C8DF0_h6BBC;
                        e->w18 /= D_801C8DF0_h6BBC;
                        func_8003B12C_h6BBC(e, func_801C6650_h6BBC);
                        if (D_801C8DF8_h6BBC != 0 && rand_h6BBC() % (odds + 1) == 0) {
                            e = func_80034024_h6BBC(D_801C8DF8_h6BBC);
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
    func_8003D504_h6BBC(pts);
}
