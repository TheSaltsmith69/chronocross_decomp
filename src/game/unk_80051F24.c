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
    s32 magic, frame, w8, wC, total, w14, flags;
    u16 pitch, h1E;
    s32 done, w24, fadeIn;
} StreamPart;

extern s16 D_8006B708[];
extern s16 D_8006B808;
extern s32 D_8008E390;
extern s32 D_8008E38C;
extern u8 D_8008E396;
extern struct { s32 now, last; } D_80089E00;
extern u32 D_80089E38;
extern u16 D_8006B4E8;
extern s32 D_8006B4EC[4];            /* time that the last 4 calls have needed, ... */
extern s32 D_8006B4E4;               /* ... together */
extern u8 D_8006B53C[];              /* length of each command, 0: see trackLookAhead */
extern u8 D_8006B59C[];              /* of those after FE */
extern u32 D_8006B5D8[];             /* pitch of the 12 keys, 0x1000: the first one */
extern u16 D_8006B5BC[];             /* length of the notes */
extern u8 D_8006B608[];              /* random numbers */
extern s16 *D_8006C10C[];            /* shapes of the waves */
extern void (*D_8006CC1C[])();
extern void (*D_8006CD9C[])();
extern s32 D_8008BE30[];
extern s32 D_80089E3C;
extern volatile s32 D_8008BE20;

void trackNextNote(SoundTrack *track, u32 bit);
void streamFirstLoaded(void);
void streamFillFirst(void);
void streamFillSecond(void);


/* sound system state */

