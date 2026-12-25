#include "common.h"

extern void _new_card();
extern s32 _card_write(s32, s32, u8 *);
extern s32 _card_read(s32, s32, u8 *);
extern s32 _card_status(s32);
extern void bzero(void *, s32);
/* Write one memory card frame and read it back until it matches. */
s32 cardWriteChecked(s32 channel, s32 sec, u8 *buf) {
    u8 tmp[0x80];
    s32 n;
    u8 *t;
    u8 *written;
    s32 i;
    u8 x;
    u8 *readBack;
    s32 left;
    u8 checksum;

    n = 0;
    written = buf;
    x = 0;
    n = 0;
    for (i = 0x7E; i >= 0; i--) {
        x ^= *written++;
    }
    *written = x;
    while (1) {
        if (n >= 8) {
            return 0;
        }
        _new_card();
        if (_card_write(channel, sec, buf) != 1) {
            return 0;
        }
        while (!(_card_status(channel >> 4) & 1)) {
        }
        t = tmp;
        bzero(t, 0x80);
        _new_card();
        if (_card_read(channel, sec, t) == 1) {
            while (!(_card_status(channel >> 4) & 1)) {
            }
        }
        readBack = tmp;
        checksum = 0;
        for (left = 0x7E; left >= 0; left--) {
            checksum ^= *readBack++;
        }
        if (buf[0x7F] == checksum) {
            return 1;
        }
        n++;
    }
}
