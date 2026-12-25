#include "field.h"
#include "game.h"

/* Who has joined, the program of the battle, the memory card. */

void _bu_init(void);
void StartCARD(void);
void battleProgram(void);
void battleTestProgram(void);

/* 0: this character has joined, -1: not. */
s32 charHasJoined(s32 character) {
    if (character < 44) {
        SaveData *save = &gSave;
        s32 *w = &save->recruited[character >> 5];
        s32 bit = 1 << (character & 0x1F);

        if (*w & bit) {
            return 0;
        }
    }
    return -1;
}

/* The battle. */
void programsAddBattle(void) {
    programAdd("battle(now construction) 1999/3/3", battleTestProgram, PROGRAM_BATTLE_TEST);
    programAdd("do not select!!!!!", battleProgram, PROGRAM_BATTLE);
}

/* Start the memory card. */
void memcardStart(void) {
    InitCARD(0);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
}

/* The memory card must not take the controllers away. */
void memcardKeepPad(void) {
    ChangeClearPAD(0);
}
