#ifndef MENU_PARTS_H
#define MENU_PARTS_H

/* What several of the files next to this one use. */

extern const MATRIX gMenuNoTurn;   /* no rotation */
extern const RECT gElementTextureArea, gElementVramArea;
extern const u8 gLynxName[], gFormat2[], gLevelText[], gFormat1[], gRightStickText[], gLeftStickText[];

/* The part of the screen that both frames draw to */
#define menuClipSet(X, Y, W, H) { \
    setRECT(&gDrawBuffers[0].draw.clip, X, Y, W, H); \
    setRECT(&gDrawBuffers[1].draw.clip, X, Y, W, H); \
}

#endif
