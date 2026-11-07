/* explosion.h: the explosion actor's data block (from actor +0x168) and the
 * functions of its puff clouds. Offsets from the disassembly of
 * explosion_puff_cloud_start (verified); roles from the port's notes. */
#ifndef EXPLOSION_H
#define EXPLOSION_H
#include "rlh.h"
#include "actor.h"

typedef struct ExplosionData {
    int word_00;                 /* +0x00 0 (verified: explosion_spawn) */
    int word_04;                 /* +0x04 -1 (verified; the world section? open) */
    char unknown_08[0x0c];       /* +0x08 (zeroed by explosion_spawn) */
    float time;                  /* +0x14 seconds since it started; explosion_update adds 1/30 each update and deletes the actor when it passes life (verified) */
    float life;                  /* +0x18 (actor +0x180) a puff's life in seconds (verified use: passed to particle_burst_alloc) */
    float lead;                  /* +0x1c (actor +0x184) the blast's seconds when type is 0, else 0 (verified in explosion_spawn; role open: explosion_smoke_puffs gets it) */
    float ramp;                  /* +0x20 (actor +0x188) seconds the puffs grow and the colour fades over (verified use) */
    char unknown_24[0x04];
    RwV3d drift;                 /* +0x28 (actor +0x190, words 10-12) added to every puff's velocity (verified use) */
    RwV3d drift2;                /* +0x34 the second vector explosion_spawn is given (verified; role open) */
    Actor *flash;                /* +0x40 the flash actor type 0 makes (verified) */
    int kind;                    /* +0x44 the explosion's type, 0 to 5 (verified: explosion_spawn's jump table) */
    int burst;                   /* +0x48 (actor +0x1b0) the puff cloud's particle burst slot (verified) */
    unsigned char colour_a[4];   /* +0x4c (actor +0x1b4) starting colour, 4 bytes, each used as a float (verified use) */
    unsigned char colour_b[4];   /* +0x50 (actor +0x1b8) final colour (verified use) */
    Actor *source;               /* +0x54 the actor it follows; 0 none (verified: explosion_spawn) */
    int joint;                   /* +0x58 the joint it follows; 0 none or not found (verified) */
    RwV3d follow_pos;            /* +0x5c the source's position (or joint's) at the start (verified) */
    char unknown_68[0x08];
} ExplosionData;               /* 0x70 bytes: explosion_spawn clears 0x70 and actor_create copies it */
#define EXPLOSION(a) ((ExplosionData *)((char *)(a) + 0x168))

void explosion_puff_cloud_start(float size, Actor *actor, int count);   /* 0x1d5228 */
void explosion_debris_particles(Actor *actor, int count, RwV3d *direction, float size, float speed);   /* 0x1d5868 (args from explosion_spawn's one call; roles inferred) */
void explosion_smoke_puffs(Actor *actor, float size, float lead);   /* 0x1d5d50 (args inferred) */
void explosion_flash_setup(unsigned int colour, float size, float scale);   /* 0x1d51b8: fills explosion_flash_record (colour in the integer slot; the floats' roles open) */

/* The creation record for an explosion's flash actor (kind 0x11, type
 * 0x55), static at 0x4ce870, filled by explosion_flash_setup (verified). */
typedef struct ExplosionFlashRecord {
    char unknown_00[0x0c];
    int type;                    /* +0x0c 85 (verified) */
    char unknown_10[0xb8];
} ExplosionFlashRecord;
extern ExplosionFlashRecord explosion_flash_record AT(0x4ce870);

int particle_burst_create(int a0, RwV3d *position, void *colour, int a3, int a4, int a5, float f12, float f13);   /* 0x1bced0 */   /* args from explosion_spawn's one call; roles open */
float explosion_curve_value(float x, int count, float *keys, float *values);   /* 0x1d5ef0 (src/explosion_curve_value.c may define it) */
void explosion_update(Actor *actor);   /* 0x1d5f90 */

/* The blast the creature leaves: explosion_spawn 0x1d6870 (args from the
 * one call here: radius, two floats, the position, 4, three vectors, two
 * packed colours, a zero; the roles are open). */
Actor *explosion_spawn(float radius, float f13, float f14, RwV3d *pos, int a1, RwV3d *v1, RwV3d *v2,
                     unsigned int colour_a, unsigned int colour_b, RwV3d *v3, Actor *source, int joint);   /* 0x1d6870; source: the actor the blast follows (0 none), at the joint (verified: explosion_spawn) */

#endif
