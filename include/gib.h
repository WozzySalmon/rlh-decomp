/* gib.h: the gib actor (kind 0x3b): a chunk of a destroyed model that flies,
 * spins and fades. Its data is the spawn record that actor_spawn_gibs hands
 * to actor_create, copied to actor +0x168. Offsets from the disassembly
 * (verified) unless marked; the roles are inferred. */
#ifndef GIB_H
#define GIB_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"

typedef struct GibData {
    int model;                   /* +0x00 the chunk's model group: 0x95 or 0x9e plus a random 0 to 7 (verified) */
    int section;                 /* +0x04 -1: the world section, none yet (verified: ACTOR_WORLD_SECTION) */
    int field_08;                /* +0x08 0; nothing reads it (verified) */
    int template_type;           /* +0x0c 0: actor_init takes it as the actor's type, the type argument being 0
                                  * (verified) */
    char unknown_10[0x04];       /* +0x10 0 from the memset; nothing reads it (verified) */
    float bounce;                /* +0x14 0.5: a bounce keeps 1 - bounce of the speed (verified: shrapnel_update) */
    RwV3d velocity;              /* +0x18 the launch velocity: the velocity argument of actor_spawn_gibs (verified; role inferred) */
    float spin;                  /* +0x24 a random value from -15 to 15 (verified; role inferred) */
    int field_28;                /* +0x28 0; nothing reads it (verified) */
    float time_left;             /* +0x2c 1.0 plus a bell-shaped random: seconds the chunk lasts (verified:
                                  * shrapnel_update) */
    char unknown_30[0x04];       /* +0x30 0 from the memset; nothing reads it (verified) */
    int colour;                  /* +0x34 the last argument of actor_spawn_gibs: the trail's base colour, one byte each
                                  * of red, green, blue; 0: no trail emitted (verified: shrapnel_update) */
    float trail_life;            /* +0x38 1.0: life of the trail's particles in seconds (verified: shrapnel_update) */
    int trail_rate;              /* +0x3c 2: trail particles; times 30 and the smaller of trail_life and +0x2c gives the
                                  * trail's size (verified: shrapnel_init) */
    int linked;                  /* +0x40 0: ShrapnelData.linked, a second actor moved and deleted with it (verified:
                                  * shrapnel_update) */
    float gravity;               /* +0x44 9.8 (verified; role inferred) */
    float trail_size;            /* +0x48 0.1, set after the actor is made: the trail particles' start size (verified:
                                  * particle_trail_emit's start_size) */
    float trail_growth;          /* +0x4c -trail_size / trail_life, set after the actor is made: the particles shrink
                                  * to 0 over their life (verified: actor_spawn_gibs, particle_trail_emit) */
    int trail;                   /* +0x50 the trail's handle from particle_trail_alloc (verified: shrapnel_init) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    void *material;              /* +0x58 the model's first material, set after the actor is made (verified) */
    char unknown_5c[0xa4];       /* +0x5c 0 from the memset to the record's end; nothing reads it (verified) */
} GibData;
#define GIB_DATA(a) ((GibData *)((char *)(a) + 0x168))

/* Makes a gib at `pos` (oriented as `source`), model scale `scale`, the colour tint of `source`;
 * returns it. Roles of the last two arguments: see GibData. */
Actor *actor_spawn_gibs(Actor *source, RwV3d *pos, RwV3d *velocity, float scale, int a3);   /* 0x18d650 */
#endif
