#include "common.h"

/* Repairs for the memory card code of the BIOS, which is in RAM. The names that begin with _ are most likely Sony's, the others
 * are our own. */

/* The BIOS sends the card one byte too many when it asks for its state: put a nop there. */
INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", _patch_card_info);

/* Goes to 0xDF80 (_copy_memcard_patch): a delay before the interrupt of the card is acknowledged. */
INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", cardDelayCode);

/* Goes to 0xDFAC: wait until the signal of the card is over. */
INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", cardIrqCode);

/* The jumps to these two, which go into the code of the BIOS. */
INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", cardPatchJumps);

/* Let the first interrupt handler of the card jump to cardIrqCode. */
INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", _patch_card);

/* Let the one for commands jump to cardDelayCode. */
INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", _patch_card2);

INCLUDE_ASM("asm/nonmatchings/lib/libcard/patch", _copy_memcard_patch);
