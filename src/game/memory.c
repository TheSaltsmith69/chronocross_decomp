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

extern u8 *gPacketBuffers[2];             /* packet buffers */
extern s32 gPacketBufferSize;                /* size of each */
extern s32 gPacketBufferNow[2];             /* [0]: the one in use */
extern u8 *gPacketStart;                /* its start */
extern u8 *gPacketsBefore[2];             /* the last frame's packets: end, start */
extern s32 gPacketReserve;                /* so much is kept free at the end */
extern u8 *gToolsPacketBuffers[2];             /* the same for the developers' tools: buffers, ... */
extern u8 *gToolsPacket;                /* ... next free packet */
extern u8 D_805F5F78[];               /* only developers' machines have memory there */
extern u8 D_806097F8[];

extern MemBlock *gMemFirst;          /* first block */
extern MemBlock *gMemLast;          /* last block */
extern char *gMemNextName;              /* name for the next block, for the tools */
extern u32 gMemCaller;                /* who asked for it: return address, for the tools */
extern u8 gMemKind;                 /* its kind */
extern s32 gMemFree;                /* free memory, ... */
extern s32 gMemLargest;                /* ... the largest piece, ... */
extern u8 *gMemLargestAt;                /* ... an address in that */
extern s8 gToolsWatchMemory;                 /* the tools watch the memory */
extern u8 D_805EDE78[];               /* end of a stack for the error display */

/* Developers' tools, not on the disc. */
u8 func_8033B4B4(void);               /* check all blocks */
void func_80336E48(void);
void func_803395E8(void);             /* show the error */
void func_8033C9A8(MemBlock *);       /* a new block */
void func_8033CB60(MemBlock *);       /* one that is gone */
void func_8033CAA0(void);             /* the list has changed */
#define WATCHED (gDevMachine != 0 && gToolsWatchMemory != 0)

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
    u8 *buffers;

    gPacketBufferSize = size;
    memNameNext("packet buffer");
    buffers = memAlloc(size * 2, top, 1);
    gPacketBuffers[0] = buffers;
    gPacketBuffers[1] = buffers + size;
    gToolsPacketBuffers[0] = D_805F5F78;
    gToolsPacketBuffers[1] = D_806097F8;
    gPacket = buffers;
    gPacketStart = buffers;
    gPacketReserve = 0;
    gPacketEnd = buffers + gPacketBufferSize;
}

/* Start a frame with this buffer. */
void packetBufferUse(s32 buffer) {
    u8 *packetBuffer;

    gPacketsBefore[1] = gPacketStart;
    gPacketsBefore[0] = gPacket;
    packetBuffer = gPacketBuffers[buffer];
    gPacketBufferNow[0] = buffer;
    gToolsPacket = gToolsPacketBuffers[buffer];
    gPacket = packetBuffer;
    gPacketStart = packetBuffer;
    gPacketEnd = packetBuffer + gPacketBufferSize - gPacketReserve - 0x400;
}

/* Give them back. */
void packetBuffersFree(void) {
    memFree(gPacketBuffers[0]);
    gPacketBuffers[0] = 0;
    gPacketBuffers[1] = 0;
    gPacketEnd = 0;
    gPacket = 0;
}

/* Add a copy of the packet. */
void packetAddCopy(void *ot, DR_TPAGE *packet) {
    DR_TPAGE *tpage = (DR_TPAGE *)gPacket;

    *tpage = *packet;
    gPacket = (u8 *)(tpage + 1);
    AddPrim(ot, tpage);
}

/* "The size of the heap changes" */
const char gHeapResizeText[] = "\203q\201[\203v\203T\203C\203Y\225\317\215X";

/* "There ain't no memory! / total / largest / wanted" */
#define NO_MEMORY "\203\201\203\202\203\212\202\252\202\313\202\245\201I\ntotal %6x\n\215\305\221\345    %6x\n\227v\213\201    %6x\n"

