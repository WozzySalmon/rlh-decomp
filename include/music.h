/* music.h: the three music cue records (music_cues_update 0x1d8e68,
 * music_cues_clear 0x1d9138) and the track table they read. Offsets from the
 * disassembly (verified), meanings inferred. */
#ifndef MUSIC_H
#define MUSIC_H
#include "rlh.h"

typedef struct MusicTrack {
    unsigned char length;        /* +0x00 the count the cue compares its frame against, minus one (verified use; meaning inferred) */
    char unknown_01[7];          /* +0x01 nothing in the game's code reads it (verified: music_cues_update reads only
                                  * length) */
} MusicTrack;

typedef struct MusicCue {
    unsigned char track;         /* +0x00 index into music_tracks (verified) */
    char unknown_01[7];          /* +0x01 nothing in the game's code touches it (verified: music_cues_update,
                                  * music_cues_clear) */
    unsigned int interval;       /* +0x08 time units between steps (verified) */
    char unknown_0c[4];          /* +0x0c nothing in the game's code touches it (verified, as +0x01) */
    int mode;                    /* +0x10 0 idle, 1 to 6 the stepping mode (verified) */
    char unknown_14[8];          /* +0x14 nothing in the game's code touches it (verified, as +0x01) */
    unsigned int last_step;      /* +0x1c the time of the last step (verified) */
    unsigned char frame;         /* +0x20 (verified) */
    signed char step;            /* +0x21 added to frame at each step (verified) */
    char pad_22[2];              /* +0x22 rounds the record to 0x24 bytes (inferred) */
} MusicCue;

extern MusicCue music_cues[3] AT(0x3bc9a0);
extern MusicTrack music_tracks[] AT(0x410748);

void music_cues_clear(void);   /* 0x1d9138: clears the mode of the three cues (verified) */

#endif
