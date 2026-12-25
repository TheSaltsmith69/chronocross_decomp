#include "field.h"
#include "game.h"

/* The buttons as the player has set them; the window of the game over screen, the inverse of a matrix. */

extern s32 gButtonBits[8];        /* the buttons that can be changed */
extern DR_TWIN gWindowReset;

/* Drawing was stopped at rest and goes on in ot. If rest is a polygon with a texture window (DRAW_SCROLL),
 * the window has to be set again: its packet is the second one behind the polygon. */
void drawContinueWindow(u32 *ot, s32 rest) {
    u32 *prim = (u32 *)rest;

    if ((prim[0] & 0xFFFFFF) != 0xFFFFFF && prim != 0) {
        DR_TWIN *window;
        u8 *following;
        RECT r;
        u32 *poly;

        r.x = 0;
        r.y = 0;
        r.w = 256;
        r.h = 256;
        poly = (u32 *)((u32)prim | 0x80000000);
        following = (u8 *)poly + (((P_TAG *)poly)->len * 4 + 4);
        window = (DR_TWIN *)(following + sizeof(DR_TWIN));
        if ((window->code[0] & 0xFF000000) == 0xE2000000 && (u32 *)((*(u32 *)window & 0xFFFFFF) | 0x80000000) == poly) {
            setlen(&gWindowReset, 2);
            gWindowReset.code[0] = 0xE2000000;
            gWindowReset.code[1] = 0;
            gWindowReset.code[0] = window->code[0];
            AddPrim(ot, &gWindowReset);
        }
    }
}

/* The settings of a new game. The buttons are 4 bits each: action 0 (OK) is button 1 (X),
 * action 1 (cancel) button 0 (circle): the other way round than PAD_OK and PAD_CANCEL. */
#define BUTTONS   0x76543201
#define BUTTONS2  0x3210

/* The settings. */
void settingsReset(void) {
    gSaveSettings = 2;
    gWindowFrame = 0;
    gButtonsField = BUTTONS;
    gButtonsFieldMore = BUTTONS;
    gButtonsBattle = BUTTONS2;
    gButtonsBattleMore = BUTTONS2;
    gButtonsStandard = 1;
    gPlayTime = 0;
}

/* The button for an action. list: 0: in the field, 2: in battle; 1, 3: there for the sticks
 * (action 0: swapped?) and pressing them (action 2). */
s32 buttonForAction(s32 list, s32 action) {
    u32 map;

    if (gButtonsStandard == 0) {
        switch (list) {
        case 0:
            map = gButtonsField;
            break;
        case 1:
            map = gButtonsBattle;
            break;
        case 2:
            map = gButtonsFieldMore;
            break;
        case 3:
            map = gButtonsBattleMore;
            break;
        }
    } else {
        switch (list) {
        case 0:
        case 2:
            map = BUTTONS;
            break;
        case 1:
        case 3:
            map = BUTTONS2;
            break;
        }
    }
    return (map >> (action * 4)) & 0xF;
}

/* Change buttons to the actions they are set to. */
void buttonsMap(u16 *pad) {
    s32 list;
    u16 out;
    s32 i;

    if (gProgramKind == 0 || gProgramKind == 2) {
        list = 0;
    } else {
        list = 2;
    }
    out = *pad & 0xF000;
    if (*pad & 0x800) {
        out = (*pad & 0xF000) | 0x800;
    }
    if (*pad & 0x100) {
        out |= 0x100;
    }
    /* L3 and R3 */
    if (buttonForAction(list | 1, 2) == 2) {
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
        if (*pad & gButtonBits[buttonForAction(list, i)]) {
            out |= (u16)gButtonBits[i];
        }
    }
    *pad = out;
}

/* The same; in the menu L3 is OK and R3 cancels. */
u16 buttonsToActions(u16 buttons) {
    u16 pad;

    pad = buttons;
    if (gButtonsUnmapped == 0) {
        buttonsMap(&pad);
    }
    if (gProgramKind == 2 && gButtonsUnmapped == 0) {
        if (pad & 0x200) {
            pad = (pad | PAD_OK) & ~0x200;
        }
        if (pad & 0x400) {
            pad = (pad | PAD_CANCEL) & ~0x400;
        }
    }
    return pad;
}

/* Called when the controllers have been read. */
void mainNothing3(void) {
}

/* Swap the two sticks if they are set that way. */
void sticksSwap(Controller *controller) {
    s32 list;
    u8 t;

    if (gProgramKind == 0 || gProgramKind == 2) {
        list = 1;
    } else {
        list = 3;
    }
    if (gButtonsStandard == 0 && gButtonsUnmapped == 0 && buttonForAction(list, 0) == 1) {
        t = controller->stickX;
        controller->stickX = controller->rightX;
        controller->rightX = t;
        t = controller->stickY;
        controller->stickY = controller->rightY;
        controller->rightY = t;
    }
}

/* A call to the BIOS (B0, 0x51: Krom2RawAdd). */
INCLUDE_ASM("asm/nonmatchings/game/buttons", biosFontGet);

/* The inverse of a matrix, without its translation. */
void matrixInverse(MATRIX *matrix, MATRIX *out) {
    s32 src[3][3];
    s32 cofactors[3][3];
    s32 i, j, det;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            src[i][j] = matrix->m[i][j];
        }
    }
    det = ((src[0][0] * src[1][1] >> 12) * src[2][2] >> 12) + ((src[1][0] * src[2][1] >> 12) * src[0][2] >> 12) + ((src[2][0] * src[0][1] >> 12) * src[1][2] >> 12) - ((src[0][0] * src[2][1] >> 12) * src[1][2] >> 12) - ((src[1][0] * src[0][1] >> 12) * src[2][2] >> 12) - ((src[2][0] * src[1][1] >> 12) * src[0][2] >> 12);
    if (det != 0) {
        cofactors[0][0] = src[1][1] * src[2][2] - src[1][2] * src[2][1];
        cofactors[0][1] = src[0][2] * src[2][1] - src[0][1] * src[2][2];
        cofactors[0][2] = src[0][1] * src[1][2] - src[0][2] * src[1][1];
        cofactors[1][0] = src[1][2] * src[2][0] - src[1][0] * src[2][2];
        cofactors[1][1] = src[0][0] * src[2][2] - src[0][2] * src[2][0];
        cofactors[1][2] = src[0][2] * src[1][0] - src[0][0] * src[1][2];
        cofactors[2][0] = src[1][0] * src[2][1] - src[2][0] * src[1][1];
        cofactors[2][1] = src[2][0] * src[0][1] - src[0][0] * src[2][1];
        cofactors[2][2] = src[0][0] * src[1][1] - src[1][0] * src[0][1];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                out->m[i][j] = cofactors[i][j] / det;
            }
        }
        out->t[0] = 0;
        out->t[1] = 0;
        out->t[2] = 0;
    }
}
