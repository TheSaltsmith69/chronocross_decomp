#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b2_b706(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2_1C6F78_b706(void) asm("func_801C6F78");
void func_801CAFCC_b2_1C7164_b706(void) asm("func_801C7164");
void func_801CB138_b2_1C7408_b706(void) asm("func_801C7408");
void func_801CAE84_b2_1C6EA0_b706(s32) asm("func_801C6EA0");
/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2_1C6F78_b706();
        break;
    case 0x180:
        func_801CAE84_b2_1C6EA0_b706(arg1);
        break;
    case 1:
        func_801CAFCC_b2_1C7164_b706();
        break;
    case 2:
        func_801CB138_b2_1C7408_b706();
        ret = func_8002CEB4_b2_b706(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2_b706(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C5EB4);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C5FF4);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C62AC);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6560);

/* near-twin of func_801C6884 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_b6;
extern s32 D_801C8598_b715 asm("D_801C8598");
extern s32 D_801C859C_b715 asm("D_801C859C");
void func_801C5FDC_b6_1C5FF4_b715(s32, s32, SVec_b6 *, u8 *, s32 *, s32 *) asm("func_801C5FF4");
/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let func_801C5FF4 fit each vertex to that cell. */
void func_801C689C(SVec_b6 *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = D_801C8598_b715;
    s32 oz = D_801C859C_b715;
    SVec_b6 v[3];
    u8 unused[48];
    s32 cx, cz;
    u8 *cell;

    count &= 0xFFFF;
    if (count != 0) {
        do {
            v[0] = verts[*(u16 *)(tri + 0x18)];
            v[1] = verts[*(u16 *)(tri + 0x1A)];
            v[2] = verts[*(u16 *)(tri + 0x16)];
            v[0].vx += 0x1400;
            v[0].vz -= 0x1400;
            v[1].vx += 0x1400;
            v[1].vz -= 0x1400;
            v[2].vx += 0x1400;
            v[2].vz -= 0x1400;
            v[0].vx += ox;
            v[0].vz += oz;
            v[1].vx += ox;
            v[1].vz += oz;
            v[2].vx += ox;
            v[2].vz += oz;
            cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
            cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
            cell = grid + (cx + -cz * 10) * 0x1C;
            func_801C5FDC_b6_1C5FF4_b715(cx, cz, &v[0], cell, (s32 *)(tri + 0xC), (s32 *)tri);
            func_801C5FDC_b6_1C5FF4_b715(cx, cz, &v[1], cell, (s32 *)(tri + 0x10), (s32 *)(tri + 4));
            func_801C5FDC_b6_1C5FF4_b715(cx, cz, &v[2], cell, (s32 *)(tri + 0x14), (s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = *(u16 *)(cell + 2);
            *(u16 *)(tri + 0x12) = *(u16 *)(cell + 6);
            tri += 0x1C;
        } while (count != 0);
    }
}

/* near-twin of func_801C6DB0 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_h3;
extern s32 D_801C7DF0_h3_1C8598_b718 asm("D_801C8598");
extern s32 D_801C7DF4_h3_1C859C_b718 asm("D_801C859C");
void func_801C624C_h3_1C5FF4_b718(s32, s32, Vec_h3 *, u8 *, u8 *, u8 *) asm("func_801C5FF4");
/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void func_801C6B58(Vec_h3 *verts, u16 count, u8 *quad, u8 *grid) {
    Vec_h3 v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    u8 *cell;

    ox = D_801C7DF0_h3_1C8598_b718;
    oz = D_801C7DF4_h3_1C859C_b718;
    n = count;
    while (n != 0) {
        v0 = verts[*(u16 *)(quad + 0x1C)];
        v1 = verts[*(u16 *)(quad + 0x1E)];
        v2 = verts[*(u16 *)(quad + 0x20)];
        v3 = verts[*(u16 *)(quad + 0x22)];
        v0.x += 0x1400;
        v0.z -= 0x1400;
        v1.x += 0x1400;
        v1.z -= 0x1400;
        v2.x += 0x1400;
        v2.z -= 0x1400;
        v3.x += 0x1400;
        v3.z -= 0x1400;
        v0.x += ox;
        v0.z += oz;
        v1.x += ox;
        v1.z += oz;
        v2.x += ox;
        v2.z += oz;
        v3.x += ox;
        v3.z += oz;
        cx = (v0.x + v1.x + v2.x + v3.x) / 4096;
        cz = (v0.z + v1.z + v2.z + v3.z) / 4096;
        cell = grid + (cx + -cz * 10) * 0x1C;
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v0, cell, quad + 0x10, quad);
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        func_801C624C_h3_1C5FF4_b718(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = *(u16 *)(cell + 2);
        *(u16 *)(quad + 0x16) = *(u16 *)(cell + 6);
        quad += 0x24;
    }
}

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6EA0);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C6F78);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7164);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7408);

typedef struct { u16 type; u16 arg; s32 data; } Cmd_p;
typedef struct {
    s32 *list;
    u8 *work;
} Obj_p;
extern u8 D_8006B30C_p asm("D_8006B30C");
void func_801C75CC_p(u8 *, s32, s32, s32) asm("func_801C75CC");
void func_801C7924_p(u8 *, s32, s32, s32) asm("func_801C7924");
void func_801C7D90_p(u8 *, s32, s32, s32) asm("func_801C7D90");
void func_801C80D4_p(u8 *, s32, s32, s32) asm("func_801C80D4");

/* Run an object's command list (a count, then 8-byte commands): types 0x34 and 0x3C go to one
 * pair of handlers or the other depending on D_8006B30C. */
void func_801C7478(Obj_p *obj, s32 arg1) {
    Cmd_p *c;
    u8 *work;
    s32 n;
    u8 unused[8];

    c = (Cmd_p *)obj->list;
    work = obj->work;
    if (D_8006B30C_p != 0) {
        n = *(s32 *)c;
        c = (Cmd_p *)((s32 *)c + 1);
        for (; n != 0; c++, n--) {
            switch (c->type) {
            case 0x34:
                func_801C75CC_p(work, c->arg, c->data, arg1);
                break;
            case 0x3C:
                func_801C7924_p(work, c->arg, c->data, arg1);
                break;
            }
        }
    } else {
        n = *(s32 *)c;
        c = (Cmd_p *)((s32 *)c + 1);
        for (; n != 0; c++, n--) {
            switch (c->type) {
            case 0x34:
                func_801C7D90_p(work, c->arg, c->data, arg1);
                break;
            case 0x3C:
                func_801C80D4_p(work, c->arg, c->data, arg1);
                break;
            }
        }
    }
}

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C75CC);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7924);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C7D90);

INCLUDE_ASM("asm/ov_eff_jitanda/nonmatchings/jitanda_801C5E04", func_801C80D4);
