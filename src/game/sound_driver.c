#include "common.h"
#include "akao.h"

/* The sound driver: start and end it, send instruments to the SPU. */

#define TIMER 0xF2000002                     /* root counter 2 */
#define TIMER_COUNTS 0x44E8                  /* 240 times in a second */

extern volatile s32 gSpuTransfer;              /* 1: a transfer to the SPU is going on, 0: it is over, -1: no "AKAO" file */
extern s32 gSoundEvent;                       /* event of the timer */
extern s32 gSpuMallocBlocks[];                     /* for SpuInitMalloc, 4 blocks */
extern struct { s32 now, last; } gSoundVblanks;
extern u32 gSoundTickRest;
extern s32 gSoundRandomPlace;
extern s32 gTranspose;
extern SoundTrack *gSongTracksPointer;               /* gSongTracks */

extern void SpuSetTransferCallback(void *callback);
extern s32 SpuWrite(void *addr, s32 size);
extern s32 StartRCnt(s32 counter);
extern s32 StopRCnt(s32 counter);
extern void SpuQuit(void);
extern s32 SpuRead(void *addr, s32 size);
extern void SpuStart(void);
extern s32 SpuInitMalloc(s32 n, s32 *memory);
extern s32 SpuSetIRQ(s32 on);
extern s32 SpuSetIRQCallback(s32 callback);
extern s32 SetRCnt(s32 counter, s32 target, s32 mode);
extern s32 CloseEvent(s32 event);
extern s32 EnableEvent(s32 event);
extern s32 DisableEvent(s32 event);
s32 soundTick(void);
void reverbSetMode(s32 wanted);
s32 soundInstrumentsLoadAt(InstrumentFile *file, s32 wait, s32 first, s32 spuAddr);

