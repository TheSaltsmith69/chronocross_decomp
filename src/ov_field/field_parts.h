#ifndef FIELD_PARTS_H
#define FIELD_PARTS_H

/* What several of the files next to this one use. */

void DecDCTReset(s32 mode);

/* FAKE: &gFieldMap.objects[i], but the sum the other way round */
#define OBJECT_AT(i) ((FieldObject *)((i) * sizeof(FieldObject) + (u32)gFieldMap.objects))
#define COMMAND ((u8 *)(gScriptObject->pc + (s32)gScriptCode)) /* FAKE: gScriptCode[gScriptObject->pc + n] */

s32 discCheck(s32 n);
void ailmentsDraw(u32 *ot, s32 n);
void speedMarkDraw(s32 x, s32 y, u32 *ot, s32 n, s32 isFast);
void ailmentsSpeedPrepare(void);
void fieldGraphicsInit(void);
void clutSetStp(u32 *clut, s32 n);

#endif
