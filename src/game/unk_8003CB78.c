#include "common.h"
#include "game.h"

/* The buffers for packets, and the memory that is given out piece by piece. */

/* A piece of memory; the data comes right after this. The last one has no `next`. */
typedef struct MemBlock {
    struct MemBlock *next;
    u32 prev : 21;           /* address / 4, see prevOf */
    u32 kind : 3;            /* 0: free, else whose it is: 1 miya, 2 yoshi, 3 hig, 4 kazu, 5 other, 6 ohno, 7 ker (see frameUpdate) */
    u32 rest : 8;
} MemBlock;
#define blockOf(p) ((MemBlock *)((u8 *)(p) - sizeof(MemBlock)))
#define linkTo(b) (((u32)(b) & 0x7FFFFF) >> 2)
#define prevOf(b) ((MemBlock *)((((b)->prev & 0x7FFFFF) << 2) | 0x80000000))

extern u8 *D_8007EE20[2];             /* packet buffers */
extern s32 D_8007EE1C;                /* size of each */
extern s32 D_8007EE28[2];             /* [0]: the one in use */
extern u8 *D_8007EE38;                /* its start */
extern u8 *D_8007EE30[2];             /* the last frame's packets: end, start */
extern s32 D_8006B3FC;                /* so much is kept free at the end */
extern u8 *D_8007EE40[2];             /* the same for the developers' tools: buffers, ... */
extern u8 *D_8007EE18;                /* ... next free packet */
extern u8 D_805F5F78[];               /* only developers' machines have memory there */
extern u8 D_806097F8[];

extern MemBlock *D_8007EE54;          /* first block */
extern MemBlock *D_8007EE48;          /* last block */
extern char *D_8007EE4C;              /* name for the next block, for the tools */
extern u32 D_8007EE50;                /* who asked for it: return address, for the tools */
extern u8 D_8007EE5C;                 /* its kind */
extern s32 D_8006B430;                /* free memory, ... */
extern s32 D_8006B434;                /* ... the largest piece, ... */
extern u8 *D_8006B438;                /* ... an address in that */
extern s8 D_8006B3EC;                 /* the tools watch the memory */
extern u8 D_805EDE78[];               /* end of a stack for the error display */

/* Developers' tools, not on the disc. */
u8 func_8033B4B4(void);               /* check all blocks */
void func_80336E48(void);
void func_803395E8(void);             /* show the error */
void func_8033C9A8(MemBlock *);       /* a new block */
void func_8033CB60(MemBlock *);       /* one that is gone */
void func_8033CAA0(void);             /* the list has changed */
#define WATCHED (D_8006B3F4 != 0 && D_8006B3EC != 0)

void redScreenShow(void);             /* red screen */
void *memTake(s32 size, s32 top);
s32 memLargest(void);

#define returnAddress(r) __asm__ volatile ("sw $31, 0(%0)" : : "r"(&r) : "memory")

