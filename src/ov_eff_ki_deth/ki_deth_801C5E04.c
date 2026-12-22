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

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C60F0);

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

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C633C);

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

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6694);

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

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C68E0);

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

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6EE4);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C7280);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C772C);
