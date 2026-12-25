#include "common.h"
#include "akao.h"

/* The sound driver: from the tracks to the voices of the SPU. */

#define SPU_VOICE(voice) ((u16 *)(0x1F801C00 + voice * 16))

extern u32 D_8008E3B4;                       /* D_8008E3A8.hwVoices */
extern s32 SpuGetVoiceEnvelope(s32 voice, s16 *out);
extern void SpuSetNoiseClock(s32 clock);
void voiceTakeAway(SoundTrack *ch, u32 voice);
void voicesOfSongs(u32 *out, u32 m1, u32 m0, u32 extra);

/* Start these voices, ... */
void spuKeyOn(u32 voices) {
    *(u16 *)0x1F801D88 = voices;
    *(u16 *)0x1F801D8A = voices >> 16;
}

/* ... let them end; ... */
void spuKeyOff(u32 voices) {
    *(u16 *)0x1F801D8C = voices;
    *(u16 *)0x1F801D8E = voices >> 16;
}

/* ... they have reverb, ... */
void spuSetReverbVoices(u32 voices) {
    *(u16 *)0x1F801D98 = voices;
    *(u16 *)0x1F801D9A = voices >> 16;
}

/* ... noise in place of the sample, ... */
void spuSetNoiseVoices(u32 voices) {
    *(u16 *)0x1F801D94 = voices;
    *(u16 *)0x1F801D96 = voices >> 16;
}

/* ... the voice before each changes its pitch. */
void spuSetPitchModVoices(u32 voices) {
    *(u16 *)0x1F801D90 = voices;
    *(u16 *)0x1F801D92 = voices >> 16;
}

/* Values of one voice: volume; scale >> 7, 0: none, ... */
void voiceSetVolume(s32 voice, u32 l, u32 r, u32 scale) {
    u16 *p;
    if (scale != 0) {
        l *= scale;
        l >>= 7;
        r *= scale;
        r >>= 7;
    }
    p = SPU_VOICE(voice);
    p[0] = l & 0x7FFF;
    p[1] = r & 0x7FFF;
}

/* ... pitch, ... */
void voiceSetPitch(s32 voice, u32 pitch) {
    ((u16 *)0x1F801C04)[voice * 8] = pitch;
}

/* ... where the sample starts, ... */
void voiceSetStart(s32 voice, u32 addr) {
    ((u16 *)0x1F801C06)[voice * 8] = addr >> 3;
}

/* ... and repeats, ... */
void voiceSetLoop(s32 voice, u32 addr) {
    ((u16 *)0x1F801C0E)[voice * 8] = addr >> 3;
}

/* ... the envelope: all of it, ... */
void voiceSetAdsr1(s32 voice, u16 adsr1) {
    u16 *p = (u16 *)0x1F801C08;
    p[voice * 8] = adsr1;
}

/* ... the second half of it (sustain rate and release), ... */
void voiceSetAdsr2(s32 voice, u16 adsr2) {
    ((u16 *)0x1F801C0A)[voice * 8] = adsr2;
}

/* ... attack (mode 5: exponential, 1: linear), ... */
void voiceSetAttack(s32 voice, s32 rate, u32 mode) {
    u16 *reg = &((u16 *)0x1F801C08)[voice * 8];
    *reg = (*reg & 0xFF) | (((mode >> 2) << 15) | (rate << 8));
}

/* ... decay, ... */
void voiceSetDecay(s32 voice, s32 rate) {
    u16 *reg = &((u16 *)0x1F801C08)[voice * 8];
    *reg = (*reg & 0xFF0F) | (rate << 4);
}

/* ... sustain level, ... */
void voiceSetSustainLevel(s32 voice, s32 level) {
    u16 *reg = &((u16 *)0x1F801C08)[voice * 8];
    *reg = (*reg & 0xFFF0) | level;
}

/* ... sustain rate (mode as above, 3 and 7: it gets quieter), ... */
void voiceSetSustainRate(s32 voice, s32 rate, u32 mode) {
    u16 *reg = &((u16 *)0x1F801C0A)[voice * 8];
    *reg = (*reg & 0x3F) | (((mode >> 1) << 14) | (rate << 6));
}

