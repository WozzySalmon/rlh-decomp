/* collision.h: world line tests and the wall segments the collision code
 * builds. RenderWare names from the world intersect call 0x2722b8. */
#ifndef COLLISION_H
#define COLLISION_H
#include "body.h"
#include "world.h"

/* RpIntersection for a line: start, end, then the type (1 = line;
 * verified: every caller stores 1 at +0x18). */
typedef struct LineIntersection {
    RwV3d start;
    RwV3d end;
    int type;
} LineIntersection;

/* The record collision_line_hit_point fills (offsets verified from the callback). */
typedef struct LineHit {
    RwV3d tri_vec; int pad0;     /* +0x00 the triangle record's first vector (RenderWare's normal; inferred) */
    RwV3d point; int pad1;       /* +0x10 the hit point, worked out from t (verified arithmetic) */
    float t;                     /* +0x20 the nearest hit's fraction of the line; 32768 before */
    int hit;                     /* +0x24 1 once a hit was recorded */
    int surface;                 /* +0x28 the surface word of the last triangle the callback looked at */
} LineHit;

/* RenderWare's world line intersect: (world, intersection, callback, data);
 * the callback gets (intersection, sector, triangle, distance, data) and
 * returns the triangle (verified from the callbacks). */
typedef void *(*LineHitCallback)(void *intersection, void *sector, void *triangle, float distance, void *data);
void *rw_world_line_intersect(void *world, LineIntersection *line, LineHitCallback callback, void *data);   /* 0x2722b8 */
void *rw_world_find_owner_of_sector(void *sector);   /* 0x224698 */
int hit_surface_word(int word);                      /* 0x1d33e8: the surface's type (inferred) */

/* Callbacks the export merged into collision_update (0x1a7960) and
 * collision_line_nearest's neighbour: separate routines (verified). */
void *line_clear_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data) AT(0x1a79e0);   /* sets line_hit_seen; copies the triangle's first vector to data when data is set */
void *line_nearest_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data) AT(0x1a7ab0);   /* keeps the smaller distance in *data */
extern int line_hit_seen AT(0x4112a0);   /* set by line_clear_hit_cb */

/* The Collide/*.bsp hull every collision test uses (verified: collision-research.md). */
extern void *collision_world __attribute__((section(".data")));

/* Debug switches (inferred from collision_update): bit 0 skips the post callbacks, bit 1 the body contacts, bit 2 the contact callbacks. */
extern unsigned int collision_debug_flags AT(0x4102c8);

int collision_line_hits_world(void *world, RwV3d *from, RwV3d *to);   /* 0x1a2af0 */
int collision_probe_down(RwV3d *from, float *out, float distance);   /* 0x1a3928 (arguments inferred) */
void collision_add_wall_segment(RwV3d *a, RwV3d *b, int kind, float low, float high);   /* 0x1a3c88 */
void body_place_from_matrix(Body *b);                /* 0x1a5c28 */
void body_resolve_contact(Body *a, Body *b);         /* 0x1a49f0 */
void collision_frame_reset(void);                    /* 0x1a3c78 */
RwV3d *actor_target_position(void *attach);          /* 0x1929b8 */

int *collision_body_list(void);                      /* 0x1a9700: the body vector's count (the address 0x523680) */
void body_collide_walls(Body *b);                    /* 0x1a63b0 */
void bodies_resolve_contacts(void);
void bodies_run_contact_cb(void);
void bodies_run_pre_cb(void);
void bodies_sweep_all(void);
void bodies_run_post_cb(void);
void body_sweep_world(Body *b);
void body_update_bounds(Body *b);
int segment_plane_intersect(RwV3d *start, RwV3d *dir, RwV3d *plane_point, RwV3d *normal, RwV3d *out_point, float *out_t);

int collision_line_clear(RwV3d *a, RwV3d *b);
int collision_line_nearest(void *world, RwV3d *from, RwV3d *to, float *out);
float collision_floor_height_below(RwV3d *p, int *hit, float distance);
void *collision_surface_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data);
int collision_line_hit_point(void *world, RwV3d *from, RwV3d *to, LineHit *hit);

struct Actor;
float collision_segment_box_entry(struct Actor *box, RwV3d *from, RwV3d *to, RwV3d *hit);   /* 0x1a81e8: the entry parameter of the segment into the actor's box, 0 when it misses (inferred) */

#endif
