#include "common.h"

typedef struct { s32 w0, w4; u16 h8; u8 p[0x16]; } Ce_h2EE4;
typedef struct { u8 v[0x20]; } C32_h2EE4;
typedef struct { u8 v[4]; } C4_h2EE4;
extern s32 _card_format_h2EE4(s32) asm("_card_format");
extern u8 D_801F3F68_h2EE4[] asm("D_801F3F68");
extern Ce_h2EE4 D_801F3D38_h2EE4[] asm("D_801F3D38");
extern s32 D_801F3F18_h2EE4[] asm("D_801F3F18");
extern void bzero_h2EE4(void *, s32) asm("bzero");
extern s32 cardWriteChecked_h2EE4(s32, s32, u8 *) asm("cardWriteChecked");
extern void _new_card_h2EE4(void) asm("_new_card");
extern s32 _card_read_h2EE4(s32, s32, u8 *) asm("_card_read");
extern s32 func_80018DD4_h2EE4(s32) asm("func_80018DD4");
extern s32 func_80018D54_h2EE4(s32) asm("func_80018D54");
static __inline__ s32 rd_h2EE4(s32 ch, s32 sec, u8 *buf) {
    _new_card_h2EE4();
    if (_card_read_h2EE4(ch, sec, buf) == 1) {
        while (!(func_80018DD4_h2EE4(ch >> 4) & 1)) {
        }
        return 1;
    }
    return 0;
}
static __inline__ s32 wr_h2EE4(s32 ch, u8 *buf) {
    bzero_h2EE4(buf, 0x80);
    buf[0] = 'M';
    buf[1] = 'C';
    return cardWriteChecked_h2EE4(ch, 0, buf);
}
s32 _card_format_h2EE4(s32 ch) {
    s32 i;

    for (i = 0; i < 15; i++) {
        Ce_h2EE4 *e;
        bzero_h2EE4(D_801F3F68_h2EE4, 0x80);
        e = &D_801F3D38_h2EE4[i];
        bzero_h2EE4(e, 0x20);
        D_801F3D38_h2EE4[i].w0 = 0xA0;
        D_801F3D38_h2EE4[i].w4 = 0;
        D_801F3D38_h2EE4[i].h8 = 0xFFFF;
        *(C32_h2EE4 *)D_801F3F68_h2EE4 = *(C32_h2EE4 *)e;
        if (cardWriteChecked_h2EE4(ch, i + 1, D_801F3F68_h2EE4) != 1) {
            return 0;
        }
    }
    for (i = 0; i < 20; i++) {
        D_801F3F18_h2EE4[i] = -1;
        bzero_h2EE4(D_801F3F68_h2EE4, 0x80);
        *(C4_h2EE4 *)D_801F3F68_h2EE4 = *(C4_h2EE4 *)&D_801F3F18_h2EE4[i];
        if (cardWriteChecked_h2EE4(ch, i + 16, D_801F3F68_h2EE4) != 1) {
            return 0;
        }
    }
    if (wr_h2EE4(ch, D_801F3F68_h2EE4) != 1) {
        return 0;
    }
    bzero_h2EE4(D_801F3F68_h2EE4, 0x80);
    if (rd_h2EE4(ch, 0, D_801F3F68_h2EE4) != 1) {
        return 0;
    }
    _new_card_h2EE4();
    if (func_80018D54_h2EE4(ch) != 1) {
        return 0;
    }
    while (!(func_80018DD4_h2EE4(ch >> 4) & 1)) {
    }
    return 1;
}
