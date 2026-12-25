#include "common.h"
#include "akao.h"

/* The sound driver: songs and sounds. Every tick (soundTick) each track does its commands up to the next note
 * (trackNextNote). The commands get the track and its bit; the number before each one is its code: A0 to FF, or two bytes
 * from FE 00. The offsets of the jumps are signed. */

#define SILENCE_LOOP 0x1030
#define NEXT_SIGNED(track) (*((s8 *)track->next)++)

typedef struct {
    u8 instrument, key, attack, sustain, sustainMode, release, volume, pan;
} Drum;
typedef struct {
    u8 instrument, low, high, attack, sustain, sustainMode, release, volume;
} Zone;
/* A part of the stream has this at 0x80, the sound begins at 0xD0. */
typedef struct {
    s32 magic, frame, pad8, padC, total, pad14, flags;
    u16 pitch, pad1E;
    s32 done, pad24, fadeIn;
} StreamPart;

extern s16 gPanTable[];
extern s16 gPanMono;
extern s32 gTranspose;
extern s32 gSoundRandomPlace; /* place in gSoundRandom */
extern u8 gTempoChangeHigh;
extern struct { s32 now, last; } gSoundVblanks;
extern u32 gSoundTickRest;
extern u16 gSoundTicks; /* every fourth one the fades go on */
extern s32 gSoundTimes[4];            /* time that the last 4 calls have needed, ... */
extern s32 gSoundTimeSum;               /* ... together */
extern u8 gTrackCommandLengths[];              /* length of each command, 0: see trackLookAhead */
extern u8 gTrackCommandFELengths[];              /* of those after FE */
extern u32 gKeyPitches[];             /* pitch of the 12 keys, 0x1000: the first one */
extern u16 gNoteLengths[];             /* length of the notes */
extern u8 gSoundRandom[];              /* random numbers */
extern s16 *gWaveShapes[];            /* shapes of the waves */
extern void (*gTrackCommands[])();
extern void (*gTrackCommandsFE[])();
extern s32 gSeqSoundArgs[]; /* for a sound that a song plays */
extern s32 gSeqSoundVoices;
extern volatile s32 gSpuTransfer;

void trackNextNote(SoundTrack *track, u32 bit);
void streamFirstLoaded(void);
void streamFillFirst(void);
void streamFillSecond(void);


/* sound system state */

/* Volume of everything: to the SPU. */
void masterVolumeWrite(void) {
    s32 v = gMasterVolume.h.hi;
    *(s16 *)0x1F801DB0 = v;
    *(s16 *)0x1F801DB2 = v;
}

/* Copy, ... */
void soundCopy(void *src, void *dst, u32 n) {
#define s ((u32 *)src)
#define t ((u32 *)dst)
    u32 a, b, c, d;
    n >>= 2;
    while (n >> 2) {
        a = s[0];
        b = s[1];
        c = s[2];
        d = s[3];
        t[0] = a;
        t[1] = b;
        t[2] = c;
        t[3] = d;
        s += 4;
        t += 4;
        n -= 4;
    }
    while (n != 0) {
        *t++ = *s++;
        n--;
    }
#undef s
#undef t
}

/* ... exchange. */
void soundSwap(void *one, void *other, u32 n) {
#define s ((u32 *)one)
#define t ((u32 *)other)
    u32 t0, t2, v0, v1;
    n >>= 2;
    for (; n >> 1; n -= 2, s += 2, t += 2) {
        t0 = s[0];
        t2 = t[0];
        v0 = s[1];
        v1 = t[1];
        t[0] = t0;
        t[1] = v0;
        s[0] = t2;
        s[1] = v1;
    }
    if (n) {
        t0 = *s;
        t2 = *t;
        *t = t0;
        *s = t2;
    }
#undef s
#undef t
}

/* Every 4th tick: what the commands of the game change little by little (songs, sounds, stream). */
void soundUpdateFades(void) {
    s32 v;
    s32 nv;
    SoundTrack *track;
    u32 m;
    u32 bit;
    s16 l;
    gSoundRandomPlace = (gSoundRandomPlace + 1) & 0xFF;
    if (gMasterTime != 0) {
        gMasterTime--;
        gMasterVolume.w += gMasterStep;
        masterVolumeWrite();
    }
    if (gSoundStream.hwVoices != 0 && gSoundStream.volumeTime != 0) {
        gSoundStream.volumeTime--;
        v = gSoundStream.volume;
        nv = v + gSoundStream.volumeStep;
        if ((nv & 0xFF00) != (v & 0xFF00)) {
            if (gSoundState.mode & 2) {
                l = (v * gPanMono) >> 16;
                voiceSetVolume(gSoundStream.hwVoice, l, l, 0);
                voiceSetVolume(gSoundStream.hwVoice + 1, l, l, 0);
            } else {
                l = nv >> 1;
                voiceSetVolume(gSoundStream.hwVoice, l, 0, 0);
                voiceSetVolume(gSoundStream.hwVoice + 1, 0, l, 0);
            }
        }
        gSoundStream.volume = (u16)nv;
    }
    if (gTempoTime != 0) {
        gTempoTime--;
        gTempoChange += gTempoStep;
    }
    if (gTransposeTime != 0) {
        gTransposeTime--;
        nv = gTranspose + gTransposeStep;
        if ((nv & 0xFF0000) != (gTranspose & 0xFF0000)) {
            for (bit = 32, track = gSongTracks; bit != 0; bit--, track++) {
                track->voice.changed |= VOICE_PITCH;
            }
        }
        gTranspose = nv;
    }
    if (gSong->tracks != 0) {
        if (gSong->volumeTime != 0) {
            gSong->volumeTime--;
            nv = gSong->volume.w + gSong->volumeStep;
            if ((nv & 0x7F0000) != (gSong->volume.w & 0x7F0000)) {
                songVolumeChanged(gSong, gSongTracks);
            }
            gSong->volume.w = nv;
        }
        if (gSong->panTime != 0) {
            gSong->panTime--;
            nv = gSong->pan.w + gSong->panStep;
            if ((nv & 0x7F0000) != (gSong->pan.w & 0x7F0000)) {
                songVolumeChanged(gSong, gSongTracks);
            }
            gSong->pan.w = nv;
        }
    }
    if (gOldSong != NULL && gOldSong->tracks != 0) {
        if (gOldSong->volumeTime != 0) {
            gOldSong->volumeTime--;
            nv = gOldSong->volume.w + gOldSong->volumeStep;
            if ((nv & 0x7F0000) != (gOldSong->volume.w & 0x7F0000)) {
                songVolumeChanged(gOldSong, gOldSongTracks);
            }
            gOldSong->volume.w = nv;
        }
        if (gOldSong->panTime != 0) {
            gOldSong->volumeTime--; /* bug: panTime is meant */
            nv = gOldSong->pan.w + gOldSong->panStep;
            if ((nv & 0x7F0000) != (gOldSong->pan.w & 0x7F0000)) {
                songVolumeChanged(gOldSong, gOldSongTracks);
            }
            gOldSong->pan.w = nv;
        }
    }
    if (gSound.playing != 0) {
        m = gSound.playing;
        track = gSoundTracks;
        bit = FIRST_SOUND;
        do {
            if (m & bit) {
                if (track->fadeTime != 0) {
                    track->fadeTime--;
                    nv = (s16)track->fade + track->fadeStep;
                    if ((nv & 0xFF00) != ((s16)track->fade & 0xFF00)) {
                        track->voice.changed |= VOICE_VOLUME;
                    }
                    track->fade = nv;
                    if ((gSoundState.flags & 0x10000) && track->fadeTime == 0 && m == bit) {
                        cmdPauseSounds(&gSoundArgs);
                        gSoundState.flags &= ~0x10000;
                    }
                }
                if (track->panMoveTime != 0) {
                    track->panMoveTime--;
                    nv = track->panMove + track->panMoveStep;
                    if ((nv & 0xFF00) != (track->panMove & 0xFF00)) {
                        track->voice.changed |= VOICE_VOLUME;
                    }
                    track->panMove = nv;
                }
                if (track->pitchChangeTime != 0) {
                    track->pitchChangeTime--;
                    nv = track->pitchChange + track->pitchChangeStep;
                    if ((nv & 0xFF00) != (track->pitchChange & 0xFF00)) {
                        track->voice.changed |= VOICE_PITCH;
                    }
                    track->pitchChange = nv;
                }
                m ^= bit;
            }
            bit <<= 1;
            track++;
        } while (m != 0);
    }
}

