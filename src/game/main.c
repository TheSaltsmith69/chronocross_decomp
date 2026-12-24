#include "common.h"

void func_80019FE4(void);
void func_800221E0(void);
void func_8001A0E0(u8 *, u8 *, s32);
void func_8001BF6C(s32, s32, s32);

void func_8001A994(void) {
    func_80019FE4();
    func_800221E0();
}

extern u8 D_800623EC[];
extern u8 D_800A3AA8[];
extern u8 D_8006CE20[];
extern u8 D_800A343C[];
void func_8001A9BC(void) {
    func_8001A0E0(D_800623EC, D_800A3AA8, 3);
    func_8001A0E0(D_8006CE20, D_800A343C, 5);
}

extern s32 D_8007252C;
void func_8001AA04(s32 arg0) {
    D_8007252C = arg0 + 1;
}

extern u8 D_8006B43E;
extern s32 D_8007257C;
extern s32 D_800724DC;
extern u8 D_800724D9;
void func_8001AA14(s32 arg0) {
    D_8006B43E = 0;
    D_800724DC = D_8007257C;
    D_8007257C = 1;
    func_8001BF6C(arg0, 0, 0);
    D_800724D9 = 1;
}

extern s32 D_8007E6E8;
extern u8 D_8006417C;
extern s16 D_80070EDA;
extern u16 D_8007E7AA;
void func_8004A518(s32);
void func_8001AA64(void) {
    func_8004A518(1);
    D_8006B43E = 1;
    D_800724D9 = 0;
    D_8007E6E8 = 0x216;
    D_8006417C = 0;
    D_80070EDA = 0;
    D_8007E7AA = 0;
}

s32 f_1B8B0_a(s32) asm("func_8001B8B0");
extern u8 D_8006B43E_b asm("D_8006B43E");
extern s32 D_800724DC_w asm("D_800724DC");
extern s32 D_8007257C_w asm("D_8007257C");
s32 func_8001AAB8(void) {
    if (f_1B8B0_a(0) == 0) {
        D_8006B43E_b = 0;
        D_8007257C_w = D_800724DC_w;
        return 1;
    }
    D_8006B43E_b = 0;
    return 0;
}

void func_8001AB08(s32 arg0) {
    s32 var;
    if (!(D_8007E7AA & 0x10)) {
        var = 0x17;
        if (arg0 == 0) {
            var = 0x16;
        }
        func_8001AA14(var);
        D_800724D9 = 0;
    }
}

s32 func_8001B8B0(s32);
s32 func_8001AB50(void) {
    if (D_8007E7AA & 0x10) {
        return 1;
    }
    if (func_8001B8B0(0) != 0) {
        return 0;
    }
    D_8007257C = D_800724DC;
    return 1;
}

extern u8 D_800623F8[];
extern u8 D_80062400[];
extern u8 D_800AAA20[];
void func_8001ABA4(void) {
    func_8001A0E0(D_800623F8, D_800AAA20, 2);
    func_8001A0E0(D_80062400, D_800AAA20, 10);
}

extern u8 D_8007E7B8;
extern s16 D_8007E6A0;
extern s16 D_8007E6A8;
extern s32 D_8007E6E8;
extern s32 D_800724E8;
extern s32 D_8007E698;
extern s32 D_8007E6B0;
extern s32 D_8007E6F0[];

void func_8001ABF0(void) {
    if (D_8007E7B8 == 0) {
        func_8004582C(5);
        D_8007E6A0 = -1;
        D_8007E6A8 = D_8007E6E8;
        D_800724E8 = func_8003D8F4(func_80044924(D_8007E6E8 * 3 + 0x85), 1, 2);
        D_8007E698 = func_8003D8F4(func_80044924(D_8007E6E8 * 3 + 0x83), 1, 2);
        D_8007E6B0 = func_8003D8F4(func_80044924(D_8007E6E8 * 3 + 0x84), 1, 2);
        D_8007E6F0[3] = D_8007E6B0;
        D_8007E6F0[6] = 0;
        D_8007E6F0[7] = 0;
        D_8007E6F0[0] = D_8007E6E8 * 3 + 0x83;
        D_8007E6F0[1] = D_8007E698;
        D_8007E6F0[2] = D_8007E6E8 * 3 + 0x84;
        D_8007E6F0[4] = D_8007E6E8 * 3 + 0x85;
        D_8007E6F0[5] = D_800724E8;
        func_80046698(D_8007E6F0, 0);
        D_8007E7B8 = 1;
    }
}

typedef struct { s16 x, y, w, h; } RECT_8001AD30;
typedef struct { u8 pad0[0x2D]; u8 unk2D; u8 pad2E[0xCC - 0x2E]; } Chr8001AD30;
typedef struct { s32 id; s32 buf; } Req8001AD30;
extern Chr8001AD30 D_8006EBC8_c[] asm("D_8006EBC8");
extern u8 D_8006EBC8[];
extern u8 D_8007E7A8;
extern u8 D_800724D8;
extern u8 D_8006B3F4;
extern s32 D_8007E6E8;
extern s32 D_800724F0[];
extern s32 D_8007E6C0[];
extern s32 D_8007E7A4;
extern s32 D_80072578;
extern s32 D_80072518;
extern s32 D_8007E6D8[];
extern s32 D_8007E778[];
extern Req8001AD30 D_8007E7D8[];
int DrawSync();
int VSync();
int SetDispMask();
int ClearImage();
int func_80046698();
s32 func_8003D8F4();
s32 func_80044924();
void func_8004582C(s32);
void func_8001AD30(void) {
    RECT_8001AD30 r;
    s32 i;
    s32 id;
    s32 size;
    if (D_8007E7A8 != 0) {
        return;
    }
    if (D_800724D8 == 0) {
        DrawSync(0);
        VSync(0);
        SetDispMask(0);
        r.x = 0;
        r.y = 0;
        r.w = 0x280;
        r.h = 0x200;
        ClearImage(&r, 0, 0, 0);
        DrawSync(0);
    }
    if (D_8006B3F4 == 0 && D_800724D8 == 0) {
        D_800724D8 = 1;
        D_8007E6E8 = 8;
        for (i = 0; i < 3; i++) {
            D_8006EBC8[0x2DE4 + i] = D_8007E6C0[i] = D_800724F0[i] = 0xFF;
        }
    }
    for (i = 0; i < 3; i++) {
        D_8007E6C0[i] = D_8006EBC8[0x2DE4 + i];
    }
    func_8004582C(5);
    D_8007E7D8[0].id = 0x715;
    D_8007E7D8[0].buf = D_80072578 = func_8003D8F4(func_80044924(0x715), 1, 2);
    D_8007E7D8[1].id = D_8007E7A4 + 0x725;
    D_8007E7D8[1].buf = D_80072518 = func_8003D8F4(func_80044924(D_8007E7A4 + 0x725), 1, 2);
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            break;
        }
        D_8007E7D8[2 + i * 2].id = D_8006EBC8_c[D_8007E6C0[i]].unk2D * 2 + 2;
        D_8007E7D8[2 + i * 2].buf = D_8007E6D8[i] = func_8003D8F4(0x8800, 1, 2);
        size = func_80044924(D_8006EBC8_c[D_8007E6C0[i]].unk2D * 2 + 3);
        D_8007E7D8[3 + i * 2].id = D_8006EBC8_c[D_8007E6C0[i]].unk2D * 2 + 3;
        D_8007E7D8[3 + i * 2].buf = D_8007E778[i] = func_8003D8F4(size, 1, 2);
    }
    D_8007E7D8[2 + i * 2].buf = 0;
    D_8007E7D8[2 + i * 2].id = 0;
    func_80046698(D_8007E7D8, 0);
    D_8007E7A8 = 1;
}

extern s32 D_80072398_m asm("D_80072398");
extern s32 D_8007240C_m asm("D_8007240C");
extern s32 D_8007E7C0_m[] asm("D_8007E7C0");
void f_4582C_m(s32) asm("func_8004582C");
s32 f_44924_m(s32) asm("func_80044924");
s32 f_3D8F4_m(s32, s32, s32) asm("func_8003D8F4");
void f_46698_m(void *, s32) asm("func_80046698");
void func_8001B058(void) {
    f_4582C_m(6);
    D_8007E7C0_m[1] = D_80072398_m = f_3D8F4_m(f_44924_m(0xE), 0, 2);
    D_8007E7C0_m[0] = 0xE;
    D_8007E7C0_m[3] = D_8007240C_m = f_3D8F4_m(f_44924_m(0xD), 0, 2);
    D_8007E7C0_m[2] = 0xD;
    D_8007E7C0_m[5] = 0;
    D_8007E7C0_m[4] = 0;
    f_46698_m(D_8007E7C0_m, 0);
    f_4582C_m(5);
}

extern u16 D_8007E69E;
void func_8001B0F8(s32 arg0) {
    D_8006B43E = 0;
    D_8007E69E |= 1 << arg0;
}

void func_8001B11C(s32 arg0) {
    D_8007E69E &= ~(1 << arg0);
}

typedef struct { s32 a, b; } Ld_hB13C;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x9E]; } Ch_hB13C;
typedef struct { Ch_hB13C c[14]; u8 p[0x22C - 0]; u8 b[4]; } Gx_hB13C;
typedef struct { u8 p[0x2DE4]; u8 b2DE4[3]; } Gy_hB13C;
typedef union { Ch_hB13C c[14]; Gy_hB13C y; } Gz_hB13C;
extern u8 D_8006EBC1_hB13C asm("D_8006EBC1");
extern u16 D_8007E7AA_hB13C asm("D_8007E7AA");
extern s32 D_8007E6E8_hB13C asm("D_8007E6E8");
extern u8 D_8006417C_hB13C asm("D_8006417C");
extern s16 D_80070EDA_hB13C asm("D_80070EDA");
extern s16 D_8007E6A0_hB13C asm("D_8007E6A0");
extern s16 D_8007E6A8_hB13C asm("D_8007E6A8");
extern s32 D_800724E8_hB13C asm("D_800724E8");
extern s32 D_8007E698_hB13C asm("D_8007E698");
extern s32 D_8007E6B0_hB13C asm("D_8007E6B0");
extern Ld_hB13C D_8007E6F0_hB13C[] asm("D_8007E6F0");
extern s32 D_80072578_hB13C asm("D_80072578");
extern s32 D_8007E7A4_hB13C asm("D_8007E7A4");
extern s32 D_80072518_hB13C asm("D_80072518");
extern Gz_hB13C D_8006EBC8_hB13C asm("D_8006EBC8");
extern s32 D_8007E6C0_hB13C[] asm("D_8007E6C0");
extern s32 D_8007E6D8_hB13C[] asm("D_8007E6D8");
extern s32 D_8007E778_hB13C[] asm("D_8007E778");
extern u8 D_8007E7B8_hB13C asm("D_8007E7B8");
extern u8 D_8007E7A8_hB13C asm("D_8007E7A8");
extern void func_8004582C_hB13C(s32) asm("func_8004582C");
extern s32 func_80044924_hB13C(s32) asm("func_80044924");
extern s32 func_8003D8F4_hB13C(s32, s32, s32) asm("func_8003D8F4");
extern void func_80046698_hB13C(Ld_hB13C *, s32) asm("func_80046698");
void func_8001B13C(void) {
    s32 i, n;

    func_8004582C_hB13C(5);
    if (D_8006EBC1_hB13C == 1 && !(D_8007E7AA_hB13C & 2)) {
        D_8007E6E8_hB13C = 9;
        D_8006417C_hB13C = 0;
        D_80070EDA_hB13C = 0;
        D_8007E7AA_hB13C = 0;
    }
    D_8007E6A0_hB13C = -1;
    D_8007E6A8_hB13C = D_8007E6E8_hB13C;
    D_800724E8_hB13C = func_8003D8F4_hB13C(func_80044924_hB13C(D_8007E6E8_hB13C * 3 + 0x85), 1, 2);
    D_8007E698_hB13C = func_8003D8F4_hB13C(func_80044924_hB13C(D_8007E6E8_hB13C * 3 + 0x83), 1, 2);
    D_8007E6B0_hB13C = func_8003D8F4_hB13C(func_80044924_hB13C(D_8007E6E8_hB13C * 3 + 0x84), 1, 2);
    D_8007E6F0_hB13C[0].a = D_8007E6E8_hB13C * 3 + 0x83;
    D_8007E6F0_hB13C[0].b = D_8007E698_hB13C;
    D_8007E6F0_hB13C[1].a = D_8007E6E8_hB13C * 3 + 0x84;
    D_8007E6F0_hB13C[1].b = D_8007E6B0_hB13C;
    D_8007E6F0_hB13C[2].a = D_8007E6E8_hB13C * 3 + 0x85;
    D_8007E6F0_hB13C[2].b = D_800724E8_hB13C;
    D_8007E6F0_hB13C[3].a = 0x715;
    D_8007E6F0_hB13C[3].b = D_80072578_hB13C = func_8003D8F4_hB13C(func_80044924_hB13C(0x715), 1, 2);
    D_8007E6F0_hB13C[4].a = D_8007E7A4_hB13C + 0x725;
    D_8007E6F0_hB13C[4].b = D_80072518_hB13C = func_8003D8F4_hB13C(func_80044924_hB13C(D_8007E7A4_hB13C + 0x725), 1, 2);
    for (i = 0; i < 3; i++) {
        D_8007E6C0_hB13C[i] = D_8006EBC8_hB13C.y.b2DE4[i];
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0_hB13C[i] == 0xFF) {
            break;
        }
        if ((D_8007E7AA_hB13C & 4) && D_8006EBC8_hB13C.y.b2DE4[i] != 0xC && D_8006EBC8_hB13C.y.b2DE4[i] != 0x1B) {
            D_8006EBC8_hB13C.c[D_8007E6C0_hB13C[i]].b2D = 0x3B;
        }
        D_8007E6F0_hB13C[i * 2 + 5].a = D_8006EBC8_hB13C.c[D_8007E6C0_hB13C[i]].b2D * 2 + 2;
        D_8007E6F0_hB13C[i * 2 + 5].b = D_8007E6D8_hB13C[i] = func_8003D8F4_hB13C(0x8800, 1, 2);
        n = func_80044924_hB13C(D_8006EBC8_hB13C.c[D_8007E6C0_hB13C[i]].b2D * 2 + 3);
        D_8007E6F0_hB13C[i * 2 + 6].a = D_8006EBC8_hB13C.c[D_8007E6C0_hB13C[i]].b2D * 2 + 3;
        D_8007E6F0_hB13C[i * 2 + 6].b = D_8007E778_hB13C[i] = func_8003D8F4_hB13C(n, 1, 2);
    }
    D_8007E6F0_hB13C[i * 2 + 5].b = 0;
    D_8007E6F0_hB13C[i * 2 + 5].a = 0;
    func_80046698_hB13C(D_8007E6F0_hB13C, 0);
    D_8007E7B8_hB13C = 1;
    D_8007E7A8_hB13C = 1;
}

void func_8001B4FC(void) {
}

void func_8001B504(void) {
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
} Unk80072500;
extern Unk80072500 D_80072500[];
void func_8001B50C(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        D_80072500[i].unk0 = -1;
        D_80072500[i].unk4 = 0;
    }
}

extern u8 D_8006EBC8[];
void func_8001B50C(void);
void func_8001B53C(void) {
    func_8001B50C();
    D_8006EBC8[0x2DE5] = 0xFF;
    D_8006EBC8[0x2DE6] = 0xFF;
    *(s32 *)(D_8006EBC8 + 0x2714) = 0;
    *(s32 *)(D_8006EBC8 + 0x2710) = 0;
    D_8006EBC8[0x2DE4] = 0;
    *(s32 *)(D_8006EBC8 + 0x2DD8) = 1;
    *(s32 *)(D_8006EBC8 + 0x2DDC) = 0;
    *(s32 *)(D_8006EBC8 + 0x3794) = 1;
    *(s32 *)(D_8006EBC8 + 0x3798) = 0;
    *(s32 *)(D_8006EBC8 + 0x37A0) = 0;
    *(s32 *)(D_8006EBC8 + 0x379C) = 0;
    *(s32 *)(D_8006EBC8 + 0x37BC) = 0;
    *(s32 *)(D_8006EBC8 + 0x37C0) = 0;
}

typedef struct {
    u8 pad0[0x2310];
    s16 unk2310[0x1E8];
    u8 pad26E0[0x37C4 - 0x26E0];
    s16 unk37C4;
} Unk8006EBC8_1B5A0;
extern s32 D_800724F0[];
extern s32 D_8007E6C0[];
extern u8 D_8007E69C;
extern s32 D_8007E7B4;

void func_8001B5A0(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        D_800724F0[i] = 0xFF;
        D_8007E6C0[i] = 0xFF;
    }
    func_8001B53C();
    ((Unk8006EBC8_1B5A0 *)D_8006EBC8)->unk37C4 = 0x203;
    D_8007E69C = 0;
    for (i = 0x1E7; i >= 0; i--) {
        ((Unk8006EBC8_1B5A0 *)D_8006EBC8)->unk2310[i] = 0;
    }
    D_8007E7B4 = rand() & 0x1FF;
}