/* Get a block, the first that fits: from the start or (top) from the end of the memory. 0: there is none. */
void *memTake(s32 size, s32 top) {
    MemBlock *b, *next, *rest, *x;
    s32 end;
    u32 w;
    u32 flagWord;

    if (WATCHED) {
        func_8033B4B4();
    }
    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    if (top == 0) {
        b = gMemFirst;
        do {
            if (b->kind == 0) {
                next = b->next;
                end = (s32)(b + 1);
                if ((s32)next - end >= size) {
                    /* b->kind = gMemKind; */
                    flagWord = (((u32 *)b)[1] & 0xFF1FFFFF) | ((gMemKind & 7) << 21);
                    do {} while (0); /* FAKE: only steers scheduling */
                    end = size + sizeof(MemBlock);
                    ((u32 *)b)[1] = flagWord;
                    do {} while (0); /* FAKE: only steers scheduling */
                    x = next;
                    rest = (MemBlock *)((u8 *)b + end);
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
                    return b + 1;
                }
            }
            b = b->next;
            if (b == gMemLast) {
                memLargest();
                errorPrint(NO_MEMORY, gMemFree, gMemLargest, size);
                showError()
                return 0;
            }
        } while (1);
    } else {
        b = gMemLast;
        while (1) {
            if (b->prev == 0) {
                memLargest();
                errorPrint(NO_MEMORY, gMemFree, gMemLargest, size);
                showError()
                return 0;
            }
            b = prevOf(b);
            if (b->kind == 0) {
                next = b->next;
                end = (s32)(b + 1);
                if ((s32)next - end >= size) {
                    rest = (MemBlock *)((u8 *)next - (size + sizeof(MemBlock)));
                    if (rest != b && (u32)((u8 *)rest - (u8 *)b) >= sizeof(MemBlock)) {
                        rest->next = next;
                        rest->prev = linkTo(b);
                        next->prev = linkTo(rest);
                        b->next = rest;
                        x = rest;
                        b = x;
                    }
                    /* b->kind = gMemKind. FAKE: rest, w and x are used again for it, which decides their registers */
                    rest = (MemBlock *)0xFF1FFFFF;
                    x = (MemBlock *)(u32)gMemKind;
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
                    return b + 1;
                }
            }
        }
    }
    if (WATCHED) {    /* never gets here */
        func_8033C9A8(b);
        func_8033CAA0();
    }
    return b + 1;
}

