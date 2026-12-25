#include "common.h"
#include "akao.h"

/* The sound driver: start and end it, send instruments to the SPU. */

#define TIMER 0xF2000002                     /* root counter 2 */
#define TIMER_COUNTS 0x44E8                  /* 240 times in a second */

extern volatile s32 D_8008BE20;              /* 1: a transfer to the SPU is going on, 0: it is over, -1: no "AKAO" file */
extern s32 D_8006B4E0;                       /* event of the timer */
extern s32 D_8008BDF0[];                     /* for SpuInitMalloc, 4 blocks */
extern struct { s32 now, last; } D_80089E00;
extern u32 D_80089E38;
extern s32 D_8008E38C;
extern s32 D_8008E390;
extern SoundTrack *D_8008BE2C;               /* D_80087980 */

extern void func_8004BD24(void *callback);   /* SpuSetTransferCallback */
extern s32 func_8004BCC4(void *addr, s32 size);      /* SpuWrite */
extern s32 func_8004B9B8(s32 counter);       /* StartRCnt */
extern s32 func_8004B9E8(s32 counter);       /* StopRCnt */
extern void func_8003FC70(void);             /* SpuQuit */
extern s32 SpuRead(void *addr, s32 size);
extern void SpuStart(void);
extern s32 SpuInitMalloc(s32 n, s32 *memory);
extern s32 SpuSetIRQ(s32 on);
extern s32 SpuSetIRQCallback(s32 callback);
extern s32 SetRCnt(s32 counter, s32 target, s32 mode);
extern s32 CloseEvent(s32 event);
extern s32 EnableEvent(s32 event);
extern s32 DisableEvent(s32 event);
s32 func_80052850(void);
void func_800512FC(s32 mode);
s32 func_8004B3F0(InstrumentFile *file, s32 wait, s32 first, s32 spuAddr);

/* Put instruments in the list; their sounds are at spuAddr. */
void func_8004B230(Instrument *src, Instrument *dst, s32 spuAddr, s32 n) {
    do {
        dst->start = src->start + spuAddr;
        dst->loop = src->loop + spuAddr;
        *(s32 *)&dst->tune = *(s32 *)&src->tune;     /* and the key */
        *(s32 *)&dst->adsr1 = *(s32 *)&src->adsr1;   /* both */
        src++;
        dst++;
    } while (--n != 0);
}

/* 0: the file begins with "AKAO". */
s32 func_8004B280(void *file) {
    return *(s32 *)file - 0x4F414B41;
}

/* The transfer to the SPU is over. */
void func_8004B294(void) {
    func_8004BD24(0);
    D_8008BE20 = 0;
}

/* D_8008BE20 shows when the next transfer is over; ... */
void func_8004B2B8(void) {
    D_8008BE20 = 1;
    func_8004BD24(func_8004B294);
}

/* ... send this. */
void func_8004B2E8(void *src, s32 size) {
    D_8008BE20 = 1;
    func_8004BD24(func_8004B294);
    func_8004BCC4(src, size);
}

/* Read from the SPU. */
void func_8004B338(void *dst, s32 size) {
    func_8004B2B8();
    SpuRead(dst, size);
}

/* Wait until the transfer is over. */
void func_8004B374(void) {
    while (D_8008BE20 == 1) {
    }
}

/* Load a file with instruments, with the numbers and to the address it says; -1: it is none. */
s32 func_8004B3A0(void *file, s32 wait) {
    InstrumentFile *f = file;
    if (func_8004B280(f) != 0) {
        return -1;
    }
    func_8004B3F0(f, wait, f->first, f->spuAddr);
    return 0;
}

/* ... with others. */
s32 func_8004B3F0(InstrumentFile *file, s32 wait, s32 first, s32 spuAddr) {
    InstrumentFile *h;

    func_8004B374();
    if (func_8004B280(file) == 0) {
        h = file;
        SpuSetTransferStartAddr(spuAddr);
        file++;
        func_8004B2E8((Instrument *)file + h->count, h->size);
        func_8004B230((Instrument *)file, &D_8008ADD0[first], spuAddr, h->count);
        if (wait != 0) {
            func_8004B374();
        }
        if (h || file) { /* FAKE: both branches the same; keeps h out of $s0 */
            return 0;
        } else {
            return 0;
        }
    }
    D_8008BE20 = -1;
    return -1;
}

