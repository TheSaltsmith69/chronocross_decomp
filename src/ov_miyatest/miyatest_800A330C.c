#include "common.h"

void func_800A330C(void) {
}

INCLUDE_ASM("asm/ov_miyatest/nonmatchings/miyatest_800A330C", func_800A3314);

/* twin of func_8003DD14 */
void f_3D504_t_0A3314(void) asm("func_800A3314");
void func_800A3534(void) {
    f_3D504_t_0A3314();
}

void func_800A3554(void) {
}

INCLUDE_ASM("asm/ov_miyatest/nonmatchings/miyatest_800A330C", func_800A355C);

INCLUDE_ASM("asm/ov_miyatest/nonmatchings/miyatest_800A330C", func_800A36E0);

INCLUDE_ASM("asm/ov_miyatest/nonmatchings/miyatest_800A330C", func_800A392C);

typedef struct { u8 pad[0x16]; u8 x16, x17, x18, x19, x1A, x1B; u8 pad2[0x48]; s16 x64, x66, x68, x6A; } S3A48_h3A48;
extern void SetDispMask_h3A48() asm("SetDispMask");
extern void func_800A355C_h3A48() asm("func_800A355C");
void func_800A3A48(void) {
    s32 pad[2];
    SetDispMask_h3A48(1);
    while (1) {
        func_800A355C_h3A48();
    }
}
void func_800A3A68(S3A48_h3A48 *a0) {
    a0->x18 = 1;
    a0->x16 = 1;
    a0->x19 = 0x3C;
    a0->x1A = 0x78;
    a0->x1B = 0x78;
    a0->x64 = 0;
    a0->x66 = 0xA;
    a0->x68 = 0x100;
    a0->x6A = 0xD8;
}

extern void SetDispMask_h3AA8() asm("SetDispMask");
extern void func_800A355C_h3AA8() asm("func_800A355C");
extern void func_800A392C_h3AA8() asm("func_800A392C");
extern void func_800A3B08_h3AA8() asm("func_800A3B08");
extern void func_800307CC_h3AA8() asm("func_800307CC");
extern void func_8003CB78_h3AA8() asm("func_8003CB78");
extern void func_8003B13C_h3AA8() asm("func_8003B13C");
extern u8 D_1F800000_h3AA8 asm("D_1F800000");
void func_800A3AA8(void) {
    s32 pad[2];
    func_800A392C_h3AA8();
    func_800A3B08_h3AA8();
    func_800307CC_h3AA8(0);
    D_1F800000_h3AA8 = 6;
    func_8003CB78_h3AA8(0x3A980, 0);
    func_8003B13C_h3AA8(0x10000, 0);
    SetDispMask_h3AA8(1);
    while (1) {
        func_800A355C_h3AA8();
    }
}

/* twin of func_8003DD14 */
void f_3D504_t_0A3554(void) asm("func_800A3554");
void func_800A3B08(void) {
    f_3D504_t_0A3554();
}