/* One tick of a song: it goes on by its tempo and does the commands and notes that are due. old: the song that fades out.
 * With gSongSkips set it runs on at once until so many bars are over. */
s32 songTick(SoundTrack *tracks, s32 old) {
    u32 t = (u32)gSong->tempo >> 16;
    u32 c = gTempoChangeHigh;
    u32 v;
    s32 k;
    s32 bit;
    SoundTrack *track;

    if (c != 0) {
        if (c < 0x80) {
            t += (t * c) >> 7;
        } else {
            t = (t * c) >> 8;
        }
    }
    v = gSong->time + t;
    gSong->time = v;
    if ((v & 0xFFFF0000) || (gSoundMode & 4)) {
        gSong->time = v & 0xFFFF;
        do {
            track = tracks;
            bit = 1;
            k = gSong->tracks;
            do {
                if (k & bit) {
                    track->length--;
                    track->gate--;
                    if (track->length == 0) {
                        trackNextNote(track, bit);
                    } else if (track->gate == 0) {
                        gSong->noteOff |= bit;
                    }
                    trackUpdateFades(track, bit, 0);
                    k &= ~bit;
                }
                track++;
                bit <<= 1;
            } while (k != 0);
            if (gSong->tempoTime != 0) {
                gSong->tempoTime--;
                gSong->tempo += gSong->tempoStep;
            }
            if (gSong->reverbDepthTime != 0) {
                gSong->reverbDepthTime--;
                gSong->reverbDepth += gSong->reverbDepthStep;
                {
                    s32 x = gSoundState.changed;
                    if (old == 0) {
                        gSoundState.changed = x | 0x80;
                    }
                }
            }
            if (gSong->ticks != 0) {
                if (++gSong->tick == gSong->ticks) {
                    gSong->tick = 0;
                    if (++gSong->beat == gSong->beats) {
                        if (gSoundState.changed) { /* FAKE: both the same */
                            gSong->beat = 0;
                            gSong->bar++;
                        } else {
                            gSong->beat = 0;
                            gSong->bar++;
                        }
                        if (old != 0) {
                            break;
                        }
                        if (gSongSkips != 0) {
                            gSongSkips--;
                        }
                    }
                }
            }
        } while (old == 0 && gSongSkips != 0);
    }
    return gSong->tracks;
}

/* The old song fades out; at the end it stops. */
void songOldFade(Song *song, SoundTrack *tracks) {
    SongFade *s = &gOldSongFade;
    if (s->time != 0) {
        if (--s->time == 0) {
            s32 t = song->tracks;
            song->number = 0;
            song->tracks = 0;
            song->noteOn = 0;
            song->notes = 0;
            song->noteOff = t;
        } else {
            s32 nv = s->volume + s->step;
            if ((nv & 0xFFFF0000) != (s->volume & 0xFFFF0000)) {
                songVolumeChanged(song, tracks);
            }
            s->volume = nv;
        }
    }
}

/* Sound driver tick: advance the music and the sound effects by the time that has passed. */
s32 soundTick(void) {
    s32 t, n;
    s32 a, b, c, e;
    u32 step, bit, left;
    SoundTrack *track;
    Song *song;

    t = GetRCnt(0xF2000002);
    gSoundVblanks.last = gSoundVblanks.now;
    gSoundVblanks.now = VSync(-1);
    left = gSoundVblanks.now - gSoundVblanks.last;
    n = 1;
    if (left != 0) {
        if (left < 9) {
            bit = left * 4;
            if (gSoundTickRest < bit) {
                n += bit - gSoundTickRest;
            }
            gSoundTickRest = gSoundTickRest % bit;
        }
    }
    do {
        n--;
        gSoundTickRest++;
        gSoundTicks++;
        if ((gSong->noteOff | gSound.noteOff) || (gOldSong && gOldSong->noteOff)) {
            voicesEndNotes();
        }
        if (gOldSong) {
            if (gOldSong->tracks == 0) {
                gOldSong = 0;
            } else if ((gSong->tracks | gSong->paused) == 0) {
                soundCopy(gOldSong, gSong, sizeof(Song));
                soundCopy(gOldSongTracks, gSongTracks, sizeof(gSongTracks));
                song = gOldSong;
                gOldSong = 0;
                song->number = 0;
                song->tracks = 0;
            }
        }
        if ((gSoundState.changed | gSong->notes | gSound.notes) || (gOldSong && gOldSong->notes)) {
            soundUpdateSpu();
        }
        if (gSong->tracks) {
            songTick(gSongTracks, 0);
        }
        if (gOldSong) {
            if (gOldSong->tracks) {
                gSong = gOldSong;
                songTick(gOldSongTracks, 1);
                gSong = &gSongMain;
            }
            if ((gSoundState.mode & 0x100) && !(gSoundTicks & 3)) {
                songOldFade(gOldSong, gOldSongTracks);
                if (gOldSong->tracks == 0) {
                    gSoundState.mode &= ~0x100;
                }
            }
        }
        if (gSound.playing) {
            step = gSound.tempo >> 16;
            switch (gSound.speed) {
            case 1:
                step = gSound.tempo >> 18;
                break;
            case 2:
                step = gSound.tempo >> 17;
                break;
            case 4:
            case 8:
                step <<= 1;
                break;
            }
            left = gSound.playing;
            if (((gSound.time += step) & 0xFFFF0000) || (gSoundMode & 4)) {
                gSound.time &= 0xFFFF;
                bit = FIRST_SOUND;
                track = gSoundTracks;
                do {
                    if (left & bit) {
                        if (!(gSoundMode & 2) || (track->voices & SOUND_SYSTEM)) {
                            track->age++;
                            track->length--;
                            track->gate--;
                            if (track->length == 0) {
                                trackNextNote(track, bit);
                            } else if (track->gate == 0) {
                                gSound.noteOff |= bit;
                                gSound.notes &= ~bit;
                            }
                            trackUpdateFades(track, bit, 1);
                        }
                        left ^= bit;
                    }
                    track++;
                    bit <<= 1;
                } while (left);
            }
            if (gSound.speed & 8) {
                left = gSound.playing;
                if (((gSound.time += step) & 0xFFFF0000) || (gSoundMode & 4)) {
                    gSound.time &= 0xFFFF;
                    bit = FIRST_SOUND;
                    track = gSoundTracks;
                    do {
                        if (left & bit) {
                            if (!(gSoundMode & 2) || (track->voices & SOUND_SYSTEM)) {
                                track->age++;
                                track->length--;
                                track->gate--;
                                if (track->length == 0) {
                                    trackNextNote(track, bit);
                                } else if (track->gate == 0) {
                                    gSound.noteOff |= bit;
                                    gSound.notes &= ~bit;
                                }
                                trackUpdateFades(track, bit, 1);
                            }
                            left ^= bit;
                        }
                        track++;
                        bit <<= 1;
                    } while (left);
                }
            }
        }
        if (!(gSoundTicks & 3)) {
            soundUpdateFades();
        }
    } while (n);
    t = GetRCnt(0xF2000002) - t;
    if (t <= 0) {
        t += 0x44E8;
    }
    e = t;
    a = gSoundTimes[1];
    b = gSoundTimes[2];
    c = gSoundTimes[3];
    gSoundTimes[3] = e;
    gSoundTimes[0] = a;
    gSoundTimes[1] = b;
    gSoundTimes[2] = c;
    gSoundTimeSum = a + b + c + e;
    return t;
}

#define NOT_LEGATO(ch) (*(u16 *)((u8 *)(ch) + 0xB0) &= 0xFFFA)    /* FAKE: the cast */
/* Look ahead: what comes after this note: another note, 0x83 to 0x8E: it goes on, 0x8F and above: a rest or the end. Without
 * a change to the track, except that some commands end the legato. */
