/* actor_create.h: making and freeing actors (src/actor_create*.c,
 * actor_free*.c, actor_delete.c) and the small pools of armour and
 * attachment records. Addresses and offsets from the disassembly
 * (verified); meanings from the port's notes (inferred). */
#ifndef ACTOR_CREATE_H
#define ACTOR_CREATE_H
#include "rlh.h"
#include "actor.h"
#include "attach.h"
#include "body.h"
#include "pool.h"

/* How many actors of a kind may exist, 16 bytes a kind at 0x33d4d0 (verified: actor_create). */
typedef struct KindLimit {
    int max;                     /* +0x00 actor_create acts when the kind's count equals it (verified) */
    int mode;                    /* +0x04 1: refuse (return 0); 2: free the kind's oldest actor first; else make it anyway (verified) */
    char unknown_08[0x08];
} KindLimit;
extern KindLimit kind_limits[] AT(0x33d4d0);

/* One slot of the armour pool: 0x40 bytes at 0x333eb0, the ActorArmor first, in use while +0x34 is nonzero (verified). */
typedef struct ArmorSlot {
    ActorArmor armor;            /* +0x00 0x34 bytes (verified) */
    int in_use;                  /* +0x34 */
    char unknown_38[0x08];
} ArmorSlot;
extern ArmorSlot armor_pool[] AT(0x333eb0);
extern int armor_pool_count AT(0x41011c);   /* gp-0x6e54 (verified) */
typedef struct AttachSlot {
    Attach attach;               /* +0x00 (in_use at +0xa0; verified) */
    char unknown_a4[0x0c];
} AttachSlot;                    /* 0xb0 bytes (verified) */
extern AttachSlot attach_pool[] AT(0x33ef00);
extern int attach_pool_count AT(0x410120);  /* gp-0x6e50 (verified) */

ActorArmor *actor_pool_alloc(void);                          /* 0x18af30: the first free armour slot, 0 if none */
Actor *actor_create(int kind, int type, RwV3d *pos, RwMatrix *matrix, void *data, int owner, int a6);   /* 0x18b988: owner (-> Actor.owner) is the 6th argument; the 7th is not read (verified) */
Actor *actor_spawn_item_at(Actor *item);                     /* 0x18bb80 */
void actor_destroy(Actor *actor, int flags);                 /* 0x18b130 */
void actor_free_model(Actor *actor);                         /* 0x18b180 */
void actor_create_body(Actor *actor);                        /* 0x18b1f8 */

/* 0x18b530: fills a fresh actor (position, matrix rows, kind data copied to +0x168, kind, type; type 0 takes data+0x0c); returns the actor (verified). */
Actor *actor_init(Actor *actor, RwV3d *pos, RwMatrix *matrix, void *data, int kind, int type);
/* The kind records, one pointer a kind (0x2b7710; verified: actor_init). */
extern ActorKindRecord *actor_kinds[] AT(0x2b7710);
/* The serial the next actor gets (gp-0x6e68; verified: actor_init stores and increments it). */
extern int actor_next_serial AT(0x410108);

int collision_kind_special(Actor *actor);                    /* 0x1a3c48: 1 for kinds 9, 0x13 and 0x44 (verified) */
void body_place_from_actor(Body *body);                      /* 0x1a59e8 */
void body_ground_probe(Body *body);                          /* 0x1a6a58 */
void collision_prop_bounds(Body *body);                      /* 0x1a7260 (signature open) */
void collision_cylinder_bounds(Body *body);                  /* 0x1a7230 (signature open) */
void actor_detach_from_parent(Actor *actor);                 /* 0x192a20 */
void actor_release_children(Actor *parent);                  /* 0x192b80 */

#endif