/* Put instruments in the list; their sounds are at spuAddr. */
void soundInstrumentsSet(Instrument *src, Instrument *dst, s32 spuAddr, s32 n) {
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
s32 soundFileCheck(void *file) {
    return *(s32 *)file - 0x4F414B41;
}

/* The transfer to the SPU is over. */
void soundTransferDone(void) {
    SpuSetTransferCallback(0);
    gSpuTransfer = 0;
}

/* gSpuTransfer shows when the next transfer is over; ... */
void soundTransferBegin(void) {
    gSpuTransfer = 1;
    SpuSetTransferCallback(soundTransferDone);
}

/* ... send this. */
void soundSpuWrite(void *src, s32 size) {
    gSpuTransfer = 1;
    SpuSetTransferCallback(soundTransferDone);
    SpuWrite(src, size);
}

/* Read from the SPU. */
void soundSpuRead(void *dst, s32 size) {
    soundTransferBegin();
    SpuRead(dst, size);
}

/* Wait until the transfer is over. */
void soundSpuWait(void) {
    while (gSpuTransfer == 1) {
    }
}

/* Load a file with instruments, with the numbers and to the address it says; -1: it is none. */
s32 soundInstrumentsLoad(void *file, s32 wait) {
    InstrumentFile *instruments = file;
    if (soundFileCheck(instruments) != 0) {
        return -1;
    }
    soundInstrumentsLoadAt(instruments, wait, instruments->first, instruments->spuAddr);
    return 0;
}

/* ... with others. */
s32 soundInstrumentsLoadAt(InstrumentFile *file, s32 wait, s32 first, s32 spuAddr) {
    InstrumentFile *h;

    soundSpuWait();
    if (soundFileCheck(file) == 0) {
        h = file;
        SpuSetTransferStartAddr(spuAddr);
        file++;
        soundSpuWrite((Instrument *)file + h->count, h->size);
        soundInstrumentsSet((Instrument *)file, &gInstruments[first], spuAddr, h->count);
        if (wait != 0) {
            soundSpuWait();
        }
        if (h || file) { /* FAKE: both branches the same; keeps h out of $s0 */
            return 0;
        } else {
            return 0;
        }
    }
    gSpuTransfer = -1;
    return -1;
}

/* Everything of the driver to its first state. */
void soundDriverReset(void) {
    volatile u16 *r = (volatile u16 *)0x1F801DAA;
    u16 i;
    s32 *ageWord;
    s16 *masterTime;
    s32 k;
    SoundTrack *songTrack, *soundTrack;

    k = NVOICES;
    gSong = &gSongMain;
    gOldSong = 0;
    songTrack = gSongTracksPointer = gSongTracks;
    gOldSongTracks = 0;
    gSoundRandomPlace = 0;
    gSoundState.flags = 0;
    gSoundState.mode = 1;
    gSound.playing = 0;
    gSong->tracks = 0;
    gSong->important = 0;
    gSong->number = 0;
    gSound.paused = 0;
    gSong->paused = 0;
    gSound.speed = 0;
    gSongKept.number = 0;
    gSongKept.tracks = 0;
    gSong->volume.w = 0x7F0000;
    gSong->pan.w = 0x400000;
    gMasterVolume.w = 0x7FFF0000;
    gTransposeTime = 0;
    gTranspose = 0;
    gTempoTime = 0;
    gTempoChange = 0;
    masterTime = &gMasterTime;
    do {} while (0); /* FAKE: keeps the pointer step below this point */
    ageWord = &songTrack->age;
    gSong->volumeTime = 0;
    gSong->panTime = 0;
    *masterTime = 0;
    gSound.noise = 0;
    gSong->noise = 0;
    gSound.reverb = 0;
    gSong->reverb = 0;
    gSound.pitchMod = 0;
    gSong->pitchMod = 0;
    gSong->ticks = 0;
    gSong->beat = 0;
    do { do { i = *r; } while (0); } while (0); /* FAKE: nesting raises the weight of r, so it gets its register first */
    *(u16 *)0x1F801D80 = 0x3FFF;             /* volume of everything, ... */
    *(u16 *)0x1F801D82 = 0x3FFF;
    *(u16 *)0x1F801DB0 = 0x7FFF;             /* ... of the CD */
    *(u16 *)0x1F801DB2 = 0x7FFF;
    gSongSkips = 0;
    gMutedTracks = 0;
    gSoundMode = 0;
    gSong->beats = 0;
    gSong->bar = 0;
    gSoundStream.volume = 0x7F00;
    gSoundStream.volumeTime = 0;
    gVoiceEffects.pitchMod = 0;
    gVoiceEffects.noise = 0;
    gVoiceEffects.reverb = 0;
    gOldSongFade.time = 0;
    do { do { do { /* FAKE: same as above */
        *r = (i & 0xFFFA) | 1;               /* CD audio on, without reverb */
        i = 0;
    } while (0); } while (0); } while (0);
lp:
    i++;
    ageWord[-14] = 0;                              /* flags */
    ageWord[39] = k;                               /* voice.hw */
    *(u16 *)&ageWord[3] = 0;                       /* isSound */
    ageWord[0] = 0;                                /* age */
    ageWord += 73;
    if (i & 0x10000) k = 1; /* FAKE: never true, leaves no code, keeps k at the top */
    if (i < 0x20) goto lp;
    soundTrack = gSoundTracks;
    i = 12;
    do {
        soundTrack->flags = 0;
        soundTrack->voice.hw = i;                     /* sounds always have the last 12 voices */
        i++;
        soundTrack->isSound = 1;
        soundTrack->age = 0;
        soundTrack->fade = 0x7F00;
        soundTrack->fadeTime = 0;
        soundTrack->pitchChangeTime = 0;
        soundTrack->pitchChange = 0;
        soundTrack->noteVolumeTime = 0;
        soundTrack++;
    } while (i < NVOICES);
    gSong->noteOff = 0;
    gSong->notes = 0;
    gSong->noteOn = 0;
    gSound.time = 1;
    gSound.tempo = 0x66A80000;
    gSound.noteOff = 0;
    gSound.notes = 0;
    gSound.noteOn = 0;
    gSong->reverbDepth = 0x3FFF000;
    gSong->reverbDepthStep = 0;
    gSong->reverbDepthTime = 0;
    gSoundState.changed |= 0x80;
    reverbSetMode(4);
    SpuSetReverb(1);
    gSoundVblanks.last = 0;
    gSoundVblanks.now = 0;
    gSoundTickRest = 0;
}

/* Start the driver: soundTick runs from the timer. */
void soundDriverStart(void) {
    s32 event;

    SpuStart();
    SpuInitMalloc(4, gSpuMallocBlocks);
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(SPU_SILENCE);
    soundSpuWrite(gSpuSilence, 0x40);
    soundSpuWait();
    soundDriverReset();
    SpuSetIRQ(0);
    SpuSetIRQCallback(0);
    do {
    } while (SetRCnt(TIMER, TIMER_COUNTS, 0x1000) == 0);
    do {
    } while (StartRCnt(TIMER) == 0);
    do {
        event = OpenEvent(TIMER, 2, 0x1000, soundTick);
        gSoundEvent = event;
    } while (event == -1);
    do {
    } while (EnableEvent(gSoundEvent) == 0);
}

/* End it. */
void soundDriverStop(void) {
    if (gSpuTransfer == 1) {
        soundSpuWrite(gSpuSilence, 0x40);
        soundSpuWait();
    }
    while (StopRCnt(TIMER) == 0) {
    }
    UnDeliverEvent(TIMER, 2);
    while (DisableEvent(gSoundEvent) == 0) {
    }
    while (CloseEvent(gSoundEvent) == 0) {
    }
    spuKeyOff(0xFFFFFF);
    SpuQuit();
}