s32 trackLookAhead(SoundTrack *track) {
    u8 *p = track->next;
    s32 d = track->loop;
    u32 op;
    s32 len;

    for (;;) {
        if (*p < 0x9A) {
            if (*p >= 0x8F) {
                NOT_LEGATO(track);
            }
            return *p;
        }
        if (*p < 0xA0) {
            return 0xA0;
        }
        op = *p;
        len = gTrackCommandLengths[op - 0xA0];
        if (len != 0) {
            p += len;
            continue;
        }
        switch (op) {
        case 0xF0: case 0xF1: case 0xF2: case 0xF3: case 0xF4: case 0xF5:
        case 0xF6: case 0xF7: case 0xF8: case 0xF9: case 0xFA: case 0xFB:
            return 0x83;
        case 0xFC:
            return 0x84;
        case 0xFD:
            return 0x8F;
        case 0xFE:
            p++;
            op = *p;
            len = gTrackCommandFELengths[op];
            if (len != 0) {
                p += len;
                continue;
            }
            switch (op) {
            case 8:
            case 9:
                p++;
                if (*p == (u16)track->loopCount[d] + 1) {
                    p++;
                    d--;
                    d &= 3;
                    op = p[0] + (p[1] << 8);
                    p += (s16)op;
                    continue;
                }
                p += 3;
                continue;
            case 6:
            case 14:
                p++;
                op = p[0] + (p[1] << 8);
                p += (s16)op;
                continue;
            case 7:
                p++;
                if (*p++ <= gSong->value) {
                    op = p[0] + (p[1] << 8);
                    p += (s16)op;
                    continue;
                }
                p += 2;
                continue;
            case 15:
                p = track->back;
                continue;
            }
            continue;
        case 0xC9:
            p++;
            if (*p == (u16)track->loopCount[d] + 1) {
                p++;
                d--;
                d &= 3;
                continue;
            }
            p = track->loops[d];
            continue;
        case 0xCB:
        case 0xCD:
        case 0xD1:
        case 0xDB:
            NOT_LEGATO(track);
            p++;
            continue;
        case 0xCA:
            if (track->flags & TRACK_STOPPING) {
                goto def;
            }
            p = track->loops[d];
            continue;
        default:
        def:
            NOT_LEGATO(track);
            return 0xA0;
        }
    }
}

/* Take the zone of the instrument that this key is in. */
void trackFindZone(SoundTrack *track, u32 key) {
    Zone *z;
    Instrument *s;
    s32 flags;
    u32 idx;
    if ((u32)track->key < key || track->key == 0xFF) {
        z = (Zone *)track->zones;
        while (z[1].sustainMode != 0 && z->high < key) {
            z++;
        }
    } else if (key < (u32)track->key) {
        z = (Zone *)track->zones;
        while (z[1].sustainMode != 0 && key >= z[1].low) {
            z++;
        }
    } else {
        return;
    }
    flags = track->flags;
    idx = z->instrument;
    track->instrument = idx;
    s = &gInstruments[idx];
    track->voice.start = s->start;
    track->voice.loop = s->loop;
    if (!(flags & TRACK_OWN_ATTACK)) {
        track->voice.adsr1 = z->attack << 8;
    } else {
        track->voice.adsr1 &= 0x7F00;
    }
    track->voice.adsr1 |= s->adsr1 & 0x80FF;
    if (!(flags & TRACK_OWN_SUSTAIN)) {
        track->voice.adsr2 &= 0x201F;
        track->voice.adsr2 |= z->sustain << 6;
    } else {
        track->voice.adsr2 &= 0x3FDF;
    }
    switch (z->sustainMode) {
    case 3:
        track->voice.adsr2 |= 0x4000;
        break;
    case 5:
        track->voice.adsr2 |= 0x8000;
        break;
    case 7:
        track->voice.adsr2 |= 0xC000;
        break;
    }
    if (!(flags & TRACK_OWN_RELEASE)) {
        track->voice.adsr2 &= 0xFFE0;
        track->voice.adsr2 |= z->release;
    }
    track->voice.adsr2 |= s->adsr2 & 0x20;
    track->voice.scale = z->volume;
}

/* The pitch for a key with this instrument: from the key with its own pitch by 12ths of an octave. fine: signed byte, up to
 * one octave up or half the pitch down; that part goes to `out`. */
s32 instrumentPitch(Instrument *t, s32 note, u32 vel, s32 *out) {
    s32 i;
    s32 f;
    i = note - t->key;
    while (i < 0) {
        i += 12;
    }
    i %= 12;
    if (t->tune == 0) {
        f = gKeyPitches[i] << 8;
    } else if (t->tune < 0) {
        f = (gKeyPitches[i] * (u16)t->tune) >> 8;
    } else {
        f = (gKeyPitches[i] * t->tune) >> 7;
        f += gKeyPitches[i] << 8;
    }
    vel &= 0xFF;
    if (vel != 0) {
        if (vel < 0x80) {
            *out = (u32)(f * vel) >> 7;
        } else {
            *out = ((u32)(f * vel) >> 8) - f;
        }
    }
    if (note < t->key) {
        do {
            *out >>= 1;
            f >>= 1;
            note += 12;
        } while (note < t->key);
    } else {
        i = (note - t->key) / 12;
        if (i != 0) {
            f <<= i;
            *out <<= i;
        }
    }
    *out >>= 8;
    f >>= 8;
    return (u16)f;
}

/* A note of a track with drums; returns its pitch. */
s32 trackPlayDrum(SoundTrack *track, u32 m, s32 n) {
    Drum *p = (Drum *)gSong->drums;
    Instrument *t;
    u32 f;
    s32 r;

    gSong->noteOn |= m;
    p += n;
    if (gSong->notes & m) {
        gSong->noteOff |= m;
    }
    t = &gInstruments[track->instrument = p->instrument];
    f = track->flags;
    track->voice.start = t->start;
    track->voice.loop = t->loop;
    if (!(f & TRACK_OWN_ATTACK)) {
        track->voice.adsr1 = p->attack << 8;
    } else {
        track->voice.adsr1 &= 0x7F00;
    }
    track->voice.adsr1 |= t->adsr1 & 0x80FF;
    if (!(f & TRACK_OWN_SUSTAIN)) {
        track->voice.adsr2 &= 0x201F;
        track->voice.adsr2 |= p->sustain << 6;
    } else {
        track->voice.adsr2 &= 0x3FDF;
    }
    switch (p->sustainMode) {
    case 3:
        track->voice.adsr2 |= 0x4000;
        break;
    case 5:
        track->voice.adsr2 |= 0x8000;
        break;
    case 7:
        track->voice.adsr2 |= 0xC000;
        break;
    }
    if (!(f & TRACK_OWN_RELEASE)) {
        track->voice.adsr2 &= 0xFFE0;
        track->voice.adsr2 |= p->release;
    }
    track->voice.adsr2 |= t->adsr2 & 0x20;
    r = instrumentPitch(t, p->key, track->fineTune, &track->detune);
    track->voice.scale = p->volume;
    track->pan = ((p->pan & 0x7F) + 0x40) << 8;
    if (p->pan & 0x80) {
        gSong->reverb |= m;
    } else {
        gSong->reverb &= ~m;
    }
    gSoundState.changed |= 0x100;
    return r;
}

/* The next note: do all commands up to it. Below 0x84 it is a key and a length (key * 11 + length), 0x84 to 0x8E: the
 * note goes on, from 0x8F: a rest, from 0xA0: commands; 0xF0 to 0xFD: the length follows. */
