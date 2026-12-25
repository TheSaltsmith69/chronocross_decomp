/* The sound driver: Square's "AKAO". Only for its own files; the others have the prototypes in their headers. */
#ifndef AKAO_H
#define AKAO_H

#include "engine.h"

/* What func_8005134C does; the arguments are in D_8008BEE0. The numbers without a name do nothing.
 * `song`: its number, 0: the current one. `tag`: what the sound was started with (number or address). `voices`: one bit
 * for each of 24 voices, not those of the hardware: a sound that starts stops the others with one of its bits. */
enum SoundCommand {
    SND_DOUBLE_BAR = 0x01,       /* flip bit 8 of D_8008E404 */
    /* songs */
    SND_SONG = 0x10,             /* data */
    SND_SONG_STOP,               /* song */
    SND_SONG_FROM,               /* data, where to start */
    SND_SONG_TRACKS = 0x14,      /* data, tracks that are heard (0: all) */
    SND_SONG_VOLUME = 0x19,      /* data, volume; keeps the old one */
    SND_SONG_CROSSFADE,          /* data, frames, volume */
    SND_SONG_KEEP = 0x40,        /* remember where the song is: it goes on when it is started again */
    /* sounds */
    SND_PLAY = 0x20,             /* number, voices, pan, volume */
    SND_STOP,                    /* tag, voices */
    SND_PLAY_DATA = 0x24,        /* data, voices, pan, volume */
    SND_PLAY_SYSTEM = 0x30,      /* number; those of the menus, with voices of their own */
    SND_PLAY_SYSTEM_DATA = 0x34, /* two addresses */
    /* volume of everything */
    SND_MASTER = 0x70,           /* volume */
    SND_MASTER_FADE,             /* frames, to */
    SND_MASTER_FADE_FROM,        /* frames, from, to */
    SND_STEREO = 0x80,
    SND_MONO,
    SND_MUTE_TRACKS = 0x90,      /* mask */
    SND_SONG_VALUE = 0x92,       /* a value that the song can ask for */
    /* pause and go on. The first two of the interface do all three */
    SND_RESUME = 0x98, SND_PAUSE,
    SND_RESUME_SONG, SND_PAUSE_SONG,
    SND_RESUME_SOUNDS, SND_PAUSE_SOUNDS,     /* not those of SND_PLAY_SYSTEM */
    SND_RESUME_STREAM, SND_PAUSE_STREAM,
    /* change sounds that are playing. FADE: frames before the value */
    SND_VOLUME = 0xA0, SND_VOLUME_FADE,      /* tag, voices, ... */
    SND_PAN, SND_PAN_FADE,
    SND_PITCH, SND_PITCH_FADE,
    SND_ALL_VOLUME = 0xA8, SND_ALL_VOLUME_FADE,
    SND_ALL_PAN, SND_ALL_PAN_FADE,
    SND_ALL_PITCH, SND_ALL_PITCH_FADE,
    SND_ALL_FADE_OUT, SND_ALL_FADE_IN,       /* frames; the second one brings back the old volume */
    /* change the song */
    SND_SONG_SET_VOLUME = 0xC0,  /* song, volume */
    SND_SONG_FADE,               /* song, frames, to */
    SND_SONG_FADE_FROM,          /* song, frames, from, to */
    SND_SONG_LEVEL = 0xC4, SND_SONG_LEVEL_FADE,          /* as volume, a second one (normal: 0x40) */
    SND_TEMPO = 0xD0, SND_TEMPO_FADE, SND_TEMPO_FADE_FROM,
    SND_TRANSPOSE = 0xD4, SND_TRANSPOSE_FADE, SND_TRANSPOSE_FADE_FROM,    /* halftones */
    SND_SPEED = 0xD8, SND_SPEED_FADE, SND_SPEED_FADE_FROM,                /* both */
    /* the sound that comes from the disc or memory while it is played */
    SND_STREAM_STOP = 0xE2,
    SND_STREAM_VOLUME = 0xE4, SND_STREAM_FADE,
    SND_STREAM_START = 0xE8,     /* buffer, its size */
    SND_ALL_STOP_SONGS = 0xF0, SND_ALL_STOP_SOUNDS
};
s32 func_8005134C(u32 command);
extern s32 D_8008BEE0[6];

/* A file with instruments: 0x40 bytes, the instruments, then the sounds for the SPU. */
typedef struct {
    s32 start, loop, w8, wC;     /* the first two from the start of the sounds */
} Instrument;
typedef struct {
    s32 magic;                   /* "AKAO" */
    s32 w4, w8, wC;
    s32 spuAddr, size;           /* of the sounds */
    s32 first, count;            /* the instruments get these numbers */
    s32 pad20[8];
} InstrumentFile;
extern Instrument D_8008ADD0[];
extern u8 D_8006B4FC[];          /* a short silence */
#define SPU_SILENCE 0x1010

s32 func_8004B280(void *file);   /* 0: it starts with "AKAO" */
void func_8004B230(Instrument *src, Instrument *dst, s32 spuAddr, s32 n);
void func_8004B2E8(void *src, s32 size);     /* start to send it to the SPU */
void func_8004B374(void);                    /* wait for that */
s32 func_8004B3A0(void *file, s32 wait);
void func_8004B750(void);
void func_8004B840(void);
void func_80051F44(void *src, void *dst, u32 size);
void func_80055F20(void);

/* A sound that plays, or a track of a song. */
typedef struct {
    u8 p0[0x28];
    u32 voices;
    u8 p2C[0xF8];
} SoundTrack;
extern SoundTrack D_80089E40[12];            /* the sounds */
extern u32 D_8008BEB0[12];                   /* 0: which of them play, << 12; 11: speed, see func_8004A3A8 */
extern s32 D_8008E398[3];                    /* 0: 1: instruments are loading; 1: 1: stereo, 2: mono */

/* The sound that is played while it is being loaded. */
typedef struct {
    u8 *read;                    /* the next piece */
    s32 w4, flags;               /* 0x1000000: it has not started yet */
    s32 hwVoices, hwVoice;       /* it needs two */
    s32 w14, w18, w1C;
    s32 frame, loaded, played;   /* 0x20 */
    u8 *buffer;
    s32 size, readPart;          /* 0x30, a part has 0x1000 bytes */
    u32 part, nparts;            /* the next one that is loaded; how many there are */
} SoundStream;
extern SoundStream D_8008E3A8;
extern s32 D_8008E3DC;           /* D_8008E3A8.readPart */

s32 SpuSetTransferMode(s32);
s32 SpuSetTransferStartAddr(s32);
s32 CdMix(void *);

#endif
