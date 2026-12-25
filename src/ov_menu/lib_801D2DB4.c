#include "common.h"

extern void _new_card_h2DB4() asm("_new_card");
extern s32 _card_write_h2DB4(s32, s32, u8 *) asm("_card_write");
extern s32 _card_read_h2DB4(s32, s32, u8 *) asm("_card_read");
extern s32 func_80018DD4_h2DB4(s32) asm("func_80018DD4");
extern void bzero_h2DB4(void *, s32) asm("bzero");
/* Write one memory card frame and read it back until it matches. */
s32 cardWriteChecked(s32 ch, s32 sec, u8 *buf) {
    u8 tmp[0x80];
    s32 n;
    u8 *t;
    u8 *p;
    s32 i;
    u8 x;
    u8 *p2;
    s32 i2;
    u8 x2;

    n = 0;
    p = buf;
    x = 0;
    n = 0;
    for (i = 0x7E; i >= 0; i--) {
        x ^= *p++;
    }
    *p = x;
    while (1) {
        if (n >= 8) {
            return 0;
        }
        _new_card_h2DB4();
        if (_card_write_h2DB4(ch, sec, buf) != 1) {
            return 0;
        }
        while (!(func_80018DD4_h2DB4(ch >> 4) & 1)) {
        }
        t = tmp;
        bzero_h2DB4(t, 0x80);
        _new_card_h2DB4();
        if (_card_read_h2DB4(ch, sec, t) == 1) {
            while (!(func_80018DD4_h2DB4(ch >> 4) & 1)) {
            }
        }
        p2 = tmp;
        x2 = 0;
        for (i2 = 0x7E; i2 >= 0; i2--) {
            x2 ^= *p2++;
        }
        if (buf[0x7F] == x2) {
            return 1;
        }
        n++;
    }
}