/* Volume of everything: to the SPU. */
void masterVolumeWrite(void) {
    s32 v = D_8008BF00.h.hi;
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
void soundSwap(void *a, void *b, u32 n) {
#define s ((u32 *)a)
#define t ((u32 *)b)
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
    s32 i;
    SoundTrack *p;
    u32 m;
    u32 bit;
    s16 l;
    D_8008E38C = (D_8008E38C + 1) & 0xFF;
    if (D_8008BE6C != 0) {
        D_8008BE6C--;
        D_8008BF00.w += D_8008BE68;
        masterVolumeWrite();
    }
    if (D_8008E3A8.hwVoices != 0 && D_8008E3A8.volumeTime != 0) {
        D_8008E3A8.volumeTime--;
        v = D_8008E3A8.volume;
        nv = v + D_8008E3A8.volumeStep;
        if ((nv & 0xFF00) != (v & 0xFF00)) {
            if (D_8008E398.mode & 2) {
                l = (v * D_8006B808) >> 16;
                voiceSetVolume(D_8008E3A8.hwVoice, l, l, 0);
                voiceSetVolume(D_8008E3A8.hwVoice + 1, l, l, 0);
            } else {
                l = nv >> 1;
                voiceSetVolume(D_8008E3A8.hwVoice, l, 0, 0);
                voiceSetVolume(D_8008E3A8.hwVoice + 1, 0, l, 0);
            }
        }
        D_8008E3A8.volume = (u16)nv;
    }
    if (D_8008ADCA != 0) {
        D_8008ADCA--;
        D_8008E394 += D_8008AD44;
    }
    if (D_8008ADC8 != 0) {
        D_8008ADC8--;
        nv = D_8008E390 + D_8008AD40;
        if ((nv & 0xFF0000) != (D_8008E390 & 0xFF0000)) {
            for (bit = 32, p = D_80087980; bit != 0; bit--, p++) {
                p->voice.changed |= VOICE_PITCH;
            }
        }
        D_8008E390 = nv;
    }
    if (D_8008BE50->tracks != 0) {
        if (D_8008BE50->volumeTime != 0) {
            D_8008BE50->volumeTime--;
            nv = D_8008BE50->volume.w + D_8008BE50->volumeStep;
            if ((nv & 0x7F0000) != (D_8008BE50->volume.w & 0x7F0000)) {
                songVolumeChanged(D_8008BE50, D_80087980);
            }
            D_8008BE50->volume.w = nv;
        }
        if (D_8008BE50->panTime != 0) {
            D_8008BE50->panTime--;
            nv = D_8008BE50->pan.w + D_8008BE50->panStep;
            if ((nv & 0x7F0000) != (D_8008BE50->pan.w & 0x7F0000)) {
                songVolumeChanged(D_8008BE50, D_80087980);
            }
            D_8008BE50->pan.w = nv;
        }
    }
    if (D_8008ABF8 != NULL && D_8008ABF8->tracks != 0) {
        if (D_8008ABF8->volumeTime != 0) {
            D_8008ABF8->volumeTime--;
            nv = D_8008ABF8->volume.w + D_8008ABF8->volumeStep;
            if ((nv & 0x7F0000) != (D_8008ABF8->volume.w & 0x7F0000)) {
                songVolumeChanged(D_8008ABF8, D_8008ABF4);
            }
            D_8008ABF8->volume.w = nv;
        }
        if (D_8008ABF8->panTime != 0) {
            D_8008ABF8->volumeTime--; /* bug: panTime is meant */
            nv = D_8008ABF8->pan.w + D_8008ABF8->panStep;
            if ((nv & 0x7F0000) != (D_8008ABF8->pan.w & 0x7F0000)) {
                songVolumeChanged(D_8008ABF8, D_8008ABF4);
            }
            D_8008ABF8->pan.w = nv;
        }
    }
    if (D_8008BEB0.playing != 0) {
        m = D_8008BEB0.playing;
        p = D_80089E40;
        bit = FIRST_SOUND;
        do {
            if (m & bit) {
                if (p->fadeTime != 0) {
                    p->fadeTime--;
                    nv = (s16)p->fade + p->fadeStep;
                    if ((nv & 0xFF00) != ((s16)p->fade & 0xFF00)) {
                        p->voice.changed |= VOICE_VOLUME;
                    }
                    p->fade = nv;
                    if ((D_8008E398.flags & 0x10000) && p->fadeTime == 0 && m == bit) {
                        cmdPauseSounds(&D_8008BEE0);
                        D_8008E398.flags &= ~0x10000;
                    }
                }
                if (p->panMoveTime != 0) {
                    p->panMoveTime--;
                    nv = p->panMove + p->panMoveStep;
                    if ((nv & 0xFF00) != (p->panMove & 0xFF00)) {
                        p->voice.changed |= VOICE_VOLUME;
                    }
                    p->panMove = nv;
                }
                if (p->pitchChangeTime != 0) {
                    p->pitchChangeTime--;
                    nv = p->pitchChange + p->pitchChangeStep;
                    if ((nv & 0xFF00) != (p->pitchChange & 0xFF00)) {
                        p->voice.changed |= VOICE_PITCH;
                    }
                    p->pitchChange = nv;
                }
                m ^= bit;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
    }
}

/* One tick of a song: it goes on by its tempo and does the commands and notes that are due. old: the song that fades out.
 * With D_8008BE18 set it runs on at once until so many bars are over. */
s32 songTick(SoundTrack *tracks, s32 old) {
    u32 t = (u32)D_8008BE50->tempo >> 16;
    u32 c = D_8008E396;
    u32 v;
    s32 k;
    s32 bit;
    SoundTrack *p;

    if (c != 0) {
        if (c < 0x80) {
            t += (t * c) >> 7;
        } else {
            t = (t * c) >> 8;
        }
    }
    v = D_8008BE50->time + t;
    D_8008BE50->time = v;
    if ((v & 0xFFFF0000) || (D_8008E404 & 4)) {
        D_8008BE50->time = v & 0xFFFF;
        do {
            p = tracks;
            bit = 1;
            k = D_8008BE50->tracks;
            do {
                if (k & bit) {
                    p->length--;
                    p->gate--;
                    if (p->length == 0) {
                        trackNextNote(p, bit);
                    } else if (p->gate == 0) {
                        D_8008BE50->noteOff |= bit;
                    }
                    trackUpdateFades(p, bit, 0);
                    k &= ~bit;
                }
                p++;
                bit <<= 1;
            } while (k != 0);
            if (D_8008BE50->tempoTime != 0) {
                D_8008BE50->tempoTime--;
                D_8008BE50->tempo += D_8008BE50->tempoStep;
            }
            if (D_8008BE50->reverbDepthTime != 0) {
                D_8008BE50->reverbDepthTime--;
                D_8008BE50->reverbDepth += D_8008BE50->reverbDepthStep;
                {
                    s32 x = D_8008E398.changed;
                    if (old == 0) {
                        D_8008E398.changed = x | 0x80;
                    }
                }
            }
            if (D_8008BE50->ticks != 0) {
                if (++D_8008BE50->tick == D_8008BE50->ticks) {
                    D_8008BE50->tick = 0;
                    if (++D_8008BE50->beat == D_8008BE50->beats) {
                        if (D_8008E398.changed) { /* FAKE: both the same */
                            D_8008BE50->beat = 0;
                            D_8008BE50->bar++;
                        } else {
                            D_8008BE50->beat = 0;
                            D_8008BE50->bar++;
                        }
                        if (old != 0) {
                            break;
                        }
                        if (D_8008BE18 != 0) {
                            D_8008BE18--;
                        }
                    }
                }
            }
        } while (old == 0 && D_8008BE18 != 0);
    }
    return D_8008BE50->tracks;
}

/* The old song fades out; at the end it stops. */
void songOldFade(Song *song, SoundTrack *tracks) {
    SongFade *s = &D_8008BE58;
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
    SoundTrack *v;
    Song *q;

    t = GetRCnt(0xF2000002);
    D_80089E00.last = D_80089E00.now;
    D_80089E00.now = VSync(-1);
    left = D_80089E00.now - D_80089E00.last;
    n = 1;
    if (left != 0) {
        if (left < 9) {
            bit = left * 4;
            if (D_80089E38 < bit) {
                n += bit - D_80089E38;
            }
            D_80089E38 = D_80089E38 % bit;
        }
    }
    do {
        n--;
        D_80089E38++;
        D_8006B4E8++;
        if ((D_8008BE50->noteOff | D_8008BEB0.noteOff) || (D_8008ABF8 && D_8008ABF8->noteOff)) {
            voicesEndNotes();
        }
        if (D_8008ABF8) {
            if (D_8008ABF8->tracks == 0) {
                D_8008ABF8 = 0;
            } else if ((D_8008BE50->tracks | D_8008BE50->paused) == 0) {
                soundCopy(D_8008ABF8, D_8008BE50, sizeof(Song));
                soundCopy(D_8008ABF4, D_80087980, sizeof(D_80087980));
                q = D_8008ABF8;
                D_8008ABF8 = 0;
                q->number = 0;
                q->tracks = 0;
            }
        }
        if ((D_8008E398.changed | D_8008BE50->notes | D_8008BEB0.notes) || (D_8008ABF8 && D_8008ABF8->notes)) {
            soundUpdateSpu();
        }
        if (D_8008BE50->tracks) {
            songTick(D_80087980, 0);
        }
        if (D_8008ABF8) {
            if (D_8008ABF8->tracks) {
                D_8008BE50 = D_8008ABF8;
                songTick(D_8008ABF4, 1);
                D_8008BE50 = &D_8008ACC0;
            }
            if ((D_8008E398.mode & 0x100) && !(D_8006B4E8 & 3)) {
                songOldFade(D_8008ABF8, D_8008ABF4);
                if (D_8008ABF8->tracks == 0) {
                    D_8008E398.mode &= ~0x100;
                }
            }
        }
        if (D_8008BEB0.playing) {
            step = D_8008BEB0.tempo >> 16;
            switch (D_8008BEB0.speed) {
            case 1:
                step = D_8008BEB0.tempo >> 18;
                break;
            case 2:
                step = D_8008BEB0.tempo >> 17;
                break;
            case 4:
            case 8:
                step <<= 1;
                break;
            }
            left = D_8008BEB0.playing;
            if (((D_8008BEB0.time += step) & 0xFFFF0000) || (D_8008E404 & 4)) {
                D_8008BEB0.time &= 0xFFFF;
                bit = FIRST_SOUND;
                v = D_80089E40;
                do {
                    if (left & bit) {
                        if (!(D_8008E404 & 2) || (v->voices & SOUND_SYSTEM)) {
                            v->age++;
                            v->length--;
                            v->gate--;
                            if (v->length == 0) {
                                trackNextNote(v, bit);
                            } else if (v->gate == 0) {
                                D_8008BEB0.noteOff |= bit;
                                D_8008BEB0.notes &= ~bit;
                            }
                            trackUpdateFades(v, bit, 1);
                        }
                        left ^= bit;
                    }
                    v++;
                    bit <<= 1;
                } while (left);
            }
            if (D_8008BEB0.speed & 8) {
                left = D_8008BEB0.playing;
                if (((D_8008BEB0.time += step) & 0xFFFF0000) || (D_8008E404 & 4)) {
                    D_8008BEB0.time &= 0xFFFF;
                    bit = FIRST_SOUND;
                    v = D_80089E40;
                    do {
                        if (left & bit) {
                            if (!(D_8008E404 & 2) || (v->voices & SOUND_SYSTEM)) {
                                v->age++;
                                v->length--;
                                v->gate--;
                                if (v->length == 0) {
                                    trackNextNote(v, bit);
                                } else if (v->gate == 0) {
                                    D_8008BEB0.noteOff |= bit;
                                    D_8008BEB0.notes &= ~bit;
                                }
                                trackUpdateFades(v, bit, 1);
                            }
                            left ^= bit;
                        }
                        v++;
                        bit <<= 1;
                    } while (left);
                }
            }
        }
        if (!(D_8006B4E8 & 3)) {
            soundUpdateFades();
        }
    } while (n);
    t = GetRCnt(0xF2000002) - t;
    if (t <= 0) {
        t += 0x44E8;
    }
    e = t;
    a = D_8006B4EC[1];
    b = D_8006B4EC[2];
    c = D_8006B4EC[3];
    D_8006B4EC[3] = e;
    D_8006B4EC[0] = a;
    D_8006B4EC[1] = b;
    D_8006B4EC[2] = c;
    D_8006B4E4 = a + b + c + e;
    return t;
}

#define NOT_LEGATO(ch) (*(u16 *)((u8 *)(ch) + 0xB0) &= 0xFFFA)    /* FAKE: the cast */
/* Look ahead: what comes after this note: another note, 0x83 to 0x8E: it goes on, 0x8F and above: a rest or the end. Without
 * a change to the track, except that some commands end the legato. */
s32 trackLookAhead(SoundTrack *ch) {
    u8 *p = ch->next;
    s32 d = ch->loop;
    u32 op;
    s32 len;

    for (;;) {
        if (*p < 0x9A) {
            if (*p >= 0x8F) {
                NOT_LEGATO(ch);
            }
            return *p;
        }
        if (*p < 0xA0) {
            return 0xA0;
        }
        op = *p;
        len = D_8006B53C[op - 0xA0];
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
            len = D_8006B59C[op];
            if (len != 0) {
                p += len;
                continue;
            }
            switch (op) {
            case 8:
            case 9:
                p++;
                if (*p == (u16)ch->loopCount[d] + 1) {
                    p++;
                    d--;
                    d &= 3;
                    goto rel;
                }
                p += 3;
                continue;
            case 6:
            case 14:
                p++;
                goto rel;
            case 7:
                p++;
                if (*p++ > D_8008BE50->value) {
                    goto skip;
                }
            rel:
                op = p[0] + (p[1] << 8);
                p += (s16)op;
                continue;
            skip:
                p += 2;
                continue;
            case 15:
                p = ch->back;
                continue;
            }
            continue;
        case 0xC9:
            p++;
            if (*p == (u16)ch->loopCount[d] + 1) {
                p++;
                d--;
                d &= 3;
                continue;
            }
            p = ch->loops[d];
            continue;
        case 0xCB:
        case 0xCD:
        case 0xD1:
        case 0xDB:
            NOT_LEGATO(ch);
            p++;
            continue;
        case 0xCA:
            if (ch->flags & TRACK_STOPPING) {
                goto def;
            }
            p = ch->loops[d];
            continue;
        default:
        def:
            NOT_LEGATO(ch);
            return 0xA0;
        }
    }
}

/* Take the zone of the instrument that this key is in. */
void trackFindZone(SoundTrack *ch, u32 key) {
    Zone *z;
    Instrument *s;
    s32 flags;
    u32 idx;
    if ((u32)ch->key < key || ch->key == 0xFF) {
        z = (Zone *)ch->zones;
        while (z[1].sustainMode != 0 && z->high < key) {
            z++;
        }
    } else if (key < (u32)ch->key) {
        z = (Zone *)ch->zones;
        while (z[1].sustainMode != 0 && key >= z[1].low) {
            z++;
        }
    } else {
        return;
    }
    flags = ch->flags;
    idx = z->instrument;
    ch->instrument = idx;
    s = &D_8008ADD0[idx];
    ch->voice.start = s->start;
    ch->voice.loop = s->loop;
    if (!(flags & TRACK_OWN_ATTACK)) {
        ch->voice.adsr1 = z->attack << 8;
    } else {
        ch->voice.adsr1 &= 0x7F00;
    }
    ch->voice.adsr1 |= s->adsr1 & 0x80FF;
    if (!(flags & TRACK_OWN_SUSTAIN)) {
        ch->voice.adsr2 &= 0x201F;
        ch->voice.adsr2 |= z->sustain << 6;
    } else {
        ch->voice.adsr2 &= 0x3FDF;
    }
    switch (z->sustainMode) {
    case 3:
        ch->voice.adsr2 |= 0x4000;
        break;
    case 5:
        ch->voice.adsr2 |= 0x8000;
        break;
    case 7:
        ch->voice.adsr2 |= 0xC000;
        break;
    }
    if (!(flags & TRACK_OWN_RELEASE)) {
        ch->voice.adsr2 &= 0xFFE0;
        ch->voice.adsr2 |= z->release;
    }
    ch->voice.adsr2 |= s->adsr2 & 0x20;
    ch->voice.scale = z->volume;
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
        f = D_8006B5D8[i] << 8;
    } else if (t->tune < 0) {
        f = (D_8006B5D8[i] * (u16)t->tune) >> 8;
    } else {
        f = (D_8006B5D8[i] * t->tune) >> 7;
        f += D_8006B5D8[i] << 8;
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
s32 trackPlayDrum(SoundTrack *v, u32 m, s32 n) {
    Drum *p = (Drum *)D_8008BE50->drums;
    Instrument *t;
    u32 f;
    s32 r;

    D_8008BE50->noteOn |= m;
    p += n;
    if (D_8008BE50->notes & m) {
        D_8008BE50->noteOff |= m;
    }
    t = &D_8008ADD0[v->instrument = p->instrument];
    f = v->flags;
    v->voice.start = t->start;
    v->voice.loop = t->loop;
    if (!(f & TRACK_OWN_ATTACK)) {
        v->voice.adsr1 = p->attack << 8;
    } else {
        v->voice.adsr1 &= 0x7F00;
    }
    v->voice.adsr1 |= t->adsr1 & 0x80FF;
    if (!(f & TRACK_OWN_SUSTAIN)) {
        v->voice.adsr2 &= 0x201F;
        v->voice.adsr2 |= p->sustain << 6;
    } else {
        v->voice.adsr2 &= 0x3FDF;
    }
    switch (p->sustainMode) {
    case 3:
        v->voice.adsr2 |= 0x4000;
        break;
    case 5:
        v->voice.adsr2 |= 0x8000;
        break;
    case 7:
        v->voice.adsr2 |= 0xC000;
        break;
    }
    if (!(f & TRACK_OWN_RELEASE)) {
        v->voice.adsr2 &= 0xFFE0;
        v->voice.adsr2 |= p->release;
    }
    v->voice.adsr2 |= t->adsr2 & 0x20;
    r = instrumentPitch(t, p->key, v->fineTune, &v->detune);
    v->voice.scale = p->volume;
    v->pan = ((p->pan & 0x7F) + 0x40) << 8;
    if (p->pan & 0x80) {
        D_8008BE50->reverb |= m;
    } else {
        D_8008BE50->reverb &= ~m;
    }
    D_8008E398.changed |= 0x100;
    return r;
}

/* The next note: do all commands up to it. Below 0x84 it is a key and a length (key * 11 + length), 0x84 to 0x8E: the
 * note goes on, from 0x8F: a rest, from 0xA0: commands; 0xF0 to 0xFD: the length follows. */
void trackNextNote(SoundTrack *ch, u32 mask) {
    u32 op, f;
    u32 tmp;
    u32 r;

    do {
        op = *ch->next++;
        if (op >= 0xA0) {
            if (op == 0xFE) {
                r = *ch->next++;
                D_8006CD9C[r](ch, mask);
            } else if (op - 0xF0 < 0xE) {
                op = (op - 0xF0) * 11;
                ch->length = *ch->next++;
            } else {
                if (op == 0xFF) {
                    op = 0xA0;
                } else if (op == 0xCA && (ch->flags & TRACK_STOPPING)) {
                    op = 0xA0;
                    D_8008BEB0.noteOff |= mask;
                }
                D_8006CC1C[op - 0xA0](ch, mask);
            }
        }
        ch->place++;
    } while (op > 0xA0);
    if (op == 0xA0) {
        if (ch->isSound == 0) {
            D_8008BE50->noteOff |= mask;
        }
        return;
    }
    r = trackLookAhead(ch) & 0xFF;
    if (ch->fixedLength != 0) {
        ch->length = ch->gate = ch->fixedLength;
    }
    if (ch->length != 0) {
        if (r >= 0x8F || (r < 0x84 && !(ch->legato & 5))) {
            ch->gate -= 2;
        }
    } else {
        u16 v;

        v = ch->length = D_8006B5BC[op % 11];
        if (!((r - 0x84) < 0xB) && !(ch->legato & 5)) {
            v -= 2;
        }
        ch->gate = v;
    }
    if (ch->isSound == 0 && (ch->flags & TRACK_FULL)) {
        ch->gate = ch->length;
    }
    ch->oldLength = ch->length;
    ch->voice.changed |= 0x4000;
    if (op >= 0x8F) {
        if (ch->isSound == 0) {
            D_8008BE50->notes &= ~mask;
            if (ch->voice.hw < NVOICES) {
                D_8008BE50->noteOff |= mask;
            }
        }
        ch->glide = 0;
        ch->vibrato = 0;
        ch->tremolo = 0;
        ch->legato &= 0xFFFD;
        return;
    }
    if (op < 0x84) {
        op = op / 11;
        op += ch->octave * 12;
        if (ch->flags & TRACK_DRUMS) {
            r = trackPlayDrum(ch, mask, op);
        } else {
            if (!(ch->legato & 2)) {
                if (ch->isSound == 0) {
                    if (ch->flags & TRACK_ZONES) {
                        trackFindZone(ch, op);
                    }
                    D_8008BE50->noteOn |= mask;
                    if ((D_8008BE50->notes & mask) && ch->voice.hw < NVOICES) {
                        D_8008BE50->noteOff |= mask;
                    }
                    if (ch->noteVolumeTime != 0) {
                        ch->volumeTime = ch->noteVolumeTime;
                        ch->volume.w = ch->noteVolume;
                        ch->volumeStep = ch->noteVolumeStep;
                    }
                } else {
                    D_8008BEB0.noteOn |= mask;
                }
                ch->slideTime = 0;
            }
            if (ch->glide != 0 && ch->lastKey != 0) {
                ch->slideLength = ch->glide;
                ch->slideBy = ch->transpose + op - ch->lastKey - ch->lastTranspose;
                ch->key = ch->lastKey - (ch->transpose - ch->lastTranspose);
                op = ch->lastKey + ch->lastTranspose;
            } else {
                ch->key = op;
                op += ch->transpose;
            }
            r = instrumentPitch(&D_8008ADD0[ch->instrument], op, ch->fineTune, &ch->detune);
            if (ch->random != 0) {
                tmp = (r * ch->random) >> 8;
                tmp *= D_8006B608[D_8008E38C];
                if (D_8006B608[D_8008E38C] & 0x80) {
                    tmp >>= 9;
                    r -= tmp;
                } else {
                    tmp >>= 7;
                    r += tmp;
                }
            }
        }
        ch->pitch = r;
        if (ch->isSound == 0) {
            D_8008BE50->notes |= mask;
        } else {
            D_8008BEB0.notes |= mask;
        }
        ch->voice.changed |= 0x13;
        op = ch->flags;
        if (op & TRACK_VIBRATO) {
            u32 v = (ch->vibratoDepth & 0x7F00) >> 8;

            if (!(ch->vibratoDepth & 0x8000)) {
                v = (v * ((r * 15) >> 8)) >> 7;
            } else {
                v = (v * r) >> 7;
            }
            ch->vibratoSize = v;
            if (!(ch->legato & 2)) {
                ch->vibratoWave = D_8006C10C[ch->vibratoShape];
                ch->vibratoWait = ch->vibratoDelay;
                ch->vibratoNext = 1;
            }
        }
        if ((op & TRACK_TREMOLO) && !(ch->legato & 2)) {
            ch->tremoloWave = D_8006C10C[ch->tremoloShape];
            ch->tremoloWait = ch->tremoloDelay;
            ch->tremoloNext = 1;
        }
        ch->vibrato = 0;
        ch->tremolo = 0;
        ch->slide.w = 0;
    }
    ch->legato = (ch->legato & 0xFFFD) | ((ch->legato & 1) << 1);
    if (ch->slideBy != 0) {
        ch->key += ch->slideBy;
        r = instrumentPitch(&D_8008ADD0[ch->instrument], ch->key + ch->transpose, ch->fineTune, &tmp) << 16;
        ch->slideTime = ch->slideLength;
        ch->slideStep = (s32)(r - ((ch->pitch << 16) + ch->slide.w)) / ch->slideTime;
        ch->slideBy = 0;
    }
    ch->lastKey = ch->key;
    ch->lastTranspose = ch->transpose;
}

/* Step for a value that gets to `to` in so many frames. It is a fraction with `shift` bits. */
s32 fadeCalcStep(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mask = (1 << arg3) - 1;
    s32 v = *arg0 & ~mask;
    arg1 <<= arg3;
    arg3 = arg1 - v;
    arg3 /= arg2;
    *arg0 = v;
    if (arg1 < v) {
        *arg0 = v | mask;
        arg3--;
    } else {
        arg3++;
    }
    return arg3;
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
    e = &D_8008ADD0[instrument];
    trackUseInstrument(track, e, e->start);
}

/* A sound is over. */
void soundTrackEnd(SoundTrack *track, u32 bit) {
    u32 m = ~bit;
    D_8008BEB0.playing &= m;
    D_8008BEB0.paused &= m;
    D_8008BEB0.noise &= m;
    D_8008BEB0.reverb &= m;
    D_8008BEB0.pitchMod &= m;
    D_8008BEB0.noteOn &= m;
    D_8008BEB0.notes &= m;
    track->voices = 0;
    track->tag = 0;
}

/* A0: the end of the track */
void seqEnd(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        bit = ~bit;
        if ((D_8008BE50->tracks &= bit) == 0) {
            D_8008BE18 = 0;
            D_8008BE50->number = 0;
            D_8008BE50->flags = 0;
        }
        {
            Song *b = D_8008BE50;
            b->notes &= bit;
            b->important &= bit;
            b->fixed &= bit;
            b->noise &= bit;
            b->reverb &= bit;
            b->pitchMod &= bit;
        }
    } else {
        soundTrackEnd(track, bit);
    }
    track->flags = 0;
    D_8008E398.changed |= 0x110;
}

/* FE 00: tempo */
void seqTempo(SoundTrack *track) {
    Song *ch = D_8008BE50;
    ch->tempo = track->next[0] << 16;
    ch->tempo |= track->next[1] << 24;
    track->next += 2;
    ch->tempoTime = 0;
}

/* FE 01: change the tempo: frames, to */
void seqTempoFade(SoundTrack *track) {
    Song *b = D_8008BE50;
    u8 *p;
    s32 v;
    s32 t;
    s32 old;
    b->tempoTime = v = *track->next++;
    if (v == 0) {
        b->tempoTime = 0x100;
    }
    p = track->next;
    t = (p[0] << 16) | (p[1] << 24);
    track->next = p + 2;
    old = D_8008BE50->tempo & 0xFFFF0000;
    D_8008BE50->tempoStep = (t - old) / D_8008BE50->tempoTime;
    D_8008BE50->tempo = old;
}

/* FE 02: depth of the reverb */
void seqReverbDepth(SoundTrack *track) {
    Song *cur = D_8008BE50;
    u8 *p = track->next;
    s32 hi = (s8)p[1];
    s32 lo = p[0];
    track->next = p + 2;
    cur->reverbDepthTime = 0;
    hi <<= 20;
    lo <<= 12;
    hi |= lo;
    D_8008E398.changed |= 0x80;
    cur->reverbDepth = hi;
}

/* FE 03: change the depth of the reverb: frames, to */
void seqReverbDepthFade(SoundTrack *track) {
    Song *b = D_8008BE50;
    u8 *p;
    s32 t;
    s32 old;
    b->reverbDepthTime = *track->next++;
    if (b->reverbDepthTime == 0) {
        b->reverbDepthTime = 0x100;
    }
    p = track->next;
    t = ((s8)p[1] << 20) | (p[0] << 12);
    track->next = p + 2;
    old = D_8008BE50->reverbDepth & ~0xFFF;
    D_8008BE50->reverbDepthStep = (t - old) / D_8008BE50->reverbDepthTime;
    D_8008BE50->reverbDepth = old;
}

/* FE 06: go to: offset */
void seqGoto(SoundTrack *track) {
    u8 *p = track->next;
    track->next = p + (s16)(p[0] | (p[1] << 8));
}

/* FE 07: go to, if the number is not above Song.value: number, offset */
void seqGotoIfValue(SoundTrack *track) {
    Song *cur = D_8008BE50;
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
    Instrument *e = &D_8008ADD0[v];
    trackUseInstrument(track, e, e->start);
    track->instrument = v;
    track->voice.scale = 0;
    track->flags &= ~TRACK_INSTRUMENT;
}

/* FE 0A: instrument, but it starts with the silence at 0x1010 */
void seqInstrumentSilent(SoundTrack *track) {
    s32 v = *track->next++;
    trackUseInstrument(track, &D_8008ADD0[v], 0x1010);
    track->instrument = v;
    track->voice.scale = 0;
    track->flags &= ~TRACK_INSTRUMENT;
}

/* FE 14: instrument with zones */
void seqInstrumentZones(SoundTrack *ch) {
    u8 idx = *ch->next++;
    u16 *tbl = (u16 *)D_8008BE50->zones;
    if (tbl != NULL) {
        if (tbl[idx] > 0x8000) {
            ch->flags &= ~TRACK_ZONES;
            ch->voice.scale = 0;
            return;
        }
        ch->zones = (u8 *)tbl + tbl[idx] + 0x20;
        ch->key = 0xFF;
        ch->flags = (ch->flags & ~TRACK_INSTRUMENT) | 0x1000;
    }
}

/* B3: the envelope of the instrument again */
void seqEnvelopeReset(SoundTrack *track) {
    Instrument *t = &D_8008ADD0[track->instrument];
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
void seqFineTune(SoundTrack *ch) {
    u32 t;
    s32 v;
    ch->fineTune = (s8)*ch->next++;
    t = ch->pitch * (u8)ch->fineTune;
    if (ch->fineTune < 0) {
        v = (t >> 8) - ch->pitch;
    } else {
        v = t >> 7;
    }
    ch->detune = v;
    ch->voice.changed |= VOICE_PITCH;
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
void seqVibrato(SoundTrack *p) {
    u32 c;
    u32 r, n;
    s32 k;

    p->flags |= TRACK_VIBRATO;
    if (p->isSound != 0) {
        p->vibratoDelay = 0;
        c = *p->next++;
        if (c != 0) {
            p->vibratoDepth = c << 8;
        }
    } else {
        p->vibratoDelay = *p->next++;
    }
    p->vibratoRate = *p->next++ << 10;
    if (p->vibratoRate == 0) {
        p->vibratoRate = 0x40000;
    }
    p->vibratoShape = *p->next++;
    k = *(u16 *)&p->pitch;
    n = ((u32)(p->vibratoDepth & 0x7F00) >> 8);
    if (!(p->vibratoDepth & 0x8000)) {
        r = n * ((k * 15) >> 8);
    } else {
        r = n * k;
    }
    p->vibratoSize = r >> 7;
    p->vibratoWave = D_8006C10C[p->vibratoShape];
    p->vibratoWait = p->vibratoDelay;
    p->vibratoNext = 1;
    p->vibratoRateTime = 0;
}

/* B5: depth of the vibrato */
void seqVibratoDepth(SoundTrack *p) {
    u16 c;
    s32 k;
    u16 v;
    u32 r, n;

p->vibratoDepth = *p->next++ << 8;
k = p->pitch;
v = p->vibratoDepth;
n = (u32)(v & 0x7F00) >> 8;
    if (!(v & 0x8000)) {
        r = n * ((k * 15) >> 8);
    } else {
        r = n * k;
    }
    p->vibratoSize = r >> 7;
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
void seqTremolo(SoundTrack *p) {
    u32 c;

    p->flags |= TRACK_TREMOLO;
    c = *p->next++;
    if (p->isSound != 0) {
        p->tremoloDelay = 0;
        if (c != 0) {
            p->tremoloDepth = (c & 0x7F) << 8;
        }
    } else {
        p->tremoloDelay = c;
    }
    p->tremoloRate = *p->next++ << 10;
    if (p->tremoloRate == 0) {
        p->tremoloRate = 0x40000;
    }
    p->tremoloShape = *p->next++;
    p->tremoloWave = D_8006C10C[p->tremoloShape];
    p->tremoloWait = p->tremoloDelay;
    p->tremoloNext = 1;
    p->tremoloRateTime = 0;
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
    t = D_8006C10C[track->panShape];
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
        D_8008BE50->noise |= bit;
    } else {
        D_8008BEB0.noise |= bit;
    }
    D_8008E398.changed |= 0x110;
}

/* C5: ... off */
void seqNoiseOff(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        D_8008BE50->noise &= ~bit;
    } else {
        D_8008BEB0.noise &= ~bit;
    }
    D_8008E398.changed |= 0x110;
    track->noiseTime = 0;
}

/* C6: the voice before changes the pitch (by the SPU), ... */
void seqPitchModOn(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        D_8008BE50->pitchMod |= bit;
    } else if (track->flags & TRACK_SECOND) {
        D_8008BEB0.pitchMod |= bit;
    }
    D_8008E398.changed |= 0x100;
}

/* C7: ... off */
void seqPitchModOff(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        D_8008BE50->pitchMod &= ~bit;
    } else {
        D_8008BEB0.pitchMod &= ~bit;
    }
    D_8008E398.changed |= 0x100;
    track->pitchModTime = 0;
}

/* C2: reverb, ... */
void seqReverbOn(SoundTrack *ch, s32 bit) {
    if ((u16)ch->isSound == 0) {
        D_8008BE50->reverb |= bit;
    } else {
        D_8008BEB0.reverb |= bit;
    }
    D_8008E398.changed |= 0x100;
}

/* C3: ... off */
void seqReverbOff(SoundTrack *track, u32 bit) {
    if (track->isSound == 0) {
        D_8008BE50->reverb &= ~bit;
    } else {
        D_8008BEB0.reverb &= ~bit;
    }
    D_8008E398.changed |= 0x100;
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
            Song *b = D_8008BE50;
            b->noiseClock = (b->noiseClock + (v & 0x3F)) & 0x3F;
        } else {
            D_8008BE50->noiseClock = v;
        }
    } else if (v & 0xC0) {
        D_8008BEB0.noiseClock = (D_8008BEB0.noiseClock + (v & 0x3F)) & 0x3F;
    } else {
        D_8008BEB0.noiseClock = v;
    }
    D_8008E398.changed |= 0x10;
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
    D_8008BE50->firstVoice = *track->next++;
}

