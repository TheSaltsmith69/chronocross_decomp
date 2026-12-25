#ifndef SHOP_PARTS_H
#define SHOP_PARTS_H

/* What several of the files next to this one use. */

typedef union { u8 text[12]; s32 w[3]; } NumText;
extern const u8 gFormatShopCount[], gFormatTraderCount[], gFormatTraderNumber[], gSmithFormat2[];

#endif
