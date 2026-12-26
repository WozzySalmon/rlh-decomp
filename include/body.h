/* body.h: an actor's collision body and the wall list (the port's
 * docs/research/findings.md, collision rows). */
#ifndef BODY_H
#define BODY_H
#include "actor.h"
#include "pool.h"

/* The wall segments gathered around a body: 200 of 16 bytes, the count
 * at +0xc80 (the port's function notes, inferred). */
typedef struct WallSegment { float ax, az, bx, bz; } WallSegment;
typedef struct WallList {
    WallSegment seg[200];
    int count;                   /* +0xc80 */
} WallList;

extern WallList body_walls AT(0x4365a0);
extern int body_walls_ready AT(0x410288);   /* set once body_walls is initialised */

typedef struct Body {
    char unknown_00[0x04];       /* +0x00 the first word; no function reads or writes it (verified: no use found) */
    Actor *actor;                /* +0x04 */
    void (*init_cb)(struct Body *);   /* +0x08 run by body_enable_collision when the post callback is unset (verified) */
    void (*pre_cb)(struct Body *);    /* +0x0c bodies_run_pre_cb calls it, when set (verified) */
    void (*post_cb)(struct Body *);   /* +0x10 bodies_run_post_cb calls it; body_collide_walls / body_ground_probe / ... (verified) */
    int in_contact_list;         /* +0x14 bodies_resolve_contacts pairs only bodies with this set; body_set_collision_param writes it (verified) */
    int sweep_enabled;           /* +0x18 bodies_sweep_all runs body_sweep_world only when set (verified) */
    int sweep_flag;              /* +0x1c passed on to collision_sweep_world (meaning open); bodies_run_contact_cb calls it as a callback taking the body when the actor moved (verified use as BODY_CONTACT_CB) */
    void (*bounds_cb)(struct Body *);   /* +0x20 collision_prop_bounds for kind 0x15, else collision_cylinder_bounds; set by actor_create_body (verified; use open) */
    char pad_24[0x0c];           /* +0x24 pads box_half_x to 16 bytes (inferred) */
    float box_half_x;            /* +0x30 collision_box_walls: half length along the frame's right axis (inferred) */
    float step;                  /* +0x34 height step (inferred); actor_body_shape sets it from the box height (verified) */
    float box_half_z;            /* +0x38 collision_box_walls: half length along the frame's at axis (inferred) */
    char pad_3c[0x04];           /* +0x3c pads centre to 16 bytes (inferred) */
    RwV3d centre;                /* +0x40 the actor's box centre, adjusted by actor_body_shape (verified) */
    char pad_4c[0x04];           /* +0x4c the vector's unused fourth word */
    float radius;                /* +0x50 horizontal reach: actor_body_shape sets it from the box size (verified; role inferred) */
    char unknown_54[0x1c];       /* +0x54 no function reads or writes these 28 bytes (verified: no use found) */
    RwV3d size;                  /* +0x70 the actor's box size (x, height, z), copied by body_place_from_actor (verified) */
    char pad_7c[0x04];           /* +0x7c the vector's unused fourth word */
    float travel_start;          /* +0x80 the travel before this update (inferred) */
    char pad_84[0x0c];           /* +0x84 pads offset to 16 bytes (inferred) */
    RwV3d offset;                /* +0x90 the sweep start, from its frame's position */
    char pad_9c[0x04];           /* +0x9c the vector's unused fourth word */
    RwV3d local_offset;          /* +0xa0 the body's centre in its frame's axes; body_update_bounds turns it into from_actor (verified arithmetic, role inferred) */
    char pad_ac[0x04];           /* +0xac the vector's unused fourth word */
    RwMatrix *frame;             /* +0xb0 */
    char pad_b4[0x0c];           /* +0xb4 pads pos to 16 bytes (inferred) */
    RwV3d pos;                   /* +0xc0 where the update ends (verified) */
    char pad_cc[0x04];           /* +0xcc the vector's unused fourth word */
    RwV3d ref_pos;               /* +0xd0 body_sweep_world moves the actor by pos - ref_pos; body_place_from_matrix sets it to pos (inferred) */
    char pad_dc[0x04];           /* +0xdc the vector's unused fourth word */
    RwV3d start;                 /* +0xe0 where the update started (verified) */
    char pad_ec[0x04];           /* +0xec the vector's unused fourth word */
    RwV3d from_actor;            /* +0xf0 the body's offset from the actor's position (inferred: actor_move_body) */
    char pad_fc[0x04];           /* +0xfc the vector's unused fourth word */
    RwV3d motion;                /* +0x100 cleared by body_place_from_actor (verified; role open) */
    char pad_10c[0x04];          /* +0x10c the vector's unused fourth word */
    float mass;                  /* +0x110 the mass a contact's push is shared by: 1.0 at creation, then the kind's
                                  * message 0x74 sets it; 999 is immovable (verified: body_resolve_contact) */
    float travel;                /* +0x114 distance moved across the floor, summed (inferred) */
    char pad_118[0x08];          /* +0x118 pads slide to 16 bytes (inferred) */
    RwV3d slide;                 /* +0x120 slide direction (verified) */
    char pad_12c[0x04];          /* +0x12c the vector's unused fourth word */
    int slide_count;             /* +0x130 updates the slide is kept (10; verified) */
    char pad_134[0x0c];          /* +0x134 pads half_size to 16 bytes (inferred) */
    RwV3d half_size;             /* +0x140 collision_sheet_walls: half extents, x and z used (inferred) */
    char pad_14c[0x04];          /* +0x14c the vector's unused fourth word */
    int ground_snapped;          /* +0x150 body_ground_probe: nonzero skips the probe and is cleared (verified) */
    int wall_kind;               /* +0x154 passed on to collision_add_wall_segment as its third value (verified; meaning open) */
} Body;

#define BODY_CONTACT_CB(b) (*(void (**)(struct Body *))&(b)->sweep_flag)   /* +0x1c read as the contact callback */

/* The body pool (pool.h) holds the bodies as a vector: the array of Body
 * pointers at +0x18 and the count at +0x20 (verified: bodies_*). */
#define BODY_POOL_DATA() (*(Body ***)((char *)&body_pool + 0x18))
#define BODY_POOL_COUNT() (*(int *)((char *)&body_pool + 0x20))

void body_place_from_matrix(Body *b);                /* 0x1a5c28: places a body from its frame (src/body_place_from_matrix.c; verified) */
void body_enable_collision(Actor *actor);   /* 0x1a9428 */
void body_place_from_actor(Body *body);   /* 0x1a59e8 */
float body_radius(Actor *actor);   /* 0x1a2a18 */

/* The pool's inlined iterator (verified: the original keeps the pool and the cursor in one stack record, and
 * computes the last index (count - 1) before scaling it). */
static __inline__ int body_iter_more(Pool *pool, Body **cursor)
{
    int last = pool->next - 1;

    return cursor <= (Body **)POOL_ITEMS(pool) + last;
}

/* out = v carried through m, by way of the caller's own temporaries (the original keeps each in a slot of its own). */
static __inline__ void body_transform(RwV3d *out, RwMatrix *m, RwV3d *v, RwV3d *r, RwV3d *sum, RwV3d *t1, RwV3d *t2, RwV3d *t3)
{
    times_vec3(t1, &m->right, v->x);
    times_vec3(t2, &m->up, v->y);
    add_vec3(sum, t1, t2);
    times_vec3(t3, &m->at, v->z);
    add_vec3(r, sum, t3);
    copy_vec3(out, r);
}

#endif