/* FE 11: ... for all */
void seqVoicesReserveOff(void) {
    D_8008BE50->firstVoice = 0;
}

/* C8: a loop begins */
void seqLoopBegin(SoundTrack *track) {
    track->loop = (track->loop + 1) & 3;
    track->loops[track->loop] = track->next;
    track->loopCount[track->loop] = 0;
    track->loopPlace[track->loop] = track->place;
}

/* C9: end of the loop: how many times */
void seqLoopEnd(SoundTrack *ch) {
    u32 n = *ch->next++;
    if (n == 0) {
        n = 0x100;
    }
    if ((u16)++ch->loopCount[ch->loop] != n) {
        ch->next = ch->loops[ch->loop];
        ch->place = ch->loopPlace[ch->loop];
    } else {
        ch->loop = (ch->loop - 1) & 3;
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
    if (D_8008BE50->drums != 0) {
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
    Song *ch = D_8008BE50;
    ch->ticks = *track->next++;
    ch->beats = *track->next++;
    ch->tick = 0;
    ch->beat = 0;
}

/* FE 16: number of the bar */
void seqBar(SoundTrack *track) {
    Song *ch = D_8008BE50;
    ch->bar = *track->next++;
    ch->bar |= *track->next++ << 8;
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
    D_8008BE30[0] = *track->next++;
    D_8008BE30[1] = D_80089E3C;
    D_8008BE30[2] = track->pan >> 8;
    D_8008BE30[3] = track->level >> 8;
    cmdPlay(D_8008BE30);
    D_80089E3C ^= 3;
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
    D_8008BE50->important |= bit;
}

/* FE 1E: ... not any more */
void seqImportantOff(s32 track, s32 bit) {
    D_8008BE50->important &= ~bit;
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
    D_8008BE50->cut |= bit;
}

/* E3, E7-FE, FE 0C-0D, FE 17-18, FE 1F, FF: without a function: they end the track */
void seqUnused(SoundTrack *track, u32 bit) {
    seqEnd(track, bit);
}

/* Stop the stream. */
void streamEnd(void) {
    s32 m;
    if (D_8008E3A8.hwVoices != 0) {
        SpuSetIRQ(0);
        SpuSetIRQCallback(0);
        spuKeyOff(D_8008E3A8.hwVoices);
        voiceSetLoop(D_8008E3A8.hwVoice, SILENCE_LOOP);
        voiceSetLoop(D_8008E3A8.hwVoice + 1, SILENCE_LOOP);
        m = D_8008E3A8.hwVoices;
        D_8008E3A8.hwVoices = 0;
        D_8008BEB0.reverb &= ~m;
        D_8008E398.changed |= 0x100;
    }
}

/* Two voices next to each other for the stream; -1: none. */
s32 streamFindVoices(void) {
    s32 i;
    u32 mask;
    u32 bits;
    do {
        mask = 0xC00000;
        bits = D_8008BEB0.playing | D_8008BEB0.paused;
        for (i = 11; i != 0; i--, mask >>= 1) {
            if (!(bits & mask)) {
                break;
            }
        }
        if (i != 0) {
            return i + 11;
        }
        soundsEnd(0, STOP_OLDEST);
    } while (bits != (D_8008BEB0.playing | D_8008BEB0.paused));
    return -1;
}

/* A voice of the stream. mode: 1: left, 2: right, 3: middle, 0: pan. */
void streamVoiceSet(s32 voice, s32 mode, s32 a2, s32 a3) {
    s16 l;
    s16 r;
    s16 h;
    if (D_8008E398.mode & 2) {
        l = r = (D_8008E3A8.volume * D_8006B708[0x80]) >> 16;
    } else if (mode == 1) {
        l = D_8008E3A8.volume >> 1;
        r = 0;
    } else if (mode == 2) {
        l = 0;
        r = D_8008E3A8.volume >> 1;
    } else if (mode == 3) {
        h = D_8008E3A8.volume >> 1;
        l = r = (h >> 1) + (h >> 2);
    } else {
        u32 p = D_8008E3A8.pan;
        l = (D_8008E3A8.volume * D_8006B708[p]) >> 16;
        p ^= 0xFF;
        r = (D_8008E3A8.volume * D_8006B708[p]) >> 16;
    }
    voiceSetVolume(voice, l, r, 0);
    voiceSetPitch(voice, D_8008E3A8.pitch);
    voiceSetStart(voice, a2);
    voiceSetLoop(voice, a3);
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
void cmdStreamVolume(s32 *arg0) {
    s32 v = *arg0;
    D_8008E3A8.volumeTime = 0;
    D_8008E3A8.volume = v;
    if (D_8008E3A8.hwVoices != 0) {
        voiceSetVolume(D_8008E3A8.hwVoice, (s16)(v >> 1), 0, 0);
        voiceSetVolume(D_8008E3A8.hwVoice + 1, 0, (s16)(D_8008E3A8.volume >> 1), 0);
    }
}

/* SND_STREAM_FADE */
void cmdStreamFade(s32 *arg0) {
    s16 d;
    if (arg0[0] == 0) {
        d = 1;
    } else {
        d = arg0[0];
    }
    D_8008E3A8.volumeStep = (s16)((s16)(arg0[1] - D_8008E3A8.volume) / d);
    D_8008E3A8.volumeTime = d;
}

/* The next part of the buffer: it is a ring. */
u32 streamNextPart(u32 *arg0) {
    D_8008E3A8.played++;
    (*arg0)++;
    if (D_8008E3A8.nparts - 1 < *arg0) {
        *arg0 = 0;
    }
    return *arg0;
}

/* Start the stream. It plays from two buffers in the memory of the SPU at 0xF100 and 0x10100, each with a half for the left and
 * the right side. When the SPU gets to one of them (IRQ), the other one is filled. */
void streamBegin(void) {
    s32 v;
    StreamPart *h;
    s32 vol;
    u32 m;
    v = streamFindVoices();
    if (v != -1) {
        SpuSetIRQ(0);
        SpuSetIRQCallback(0);
        h = (StreamPart *)(D_8008E3A8.buffer + 0x80);
        if (h->fadeIn != 0 && D_8008E3A8.volumeTime == 0) {
            vol = D_8008E3A8.volume;
            D_8008E3A8.volume = 0;
            streamFade(h->fadeIn, vol >> 8);
        }
        D_8008E3A8.read = D_8008E3A8.buffer;
        D_8008E3A8.total = h->total;
        D_8008E3A8.done = h->done;
        D_8008E3A8.hwVoice = v;
        D_8008E3A8.hwVoices = (1 << v) | (1 << (v + 1));
        D_8008E3A8.readPart = 0;
        voiceSetLoop(v, SILENCE_LOOP);
        voiceSetLoop(v + 1, SILENCE_LOOP);
        spuKeyOff(D_8008E3A8.hwVoices);
        D_8008E3A8.flags = h->flags;
        D_8008E3A8.pitch = h->pitch;
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(0xF100);
        D_8008BE20 = 1;
        SpuSetTransferCallback(streamFirstLoaded);
        SpuWrite(D_8008E3A8.read + 0xD0, 0x2000);
        streamNextPart((u32 *)&D_8008E3A8.readPart);
        streamNextPart((u32 *)&D_8008E3A8.readPart);
        D_8008BEB0.reverb &= ~D_8008E3A8.hwVoices;
        D_8008BEB0.pitchMod &= ~D_8008E3A8.hwVoices;
        D_8008BEB0.noise &= ~D_8008E3A8.hwVoices;
        D_8008E398.changed |= 0x100;
    }
}

/* Start the voices and wait for the second buffer. */
void streamVoicesStart(s32 arg0, s32 addr, void (*cb)()) {
    if (D_8008E3A8.hwVoices != 0) {
        SpuSetTransferCallback(0);
        D_8008BE20 = 0;
        if (D_8008E3A8.total > 0xE60) {
            D_8008E3A8.read += arg0;
            SpuSetIRQCallback(cb);
        } else {
            SpuSetIRQCallback(streamEnd);
            addr = SILENCE_LOOP;
        }
        SpuSetIRQAddr(addr + 8);
        spuKeyOn(D_8008E3A8.hwVoices);
        SpuSetIRQ(1);
    }
}

/* The first two parts are in the SPU. */
void streamFirstLoaded(void) {
    streamVoiceSet(D_8008E3A8.hwVoice, 1, 0xF100, 0x10100);
    streamVoiceSet(D_8008E3A8.hwVoice + 1, 2, 0xF900, 0x10900);
    streamVoicesStart(0x2000, 0x10100, streamFillFirst);
}

/* Fill one of the two buffers, the voices go on there. The last part: they go on in the silence. */
s32 streamFill(s32 addr, s32 addr2, s32 size, void (*cb)()) {
    StreamPart *h;
    if (D_8008E3A8.hwVoices != 0) {
        h = (StreamPart *)(D_8008E3A8.read + 0x80);
        if (h->magic == 0x4F414B41 /* "AKAO" */) {
            SpuSetIRQ(0);
            SpuSetTransferStartAddr(addr);
            soundTransferBegin();
            streamNextPart((u32 *)&D_8008E3A8.readPart);
            SpuWrite(D_8008E3A8.read + 0xD0, size - 0xD0);
            D_8008E3A8.frame = h->frame;
            D_8008E3A8.done = h->done;
            if ((u32)h->total > (u32)h->done) {
                SpuSetIRQCallback(cb);
                D_8008E3A8.read += size;
                if (D_8008E3A8.readPart == 0) {
                    D_8008E3A8.read = D_8008E3A8.buffer;
                }
            } else {
                SpuSetIRQCallback(streamEnd);
                addr2 = SILENCE_LOOP;
                addr = addr2;
            }
            voiceSetLoop(D_8008E3A8.hwVoice, addr);
            voiceSetLoop(D_8008E3A8.hwVoice + 1, addr2);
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
void cmdStreamStart(s32 *a0) {
    streamEnd();
    D_8008E3A8.readPart = -1;
    D_8008E3A8.frame = 0;
    D_8008E3A8.loaded = 0;
    D_8008E3A8.played = 0;
    D_8008E3A8.part = 0;
    D_8008E3A8.flags = 0x1000000;
    D_8008E3A8.nparts = (u32)D_8008BEE0[1] >> 12;
    D_8008E3A8.buffer = (u8 *)a0[0];
    D_8008E3A8.size = a0[1];
}