/* Get a block at an address. */
Resource *memAllocAt(s32 size, void *address) {
#define at ((s32)address)
    u32 link;
    MemBlock *b, *next, *rest, *x;
    MemBlock *want = blockOf(at);
    u32 caller;
    u32 kind;

    returnAddress(caller);
    kind = 7;
    gMemKind = kind;
    gMemCaller = caller;
    if (WATCHED) {
        func_8033B4B4();
    }
    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    b = gMemLast;
    while (1) {
        if (b->prev == 0) {
            if (gDevMachine == 0) {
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
            errorPrint("\220\342\221\316" NO_MEMORY, (want = (MemBlock *)gMemFree), (want = (MemBlock *)gMemLargest), size);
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
                want = (MemBlock *)(gMemKind & 7); /* FAKE: used again so that it gets its register first */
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
    for (b = gMemFirst; b != 0; b = b->next) { \
        if (b == blockOf(p)) { \
            found = 1; \
            break; \
        } \
    }

/* Make a block smaller. */
void memShrink(void *data, s32 size) {
    MemBlock *block;
    MemBlock *next;
    MemBlock *rest;

    if (WATCHED) {
        MemBlock *b;
        u8 found = 0;

        func_8033B4B4();
        findBlock(data, found)
        if (!found) {
            errorPrint("MCB\202\315\221\266\215\335\202\265\202\334\202\271\202\361\n%x\n", data);    /* "no such MCB" */
            return;
        }
    }
    next = blockOf(data)->next;
    block = blockOf(data);
    if ((u8 *)next - (u8 *)data < size) {
        errorPrint("\202\305\202\251\202\242\203T\203C\203Y\202\311resize\n");    /* "resize to a big size" */
        return;
    }
    rest = (MemBlock *)((u8 *)block + (size + sizeof(MemBlock)));
    if (next == rest || (u32)((u8 *)next - (u8 *)rest) < sizeof(MemBlock)) {
        return;
    }
    rest->kind = block->kind;
    rest->next = blockOf(data)->next;
    rest->prev = linkTo(block);
    next->prev = linkTo(rest);
    blockOf(data)->next = rest;
    if (WATCHED) {
        func_8033CAA0();
    }
    memFree(rest + 1);
}

/* Is this a block of our memory? */
static inline u8 isBlock(void *data) {
    MemBlock *b;
    u8 found = 0;

    findBlock(data, found)
    return found;
}

/* Free a block, together with free ones next to it. */
void memFree(void *data) {
    MemBlock *block, *prev, *next;

    if (WATCHED) {
        MemBlock *b;
        u8 found = 0;

        func_8033B4B4();
        findBlock(data, found)
        if (!found) {
            errorPrint("free error\n%x\n", data);
            return;
        }
    } else if (!isBlock(data)) {
        redScreenShow();
        return;
    }
    block = blockOf(data);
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
void *memMoveUp(void *memory) {
    MemBlock *block = blockOf(memory);
    MemBlock *free = block->next;
    MemBlock *x, *data;
    u8 *to;
    s32 distance, size;

    if (free == gMemLast) {
        return memory;
    }
    if (free->kind != 0) {
        return memory;
    }
    data = free + 1;
    distance = (u8 *)free->next - (u8 *)data;
    if ((u32)distance < 0x10) {
        return memory;
    }
    block->next = free->next;
    x = free->next;
    x->prev = linkTo(block);
    size = (u8 *)free - (u8 *)memory;
    if (WATCHED) {
        func_8033CB60(free);
    }
    to = (u8 *)memory + distance;
    memmove(to + sizeof(MemBlock), memory, size);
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
    memFree(memory);
    return block + 1;
}

/* The kind for the next memTake. */
void memSetKind(s32 kind) {
    gMemKind = kind;
}

/* As malloc. */
void *memAllocTop(s32 size, s32 unused, s32 kind) {
    u32 caller;

    returnAddress(caller);
    kind = 7;    /* FAKE: in the register of an argument */
    gMemKind = kind;
    gMemCaller = caller;
    return memTake(size, 1);
}

/* As malloc, with the end of the memory it comes from (as memTake) and whose it is. */
void *memAlloc(s32 size, s32 top, s32 kind) {
    u32 caller;

    returnAddress(caller);
    gMemKind = kind;
    gMemCaller = caller;
    return memTake(size, top);
}

/* This is the memory to give out. */
void memInit(void *start, s32 size) {
    MemBlock *first = start;
    MemBlock *end;

    gMemFirst = first;
    end = (MemBlock *)((u8 *)first + size) - 1;
    first->prev = 0;
    first->next = end;
    first->kind = 0;
    gMemLast = end;
    end->prev = linkTo(first);
    gMemKind = 1;
    end->next = 0;
    end->kind = 1;
    if (gNoTestTools == 0) {
        func_80336E48();
        func_8033CAA0();
    }
}

/* Add up the free memory and find the largest free block. */
static inline void measure(void) {
    MemBlock *block = gMemFirst;

    gMemFree = 0;
    gMemLargest = 0;
    for (; block != 0; block = block->next) {
        s32 size = ((u8 *)block->next - (u8 *)block) & 0x7FFFFF;

        if (block->next == 0) {
            size = 0;
        }
        if (block->kind == 0) {
            if (gMemLargest < size) {
                gMemLargestAt = (u8 *)block + 0x40;
                gMemLargest = size;
            }
            gMemFree += size;
        }
    }
}

/* The largest block there can be. */
s32 memLargest(void) {
    measure();
    return gMemLargest - sizeof(MemBlock);
}

/* All free memory. */
s32 memTotalFree(void) {
    measure();
    return gMemFree;
}

/* Let the tools check all blocks. (Without them it returns nothing sensible.) */
u8 memCheck(void) {
    if (WATCHED) {
        return func_8033B4B4();
    }
}

/* Name the next block. */
void memNameNext(void *name) {
    gMemNextName = name;
}

/* The memory starts here now: programs before it have become longer or shorter. */
void memSetStart(void *start) {
    MemBlock *block = gMemFirst;
    MemBlock *next;
    u32 link;

    if (gDevMachine != 0 && (u32)block->next < (u32)((MemBlock *)start + 1)) {
        errorPrint((char *)gHeapResizeText);
        VSync(60);
        func_803395E8();
        VSync(60);
        func_803395E8();
        return;
    }
    link = linkTo(start);
    next = block->next;
    block = start;
    next->prev = link;
    gMemFirst = block;
    block->prev = 0;
    block->next = next;
    block->kind = 0;
    if (gDevMachine != 0) {
        func_8033CAA0();
    }
}

/* Size of a block. */
s32 memSize(void *data) {
    return (s32)blockOf(data)->next - (s32)data;
}

/* Measure the free memory. */
void memMeasure(void) {
    measure();
}

/* As free. */
void memFree2(void *data) {
    memFree(data);
}

extern u8 *_spu_RXX;                /* registers of the sound processor */

/* Is its reverb on? */
s32 spuReverbIsOn(void) {
    s32 mask = 0x80;

    return (*(u16 *)(_spu_RXX + 0x1AA) & mask) != 0;
}