/* Everything of the driver to its first state. */
void func_8004B4B4(void) {
    volatile u16 *r = (volatile u16 *)0x1F801DAA;
    u16 i;
    s32 *e;
    s16 *q;
    s32 k;
    SoundTrack *c, *d;

    k = NVOICES;
    D_8008BE50 = &D_8008ACC0;
    D_8008ABF8 = 0;
    c = D_8008BE2C = D_80087980;
    D_8008ABF4 = 0;
    D_8008E38C = 0;
    D_8008E398.flags = 0;
    D_8008E398.mode = 1;
    D_8008BEB0.playing = 0;
    D_8008BE50->tracks = 0;
    D_8008BE50->important = 0;
    D_8008BE50->number = 0;
    D_8008BEB0.paused = 0;
    D_8008BE50->paused = 0;
    D_8008BEB0.speed = 0;
    D_8008AD48.number = 0;
    D_8008AD48.tracks = 0;
    D_8008BE50->volume.w = 0x7F0000;
    D_8008BE50->pan.w = 0x400000;
    D_8008BF00.w = 0x7FFF0000;
    D_8008ADC8 = 0;
    D_8008E390 = 0;
    D_8008ADCA = 0;
    D_8008E394 = 0;
    q = &D_8008BE6C;
    do {} while (0); /* FAKE: keeps the pointer step below this point */
    e = &c->age;
    D_8008BE50->volumeTime = 0;
    D_8008BE50->panTime = 0;
    *q = 0;
    D_8008BEB0.noise = 0;
    D_8008BE50->noise = 0;
    D_8008BEB0.reverb = 0;
    D_8008BE50->reverb = 0;
    D_8008BEB0.pitchMod = 0;
    D_8008BE50->pitchMod = 0;
    D_8008BE50->ticks = 0;
    D_8008BE50->beat = 0;
    do { do { i = *r; } while (0); } while (0); /* FAKE: nesting raises the weight of r, so it gets its register first */
    *(u16 *)0x1F801D80 = 0x3FFF;             /* volume of everything, ... */
    *(u16 *)0x1F801D82 = 0x3FFF;
    *(u16 *)0x1F801DB0 = 0x7FFF;             /* ... of the CD */
    *(u16 *)0x1F801DB2 = 0x7FFF;
    D_8008BE18 = 0;
    D_8008BF04 = 0;
    D_8008E404 = 0;
    D_8008BE50->beats = 0;
    D_8008BE50->bar = 0;
    D_8008E3A8.volume = 0x7F00;
    D_8008E3A8.volumeTime = 0;
    D_8008E478.pitchMod = 0;
    D_8008E478.noise = 0;
    D_8008E478.reverb = 0;
    D_8008BE58.time = 0;
    do { do { do { /* FAKE: same as above */
        *r = (i & 0xFFFA) | 1;               /* CD audio on, without reverb */
        i = 0;
    } while (0); } while (0); } while (0);
lp:
    i++;
    e[-14] = 0;                              /* flags */
    e[39] = k;                               /* voice.hw */
    *(u16 *)&e[3] = 0;                       /* isSound */
    e[0] = 0;                                /* age */
    e += 73;
    if (i & 0x10000) k = 1; /* FAKE: never true, leaves no code, keeps k at the top */
    if (i < 0x20) goto lp;
    d = D_80089E40;
    i = 12;
    do {
        d->flags = 0;
        d->voice.hw = i;                     /* sounds always have the last 12 voices */
        i++;
        d->isSound = 1;
        d->age = 0;
        d->fade = 0x7F00;
        d->fadeTime = 0;
        d->pitchChangeTime = 0;
        d->pitchChange = 0;
        d->noteVolumeTime = 0;
        d++;
    } while (i < NVOICES);
    D_8008BE50->noteOff = 0;
    D_8008BE50->notes = 0;
    D_8008BE50->noteOn = 0;
    D_8008BEB0.time = 1;
    D_8008BEB0.tempo = 0x66A80000;
    D_8008BEB0.noteOff = 0;
    D_8008BEB0.notes = 0;
    D_8008BEB0.noteOn = 0;
    D_8008BE50->reverbDepth = 0x3FFF000;
    D_8008BE50->reverbDepthStep = 0;
    D_8008BE50->reverbDepthTime = 0;
    D_8008E398.changed |= 0x80;
    func_800512FC(4);
    SpuSetReverb(1);
    D_80089E00.last = 0;
    D_80089E00.now = 0;
    D_80089E38 = 0;
}

/* Start the driver: func_80052850 runs from the timer. */
void func_8004B750(void) {
    s32 event;

    SpuStart();
    SpuInitMalloc(4, D_8008BDF0);
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(SPU_SILENCE);
    func_8004B2E8(D_8006B4FC, 0x40);
    func_8004B374();
    func_8004B4B4();
    SpuSetIRQ(0);
    SpuSetIRQCallback(0);
    do {
    } while (SetRCnt(TIMER, TIMER_COUNTS, 0x1000) == 0);
    do {
    } while (func_8004B9B8(TIMER) == 0);
    do {
        event = OpenEvent(TIMER, 2, 0x1000, func_80052850);
        D_8006B4E0 = event;
    } while (event == -1);
    do {
    } while (EnableEvent(D_8006B4E0) == 0);
}

/* End it. */
void func_8004B840(void) {
    if (D_8008BE20 == 1) {
        func_8004B2E8(D_8006B4FC, 0x40);
        func_8004B374();
    }
    while (func_8004B9E8(TIMER) == 0) {
    }
    UnDeliverEvent(TIMER, 2);
    while (DisableEvent(D_8006B4E0) == 0) {
    }
    while (CloseEvent(D_8006B4E0) == 0) {
    }
    func_8004BD70(0xFFFFFF);
    func_8003FC70();
}