/* ... and release (mode 3: linear, 7: exponential). */
void voiceSetRelease(s32 voice, s32 rate, u32 mode) {
    u16 *reg = &((u16 *)0x1F801C0A)[voice * 8];
    *reg = (*reg & 0xFFC0) | (((mode >> 2) << 5) | rate);
}

/* Write all of it, ... */
void voiceWriteAll(s32 voice, Voice *v, s32 scale) {
    u16 *p;
    s32 l;
    s32 r;
    v->changed = 0;
    p = SPU_VOICE(voice);
    if (scale == 0) {
        l = v->left;
        r = v->right;
    } else {
        l = v->left * scale;
        r = v->right * scale;
        l >>= 7;
        r >>= 7;
    }
    *p = l & 0x7FFF;
    p++;
    *p = r & 0x7FFF;
    p++;
    *p = v->pitch;
    p++;
    *p = v->start >> 3;
    p++;
    *p = v->adsr1;
    p++;
    *p = v->adsr2;
    p += 2;
    *p = v->loop >> 3;
}

/* ... only what has changed. */
void voiceWriteChanged(s32 voice, Voice *a, u32 flags) {
    u32 m = a->changed;
    if (m == 0) {
        return;
    }
    a->changed = 0;
    if (m & 0x10) {
        m &= ~0x10;
        voiceSetPitch(voice, a->pitch);
        if (m == 0) {
            return;
        }
    }
    if (m & 3) {
        m &= ~3;
        voiceSetVolume(voice, a->left, a->right, a->scale);
        if (m == 0) {
            return;
        }
    }
    if (m & 0x80) {
        m &= ~0x80;
        voiceSetStart(voice, a->start);
        if (m == 0) {
            return;
        }
    }
    if (m & 0x10000) {
        m &= ~0x10000;
        voiceSetLoop(voice, a->loop);
        if (m == 0) {
            return;
        }
    }
    if (m & 0x6600) {
        m &= ~0x6600;
        voiceSetAdsr2(voice, a->adsr2);
        if (m == 0) {
            return;
        }
    }
    if (m & 0x9900) {
        voiceSetAdsr1(voice, a->adsr1);
    }
}