void trackNextNote(SoundTrack *track, u32 mask) {
    u32 op;
    u32 tmp;
    u32 r;

    do {
        op = *track->next++;
        if (op >= 0xA0) {
            if (op == 0xFE) {
                r = *track->next++;
                gTrackCommandsFE[r](track, mask);
            } else if (op - 0xF0 < 0xE) {
                op = (op - 0xF0) * 11;
                track->length = *track->next++;
            } else {
                if (op == 0xFF) {
                    op = 0xA0;
                } else if (op == 0xCA && (track->flags & TRACK_STOPPING)) {
                    op = 0xA0;
                    gSound.noteOff |= mask;
                }
                gTrackCommands[op - 0xA0](track, mask);
            }
        }
        track->place++;
    } while (op > 0xA0);
    if (op == 0xA0) {
        if (track->isSound == 0) {
            gSong->noteOff |= mask;
        }
        return;
    }
    r = trackLookAhead(track) & 0xFF;
    if (track->fixedLength != 0) {
        track->length = track->gate = track->fixedLength;
    }
    if (track->length != 0) {
        if (r >= 0x8F || (r < 0x84 && !(track->legato & 5))) {
            track->gate -= 2;
        }
    } else {
        u16 v;

        v = track->length = gNoteLengths[op % 11];
        if (!((r - 0x84) < 0xB) && !(track->legato & 5)) {
            v -= 2;
        }
        track->gate = v;
    }
    if (track->isSound == 0 && (track->flags & TRACK_FULL)) {
        track->gate = track->length;
    }
    track->oldLength = track->length;
    track->voice.changed |= 0x4000;
    if (op >= 0x8F) {
        if (track->isSound == 0) {
            gSong->notes &= ~mask;
            if (track->voice.hw < NVOICES) {
                gSong->noteOff |= mask;
            }
        }
        track->glide = 0;
        track->vibrato = 0;
        track->tremolo = 0;
        track->legato &= 0xFFFD;
        return;
    }
    if (op < 0x84) {
        op = op / 11;
        op += track->octave * 12;
        if (track->flags & TRACK_DRUMS) {
            r = trackPlayDrum(track, mask, op);
        } else {
            if (!(track->legato & 2)) {
                if (track->isSound == 0) {
                    if (track->flags & TRACK_ZONES) {
                        trackFindZone(track, op);
                    }
                    gSong->noteOn |= mask;
                    if ((gSong->notes & mask) && track->voice.hw < NVOICES) {
                        gSong->noteOff |= mask;
                    }
                    if (track->noteVolumeTime != 0) {
                        track->volumeTime = track->noteVolumeTime;
                        track->volume.w = track->noteVolume;
                        track->volumeStep = track->noteVolumeStep;
                    }
                } else {
                    gSound.noteOn |= mask;
                }
                track->slideTime = 0;
            }
            if (track->glide != 0 && track->lastKey != 0) {
                track->slideLength = track->glide;
                track->slideBy = track->transpose + op - track->lastKey - track->lastTranspose;
                track->key = track->lastKey - (track->transpose - track->lastTranspose);
                op = track->lastKey + track->lastTranspose;
            } else {
                track->key = op;
                op += track->transpose;
            }
            r = instrumentPitch(&gInstruments[track->instrument], op, track->fineTune, &track->detune);
            if (track->random != 0) {
                tmp = (r * track->random) >> 8;
                tmp *= gSoundRandom[gSoundRandomPlace];
                if (gSoundRandom[gSoundRandomPlace] & 0x80) {
                    tmp >>= 9;
                    r -= tmp;
                } else {
                    tmp >>= 7;
                    r += tmp;
                }
            }
        }
        track->pitch = r;
        if (track->isSound == 0) {
            gSong->notes |= mask;
        } else {
            gSound.notes |= mask;
        }
        track->voice.changed |= 0x13;
        op = track->flags;
        if (op & TRACK_VIBRATO) {
            u32 v = (track->vibratoDepth & 0x7F00) >> 8;

            if (!(track->vibratoDepth & 0x8000)) {
                v = (v * ((r * 15) >> 8)) >> 7;
            } else {
                v = (v * r) >> 7;
            }
            track->vibratoSize = v;
            if (!(track->legato & 2)) {
                track->vibratoWave = gWaveShapes[track->vibratoShape];
                track->vibratoWait = track->vibratoDelay;
                track->vibratoNext = 1;
            }
        }
        if ((op & TRACK_TREMOLO) && !(track->legato & 2)) {
            track->tremoloWave = gWaveShapes[track->tremoloShape];
            track->tremoloWait = track->tremoloDelay;
            track->tremoloNext = 1;
        }
        track->vibrato = 0;
        track->tremolo = 0;
        track->slide.w = 0;
    }
    track->legato = (track->legato & 0xFFFD) | ((track->legato & 1) << 1);
    if (track->slideBy != 0) {
        track->key += track->slideBy;
        r = instrumentPitch(&gInstruments[track->instrument], track->key + track->transpose, track->fineTune, &tmp) << 16;
        track->slideTime = track->slideLength;
        track->slideStep = (s32)(r - ((track->pitch << 16) + track->slide.w)) / track->slideTime;
        track->slideBy = 0;
    }
    track->lastKey = track->key;
    track->lastTranspose = track->transpose;
}

/* Step for a value that gets to `to` in so many frames. It is a fraction with `shift` bits. */
s32 fadeCalcStep(s32 *value, s32 to, s32 frames, s32 shift) {
    s32 mask = (1 << shift) - 1;
    s32 v = *value & ~mask;
    to <<= shift;
    shift = to - v;
    shift /= frames;
    *value = v;
    if (to < v) {
        *value = v | mask;
        shift--;
    } else {
        shift++;
    }
    return shift;
}

/* Instrument for a track; start: where the sample begins. */
void trackUseInstrument(SoundTrack *track, Instrument *instrument, s32 start) {
    track->voice.start = start;
    track->voice.loop = instrument->loop;
    track->voice.adsr1 = instrument->adsr1;
    track->voice.adsr2 = instrument->adsr2;
    track->voice.changed |= 0x1FF80;
}

/* The same with the number of an instrument; it starts at its beginning. */
void trackSetInstrument(SoundTrack *track, s32 instrument) {
    Instrument *e;
    track->instrument = instrument;
    e = &gInstruments[instrument];
    trackUseInstrument(track, e, e->start);
}

/* A sound is over. */
void soundTrackEnd(SoundTrack *track, u32 bit) {
    u32 m = ~bit;
    gSound.playing &= m;
    gSound.paused &= m;
    gSound.noise &= m;
    gSound.reverb &= m;
    gSound.pitchMod &= m;
    gSound.noteOn &= m;
    gSound.notes &= m;
    track->voices = 0;
    track->tag = 0;
}

/* A0: the end of the track */
void seqEnd(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        bit = ~bit;
        if ((gSong->tracks &= bit) == 0) {
            gSongSkips = 0;
            gSong->number = 0;
            gSong->flags = 0;
        }
        {
            Song *song = gSong;
            song->notes &= bit;
            song->important &= bit;
            song->fixed &= bit;
            song->noise &= bit;
            song->reverb &= bit;
            song->pitchMod &= bit;
        }
    } else {
        soundTrackEnd(track, bit);
    }
    track->flags = 0;
    gSoundState.changed |= 0x110;
}

/* FE 00: tempo */
void seqTempo(SoundTrack *track) {
    Song *song = gSong;
    song->tempo = track->next[0] << 16;
    song->tempo |= track->next[1] << 24;
    track->next += 2;
    song->tempoTime = 0;
}

/* FE 01: change the tempo: frames, to */
void seqTempoFade(SoundTrack *track) {
    Song *song = gSong;
    u8 *p;
    s32 v;
    s32 t;
    s32 old;
    song->tempoTime = v = *track->next++;
    if (v == 0) {
        song->tempoTime = 0x100;
    }
    p = track->next;
    t = (p[0] << 16) | (p[1] << 24);
    track->next = p + 2;
    old = gSong->tempo & 0xFFFF0000;
    gSong->tempoStep = (t - old) / gSong->tempoTime;
    gSong->tempo = old;
}

/* FE 02: depth of the reverb */
void seqReverbDepth(SoundTrack *track) {
    Song *cur = gSong;
    u8 *p = track->next;
    s32 hi = (s8)p[1];
    s32 lo = p[0];
    track->next = p + 2;
    cur->reverbDepthTime = 0;
    hi <<= 20;
    lo <<= 12;
    hi |= lo;
    gSoundState.changed |= 0x80;
    cur->reverbDepth = hi;
}

/* FE 03: change the depth of the reverb: frames, to */
void seqReverbDepthFade(SoundTrack *track) {
    Song *song = gSong;
    u8 *p;
    s32 t;
    s32 old;
    song->reverbDepthTime = *track->next++;
    if (song->reverbDepthTime == 0) {
        song->reverbDepthTime = 0x100;
    }
    p = track->next;
    t = ((s8)p[1] << 20) | (p[0] << 12);
    track->next = p + 2;
    old = gSong->reverbDepth & ~0xFFF;
    gSong->reverbDepthStep = (t - old) / gSong->reverbDepthTime;
    gSong->reverbDepth = old;
}

/* FE 06: go to: offset */
void seqGoto(SoundTrack *track) {
    u8 *p = track->next;
    track->next = p + (s16)(p[0] | (p[1] << 8));
}

/* FE 07: go to, if the number is not above Song.value: number, offset */
void seqGotoIfValue(SoundTrack *track) {
    Song *cur = gSong;
    u8 *p = track->next;
    s32 v = *p++;
    track->next = p;
    if (v <= cur->value) {
        track->next = p + (s16)(p[0] | (p[1] << 8));
    } else {
        track->next = p + 2;
    }
}

/* FE 0E: call: offset; ... */
void seqCall(SoundTrack *track) {
    u8 *p = track->next;
    s16 off = p[0] | (p[1] << 8);
    track->back = p + 2;
    track->next += off;
}

