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
    int field_04;                /* +0x04 -1 (verified; role open) */
    int field_08;                /* +0x08 0 (verified; role open) */
    int field_0c;                /* +0x0c 0 (verified; role open) */
    char unknown_10[0x04];
    float field_14;              /* +0x14 0.5 (verified; role open) */
    RwV3d velocity;              /* +0x18 the launch velocity: the velocity argument of actor_spawn_gibs (verified; role inferred) */
    float spin;                  /* +0x24 a random value from -15 to 15 (verified; role inferred) */
    int field_28;                /* +0x28 0 (verified; role open) */
    float speed_scale;           /* +0x2c 1.0 plus a bell-shaped random (verified; role open) */
    char unknown_30[0x04];
    int field_34;                /* +0x34 the last argument of actor_spawn_gibs (verified; role open) */
    float field_38;              /* +0x38 1.0; the fade rate below is -0.1 / this (verified) */
    int field_3c;                /* +0x3c 2 (verified; role open) */
    int field_40;                /* +0x40 0 (verified; role open) */
    float gravity;               /* +0x44 9.8 (verified; role inferred) */
    float field_48;              /* +0x48 0.1, set after the actor is made (verified; role open) */
    float fade_rate;             /* +0x4c -field_48 / field_38, set after the actor is made (verified; role inferred) */
    char unknown_50[0x08];
    void *material;              /* +0x58 the model's first material, set after the actor is made (verified) */
    char unknown_5c[0xa4];
} GibData;
#define GIB_DATA(a) ((GibData *)((char *)(a) + 0x168))

/* Makes a gib at `pos` (oriented as `source`), model scale `scale`, the colour tint of `source`;
 * returns it. Roles of the last two arguments: see GibData. */
Actor *actor_spawn_gibs(Actor *source, RwV3d *pos, RwV3d *velocity, float scale, int a3);   /* 0x18d650 */
#endif