extern u8 D_80072580[];
extern u8 D_8007E7B0;
extern s16 D_8007E6A8;
extern u8 D_8006417C;
extern s32 D_8007E6E8;
extern u8 D_800724D8;
extern u8 D_8007E7A8;
extern u8 D_8007E7B8;
extern s32 D_8007252C;
extern s32 D_8007E6AC;
extern u16 D_8007E7AA;
extern s32 D_8007E6E4;
extern s32 D_8007251C;
extern s32 D_8007E6CC;
extern s32 D_8007E7A4;
extern s32 D_80076690;
extern u8 D_800724D9;
extern u8 D_800724E5;
extern u8 D_8007E7B9;
extern s32 D_800724FC;
extern s32 D_8007E7AC;
extern s32 D_8007257C;
extern s16 D_8007E6A0;
extern s32 D_80072570;
extern s32 D_8007E774;
extern s32 D_8007E6B8;
extern s32 D_80076680;
extern s32 D_8007E784;
extern u8 D_8006B47A;
extern s32 D_80076684;
extern u8 D_8006EBC8[];
void func_8001B5A0(void);
void func_8004582C(s32);
void func_80045F14(s32, void *, s32);
void func_80044EE0(s32);
typedef struct {
    u8 pad0[0x2352];
    s16 unk2352;
    u8 pad2354[0x37C8 - 0x2354];
    s32 unk37C8;
    s32 unk37CC;
} G8001B638;
extern G8001B638 D_8006EBC8_g asm("D_8006EBC8");
void func_8001B638(void) {
    func_8001B5A0();
    func_8004582C(5);
    func_80045F14(0x71E, D_80072580, 0);
    func_80044EE0(0);
    D_8007E7B0 = 1;
    D_8007E6A8 = -1;
    D_8006417C = 0;
    D_8007E6E8 = 0;
    D_800724D8 = 0;
    D_8007E7A8 = 0;
    D_8007E7B8 = 0;
    D_8007252C = 0;
    D_8007E6AC = 0;
    D_8007E7AA = 0;
    D_8007E6E4 = 0;
    D_8007251C = 0;
    D_8007E6CC = 0;
    D_8007E7A4 = 0;
    D_80076690 = 0;
    D_8006EBC8_g.unk37CC = 0;
    D_8006EBC8_g.unk37C8 = 0;
    D_8006EBC8_g.unk2352 = D_8006B47A - 1;
    D_800724D9 = 0;
    D_800724E5 = 0;
    D_8007E7B9 = 0;
    D_800724FC = 0;
    D_8007E7AC = 0;
    D_8007257C = 0;
    D_8007E6A0 = 0;
    D_80072570 = 0xFF;
    D_8007E774 = -1;
    D_8007E6B8 = -1;
    D_80076680 = -1;
    D_8007E784 = -1;
    D_80076684 = 0;
}

void func_8004582C(s32);
s32 func_8003D9E0(void);
s32 func_80044924(s32);
s32 func_8001B788(s32 arg0) {
    s32 temp;
    func_8004582C(10);
    temp = func_8003D9E0();
    return func_80044924(arg0 * 2 + 3) + 0xE100 >= temp;
}

void func_8001B7D4(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    if (arg0 < 8) {
        *arg1 = (u32)(*arg1 * 55) >> 6;
        *arg2 = (u32)(*arg2 * 55) >> 6;
        *arg3 = (u32)(*arg3 * 55) >> 6;
    }
}

