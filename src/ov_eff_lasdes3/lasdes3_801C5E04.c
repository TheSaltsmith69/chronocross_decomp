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

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6BBC);
