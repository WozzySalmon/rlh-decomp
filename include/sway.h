/* sway.h: the vertex-sway table (props and biogrowth wobble their mesh). */
#ifndef SWAY_H
#define SWAY_H
#include "rlh.h"
#include "actor.h"

/* One slot of the ten-entry table at 0x341e58: 0x34 bytes (the port's
 * world-rules.md "Word 11"; fields verified from sway_apply_to_mesh,
 * sway_find and sway_update_actor). */
typedef struct SwayRecord {
    int used;                    /* +0x00 nonzero: the slot is in use (verified: sway_find) */
    int actor_sway;              /* +0x04 1 for a swaying actor, 0 for a swaying object (inferred: the two
                                  * writers; no reader found) */
    int tick;                    /* +0x08 updates run, counted by sway_update_actor (verified) */
    float amplitude;             /* +0x0c (verified) */
    float rate_a;                /* +0x10 the first phase's step per tick (verified) */
    float rate_b;                /* +0x14 the second phase's (verified) */
    Actor *actor;                /* +0x18 the actor whose mesh sways (verified: sway_find) */
    void (*hook)(Actor *);       /* +0x1c the actor's previous update hook; 0 none (verified use) */
    void (*destroy_hook)(Actor *);   /* +0x20 the actor's teardown hook (Actor.destroy, +0xcc) as it was
                                      * before world_add_sway put sway_remove there; sway_remove calls
                                      * it (verified) */
    void (*free_hook)(Actor *);      /* +0x24 the actor's free hook (Actor.free_hook, +0xc8) as it was
                                      * before world_add_sway put sway_remove_alt there; sway_remove_alt
                                      * calls it (verified) */
    int *weld;                   /* +0x28 per vertex: the vertex it is welded to (itself when free) (verified) */
    float *last;                 /* +0x2c per vertex: the last displacement (verified) */
    void *mesh;                  /* +0x30 an object whose +0x18 is the geometry; 0: use the actor's clump (verified) */
} SwayRecord;

extern SwayRecord sway_table[10] AT(0x341e58);
/* The phase of each vertex, a byte (512 of them), and a sine table of
 * 1024 floats (verified: sway_apply_to_mesh). */
extern unsigned char sway_phase_table[512] AT(0x341c50);
extern float sway_sine_table[1024] AT(0x4355a0);

void sway_sine_table_init(void);                           /* 0x19f1e8: fills sway_sine_table with sin(2 pi i / 1024) (verified) */
int sway_build_spline(int count, RwV3d *vertices, int **remap_out);   /* 0x19ef40: returns the number of distinct positions; *remap_out = each vertex's first equal vertex (verified shape; roles inferred) */
SwayRecord *sway_find(Actor *actor);                       /* 0x19f508 */
void sway_apply_to_mesh(void *clump, SwayRecord *sway);    /* 0x19f268 */
void sway_update_actor(Actor *actor);                      /* 0x19f590 */
int sway_init(void);                                       /* 0x19f4d0: clears the ten records (520 bytes at sway_table), builds the sine table, returns 1 (verified) */
void sway_remove(Actor *actor);                            /* 0x19f828: an actor's removal hook: frees its two arrays, restores its update hook, calls the record's first saved hook, clears the record (verified) */
void sway_remove_alt(Actor *actor);                        /* 0x19f8c8: like sway_remove but calls the second saved hook and clears the sway-initialised flag (verified) */
void sway_free_screen(void *clump);                        /* 0x19fb08: frees the sway slot's two arrays for a clump (verified from the words: sway_find, then mem_free_tracked of +0x28 and +0x2c) */

#endif
