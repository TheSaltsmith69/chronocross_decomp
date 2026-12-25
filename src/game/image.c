#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* Pictures and packed files. */

/* Load the pictures of a file. Type 0x1100: picture, 0x1101: colors, each with its own way to place it:
 * 1: at (x, y) with the offset from the file, 2: the place from the file moved by (x, y), others: as the file says. */
s32 imagesLoad(void *file, s16 how, s16 x, s16 y, s16 clutHow, s16 clutX, s16 clutY) {
    RECT r;
    s32 i, n, type;
    u16 *entry;

    if (file == 0) {
        return 1;
    }
    n = *(s32 *)file;
    entry = (u16 *)((u8 *)file + (n * 4 + 4));
    for (i = 0; i < n; i++) {
        type = *(s32 *)entry;
        entry += 2;
#define load(how, x0, y0) \
            switch ((s16)how) { \
            case 1: \
                r.x = x0 + entry[2]; \
                r.y = y0 + entry[3]; \
                break; \
            case 2: \
                r.x = x0 + entry[0] + entry[2]; \
                r.y = y0 + entry[1] + entry[3]; \
                break; \
            default: \
                r.x = entry[0] + entry[2]; \
                r.y = entry[1] + entry[3]; \
                break; \
            } \
            entry += 4; \
            r.w = *entry++; \
            r.h = *entry++; \
            LoadImage(&r, entry); \
            entry += r.w * r.h;
        if (type == 0x1100) {
            load(how, x, y)
        } else if (type == 0x1101) {
            load(clutHow, clutX, clutY)
        } else {
            return 1;
        }
    }
    return 0;
}

/* Load a picture (TIM) to where the file says. */
void timLoad(s32 *tim) {
    RECT unused;
    s32 *block = tim + 2;

    if (tim[1] & 8) {
        block = (s32 *)((u8 *)block + tim[2]);
        LoadImage((RECT *)(tim + 3), tim + 5);
    }
    tim = block;
    LoadImage((RECT *)(tim + 1), tim + 3);
}

/* The same to another place; 0, 0: where the file says. */
void timLoadAt(void *file, s32 clutX, s32 clutY, s32 x, s32 y) {
    RECT r;
    Tim *tim = file;
    TimBlock *block = &tim->first;

    if (tim->flags & 8) {
        block = (TimBlock *)((u8 *)block + block->size);
        r = tim->first.place;
        if (clutX | clutY) {
            r.x = clutX;
            r.y = clutY;
        }
        LoadImage(&r, tim->first.data);
    }
    clutX = (s32)block; /* FAKE: decides registers */
    r = ((TimBlock *)clutX)->place;
    if (x | y) {
        r.x = x;
        r.y = y;
    }
    LoadImage(&r, ((TimBlock *)clutX)->data);
}

/* Reads a packed file bit by bit. */
typedef struct {
    u8 *src;
    u8 mask;          /* the next bit */
    s32 byte;
    s32 count;        /* bytes so far */
} BitReader;
extern u8 instructionCacheFill[];     /* code that is not needed any more: the window */

/* The test for the end is from a program that reads with getc: a byte is never -1. */
#define nextByte(b) \
    if (b->mask == 0x80) { \
        b->byte = *b->src++; \
        if (b->byte == -1) { \
            errorPrint(gInputBitText); \
        } \
        b->count++; \
    }

/* The next bit; not 0 if it is set. */
static inline s32 readBit(BitReader *reader) {
    s32 r;

    nextByte(reader)
    r = reader->byte & reader->mask;
    reader->mask >>= 1;
    if (reader->mask == 0) {
        reader->mask = 0x80;
    }
    return r;
}

/* The next n bits, the highest one first. */
static inline u32 readBits(BitReader *reader, s32 n) {
    u32 bit = 1 << (n - 1);
    u32 r = 0;

    while (bit != 0) {
        nextByte(reader)
        if (reader->byte & reader->mask) {
            r |= bit;
        }
        bit >>= 1;
        reader->mask >>= 1;
        if (reader->mask == 0) {
            reader->mask = 0x80;
        }
    }
    return r;
}

/* Unpack (LZSS). Bit 1: a byte follows; 0: 12 bits for the place in the window, 4 for the length. */
void lzssUnpack(BitReader *reader, u8 *dst) {
    u8 *out = dst;
    s32 windowPos;
    u8 *window = instructionCacheFill;
    s32 byte, from, n, i;

    reader->src += 0xC;
    windowPos = 1;
    while (1) {
        if (readBit(reader) != 0) {
            byte = readBits(reader, 8);
            *out++ = byte;
            window[windowPos] = byte;
            windowPos = (windowPos + 1) & 0xFFF;
        } else {
            from = readBits(reader, 12);
            if (from == 0) {
                break;
            }
            n = readBits(reader, 4) + 1;
            for (i = 0; i <= n; i++) {
                byte = window[(from + i) & 0xFFF];
                *out++ = byte;
                window[windowPos] = byte;
                windowPos = (windowPos + 1) & 0xFFF;
            }
        }
    }
}

/* Begin to read bits at src. */
static inline void startReader(void *src, BitReader *reader) {
    reader->src = src;
    reader->byte = 0;
    reader->mask = 0x80;
    reader->count = 0;
}

/* Unpack to memory that is there already. */
void unpackTo(void *src, u8 *dst) {
    BitReader b;

    startReader(src, &b);
    lzssUnpack(&b, dst);
}

/* Unpack to new memory. */
Resource *unpackNew(void *src, s32 owner) {
    BitReader b;
    void *dst = memAlloc(unpackedSize(src), owner, 1);

    startReader(src, &b);
    lzssUnpack(&b, dst);
    return dst;
}

/* Size when it is unpacked. */
u32 unpackedSize(void *file) {
    return ((u32 *)file)[1];
}

/* Always 0. */
s32 unpackNothing(void) {
    return 0;
}

/* The next bit. */
s32 bitReaderBit(BitReader *reader) {
    return readBit(reader) != 0;
}

/* The next n bits. */
u32 bitReaderBits(BitReader *reader, s32 n) {
    return readBits(reader, n);
}

/* Start to read. */
void bitReaderStart(void *src, BitReader *reader) {
    startReader(src, reader);
}
