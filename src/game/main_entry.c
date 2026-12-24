#include "common.h"

/*
 * main was its own object file in the original build, compiled with -G8: small
 * globals are not split into %hi/%lo pairs, and D_8006CE2C, which that file
 * owned, is reached through $gp. See the rules for this file in the Makefile.
 */

typedef struct {
    u32 lo : 4;
    u32 hi : 4;
    u32 rest : 24;
} Mode;

typedef struct {
    s32 unk0;
    void (*func)(void);
    s32 unk8;
} ModeEntry;

extern Mode D_8006CE2C;
extern u8 D_8006B3F4, D_8006B3F5, D_8006B3F7, D_8006B43E, D_8006B457;
__asm__(".extern D_8006CE2C, 4"); /* gives the assembler its size, so it uses $gp */
extern s32 D_80042AE4, func_80042AE0;
extern ModeEntry D_80072418[];
extern u16 D_8007E9E8;
extern u8 D_8007EAA8[];
s32 PCopen(char *, s32, s32);
s32 PClseek(s32, s32, s32);
s32 PCread(s32, void *, s32);
int main(void) {
    char name[32];
    u32 *p;

    ResetCallback();
    func_80022974();
    func_80042B10(0x801FFF90);
    if (D_8006B3F7 == 0) {
        if (D_80042AE4 == 0) {
            func_80028648();
        }
        if (D_8006B3F7 == 0) {
            s32 fd;
            s32 size;

            fd = PCopen("c:/work/cdrom/prog/debug.prg", 0, 0);
            size = PClseek(fd, 0, 2) + 3;
            size &= ~3;
            PClseek(fd, 0, 0);
            PCread(fd, (void *)0x80300000, size);
            do { do { do {
            func_80028614(fd);
            } while (0); } while (0); } while (0); /* FAKE */
        }
    }
    func_8001A350();
    func_8001A654();
    func_8001ABA4();
    func_8001C0E4();
    func_8001A9BC();
    D_8006B43E = 1;
    D_8006CE2C.lo = 0;
    if (D_8006B3F7 == 0) {
        D_8006CE2C.hi = 5;
    } else {
        D_8006CE2C.hi = 2;
    }
    if (D_8006B3F4 != 0) {
        ModeEntry *e;
        s32 fd;
        s32 size;

        func_8031BCF8();
        fd = PCopen("c:/work/cdrom/prog/title.prg", 0, 0);
        size = PClseek(fd, 0, 2);
        PClseek(fd, 0, 0);
        func_8003DB84(func_80042AE0 + size);
        PCread(fd, (void *)func_80042AE0, size);
        func_80028614(fd);
        e = &D_80072418[D_8006CE2C.hi];
        func_8003FA64();
        func_8009C60C();
        e->func();
    }
    func_8001A448();
    if (D_8006B3F7 != 0) {
        D_8006B457 = 0;
    }
    func_8001A994();
    func_8001B638();
    if ((D_8007E9E8 & 0x40) && D_8006B3F7 == 0 && D_8006B3F4 == 0) {
        PadStopCom();
        PadInitDirect(D_8007EAA8, D_8007EAA8 + 0x24);
        PadStartCom();
        if (D_8006B3F5 == 0) {
            p = (u32 *)0x80200000;
            do {
                *p++ = 0x7000D;
            } while ((u32)p <= 0x8077FFFF);
        }
    }
    func_8001A14C();
}
