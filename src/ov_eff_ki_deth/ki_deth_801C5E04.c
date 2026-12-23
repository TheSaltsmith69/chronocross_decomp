#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b709(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C622C_b709(void) asm("func_801C622C");
void func_801CAEC8_b0_b0_1C5EF8_b709(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C6038_b709(s32) asm("func_801C6038");
void func_801CB0C0_b0_b0_1C60F0_b709(s32) asm("func_801C60F0");
void func_801CB134_b0_b0_1C633C_b709(void) asm("func_801C633C");
void func_801CB4CC_b0_b0_1C6640_b709(void) asm("func_801C6640");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C622C_b709();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b709(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C6038_b709(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C60F0_b709(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C633C_b709();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6640_b709();
        ret = func_8002CEB4_b0_b0_b709(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b709(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 x, y, w, h; } Rect_j3;
extern s32 D_801C7BF8_j3 asm("D_801C7BF8");
extern s32 D_801C7BFC_j3 asm("D_801C7BFC");
extern s32 D_801C7C00_j3 asm("D_801C7C00");
extern u8 **D_801C7C14_j3 asm("D_801C7C14");
extern s32 D_801C7E20_j3[2] asm("D_801C7E20");
extern s32 D_801C7E28_j3[2] asm("D_801C7E28");
extern s32 D_801C7E70_j3 asm("D_801C7E70");
extern s32 D_801C7E74_j3 asm("D_801C7E74");
u8 **func_8003099C_j3(s32) asm("func_8003099C");
void func_8009635C_j3(u8 *, s32, s32) asm("func_8009635C");
void func_800961A4_j3(u8 *, s32) asm("func_800961A4");
s32 func_8003D8F4_j3(s32, s32, s32) asm("func_8003D8F4");
void StoreImage_j3(Rect_j3 *, s32) asm("StoreImage");
void DrawSync_j3(s32) asm("DrawSync");

/* Effect setup: grabs the target actor, then saves its two palette rows from VRAM. */
void func_801C5EF8(u8 *arg0) {
    Rect_j3 rect;
    u8 **h;
    u8 *obj;
    u16 clut;
    s32 i;
    s32 t;

    t = *(s16 *)(arg0 + 4);
    D_801C7BF8_j3 = 0x180;
    D_801C7BFC_j3 = 0;
    D_801C7C00_j3 = t;
    h = func_8003099C_j3(0);
    obj = *h;
    D_801C7C14_j3 = h;
    *(s16 *)(obj + 0x22) = 0;
    func_8009635C_j3(obj, 0x80, 0x1E);
    func_800961A4_j3(obj, 1);
    clut = *(u16 *)(obj + 0x76);
    rect.w = 0x100;
    D_801C7E70_j3 = (clut & 0x3F) << 4;
    D_801C7E74_j3 = clut >> 6;
    rect.x = D_801C7E70_j3;
    rect.y = D_801C7E74_j3;
    rect.h = 1;
    for (i = 0; i < 2; i++) {
        D_801C7E20_j3[i] = func_8003D8F4_j3(0x200, 0, 6);
        D_801C7E28_j3[i] = func_8003D8F4_j3(0x200, 0, 6);
        StoreImage_j3(&rect, D_801C7E20_j3[i]);
        DrawSync_j3(0);
        rect.y++;
    }
}

typedef struct { s16 x, y, w, h; } Rect_k3;
extern s32 D_801C7E20_k3[2] asm("D_801C7E20");
extern s32 D_801C7E28_k3[2] asm("D_801C7E28");
extern u16 D_801C7E70_k3 asm("D_801C7E70");
extern u16 D_801C7E74_k3 asm("D_801C7E74");
void LoadImage_k3(Rect_k3 *, s32) asm("LoadImage");
void DrawSync_k3(s32) asm("DrawSync");
void func_8003D504_k3(s32) asm("func_8003D504");

/* Uploads two palette rows to VRAM, then frees the source buffers. */
void func_801C6038(void) {
    Rect_k3 rect;

    rect.w = 0x100;
    rect.h = 1;
    rect.x = D_801C7E70_k3;
    rect.y = D_801C7E74_k3;
    LoadImage_k3(&rect, D_801C7E20_k3[0]);
    DrawSync_k3(0);
    rect.y++;
    LoadImage_k3(&rect, D_801C7E20_k3[1]);
    DrawSync_k3(0);
    func_8003D504_k3(D_801C7E20_k3[0]);
    func_8003D504_k3(D_801C7E20_k3[1]);
    func_8003D504_k3(D_801C7E28_k3[0]);
    func_8003D504_k3(D_801C7E28_k3[1]);
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h60F0;
typedef struct { Kz_h60F0 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h60F0;
typedef struct { s16 x, y, w, h; } Rc_h60F0;
typedef struct { s16 h0, h2, h4; } Tk_h60F0;
extern s32 D_801C7BF8_h60F0 asm("D_801C7BF8");
extern s32 D_801C7BFC_h60F0 asm("D_801C7BFC");
extern s32 D_801C7E30_h60F0 asm("D_801C7E30");
extern s32 D_801C7C00_h60F0 asm("D_801C7C00");
extern s32 D_801C7E38_h60F0 asm("D_801C7E38");
extern Ac_h60F0 *D_801C7C14_h60F0 asm("D_801C7C14");
extern u16 D_801C7C20_h60F0[] asm("D_801C7C20");
extern Ac_h60F0 *func_800309D0_h60F0(s32) asm("func_800309D0");
extern s32 StoreImage_h60F0(Rc_h60F0 *, u16 *) asm("StoreImage");
extern s32 LoadImage_h60F0(Rc_h60F0 *, u16 *) asm("LoadImage");
extern s32 DrawSync_h60F0(s32) asm("DrawSync");
void func_801C60F0(Tk_h60F0 *a) {
    Rc_h60F0 r;
    s32 i, w, n, t;
    u32 c;
    Ac_h60F0 *ac;

    t = a->h4;
    n = 0x5DC / (t - 0xF);
    D_801C7BF8_h60F0 = 0x182;
    D_801C7BFC_h60F0 = 0;
    D_801C7E30_h60F0 = -0x5DC;
    D_801C7C00_h60F0 = t;
    D_801C7E38_h60F0 = n;
    D_801C7C14_h60F0 = func_800309D0_h60F0(0);
    c = D_801C7C14_h60F0->m->h76;
    r.w = 0x100;
    r.h = 1;
    r.x = (c & 0x3F) << 4;
    r.y = c >> 6;
    StoreImage_h60F0(&r, D_801C7C20_h60F0);
    DrawSync_h60F0(0);
    for (i = 0, w = 0xFFFF; i < 0x100; i++) {
        if (D_801C7C20_h60F0[i] != 0) {
            D_801C7C20_h60F0[i] = w;
        }
    }
    r.x = 0x100;
    r.y = 0xEC;
    r.w = 0x100;
    r.h = 1;
    LoadImage_h60F0(&r, D_801C7C20_h60F0);
    DrawSync_h60F0(0);
    r.y++;
    LoadImage_h60F0(&r, D_801C7C20_h60F0);
    DrawSync_h60F0(0);
}

extern s32 *D_801C7C14_h622C asm("D_801C7C14");
extern u8 D_801C7B94_h622C[] asm("D_801C7B94");
extern s32 *func_8003099C_h622C() asm("func_8003099C");
extern void func_800961A4_h622C() asm("func_800961A4");
extern void func_80029C68_h622C() asm("func_80029C68");
extern void func_8002E5B8_h622C() asm("func_8002E5B8");
extern void func_801C67EC_h622C() asm("func_801C67EC");
void func_801C622C(void) {
    s32 *p = func_8003099C_h622C(0);
    s32 q = *p;
    D_801C7C14_h622C = p;
    func_800961A4_h622C(q, 1);
    func_801C67EC_h622C();
    func_80029C68_h622C(D_801C7B94_h622C);
    func_8002E5B8_h622C();
}

typedef struct { s16 x, y, z, w; } H627C_h627C;
typedef struct { s32 x, y, z; } V627C_h627C;
extern H627C_h627C D_801C7E40_h627C[] asm("D_801C7E40");
extern s32 func_80041F0C_h627C() asm("func_80041F0C");
extern V627C_h627C *func_8003BD34_h627C() asm("func_8003BD34");
void func_801C627C(void) {
    s32 i;
    s32 r;
    V627C_h627C *p;
    for (i = 0; i < 6; i++) {
        r = func_80041F0C_h627C(0xA, ((i + '0') << 24) + 0x6B6968);
        if (r != 0) {
            p = 0;
            while ((p = func_8003BD34_h627C(p, r)) != 0) {
                D_801C7E40_h627C[i].x = p->x >> 16;
                D_801C7E40_h627C[i].y = p->y >> 16;
                D_801C7E40_h627C[i].z = p->z >> 16;
            }
        }
    }
}

typedef struct { u8 p[0x88]; s32 w88; } Mo_h633C;
typedef struct { Mo_h633C *w0; } Ob_h633C;
typedef struct { s16 x, y, w, h; } Rc_h633C;
extern s16 D_1F800010_h633C asm("D_1F800010");
extern s32 D_801C7BF4_h633C asm("D_801C7BF4");
extern Ob_h633C *D_801C7C14_h633C asm("D_801C7C14");
extern s32 D_801C7BF8_h633C asm("D_801C7BF8");
extern s32 D_801C7BFC_h633C asm("D_801C7BFC");
extern s32 D_801C7C00_h633C asm("D_801C7C00");
extern u16 *D_801C7E28_h633C[] asm("D_801C7E28");
extern u16 *D_801C7E20_h633C[] asm("D_801C7E20");
extern u16 D_801C7E70_h633C asm("D_801C7E70");
extern u16 D_801C7E74_h633C asm("D_801C7E74");
extern s32 D_800A1258_h633C asm("D_800A1258");
extern void *D_800A1274_h633C asm("D_800A1274");
extern void *D_8007ED6C_h633C asm("D_8007ED6C");
extern s32 D_8007EE0C_h633C asm("D_8007EE0C");
extern Ob_h633C *func_8003099C_h633C(s32) asm("func_8003099C");
extern void func_801C627C_h633C(void) asm("func_801C627C");
extern void LoadImage_h633C(Rc_h633C *, u16 *) asm("LoadImage");
extern void DrawSync_h633C(s32) asm("DrawSync");
extern void func_800961A4_h633C(Mo_h633C *, s32) asm("func_800961A4");
extern void func_80096888_h633C(Mo_h633C *) asm("func_80096888");
extern void func_80094140_h633C(Mo_h633C *) asm("func_80094140");
extern void func_80094318_h633C(Mo_h633C *) asm("func_80094318");
extern void func_80096190_h633C(Mo_h633C *, s32) asm("func_80096190");
extern void func_800961C8_h633C(Mo_h633C *, s32) asm("func_800961C8");
extern void func_801C6814_h633C(Mo_h633C *, s32) asm("func_801C6814");
void func_801C633C(void) {
    Rc_h633C rc;
    Mo_h633C *m;
    s32 i, j, f;
    u8 b;
    s32 r, g;
    u8 r2, g2, b2;
    u16 l;
    u32 px;
    u16 *d;
    s32 v;

    D_801C7BF4_h633C += D_1F800010_h633C;
    D_801C7C14_h633C = func_8003099C_h633C(0);
    m = D_801C7C14_h633C->w0;
    func_801C627C_h633C();
    switch (D_801C7BF8_h633C) {
    case 0x180:
        D_801C7BFC_h633C += D_1F800010_h633C;
        if (D_801C7BFC_h633C > D_801C7C00_h633C) {
            D_801C7BF8_h633C = 0;
        } else {
            f = (D_801C7BFC_h633C << 12) / D_801C7C00_h633C;
            rc.x = D_801C7E70_h633C;
            rc.y = D_801C7E74_h633C;
            rc.w = 0x100;
            rc.h = 1;
            v = 0x1000 - f;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 0x100; j++) {
                    px = D_801C7E20_h633C[i][j];
                    d = (u16 *)(j * 2 + (s32)D_801C7E28_h633C[i]);
                    r = px >> 10;
                    g = px >> 5;
                    r &= 0x1F;
                    g &= 0x1F;
                    b = *(u8 *)&D_801C7E20_h633C[i][j] & 0x1F;
                    l = (r + g + b) / 3;
                    r2 = (u32)(l * f + r * v) >> 12;
                    g2 = (u32)(l * f + g * v) >> 12;
                    b2 = (u32)(l * f + b * v) >> 12;
                    if (px != 0) {
                        *d = (r2 << 10) | -0x8000 | (g2 << 5) | b2;
                    } else {
                        *d = 0;
                    }
                }
                LoadImage_h633C(&rc, D_801C7E28_h633C[i]);
                DrawSync_h633C(0);
                rc.y++;
            }
        }
        break;
    case 0x182:
        D_801C7BFC_h633C += D_1F800010_h633C;
        if (D_801C7BFC_h633C > D_801C7C00_h633C) {
            D_801C7BF8_h633C = 0;
            m->w88 = 0;
            func_800961A4_h633C(m, 2);
        } else {
            func_800961A4_h633C(m, 1);
            D_800A1258_h633C = 0;
            D_800A1274_h633C = D_8007ED6C_h633C;
            func_80096888_h633C(m);
            func_80094140_h633C(m);
            func_80094318_h633C(m);
            func_80096190_h633C(m, 2);
            func_800961C8_h633C(m, 1);
            func_801C6814_h633C(m, D_8007EE0C_h633C);
            func_80096190_h633C(m, 1);
        }
        break;
    }
    j = 5;
    do {
        j--;
    } while (j >= 0);
}

s32 func_80029C94_b154(s32 *) asm("func_80029C94");
u8 **func_8003099C_b154(s32) asm("func_8003099C");
s32 func_8009635C_b154(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7B94_b154 asm("D_801C7B94");
extern u8 **D_801C7C14_b154 asm("D_801C7C14");

void func_801C6640(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b154(0);
    temp_s0 = *temp_v0;
    D_801C7C14_b154 = temp_v0;
    func_8009635C_b154(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b154(&D_801C7B94_b154);
}

typedef struct { s16 x, y, z, w; } Sv_h6694;
extern s32 D_801C7BF8_h6694 asm("D_801C7BF8");
extern u8 D_801C7E90_h6694[] asm("D_801C7E90");
extern Sv_h6694 D_801C7E40_h6694[] asm("D_801C7E40");
void func_801C6694(Sv_h6694 *a, u8 *o, u8 *c) {
    Sv_h6694 d;
    s32 n = 0x80;
    s32 i;

    if (D_801C7BF8_h6694 == 0x182) {
        if (D_801C7E90_h6694[a->w >> 3] == 0) {
            for (i = 0; i < 6; i++) {
                d.x = a->x - D_801C7E40_h6694[i].x;
                d.y = a->y - D_801C7E40_h6694[i].y;
                d.z = a->z - D_801C7E40_h6694[i].z;
                if (d.x * d.x + d.y * d.y + d.z * d.z < 90000) {
                    n = 0;
                    D_801C7E90_h6694[a->w >> 3] = 1;
                }
            }
        } else {
            n = 0;
        }
    }
    o[0] = n * c[0] >> 7;
    o[1] = n * c[1] >> 7;
    o[2] = n * c[2] >> 7;
}

/* near-twin of func_801C6148 (0 immediates changed) */
extern u8 D_801C7E90_b707[] asm("D_801C7E90");
/* Clear the 2000-byte work buffer, walking it from the end. */
void func_801C67EC(void) {
    s32 i = 1999;
    u8 *p = D_801C7E90_b707 + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

extern s32 D_801C7BF8_h6814 asm("D_801C7BF8");
extern s32 D_801C7BFC_h6814 asm("D_801C7BFC");
extern s32 D_801C7C0C_h6814 asm("D_801C7C0C");
extern s32 D_800A123C_h6814 asm("D_800A123C");
extern s32 D_800A1240_h6814 asm("D_800A1240");
extern s32 D_800A1274_h6814 asm("D_800A1274");
extern s16 D_1F800010_h6814 asm("D_1F800010");
extern void func_80097918_h6814() asm("func_80097918");
extern void func_80020E94_h6814() asm("func_80020E94");
extern void SetRotMatrix_h6814() asm("SetRotMatrix");
extern void SetTransMatrix_h6814() asm("SetTransMatrix");
extern void func_801C68E0_h6814() asm("func_801C68E0");
void func_801C6814(u8 *a0, s32 a1) {
    if (D_801C7BF8_h6814 == 0x182 && D_801C7BFC_h6814 >= 0x8D) {
        D_801C7C0C_h6814 += D_1F800010_h6814 * 10;
    }
    func_80097918_h6814(a0, a0 + 0x1E4, a0 + 0x1EC);
    func_80020E94_h6814(a0, D_800A123C_h6814, D_800A1240_h6814);
    SetRotMatrix_h6814(D_800A1274_h6814);
    SetTransMatrix_h6814(D_800A1274_h6814);
    func_801C68E0_h6814(a0, a1);
}

typedef struct { u8 r, g, b, cd; } Col_h68E0;
typedef struct { s32 **model; u8 pad4[0x28]; u8 r, g, b, pad2f; u8 pad30[4]; Col_h68E0 cols[16]; u16 tpage; u16 clut; u8 pad78[6]; u16 flags; } Obj_h68E0;
extern s32 D_801C7E84_h68E0 asm("D_801C7E84");
extern s32 D_800A123C_h68E0 asm("D_800A123C");
extern s32 D_800A1240_h68E0 asm("D_800A1240");
extern Col_h68E0 D_801C7E7C_h68E0 asm("D_801C7E7C");
extern u16 D_801C7E7A_h68E0 asm("D_801C7E7A");
extern u16 D_801C7E78_h68E0 asm("D_801C7E78");
extern s32 D_801C7C08_h68E0 asm("D_801C7C08");
extern void func_8009583C_h68E0(Obj_h68E0 *, s32, void *) asm("func_8009583C");
extern void func_801C6BB4_h68E0(s32, s32, s32, s32) asm("func_801C6BB4");
extern void func_801C7280_h68E0(s32, s32, s32, s32) asm("func_801C7280");
void func_801C68E0(Obj_h68E0 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C7E84_h68E0 = arg1;
    m0 = D_800A123C_h68E0;
    nparts = *obj->model[1];
    m1 = D_800A1240_h68E0;
    for (i = 0; i < nparts; i++) {
        D_801C7E7C_h68E0 = obj->cols[i];
        D_801C7E7C_h68E0.r = D_801C7E7C_h68E0.r * obj->r / 128;
        D_801C7E7C_h68E0.g = D_801C7E7C_h68E0.g * obj->g / 128;
        D_801C7E7C_h68E0.b = D_801C7E7C_h68E0.b * obj->b / 128;
        D_801C7E7A_h68E0 = obj->clut;
        D_801C7E78_h68E0 = obj->tpage;
        if (!(obj->flags & 2)) {
            D_801C7E78_h68E0 &= 0xFF9F;
            cd = D_801C7E7C_h68E0.cd;
            D_801C7E78_h68E0 |= (cd & 0xC) << 3;
        }
        D_801C7E7C_h68E0.cd &= 0xF2;
        if (obj->flags & 2) {
            D_801C7E7C_h68E0.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C7E7C_h68E0.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C7E7C_h68E0.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C7E7C_h68E0.cd |= 0x80;
        }
        if (i == 1) {
            D_801C7C08_h68E0 = 1;
        } else {
            D_801C7C08_h68E0 = 0;
        }
        func_8009583C_h68E0(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C7E7C_h68E0.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6BB4_h68E0(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C7280_h68E0(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6BB4;
typedef struct { u8 r, g, b, cd; } Col_h6BB4;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6BB4;
extern u16 D_801C7E82_h6BB4 asm("D_801C7E82");
extern u16 D_801C7E80_h6BB4 asm("D_801C7E80");
void func_801C6EE4_h6BB4(SVec_h6BB4 *, SVec_h6BB4 *, SVec_h6BB4 *, Col_h6BB4 *, Col_h6BB4 *, Col_h6BB4 *, s32, u16) asm("func_801C6EE4");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6BB4(u8 *verts, u8 *cols, s16 count, Prim_h6BB4 *p) {
    SVec_h6BB4 cache[32];
    SVec_h6BB4 v0, v1, v2;
    Col_h6BB4 c0, c1, c2;
    SVec_h6BB4 *s;
    s32 pos;
    SVec_h6BB4 *d0, *d1, *d2;
    Col_h6BB4 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801C7E82_h6BB4 = f0;
        D_801C7E80_h6BB4 = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVec_h6BB4 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6BB4 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6BB4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6BB4 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6BB4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6BB4 *)(verts + i2);
            s->w = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVec_h6BB4 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6BB4 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6BB4 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6BB4 *)(cols + (w0 >> 1));
        c1 = *(Col_h6BB4 *)(cols + (w1 >> 1));
        c2 = *(Col_h6BB4 *)(cols + (w2 >> 1));
        func_801C6EE4_h6BB4(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_ldv3_h6EE4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h6EE4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6EE4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h6EE4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h6EE4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h6EE4(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h6EE4(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h6EE4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h6EE4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h6EE4;
typedef struct { u8 r, g, b, c; } Col_h6EE4;
typedef struct { u8 u, v; u16 c; } Uv_h6EE4;
extern u8 *D_1F800014_h6EE4 asm("D_1F800014");
extern s32 D_800A1204_h6EE4 asm("D_800A1204");
extern u16 D_801C7E78_h6EE4 asm("D_801C7E78");
extern u16 D_801C7E7A_h6EE4 asm("D_801C7E7A");
extern Col_h6EE4 D_801C7E7C_h6EE4 asm("D_801C7E7C");
extern s16 D_801C7E80_h6EE4 asm("D_801C7E80");
extern s16 D_801C7E82_h6EE4 asm("D_801C7E82");
extern s32 *D_801C7E84_h6EE4 asm("D_801C7E84");
extern void AddPrim_h6EE4(s32 *, void *) asm("AddPrim");
extern void func_80011474_h6EE4(void *, s32) asm("func_80011474");
typedef struct { u8 p[3]; u8 len; Col_h6EE4 c0; s32 x0; Uv_h6EE4 uv0; Col_h6EE4 c1; s32 x1; Uv_h6EE4 uv1; Col_h6EE4 c2; s32 x2; Uv_h6EE4 uv2; } Pk_h6EE4;
extern void func_801C6694_h6EE4(Sv_h6EE4 *, Col_h6EE4 *, Col_h6EE4 *) asm("func_801C6694");
void func_801C6EE4(Sv_h6EE4 *a, Sv_h6EE4 *b, Sv_h6EE4 *c, s8 *n0, s8 *n1, s8 *n2, u32 uv, u16 uv2) {
    Col_h6EE4 cl[3];
    s32 sz[4];
    s32 flg, otz;
    u32 tp;
    Pk_h6EE4 *p = (Pk_h6EE4 *)D_1F800014_h6EE4;

    D_1F800014_h6EE4 = (u8 *)(p + 1);
    gte_ldv3_h6EE4(a, b, c);
    gte_rtpt_h6EE4();
    gte_stflg_h6EE4(&flg);
    gte_nclip_h6EE4();
    gte_stopz_h6EE4(&otz);
    gte_stsxy3_h6EE4(&p->x0, &p->x1, &p->x2);
    if (D_801C7E7C_h6EE4.c & 0x10) {
        gte_stsz3c_h6EE4(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6EE4();
        gte_stotz_h6EE4(&otz);
    }
    otz >>= D_800A1204_h6EE4;
    func_801C6694_h6EE4(a, &cl[0], &D_801C7E7C_h6EE4);
    func_801C6694_h6EE4(b, &cl[1], &D_801C7E7C_h6EE4);
    func_801C6694_h6EE4(c, &cl[2], &D_801C7E7C_h6EE4);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->len = 9;
    p->c0.c = 0x34;
    if (D_801C7E7C_h6EE4.c & 2) {
        func_80011474_h6EE4(p, 1);
    } else {
        func_80011474_h6EE4(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7E7A_h6EE4 + (D_801C7E82_h6EE4 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7E78_h6EE4 + D_801C7E80_h6EE4) << 16);
    *(u16 *)&p->uv2 = uv2;
    func_80011474_h6EE4(p, 1);
    AddPrim_h6EE4(&D_801C7E84_h6EE4[otz], p);
    p = (Pk_h6EE4 *)D_1F800014_h6EE4;
    D_1F800014_h6EE4 = (u8 *)(p + 1);
    gte_stsxy3_h6EE4(&p->x0, &p->x1, &p->x2);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->len = 9;
    p->c0.c = 0x34;
    if (D_801C7E7C_h6EE4.c & 2) {
        func_80011474_h6EE4(p, 1);
    } else {
        func_80011474_h6EE4(p, 0);
    }
    tp = D_801C7E78_h6EE4 & 0xFF9F;
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | (((D_801C7E82_h6EE4 << 6) + 0x3B10) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | (((tp | 0x40) + D_801C7E80_h6EE4) << 16);
    *(u16 *)&p->uv2 = uv2;
    AddPrim_h6EE4(D_801C7E84_h6EE4 + otz + 1, p);
}

typedef struct { s16 x, y, z, w; } SVec_h7280;
typedef struct { u8 r, g, b, cd; } Col_h7280;
typedef struct { s32 col, col2; u32 b, a; } Prim_h7280;
extern u16 D_801C7E82_h7280 asm("D_801C7E82");
extern u16 D_801C7E80_h7280 asm("D_801C7E80");
void func_801C772C_h7280(SVec_h7280 *, SVec_h7280 *, SVec_h7280 *, SVec_h7280 *, Col_h7280 *, Col_h7280 *, Col_h7280 *, Col_h7280 *, s32, s32) asm("func_801C772C");
extern s32 D_801C7C08_h7280 asm("D_801C7C08");
extern s16 D_801C7C0C_h7280 asm("D_801C7C0C");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C7280(u8 *verts, u8 *cols, s16 count, Prim_h7280 *p) {
    SVec_h7280 cache[32];
    SVec_h7280 v0, v1, v2, v3;
    Col_h7280 c0, c1, c2, c3;
    SVec_h7280 *s;
    SVec_h7280 *d0, *d1, *d2, *d3;
    s32 pos, m, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    m = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        D_801C7E82_h7280 = f0;
        D_801C7E80_h7280 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h7280 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h7280 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h7280 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h7280 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h7280 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h7280 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h7280 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h7280 *)(verts + j3);
            s->w = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVec_h7280 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h7280 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h7280 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h7280 *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        col = p->col;
        col2 = p->col2;
        j0 = v0.w;
        j1 = v1.w;
        j2 = v2.w;
        j3 = v3.w;
        c0 = *(Col_h7280 *)(cols + (j0 >> 1));
        c1 = *(Col_h7280 *)(cols + (j1 >> 1));
        c2 = *(Col_h7280 *)(cols + (j2 >> 1));
        c3 = *(Col_h7280 *)(cols + (j3 >> 1));
        if (D_801C7C08_h7280 != 0 && m >= 8) {
            v0.y += D_801C7C0C_h7280;
            v1.y += D_801C7C0C_h7280;
            v2.y += D_801C7C0C_h7280;
            v3.y += D_801C7C0C_h7280;
        } else if ((u32)(m - 16) < 48) {
            v0.y += D_801C7C0C_h7280;
            v1.y += D_801C7C0C_h7280;
            v2.y += D_801C7C0C_h7280;
            v3.y += D_801C7C0C_h7280;
        }
        if (v0.y > 0) v0.y = 0;
        if (v1.y > 0) v1.y = 0;
        if (v2.y > 0) v2.y = 0;
        if (v3.y > 0) v3.y = 0;
        func_801C772C_h7280(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        n--;
        p++;
        m++;
    }
}

#define gte_ldv3_h772C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h772C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h772C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h772C() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h772C(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h772C(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h772C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h772C() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h772C(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h772C(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h772C() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h772C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h772C;
typedef struct { u8 r, g, b, c; } Col_h772C;
typedef struct { u8 u, v; u16 c; } Uv_h772C;
extern u8 *D_1F800014_h772C asm("D_1F800014");
extern s32 D_800A1204_h772C asm("D_800A1204");
extern u16 D_801C7E78_h772C asm("D_801C7E78");
extern u16 D_801C7E7A_h772C asm("D_801C7E7A");
extern Col_h772C D_801C7E7C_h772C asm("D_801C7E7C");
extern s16 D_801C7E80_h772C asm("D_801C7E80");
extern s16 D_801C7E82_h772C asm("D_801C7E82");
extern s32 *D_801C7E84_h772C asm("D_801C7E84");
extern void AddPrim_h772C(s32 *, void *) asm("AddPrim");
extern void func_80011474_h772C(void *, s32) asm("func_80011474");
typedef struct { s16 x, y; } Xy_h772C;
typedef struct { u8 p[3]; u8 len; Col_h772C c0; Xy_h772C x0; Uv_h772C uv0; Col_h772C c1; Xy_h772C x1; Uv_h772C uv1; Col_h772C c2; Xy_h772C x2; Uv_h772C uv2; Col_h772C c3; s32 x3; Uv_h772C uv3; } Pk_h772C;
extern void func_801C6694_h772C(Sv_h772C *, Col_h772C *, Col_h772C *) asm("func_801C6694");
void func_801C772C(Sv_h772C *a, Sv_h772C *b, Sv_h772C *c, Sv_h772C *d, s8 *n0, s8 *n1, s8 *n2, s8 *n3, u32 uv, u32 uv2) {
    Xy_h772C sxy[4];
    Col_h772C cl[4];
    s32 sz[4];
    s32 flg, otz;
    u32 tp;
    Pk_h772C *p = (Pk_h772C *)D_1F800014_h772C;

    D_1F800014_h772C = (u8 *)(p + 1);
    gte_ldv3_h772C(a, b, c);
    gte_rtpt_h772C();
    gte_stflg_h772C(&flg);
    gte_nclip_h772C();
    gte_stopz_h772C(&otz);
    gte_stsxy3c_h772C(sxy);
    gte_ldv0_h772C(d);
    gte_rtps_h772C();
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy_h772C(&p->x3);
    if (D_801C7E7C_h772C.c & 0x10) {
        gte_stsz3c_h772C(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h772C();
        gte_stotz_h772C(&otz);
    }
    otz >>= D_800A1204_h772C;
    if (otz >> (0xE - D_800A1204_h772C)) return;
    func_801C6694_h772C(a, &cl[0], &D_801C7E7C_h772C);
    func_801C6694_h772C(b, &cl[1], &D_801C7E7C_h772C);
    func_801C6694_h772C(c, &cl[2], &D_801C7E7C_h772C);
    func_801C6694_h772C(d, &cl[3], &D_801C7E7C_h772C);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->c3 = cl[3];
    p->len = 0xC;
    p->c0.c = 0x3C;
    if (D_801C7E7C_h772C.c & 2) {
        func_80011474_h772C(p, 1);
    } else {
        func_80011474_h772C(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7E7A_h772C + (D_801C7E82_h772C << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7E78_h772C + D_801C7E80_h772C) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    AddPrim_h772C(D_801C7E84_h772C + otz + 1, p);
    p = (Pk_h772C *)D_1F800014_h772C;
    D_1F800014_h772C = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy_h772C(&p->x3);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->c3 = cl[3];
    p->len = 0xC;
    p->c0.c = 0x3C;
    if (D_801C7E7C_h772C.c & 2) {
        func_80011474_h772C(p, 1);
    } else {
        func_80011474_h772C(p, 0);
    }
    tp = D_801C7E78_h772C & 0xFF9F;
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | (((D_801C7E82_h772C << 6) + 0x3B10) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | (((tp | 0x40) + D_801C7E80_h772C) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    AddPrim_h772C(D_801C7E84_h772C + otz + 1, p);
}