s32 func_80044DD4(void);
u8 *func_800479AC(void);
void func_8004ACA0(u8 *, s32, s32);
u16 func_80047E18(u8 *);
s32 func_8001B848(void) {
    s32 busy;
    u8 *p;
    while (1) {
        busy = func_80044DD4();
        p = func_800479AC();
        if (p == NULL) {
            break;
        }
        func_8004ACA0(p, 0x800, 1);
        func_80047E18(p);
    }
    if (busy != 0) {
        return -1;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/main", D_800623EC);

INCLUDE_RODATA("asm/nonmatchings/game/main", D_800623F8);

INCLUDE_RODATA("asm/nonmatchings/game/main", D_80062400);

typedef struct { u8 b[0x4000]; } Bk_hB8B0;
typedef struct { u8 p[0x56]; s16 h56; } Sg_hB8B0;
extern void func_8004582C_hB8B0(s32) asm("func_8004582C");
extern s32 D_8007E784_hB8B0 asm("D_8007E784");
extern void func_8001B0F8_hB8B0(s32) asm("func_8001B0F8");
extern s32 D_8007257C_hB8B0 asm("D_8007257C");
extern Bk_hB8B0 *func_8003D8F4_hB8B0(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_8007E774_hB8B0 asm("D_8007E774");
extern Bk_hB8B0 *D_8007E6A4_hB8B0 asm("D_8007E6A4");
extern void func_80045F14_hB8B0(s32, Bk_hB8B0 *, s32) asm("func_80045F14");
extern s32 D_8007E6BC_hB8B0 asm("D_8007E6BC");
extern s32 D_80076690_hB8B0 asm("D_80076690");
extern void func_8004A87C_hB8B0(s32, s32, s32) asm("func_8004A87C");
extern void func_8004A058_hB8B0(s32) asm("func_8004A058");
extern s32 D_80076684_hB8B0 asm("D_80076684");
extern s32 func_80044EE0_hB8B0(s32) asm("func_80044EE0");
extern void func_8004AC80_hB8B0(void) asm("func_8004AC80");
extern Bk_hB8B0 *func_80048B44_hB8B0(s32, s32) asm("func_80048B44");
extern s32 D_8007E6B8_hB8B0 asm("D_8007E6B8");
extern Bk_hB8B0 *D_8007668C_hB8B0 asm("D_8007668C");
extern s32 func_8001B848_hB8B0(void) asm("func_8001B848");
extern s32 func_8004AC70_hB8B0(void) asm("func_8004AC70");
extern Bk_hB8B0 D_80072680_hB8B0 asm("D_80072680");
extern s32 func_8004A030_hB8B0(Bk_hB8B0 *) asm("func_8004A030");
extern s32 D_80076688_hB8B0 asm("D_80076688");
extern u8 D_8007E7B9_hB8B0 asm("D_8007E7B9");
extern void func_8004A8B4_hB8B0(s32, s32, s32, s32) asm("func_8004A8B4");
extern u8 D_800724D9_hB8B0 asm("D_800724D9");
extern void func_8004A4AC_hB8B0(s32) asm("func_8004A4AC");
extern s32 D_800724E0_hB8B0 asm("D_800724E0");
extern Sg_hB8B0 *D_8008BE50_hB8B0 asm("D_8008BE50");
extern s32 func_80044924_hB8B0(s32) asm("func_80044924");
extern void func_8004AC00_hB8B0(Bk_hB8B0 *, s32) asm("func_8004AC00");
extern void func_8001B11C_hB8B0(s32) asm("func_8001B11C");
extern s16 D_1F800010_hB8B0 asm("D_1F800010");
extern void func_8003D504_hB8B0(Bk_hB8B0 *) asm("func_8003D504");
s32 func_8001B8B0(s32 a) {
    func_8004582C_hB8B0(0xA);
    if (D_8007E784_hB8B0 != -1) {
        func_8001B0F8_hB8B0(0);
    }
    if (D_8007257C_hB8B0 != 0) {
        switch (D_8007E784_hB8B0) {
        case 0:
            D_8007E6A4_hB8B0 = func_8003D8F4_hB8B0(0x4000, 1, 2);
            func_80045F14_hB8B0(D_8007E774_hB8B0 * 2 + 2, D_8007E6A4_hB8B0, 0);
            if (D_8007E6BC_hB8B0 != 0) {
                if (a != 0) {
                    D_80076690_hB8B0 = 8;
                }
                func_8004A87C_hB8B0(0, D_80076690_hB8B0, 0);
                D_8007E784_hB8B0++;
            } else {
                D_8007E784_hB8B0 = 2;
            }
            return -1;
        case 1:
            D_80076690_hB8B0 -= D_1F800010_hB8B0;
            if (D_80076690_hB8B0 < 0) {
                func_8004A058_hB8B0(D_80076684_hB8B0);
                D_8007E784_hB8B0++;
            }
            return -1;
        case 2:
            if (func_80044EE0_hB8B0(1) != 0) {
                return -1;
            }
            func_8004AC80_hB8B0();
            D_8007668C_hB8B0 = func_80048B44_hB8B0(0x10, 1);
            func_80045F14_hB8B0(D_8007E6B8_hB8B0 * 2 + 3, D_8007668C_hB8B0, 0x100);
            D_8007E784_hB8B0++;
            return -1;
        case 3:
            if (func_8001B848_hB8B0() == -1) {
                return -1;
            }
            D_8007E784_hB8B0++;
            return -1;
        case 4:
            if (func_80044EE0_hB8B0(1) != 0) {
                return -1;
            }
            if (func_8004AC70_hB8B0() != 0) {
                return -1;
            }
            func_8003D504_hB8B0(D_8007668C_hB8B0);
            D_80072680_hB8B0 = *D_8007E6A4_hB8B0;
            func_8003D504_hB8B0(D_8007E6A4_hB8B0);
            D_80076684_hB8B0 = func_8004A030_hB8B0(&D_80072680_hB8B0);
            func_8004A8B4_hB8B0(0, D_8007E7B9_hB8B0 << 5, 0, D_80076688_hB8B0);
            if (D_800724D9_hB8B0 != 0) {
                func_8004A4AC_hB8B0(1);
            }
            D_8007E784_hB8B0 = 5;
            D_800724E0_hB8B0 = D_8007E7B9_hB8B0 << 5;
            if (a != 0) {
                return 0;
            }
            return -1;
        case 5:
            if (D_800724E0_hB8B0 > 0 && D_8008BE50_hB8B0->h56 < D_80076688_hB8B0) {
                D_800724E0_hB8B0--;
            } else {
                D_8007E7B9_hB8B0 = 0;
                D_8007257C_hB8B0 = 0;
                D_8007E784_hB8B0 = -1;
            }
            return -1;
        case -1:
            func_8001B11C_hB8B0(0);
            break;
        }
    } else {
        __asm__(".section .rodata\n.word 0\n.section .text"); /* FAKE: alignment word between the jump tables */
        switch (D_8007E784_hB8B0) {
        case 0:
            D_8007668C_hB8B0 = func_8003D8F4_hB8B0(func_80044924_hB8B0(D_8007E6B8_hB8B0 * 2 + 3), 1, 2);
            func_80045F14_hB8B0(D_8007E6B8_hB8B0 * 2 + 3, D_8007668C_hB8B0, 0);
            D_8007E784_hB8B0++;
            return -1;
        case 1:
            if (func_80044EE0_hB8B0(1) != 0) {
                return -1;
            }
            D_8007E6A4_hB8B0 = func_8003D8F4_hB8B0(0x4000, 1, 2);
            func_80045F14_hB8B0(D_8007E774_hB8B0 * 2 + 2, D_8007E6A4_hB8B0, 0);
            D_8007E784_hB8B0++;
            return -1;
        case 2:
            if (func_80044EE0_hB8B0(1) != 0) {
                return -1;
            }
            if (D_8007E6BC_hB8B0 != 0) {
                func_8004A87C_hB8B0(0, 0x20, 0);
                D_8007E784_hB8B0++;
            } else {
                func_8004AC00_hB8B0(D_8007668C_hB8B0, 0);
                D_8007E784_hB8B0 = 4;
            }
            return -1;
        case 3:
            D_80076690_hB8B0 -= D_1F800010_hB8B0;
            if (D_80076690_hB8B0 < 0) {
                func_8004A058_hB8B0(D_80076684_hB8B0);
                func_8004AC00_hB8B0(D_8007668C_hB8B0, 0);
                D_8007E784_hB8B0++;
            }
            return -1;
        case 4:
            if (func_8004AC70_hB8B0() != 0) {
                return -1;
            }
            func_8003D504_hB8B0(D_8007668C_hB8B0);
            D_80072680_hB8B0 = *D_8007E6A4_hB8B0;
            func_8003D504_hB8B0(D_8007E6A4_hB8B0);
            D_80076684_hB8B0 = func_8004A030_hB8B0(&D_80072680_hB8B0);
            func_8004A8B4_hB8B0(0, D_8007E7B9_hB8B0 << 5, 0, D_80076688_hB8B0);
            D_8007E784_hB8B0 = 5;
            D_800724E0_hB8B0 = D_8007E7B9_hB8B0 << 5;
            return -1;
        case 5:
            if (D_800724E0_hB8B0 > 0 && D_8008BE50_hB8B0->h56 < D_80076688_hB8B0) {
                D_800724E0_hB8B0--;
            } else {
                D_8007E7B9_hB8B0 = 0;
                D_8007257C_hB8B0 = 0;
                D_8007E784_hB8B0 = -1;
            }
            return -1;
        case -1:
            func_8001B11C_hB8B0(0);
            break;
        }
    }
    return 0;
}

extern s32 D_80076688;
s32 func_8001BF94(s32, s32, s32);
void func_8001BF48(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_80076688 = arg3;
    func_8001BF94(arg0, arg1, arg2);
}

void func_8001BF6C(s32 arg0, s32 arg1, s32 arg2) {
    D_80076688 = 0x7F;
    func_8001BF94(arg0, arg1, arg2);
}

extern s32 D_8007E774;
extern s32 D_80076684;
extern s32 D_8007E6B8;
extern s32 D_8007E784;
extern s32 D_80076680;
extern s32 D_80076688;
extern s32 D_8007E6BC;
extern s32 D_80076690;
extern u8 D_800724D9;

s32 func_8001BF94(s32 arg0, s32 arg1, s32 arg2) {
    s32 id;
    if (arg0 == 0xFF) {
        if (D_8007E774 != -1) {
            func_8004A058(D_80076684);
        }
        D_8007E6B8 = -1;
        D_8007E784 = -1;
        D_8007E774 = -1;
        D_80076680 = -1;
        return 0;
    }
    id = arg0;
    if (D_8007E784 != -1) {
        return -1;
    }
    if (D_80076680 == arg0) {
        func_8004A848(0, D_80076688);
        return 0;
    }
    D_80076680 = arg0;
    if (D_8007E774 != -1) {
        D_8007E6BC = 1;
    } else {
        D_8007E6BC = 0;
    }
    D_8007E774 = id;
    D_8007E6B8 = arg0;
    D_8007E784 = 0;
    D_80076690 = 0x10;
    D_800724D9 = 0;
    return 0;
}

typedef struct { u8 pad[0x2DD8]; s32 bits[2]; } S1C09C;
extern S1C09C D_8006EBC8_s asm("D_8006EBC8");
s32 func_8001C09C(s32 arg0) {
    if (arg0 < 0x2C) { S1C09C *p = &D_8006EBC8_s; s32 *w = &p->bits[arg0 >> 5]; s32 m = 1 << (arg0 & 0x1F); if (*w & m) return 0; } return -1;
}

extern u8 D_80062444[];
extern u8 D_80062468[];
void func_80019550();
void func_80019510();
void func_8001C0E4(void) {
    func_8001A0E0(D_80062444, (u8 *)func_80019550, 9);
    func_8001A0E0(D_80062468, (u8 *)func_80019510, 8);
}

void InitCARD(s32);
void func_800190E4(void);
void func_80018D34(void);
void ChangeClearPAD(s32);
void func_8001C12C(void) {
    InitCARD(0);
    func_800190E4();
    func_80018D34();
    ChangeClearPAD(0);
}

void func_8001C164(void) {
    ChangeClearPAD(0);
}

void func_8001C184(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, s32 arg4, s32 arg5) {
    arg0[0] = (arg1[0] * ((arg2[0] * arg4 + arg3[0] * arg5) >> 12)) >> 7;
    arg0[1] = (arg1[1] * ((arg2[1] * arg4 + arg3[1] * arg5) >> 12)) >> 7;
    arg0[2] = (arg1[2] * ((arg2[2] * arg4 + arg3[2] * arg5) >> 12)) >> 7;
}

void func_8001C244(u8 *arg0, u8 *arg1, u8 *arg2) {
    arg0[0] = (arg1[0] * arg2[0]) >> 7;
    arg0[1] = (arg1[1] * arg2[1]) >> 7;
    arg0[2] = (arg1[2] * arg2[2]) >> 7;
}

void func_8001C29C(u8 *arg0, u8 *arg1, u8 *arg2) {
    s32 r = (arg1[0] * arg2[0]) >> 7;
    s32 g = (arg1[1] * arg2[1]) >> 7;
    s32 b = (arg1[2] * arg2[2]) >> 7;
    if (r >= 0x100) {
        r = 0xFF;
    }
    if (g >= 0x100) {
        g = 0xFF;
    }
    if (b >= 0x100) {
        b = 0xFF;
    }
    arg0[0] = r;
    arg0[1] = g;
    arg0[2] = b;
}

void f_ApplyRotMatrix_a(void *, s32 *) asm("ApplyRotMatrix");
void f_VectorNormal_a(s32 *, s32 *) asm("VectorNormal");
void f_1C31C_def(u16 *, void *) asm("func_8001C31C");
void f_1C31C_def(u16 *arg0, void *arg1) {
    s32 v[4];
    f_ApplyRotMatrix_a(arg1, v);
    f_VectorNormal_a(v, v);
    v[1] >>= 6;
    v[0] >>= 6;
    *arg0 = ((*(u16 *)&v[1] + 0xC0) << 8) | (*(u16 *)&v[0] + 0x40);
}

typedef struct { s16 x, y, z, w; } Sv_hC388;
extern void func_8001C388_hC388(s32, s32, s32, s32) asm("func_8001C388");
extern Sv_hC388 *D_8007E874_hC388 asm("D_8007E874");
extern Sv_hC388 *D_8007E878_hC388 asm("D_8007E878");
extern Sv_hC388 *D_800A123C_hC388 asm("D_800A123C");
extern Sv_hC388 *D_800A1240_hC388 asm("D_800A1240");
extern Sv_hC388 *D_8007E884_hC388 asm("D_8007E884");
extern Sv_hC388 *D_8007E830_hC388 asm("D_8007E830");
extern void LoadAverageShort12_hC388(Sv_hC388 *, Sv_hC388 *, s32, s32, Sv_hC388 *) asm("LoadAverageShort12");
void func_8001C388_hC388(s32 n, s32 a1, s32 t, s32 fl) {
    s32 i;
    Sv_hC388 *a, *b, *c;
    s32 q, r;
    s32 unused[2];

    a = D_8007E874_hC388;
    b = D_8007E878_hC388;
    c = D_800A123C_hC388;
    D_8007E874_hC388 = c;
    q = 0x1000 - t;
    r = t;
    for (i = 0; i < n; i++) {
        LoadAverageShort12_hC388(a, b, q, r, c);
        a++;
        b++;
        c++;
    }
    c = D_800A1240_hC388;
    if (fl & 0xC) {
        a = D_8007E884_hC388;
        b = D_8007E830_hC388;
        D_8007E884_hC388 = c;
        for (i = 0; i < n; i++) {
            LoadAverageShort12_hC388(a, b, q, r, c);
            a++;
            b++;
            c++;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/main", D_80062444);

INCLUDE_RODATA("asm/nonmatchings/game/main", D_80062468);

typedef struct {
    u16 type;
    u16 id;
    s32 data;
} E4A0;
typedef struct {
    s32 n;
    E4A0 e[1];
} L4A0;
typedef struct {
    L4A0 *u0;
    s32 u4;
    s32 u8;
    u8 padC[4];
    s32 u10;
    u16 u14;
    u16 u16;
    u8 pad18[4];
    u8 u1C;
    u8 u1D;
    u8 u1E;
    u8 pad1F[7];
    s16 u26;
} O4A0;
extern u32 D_80064190;
extern s32 D_80064194;
extern s32 D_8007E858;
extern s32 D_8007E85C;
extern s32 D_8007E860;
extern s32 D_8007E864;
extern s32 D_8007E868;
extern s32 D_8007E874;
extern s32 D_8007E878;
extern s32 D_800A120C;
extern s32 D_8007E834;
extern s32 D_8007E828;
extern s32 D_8007E830;
extern s32 D_8007E880;
extern s32 D_8007E884;
void func_80090D64(O4A0 *, s32);
void func_80090608(O4A0 *, s32);
void func_8001C388(u16, u16, s16, u32);
void func_8001C918(u16, s32, s32, u8, u8, s32, s32, s32, s16);
void func_8001CF00(u16, s32, s32, u8, u8, s32, s32, s32, s16);
void func_8001D558(u16, s32, s32, s32, u16, u8, s32, s32, s32, s16);
void func_8001DCC4(u16, s32, s32, s32, u16, u8, s32, s32, s32, s16);
void func_8001E55C(u16, s32, s32, s32, s32, s16);
void func_8001EA4C(u16, s32, s32, s32, s32, s16);
void func_8001EFA8(u16, s32, s32, s32, s32, s16);
void func_8001F274(u16, s32, s32, s32, s32, s32, s16);
void func_8001F958(u16, s32, s32, s32, s32, s32, s16);
void func_8001C4A0(u32 flags, O4A0 *a, O4A0 *b, s16 t, s32 p4, u16 p5, s16 p6, s32 p7, s32 p8) {
    s32 *pa;
    s32 *pb;
    u16 c;
    s32 col;
    u32 t5;
    u32 tmp;
    s32 n;
    pa = (s32 *)a->u0;
    D_80064190 = flags;
    pb = pa;
    if (flags & 2) {
        pb = (s32 *)b->u0;
    }
    t5 = p5 & 0x7F;
    c = t5;
    p6 &= 0x7F;
    if (t > 0x1000) {
        t = 0x1000;
    }
    D_8007E858 = 0x1000 - t;
    D_8007E85C = t;
    D_8007E860 = t5;
    D_8007E864 = p6;
    D_8007E868 = a->u26;
    tmp = a->u1C | (a->u1D << 8) | (a->u1E << 16);
    D_8007E874 = a->u4;
    D_8007E878 = b->u4;
    D_800A120C = 6;
    D_8007E834 = tmp;
    col = tmp;
    if (flags & 0xC) {
        if (a->u10 == 0) {
            func_80090D64(a, 0);
        }
        if (a->u8 == 0) {
            func_80090608(a, 0);
        }
    }
    if ((D_80064190 & 2) && b != NULL && (D_80064190 & 0xC)) {
        if (b->u10 == 0) {
            func_80090D64(b, 0);
        }
        if (b->u8 == 0) {
            func_80090608(b, 0);
        }
        D_8007E828 = b->u10;
        D_8007E830 = b->u8;
    }
    D_8007E880 = a->u10;
    D_8007E884 = a->u8;
    D_8007E828 = b->u10;
    D_8007E830 = b->u8;
    if (D_80064190 & 2) {
        func_8001C388(a->u14, a->u16, t, D_80064190);
    }
    D_80064194 = 0;
    n = *pa++;
    pb++;
    for (; n != 0; pa += 2, n--, pb += 2) {
        switch (((E4A0 *)pa)->type) {
        case 0x24:
            func_8001C918(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, p4, c, p6, p7, p8, col, t);
            break;
        case 0x2C:
            func_8001CF00(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, p4, c, p6, p7, p8, col, t);
            break;
        case 0x20:
            func_8001E55C(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, p4, p8, col, t);
            break;
        case 0x28:
            func_8001EA4C(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, p4, p8, col, t);
            break;
        case 0x30:
            func_8001F274(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, pb[1], p4, p8, col, t);
            break;
        case 0x38:
            if (D_80064190 & 0x400) {
                func_8001EFA8(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, p4, p8, col, t);
            } else {
                func_8001F958(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, pb[1], p4, p8, col, t);
            }
            break;
        case 0x34:
            func_8001D558(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, pb[1], p4, c, p6, p7, p8, col, t);
            break;
        case 0x3C:
            func_8001DCC4(((E4A0 *)pa)->id, ((E4A0 *)pa)->data, pb[1], p4, c, p6, p7, p8, col, t);
            break;
        }
    }
}

typedef struct {
    u8 col[4];
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 i0;
    u16 i1;
    u16 i2;
} F918;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad;
} FT3_918;
typedef struct {
    u32 tag;
    u32 code[2];
} DRM_918;
typedef struct { s16 x, y, w, h; } RECT_918;
extern s32 D_1F80000C;
extern s32 D_1F800014;
extern s32 D_800A1204;
extern s32 D_8007E86C;
extern s32 D_80064194;
extern s32 D_8007E868;
extern s32 D_8007E874;
extern s32 D_8007E880;
extern s32 D_8007E884;
extern u32 D_80064190;
void PushMatrix(void);
void PopMatrix(void);
void SetRotMatrix(s32);
void func_8001C31C(u8 *, s32);
void func_8001C244(u8 *, u8 *, u8 *);
void DpqColor(u8 *, s32, u8 *);
void ColorMatCol(s32, u8 *, u8 *, s32);
void NormalColorCol(s32, u8 *, u8 *);
void func_80011474(void *, s32);
void AddPrim(void *, void *);
void *memset(void *, s32, s32);
#define gte_ldv3_918(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_918() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_918() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_918() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_918(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_918(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_918(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_918(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_ft3_918(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define TW_918(r) (0xE2000000 | (((r)->y & 0xFF) >> 3) << 15 | (((r)->x & 0xFF) >> 3) << 10 | ((~((r)->h - 1) & 0xFF) >> 3) << 5 | ((~((r)->w - 1) & 0xFF) >> 3))
#define F ((F918 *)data)
#define P ((FT3_918 *)pp)
void func_8001C918(u16 n, s32 data, s32 ot, u8 du, u8 dv, s32 tw, s32 abr, s32 col, s16 t) {
    u8 c[4];
    RECT_918 r;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    s32 zofs;
    s32 nrm;
    u32 flags;
    u8 *pp;
    FT3_918 *q;
    DRM_918 *d;
    DRM_918 *d2;
    s32 v;
    u32 i;

    zofs = D_8007E868;
    nrm = D_8007E884;
    flags = D_80064190;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    if ((u32)(D_1F800014 + n * 56) > (u32)D_1F80000C) {
        return;
    }
    abr <<= 5;
    pp = (u8 *)D_1F800014;
    i = n;
    while (i != 0) {
        v = D_8007E874;
        gte_ldv3_918(v + F->i1 * 8, v + F->i2 * 8, v + F->i0 * 8);
        gte_rtpt_918();
        gte_stflg_918(&flg);
        gte_nclip_918();
        gte_stopz_918(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_stsxy3_ft3_918(pp);
        if (flags & 0x40) {
            if (P->x0 < 0 && P->x1 < 0 && P->x2 < 0) {
                goto next;
            }
            if (P->y0 < 0 && P->y1 < 0 && P->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&P->u1 = F->uv1;
        *(u32 *)&P->u0 = F->uv0;
        *(u16 *)&P->u2 = F->uv2;
        gte_avsz3_918();
        gte_stotz_918(&z);
        z = (z >> D_800A1204) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        if (flags & 4) {
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            func_8001C31C(&P->u0, nrm + F->i1 * 8);
            func_8001C31C(&P->u1, nrm + F->i2 * 8);
            func_8001C31C(&P->u2, nrm + F->i0 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix();
        }
        P->tpage = (P->tpage & 0xFF9F) | abr;
        func_8001C244(c, (u8 *)&col, F->col);
        if (flags & 0x200) {
            gte_stdp_918(&dp);
            DpqColor(c, dp, c);
        }
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol(D_8007E880 + D_80064194 * 8, c, &P->r0, 4);
            } else {
                NormalColorCol(D_8007E880 + D_80064194 * 8, c, &P->r0);
            }
        } else {
            *(u32 *)&P->r0 = *(u32 *)c;
        }
        pp[3] = 7;
        P->code = 0x24;
        if (semi) {
            func_80011474(pp, 1);
        }
        if (flags & 1) {
            P->v0 += dv;
            P->v1 += dv;
            P->v2 += dv;
            P->u0 += du;
            P->u1 += du;
            P->u2 += du;
            q = (FT3_918 *)pp;
            pp += sizeof(FT3_918);
            d = (DRM_918 *)pp;
            pp += sizeof(DRM_918);
            memset(&r, 0, 8);
            ((u8 *)d)[3] = 2;
            d->code[0] = TW_918(&r);
            d->code[1] = 0;
            AddPrim((s32 *)ot + z, d);
            AddPrim((s32 *)ot + z, q);
            d2 = (DRM_918 *)pp;
            pp += sizeof(DRM_918);
            ((u8 *)d2)[3] = 2;
            d2->code[0] = tw ? TW_918((RECT_918 *)tw) : 0;
            d2->code[1] = 0;
            AddPrim((s32 *)ot + z, d2);
        } else {
            AddPrim((s32 *)ot + z, pp);
            pp += sizeof(FT3_918);
        }
    next:
        i--;
        D_80064194++;
        data += sizeof(F918);
    }
    D_1F800014 = (s32)pp;
}
#undef P
#undef F

#define gte_ldv3_hCF00(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hCF00() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hCF00(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hCF00() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hCF00(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_hCF00(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hCF00() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hCF00(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_hCF00(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_hCF00() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_hCF00(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hCF00(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hCF00;
typedef struct { s32 x, y, z, w; } Vc_hCF00;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hCF00;
typedef struct { u8 r, g, b, c; } Col_hCF00;
typedef struct { u8 col[4]; u32 uv0, uv1; u16 uv2, uv3, i0, i1, i2, i3; } F_hCF00;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_hCF00;
typedef struct { u32 tag, c0, c1; } DR_hCF00;
typedef struct { u32 addr : 24, len : 8; } Tg_hCF00;
extern s32 D_1F80000C_hCF00 asm("D_1F80000C");
extern s32 D_1F800014_hCF00 asm("D_1F800014");
extern s32 D_800A1204_hCF00 asm("D_800A1204");
extern s32 D_8007E86C_hCF00 asm("D_8007E86C");
extern s32 D_80064194_hCF00 asm("D_80064194");
extern s32 D_8007E868_hCF00 asm("D_8007E868");
extern s32 D_8007E874_hCF00 asm("D_8007E874");
extern s32 D_8007E880_hCF00 asm("D_8007E880");
extern s32 D_8007E884_hCF00 asm("D_8007E884");
extern u32 D_80064190_hCF00 asm("D_80064190");
extern Col_hCF00 D_800624F0_hCF00 asm("D_800624F0");
extern void PushMatrix_hCF00(void) asm("PushMatrix");
extern void PopMatrix_hCF00(void) asm("PopMatrix");
extern void SetRotMatrix_hCF00(s32) asm("SetRotMatrix");
extern void func_8001C31C_hCF00(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hCF00(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C29C_hCF00(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hCF00(u8 *, s32, u8 *) asm("DpqColor");
extern void ColorMatCol_hCF00(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hCF00(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hCF00(void *, s32) asm("func_80011474");
extern void AddPrim_hCF00(void *, void *) asm("AddPrim");
extern void * memset_hCF00(void *, s32, s32) asm("memset");
extern void SetTexWindow_hCF00(void *, void *) asm("SetTexWindow");
#define F ((F_hCF00 *)data)
#define P ((FT4_hCF00 *)pp)
void func_8001CF00(u16 n, s32 data, s32 ot, u8 du, u8 dv, s32 tw, s32 abr, s32 col, s16 t) {
    u8 c[4];
    Sv_hCF00 r;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    u32 i;
    s32 zofs;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    FT4_hCF00 *q;
    DR_hCF00 *d;
    DR_hCF00 *d2;

    zofs = D_8007E868_hCF00;
    nrm = D_8007E884_hCF00;
    flags = D_80064190_hCF00;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    if ((u32)(D_1F800014_hCF00 + n * 64) > (u32)D_1F80000C_hCF00) {
        return;
    }
    abr <<= 5;
    pp = (u8 *)D_1F800014_hCF00;
    i = n;
    while (i != 0) {
        gte_ldv3_hCF00(D_8007E874_hCF00 + F->i0 * 8, D_8007E874_hCF00 + F->i1 * 8, D_8007E874_hCF00 + F->i2 * 8);
        gte_rtpt_hCF00();
        gte_stflg_hCF00(&flg);
        gte_nclip_hCF00();
        gte_stopz_hCF00(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_stsxy3_g3_hCF00(pp);
        if (flags & 0x40) {
            if (P->x0 < 0 && P->x1 < 0 && P->x2 < 0 && P->x3) {
                goto next;
            }
            if (P->y0 < 0 && P->y1 < 0 && P->y2 < 0 && P->x3) {
                goto next;
            }
        }
        *(u32 *)&P->u1 = F->uv1;
        *(u32 *)&P->u0 = F->uv0;
        *(u16 *)&P->u2 = F->uv2;
        *(u16 *)&P->u3 = F->uv3;
        gte_avsz3_hCF00();
        gte_stotz_hCF00(&z);
        z = (z >> D_800A1204_hCF00) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        gte_ldv0_hCF00(D_8007E874_hCF00 + F->i3 * 8);
        gte_rtps_hCF00();
        gte_stsxy_hCF00(pp + 0x20);
        if (flags & 4) {
            PushMatrix_hCF00();
            SetRotMatrix_hCF00(D_8007E86C_hCF00);
            func_8001C31C_hCF00(&P->u0, nrm + F->i0 * 8);
            func_8001C31C_hCF00(&P->u1, nrm + F->i1 * 8);
            func_8001C31C_hCF00(&P->u2, nrm + F->i2 * 8);
            func_8001C31C_hCF00(&P->u3, nrm + F->i3 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hCF00();
        }
        P->tpage = (P->tpage & 0xFF9F) | abr;
        func_8001C244_hCF00(c, (u8 *)&col, F->col);
        if (flags & 0x200) {
            gte_stdp_hCF00(&dp);
            DpqColor_hCF00(c, dp, c);
        }
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hCF00(D_8007E880_hCF00 + D_80064194_hCF00 * 8, c, &P->r0, 4);
            } else {
                NormalColorCol_hCF00(D_8007E880_hCF00 + D_80064194_hCF00 * 8, c, &P->r0);
            }
        } else {
            *(u32 *)&P->r0 = *(u32 *)c;
        }
        pp[3] = 9;
        P->code = 0x2C;
        if (semi) {
            func_80011474_hCF00(pp, 1);
        }
        if (flags & 1) {
            P->v0 += dv;
            P->v1 += dv;
            P->v2 += dv;
            P->v3 += dv;
            P->u0 += du;
            P->u1 += du;
            P->u2 += du;
            P->u3 += du;
            q = (FT4_hCF00 *)pp;
            pp += sizeof(FT4_hCF00);
            d = (DR_hCF00 *)pp;
            pp += sizeof(DR_hCF00);
            memset_hCF00(&r, 0, 8);
            SetTexWindow_hCF00(d, &r);
            ((Tg_hCF00 *)d)->addr = ((Tg_hCF00 *)((u32 *)ot + z))->addr;
            ((Tg_hCF00 *)((u32 *)ot + z))->addr = (u32)d;
            ((Tg_hCF00 *)q)->addr = ((Tg_hCF00 *)((u32 *)ot + z))->addr;
            ((Tg_hCF00 *)((u32 *)ot + z))->addr = (u32)q;
            d2 = (DR_hCF00 *)pp;
            pp += sizeof(DR_hCF00);
            SetTexWindow_hCF00(d2, (void *)tw);
            ((Tg_hCF00 *)d2)->addr = ((Tg_hCF00 *)((u32 *)ot + z))->addr;
            ((Tg_hCF00 *)((u32 *)ot + z))->addr = (u32)d2;
        } else {
            AddPrim_hCF00((s32 *)ot + z, pp);
            pp += sizeof(FT4_hCF00);
        }
    next:
        i--;
        { s32 y; __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */ }
        D_80064194_hCF00++;
        data += sizeof(F_hCF00);
    }
    D_1F800014_hCF00 = (s32)pp;
}
#undef P
#undef F

#define gte_ldv3_hD558(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hD558() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hD558(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hD558() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hD558(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_hD558(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hD558() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hD558(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hD558(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_hD558;
typedef struct { s16 x, y, w, h; } RECT_hD558;
typedef struct { u8 c0[4], c1[4], c2[4]; u32 uv0, uv1; u16 uv2, i0, i1, i2; } F_hD558;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; } GT_hD558;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; u8 r2, g2, b2, p2; s16 x2, y2; } G_hD558;
typedef struct { u32 tag, c0, c1; } DR_hD558;
typedef struct { u32 addr : 24, len : 8; } Tg_hD558;
extern s32 D_1F80000C_hD558 asm("D_1F80000C");
extern s32 D_1F800014_hD558 asm("D_1F800014");
extern s32 D_800A1204_hD558 asm("D_800A1204");
extern s32 D_8007E86C_hD558 asm("D_8007E86C");
extern s32 D_80064194_hD558 asm("D_80064194");
extern s32 D_8007E868_hD558 asm("D_8007E868");
extern s32 D_8007E874_hD558 asm("D_8007E874");
extern s32 D_8007E884_hD558 asm("D_8007E884");
extern u32 D_80064190_hD558 asm("D_80064190");
extern Col_hD558 D_800624F0_hD558 asm("D_800624F0");
extern void PushMatrix_hD558(void) asm("PushMatrix");
extern void PopMatrix_hD558(void) asm("PopMatrix");
extern void SetRotMatrix_hD558(s32) asm("SetRotMatrix");
extern void func_8001C31C_hD558(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hD558(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C184_hD558(u8 *, u8 *, u8 *, u8 *, s32, s32) asm("func_8001C184");
extern void func_8001C29C_hD558(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hD558(u8 *, s32, u8 *) asm("DpqColor");
extern void DpqColor3_hD558(u8 *, u8 *, u8 *, s32, u8 *, u8 *, u8 *) asm("DpqColor3");
extern void ColorMatCol_hD558(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hD558(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hD558(void *, s32) asm("func_80011474");
extern void AddPrim_hD558(void *, void *) asm("AddPrim");
extern void * memset_hD558(void *, s32, s32) asm("memset");
extern void SetTexWindow_hD558(void *, void *) asm("SetTexWindow");
#define TW_hD558(r) (0xE2000000 | (((r)->y & 0xFF) >> 3) << 15 | (((r)->x & 0xFF) >> 3) << 10 | ((~((r)->h - 1) & 0xFF) >> 3) << 5 | ((~((r)->w - 1) & 0xFF) >> 3))
#define F ((F_hD558 *)data)
#define D ((F_hD558 *)data2)
#define P ((GT_hD558 *)pp)
#define Q ((G_hD558 *)pp)
extern void func_8001D558_hD558(u16 n, s32 data, s32 data2, s32 ot, u8 du, u8 dv, s32 tw, s32 abr, s32 col, s16 t) asm("func_8001D558");
void func_8001D558_hD558(u16 n, s32 data, s32 data2, s32 ot, u8 du, u8 dv, s32 tw, s32 abr, s32 col, s16 t) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[4];
    RECT_hD558 r;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    u32 i;
    s32 zofs;
    s32 t1;
    s32 t2;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    GT_hD558 *q;
    DR_hD558 *d;
    DR_hD558 *d2;

    zofs = D_8007E868_hD558;
    nrm = D_8007E884_hD558;
    flags = D_80064190_hD558;
    t1 = 0x1000 - t;
    t2 = t;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    abr <<= 5;
    if ((u32)(D_1F800014_hD558 + n * 64) > (u32)D_1F80000C_hD558) {
        return;
    }
    pp = (u8 *)D_1F800014_hD558;
    i = n;
    while (i != 0) {
        v = D_8007E874_hD558;
        gte_ldv3_hD558(v + F->i1 * 8, v + F->i2 * 8, v + F->i0 * 8);
        gte_rtpt_hD558();
        gte_stflg_hD558(&flg);
        gte_nclip_hD558();
        gte_stopz_hD558(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_stsxy3_gt3_hD558(pp);
        if (flags & 0x40) {
            if (P->x0 < 0 && P->x1 < 0 && P->x2 < 0) {
                goto next;
            }
            if (P->y0 < 0 && P->y1 < 0 && P->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&P->u1 = F->uv1;
        *(u32 *)&P->u0 = F->uv0;
        *(u16 *)&P->u2 = F->uv2;
        gte_avsz3_hD558();
        gte_stotz_hD558(&z);
        z = (z >> D_800A1204_hD558) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        if (flags & 4) {
{ s32 y; __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */ }
            PushMatrix_hD558();
            SetRotMatrix_hD558(D_8007E86C_hD558);
            func_8001C31C_hD558(&P->u0, nrm + F->i1 * 8);
            func_8001C31C_hD558(&P->u1, nrm + F->i2 * 8);
            func_8001C31C_hD558(&P->u2, nrm + F->i0 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hD558();
        }
        P->tpage = (P->tpage & 0xFF9F) | abr;
        if ((flags & 0x102) == 0x102) {
            func_8001C184_hD558(c0, (u8 *)&col, F->c0, D->c0, t1, t2);
            func_8001C184_hD558(c1, (u8 *)&col, F->c1, D->c1, t1, t2);
            func_8001C184_hD558(c2, (u8 *)&col, F->c2, D->c2, t1, t2);
        } else {
            func_8001C244_hD558(c0, (u8 *)&col, F->c0);
            func_8001C244_hD558(c1, (u8 *)&col, F->c1);
            func_8001C244_hD558(c2, (u8 *)&col, F->c2);
        }
        if (flags & 0x200) {
            gte_stdp_hD558(&dp);
            DpqColor3_hD558(c0, c1, c2, dp, c0, c1, c2);
        }
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hD558(nrm + F->i1 * 8, c0, &P->r0, 4);
                ColorMatCol_hD558(nrm + F->i2 * 8, c1, &P->r1, 4);
                ColorMatCol_hD558(nrm + F->i0 * 8, c2, &P->r2, 4);
            } else {
                NormalColorCol_hD558(nrm + F->i1 * 8, c0, &P->r0);
                NormalColorCol_hD558(nrm + F->i2 * 8, c1, &P->r1);
                NormalColorCol_hD558(nrm + F->i0 * 8, c2, &P->r2);
            }
        } else {
            *(u32 *)&P->r0 = *(u32 *)c0;
            *(u32 *)&P->r1 = *(u32 *)c1;
            *(u32 *)&P->r2 = *(u32 *)c2;
        }
        pp[3] = 9;
        P->code = 0x34;
        if (semi) {
            func_80011474_hD558(pp, 1);
        }
        if (flags & 1) {
            P->v0 += dv;
            P->v1 += dv;
            P->v2 += dv;
            P->u0 += du;
            P->u1 += du;
            P->u2 += du;
            q = (GT_hD558 *)pp;
            pp += sizeof(GT_hD558);
            d = (DR_hD558 *)pp;
            pp += sizeof(DR_hD558);
            memset_hD558(&r, 0, 8);
            ((u8 *)d)[3] = 2;
            d->c0 = TW_hD558(&r);
            d->c1 = 0;
            AddPrim_hD558((s32 *)ot + z, d);
            AddPrim_hD558((s32 *)ot + z, q);
            d2 = (DR_hD558 *)pp;
            pp += sizeof(DR_hD558);
            ((u8 *)d2)[3] = 2;
            d2->c0 = tw ? TW_hD558((RECT_hD558 *)tw) : 0;
            d2->c1 = 0;
            AddPrim_hD558((s32 *)ot + z, d2);
        } else {
            AddPrim_hD558((s32 *)ot + z, pp);
            pp += sizeof(GT_hD558);
        }
    next:
        i--;
        D_80064194_hD558++;
        data += sizeof(F_hD558);
        data2 += sizeof(F_hD558);
    }
    D_1F800014_hD558 = (s32)pp;
}
#undef P
#undef Q
#undef F
#undef D

#define gte_ldv3_hDCC4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hDCC4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hDCC4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hDCC4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hDCC4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_hDCC4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hDCC4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hDCC4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_hDCC4(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_hDCC4() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_hDCC4(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hDCC4(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_hDCC4;
typedef struct { s16 x, y, w, h; } RECT_hDCC4;
typedef struct { u8 c0[4], c1[4], c2[4], c3[4]; u32 uv0, uv1; u16 uv2, uv3, i0, i1, i2, i3; } F_hDCC4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } GT_hDCC4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; u8 r2, g2, b2, p2; s16 x2, y2; u8 r3, g3, b3, p3; s16 x3, y3; } G_hDCC4;
typedef struct { u32 tag, c0, c1; } DR_hDCC4;
typedef struct { u32 addr : 24, len : 8; } Tg_hDCC4;
extern s32 D_1F80000C_hDCC4 asm("D_1F80000C");
extern s32 D_1F800014_hDCC4 asm("D_1F800014");
extern s32 D_800A1204_hDCC4 asm("D_800A1204");
extern s32 D_8007E86C_hDCC4 asm("D_8007E86C");
extern s32 D_80064194_hDCC4 asm("D_80064194");
extern s32 D_8007E868_hDCC4 asm("D_8007E868");
extern s32 D_8007E874_hDCC4 asm("D_8007E874");
extern s32 D_8007E884_hDCC4 asm("D_8007E884");
extern u32 D_80064190_hDCC4 asm("D_80064190");
extern Col_hDCC4 D_800624F0_hDCC4 asm("D_800624F0");
extern void PushMatrix_hDCC4(void) asm("PushMatrix");
extern void PopMatrix_hDCC4(void) asm("PopMatrix");
extern void SetRotMatrix_hDCC4(s32) asm("SetRotMatrix");
extern void func_8001C31C_hDCC4(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hDCC4(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C184_hDCC4(u8 *, u8 *, u8 *, u8 *, s32, s32) asm("func_8001C184");
extern void func_8001C29C_hDCC4(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hDCC4(u8 *, s32, u8 *) asm("DpqColor");
extern void DpqColor3_hDCC4(u8 *, u8 *, u8 *, s32, u8 *, u8 *, u8 *) asm("DpqColor3");
extern void ColorMatCol_hDCC4(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hDCC4(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hDCC4(void *, s32) asm("func_80011474");
extern void AddPrim_hDCC4(void *, void *) asm("AddPrim");
extern void * memset_hDCC4(void *, s32, s32) asm("memset");
extern void SetTexWindow_hDCC4(void *, void *) asm("SetTexWindow");
#define TW_hDCC4(r) (0xE2000000 | (((r)->y & 0xFF) >> 3) << 15 | (((r)->x & 0xFF) >> 3) << 10 | ((~((r)->h - 1) & 0xFF) >> 3) << 5 | ((~((r)->w - 1) & 0xFF) >> 3))
#define F ((F_hDCC4 *)data)
#define D ((F_hDCC4 *)data2)
#define P ((GT_hDCC4 *)pp)
#define Q ((G_hDCC4 *)pp)
extern void func_8001DCC4_hDCC4(u16 n, s32 data, s32 data2, s32 ot, u8 du, u8 dv, s32 tw, s32 abr, s32 col, s16 t) asm("func_8001DCC4");
void func_8001DCC4_hDCC4(u16 n, s32 data, s32 data2, s32 ot, u8 du, u8 dv, s32 tw, s32 abr, s32 col, s16 t) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[4];
    u8 c3[4];
    RECT_hDCC4 r;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    u32 i;
    s32 zofs;
    s32 t1;
    s32 t2;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    GT_hDCC4 *q;
    DR_hDCC4 *d;
    DR_hDCC4 *d2;

    zofs = D_8007E868_hDCC4;
    nrm = D_8007E884_hDCC4;
    flags = D_80064190_hDCC4;
    t1 = 0x1000 - t;
    t2 = t;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    abr <<= 5;
    if ((u32)(D_1F800014_hDCC4 + n * 76) > (u32)D_1F80000C_hDCC4) {
        return;
    }
    pp = (u8 *)D_1F800014_hDCC4;
    i = n;
    while (i != 0) {
        v = D_8007E874_hDCC4;
        gte_ldv3_hDCC4(v + F->i0 * 8, v + F->i1 * 8, v + F->i2 * 8);
        gte_rtpt_hDCC4();
        gte_stflg_hDCC4(&flg);
        gte_nclip_hDCC4();
        gte_stopz_hDCC4(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_stsxy3_gt3_hDCC4(pp);
        if (flags & 0x40) {
            if (P->x0 < 0 && P->x1 < 0 && P->x2 < 0 && P->x3) {
                goto next;
            }
            if (P->y0 < 0 && P->y1 < 0 && P->y2 < 0 && P->x3) {
                goto next;
            }
        }
        *(u32 *)&P->u1 = F->uv1;
        *(u32 *)&P->u0 = F->uv0;
        *(u16 *)&P->u2 = F->uv2;
        *(u16 *)&P->u3 = F->uv3;
        gte_avsz3_hDCC4();
        gte_stotz_hDCC4(&z);
        z = (z >> D_800A1204_hDCC4) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
gte_ldv0_hDCC4(D_8007E874_hDCC4 + F->i3 * 8);
        gte_rtps_hDCC4();
        gte_stsxy_hDCC4(pp + 0x2C);
        if (flags & 4) {
            PushMatrix_hDCC4();
            SetRotMatrix_hDCC4(D_8007E86C_hDCC4);
            func_8001C31C_hDCC4(&P->u0, nrm + F->i0 * 8);
            func_8001C31C_hDCC4(&P->u1, nrm + F->i1 * 8);
            func_8001C31C_hDCC4(&P->u2, nrm + F->i2 * 8);
            func_8001C31C_hDCC4(&P->u3, nrm + F->i3 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hDCC4();
        }
        P->tpage = (P->tpage & 0xFF9F) | abr;
        if ((flags & 0x102) == 0x102) {
            func_8001C184_hDCC4(c0, (u8 *)&col, F->c0, D->c0, t1, t2);
            func_8001C184_hDCC4(c1, (u8 *)&col, F->c1, D->c1, t1, t2);
            func_8001C184_hDCC4(c2, (u8 *)&col, F->c2, D->c2, t1, t2);
            func_8001C184_hDCC4(c3, (u8 *)&col, F->c3, D->c3, t1, t2);
        } else {
            func_8001C244_hDCC4(c0, (u8 *)&col, F->c0);
            func_8001C244_hDCC4(c1, (u8 *)&col, F->c1);
            func_8001C244_hDCC4(c2, (u8 *)&col, F->c2);
            func_8001C244_hDCC4(c3, (u8 *)&col, F->c3);
        }
        if (flags & 0x200) {
            gte_stdp_hDCC4(&dp);
            DpqColor3_hDCC4(c0, c1, c2, dp, c0, c1, c2);
            DpqColor_hDCC4(c3, dp, c3);
        }
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hDCC4(nrm + F->i0 * 8, c0, &P->r0, 4);
                ColorMatCol_hDCC4(nrm + F->i1 * 8, c1, &P->r1, 4);
                ColorMatCol_hDCC4(nrm + F->i2 * 8, c2, &P->r2, 4);
                ColorMatCol_hDCC4(nrm + F->i3 * 8, c3, &P->r3, 4);
            } else {
                NormalColorCol_hDCC4(nrm + F->i0 * 8, c0, &P->r0);
                NormalColorCol_hDCC4(nrm + F->i1 * 8, c1, &P->r1);
                NormalColorCol_hDCC4(nrm + F->i2 * 8, c2, &P->r2);
                NormalColorCol_hDCC4(nrm + F->i3 * 8, c3, &P->r3);
            }
        } else {
            *(u32 *)&P->r0 = *(u32 *)c0;
            *(u32 *)&P->r1 = *(u32 *)c1;
            *(u32 *)&P->r2 = *(u32 *)c2;
            *(u32 *)&P->r3 = *(u32 *)c3;
        }
        pp[3] = 12;
        P->code = 0x3C;
        if (semi) {
            func_80011474_hDCC4(pp, 1);
        }
        if (flags & 1) {
            P->v0 += dv;
            P->v1 += dv;
            P->v2 += dv;
            P->v3 += dv;
            P->u0 += du;
            P->u1 += du;
            P->u2 += du;
            P->u3 += du;
            q = (GT_hDCC4 *)pp;
            pp += sizeof(GT_hDCC4);
            d = (DR_hDCC4 *)pp;
            pp += sizeof(DR_hDCC4);
            memset_hDCC4(&r, 0, 8);

            SetTexWindow_hDCC4(d, &r);
            ((Tg_hDCC4 *)d)->addr = ((Tg_hDCC4 *)((u32 *)ot + z))->addr;
            ((Tg_hDCC4 *)((u32 *)ot + z))->addr = (u32)d;
            ((Tg_hDCC4 *)q)->addr = ((Tg_hDCC4 *)((u32 *)ot + z))->addr;
            ((Tg_hDCC4 *)((u32 *)ot + z))->addr = (u32)q;
            d2 = (DR_hDCC4 *)pp;
            pp += sizeof(DR_hDCC4);

            SetTexWindow_hDCC4(d2, (void *)tw);
            ((Tg_hDCC4 *)d2)->addr = ((Tg_hDCC4 *)((u32 *)ot + z))->addr;
            ((Tg_hDCC4 *)((u32 *)ot + z))->addr = (u32)d2;
        } else {
            AddPrim_hDCC4((s32 *)ot + z, pp);
            pp += sizeof(GT_hDCC4);
        }
    next:
        i--;
        D_80064194_hDCC4++;
        data += sizeof(F_hDCC4);
        data2 += sizeof(F_hDCC4);
    }
{ s32 y; __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */ }
    D_1F800014_hDCC4 = (s32)pp;
}
#undef P
#undef Q
#undef F
#undef D

#define gte_ldv3_hE55C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hE55C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hE55C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hE55C() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hE55C(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hE55C() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hE55C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hE55C(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_hE55C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_f3_hE55C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 12(%0); swc2 $14, 16(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hE55C;
typedef struct { s32 x, y, z, w; } Vc_hE55C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hE55C;
typedef struct { u8 r, g, b, c; } Col_hE55C;
typedef struct { u8 col[4]; u16 i0, i1, i2, i3; } F_hE55C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_hE55C;
typedef struct { u32 tag, c0, c1; } DR_hE55C;
extern s32 D_1F80000C_hE55C asm("D_1F80000C");
extern s32 D_1F800014_hE55C asm("D_1F800014");
extern s32 D_800A1204_hE55C asm("D_800A1204");
extern s32 D_8007E86C_hE55C asm("D_8007E86C");
extern s32 D_80064194_hE55C asm("D_80064194");
extern s32 D_8007E868_hE55C asm("D_8007E868");
extern s32 D_8007E874_hE55C asm("D_8007E874");
extern s32 D_8007E880_hE55C asm("D_8007E880");
extern s32 D_8007E884_hE55C asm("D_8007E884");
extern u32 D_80064190_hE55C asm("D_80064190");
extern Col_hE55C D_800624F0_hE55C asm("D_800624F0");
extern void PushMatrix_hE55C(void) asm("PushMatrix");
extern void PopMatrix_hE55C(void) asm("PopMatrix");
extern void SetRotMatrix_hE55C(s32) asm("SetRotMatrix");
extern void func_8001C31C_hE55C(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hE55C(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C29C_hE55C(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hE55C(u8 *, s32, u8 *) asm("DpqColor");
extern void ColorMatCol_hE55C(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hE55C(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hE55C(void *, s32) asm("func_80011474");
extern void AddPrim_hE55C(void *, void *) asm("AddPrim");
extern void * memset_hE55C(void *, s32, s32) asm("memset");
extern void SetTexWindow_hE55C(void *, void *) asm("SetTexWindow");
#define F ((F_hE55C *)data)
#define P ((FT4_hE55C *)pp)
void func_8001E55C(u16 n, s32 data, s32 ot, s32 abr, s32 col, s16 t) {
    u8 c[4];
    Col_hE55C c2;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    s32 zofs;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    u32 i;
    u8 *d;
    u32 w;

    zofs = D_8007E868_hE55C;
    nrm = D_8007E884_hE55C;
    flags = D_80064190_hE55C;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    if ((u32)(D_1F800014_hE55C + n * 32) > (u32)D_1F80000C_hE55C) {
        return;
    }
    pp = (u8 *)D_1F800014_hE55C;
    i = n;
    while (i != 0) {
        v = D_8007E874_hE55C;
        gte_ldv3_hE55C(v + F->i0 * 8, v + F->i1 * 8, v + F->i2 * 8);
        gte_rtpt_hE55C();
        gte_stflg_hE55C(&flg);
        gte_nclip_hE55C();
        gte_stopz_hE55C(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_avsz3_hE55C();
        gte_stotz_hE55C(&z);
        z = (z >> D_800A1204_hE55C) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        func_8001C244_hE55C(c, (u8 *)&col, F->col);
        if (flags & 0x200) {
            c2 = D_800624F0_hE55C;
            gte_stdp_hE55C(&dp);
            DpqColor_hE55C((u8 *)&c2, dp, (u8 *)&c2);
            func_8001C29C_hE55C(c, c, (u8 *)&c2);
        }
        if (flags & 4) {
            gte_stsxy3_g3_hE55C(pp);
            PushMatrix_hE55C();
            SetRotMatrix_hE55C(D_8007E86C_hE55C);
            func_8001C31C_hE55C(&P->u0, nrm + F->i0 * 8);
            func_8001C31C_hE55C(&P->u1, nrm + F->i1 * 8);
            func_8001C31C_hE55C(&P->u2, nrm + F->i2 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hE55C();
            if (flags & 8) {
                if (flags & 0x80) {
                    ColorMatCol_hE55C(D_8007E880_hE55C + D_80064194_hE55C * 8, c, &P->r0, 4);
                } else {
                    NormalColorCol_hE55C(D_8007E880_hE55C + D_80064194_hE55C * 8, c, &P->r0);
                }
            } else {
                *(u32 *)&P->r0 = *(u32 *)c;
            }
            pp[3] = 7;
            P->code = 0x24;
            if (semi) {
                func_80011474_hE55C(pp, 1);
            }
            AddPrim_hE55C((s32 *)ot + z, pp);
            pp += 32;
        } else {
            gte_stsxy3_f3_hE55C(pp);
            if (flags & 8) {
                if (flags & 0x80) {
                    ColorMatCol_hE55C(D_8007E880_hE55C + D_80064194_hE55C * 8, c, &P->r0, 4);
                } else {
                    NormalColorCol_hE55C(D_8007E880_hE55C + D_80064194_hE55C * 8, c, &P->r0);
                }
            } else {
                *(u32 *)&P->r0 = *(u32 *)c;
            }
            pp[3] = 4;
            P->code = 0x20;
            if (semi) {
                func_80011474_hE55C(pp, 1);
            }
            AddPrim_hE55C((s32 *)ot + z, pp);
            pp += 20;
            if (abr && !(flags & 4)) {
                d = pp; pp += 8; d[3] = 1; ((DR_hE55C *)d)->c0 = ((abr & 3) << 5) | 0xE1000200; AddPrim_hE55C((s32 *)ot + z, d);
            }
        }
    next:
        i--;
        D_80064194_hE55C++;
        data += sizeof(F_hE55C);
    }
    D_1F800014_hE55C = (s32)pp;
}
#undef P
#undef F

#define gte_ldv3_hEA4C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hEA4C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hEA4C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hEA4C() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hEA4C(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hEA4C() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hEA4C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hEA4C(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_hEA4C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_hEA4C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_hEA4C() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_hEA4C(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_f3_hEA4C(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 12(%0); swc2 $14, 16(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hEA4C;
typedef struct { s32 x, y, z, w; } Vc_hEA4C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hEA4C;
typedef struct { u8 r, g, b, c; } Col_hEA4C;
typedef struct { u8 col[4]; u16 i0, i1, i2, i3; } F_hEA4C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } FT4_hEA4C;
typedef struct { u32 tag, c0, c1; } DR_hEA4C;
extern s32 D_1F80000C_hEA4C asm("D_1F80000C");
extern s32 D_1F800014_hEA4C asm("D_1F800014");
extern s32 D_800A1204_hEA4C asm("D_800A1204");
extern s32 D_8007E86C_hEA4C asm("D_8007E86C");
extern s32 D_80064194_hEA4C asm("D_80064194");
extern s32 D_8007E868_hEA4C asm("D_8007E868");
extern s32 D_8007E874_hEA4C asm("D_8007E874");
extern s32 D_8007E880_hEA4C asm("D_8007E880");
extern s32 D_8007E884_hEA4C asm("D_8007E884");
extern u32 D_80064190_hEA4C asm("D_80064190");
extern Col_hEA4C D_800624F0_hEA4C asm("D_800624F0");
extern void PushMatrix_hEA4C(void) asm("PushMatrix");
extern void PopMatrix_hEA4C(void) asm("PopMatrix");
extern void SetRotMatrix_hEA4C(s32) asm("SetRotMatrix");
extern void func_8001C31C_hEA4C(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hEA4C(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C29C_hEA4C(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hEA4C(u8 *, s32, u8 *) asm("DpqColor");
extern void ColorMatCol_hEA4C(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hEA4C(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hEA4C(void *, s32) asm("func_80011474");
extern void AddPrim_hEA4C(void *, void *) asm("AddPrim");
extern void * memset_hEA4C(void *, s32, s32) asm("memset");
extern void SetTexWindow_hEA4C(void *, void *) asm("SetTexWindow");
#define F ((F_hEA4C *)data)
#define P ((FT4_hEA4C *)pp)
void func_8001EA4C(u16 n, s32 data, s32 ot, s32 abr, s32 col, s16 t) {
    u8 c[4];
    Col_hEA4C c2;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    s32 zofs;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    u32 i;
    u8 *d;

    zofs = D_8007E868_hEA4C;
    nrm = D_8007E884_hEA4C;
    flags = D_80064190_hEA4C;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    if ((u32)(D_1F800014_hEA4C + n * 40) > (u32)D_1F80000C_hEA4C) {
        return;
    }
    pp = (u8 *)D_1F800014_hEA4C;
    i = n;
    while (i != 0) {
        v = D_8007E874_hEA4C;
        gte_ldv3_hEA4C(v + F->i0 * 8, v + F->i1 * 8, v + F->i2 * 8);
        gte_rtpt_hEA4C();
        gte_stflg_hEA4C(&flg);
        gte_nclip_hEA4C();
        gte_stopz_hEA4C(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_avsz3_hEA4C();
        gte_stotz_hEA4C(&z);
        z = (z >> D_800A1204_hEA4C) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        func_8001C244_hEA4C(c, (u8 *)&col, F->col);
        if (flags & 0x200) {
            c2 = D_800624F0_hEA4C;
            gte_stdp_hEA4C(&dp);
            DpqColor_hEA4C((u8 *)&c2, dp, (u8 *)&c2);
            func_8001C29C_hEA4C(c, c, (u8 *)&c2);
        }
        if (flags & 4) {
        { s32 y; __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */ }
            gte_stsxy3_g3_hEA4C(pp);
            gte_ldv0_hEA4C(D_8007E874_hEA4C + F->i3 * 8);
            gte_rtps_hEA4C();
            gte_stsxy_hEA4C(pp + 32);
            PushMatrix_hEA4C();
            SetRotMatrix_hEA4C(D_8007E86C_hEA4C);
            func_8001C31C_hEA4C(&P->u0, nrm + F->i0 * 8);
            func_8001C31C_hEA4C(&P->u1, nrm + F->i1 * 8);
            func_8001C31C_hEA4C(&P->u2, nrm + F->i2 * 8);
            func_8001C31C_hEA4C(&P->u3, nrm + F->i3 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hEA4C();
            if (flags & 8) {
                if (flags & 0x80) {
                    ColorMatCol_hEA4C(D_8007E880_hEA4C + D_80064194_hEA4C * 8, c, &P->r0, 4);
                } else {
                    NormalColorCol_hEA4C(D_8007E880_hEA4C + D_80064194_hEA4C * 8, c, &P->r0);
                }
            } else {
                *(u32 *)&P->r0 = *(u32 *)c;
            }
            pp[3] = 9;
            P->code = 0x2C;
            if (semi) {
                func_80011474_hEA4C(pp, 1);
            }
            AddPrim_hEA4C((s32 *)ot + z, pp);
            pp += 40;
        } else {
            gte_stsxy3_f3_hEA4C(pp);
            gte_ldv0_hEA4C(D_8007E874_hEA4C + F->i3 * 8);
            gte_rtps_hEA4C();
            gte_stsxy_hEA4C(pp + 20);
            if (flags & 8) {
                if (flags & 0x80) {
                    ColorMatCol_hEA4C(D_8007E880_hEA4C + D_80064194_hEA4C * 8, c, &P->r0, 4);
                } else {
                    NormalColorCol_hEA4C(D_8007E880_hEA4C + D_80064194_hEA4C * 8, c, &P->r0);
                }
            } else {
                *(u32 *)&P->r0 = *(u32 *)c;
            }
            pp[3] = 5;
            P->code = 0x28;
            if (semi) {
                func_80011474_hEA4C(pp, 1);
            }
            AddPrim_hEA4C((s32 *)ot + z, pp);
            pp += 24;
            if (abr && !(flags & 4)) {
                d = pp;
                pp += 8;
                d[3] = 1;
                ((DR_hEA4C *)d)->c0 = ((abr & 3) << 5) | 0xE1000200;
                AddPrim_hEA4C((s32 *)ot + z, d);
            }
        }
    next:
        i--;
        D_80064194_hEA4C++;
        data += sizeof(F_hEA4C);
    }
    D_1F800014_hEA4C = (s32)pp;
}
#undef P
#undef F

INCLUDE_RODATA("asm/nonmatchings/game/main", D_800624F0);

typedef struct { u8 r, g, b, cd; } Cl_hEFA8;
typedef struct { s16 x, y, z, w; } S4_hEFA8;
typedef struct { u8 b0, p0[3], b4, p1[3], b8, p2[3], bC, p3[3]; u16 h10, h12, h14, h16; } Sr_hEFA8;
typedef struct { u8 t0, t1, t2, len; Cl_hEFA8 c0; s16 x0, y0; Cl_hEFA8 c1; s16 x1, y1; u8 p[0x14]; } L2_hEFA8;
typedef struct { u8 t0, t1, t2, len; u32 w4; } Tp_hEFA8;
extern s32 D_8007E868_hEFA8 asm("D_8007E868");
extern L2_hEFA8 *D_1F800014_hEFA8 asm("D_1F800014");
extern S4_hEFA8 *D_8007E874_hEFA8 asm("D_8007E874");
extern s32 RotTransPers_hEFA8(S4_hEFA8 *, s16 *, s32 *, s32 *) asm("RotTransPers");
extern s32 D_800A1204_hEFA8 asm("D_800A1204");
extern void func_8001C244_hEFA8(Cl_hEFA8 *, Cl_hEFA8 *, Cl_hEFA8 *) asm("func_8001C244");
extern void AddPrim_hEFA8(u32 *, void *) asm("AddPrim");
extern void func_80011474_hEFA8(void *, s32) asm("func_80011474");
extern s32 D_80064194_hEFA8 asm("D_80064194");
extern void func_8001EFA8_hEFA8(u16, Sr_hEFA8 *, u32 *, s32, u32) asm("func_8001EFA8");
void func_8001EFA8_hEFA8(u16 n, Sr_hEFA8 *s, u32 *ot, s32 tp, u32 col) {
    s32 id[4];
    Cl_hEFA8 a = { 0xFF, 0xFF, 0xFF, 0 };
    Cl_hEFA8 c = { 0x80, 0x80, 0x80, 0 };
    s32 pp, fl;
    s32 f;
    s32 bs = D_8007E868_hEFA8;
    L2_hEFA8 *p;
    s32 unused;
    s32 k, z;
    s32 *pid;

    if (tp > 0) {
        f = 1;
        tp--;
    } else {
        f = 0;
    }
    p = D_1F800014_hEFA8;
    k = n;
    if (k != 0) {
        pid = id;
        do {
            s32 *q = pid;
            s32 m = 0;
            if (s->b0 != 0) {
                id[0] = s->h10;
                q++;
                m++;
            }
            if (s->b4 != 0) {
                *q = s->h12;
                q++;
                m++;
            }
            if (s->b8 != 0) {
                *q = s->h14;
                q++;
                m++;
            }
            if (s->bC != 0) {
                *q = s->h16;
                q++;
                m++;
            }
            if (m >= 2) {
                z = (RotTransPers_hEFA8(&D_8007E874_hEFA8[id[0]], &p->x0, &pp, &fl) + RotTransPers_hEFA8(&D_8007E874_hEFA8[id[1]], &p->x1, &pp, &fl)) >> 1;
                z >>= D_800A1204_hEFA8;
                func_8001C244_hEFA8(&c, (Cl_hEFA8 *)&col, &a);
                z += bs;
                p->c0.r = c.r;
                p->c0.g = c.g;
                p->c0.b = c.b;
                p->c1.r = c.r;
                p->c1.g = c.g;
                p->c1.b = c.b;
                p->len = 4;
                p->c0.cd = 0x50;
                AddPrim_hEFA8(ot + z, p);
                if (f != 0) {
                    func_80011474_hEFA8(p, 1);
                }
                p++;
                if (tp != 0) {
                    Tp_hEFA8 *d = (Tp_hEFA8 *)p;
                    p = (L2_hEFA8 *)(d + 1);
                    d->len = 1;
                    d->w4 = 0xE1000000 | 0x200 | (((tp & 3) << 5) & 0x9FF);
                    AddPrim_hEFA8(ot + z, d);
                }
            }
            __asm__ ("" : : "g"(unused)); /* FAKE: unused stack slot */
            k--;
            s++;
            D_80064194_hEFA8++;
        } while (k != 0);
    }
    D_1F800014_hEFA8 = p;
}

#define gte_ldv3_hF274(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hF274() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hF274(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hF274() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hF274(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hF274() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hF274(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hF274(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_hF274(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_hF274(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_hF274;
typedef struct { s16 x, y, w, h; } RECT_hF274;
typedef struct { u8 c0[4], c1[4], c2[4]; u16 i0, i1, i2, p; } F_hF274;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; } GT_hF274;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; u8 r2, g2, b2, p2; s16 x2, y2; } G_hF274;
typedef struct { u32 tag, c0, c1; } DR_hF274;
typedef struct { u32 addr : 24, len : 8; } Tg_hF274;
extern s32 D_1F80000C_hF274 asm("D_1F80000C");
extern s32 D_1F800014_hF274 asm("D_1F800014");
extern s32 D_800A1204_hF274 asm("D_800A1204");
extern s32 D_8007E86C_hF274 asm("D_8007E86C");
extern s32 D_80064194_hF274 asm("D_80064194");
extern s32 D_8007E868_hF274 asm("D_8007E868");
extern s32 D_8007E874_hF274 asm("D_8007E874");
extern s32 D_8007E884_hF274 asm("D_8007E884");
extern u32 D_80064190_hF274 asm("D_80064190");
extern Col_hF274 D_800624F0_hF274 asm("D_800624F0");
extern void PushMatrix_hF274(void) asm("PushMatrix");
extern void PopMatrix_hF274(void) asm("PopMatrix");
extern void SetRotMatrix_hF274(s32) asm("SetRotMatrix");
extern void func_8001C31C_hF274(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hF274(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C184_hF274(u8 *, u8 *, u8 *, u8 *, s32, s32) asm("func_8001C184");
extern void func_8001C29C_hF274(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hF274(u8 *, s32, u8 *) asm("DpqColor");
extern void DpqColor3_hF274(u8 *, u8 *, u8 *, s32, u8 *, u8 *, u8 *) asm("DpqColor3");
extern void ColorMatCol_hF274(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hF274(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hF274(void *, s32) asm("func_80011474");
extern void AddPrim_hF274(void *, void *) asm("AddPrim");
extern void * memset_hF274(void *, s32, s32) asm("memset");
extern void SetTexWindow_hF274(void *, void *) asm("SetTexWindow");
#define TW_hF274(r) (0xE2000000 | (((r)->y & 0xFF) >> 3) << 15 | (((r)->x & 0xFF) >> 3) << 10 | ((~((r)->h - 1) & 0xFF) >> 3) << 5 | ((~((r)->w - 1) & 0xFF) >> 3))
#define F ((F_hF274 *)data)
#define D ((F_hF274 *)data2)
#define P ((GT_hF274 *)pp)
#define Q ((G_hF274 *)pp)
extern void func_8001F274_hF274(u16 n, s32 data, s32 data2, s32 ot, s32 abr, s32 col, s16 t) asm("func_8001F274");
void func_8001F274_hF274(u16 n, s32 data, s32 data2, s32 ot, s32 abr, s32 col, s16 t) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[4];
    Col_hF274 tint;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    u32 i;
    s32 zofs;
    s32 t1;
    s32 t2;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    u8 *d;

    zofs = D_8007E868_hF274;
    nrm = D_8007E884_hF274;
    flags = D_80064190_hF274;
    t1 = 0x1000 - t;
    t2 = t;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    if ((u32)(D_1F800014_hF274 + n * 36) > (u32)D_1F80000C_hF274) {
        return;
    }
    pp = (u8 *)D_1F800014_hF274;
    i = n;
    while (i != 0) {
{ s32 y; __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */ }
        v = D_8007E874_hF274;
        gte_ldv3_hF274(v + F->i0 * 8, v + F->i1 * 8, v + F->i2 * 8);
        gte_rtpt_hF274();
        gte_stflg_hF274(&flg);
        gte_nclip_hF274();
        gte_stopz_hF274(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_avsz3_hF274();
        gte_stotz_hF274(&z);
        z = (z >> D_800A1204_hF274) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        if ((flags & 0x102) == 0x102) {
            func_8001C184_hF274(c0, (u8 *)&col, F->c0, D->c0, t1, t2);
            func_8001C184_hF274(c1, (u8 *)&col, F->c1, D->c1, t1, t2);
            func_8001C184_hF274(c2, (u8 *)&col, F->c2, D->c2, t1, t2);
        } else {
            func_8001C244_hF274(c0, (u8 *)&col, F->c0);
            func_8001C244_hF274(c1, (u8 *)&col, F->c1);
            func_8001C244_hF274(c2, (u8 *)&col, F->c2);
        }
        if (flags & 0x200) {
            tint = D_800624F0_hF274;
            gte_stdp_hF274(&dp);
            DpqColor_hF274((u8 *)&tint, dp, (u8 *)&tint);
            func_8001C29C_hF274(c0, c0, (u8 *)&tint);
            func_8001C29C_hF274(c1, c1, (u8 *)&tint);
            func_8001C29C_hF274(c2, c2, (u8 *)&tint);
        }
        if (flags & 4) {
            gte_stsxy3_gt3_hF274(pp);
            PushMatrix_hF274();
            SetRotMatrix_hF274(D_8007E86C_hF274);
            func_8001C31C_hF274(&P->u0, nrm + F->i0 * 8);
            func_8001C31C_hF274(&P->u1, nrm + F->i1 * 8);
            func_8001C31C_hF274(&P->u2, nrm + F->i2 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hF274();
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hF274(nrm + F->i0 * 8, c0, &P->r0, 4);
                ColorMatCol_hF274(nrm + F->i1 * 8, c1, &P->r1, 4);
                ColorMatCol_hF274(nrm + F->i2 * 8, c2, &P->r2, 4);
            } else {
                NormalColorCol_hF274(nrm + F->i0 * 8, c0, &P->r0);
                NormalColorCol_hF274(nrm + F->i1 * 8, c1, &P->r1);
                NormalColorCol_hF274(nrm + F->i2 * 8, c2, &P->r2);
            }
        } else {
            *(u32 *)&P->r0 = *(u32 *)c0;
            *(u32 *)&P->r1 = *(u32 *)c1;
            *(u32 *)&P->r2 = *(u32 *)c2;
        }
        pp[3] = 9;
        P->code = 0x34;
        if (semi) {
            func_80011474_hF274(pp, 1);
        }
            AddPrim_hF274((s32 *)ot + z, pp);
            pp += sizeof(GT_hF274);
        } else {
            gte_stsxy3_g3_hF274(pp);
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hF274(nrm + F->i0 * 8, c0, &Q->r0, 4);
                ColorMatCol_hF274(nrm + F->i1 * 8, c1, &Q->r1, 4);
                ColorMatCol_hF274(nrm + F->i2 * 8, c2, &Q->r2, 4);
            } else {
                NormalColorCol_hF274(nrm + F->i0 * 8, c0, &Q->r0);
                NormalColorCol_hF274(nrm + F->i1 * 8, c1, &Q->r1);
                NormalColorCol_hF274(nrm + F->i2 * 8, c2, &Q->r2);
            }
        } else {
            *(u32 *)&Q->r0 = *(u32 *)c0;
            *(u32 *)&Q->r1 = *(u32 *)c1;
            *(u32 *)&Q->r2 = *(u32 *)c2;
        }
        pp[3] = 6;
        P->code = 0x30;
        if (semi) {
            func_80011474_hF274(pp, 1);
        }
            AddPrim_hF274((s32 *)ot + z, pp);
            pp += sizeof(G_hF274);
            if (abr && !(flags & 4)) {
                d = pp;
                pp += 8;
                d[3] = 1;
                ((DR_hF274 *)d)->c0 = ((abr & 3) << 5) | 0xE1000200;
                AddPrim_hF274((s32 *)ot + z, d);
            }
        }
    next:
        i--;
        D_80064194_hF274++;
        data += sizeof(F_hF274);
        data2 += sizeof(F_hF274);
    }
    D_1F800014_hF274 = (s32)pp;
}
#undef P
#undef Q
#undef F
#undef D

#define gte_ldv3_hF958(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hF958() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hF958(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hF958() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hF958(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_hF958() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hF958(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_hF958(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_hF958(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_hF958(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_hF958() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_hF958(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_hF958(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_hF958;
typedef struct { s16 x, y, w, h; } RECT_hF958;
typedef struct { u8 c0[4], c1[4], c2[4], c3[4]; u16 i0, i1, i2, i3; } F_hF958;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } GT_hF958;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; u8 r2, g2, b2, p2; s16 x2, y2; u8 r3, g3, b3, p3; s16 x3, y3; } G_hF958;
typedef struct { u32 tag, c0, c1; } DR_hF958;
typedef struct { u32 addr : 24, len : 8; } Tg_hF958;
extern s32 D_1F80000C_hF958 asm("D_1F80000C");
extern s32 D_1F800014_hF958 asm("D_1F800014");
extern s32 D_800A1204_hF958 asm("D_800A1204");
extern s32 D_8007E86C_hF958 asm("D_8007E86C");
extern s32 D_80064194_hF958 asm("D_80064194");
extern s32 D_8007E868_hF958 asm("D_8007E868");
extern s32 D_8007E874_hF958 asm("D_8007E874");
extern s32 D_8007E884_hF958 asm("D_8007E884");
extern u32 D_80064190_hF958 asm("D_80064190");
extern Col_hF958 D_800624F0_hF958 asm("D_800624F0");
extern void PushMatrix_hF958(void) asm("PushMatrix");
extern void PopMatrix_hF958(void) asm("PopMatrix");
extern void SetRotMatrix_hF958(s32) asm("SetRotMatrix");
extern void func_8001C31C_hF958(u8 *, s32) asm("func_8001C31C");
extern void func_8001C244_hF958(u8 *, u8 *, u8 *) asm("func_8001C244");
extern void func_8001C184_hF958(u8 *, u8 *, u8 *, u8 *, s32, s32) asm("func_8001C184");
extern void func_8001C29C_hF958(u8 *, u8 *, u8 *) asm("func_8001C29C");
extern void DpqColor_hF958(u8 *, s32, u8 *) asm("DpqColor");
extern void DpqColor3_hF958(u8 *, u8 *, u8 *, s32, u8 *, u8 *, u8 *) asm("DpqColor3");
extern void ColorMatCol_hF958(s32, u8 *, u8 *, s32) asm("ColorMatCol");
extern void NormalColorCol_hF958(s32, u8 *, u8 *) asm("NormalColorCol");
extern void func_80011474_hF958(void *, s32) asm("func_80011474");
extern void AddPrim_hF958(void *, void *) asm("AddPrim");
extern void * memset_hF958(void *, s32, s32) asm("memset");
extern void SetTexWindow_hF958(void *, void *) asm("SetTexWindow");
#define TW_hF958(r) (0xE2000000 | (((r)->y & 0xFF) >> 3) << 15 | (((r)->x & 0xFF) >> 3) << 10 | ((~((r)->h - 1) & 0xFF) >> 3) << 5 | ((~((r)->w - 1) & 0xFF) >> 3))
#define F ((F_hF958 *)data)
#define D ((F_hF958 *)data2)
#define P ((GT_hF958 *)pp)
#define Q ((G_hF958 *)pp)
extern void func_8001F958_hF958(u16 n, s32 data, s32 data2, s32 ot, s32 abr, s32 col, s16 t) asm("func_8001F958");
void func_8001F958_hF958(u16 n, s32 data, s32 data2, s32 ot, s32 abr, s32 col, s16 t) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[4];
    u8 c3[4];
    Col_hF958 tint;
    s32 flg;
    s32 z;
    s32 dp;
    s32 semi;
    u32 i;
    s32 zofs;
    s32 t1;
    s32 t2;
    s32 nrm;
    u32 flags;
    u8 *pp;
    s32 v;
    u8 *d;

    zofs = D_8007E868_hF958;
    nrm = D_8007E884_hF958;
    flags = D_80064190_hF958;
    t1 = 0x1000 - t;
    t2 = t;
    if (abr > 0) {
        semi = 1;
        abr--;
    } else {
        semi = 0;
    }
    if ((u32)(D_1F800014_hF958 + n * 44) > (u32)D_1F80000C_hF958) {
        return;
    }
    pp = (u8 *)D_1F800014_hF958;
    i = n;
    while (i != 0) {
{ s32 y; __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */ }
        v = D_8007E874_hF958;
        gte_ldv3_hF958(v + F->i0 * 8, v + F->i1 * 8, v + F->i2 * 8);
        gte_rtpt_hF958();
        gte_stflg_hF958(&flg);
        gte_nclip_hF958();
        gte_stopz_hF958(&z);
        if (!(flags & 0x20)) {
            if (flags & 0x10) {
                if (z > 0) {
                    goto next;
                }
            } else if (z <= 0) {
                goto next;
            }
        }
        if (flg < 0) {
            goto next;
        }
        gte_avsz3_hF958();
        gte_stotz_hF958(&z);
        z = (z >> D_800A1204_hF958) + zofs;
        if (z < 0) {
            z = 0;
        }
        if (z >= 0x1000) {
            z = 0xFFF;
        }
        if ((flags & 0x102) == 0x102) {
            func_8001C184_hF958(c0, (u8 *)&col, F->c0, D->c0, t1, t2);
            func_8001C184_hF958(c1, (u8 *)&col, F->c1, D->c1, t1, t2);
            func_8001C184_hF958(c2, (u8 *)&col, F->c2, D->c2, t1, t2);
            func_8001C184_hF958(c3, (u8 *)&col, F->c3, D->c3, t1, t2);
        } else {
            func_8001C244_hF958(c0, (u8 *)&col, F->c0);
            func_8001C244_hF958(c1, (u8 *)&col, F->c1);
            func_8001C244_hF958(c2, (u8 *)&col, F->c2);
            func_8001C244_hF958(c3, (u8 *)&col, F->c3);
        }
        if (flags & 0x200) {
            tint = D_800624F0_hF958;
            gte_stdp_hF958(&dp);
            DpqColor_hF958((u8 *)&tint, dp, (u8 *)&tint);
            func_8001C29C_hF958(c0, c0, (u8 *)&tint);
            func_8001C29C_hF958(c1, c1, (u8 *)&tint);
            func_8001C29C_hF958(c2, c2, (u8 *)&tint);
            func_8001C29C_hF958(c3, c3, (u8 *)&tint);
        }
        if (flags & 4) {
            gte_stsxy3_gt3_hF958(pp);
gte_ldv0_hF958(D_8007E874_hF958 + F->i3 * 8);
        gte_rtps_hF958();
        gte_stsxy_hF958(pp + 0x2C);
            PushMatrix_hF958();
            SetRotMatrix_hF958(D_8007E86C_hF958);
            func_8001C31C_hF958(&P->u0, nrm + F->i0 * 8);
            func_8001C31C_hF958(&P->u1, nrm + F->i1 * 8);
            func_8001C31C_hF958(&P->u2, nrm + F->i2 * 8);
            func_8001C31C_hF958(&P->u3, nrm + F->i3 * 8);
            P->tpage = (((abr - 1) & 3) << 5) | 0x95;
            P->clut = 0x3BC0;
            PopMatrix_hF958();
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hF958(nrm + F->i0 * 8, c0, &P->r0, 4);
                ColorMatCol_hF958(nrm + F->i1 * 8, c1, &P->r1, 4);
                ColorMatCol_hF958(nrm + F->i2 * 8, c2, &P->r2, 4);
                ColorMatCol_hF958(nrm + F->i3 * 8, c3, &P->r3, 4);
            } else {
                NormalColorCol_hF958(nrm + F->i0 * 8, c0, &P->r0);
                NormalColorCol_hF958(nrm + F->i1 * 8, c1, &P->r1);
                NormalColorCol_hF958(nrm + F->i2 * 8, c2, &P->r2);
                NormalColorCol_hF958(nrm + F->i3 * 8, c3, &P->r3);
            }
        } else {
            *(u32 *)&P->r0 = *(u32 *)c0;
            *(u32 *)&P->r1 = *(u32 *)c1;
            *(u32 *)&P->r2 = *(u32 *)c2;
            *(u32 *)&P->r3 = *(u32 *)c3;
        }
        pp[3] = 12;
        P->code = 0x3C;
        if (semi) {
            func_80011474_hF958(pp, 1);
        }
            AddPrim_hF958((s32 *)ot + z, pp);
            pp += sizeof(GT_hF958);
        } else {
            gte_stsxy3_g3_hF958(pp);
gte_ldv0_hF958(D_8007E874_hF958 + F->i3 * 8);
        gte_rtps_hF958();
        gte_stsxy_hF958(pp + 0x20);
        if (flags & 8) {
            if (flags & 0x80) {
                ColorMatCol_hF958(nrm + F->i0 * 8, c0, &Q->r0, 4);
                ColorMatCol_hF958(nrm + F->i1 * 8, c1, &Q->r1, 4);
                ColorMatCol_hF958(nrm + F->i2 * 8, c2, &Q->r2, 4);
                ColorMatCol_hF958(nrm + F->i3 * 8, c3, &Q->r3, 4);
            } else {
                NormalColorCol_hF958(nrm + F->i0 * 8, c0, &Q->r0);
                NormalColorCol_hF958(nrm + F->i1 * 8, c1, &Q->r1);
                NormalColorCol_hF958(nrm + F->i2 * 8, c2, &Q->r2);
                NormalColorCol_hF958(nrm + F->i3 * 8, c3, &Q->r3);
            }
        } else {
            *(u32 *)&Q->r0 = *(u32 *)c0;
            *(u32 *)&Q->r1 = *(u32 *)c1;
            *(u32 *)&Q->r2 = *(u32 *)c2;
            *(u32 *)&Q->r3 = *(u32 *)c3;
        }
        pp[3] = 8;
        P->code = 0x38;
        if (semi) {
            func_80011474_hF958(pp, 1);
        }
            AddPrim_hF958((s32 *)ot + z, pp);
            pp += sizeof(G_hF958);
            if (abr && !(flags & 4)) {
                d = pp;
                pp += 8;

                d[3] = 1;
                ((DR_hF958 *)d)->c0 = ((abr & 3) << 5) | 0xE1000200;
                AddPrim_hF958((s32 *)ot + z, d);
            }
        }
    next:
        i--;
        D_80064194_hF958++;
        data += sizeof(F_hF958);
        data2 += sizeof(F_hF958);
    }
    D_1F800014_hF958 = (s32)pp;
}
#undef P
#undef Q
#undef F
#undef D

typedef struct { u8 a[3]; u8 l; u8 r, g, b, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h01C4;
typedef struct { u8 p[3]; u8 l; u32 c; } Dr_h01C4;
extern s32 *D_8007ED6C_h01C4 asm("D_8007ED6C");
extern u8 *D_1F800014_h01C4 asm("D_1F800014");
extern void SetRotMatrix_h01C4(s32 *) asm("SetRotMatrix");
extern void SetTransMatrix_h01C4(s32 *) asm("SetTransMatrix");
extern void RotTransPers_h01C4(void *, s32 *, s32 *, s32 *) asm("RotTransPers");
extern void func_8004257C_h01C4(s16, s16, u16 *, s32, s32 *, s32, s32) asm("func_8004257C");
extern void func_80011474_h01C4(void *, s32) asm("func_80011474");
extern void AddPrim_h01C4(s32 *, void *) asm("AddPrim");
void func_800201C4(u16 *a, void *pos, s32 *ot, u32 col) {
    s32 sxy, dep, flag;
    s32 n, x, y, dx, dy, sx, sy, i;
    s32 r, g, b, d, t, k;
    F4_h01C4 *p;
    Dr_h01C4 *q;

    n = a[1];
    SetRotMatrix_h01C4(D_8007ED6C_h01C4);
    SetTransMatrix_h01C4(D_8007ED6C_h01C4);
    RotTransPers_h01C4(pos, &sxy, &dep, &flag);
    y = sxy >> 16;
    x = sxy & 0xFFFF;
    if (x >= 0 && y >= 0 && x <= 320 && y <= 224) {
        dx = 320 - x - x;
        dy = 224 - y - y;
        sx = (dx << 12) / n;
        x <<= 12;
        sy = (dy << 12) / n;
        y <<= 12;
        for (i = 0; i < n; i++) {
            SetRotMatrix_h01C4(D_8007ED6C_h01C4);
            SetTransMatrix_h01C4(D_8007ED6C_h01C4);
            func_8004257C_h01C4(x >> 12, y >> 12, a, i + 1, ot + 1, 2, 0x808080);
            x += sx;
            y += sy;
        }
        col &= 0xFFFFFF;
        if (col != 0) {
            d = dx * dx + dy * dy;
            k = 0x25400;
            {
                u8 *next = D_1F800014_h01C4;
                p = (F4_h01C4 *)next;
                D_1F800014_h01C4 = next + sizeof(F4_h01C4);
            }
            b = col >> 16;
            g = (col >> 8) & 0xFF;
            r = col & 0xFF;
            t = k - d;
            if (r != 0) {
                r = k / r;
                r = t / r;
            }
            if (g != 0) {
                g = k / g;
                g = t / g;
            }
            if (b != 0) {
                b = k / b;
                b = t / b;
            }
            p->l = 5;
            p->code = 0x28;
            p->r = r;
            p->g = g;
            p->b = b;
            p->x0 = 0;
            p->y0 = 0;
            p->x1 = 320;
            p->y1 = 0;
            p->x2 = 0;
            p->y2 = 224;
            p->x3 = 320;
            p->y3 = 224;
            func_80011474_h01C4(p, 1);
            AddPrim_h01C4(ot, p);
            q = (Dr_h01C4 *)D_1F800014_h01C4;
            D_1F800014_h01C4 = (u8 *)(q + 1);
            q->l = 1;
            q->c = 0xE1000220;
            AddPrim_h01C4(ot, q);
        }
    }
}

extern s32 D_80064198;
void func_80020478(void) {
    D_80064198 = 1;
}

void func_80020488(void) {
    D_80064198 = 0;
}

extern s32 D_8007E89C;
extern s32 D_8007E894;
extern s32 D_8006419C;
void func_80020494(s32 arg0, s32 arg1) {
    D_8007E89C = arg0;
    D_8007E894 = arg1;
    D_8006419C = 1;
}

void func_800204B4(void) {
    D_8006419C = 0;
}

extern s32 D_800641A0_h04C0 asm("D_800641A0");
extern void func_80094140_h04C0(s32) asm("func_80094140");
extern void func_80094318_h04C0(s32) asm("func_80094318");
extern s32 VSync_h04C0(s32) asm("VSync");
extern void func_80020E94_h04C0(s32, s32, s32) asm("func_80020E94");
extern s32 D_800A123C_h04C0 asm("D_800A123C");
extern s32 D_800A1240_h04C0 asm("D_800A1240");
extern s32 D_800A1274_h04C0 asm("D_800A1274");
extern void SetRotMatrix_h04C0(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h04C0(s32) asm("SetTransMatrix");
extern void func_80020D30_h04C0(s32, s32) asm("func_80020D30");
extern void func_8002FE30_h04C0(const char *, s32) asm("func_8002FE30");
/* Draw model m into ot and print how long each half took. */
void func_800204C0(s32 m, s32 ot) {
    s32 t, u;

    D_800641A0_h04C0 = (D_800641A0_h04C0 + 0x32) & 0xFFF;
    func_80094140_h04C0(m);
    func_80094318_h04C0(m);
    t = VSync_h04C0(1);
    func_80020E94_h04C0(m, D_800A123C_h04C0, D_800A1240_h04C0);
    t = VSync_h04C0(1) - t;
    u = VSync_h04C0(1);
    SetRotMatrix_h04C0(D_800A1274_h04C0);
    SetTransMatrix_h04C0(D_800A1274_h04C0);
    func_80020D30_h04C0(m, ot);
    u = VSync_h04C0(1) - u;
    func_8002FE30_h04C0("vertex tras = %d\n", t);
    func_8002FE30_h04C0("draw = %d\n", u);
}

typedef struct { u8 r, g, b, c; } CV_h05B0;
typedef struct { u8 p[0x2C]; u8 b2C, b2D, b2E, b2F, b30, b31, b32, b33; u8 p1[0x40]; u16 h74, h76; u8 p2[6]; u16 h7E, h80; s16 h82; u8 p3[0x174]; void *w1F8; } Ob_h05B0;
extern CV_h05B0 D_800A1244_h05B0 asm("D_800A1244");
extern CV_h05B0 D_8007E888_h05B0 asm("D_8007E888");
extern CV_h05B0 D_8007E88C_h05B0 asm("D_8007E88C");
extern CV_h05B0 D_8007E890_h05B0 asm("D_8007E890");
extern s32 D_8007E8A0_h05B0 asm("D_8007E8A0");
extern s32 D_8006419C_h05B0 asm("D_8006419C");
extern s32 D_8007E89C_h05B0 asm("D_8007E89C");
extern s32 D_8007E8A4_h05B0 asm("D_8007E8A4");
extern s32 D_8007E894_h05B0 asm("D_8007E894");
extern s32 D_8007E898_h05B0 asm("D_8007E898");
extern u8 D_800B61EC_h05B0 asm("D_800B61EC");
extern s32 D_80064198_h05B0 asm("D_80064198");
extern u32 D_1F800014_h05B0 asm("D_1F800014");
extern u32 D_1F80000C_h05B0 asm("D_1F80000C");
extern u8 D_8006B479_h05B0 asm("D_8006B479");
extern void func_800DE330_h05B0(s32, s32, s32) asm("func_800DE330");
extern void func_800A8798_h05B0(s32, s32, s32) asm("func_800A8798");
void func_800205B0(Ob_h05B0 *a, s32 b, s16 c, s32 d) {
    s32 n, d1;

    if (D_800A1244_h05B0.c & 1) {
        return;
    }
    D_8007E888_h05B0 = D_800A1244_h05B0;
    D_8007E88C_h05B0.r = D_8007E888_h05B0.r * a->b2C / 128;
    D_8007E88C_h05B0.g = D_8007E888_h05B0.g * a->b2D / 128;
    D_8007E88C_h05B0.b = D_8007E888_h05B0.b * a->b2E / 128;
    D_8007E890_h05B0.r = D_8007E888_h05B0.r * a->b30 / 128;
    D_8007E890_h05B0.g = D_8007E888_h05B0.g * a->b31 / 128;
    D_8007E890_h05B0.b = D_8007E888_h05B0.b * a->b32 / 128;
    D_8007E888_h05B0.r = D_8007E890_h05B0.r;
    D_8007E888_h05B0.g = D_8007E890_h05B0.g;
    D_8007E888_h05B0.b = D_8007E890_h05B0.b;
    D_8007E8A0_h05B0 = (a->h82 << 16) | a->h80;
    if ((D_8007E888_h05B0.c & 0x80) && D_8006419C_h05B0 != 0) {
        D_8007E8A4_h05B0 = D_8007E89C_h05B0;
        D_8007E898_h05B0 = D_8007E894_h05B0 << 16;
    } else {
        D_8007E898_h05B0 = a->h76 << 16;
        D_8007E8A4_h05B0 = a->h74;
    }
    if (!(a->h7E & 2)) {
        D_8007E8A4_h05B0 &= ~0x60;
        D_8007E8A4_h05B0 |= (D_8007E888_h05B0.c & 0xC) << 3;
    }
    D_8007E888_h05B0.c &= 0xF2;
    D_8007E8A4_h05B0 <<= 16;
    if (a->h7E & 2) {
        D_8007E888_h05B0.c |= 2;
    }
    if (a->h7E & 0x100) {
        D_8007E888_h05B0.c |= 1;
    }
    if (a->h7E & 0x20) {
        D_8007E888_h05B0.c |= 0x20;
    }
    if (a->h7E & 0x40) {
        D_8007E888_h05B0.c |= 0x40;
    }
    if (a->h7E & 0x80) {
        D_8007E888_h05B0.c |= 0x80;
    }
    if (a->w1F8 == &D_800B61EC_h05B0) {
        D_8007E888_h05B0.c |= 4;
    }
    if (D_80064198_h05B0 != 0) {
        D_8007E888_h05B0.c &= 0x9F;
    }
    n = 1;
    D_8007E890_h05B0.c = D_8007E88C_h05B0.c = (D_8007E888_h05B0.c & 2) | 0x34;
    if (D_8007E888_h05B0.c & 0x40) {
        n = 2;
    }
    {
    s32 sz;
    d1 = c;
    sz = n * 40;
    if (D_1F800014_h05B0 + d1 * sz <= D_1F80000C_h05B0) {
        if (D_8006B479_h05B0 == 0 || D_8006B479_h05B0 == 2) {
            func_800DE330_h05B0(c, b, d);
        } else {
            func_800A8798_h05B0(c, b, d);
        }
    }
}
}

typedef struct { u8 r, g, b, c; } CV_h096C;
typedef struct { u8 p[0x2C]; u8 b2C, b2D, b2E, b2F, b30, b31, b32, b33; u8 p1[0x40]; u16 h74, h76; u8 p2[6]; u16 h7E, h80; s16 h82; u8 p3[0x174]; void *w1F8; } Ob_h096C;
extern CV_h096C D_800A1244_h096C asm("D_800A1244");
extern CV_h096C D_8007E888_h096C asm("D_8007E888");
extern CV_h096C D_8007E88C_h096C asm("D_8007E88C");
extern CV_h096C D_8007E890_h096C asm("D_8007E890");
extern s32 D_8007E8A0_h096C asm("D_8007E8A0");
extern s32 D_8006419C_h096C asm("D_8006419C");
extern s32 D_8007E89C_h096C asm("D_8007E89C");
extern s32 D_8007E8A4_h096C asm("D_8007E8A4");
extern s32 D_8007E894_h096C asm("D_8007E894");
extern s32 D_8007E898_h096C asm("D_8007E898");
extern u8 D_800B61EC_h096C asm("D_800B61EC");
extern s32 D_80064198_h096C asm("D_80064198");
extern u32 D_1F800014_h096C asm("D_1F800014");
extern u32 D_1F80000C_h096C asm("D_1F80000C");
extern u8 D_8006B479_h096C asm("D_8006B479");
extern void func_800DEA18_h096C(s32, s32, s32) asm("func_800DEA18");
extern void func_800A8D98_h096C(s32, s32, s32) asm("func_800A8D98");
void func_8002096C(Ob_h096C *a, s32 b, s16 c, s32 d) {
    s32 n, d1;

    if (D_800A1244_h096C.c & 1) {
        return;
    }
    D_8007E888_h096C = D_800A1244_h096C;
    D_8007E88C_h096C.r = D_8007E888_h096C.r * a->b2C / 128;
    D_8007E88C_h096C.g = D_8007E888_h096C.g * a->b2D / 128;
    D_8007E88C_h096C.b = D_8007E888_h096C.b * a->b2E / 128;
    D_8007E890_h096C.r = D_8007E888_h096C.r * a->b30 / 128;
    D_8007E890_h096C.g = D_8007E888_h096C.g * a->b31 / 128;
    D_8007E890_h096C.b = D_8007E888_h096C.b * a->b32 / 128;
    D_8007E888_h096C.r = D_8007E890_h096C.r;
    D_8007E888_h096C.g = D_8007E890_h096C.g;
    D_8007E888_h096C.b = D_8007E890_h096C.b;
    D_8007E8A0_h096C = (a->h82 << 16) | a->h80;
    if ((D_8007E888_h096C.c & 0x80) && D_8006419C_h096C != 0) {
        D_8007E8A4_h096C = D_8007E89C_h096C;
        D_8007E898_h096C = D_8007E894_h096C << 16;
    } else {
        D_8007E898_h096C = a->h76 << 16;
        D_8007E8A4_h096C = a->h74;
    }
    if (!(a->h7E & 2)) {
        D_8007E8A4_h096C &= ~0x60;
        D_8007E8A4_h096C |= (D_8007E888_h096C.c & 0xC) << 3;
    }
    D_8007E888_h096C.c &= 0xF2;
    D_8007E8A4_h096C <<= 16;
    if (a->h7E & 2) {
        D_8007E888_h096C.c |= 2;
    }
    if (a->h7E & 0x100) {
        D_8007E888_h096C.c |= 1;
    }
    if (a->h7E & 0x20) {
        D_8007E888_h096C.c |= 0x20;
    }
    if (a->h7E & 0x40) {
        D_8007E888_h096C.c |= 0x40;
    }
    if (a->h7E & 0x80) {
        D_8007E888_h096C.c |= 0x80;
    }
    if (a->w1F8 == &D_800B61EC_h096C) {
        D_8007E888_h096C.c |= 4;
    }
    if (D_80064198_h096C != 0) {
        D_8007E888_h096C.c &= 0x9F;
    }
    n = 1;
    D_8007E890_h096C.c = D_8007E88C_h096C.c = (D_8007E888_h096C.c & 2) | 0x3C;
    if (D_8007E888_h096C.c & 0x40) {
        n = 2;
    }
    {
    s32 sz;
    d1 = c;
    sz = n * 52;
    if (D_1F800014_h096C + d1 * sz <= D_1F80000C_h096C) {
        if (D_8006B479_h096C == 0 || D_8006B479_h096C == 2) {
            func_800DEA18_h096C(c, b, d);
        } else {
            func_800A8D98_h096C(c, b, d);
        }
    }
}
}

typedef struct { u8 r, g, b, c; } Cl_h0D30;
typedef struct { s32 *w4p; } Q1_h0D30;
typedef struct { s32 w0; s32 *w4; } Q2_h0D30;
typedef struct { s16 h0, h2; s32 w4; } It_h0D30;
typedef struct { Q2_h0D30 *w0; u8 p[0x30]; Cl_h0D30 c34[0x12]; u8 p1[2]; u16 h7E; } Mo_h0D30;
extern Cl_h0D30 D_800A1244_h0D30 asm("D_800A1244");
extern void func_8009583C_h0D30(Mo_h0D30 *, s32, It_h0D30 **) asm("func_8009583C");
extern void func_800205B0_h0D30(Mo_h0D30 *, s32, s32, s32) asm("func_800205B0");
extern void func_8002096C_h0D30(Mo_h0D30 *, s32, s32, s32) asm("func_8002096C");
void func_80020D30(Mo_h0D30 *o, s32 a) {
    It_h0D30 *p;
    s32 i, j, m;
    s32 n = *o->w0->w4;

    o->h7E |= 0x100;
    for (i = 0; i < n; i++) {
        o->c34[i].r = 0x80;
        o->c34[i].g = 0x80;
        o->c34[i].b = 0x80;
        o->c34[i].c = (o->c34[i].c & 0x10) | 4;
        D_800A1244_h0D30 = o->c34[i];
        func_8009583C_h0D30(o, i, &p);
        m = *(s32 *)p;
        p = (It_h0D30 *)((s32 *)p + 1);
        for (j = 0; j < m; j++) {
            switch (p->h0) {
            case 0x24:
                func_800205B0_h0D30(o, p->w4, p->h2, a);
                break;
            case 0x2C:
                func_8002096C_h0D30(o, p->w4, p->h2, a);
                break;
            }
            p++;
        }
    }
}

extern u8 D_8006B479;
void func_80021518(void);
void func_80020EDC(void);
void func_80020E94(void) {
    if (D_8006B479 == 0 || D_8006B479 == 2) {
        func_80021518();
    } else {
        func_80020EDC();
    }
}

#define gte_ldv0_h0EDC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h0EDC() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_stlv_sv_h0EDC(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_rt_h0EDC() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_SetRotMatrix_h0EDC(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h0EDC(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s16 x, y, z, w; } Sv_h0EDC;
typedef struct { s8 x, y, z, w; } Nc_h0EDC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h0EDC;
typedef struct { u8 p[0x24]; Mt_h0EDC m; u8 p1[0x28]; } Bn_h0EDC;
typedef struct { s32 **w0; u8 p[0xB0]; Bn_h0EDC *wB4; } Kz_h0EDC;
extern void SetRotMatrix_h0EDC(Mt_h0EDC *) asm("SetRotMatrix");
extern void SetTransMatrix_h0EDC(Mt_h0EDC *) asm("SetTransMatrix");
extern void LoadAverageShort12_h0EDC(Sv_h0EDC *, Sv_h0EDC *, s32, s32, Sv_h0EDC *) asm("LoadAverageShort12");
extern void func_80020EDC_h0EDC(Kz_h0EDC *, Sv_h0EDC *, Nc_h0EDC *) asm("func_80020EDC");
void func_80020EDC_h0EDC(Kz_h0EDC *o, Sv_h0EDC *dst, Nc_h0EDC *nout) {
    Sv_h0EDC pad;
    Nc_h0EDC c;
    Sv_h0EDC s, a, b, pad2[2];
    Mt_h0EDC m0, m1;
    s32 *p = (s32 *)o->w0[1];
    s32 n = *p++;
    Bn_h0EDC *bn = o->wB4;
    s32 *q, *h;
    Nc_h0EDC *nrm;
    Sv_h0EDC *vtx;
    Mt_h0EDC *mt;
    s32 cnt, k, j, w1, w2, r1, r2;

    for (n = n - 1; n != -1; n--) {
        h = (s32 *)*p++;
        nrm = (Nc_h0EDC *)h[2];
        cnt = h[3];
        vtx = (Sv_h0EDC *)h[4];
        q = h + 5;
        for (cnt--; cnt != -1; cnt--) {
            k = *q++;
            mt = &bn[k >> 16].m;
            k &= 0xFFFF;
            SetRotMatrix_h0EDC(mt);
            SetTransMatrix_h0EDC(mt);
            do {
                c = *nrm;
                s.x = c.x << 5;
                s.y = c.y << 5;
                s.z = c.z << 5;
                gte_ldv0_h0EDC(&s);
                gte_rtv0_h0EDC();
                gte_stlv_sv_h0EDC(&s);
                if (s.x > 0xFFF) s.x = 0xFFF;
                if (s.x < -0xFFF) s.x = -0xFFF;
                if (s.y > 0xFFF) s.y = 0xFFF;
                if (s.y < -0xFFF) s.y = -0xFFF;
                if (s.z > 0xFFF) s.z = 0xFFF;
                if (s.z < -0xFFF) s.z = -0xFFF;
                nrm++;
                c.x = s.x >> 5;
                c.y = s.y >> 5;
                c.z = s.z >> 5;
                *nout++ = c;
                gte_ldv0_h0EDC(vtx);
                gte_rt_h0EDC();
                vtx++;
                gte_stlv_sv_h0EDC(dst);
                dst++;
            } while (--k != 0);
        }
        cnt = *q++;
        vtx = (Sv_h0EDC *)*q++;
        for (cnt--; cnt != -1; cnt--) {
            j = *q++;
            w1 = *q++;
            w2 = *q++;
            r1 = w1 >> 16;
            w1 &= 0xFFFF;
            r2 = w2 >> 16;
            w2 &= 0xFFFF;
            m0 = bn[w2].m;
            m1 = bn[w1].m;
            do {
                gte_SetRotMatrix_h0EDC(&m0);
                gte_SetTransMatrix_h0EDC(&m0);
                c = *nrm;
                s.x = c.x << 5;
                s.y = c.y << 5;
                s.z = c.z << 5;
                gte_ldv0_h0EDC(&s);
                gte_rtv0_h0EDC();
                gte_stlv_sv_h0EDC(&s);
                if (s.x > 0xFFF) s.x = 0xFFF;
                if (s.x < -0xFFF) s.x = -0xFFF;
                if (s.y > 0xFFF) s.y = 0xFFF;
                if (s.y < -0xFFF) s.y = -0xFFF;
                if (s.z > 0xFFF) s.z = 0xFFF;
                if (s.z < -0xFFF) s.z = -0xFFF;
                nrm += 2;
                c.x = s.x >> 5;
                c.y = s.y >> 5;
                c.z = s.z >> 5;
                *nout++ = c;
                gte_ldv0_h0EDC(vtx);
                gte_rt_h0EDC();
                vtx++;
                gte_stlv_sv_h0EDC(&a);
                gte_SetRotMatrix_h0EDC(&m1);
                gte_SetTransMatrix_h0EDC(&m1);
                gte_ldv0_h0EDC(vtx);
                gte_rt_h0EDC();
                vtx++;
                gte_stlv_sv_h0EDC(&b);
                LoadAverageShort12_h0EDC(&a, &b, r2, r1, dst);
                dst++;
            } while (--j != 0);
        }
    }
}

#define gte_ldv0_h1518(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h1518() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_stlv_sv_h1518(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_rt_h1518() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_SetRotMatrix_h1518(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h1518(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s16 x, y, z, w; } Sv_h1518;
typedef struct { s8 x, y, z, w; } Nc_h1518;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1518;
typedef struct { u8 p[0x24]; Mt_h1518 m; u8 p1[0x28]; } Bn_h1518;
typedef struct { s32 **w0; u8 p[0xB0]; Bn_h1518 *wB4; } Kz_h1518;
extern void SetRotMatrix_h1518(Mt_h1518 *) asm("SetRotMatrix");
extern void SetTransMatrix_h1518(Mt_h1518 *) asm("SetTransMatrix");
extern void LoadAverageShort12_h1518(Sv_h1518 *, Sv_h1518 *, s32, s32, Sv_h1518 *) asm("LoadAverageShort12");
extern void func_80021518_h1518(Kz_h1518 *, Sv_h1518 *, Nc_h1518 *) asm("func_80021518");
void func_80021518_h1518(Kz_h1518 *o, Sv_h1518 *dst, Nc_h1518 *nout) {
    Sv_h1518 pad;
    Nc_h1518 c;
    Sv_h1518 s, a, b, pad2[2];
    Mt_h1518 m0, m1;
    s32 *p = (s32 *)o->w0[1];
    s32 n = *p++;
    Bn_h1518 *bn = o->wB4;
    s32 *q, *h;
    Nc_h1518 *nrm;
    Sv_h1518 *vtx;
    Mt_h1518 *mt;
    s32 cnt, k, j, w1, w2, r1, r2;

    for (n = n - 1; n != -1; n--) {
        h = (s32 *)*p++;
        nrm = (Nc_h1518 *)h[2];
        cnt = h[3];
        vtx = (Sv_h1518 *)h[4];
        q = h + 5;
        for (cnt--; cnt != -1; cnt--) {
            k = *q++;
            mt = &bn[k >> 16].m;
            k &= 0xFFFF;
            SetRotMatrix_h1518(mt);
            SetTransMatrix_h1518(mt);
            do {
                c = *nrm;
                s.x = c.x << 5;
                s.y = c.y << 5;
                s.z = c.z << 5;
                gte_ldv0_h1518(&s);
                gte_rtv0_h1518();
                gte_stlv_sv_h1518(&s);
                if (s.x > 0x1FF) s.x = 0x1FF;
                if (s.x < -0x200) s.x = -0x200;
                if (s.y > 0x1FF) s.y = 0x1FF;
                if (s.y < -0x200) s.y = -0x200;
                if (s.z > 0x1FF) s.z = 0x1FF;
                if (s.z < -0x200) s.z = -0x200;
                nrm++;
                c.x = s.x >> 2;
                c.y = s.y >> 2;
                c.z = s.z >> 2;
                *nout++ = c;
                gte_ldv0_h1518(vtx);
                gte_rt_h1518();
                vtx++;
                gte_stlv_sv_h1518(dst);
                dst++;
            } while (--k != 0);
        }
        cnt = *q++;
        vtx = (Sv_h1518 *)*q++;
        for (cnt--; cnt != -1; cnt--) {
            j = *q++;
            w1 = *q++;
            w2 = *q++;
            r1 = w1 >> 16;
            w1 &= 0xFFFF;
            r2 = w2 >> 16;
            w2 &= 0xFFFF;
            m0 = bn[w2].m;
            m1 = bn[w1].m;
            do {
                gte_SetRotMatrix_h1518(&m0);
                gte_SetTransMatrix_h1518(&m0);
                c = *nrm;
                s.x = c.x << 5;
                s.y = c.y << 5;
                s.z = c.z << 5;
                gte_ldv0_h1518(&s);
                gte_rtv0_h1518();
                gte_stlv_sv_h1518(&s);
                if (s.x > 0x1FF) s.x = 0x1FF;
                if (s.x < -0x200) s.x = -0x200;
                if (s.y > 0x1FF) s.y = 0x1FF;
                if (s.y < -0x200) s.y = -0x200;
                if (s.z > 0x1FF) s.z = 0x1FF;
                if (s.z < -0x200) s.z = -0x200;
                nrm += 2;
                c.x = s.x >> 2;
                c.y = s.y >> 2;
                c.z = s.z >> 2;
                *nout++ = c;
                gte_ldv0_h1518(vtx);
                gte_rt_h1518();
                vtx++;
                gte_stlv_sv_h1518(&a);
                gte_SetRotMatrix_h1518(&m1);
                gte_SetTransMatrix_h1518(&m1);
                gte_ldv0_h1518(vtx);
                gte_rt_h1518();
                vtx++;
                gte_stlv_sv_h1518(&b);
                LoadAverageShort12_h1518(&a, &b, r2, r1, dst);
                dst++;
            } while (--j != 0);
        }
    }
}

typedef struct { s32 a[4]; } Q21B54;
typedef struct { u8 c[4]; } C21B54;
typedef struct { Q21B54 q; C21B54 c; s32 w14; s32 w18; } E21B54;
extern E21B54 D_8007E8A8_z8[] asm("D_8007E8A8");
void f_21C0C_z8(void) asm("func_80021C0C");
void func_80021B54(s32 arg0, Q21B54 *arg1, C21B54 *arg2, s32 arg3, s32 arg4) {
    if (arg0 < 3) {
        if (arg1 == NULL) {
            f_21C0C_z8();
        }
        D_8007E8A8_z8[arg0].q = *arg1;
        D_8007E8A8_z8[arg0].c = *arg2;
        D_8007E8A8_z8[arg0].w14 = arg3;
        D_8007E8A8_z8[arg0].w18 = arg4;
    }
}

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
} Unk8007E8A8;
extern Unk8007E8A8 D_8007E8A8[];
void func_80021C0C(s32 arg0) {
    if (arg0 < 3) {
        D_8007E8A8[arg0].unk14 = 0;
    }
}

typedef struct { s16 x, y, z, w; } S4_h1C38;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1C38;
typedef struct { s32 x, y, z, wC; u8 r, g, b, p; s32 w14, w18; } Lt_h1C38;
extern void memset_h1C38(void *, s32, s32) asm("memset");
extern Lt_h1C38 D_8007E8A8_h1C38[] asm("D_8007E8A8");
extern s32 SquareRoot0_h1C38(s32) asm("SquareRoot0");
extern void VectorNormalSS_h1C38(S4_h1C38 *, S4_h1C38 *) asm("VectorNormalSS");
extern u8 D_8006B479_h1C38 asm("D_8006B479");
extern void SetLightMatrix_h1C38(Mt_h1C38 *) asm("SetLightMatrix");
extern void SetColorMatrix_h1C38(Mt_h1C38 *) asm("SetColorMatrix");
void func_80021C38(S4_h1C38 *p, s32 f) {
    Mt_h1C38 l, c;
    S4_h1C38 d;
    s32 i;

    memset_h1C38(&l, 0, 32);
    memset_h1C38(&c, 0, 32);
    for (i = 0; i < 3; i++) {

        s32 n, k, v;
        d.x = D_8007E8A8_h1C38[i].x - p->x;
        d.y = D_8007E8A8_h1C38[i].y - p->y;
        d.z = D_8007E8A8_h1C38[i].z - p->z;
        n = SquareRoot0_h1C38(d.x * d.x + d.y * d.y + d.z * d.z);
        VectorNormalSS_h1C38(&d, &d);
        if (D_8006B479_h1C38 == 0) {
            v = D_8007E8A8_h1C38[i].w14 - (n * (D_8007E8A8_h1C38[i].w18 << 3) >> 12);
        } else {
            v = D_8007E8A8_h1C38[i].w14 - (n * D_8007E8A8_h1C38[i].w18 >> 12);
        }
        if (v < 0) {
            v = 0;
        }
        if (v > 0x7FFF) {
            v = 0x7FFF;
        }
        d.x = d.x * v >> 12;
        d.y = d.y * v >> 12;
        d.z = d.z * v >> 12;
        if (f != 0) {
            l.m[i][0] = -d.x;
            l.m[i][1] = -d.y;
            l.m[i][2] = -d.z;
        } else {
            l.m[i][0] = d.x;
            l.m[i][1] = d.y;
            l.m[i][2] = d.z;
        }
        c.m[0][i] = D_8007E8A8_h1C38[i].r << 4;
        c.m[1][i] = D_8007E8A8_h1C38[i].g << 4;
        c.m[2][i] = D_8007E8A8_h1C38[i].b << 4;
    }
    SetLightMatrix_h1C38(&l);
    SetColorMatrix_h1C38(&c);
}

typedef struct { s16 x, y, z, w; } S4_h1E9C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1E9C;
typedef struct { s32 x, y, z, wC; u8 r, g, b, p; s32 w14, w18; } Lt_h1E9C;
extern Lt_h1E9C D_8007E8A8_h1E9C[] asm("D_8007E8A8");
extern u8 D_8006B479_h1E9C asm("D_8006B479");
extern void memset_h1E9C(void *, s32, s32) asm("memset");
extern s32 SquareRoot0_h1E9C(s32) asm("SquareRoot0");
extern void VectorNormalSS_h1E9C(S4_h1E9C *, S4_h1E9C *) asm("VectorNormalSS");
extern void PushMatrix_h1E9C(void) asm("PushMatrix");
extern void PopMatrix_h1E9C(void) asm("PopMatrix");
extern s32 MulMatrix_h1E9C(Mt_h1E9C *, Mt_h1E9C *) asm("MulMatrix");
extern s32 SetLightMatrix_h1E9C(Mt_h1E9C *) asm("SetLightMatrix");
extern s32 SetColorMatrix_h1E9C(Mt_h1E9C *) asm("SetColorMatrix");
void func_80021E9C(S4_h1E9C *p, Mt_h1E9C *mm, s32 f) {
    Mt_h1E9C l, c;
    S4_h1E9C d;
    s32 i;

    memset_h1E9C(&l, 0, 32);
    memset_h1E9C(&c, 0, 32);
    for (i = 0; i < 3; i++) {
        s32 n, k, v;
        d.x = D_8007E8A8_h1E9C[i].x - p->x;
        d.y = D_8007E8A8_h1E9C[i].y - p->y;
        d.z = D_8007E8A8_h1E9C[i].z - p->z;
        n = SquareRoot0_h1E9C(d.x * d.x + d.y * d.y + d.z * d.z);
        VectorNormalSS_h1E9C(&d, &d);
if (D_8006B479_h1E9C == 0) {
v = D_8007E8A8_h1E9C[i].w14 - (n * (D_8007E8A8_h1E9C[i].w18 << 3) >> 12);
} else {
v = D_8007E8A8_h1E9C[i].w14 - (n * D_8007E8A8_h1E9C[i].w18 >> 12);
}
        if (v < 0) {
            v = 0;
        }
        if (v > 0x7FFF) {
            v = 0x7FFF;
        }
        d.x = d.x * v >> 12;
        d.y = d.y * v >> 12;
        d.z = d.z * v >> 12;
        if (f != 0) {
            l.m[i][0] = -d.x;
            l.m[i][1] = -d.y;
            l.m[i][2] = -d.z;
        } else {
            l.m[i][0] = d.x;
            l.m[i][1] = d.y;
            l.m[i][2] = d.z;
        }
        PushMatrix_h1E9C();
        MulMatrix_h1E9C(&l, mm);
        PopMatrix_h1E9C();
        c.m[0][i] = D_8007E8A8_h1E9C[i].r << 4;
        c.m[1][i] = D_8007E8A8_h1E9C[i].g << 4;
        c.m[2][i] = D_8007E8A8_h1E9C[i].b << 4;
    }
    SetLightMatrix_h1E9C(&l);
    SetColorMatrix_h1E9C(&c);
}

typedef struct { u32 tag, c0, c1, c2; } Pk_h2128;
typedef struct { s16 x, y, w, h; } Rc_h2128;
typedef struct { u8 t0, t1, t2, len; u32 c0, c1; } Dr_h2128;
extern Dr_h2128 D_8007E900_h2128 asm("D_8007E900");
extern void AddPrim_h2128(void *, void *) asm("AddPrim");
void func_80022128(void *ot, Pk_h2128 *p) {
    if ((p->tag & 0xFFFFFF) != 0xFFFFFF && p != 0) {
    Pk_h2128 *n;
    u8 *q;
    Rc_h2128 r;
    Pk_h2128 *u;
    r.x = 0;
    r.y = 0;
    r.w = 0x100;
    r.h = 0x100;
    u = (Pk_h2128 *)((u32)p | 0x80000000);
    q = (u8 *)u + (((u8 *)u)[3] * 4 + 4);
    n = (Pk_h2128 *)(q + 0xC);
    if ((n->c0 & 0xFF000000) == 0xE2000000 && (Pk_h2128 *)((n->tag & 0xFFFFFF) | 0x80000000) == u) {
        D_8007E900_h2128.len = 2;
        D_8007E900_h2128.c0 = 0xE2000000;
        D_8007E900_h2128.c1 = 0;
        D_8007E900_h2128.c0 = n->c0;
        AddPrim_h2128(ot, &D_8007E900_h2128);
    }
    }
}

extern s32 D_80071C78;
extern s32 D_8007E7A4;
extern s32 D_800641A4;
extern s32 D_800641A8;
extern s32 D_800641AC;
extern s32 D_800641B0;
extern s32 D_800641C4;
extern s32 D_8006B488;
void func_800221E0(void) {
    D_80071C78 = 2;
    D_8007E7A4 = 0;
    D_800641A4 = 0x76543201;
    D_800641A8 = 0x76543201;
    D_800641AC = 0x3210;
    D_800641B0 = 0x3210;
    D_800641C4 = 1;
    D_8006B488 = 0;
}

extern s32 D_800641A4;
extern s32 D_800641A8;
extern s32 D_800641AC;
extern s32 D_800641B0;

u32 func_80022238(s32 port, s32 idx) {
    u32 map;
    if (D_800641C4 == 0) {
        switch (port) {
            case 0:
                map = D_800641A4;
                break;
            case 1:
                map = D_800641AC;
                break;
            case 2:
                map = D_800641A8;
                break;
            case 3:
                map = D_800641B0;
                break;
        }
    } else {
        switch (port) {
            case 0:
            case 2:
                map = 0x76543201;
                break;
            case 1:
            case 3:
                map = 0x3210;
                break;
        }
    }
    return (map >> (idx * 4)) & 0xF;
}

extern s32 D_800641C8[];

void func_8002232C(u16 *pad) {
    s32 port;
    u16 out;
    s32 i;
    if (D_8006B479 == 0 || D_8006B479 == 2) {
        port = 0;
    } else {
        port = 2;
    }
    out = *pad & 0xF000;
    if (*pad & 0x800) {
        out = (*pad & 0xF000) | 0x800;
    }
    if (*pad & 0x100) {
        out |= 0x100;
    }
    if (func_80022238(port | 1, 2) == 2) {
        if (*pad & 0x200) {
            out |= 0x200;
        }
        if (*pad & 0x400) {
            out |= 0x400;
        }
    } else {
        if (*pad & 0x200) {
            out |= 0x400;
        }
        if (*pad & 0x400) {
            out |= 0x200;
        }
    }
    for (i = 0; i < 8; i++) {
        if (*pad & D_800641C8[func_80022238(port, i)]) {
            out |= (u16)D_800641C8[i];
        }
    }
    *pad = out;
}

extern s32 D_800641C0;

u16 func_80022474(u16 arg0) {
    u16 pad;
    pad = arg0;
    if (D_800641C0 == 0) {
        func_8002232C(&pad);
    }
    if (D_8006B479 == 2 && D_800641C0 == 0) {
        if (pad & 0x200) {
            pad = (pad | 0x20) & ~0x200;
        }
        if (pad & 0x400) {
            pad = (pad | 0x40) & ~0x400;
        }
    }
    return pad;
}

void func_80022508(void) {
}

void func_80022510(u8 *arg0) {
    s32 port;
    u8 t;
    if (D_8006B479 == 0 || D_8006B479 == 2) {
        port = 1;
    } else {
        port = 3;
    }
    if (D_800641C4 == 0 && D_800641C0 == 0 && func_80022238(port, 0) == 1) {
        t = arg0[0x18];
        arg0[0x18] = arg0[0x16];
        arg0[0x16] = t;
        t = arg0[0x19];
        arg0[0x19] = arg0[0x17];
        arg0[0x17] = t;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/main", func_800225A4);

typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h25BC;
void func_800225BC(Mx_h25BC *in, Mx_h25BC *out) {
    s32 a[3][3];
    s32 b[3][3];
    s32 i, j, d;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            a[i][j] = in->m[i][j];
        }
    }
    d = ((a[0][0] * a[1][1] >> 12) * a[2][2] >> 12) + ((a[1][0] * a[2][1] >> 12) * a[0][2] >> 12) + ((a[2][0] * a[0][1] >> 12) * a[1][2] >> 12) - ((a[0][0] * a[2][1] >> 12) * a[1][2] >> 12) - ((a[1][0] * a[0][1] >> 12) * a[2][2] >> 12) - ((a[2][0] * a[1][1] >> 12) * a[0][2] >> 12);
    if (d != 0) {
        b[0][0] = a[1][1] * a[2][2] - a[1][2] * a[2][1];
        b[0][1] = a[0][2] * a[2][1] - a[0][1] * a[2][2];
        b[0][2] = a[0][1] * a[1][2] - a[0][2] * a[1][1];
        b[1][0] = a[1][2] * a[2][0] - a[1][0] * a[2][2];
        b[1][1] = a[0][0] * a[2][2] - a[0][2] * a[2][0];
        b[1][2] = a[0][2] * a[1][0] - a[0][0] * a[1][2];
        b[2][0] = a[1][0] * a[2][1] - a[2][0] * a[1][1];
        b[2][1] = a[2][0] * a[0][1] - a[0][0] * a[2][1];
        b[2][2] = a[0][0] * a[1][1] - a[1][0] * a[0][1];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                out->m[i][j] = b[i][j] / d;
            }
        }
        out->t[0] = 0;
        out->t[1] = 0;
        out->t[2] = 0;
    }
}