/* FE 0F: ... return */
void seqReturn(SoundTrack *track) {
    track->next = track->back;
}

/* A3: level (a second volume) */
void seqLevel(SoundTrack *track) {
    u8 v = *track->next++;
    track->voice.changed |= VOICE_VOLUME;
    track->level = v << 8;
}

/* FE 12: change the level: frames, to */
void seqLevelFade(SoundTrack *track) {
    s32 q;
    s32 v = *track->next++;
    track->levelTime = v;
    if (v == 0) {
        track->levelTime = 0x100;
    }
    q = *track->next++ << 8;
    q -= (track->level &= 0x7F00);
    track->levelStep = q / track->levelTime;
}

/* A8: volume */
void seqVolume(SoundTrack *track) {
    s32 v = NEXT_SIGNED(track);
    track->volumeTime = 0;
    track->voice.changed |= VOICE_VOLUME;
    track->noteVolumeTime = 0;
    track->volume.w = v << 23;
}

/* A9: change the volume: frames, to */
void seqVolumeFade(SoundTrack *track) {
    s32 q;
    s32 v = *track->next++;
    track->volumeTime = v;
    if (v == 0) {
        track->volumeTime = 0x100;
    }
    q = (s8)*track->next++ << 23;
    q -= (track->volume.w &= 0xFFFF0000);
    track->noteVolumeTime = 0;
    track->volumeStep = q / track->volumeTime;
}

/* FE 19: each note changes the volume: from, frames, to */
void seqNoteVolume(SoundTrack *track) {
    s32 q;
    s32 v;
    track->noteVolume = (s8)*track->next++ << 23;
    v = *track->next++;
    track->noteVolumeTime = v;
    if (v == 0) {
        track->noteVolumeTime = 0x100;
    }
    q = (s8)*track->next++ << 23;
    q -= track->noteVolume;
    track->noteVolumeStep = q / track->noteVolumeTime;
}

/* FE 1A: notes last until the next one, ... */
void seqFullNotesOn(SoundTrack *track) {
    track->flags |= TRACK_FULL;
}

/* FE 1B: ... they do not */
void seqFullNotesOff(SoundTrack *track) {
    track->flags &= ~TRACK_FULL;
}

/* AA: pan */
void seqPan(SoundTrack *track) {
    s32 v = *track->next++;
    track->panTime = 0;
    track->voice.changed |= VOICE_VOLUME;
    track->pan = ((v + 0x40) & 0xFF) << 8;
}

/* AB: change the pan: frames, to */
void seqPanFade(SoundTrack *track) {
    s32 q;
    s32 v = *track->next++;
    track->panTime = v;
    if (v == 0) {
        track->panTime = 0x100;
    }
    q = ((*track->next++ + 0x40) & 0xFF) << 8;
    q -= (track->pan &= 0xFF00);
    track->panStep = q / track->panTime;
}

/* A5: octave */
void seqOctave(SoundTrack *track) {
    track->octave = *track->next++;
}

/* A6: one octave up */
void seqOctaveUp(SoundTrack *track) {
    track->octave = (track->octave + 1) & 0xF;
}

/* A7: one octave down */
void seqOctaveDown(SoundTrack *track) {
    track->octave = (track->octave - 1) & 0xF;
}

/* A1: instrument */
void seqInstrument(SoundTrack *track) {
    s32 v = *track->next++;
    Instrument *e = &gInstruments[v];
    trackUseInstrument(track, e, e->start);
    track->instrument = v;
    track->voice.scale = 0;
    track->flags &= ~TRACK_INSTRUMENT;
}

/* FE 0A: instrument, but it starts with the silence at 0x1010 */
void seqInstrumentSilent(SoundTrack *track) {
    s32 v = *track->next++;
    trackUseInstrument(track, &gInstruments[v], 0x1010);
    track->instrument = v;
    track->voice.scale = 0;
    track->flags &= ~TRACK_INSTRUMENT;
}

/* FE 14: instrument with zones */
void seqInstrumentZones(SoundTrack *track) {
    u8 idx = *track->next++;
    u16 *tbl = (u16 *)gSong->zones;
    if (tbl != NULL) {
        if (tbl[idx] > 0x8000) {
            track->flags &= ~TRACK_ZONES;
            track->voice.scale = 0;
            return;
        }
        track->zones = (u8 *)tbl + tbl[idx] + 0x20;
        track->key = 0xFF;
        track->flags = (track->flags & ~TRACK_INSTRUMENT) | 0x1000;
    }
}

/* B3: the envelope of the instrument again */
void seqEnvelopeReset(SoundTrack *track) {
    Instrument *t = &gInstruments[track->instrument];
    u16 e;
    track->voice.adsr1 = t->adsr1;
    e = t->adsr2;
    track->voice.changed |= 0xFF00;
    track->flags &= 0xE6FFFFFF;
    track->voice.adsr2 = e;
}

/* C0: transpose, halftones */
void seqTranspose(SoundTrack *track) {
    track->transpose = (s8)*track->next++;
}

/* C1: transpose, relative */
void seqTransposeAdd(SoundTrack *track) {
    track->transpose += (s8)*track->next++;
}

/* A4: slide the next note: frames, halftones */
void seqSlide(SoundTrack *track) {
    s32 v = *track->next++;
    track->slideLength = v;
    if (v == 0) {
        track->slideLength = 0x100;
    }
    track->slideBy = NEXT_SIGNED(track);
}

/* DA: glide from note to note: frames */
void seqGlideOn(SoundTrack *track) {
    s32 v = *track->next++;
    track->glide = v;
    if (v == 0) {
        track->glide = 0x100;
    }
    track->lastTranspose = 0;
    track->lastKey = 0;
    track->legato = 1;
}

/* DB: no glide */
void seqGlideOff(SoundTrack *track) {
    track->glide = 0;
}

/* D8: fine tune */
void seqFineTune(SoundTrack *track) {
    u32 t;
    s32 v;
    track->fineTune = (s8)*track->next++;
    t = track->pitch * (u8)track->fineTune;
    if (track->fineTune < 0) {
        v = (t >> 8) - track->pitch;
    } else {
        v = t >> 7;
    }
    track->detune = v;
    track->voice.changed |= VOICE_PITCH;
}

/* D9: fine tune, relative */
void seqFineTuneAdd(SoundTrack *track) {
    s32 w = track->pitch;
    u32 r;
    track->fineTune += NEXT_SIGNED(track);
    r = w * (r = (u8)track->fineTune);
    if (track->fineTune < 0) {
        r = (r >> 8) - w;
    } else {
        r >>= 7;
    }
    track->detune = r;
    track->voice.changed |= VOICE_PITCH;
}

/* B4: vibrato: delay (sounds: depth), rate, shape */
void seqVibrato(SoundTrack *track) {
    u32 c;
    u32 r, n;
    s32 k;

    track->flags |= TRACK_VIBRATO;
    if (track->isSound != 0) {
        track->vibratoDelay = 0;
        c = *track->next++;
        if (c != 0) {
            track->vibratoDepth = c << 8;
        }
    } else {
        track->vibratoDelay = *track->next++;
    }
    track->vibratoRate = *track->next++ << 10;
    if (track->vibratoRate == 0) {
        track->vibratoRate = 0x40000;
    }
    track->vibratoShape = *track->next++;
    k = *(u16 *)&track->pitch;
    n = ((u32)(track->vibratoDepth & 0x7F00) >> 8);
    if (!(track->vibratoDepth & 0x8000)) {
        r = n * ((k * 15) >> 8);
    } else {
        r = n * k;
    }
    track->vibratoSize = r >> 7;
    track->vibratoWave = gWaveShapes[track->vibratoShape];
    track->vibratoWait = track->vibratoDelay;
    track->vibratoNext = 1;
    track->vibratoRateTime = 0;
}

/* B5: depth of the vibrato */
void seqVibratoDepth(SoundTrack *track) {
    s32 k;
    u16 v;
    u32 r, n;

track->vibratoDepth = *track->next++ << 8;
k = track->pitch;
v = track->vibratoDepth;
n = (u32)(v & 0x7F00) >> 8;
    if (!(v & 0x8000)) {
        r = n * ((k * 15) >> 8);
    } else {
        r = n * k;
    }
    track->vibratoSize = r >> 7;
}

