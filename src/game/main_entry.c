#include "game.h"

/*
 * main was its own object file in the original build, compiled with -G8: small
 * globals are not split into %hi/%lo pairs, and gProgramState, which that file
 * owned, is reached through $gp. See the rules for this file in the Makefile.
 */

__asm__(".extern gProgramState, 4"); /* gives the assembler its size, so it uses $gp */

extern Pad gControllers;            /* the controller, ... */
extern u8 gPadBuffers[];           /* ... and what the library writes, 0x24 bytes each */

#define TEST_MEMORY     ((u32 *)0x80200000)   /* past the 2 MB of a console */
#define TEST_MEMORY_END 0x8077FFFF

void ExitCriticalSection(void);
void PCinit(void);
void stackSet(void *stack);
void func_8031BCF8(void);

/* Set everything up, enter the programs into the list and run them: the field first, or the title
 * if gNoTestTools is 0. */
int main(void) {
    char name[32];
    u32 *word;

    ResetCallback();
    ExitCriticalSection();
    stackSet((void *)0x801FFF90);
    if (gNoTestTools == 0) {
        if (gProgramRestarted == 0) {
            PCinit();
        }
        if (gNoTestTools == 0) {
            s32 pcFile;
            s32 size;

            pcFile = PCopen("c:/work/cdrom/prog/debug.prg", 0, 0);
            size = PClseek(pcFile, 0, 2) + 3;
            size &= ~3;
            PClseek(pcFile, 0, 0);
            PCread(pcFile, (void *)0x80300000, size);
            do { do { do { /* FAKE: the loops */
                PCclose(pcFile);
            } while (0); } while (0); } while (0);
        }
    }
    machineInit();
    vblankInit();
    programsAddField();
    programsAddBattle();
    programsAddTest();
    gPauseAllowed = 1;
    gProgramState.last = 0;
    if (gNoTestTools == 0) {
        gProgramState.now = PROGRAM_TITLE;
    } else {
        gProgramState.now = PROGRAM_FIELD;
    }
    if (gDevMachine != 0) {
        Program *program;
        s32 pcFile;
        s32 size;

        func_8031BCF8();
        pcFile = PCopen("c:/work/cdrom/prog/title.prg", 0, 0);
        size = PClseek(pcFile, 0, 2);
        PClseek(pcFile, 0, 0);
        memSetStart((u8 *)programPlace + size);
        PCread(pcFile, programPlace, size);
        PCclose(pcFile);
        program = &gPrograms[gProgramState.now];
        instructionCacheClear();
        initActors();
        program->run();
    }
    filesInit();
    if (gNoTestTools != 0) {
        gTimeShifterAllowed = 0;
    }
    mainInit();
    newGameInit();
    if ((gControllers.held & PAD_CANCEL) && gNoTestTools == 0 && gDevMachine == 0) {
        PadStopCom();
        PadInitDirect(gPadBuffers, gPadBuffers + 0x24);
        PadStartCom();
        if (gFromDisc == 0) {
            /* fill the memory that only such a machine has with "break 7", to catch wrong jumps */
            word = TEST_MEMORY;
            do {
                *word++ = 0x7000D;
            } while ((u32)word <= TEST_MEMORY_END);
        }
    }
    programsRun();
}
