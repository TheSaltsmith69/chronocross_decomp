#include "game.h"

/*
 * main was its own object file in the original build, compiled with -G8: small
 * globals are not split into %hi/%lo pairs, and D_8006CE2C, which that file
 * owned, is reached through $gp. See the rules for this file in the Makefile.
 */

__asm__(".extern D_8006CE2C, 4"); /* gives the assembler its size, so it uses $gp */

extern Pad D_8007E9E8;            /* the controller, ... */
extern u8 D_8007EAA8[];           /* ... and what the library writes, 0x24 bytes each */

#define TEST_MEMORY     ((u32 *)0x80200000)   /* past the 2 MB of a console */
#define TEST_MEMORY_END 0x8077FFFF

void func_80022974(void);
void func_80028648(void);
void func_80042B10(void *stack);
void func_8031BCF8(void);

/* Set everything up, enter the programs into the list and run them: the field first, or the title
 * if D_8006B3F7 is 0. */
int main(void) {
    char name[32];
    u32 *p;

    ResetCallback();
    func_80022974();
    func_80042B10((void *)0x801FFF90);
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
            do { do { do { /* FAKE: the loops */
                func_80028614(fd);
            } while (0); } while (0); } while (0);
        }
    }
    func_8001A350();
    func_8001A654();
    func_8001ABA4();
    func_8001C0E4();
    func_8001A9BC();
    D_8006B43E = 1;
    D_8006CE2C.last = 0;
    if (D_8006B3F7 == 0) {
        D_8006CE2C.now = PROGRAM_TITLE;
    } else {
        D_8006CE2C.now = PROGRAM_FIELD;
    }
    if (D_8006B3F4 != 0) {
        Program *e;
        s32 fd;
        s32 size;

        func_8031BCF8();
        fd = PCopen("c:/work/cdrom/prog/title.prg", 0, 0);
        size = PClseek(fd, 0, 2);
        PClseek(fd, 0, 0);
        func_8003DB84((u8 *)func_80042AE0 + size);
        PCread(fd, func_80042AE0, size);
        func_80028614(fd);
        e = &D_80072418[D_8006CE2C.now];
        func_8003FA64();
        func_8009C60C();
        e->run();
    }
    func_8001A448();
    if (D_8006B3F7 != 0) {
        D_8006B457 = 0;
    }
    func_8001A994();
    func_8001B638();
    if ((D_8007E9E8.held & PAD_CANCEL) && D_8006B3F7 == 0 && D_8006B3F4 == 0) {
        PadStopCom();
        PadInitDirect(D_8007EAA8, D_8007EAA8 + 0x24);
        PadStartCom();
        if (D_8006B3F5 == 0) {
            /* fill the memory that only such a machine has with "break 7", to catch wrong jumps */
            p = TEST_MEMORY;
            do {
                *p++ = 0x7000D;
            } while ((u32)p <= TEST_MEMORY_END);
        }
    }
    func_8001A14C();
}