/* DD: change it: frames, to */
void seqVibratoDepthFade(SoundTrack *track) {
    s32 q;
    s32 v;
    v = *track->next++;
    if (!v) v = 0x100;
    q = (*track->next++ << 8) - track->vibratoDepth;
    track->vibratoDepthTime = v;
    track->vibratoDepthStep = q / v;
}

/* E4: change the rate of the vibrato: frames, to */
void seqVibratoRateFade(SoundTrack *track) {
    s32 v = *track->next++;
    if (v == 0) {
        v = 0x100;
    }
    track->vibratoRateTime = v;
    track->vibratoRateStep = fadeCalcStep((s32 *)&track->vibratoRate, *track->next++, v, 10);
}

/* B6: no vibrato */
void seqVibratoOff(SoundTrack *track) {
    track->flags &= ~TRACK_VIBRATO;
    track->vibrato = 0;
    track->voice.changed |= VOICE_PITCH;
}

/* B8: tremolo: delay (sounds: depth), rate, shape */
void seqTremolo(SoundTrack *track) {
    u32 c;

    track->flags |= TRACK_TREMOLO;
    c = *track->next++;
    if (track->isSound != 0) {
        track->tremoloDelay = 0;
        if (c != 0) {
            track->tremoloDepth = (c & 0x7F) << 8;
        }
    } else {
        track->tremoloDelay = c;
    }
    track->tremoloRate = *track->next++ << 10;
    if (track->tremoloRate == 0) {
        track->tremoloRate = 0x40000;
    }
    track->tremoloShape = *track->next++;
    track->tremoloWave = gWaveShapes[track->tremoloShape];
    track->tremoloWait = track->tremoloDelay;
    track->tremoloNext = 1;
    track->tremoloRateTime = 0;
}

/* B9: depth of the tremolo */
void seqTremoloDepth(SoundTrack *track) {
    track->tremoloDepth = (*track->next++ & 0x7F) << 8;
}

/* DE: change it: frames, to */
void seqTremoloDepthFade(SoundTrack *track) {
    s32 q;
    s32 v;
    v = *track->next++;
    if (!v) v = 0x100;
    q = ((*track->next++ & 0x7F) << 8) - track->tremoloDepth;
    track->tremoloDepthTime = v;
    track->tremoloDepthStep = q / v;
}

/* E5: change the rate of the tremolo: frames, to */
void seqTremoloRateFade(SoundTrack *track) {
    s32 v = *track->next++;
    if (v == 0) {
        v = 0x100;
    }
    track->tremoloRateTime = v;
    track->tremoloRateStep = fadeCalcStep((s32 *)&track->tremoloRate, *track->next++, v, 10);
}

/* BA: no tremolo */
void seqTremoloOff(SoundTrack *track) {
    track->flags &= ~TRACK_TREMOLO;
    track->tremolo = 0;
    track->voice.changed |= VOICE_VOLUME;
}

/* BC: pan wave: rate, shape */
void seqPanWave(SoundTrack *track) {
    s32 v;
    s16 *t;
    track->flags |= TRACK_PAN_WAVE;
    v = *track->next++ << 10;
    track->panRate = v;
    if (v == 0) {
        track->panRate = 0x40000;
    }
    track->panShape = *track->next++;
    t = gWaveShapes[track->panShape];
    track->panNext = 1;
    track->panRateTime = 0;
    track->panWave = t;
}

/* BD: depth of the pan wave */
void seqPanWaveDepth(SoundTrack *track) {
    track->panDepth = *track->next++ << 7;
}

/* DF: change it: frames, to */
void seqPanWaveDepthFade(SoundTrack *track) {
    s32 q;
    s32 v;
    v = *track->next++;
    if (!v) v = 0x100;
    q = (*track->next++ << 7) - track->panDepth;
    track->panDepthTime = v;
    track->panDepthStep = q / v;
}

/* E6: change the rate of the pan wave: frames, to */
void seqPanWaveRateFade(SoundTrack *track) {
    s32 v = *track->next++;
    if (v == 0) {
        v = 0x100;
    }
    track->panRateTime = v;
    track->panRateStep = fadeCalcStep((s32 *)&track->panRate, *track->next++, v, 10);
}

/* BE: no pan wave */
void seqPanWaveOff(SoundTrack *track) {
    track->flags &= ~TRACK_PAN_WAVE;
    track->panWobble = 0;
    track->voice.changed |= VOICE_VOLUME;
}

/* C4: noise, ... */
void seqNoiseOn(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        gSong->noise |= bit;
    } else {
        gSound.noise |= bit;
    }
    gSoundState.changed |= 0x110;
}

/* C5: ... off */
void seqNoiseOff(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        gSong->noise &= ~bit;
    } else {
        gSound.noise &= ~bit;
    }
    gSoundState.changed |= 0x110;
    track->noiseTime = 0;
}

/* C6: the voice before changes the pitch (by the SPU), ... */
void seqPitchModOn(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        gSong->pitchMod |= bit;
    } else if (track->flags & TRACK_SECOND) {
        gSound.pitchMod |= bit;
    }
    gSoundState.changed |= 0x100;
}

/* C7: ... off */
void seqPitchModOff(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        gSong->pitchMod &= ~bit;
    } else {
        gSound.pitchMod &= ~bit;
    }
    gSoundState.changed |= 0x100;
    track->pitchModTime = 0;
}

/* C2: reverb, ... */
void seqReverbOn(SoundTrack *track, s32 bit) {
    if ((u16)track->isSound == 0) {
        gSong->reverb |= bit;
    } else {
        gSound.reverb |= bit;
    }
    gSoundState.changed |= 0x100;
}

/* C3: ... off */
void seqReverbOff(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        gSong->reverb &= ~bit;
    } else {
        gSound.reverb &= ~bit;
    }
    gSoundState.changed |= 0x100;
}

/* CC: legato: notes do not start again, ... */
void seqLegatoOn(SoundTrack *track) {
    track->legato = 1;
}

/* CD: legato off: trackLookAhead does it */
void seqLegatoOff(void) {
}

/* D0: for sounds: notes are not cut off before the next one, ... */
void seqUncutNotesOn(SoundTrack *track) {
    if (track->isSound != 0) {
        track->legato = 4;
    }
}

/* D1: that off: trackLookAhead does it */
void seqUncutNotesOff(void) {
}

/* AC: noise clock; with 0xC0: relative */
void seqNoiseClock(SoundTrack *track) {
    u32 v = *track->next++;
    if (track->isSound == 0) {
        if (v & 0xC0) {
            Song *song = gSong;
            song->noiseClock = (song->noiseClock + (v & 0x3F)) & 0x3F;
        } else {
            gSong->noiseClock = v;
        }
    } else if (v & 0xC0) {
        gSound.noiseClock = (gSound.noiseClock + (v & 0x3F)) & 0x3F;
    } else {
        gSound.noiseClock = v;
    }
    gSoundState.changed |= 0x10;
}

/* AD: attack rate */
void seqAttackRate(SoundTrack *track) {
    s32 v = *track->next++;
    track->voice.changed |= 0x900;
    track->flags |= TRACK_OWN_ATTACK;
    track->voice.adsr1 = (track->voice.adsr1 & 0x80FF) | (v << 8);
}

/* AE: decay rate */
void seqDecayRate(SoundTrack *track) {
    u8 *p = track->next;
    s32 v = *p;
    track->next = p + 1;
    track->voice.changed |= 0x1000;
    track->voice.adsr1 = (track->voice.adsr1 & 0xFF0F) | (v << 4);
}

/* AF: sustain level */
void seqSustainLevel(SoundTrack *track, u32 bit) {
    u32 v = *track->next++;
    track->voice.changed |= 0x8000;
    track->voice.adsr1 = (track->voice.adsr1 & 0xFFF0) | v;
}

/* B1: sustain rate */
void seqSustainRate(SoundTrack *track) {
    s32 v = *track->next++;
    track->voice.changed |= 0x2200;
    track->flags |= TRACK_OWN_SUSTAIN;
    track->voice.adsr2 = (track->voice.adsr2 & 0xE03F) | (v << 6);
}

/* B2: release rate */
void seqReleaseRate(SoundTrack *track) {
    s32 v = *track->next++;
    track->voice.changed |= 0x4400;
    track->flags |= TRACK_OWN_RELEASE;
    track->voice.adsr2 = (track->voice.adsr2 & 0xFFE0) | v;
}

/* B7: attack mode */
void seqAttackMode(SoundTrack *track) {
    s32 v = *track->next++;
    track->voice.adsr1 &= 0x7FFF;
    if (v == 5) {
        track->voice.adsr1 |= 0x8000;
    }
    track->voice.changed |= 0x100;
}