/* One frame: all values that change little by little. isSound: 0: a track of a song. */
void trackUpdateFades(SoundTrack *ch, u32 bit, s32 isSound) {
    s32 v;
    s16 *p;
    u16 t;
    u32 k;
    if (ch->volumeTime != 0) {
        ch->volumeTime--;
        v = ch->volume.w + ch->volumeStep;
        if ((v & 0xFFE00000) != (ch->volume.w & 0xFFE00000)) {
            ch->voice.changed |= VOICE_VOLUME;
        }
        ch->volume.w = v;
    }
    if (isSound == 0 && ch->levelTime != 0) {
        ch->levelTime--;
        v = ch->level + ch->levelStep;
        if ((v & 0x7F00) != (ch->level & 0x7F00)) {
            ch->voice.changed |= VOICE_VOLUME;
        }
        ch->level = v;
    }
    if (ch->panTime != 0) {
        ch->panTime--;
        v = ch->pan + ch->panStep;
        if ((v & 0xFF00) != (ch->pan & 0xFF00)) {
            ch->voice.changed |= VOICE_VOLUME;
        }
        ch->pan = v;
    }
    if (ch->vibratoWait != 0) {
        ch->vibratoWait--;
    }
    if (ch->tremoloWait != 0) {
        ch->tremoloWait--;
    }
    if (ch->vibratoRateTime != 0) {
        ch->vibratoRateTime--;
        ch->vibratoRate += ch->vibratoRateStep;
    }
    if (ch->tremoloRateTime != 0) {
        ch->tremoloRateTime--;
        ch->tremoloRate += ch->tremoloRateStep;
    }
    if (ch->panRateTime != 0) {
        ch->panRateTime--;
        ch->panRate += ch->panRateStep;
    }
    if (ch->noiseTime != 0) {
        if (--ch->noiseTime == 0) {
            if (isSound == 0) {
                D_8008BE50->noise ^= bit;
            } else {
                D_8008BEB0.noise ^= bit;
            }
            D_8008E398.changed |= 0x110;
        }
    }
    if (ch->pitchModTime != 0) {
        if (--ch->pitchModTime == 0) {
            if (isSound == 0) {
                D_8008BE50->pitchMod ^= bit;
            } else {
                D_8008BEB0.pitchMod ^= bit;
            }
            D_8008E398.changed |= 0x100;
        }
    }
    if (ch->vibratoDepthTime != 0) {
        ch->vibratoDepthTime--;
        t = ch->vibratoDepth + ch->vibratoDepthStep;
        ch->vibratoDepth = t;
        k = (t & 0x7F00) >> 8;
        if (t & 0x8000) {
            t = (k * ch->pitch) >> 7;
        } else {
            t = (k * ((ch->pitch * 15) >> 8)) >> 7;
        }
        ch->vibratoSize = t;
        if (ch->vibratoWait == 0 && ch->vibratoNext != 1) {
            p = ch->vibratoWave;
            if (p[0] == 0 && p[1] == 0) {
                p += p[2];
            }
            v = (ch->vibratoSize * *p) >> 16;
            if (v != ch->vibrato) {
                ch->vibrato = v;
                ch->voice.changed |= VOICE_PITCH;
                if (v >= 0) {
                    ch->vibrato = v << 1;
                }
            }
        }
    }
    if (ch->tremoloDepthTime != 0) {
        ch->tremoloDepthTime--;
        ch->tremoloDepth += ch->tremoloDepthStep;
        if (ch->tremoloWait == 0 && ch->tremoloNext != 1) {
            p = ch->tremoloWave;
            if (p[0] == 0 && p[1] == 0) {
                p += p[2];
            }
            v = (s16)((((ch->volume.h.hi * (ch->level >> 8)) >> 7) * (ch->tremoloDepth >> 8)) >> 7);
            v = (v * *p) >> 15;
            if (v != ch->tremolo) {
                ch->tremolo = v;
                ch->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (ch->panDepthTime != 0) {
        ch->panDepthTime--;
        ch->panDepth += ch->panDepthStep;
        if (ch->panNext != 1) {
            p = ch->panWave;
            if (p[0] == 0 && p[1] == 0) {
                p += p[2];
            }
            v = ((ch->panDepth >> 8) * *p) >> 15;
            if (v != ch->panWobble) {
                ch->panWobble = v;
                ch->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (ch->slideTime != 0) {
        ch->slideTime--;
        v = ch->slide.w + ch->slideStep;
        if ((v & 0xFFFF0000) != (ch->slide.w & 0xFFFF0000)) {
            ch->voice.changed |= VOICE_PITCH;
        }
        ch->slide.w = v;
    }
}

extern u32 D_8008E390;                       /* halftones for all songs << 16, see songTranspose */
extern s16 D_8006B808;                       /* D_8006B708[0x80], for mono: 0.71 */

/* The next values of the waves, then volume and pitch of the voice: for a track of a song, ... */
void trackUpdateVoice(SoundTrack *ch, u32 bit) {
    u32 f;
    s32 vol;
    s32 v;
    s32 d;
    s16 *p;
    vol = (ch->volume.h.hi * (ch->level >> 8)) >> 7;
    f = ch->flags;
    if (f & TRACK_VIBRATO) {
        if (ch->vibratoWait == 0) {
            if (--ch->vibratoNext == 0) {
                ch->vibratoNext = ch->vibratoRate >> 10;
                p = ch->vibratoWave;
                if (p[0] == 0 && p[1] == 0) {
                    ch->vibratoWave = p + p[2];
                }
                d = *ch->vibratoWave++;
                v = (ch->vibratoSize * d) >> 16;
                if (v != ch->vibrato) {
                    ch->vibrato = v;
                    ch->voice.changed |= VOICE_PITCH;
                    if (v >= 0) {
                        ch->vibrato = v << 1;
                    }
                }
            }
        }
    }
    if (f & TRACK_TREMOLO) {
        if (ch->tremoloWait == 0) {
            if (--ch->tremoloNext == 0) {
                ch->tremoloNext = ch->tremoloRate >> 10;
                p = ch->tremoloWave;
                if (p[0] == 0 && p[1] == 0) {
                    ch->tremoloWave = p + p[2];
                }
                v = (s16)((vol * (ch->tremoloDepth >> 8)) >> 7);
                d = *ch->tremoloWave++;
                v = (v * d) >> 15;
                if (v != ch->tremolo) {
                    ch->tremolo = v;
                    ch->voice.changed |= VOICE_VOLUME;
                }
            }
        }
    }
    if (f & TRACK_PAN_WAVE) {
        if (--ch->panNext == 0) {
            ch->panNext = ch->panRate >> 10;
            p = ch->panWave;
            if (p[0] == 0 && p[1] == 0) {
                ch->panWave = p + p[2];
            }
            d = *ch->panWave++;
            v = ((ch->panDepth >> 8) * d) >> 15;
            if (v != ch->panWobble) {
                ch->panWobble = v;
                ch->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (f & TRACK_VOLUME_MOD) {
        vol = ((s16)((ch - 1)->voice.pitch << 1) * (ch->level >> 8)) >> 7;
        ch->voice.changed |= VOICE_VOLUME;
    }
    if (ch->voice.changed & VOICE_VOLUME) {
        vol += ch->tremolo;
        vol = (vol * (D_8008BE50->volume.h.hi & 0x7F)) >> 7;
        v = (ch->pan >> 8) + ch->panWobble;
        v = (v + D_8008BE50->pan.h.hi - 0x40) & 0xFF;
        if (D_8008E398.mode & 2) {
            ch->voice.left = ch->voice.right = (vol * D_8006B808) >> 15;
        } else {
            ch->voice.left = (vol * D_8006B708[v]) >> 15;
            ch->voice.right = (vol * D_8006B708[v ^ 0xFF]) >> 15;
        }
    }
    if (f & TRACK_PITCH_MOD) {
        d = (ch - 1)->voice.pitch + ch->vibrato + ch->slide.h.hi;
        v = D_8008E390 & 0xFF0000;
        if (v != 0) {
            v >>= 16;
            if (v < 0x80) {
                d += (d * v) >> 7;
            } else {
                d = (d * v) >> 8;
            }
        }
        ch->voice.pitch = (ch->detune + d) & 0x3FFF;
        ch->voice.changed |= VOICE_PITCH;
    } else if (ch->voice.changed & VOICE_PITCH) {
        d = ch->pitch + ch->vibrato + ch->slide.h.hi;
        v = D_8008E390 & 0xFF0000;
        if (v != 0) {
            v >>= 16;
            if (v < 0x80) {
                d += (d * v) >> 7;
            } else {
                d = (d * v) >> 8;
            }
        }
        ch->voice.pitch = (ch->detune + d) & 0x3FFF;
    }
}

/* ... for a sound. */
void soundUpdateVoice(SoundTrack *ch, u32 bit) {
    s32 f, vol, v, d;
    s16 *p;

    vol = (ch->volume.h.hi * (ch->level >> 8)) >> 7;
    f = ch->flags;
    if (f & TRACK_VIBRATO) {
        if (--ch->vibratoNext == 0) {
            ch->vibratoNext = ch->vibratoRate >> 10;
            p = ch->vibratoWave;
            if (p[0] == 0 && p[1] == 0) {
                ch->vibratoWave = p + p[2];
            }
            d = *ch->vibratoWave++;
            v = (ch->vibratoSize * d) >> 16;
            if (v != ch->vibrato) {
                ch->vibrato = v;
                ch->voice.changed |= VOICE_PITCH;
                if (v >= 0) {
                    ch->vibrato = v << 1;
                }
            }
        }
    }
    if (f & TRACK_TREMOLO) {
        if (--ch->tremoloNext == 0) {
            ch->tremoloNext = ch->tremoloRate >> 10;
            p = ch->tremoloWave;
            if (p[0] == 0 && p[1] == 0) {
                ch->tremoloWave = p + p[2];
            }
            v = (s16)((vol * (ch->tremoloDepth >> 8)) >> 7);
            d = *ch->tremoloWave++;
            v = (v * d) >> 15;
            if (v != ch->tremolo) {
                ch->tremolo = v;
                ch->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (f & TRACK_PAN_WAVE) {
        if (--ch->panNext == 0) {
            ch->panNext = ch->panRate >> 10;
            p = ch->panWave;
            if (p[0] == 0 && p[1] == 0) {
                ch->panWave = p + p[2];
            }
            d = *ch->panWave++;
            v = ((ch->panDepth >> 8) * d) >> 15;
            if (v != ch->panWobble) {
                ch->panWobble = v;
                ch->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (f & TRACK_VOLUME_MOD) {
        vol = ((s16)((ch - 1)->voice.pitch << 1) * (ch->level >> 8)) >> 7;
        ch->voice.changed |= VOICE_VOLUME;
    }
    if (ch->voice.changed & VOICE_VOLUME) {
        vol += ch->tremolo;
        if (ch->voices & 0x2000000) {
            v = 0x80;
        } else {
            vol = (vol * (s8)(ch->fade >> 8)) >> 7;
            v = (((ch->pan + ch->panMove) >> 8) + ch->panWobble + 0x80);
            v &= 0xFF;
        }
        if (D_8008E398.mode & 2) {
            ch->voice.left = ch->voice.right = (vol * D_8006B808) >> 15;
        } else {
            ch->voice.left = (vol * D_8006B708[v]) >> 15;
            ch->voice.right = (vol * D_8006B708[v ^ 0xFF]) >> 15;
        }
    }
    if (f & TRACK_PITCH_MOD) {
        d = (ch - 1)->voice.pitch + ch->vibrato + ch->slide.h.hi;
        v = ch->pitchChange & 0xFF00;
        if (!(ch->voices & 0x2000000) && v != 0) {
            v >>= 8;
            if (v < 0x80) {
                d += (d * v) >> 7;
            } else {
                d = (d * v) >> 8;
            }
        }
        ch->voice.pitch = (ch->detune + d) & 0x3FFF;
        ch->voice.changed |= VOICE_PITCH;
    } else if (ch->voice.changed & VOICE_PITCH) {
        d = ch->pitch + ch->vibrato + ch->slide.h.hi;
        v = ch->pitchChange & 0xFF00;
        if (!(ch->voices & 0x2000000) && v != 0) {
            v >>= 8;
            if (v < 0x80) {
                d += (d * v) >> 7;
            } else {
                d = (d * v) >> 8;
            }
        }
        ch->voice.pitch = (ch->detune + d) & 0x3FFF;
    }
}

/* All voices are in use: take the one that is the most quiet; 24: every one has just started.
 * important: from all of them, else only from firstVoice on. */
s32 voiceSteal(s32 important) {
    s32 i;
    s16 best;
    s32 idx;
    VoiceState *p;
    if (important != 0) {
        i = 0;
    } else {
        i = D_8008BE50->firstVoice;
    }
    best = 0x7FFF;
    idx = NVOICES;
    p = &D_8008AC00[i];
    do {
        if (p->envelope < best) {
            best = p->envelope;
            idx = i;
        }
        i++;
        p++;
    } while (i < NVOICES);
    if (best == 0x7FFF) {
        return NVOICES;
    }
    voiceTakeAway(D_80087980, idx);
    return idx;
}

/* A free voice, 24: there is none. */
s32 voiceFindFree(s32 important) {
    s32 i;
    VoiceState *e;
    if (important != 0) {
        i = 0;
    } else {
        i = D_8008BE50->firstVoice;
    }
    e = &D_8008AC00[i];
    while (e->envelope != 0) {
        i++;
        if (i >= NVOICES) {
            break;
        }
        e++;
    }
    return i;
}

/* Give voices to the notes that start and write what has changed. mask: these tracks, fixed: those that get the voice
 * with their own number; out: the voices that start. */
void voicesStartNotes(SoundTrack *ch, u32 mask, u32 fixed, u32 *out_) {
    u32 *out = out_;
    u32 bit = 1;
    s32 i = 0;
    u32 noteOn = mask & D_8008BE50->noteOn;
    s32 important;
    s32 v;
    do {
        if (mask & bit) {
            trackUpdateVoice(ch, bit);
            if (ch->voice.changed != 0) {
                if (D_8008BF04 & bit) {
                    ch->voice.right = 0;
                    ch->voice.left = 0;
                }
                if (noteOn & bit) {
                    if (fixed & bit) {
                        *out |= 1 << i;
                        ch->voice.hw = i;
                    } else {
                        important = (D_8008BE50->important & bit) != 0;
                        v = voiceFindFree(important);
                        if (v == NVOICES) {
                            D_8008BE50->flags |= 2;
                            v = voiceSteal(important);
                            if (v == NVOICES) {
                                ch->voice.hw = v;
                                D_8008BE50->flags |= 1;
                                goto start;
                            }
                        }
                        *out |= 1 << v;
                        ch->voice.hw = v;
                        D_8008AC00[v].envelope = 0x7FFF;
                    }
                start:
                    if (ch->voice.hw < NVOICES) {
                        voiceWriteAll(ch->voice.hw, &ch->voice, ch->voice.scale);
                        D_8008E408[ch->voice.hw] = D_8008BE50;
                        D_8008E398.changed |= 0x100;
                    }
                } else {
                    if (ch->voice.hw < NVOICES) {
                        voiceWriteChanged(ch->voice.hw, &ch->voice, ch->flags);
                    }
                }
            }
            mask &= ~bit;
        }
        bit <<= 1;
        ch++;
        i++;
    } while (mask != 0);
}

/* No track has this voice any more. */
void voiceTakeAway(SoundTrack *ch, u32 voice) {
    u32 i;
    for (i = 0; i < 32; i++, ch++) {
        if (voice == ch->voice.hw) {
            ch->voice.hw = NVOICES;
        }
    }
    if (D_8008ABF8 != 0) {
        ch = D_8008ABF4;
        for (i = 0; i < 32; i++, ch++) {
            if (voice == ch->voice.hw) {
                ch->voice.hw = NVOICES;
            }
        }
    }
}

/* Look how loud each voice is; those that are silent are free. used: not these. */
void voicesReadLevels(u32 used) {
    Song *s = D_8008BE50;
    Song *t;
    u32 mask = (s->tracks & s->fixed) | used;
    u32 i;
    VoiceState *e;
    t = D_8008ABF8;
    if (t != NULL) {
        mask |= t->tracks & t->fixed;
    }
    e = D_8008AC00;
    for (i = 0; i < NVOICES; i++, e++) {
        if (mask & (1 << i)) {
            e->envelope = 0x7FFF;
        } else {
            SpuGetVoiceEnvelope(i, &e->envelope);
            if (e->envelope == 0) {
                voiceTakeAway(D_80087980, i);
            }
        }
    }
}

/* The volume of the old song during a crossfade, only for the time of soundUpdateSpu; ... */
void songOldVolumeSet(Song *song, SoundTrack *tracks) {
    s32 v;
    D_8008BE58.saved = v = song->volume.w;
    v >>= 16;
    v *= D_8008BE58.volume >> 8;
    v /= 127;
    v <<= 8;
    song->volume.w = v;
}

/* ... then its own again. */
void songOldVolumeRestore(Song *song, SoundTrack *tracks) {
    song->volume.w = D_8008BE58.saved;
}

#define IMPORTANT(song) (*(volatile u32 *)&(song)->important)    /* FAKE: volatile, only to read it again */
/* Start these notes and take the tracks off the two lists. */
#define START_IMPORTANT(ch, which, fixed, tracks)       \
    do {                                                \
        if (which != 0) {                               \
            voicesStartNotes(ch, which, fixed, &r);        \
            tracks &= ~IMPORTANT(D_8008BE50);           \
            D_8008BE50->noteOn &= ~IMPORTANT(D_8008BE50); \
        }                                               \
    } while (0)

/* Once per tick, after the commands of all tracks: everything goes to the SPU. */
void soundUpdateSpu(void) {
    u32 r;
    u32 x, y, on, m, bit, t1, t2, t3;
    SoundTrack *p;

    m = D_8008BEB0.playing | D_8008BEB0.paused | D_8008E3B4;
    r = 0;
    if ((D_8008BE50->tracks & D_8008BE50->noteOn) || (D_8008ABF8 != 0 && (D_8008ABF8->tracks & D_8008ABF8->noteOn))) {
        voicesReadLevels(m);
    }
    if (D_8008ABF8 != 0) {
        if (D_8008E398.mode & 0x100) {
            songOldVolumeSet(D_8008ABF8, D_8008ABF4);
        }
        /* The important tracks of the old song, then of the new one, then the others of both. */
        D_8008BE50 = D_8008ABF8;
        x = D_8008BE50->tracks & D_8008BE50->notes & ~(D_8008BE50->fixed & m);
        y = x & D_8008BE50->fixed & ~m;
        t1 = x & IMPORTANT(D_8008BE50);
        START_IMPORTANT(D_8008ABF4, t1, y, x);
        D_8008BE50 = &D_8008ACC0;
        on = D_8008BE50->tracks & D_8008BE50->notes & ~(D_8008BE50->fixed & (y | m));
        m = on & D_8008BE50->fixed & ~(y | m);
        t2 = on & IMPORTANT(D_8008BE50);
        START_IMPORTANT(D_80087980, t2, m, on);
        do { /* FAKE: only steers register allocation */
            if (x != 0) {
                D_8008BE50 = D_8008ABF8;
                y &= ~m;
                voicesStartNotes(D_8008ABF4, x, y, &r);
                D_8008BE50->noteOn = 0;
                D_8008BE50 = &D_8008ACC0;
            }
        } while (0);
        if (on != 0) {
            voicesStartNotes(D_80087980, on, m, &r);
            D_8008BE50->noteOn = 0;
        }
        if (D_8008E398.mode & 0x100) {
            songOldVolumeRestore(D_8008ABF8, D_8008ABF4);
        }
    } else {
        on = D_8008BE50->tracks & D_8008BE50->notes & ~(D_8008BE50->fixed & m);
        m = on & D_8008BE50->fixed & ~m;
        t3 = on & IMPORTANT(D_8008BE50);
        START_IMPORTANT(D_80087980, t3, m, on);
        if (on != 0) {
            voicesStartNotes(D_80087980, on, m, &r);
            D_8008BE50->noteOn = 0;
        }
    }
    on = D_8008BEB0.playing & D_8008BEB0.notes;
    if (on != 0) {
        r |= D_8008BEB0.noteOn;
        bit = 0x1000;
        p = D_80089E40;
        do {
            if (on & bit) {
                soundUpdateVoice(p, bit);
                do { /* FAKE: only steers register allocation */
                    if (p->voice.changed != 0) {
                        voiceWriteChanged(p->voice.hw, &p->voice, p->flags);
                    }
                } while (0);
                on &= ~bit;
            }
            bit <<= 1;
            p++;
        } while (on != 0);
        D_8008BEB0.noteOn = 0;
    }
    on = D_8008E398.changed;
    if (on & 0x80) {
        SpuSetReverbModeDepth((D_8008BE50->reverbDepth << 4) >> 16, (D_8008BE50->reverbDepth << 4) >> 16);
        D_8008E398.changed &= ~0x80;
    }
    if (on & 0x10) {
        SpuSetNoiseClock(D_8008BEB0.playing != 0 ? D_8008BEB0.noiseClock : D_8008BE50->noiseClock);
        D_8008E398.changed &= ~0x10;
    }
    if (on & 0x100) { /* D_8008ABF8 can be 0 here: it reads the start of the memory, but voicesOfSongs does not use that. */
        voicesOfSongs(&D_8008E478.noise, D_8008ABF8->noise, D_8008BE50->noise, D_8008BEB0.noise);
        voicesOfSongs(&D_8008E478.reverb, D_8008ABF8->reverb, D_8008BE50->reverb, D_8008BEB0.reverb);
        voicesOfSongs(&D_8008E478.pitchMod, D_8008ABF8->pitchMod, D_8008BE50->pitchMod, D_8008BEB0.pitchMod);
        spuSetReverbVoices(D_8008E478.reverb);
        spuSetNoiseVoices(D_8008E478.noise);
        spuSetPitchModVoices(D_8008E478.pitchMod);
        D_8008E398.changed &= ~0x100;
    }
    if (r != 0) {
        spuKeyOn(r);
    }
}

/* The voices of these tracks. */
void voicesOfTracks(SoundTrack *ch, u32 *out, u32 mask, u32 keep) {
    u32 bit = 1;
    do {
        if (mask & bit) {
            if (ch->voice.hw < NVOICES) {
                *out |= 1 << ch->voice.hw;
            }
        }
        mask &= ~bit;
        ch++;
        bit <<= 1;
    } while (mask != 0);
    *out &= keep;
}

/* Let the notes end whose time is over; sounds and the stream keep their voices. */
void voicesEndNotes(void) {
    u32 acc;
    u32 keep;
    u32 s1;
    u32 s0;
    u32 act = D_8008BEB0.playing | D_8008BEB0.paused;
    s1 = 0;
    acc = 0;
    keep = ~(act | D_8008E3B4);
    if (D_8008ABF8 != 0) {
        s1 = D_8008ABF8->noteOff;
        if (s1 & D_8008ABF8->important) {
            voicesOfTracks(D_8008ABF4, &acc, s1 & D_8008ABF8->important, keep);
            D_8008ABF8->noteOff &= ~D_8008ABF8->important;
            s1 &= ~D_8008ABF8->important;
        }
    }
    s0 = D_8008BE50->noteOff;
    if (s0 & D_8008BE50->important) {
        voicesOfTracks(D_80087980, &acc, s0 & D_8008BE50->important, keep);
        D_8008BE50->noteOff &= ~D_8008BE50->important;
        s0 &= ~D_8008BE50->important;
    }
    if (D_8008ABF8 != 0 && s1 != 0) {
        voicesOfTracks(D_8008ABF4, &acc, s1, keep);
        D_8008ABF8->noteOff = 0;
    }
    if (s0 != 0) {
        voicesOfTracks(D_80087980, &acc, s0, keep);
        D_8008BE50->noteOff = 0;
    }
    acc |= D_8008BEB0.noteOff;
    D_8008BEB0.noteOff = 0;
    if (acc != 0) {
        spuKeyOff(acc);
    }
}

/* From masks of tracks (m1: of the old song, m0: of the new one) to one of voices; with `extra` of the sounds. */
void voicesOfSongs(u32 *out, u32 m1, u32 m0, u32 extra) {
    u32 acc;
    u32 keep;
    u32 s1;
    u32 s0;
    u32 act = D_8008BEB0.playing | D_8008BEB0.paused;
    s1 = 0;
    acc = 0;
    keep = ~(act | D_8008E3B4);
    if (D_8008ABF8 != 0) {
        s1 = D_8008ABF8->tracks & m1;
        if (s1 & D_8008ABF8->important) {
            voicesOfTracks(D_8008ABF4, &acc, s1 & D_8008ABF8->important, keep);
            s1 &= ~D_8008ABF8->important;
        }
    }
    s0 = D_8008BE50->tracks & m0;
    if (s0 & D_8008BE50->important) {
        voicesOfTracks(D_80087980, &acc, s0 & D_8008BE50->important, keep);
        s0 &= ~D_8008BE50->important;
    }
    if (D_8008ABF8 != 0 && s1 != 0) {
        voicesOfTracks(D_8008ABF4, &acc, s1, keep);
    }
    if (s0 != 0) {
        voicesOfTracks(D_80087980, &acc, s0, keep);
    }
    acc |= extra;
    *out = acc;
    D_8008E398.changed |= 0x100;
}
