#include "common.h"

typedef struct { s32 state, size; u16 next; u8 name[0x16]; } CardEntry;
typedef struct { u8 v[0x20]; } Bytes32;
typedef struct { u8 v[4]; } Bytes4;
extern u8 gCardFormatFrame[];
extern CardEntry gCardFormatEntries[];
extern s32 gCardFormatBroken[];
extern void bzero(void *, s32);
extern s32 cardWriteChecked(s32, s32, u8 *);
extern void _new_card(void);
extern s32 _card_read(s32, s32, u8 *);
extern s32 _card_status(s32);
extern s32 _card_load(s32);

/* Read one frame of a memory card and wait for it; 1: it worked. */
static __inline__ s32 cardReadFrame(s32 channel, s32 sec, u8 *buf) {
    _new_card();
    if (_card_read(channel, sec, buf) == 1) {
        while (!(_card_status(channel >> 4) & 1)) {
        }
        return 1;
    }
    return 0;
}

/* Write frame 0, which begins with MC. */
static __inline__ s32 cardWriteHead(s32 channel, u8 *buf) {
    bzero(buf, 0x80);
    buf[0] = 'M';
    buf[1] = 'C';
    return cardWriteChecked(channel, 0, buf);
}

/* Format a memory card: 15 free directory entries, 20 empty entries for broken frames, then the head. 1: it worked. */
s32 _card_format(s32 channel) {
    s32 i;

    for (i = 0; i < 15; i++) {
        CardEntry *entry;
        bzero(gCardFormatFrame, 0x80);
        entry = &gCardFormatEntries[i];
        bzero(entry, 0x20);
        gCardFormatEntries[i].state = 0xA0;
        gCardFormatEntries[i].size = 0;
        gCardFormatEntries[i].next = 0xFFFF;
        *(Bytes32 *)gCardFormatFrame = *(Bytes32 *)entry;
        if (cardWriteChecked(channel, i + 1, gCardFormatFrame) != 1) {
            return 0;
        }
    }
    for (i = 0; i < 20; i++) {
        gCardFormatBroken[i] = -1;
        bzero(gCardFormatFrame, 0x80);
        *(Bytes4 *)gCardFormatFrame = *(Bytes4 *)&gCardFormatBroken[i];
        if (cardWriteChecked(channel, i + 16, gCardFormatFrame) != 1) {
            return 0;
        }
    }
    if (cardWriteHead(channel, gCardFormatFrame) != 1) {
        return 0;
    }
    bzero(gCardFormatFrame, 0x80);
    if (cardReadFrame(channel, 0, gCardFormatFrame) != 1) {
        return 0;
    }
    _new_card();
    if (_card_load(channel) != 1) {
        return 0;
    }
    while (!(_card_status(channel >> 4) & 1)) {
    }
    return 1;
}