/* BB: sustain mode */
void seqSustainMode(SoundTrack *track) {
    u16 v = *track->next++;
    u16 t = track->voice.adsr2 & 0x3FFF;
    track->voice.adsr2 = t;
    switch (v) {
    case 3:
        track->voice.adsr2 = t | 0x4000;
        break;
    case 5:
        track->voice.adsr2 = t | 0x8000;
        break;
    case 7:
        track->voice.adsr2 = t | 0xC000;
        break;
    }
    track->voice.changed |= 0x200;
}

/* BF: release mode */
void seqReleaseMode(SoundTrack *track) {
    s32 v = *track->next++;
    track->voice.adsr2 &= 0xFFDF;
    if (v == 7) {
        track->voice.adsr2 |= 0x20;
    }
    track->voice.changed |= 0x400;
}

/* FE 10: voices before this one are only for important tracks, ... */
void seqVoicesReserve(SoundTrack *track) {
    gSong->firstVoice = *track->next++;
}

/* FE 11: ... for all */
void seqVoicesReserveOff(void) {
    gSong->firstVoice = 0;
}

/* C8: a loop begins */
void seqLoopBegin(SoundTrack *track) {
    track->loop = (track->loop + 1) & 3;
    track->loops[track->loop] = track->next;
    track->loopCount[track->loop] = 0;
    track->loopPlace[track->loop] = track->place;
}

/* C9: end of the loop: how many times */
void seqLoopEnd(SoundTrack *track) {
    u32 n = *track->next++;
    if (n == 0) {
        n = 0x100;
    }
    if ((u16)++track->loopCount[track->loop] != n) {
        track->next = track->loops[track->loop];
        track->place = track->loopPlace[track->loop];
    } else {
        track->loop = (track->loop - 1) & 3;
    }
}

/* FE 08: go to, if this is the last time in the loop: times, offset; ... */
void seqGotoLastLoop(SoundTrack *track) {
    u8 *p = track->next;
    s32 v = *p++;
    track->next = p;
    if (v == 0) {
        v = 0x100;
    }
    if (track->loopCount[track->loop] + 1 != v) {
        track->next = (p + 2);
        return;
    }
    track->next = (p + (s16)(p[0] | (p[1] << 8)));
}

/* FE 09: ... and leave the loop */
void seqLeaveLastLoop(SoundTrack *track) {
    u8 *p = track->next;
    s32 v = *p++;
    track->next = p;
    if (v == 0) {
        v = 0x100;
    }
    if (track->loopCount[track->loop] + 1 != v) {
        track->next = (p + 2);
        return;
    }
    track->next = (p + (s16)(p[0] | (p[1] << 8)));
    track->loop = (track->loop - 1) & 3;
}

/* CA: end of a loop without end */
void seqLoopForever(SoundTrack *track) {
    track->loopCount[track->loop]++;
    track->next = track->loops[track->loop];
    track->place = track->loopPlace[track->loop];
}

/* A2: length of the next note */
void seqNextLength(SoundTrack *track) {
    u32 v = *track->next++;
    track->fixedLength = 0;
    track->gate = v;
    track->length = v;
    track->oldLength = v;
}

/* DC: length of all notes, relative to the last one (0: their own again) */
void seqFixedLength(SoundTrack *track) {
    s32 v = NEXT_SIGNED(track);
    if (v != 0) {
        v += track->oldLength;
        if (v <= 0) {
            v = 1;
        } else if (v >= 0x100) {
            v = 0xFF;
        }
    }
    track->fixedLength = v;
}

/* FE 04: drums, ... */
void seqDrumsOn(SoundTrack *track) {
    if (gSong->drums != 0) {
        track->flags = (track->flags & ~TRACK_INSTRUMENT) | 8;
    }
}

/* FE 05: ... off */
void seqDrumsOff(SoundTrack *track) {
    track->flags &= ~TRACK_DRUMS;
    track->voice.scale = 0;
}

/* FE 15: ticks of a beat, beats of a bar */
void seqTimeSignature(SoundTrack *track) {
    Song *song = gSong;
    song->ticks = *track->next++;
    song->beats = *track->next++;
    song->tick = 0;
    song->beat = 0;
}

/* FE 16: number of the bar */
void seqBar(SoundTrack *track) {
    Song *song = gSong;
    song->bar = *track->next++;
    song->bar |= *track->next++ << 8;
}

/* B0: decay rate, sustain level */
void seqDecaySustain(SoundTrack *track, s32 bit) {
    seqDecayRate(track);
    seqSustainLevel(track, bit);
}

/* CE: noise for some time: frames */
void seqNoiseTimed(SoundTrack *track, u32 bit) {
    s32 v = *track->next++;
    track->noiseTime = v != 0 ? v + 1 : 0x101;
    seqNoiseOn(track, bit);
}

/* CF: turn the noise over after: frames */
void seqNoiseDelay(SoundTrack *track) {
    u32 v = *track->next++;
    if (v != 0) {
        track->noiseTime = v + 1;
    } else {
        track->noiseTime = 0x101;
    }
}

/* D2: pitch modulation for some time: frames */
void seqPitchModTimed(SoundTrack *track, u32 bit) {
    s32 v = *track->next++;
    track->pitchModTime = v != 0 ? v + 1 : 0x101;
    seqPitchModOn(track, bit);
}

/* D3: turn the pitch modulation over after: frames */
void seqPitchModDelay(SoundTrack *track) {
    u32 v = *track->next++;
    if (v != 0) {
        track->pitchModTime = v + 1;
    } else {
        track->pitchModTime = 0x101;
    }
}

/* CB: all effects off */
void seqEffectsOff(SoundTrack *track, u32 bit) {
    track->flags &= ~0x37;
    seqNoiseOff(track, bit);
    seqPitchModOff(track, bit);
    seqReverbOff(track, bit);
    track->legato &= 0xFFFA;
}

/* D4: the track before changes the pitch (by the driver), ... */
void seqPitchFollowOn(SoundTrack *track) {
    track->flags |= TRACK_PITCH_MOD;
}

/* D5: ... off */
void seqPitchFollowOff(SoundTrack *track) {
    track->flags &= ~TRACK_PITCH_MOD;
}

/* D6: the track before changes the volume, ... */
void seqVolumeFollowOn(SoundTrack *track) {
    track->flags |= TRACK_VOLUME_MOD;
}

/* D7: ... off */
void seqVolumeFollowOff(SoundTrack *track) {
    track->flags &= ~TRACK_VOLUME_MOD;
}

/* FE 0B: play a sound: number */
void seqPlaySound(SoundTrack *track) {
    gSeqSoundArgs[0] = *track->next++;
    gSeqSoundArgs[1] = gSeqSoundVoices;
    gSeqSoundArgs[2] = track->pan >> 8;
    gSeqSoundArgs[3] = track->level >> 8;
    cmdPlay(gSeqSoundArgs);
    gSeqSoundVoices ^= 3;
}

/* E0: a sound that finishes its loop when it is stopped */
void seqFinishLoop(SoundTrack *track) {
    track->flags |= TRACK_FINISH;
}

/* FE 1C: skip one byte */
void seqSkipByte(SoundTrack *track) {
    track->next++;
}

/* FE 1D: an important track: it gets its voice first, ... */
void seqImportantOn(s32 track, s32 bit) {
    gSong->important |= bit;
}

/* FE 1E: ... not any more */
void seqImportantOff(s32 track, s32 bit) {
    gSong->important &= ~bit;
}

/* E1: random pitch for each note: how much */
void seqRandomPitchOn(SoundTrack *track) {
    track->random = *track->next++;
}

/* E2: ... off */
void seqRandomPitchOff(SoundTrack *track) {
    track->random = 0;
}

/* FE 13: its note is not kept by SND_SONG_KEEP */
void seqDoNotKeep(s32 track, s32 bit) {
    gSong->cut |= bit;
}

/* E3, E7-FE, FE 0C-0D, FE 17-18, FE 1F, FF: without a function: they end the track */
void seqUnused(SoundTrack *track, u32 bit) {
    seqEnd(track, bit);
}

