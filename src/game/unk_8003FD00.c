#include "common.h"

INCLUDE_ASM("asm/nonmatchings/game/unk_8003FD00", func_8003FD00);

typedef struct { s16 x, y, w, h; } Rc_h04F4;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_h04F4;
typedef struct { u8 p[0x14]; F4_h04F4 *w14; } Sc_h04F4;
extern u8 *D_1F800014_h04F4 asm("D_1F800014");
extern void func_80011574_h04F4(void *) asm("func_80011574");
extern void func_800114A4_h04F4(void *, s32) asm("func_800114A4");
extern u16 GetTPage_h04F4(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_h04F4(void *, void *) asm("AddPrim");
extern s16 D_80086FC8_h04F4 asm("D_80086FC8");
extern s32 func_80025114_h04F4(s32) asm("func_80025114");
extern s32 func_80025044_h04F4(s32) asm("func_80025044");
void func_800404F4(u8 *ot) {
    Rc_h04F4 r;
    s32 pad[8];
    s32 n, w, h, m;
    s32 i, j;
    s32 a, b;

    r.x = 0;
    r.y = 0x100;
    r.w = 0x140;
    r.h = 0xE0;
    w = 0x140;
    h = 0xE0;
    m = 7;
    n = 0x40;
    D_80086FC8_h04F4 += 6;
    a = (func_80025114_h04F4(D_80086FC8_h04F4) + 0x1000) >> 7;
    b = (func_80025044_h04F4(D_80086FC8_h04F4) + 0x1000) >> 7;
    for (i = 0; i < w / n; i++) {
        for (j = 0; j < h / m; j++) {
            s32 x, y;
            F4_h04F4 *p = (F4_h04F4 *)D_1F800014_h04F4;
            D_1F800014_h04F4 = (u8 *)(p + 1);
            x = i * n;
            y = j * m;
            func_80011574_h04F4(p);
            func_800114A4_h04F4(p, 0);
            p->r0 = a - 0x80;
            p->g0 = 0x80;
            p->b0 = b - 0x80;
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
            p->tpage = GetTPage_h04F4(2, 0, r.x + x, r.y);
            AddPrim_h04F4(ot + 8, p);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/unk_8003FD00", func_80040780);
