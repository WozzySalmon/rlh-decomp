/* corona.h: the corona actor kind (49): a glow sprite on each point of a level point set. A pool of 16 coronas
 * (0x438230) and 256 points (0x437230), the points handed out as runs from a free-range list (0x4383f0). Offsets from
 * the disassembly (verified); roles inferred from the port's notes (world-rules.md, "Corona"). */
#ifndef CORONA_H
#define CORONA_H
#include "rlh.h"
#include "actor.h"

#define CORONA_MAX 16        /* coronas at once (verified: corona_init's test) */
#define CORONA_POINT_MAX 256 /* points in the pool (verified: corona_reset) */

/* A glow position: three floats then a word nothing here reads (verified). */
typedef struct CoronaPoint {
    float x, y, z;               /* +0x00 copied from the level point set (verified) */
    int pad_0c;                  /* +0x0c the 16-byte point's unused fourth word (verified: corona_init writes x, y, z) */
} CoronaPoint;

/* The colour, as the four bytes corona_init packs (verified from the words; order of the channels inferred). */
typedef struct CoronaColour {
    unsigned char r, g, b;       /* +0 the actor's colour word: bits 16-23, byte 1, byte 0 (verified; the channel names inferred) */
    unsigned char alpha;         /* +3 the actor's alpha word clamped to 0..255 (verified) */
} CoronaColour;

/* One corona (28 bytes, verified: the stride). */
typedef struct Corona {
    float size;                  /* +0x00 the actor's size word (verified) */
    CoronaColour colour;         /* +0x04 (verified) */
    int count;                   /* +0x08 points (verified) */
    CoronaPoint *points;         /* +0x0c its run in the point pool (verified) */
    int *texture;                /* +0x10 bitmap_slots[52], the corona.bmp texture (verified) */
    int texture_word;            /* +0x14 the texture's first word (verified; role open) */
    int active;                  /* +0x18 1 once made, cleared by corona_reset and corona_delete (verified) */
} Corona;

/* A run of free points: the free list keeps them in order of creation (verified). */
typedef struct CoronaRange {
    int start;                   /* +0x00 first point index (verified) */
    int count;                   /* +0x04 points in the run (verified) */
} CoronaRange;

/* The corona actor's data block (actor +0x168; verified offsets, roles inferred from the port's notes). */
typedef struct CoronaData {
    char unknown_00[0x18];       /* +0x00 script words 0 to 5; no corona code reads them (verified: corona_init,
                                  * corona_delete) */
    unsigned int colour;         /* +0x18 colour word (script word 6) */
    int alpha;                   /* +0x1c alpha (word 7), clamped in place to 0..255 by corona_init */
    unsigned int point_set;      /* +0x20 index in the level's point-set table, 0-511 (word 8) */
    float size;                  /* +0x24 (word 9) */
    unsigned int index;          /* +0x28 this corona's index in the pool, set by corona_init */
} CoronaData;
#define CORONA_DATA(actor) ((CoronaData *)((char *)(actor) + 0x168))

extern Corona coronas[CORONA_MAX] AT_ABS(0x438230);                 /* the pool (verified) */
extern CoronaRange corona_ranges[CORONA_MAX + 1] AT_ABS(0x4383f0);  /* the free-range list (verified; its length 17 is a guess: the most ranges 16 coronas can leave) */
extern CoronaPoint corona_points[CORONA_POINT_MAX] AT_ABS(0x437230);  /* the 256 points (verified) */

void corona_reset(void);                                  /* 0x1ae400: one free range of 256 points, no coronas (verified) */
int corona_alloc_points(int *count);                      /* 0x1ae460: a run of *count points (fewer if only a shorter run is free: *count is lowered); its first index, -1 if none (verified) */
void corona_free_points(Corona *corona);                  /* 0x1ae5b0: the corona's points back to the free list, merged with a neighbouring run (verified) */
void corona_update(Actor *actor);                         /* 0x1ae738: empty (verified) */
void corona_init(Actor *actor);                           /* 0x1ae740 */
void corona_delete(Actor *actor);                         /* 0x1ae938 */
void corona_free(void);                                   /* 0x1ae9a0: clears the pool's count and ready words (verified) */
void corona_statics_init(void);                           /* 0x1ae9b0: the remains of a static constructor: only its counting loop (verified) */

#endif