/* Stop the stream. */
void streamEnd(void) {
    s32 m;
    if (gSoundStream.hwVoices != 0) {
        SpuSetIRQ(0);
        SpuSetIRQCallback(0);
        spuKeyOff(gSoundStream.hwVoices);
        voiceSetLoop(gSoundStream.hwVoice, SILENCE_LOOP);
        voiceSetLoop(gSoundStream.hwVoice + 1, SILENCE_LOOP);
        m = gSoundStream.hwVoices;
        gSoundStream.hwVoices = 0;
        gSound.reverb &= ~m;
        gSoundState.changed |= 0x100;
    }
}

/* Two voices next to each other for the stream; -1: none. */
s32 streamFindVoices(void) {
    s32 i;
    u32 mask;
    u32 bits;
    do {
        mask = 0xC00000;
        bits = gSound.playing | gSound.paused;
        for (i = 11; i != 0; i--, mask >>= 1) {
            if (!(bits & mask)) {
                break;
            }
        }
        if (i != 0) {
            return i + 11;
        }
        soundsEnd(0, STOP_OLDEST);
    } while (bits != (gSound.playing | gSound.paused));
    return -1;
}

/* A voice of the stream. mode: 1: left, 2: right, 3: middle, 0: pan. */
void streamVoiceSet(s32 voice, s32 mode, s32 start, s32 loop) {
    s16 l;
    s16 r;
    s16 h;
    if (gSoundState.mode & 2) {
        l = r = (gSoundStream.volume * gPanTable[0x80]) >> 16;
    } else if (mode == 1) {
        l = gSoundStream.volume >> 1;
        r = 0;
    } else if (mode == 2) {
        l = 0;
        r = gSoundStream.volume >> 1;
    } else if (mode == 3) {
        h = gSoundStream.volume >> 1;
        l = r = (h >> 1) + (h >> 2);
    } else {
        u32 p = gSoundStream.pan;
        l = (gSoundStream.volume * gPanTable[p]) >> 16;
        p ^= 0xFF;
        r = (gSoundStream.volume * gPanTable[p]) >> 16;
    }
    voiceSetVolume(voice, l, r, 0);
    voiceSetPitch(voice, gSoundStream.pitch);
    voiceSetStart(voice, start);
    voiceSetLoop(voice, loop);
    voiceSetAttack(voice, 0, 1);
    voiceSetDecay(voice, 0xF);
    voiceSetSustainLevel(voice, 0xF);
    voiceSetSustainRate(voice, 0x7F, 3);
    voiceSetRelease(voice, 6, 3);
}

/* SND_STREAM_STOP */
void cmdStreamStop(void) {
    streamEnd();
}

/* SND_STREAM_VOLUME */
void cmdStreamVolume(s32 *args) {
    s32 v = *args;
    gSoundStream.volumeTime = 0;
    gSoundStream.volume = v;
    if (gSoundStream.hwVoices != 0) {
        voiceSetVolume(gSoundStream.hwVoice, (s16)(v >> 1), 0, 0);
        voiceSetVolume(gSoundStream.hwVoice + 1, 0, (s16)(gSoundStream.volume >> 1), 0);
    }
}

/* SND_STREAM_FADE */
void cmdStreamFade(s32 *args) {
    s16 d;
    if (args[0] == 0) {
        d = 1;
    } else {
        d = args[0];
    }
    gSoundStream.volumeStep = (s16)((s16)(args[1] - gSoundStream.volume) / d);
    gSoundStream.volumeTime = d;
}

/* The next part of the buffer: it is a ring. */
u32 streamNextPart(u32 *part) {
    gSoundStream.played++;
    (*part)++;
    if (gSoundStream.nparts - 1 < *part) {
        *part = 0;
    }
    return *part;
}

/* Start the stream. It plays from two buffers in the memory of the SPU at 0xF100 and 0x10100, each with a half for the left and
 * the right side. When the SPU gets to one of them (IRQ), the other one is filled. */
void streamBegin(void) {
    s32 v;
    StreamPart *h;
    s32 vol;
    v = streamFindVoices();
    if (v != -1) {
        SpuSetIRQ(0);
        SpuSetIRQCallback(0);
        h = (StreamPart *)(gSoundStream.buffer + 0x80);
        if (h->fadeIn != 0 && gSoundStream.volumeTime == 0) {
            vol = gSoundStream.volume;
            gSoundStream.volume = 0;
            streamFade(h->fadeIn, vol >> 8);
        }
        gSoundStream.read = gSoundStream.buffer;
        gSoundStream.total = h->total;
        gSoundStream.done = h->done;
        gSoundStream.hwVoice = v;
        gSoundStream.hwVoices = (1 << v) | (1 << (v + 1));
        gSoundStream.readPart = 0;
        voiceSetLoop(v, SILENCE_LOOP);
        voiceSetLoop(v + 1, SILENCE_LOOP);
        spuKeyOff(gSoundStream.hwVoices);
        gSoundStream.flags = h->flags;
        gSoundStream.pitch = h->pitch;
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(0xF100);
        gSpuTransfer = 1;
        SpuSetTransferCallback(streamFirstLoaded);
        SpuWrite(gSoundStream.read + 0xD0, 0x2000);
        streamNextPart((u32 *)&gSoundStream.readPart);
        streamNextPart((u32 *)&gSoundStream.readPart);
        gSound.reverb &= ~gSoundStream.hwVoices;
        gSound.pitchMod &= ~gSoundStream.hwVoices;
        gSound.noise &= ~gSoundStream.hwVoices;
        gSoundState.changed |= 0x100;
    }
}

/* Start the voices and wait for the second buffer. */
void streamVoicesStart(s32 size, s32 addr, void (*cb)()) {
    if (gSoundStream.hwVoices != 0) {
        SpuSetTransferCallback(0);
        gSpuTransfer = 0;
        if (gSoundStream.total > 0xE60) {
            gSoundStream.read += size;
            SpuSetIRQCallback(cb);
        } else {
            SpuSetIRQCallback(streamEnd);
            addr = SILENCE_LOOP;
        }
        SpuSetIRQAddr(addr + 8);
        spuKeyOn(gSoundStream.hwVoices);
        SpuSetIRQ(1);
    }
}

/* The first two parts are in the SPU. */
void streamFirstLoaded(void) {
    streamVoiceSet(gSoundStream.hwVoice, 1, 0xF100, 0x10100);
    streamVoiceSet(gSoundStream.hwVoice + 1, 2, 0xF900, 0x10900);
    streamVoicesStart(0x2000, 0x10100, streamFillFirst);
}

/* Fill one of the two buffers, the voices go on there. The last part: they go on in the silence. */
s32 streamFill(s32 addr, s32 addr2, s32 size, void (*cb)()) {
    StreamPart *h;
    if (gSoundStream.hwVoices != 0) {
        h = (StreamPart *)(gSoundStream.read + 0x80);
        if (h->magic == 0x4F414B41 /* "AKAO" */) {
            SpuSetIRQ(0);
            SpuSetTransferStartAddr(addr);
            soundTransferBegin();
            streamNextPart((u32 *)&gSoundStream.readPart);
            SpuWrite(gSoundStream.read + 0xD0, size - 0xD0);
            gSoundStream.frame = h->frame;
            gSoundStream.done = h->done;
            if ((u32)h->total > (u32)h->done) {
                SpuSetIRQCallback(cb);
                gSoundStream.read += size;
                if (gSoundStream.readPart == 0) {
                    gSoundStream.read = gSoundStream.buffer;
                }
            } else {
                SpuSetIRQCallback(streamEnd);
                addr2 = SILENCE_LOOP;
                addr = addr2;
            }
            voiceSetLoop(gSoundStream.hwVoice, addr);
            voiceSetLoop(gSoundStream.hwVoice + 1, addr2);
            SpuSetIRQAddr(addr + 8);
            SpuSetIRQ(1);
        }
    }
    return addr;
}

/* The two buffers in turn: each one asks for the other when the SPU gets there. */
void streamFillFirst(void) {
    streamFill(0xF100, 0xF900, 0x1000, streamFillSecond);
}

/* ... the second one. */
void streamFillSecond(void) {
    streamFill(0x10100, 0x10900, 0x1000, streamFillFirst);
}

/* SND_STREAM_START */
void cmdStreamStart(s32 *args) {
    streamEnd();
    gSoundStream.readPart = -1;
    gSoundStream.frame = 0;
    gSoundStream.loaded = 0;
    gSoundStream.played = 0;
    gSoundStream.part = 0;
    gSoundStream.flags = 0x1000000;
    gSoundStream.nparts = (u32)gSoundArgs[1] >> 12;
    gSoundStream.buffer = (u8 *)args[0];
    gSoundStream.size = args[1];
}
