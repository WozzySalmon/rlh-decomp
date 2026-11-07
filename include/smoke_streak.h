/* smoke_streak.h: the shot smoke streaks, quads that grow and fade (shot_smoke_streak 0x1df3f8). Offsets from the disassembly (verified) unless marked. */
#ifndef SMOKE_STREAK_H
#define SMOKE_STREAK_H
#include "rlh.h"

#define SMOKE_STREAK_SLOTS 0x60       /* the slot counter runs 0x10 to 0x5f then back to 0x10 (verified) */

/* One drawn vertex (0x24 bytes). */
typedef struct SmokeStreakVertex {
    RwV3d position;              /* +0x00 */
    unsigned char colour[4];     /* +0x0c blue, green, red, alpha (the colour passed in is red, green, blue, alpha) (verified) */
    char unknown_10[0x0c];       /* +0x10 not written here */
    float u;                     /* +0x1c */
    float v;                     /* +0x20 */
} SmokeStreakVertex;

/* The two triangles of a streak (0xd8 bytes), one per slot at 0x50ef40. */
typedef struct SmokeStreakQuad {
    SmokeStreakVertex vertices[6];   /* triangles (0,1,2) and (3,4,5) (verified) */
} SmokeStreakQuad;

typedef struct SmokeStreakVelocity {
    RwV3d v;                     /* how the corner moves each update, scaled by growth / life (verified) */
    float pad;
} SmokeStreakVelocity;

/* A streak's record (0x90 bytes), one per slot at 0x4ce940. */
typedef struct SmokeStreak {
    SmokeStreakQuad *quad;       /* +0x00 (verified) */
    void *texture;               /* +0x04 the particle texture's first word (verified; role inferred) */
    int life;                    /* +0x08 updates: seconds times 30, rounded (verified; role inferred) */
    int delay;                   /* +0x0c updates before it shows (inferred) */
    SmokeStreakVelocity velocity[6];   /* +0x10 one per vertex (verified) */
    float alpha;                 /* +0x70 the colour's alpha as a float (verified) */
    float alpha_rate;            /* +0x74 the argument over 30 (inferred: alpha change per update) */
    char unknown_78[0x0c];
    unsigned char colour[4];     /* +0x84 the colour passed in, as given (verified) */
    char unknown_88[0x04];
    int active;                  /* +0x8c set to 1 (verified) */
} SmokeStreak;

extern SmokeStreak smoke_streaks[SMOKE_STREAK_SLOTS] AT(0x4ce940);
extern SmokeStreakQuad smoke_streak_quads[SMOKE_STREAK_SLOTS] AT(0x50ef40);
extern int smoke_streak_next AT(0x4107a4);   /* the next slot (gp-0x67cc; verified) */

#endif
