/* smoke_streak.h: the shot smoke streaks, quads that grow and fade (shot_smoke_streak 0x1df3f8). Offsets from the disassembly (verified) unless marked. */
#ifndef SMOKE_STREAK_H
#define SMOKE_STREAK_H
#include "rlh.h"

#define SMOKE_STREAK_SLOTS 0x60       /* the slot counter runs 0x10 to 0x5f then back to 0x10 (verified) */

/* One drawn vertex (0x24 bytes). */
typedef struct SmokeStreakVertex {
    RwV3d position;              /* +0x00 */
    unsigned char colour[4];     /* +0x0c blue, green, red, alpha (the colour passed in is red, green, blue, alpha) (verified) */
    RwV3d normal;                /* +0x10 the normal slot of the Im3D vertex these quads are drawn as (inferred:
                                    fx_quads_draw hands the quad to rw_im3d_transform as Im3DVertex, whose +0x10 is
                                    its normal); the smoke code never writes it */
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
    float angle;                 /* +0x78 a lock marker's turn so far, degrees 0 to 360 (verified in lock_marker_set and fx_quads_update; the slots 0 to 15 are the lock markers') */
    float turn;                  /* +0x7c a lock marker's turn rate, degrees a second (verified) */
    float radius;                /* +0x80 a lock marker's distance from its actor to each corner (verified) */
    unsigned char colour[4];     /* +0x84 the colour passed in, as given (verified) */
    void *target;                /* +0x88 the actor a lock marker belongs to, 0 for a free slot (verified; an Actor *) */
    int active;                  /* +0x8c set to 1 (verified) */
} SmokeStreak;

extern SmokeStreak smoke_streaks[SMOKE_STREAK_SLOTS] AT(0x4ce940);
extern SmokeStreakQuad smoke_streak_quads[SMOKE_STREAK_SLOTS] AT(0x50ef40);
extern int smoke_streak_next AT(0x4107a4);   /* the next slot (gp-0x67cc; verified) */
extern int lock_marker_next AT(0x4107a8);   /* the next lock marker slot, 0 to 15 (gp-0x67c8; verified) */

#endif