/* Call it with a stack of its own. */
#define showError() \
    __asm__ volatile ("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(D_805EDE78) : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "memory"); \
    func_803395E8(); \
    __asm__ volatile ("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");

/* Make the packet buffers. */
void packetBuffersMake(s32 size, s32 top) {
    u8 *p;

    D_8007EE1C = size;
    memNameNext("packet buffer");
    p = memAlloc(size * 2, top, 1);
    D_8007EE20[0] = p;
    D_8007EE20[1] = p + size;
    D_8007EE40[0] = D_805F5F78;
    D_8007EE40[1] = D_806097F8;
    D_1F800014 = p;
    D_8007EE38 = p;
    D_8006B3FC = 0;
    D_1F80000C = p + D_8007EE1C;
}

/* Start a frame with buffer i. */
void packetBufferUse(s32 i) {
    u8 *p;

    D_8007EE30[1] = D_8007EE38;
    D_8007EE30[0] = D_1F800014;
    p = D_8007EE20[i];
    D_8007EE28[0] = i;
    D_8007EE18 = D_8007EE40[i];
    D_1F800014 = p;
    D_8007EE38 = p;
    D_1F80000C = p + D_8007EE1C - D_8006B3FC - 0x400;
}

/* Give them back. */
void packetBuffersFree(void) {
    memFree(D_8007EE20[0]);
    D_8007EE20[0] = 0;
    D_8007EE20[1] = 0;
    D_1F80000C = 0;
    D_1F800014 = 0;
}

/* Add a copy of the packet. */
void packetAddCopy(void *ot, DR_TPAGE *packet) {
    DR_TPAGE *p = (DR_TPAGE *)D_1F800014;

    *p = *packet;
    D_1F800014 = (u8 *)(p + 1);
    AddPrim(ot, p);
}

/* "The size of the heap changes" */
const char D_800635F4[] = "\203q\201[\203v\203T\203C\203Y\225\317\215X";

/* "There ain't no memory! / total / largest / wanted" */
#define NO_MEMORY "\203\201\203\202\203\212\202\252\202\313\202\245\201I\ntotal %6x\n\215\305\221\345    %6x\n\227v\213\201    %6x\n"

/* Get a block, the first that fits: from the start or (top) from the end of the memory. 0: there is none. */
void *memTake(s32 size, s32 top) {
    MemBlock *b, *next, *rest, *x;
    s32 p;
    u32 w;
    u32 w3;

    if (WATCHED) {
        func_8033B4B4();
    }
    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    if (top == 0) {
        b = D_8007EE54;
        do {
            if (b->kind == 0) {
                next = b->next;
                p = (s32)(b + 1);
                if ((s32)next - p >= size) {
                    /* b->kind = D_8007EE5C; */
                    w3 = (((u32 *)b)[1] & 0xFF1FFFFF) | ((D_8007EE5C & 7) << 21);
                    do {} while (0); /* FAKE: only steers scheduling */
                    p = size + sizeof(MemBlock);
                    ((u32 *)b)[1] = w3;
                    do {} while (0); /* FAKE: only steers scheduling */
                    x = next;
                    rest = (MemBlock *)((u8 *)b + p);
                    if (x != rest && (u32)((u8 *)x - (u8 *)rest) >= sizeof(MemBlock)) {
                        rest->kind = 0;
                        w = (u32)b->next;
                        rest->next = (MemBlock *)w;
                        rest->prev = linkTo(b);
                        x = b->next;
                        next->prev = linkTo(rest);
                        b->next = rest;
                    }
                    if (WATCHED) {
                        func_8033C9A8(b);
                        func_8033CAA0();
                    }
                    goto done;
                }
            }
            b = b->next;
            if (b == D_8007EE48) {
                memLargest();
                func_80029DD8(NO_MEMORY, D_8006B430, D_8006B434, size);
                showError()
                return 0;
            }
        } while (1);
    } else {
        b = D_8007EE48;
    previous:
        if (b->prev == 0) {
            memLargest();
            func_80029DD8(NO_MEMORY, D_8006B430, D_8006B434, size);
            showError()
            return 0;
        }
        b = prevOf(b);
        if (b->kind == 0) {
            next = b->next;
            p = (s32)(b + 1);
            if ((s32)next - p >= size) {
                rest = (MemBlock *)((u8 *)next - (size + sizeof(MemBlock)));
                if (rest != b && (u32)((u8 *)rest - (u8 *)b) >= sizeof(MemBlock)) {
                    rest->next = next;
                    rest->prev = linkTo(b);
                    next->prev = linkTo(rest);
                    b->next = rest;
                    x = rest;
                    b = x;
                }
                /* b->kind = D_8007EE5C. FAKE: rest, w and x are used again for it, which decides their registers */
                rest = (MemBlock *)0xFF1FFFFF;
                x = (MemBlock *)(u32)D_8007EE5C;
                w = ((u32 *)b)[1];
                w &= (u32)rest;
                x = (MemBlock *)((u32)x & 7);
                x = (MemBlock *)((u32)x << 21);
                w |= (u32)x;
                ((u32 *)b)[1] = w;
                if (WATCHED) {
                    func_8033C9A8(b);
                    func_8033CAA0();
                }
                goto done;
            }
        }
        goto previous;
    }
    if (WATCHED) {    /* never gets here */
        func_8033C9A8(b);
        func_8033CAA0();
    }
done:
    return b + 1;
}

/* Get a block at an address. */
Resource *memAllocAt(s32 size, void *address) {
#define at ((s32)address)
    u32 link;
    MemBlock *b, *next, *rest, *x;
    MemBlock *want = blockOf(at);
    u32 ra;
    u32 kind;

    returnAddress(ra);
    kind = 7;
    D_8007EE5C = kind;
    D_8007EE50 = ra;
    if (WATCHED) {
        func_8033B4B4();
    }
    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    b = D_8007EE48;
    while (1) {
        if (b->prev == 0) {
            if (D_8006B3F4 == 0) {
                RECT r;    /* players see a cyan screen */

                r.x = 0;
                r.y = 0;
                r.w = 0x280;
                r.h = 0xE0;
                ClearImage(&r, 0, 0xFF, 0xFF);
                DrawSync(0);
                VSync(50);
            }
            memLargest();
            /* "no memory at all" ("zettai", which is also in "absolute address"); FAKE: want is used again */
            func_80029DD8("\220\342\221\316" NO_MEMORY, (want = (MemBlock *)D_8006B430), (want = (MemBlock *)D_8006B434), size);
            showError()
            return 0;
        }
        b = prevOf(b);
        if (b->kind == 0) {
            next = b->next;
            if ((s32)next - at >= size && (s32)want >= (s32)b) {
                x = next;
                rest = (MemBlock *)(at + size);
                if (rest != x) {
                    rest->kind = 0;
                    rest->next = x;
                    link = (u32)want & 0x7FFFFF;
                    rest->prev = link >> 2;
                    x->prev = linkTo(rest);
                    x = rest;
                    b->next = x;
                    if (WATCHED) {
                        func_8033C9A8(rest);
                    }
                }
                if (want != b) {
                    want->next = x;
                    want->prev = linkTo(b);
                    x->prev = linkTo(want);
                    b->next = want;
                    b = want;
                }
                want = (MemBlock *)(D_8007EE5C & 7); /* FAKE: used again so that it gets its register first */
                b->kind = (u32)want;
                if (WATCHED) {
                    func_8033C9A8(b);
                    func_8033CAA0();
                }
                want = b + 1;
                return (Resource *)want;
            }
        }
    }
#undef at
}

#define findBlock(p, found) \
    for (b = D_8007EE54; b != 0; b = b->next) { \
        if (b == blockOf(p)) { \
            found = 1; \
            break; \
        } \
    }

/* Make a block smaller. */
void memShrink(void *p, s32 size) {
    MemBlock *block;
    MemBlock *next;
    MemBlock *rest;

    if (WATCHED) {
        MemBlock *b;
        u8 found = 0;

        func_8033B4B4();
        findBlock(p, found)
        if (!found) {
            func_80029DD8("MCB\202\315\221\266\215\335\202\265\202\334\202\271\202\361\n%x\n", p);    /* "no such MCB" */
            return;
        }
    }
    next = blockOf(p)->next;
    block = blockOf(p);
    if ((u8 *)next - (u8 *)p < size) {
        func_80029DD8("\202\305\202\251\202\242\203T\203C\203Y\202\311resize\n");    /* "resize to a big size" */
        return;
    }
    rest = (MemBlock *)((u8 *)block + (size + sizeof(MemBlock)));
    if (next == rest || (u32)((u8 *)next - (u8 *)rest) < sizeof(MemBlock)) {
        return;
    }
    rest->kind = block->kind;
    rest->next = blockOf(p)->next;
    rest->prev = linkTo(block);
    next->prev = linkTo(rest);
    blockOf(p)->next = rest;
    if (WATCHED) {
        func_8033CAA0();
    }
    memFree(rest + 1);
}

static inline u8 isBlock(void *p) {
    MemBlock *b;
    u8 found = 0;

    findBlock(p, found)
    return found;
}

/* Free a block, together with free ones next to it. */
void memFree(void *p) {
    MemBlock *block, *prev, *next;

    if (WATCHED) {
        MemBlock *b;
        u8 found = 0;

        func_8033B4B4();
        findBlock(p, found)
        if (!found) {
            func_80029DD8("free error\n%x\n", p);
            return;
        }
    } else if (!isBlock(p)) {
        redScreenShow();
        return;
    }
    block = blockOf(p);
    block->kind = 0;
    if (block->prev != 0) {
        prev = prevOf(block);
        if (prev->kind == 0) {
            prev->next = block->next;
            next = block->next;
            block = prev;
            next->prev = linkTo(block);
        }
    }
    next = block->next;
    if (next->kind == 0) {
        block->next = next->next;
        next = next->next;
        next->prev = linkTo(block);
    }
    if (WATCHED) {
        func_8033CB60(block);
        func_8033CAA0();
    }
}

/* Move a block up to the end of the free memory after it. Returns where it is now. */
void *memMoveUp(void *p) {
    MemBlock *block = blockOf(p);
    MemBlock *free = block->next;
    MemBlock *x, *data;
    u8 *to;
    s32 distance, size;

    if (free == D_8007EE48) {
        return p;
    }
    if (free->kind != 0) {
        return p;
    }
    data = free + 1;
    distance = (u8 *)free->next - (u8 *)data;
    if ((u32)distance < 0x10) {
        return p;
    }
    block->next = free->next;
    x = free->next;
    x->prev = linkTo(block);
    size = (u8 *)free - (u8 *)p;
    if (WATCHED) {
        func_8033CB60(free);
    }
    to = (u8 *)p + distance;
    memmove(to + sizeof(MemBlock), p, size);
    x = block;
    block = (MemBlock *)to;
    block->next = x->next;
    x->next = block;
    block->prev = linkTo(x);
    x = block->next;
    x->prev = linkTo(block);
    block->kind = x->kind;    /* bug: the kind of the block after it, not its own (never 0, so only the tools notice) */
    if (WATCHED) {
        func_8033C9A8(block);
        func_8033CAA0();
    }
    memFree(p);
    return block + 1;
}

/* The kind for the next memTake. */
void memSetKind(s32 kind) {
    D_8007EE5C = kind;
}

/* As malloc. */
void *memAllocTop(s32 size, s32 unused, s32 kind) {
    u32 ra;

    returnAddress(ra);
    kind = 7;    /* FAKE: in the register of an argument */
    D_8007EE5C = kind;
    D_8007EE50 = ra;
    return memTake(size, 1);
}

/* As malloc, with the end of the memory it comes from (as memTake) and whose it is. */
void *memAlloc(s32 size, s32 top, s32 kind) {
    u32 ra;

    returnAddress(ra);
    D_8007EE5C = kind;
    D_8007EE50 = ra;
    return memTake(size, top);
}

/* This is the memory to give out. */
void memInit(void *start, s32 size) {
    MemBlock *first = start;
    MemBlock *end;

    D_8007EE54 = first;
    end = (MemBlock *)((u8 *)first + size) - 1;
    first->prev = 0;
    first->next = end;
    first->kind = 0;
    D_8007EE48 = end;
    end->prev = linkTo(first);
    D_8007EE5C = 1;
    end->next = 0;
    end->kind = 1;
    if (D_8006B3F7 == 0) {
        func_80336E48();
        func_8033CAA0();
    }
}

static inline void measure(void) {
    MemBlock *b = D_8007EE54;

    D_8006B430 = 0;
    D_8006B434 = 0;
    for (; b != 0; b = b->next) {
        s32 size = ((u8 *)b->next - (u8 *)b) & 0x7FFFFF;

        if (b->next == 0) {
            size = 0;
        }
        if (b->kind == 0) {
            if (D_8006B434 < size) {
                D_8006B438 = (u8 *)b + 0x40;
                D_8006B434 = size;
            }
            D_8006B430 += size;
        }
    }
}

/* The largest block there can be. */
s32 memLargest(void) {
    measure();
    return D_8006B434 - sizeof(MemBlock);
}

/* All free memory. */
s32 memTotalFree(void) {
    measure();
    return D_8006B430;
}

/* Let the tools check all blocks. (Without them it returns nothing sensible.) */
u8 memCheck(void) {
    if (WATCHED) {
        return func_8033B4B4();
    }
}

/* Name the next block. */
void memNameNext(void *name) {
    D_8007EE4C = name;
}

/* The memory starts here now: programs before it have become longer or shorter. */
void memSetStart(void *start) {
    MemBlock *b = D_8007EE54;
    MemBlock *next;
    u32 link;

    if (D_8006B3F4 != 0 && (u32)b->next < (u32)((MemBlock *)start + 1)) {
        func_80029DD8((char *)D_800635F4);
        VSync(60);
        func_803395E8();
        VSync(60);
        func_803395E8();
        return;
    }
    link = linkTo(start);
    next = b->next;
    b = start;
    next->prev = link;
    D_8007EE54 = b;
    b->prev = 0;
    b->next = next;
    b->kind = 0;
    if (D_8006B3F4 != 0) {
        func_8033CAA0();
    }
}

/* Size of a block. */
s32 memSize(void *p) {
    return (s32)blockOf(p)->next - (s32)p;
}

/* Measure the free memory. */
void memMeasure(void) {
    measure();
}

/* As free. */
void memFree2(void *p) {
    memFree(p);
}

extern u8 *D_8006AE10;                /* registers of the sound processor */

/* Is its reverb on? */
s32 spuReverbIsOn(void) {
    s32 mask = 0x80;

    return (*(u16 *)(D_8006AE10 + 0x1AA) & mask) != 0;
}
