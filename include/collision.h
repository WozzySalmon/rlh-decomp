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
/* What world_segment_hit_test collects (verified from its callback 0x1b7088). */
typedef struct WorldSegmentHit {
    void *world;                 /* +0x00 the world that was hit (set by world_segment_hit_test) */
    struct WorldSector *sector;  /* +0x04 the sector of the nearest hit so far */
    int triangle_index;          /* +0x08 word at +0x18 of the nearest triangle (the surface index; inferred) */
    float distance;              /* +0x0c the nearest hit's distance; 32768 before */
    int hit;                     /* +0x10 1 once a hit was recorded */
} WorldSegmentHit;
/* A RenderWare world sector's fields the surface lookup reads (inferred). */
typedef struct WorldSector {
    int type;                        /* +0x00 RpWorldSector.type (inferred: RenderWare's public layout) */
    unsigned short (*surfaces)[4];   /* +0x04 table of 8-byte entries; the first halfword is the surface id */
    RwV3d *vertices;                 /* +0x08 (verified: BspGeometry's view) */
    signed char (*normals)[4];       /* +0x0c (verified: the same) */
    void *texcoords[8];              /* +0x10 (inferred: RenderWare's public layout) */
    void *colours;                   /* +0x30 (verified: BspGeometry's view) */
    char unknown_34[0x58];           /* +0x34 RenderWare's, up to the material list base at +0x8c (inferred) */
    unsigned short surface_base;     /* +0x8c added to the entry's surface id */
} WorldSector;
void *world_segment_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data) AT_FN(0x1b7088);   /* keeps the nearest hit in a WorldSegmentHit (a separate routine the export merged; verified) */
int world_segment_hit_test(void *world, RwV3d *from, RwV3d *to, WorldSegmentHit *hit);   /* 0x1b70b8: traces from -> to through the world; 1 when something was hit, then hit->world is set */

/* A ray against the loaded world sections (from `start` unless -1, then the rest) and the base world: the first hit's point
 * (+0x10 of the LineHit), the triangle's first vector, the fraction and the surface word. 1 when it hit. (verified: its definition) */
int collision_trace_ray_surface(RwV3d *from, RwV3d *to, RwV3d *out_point, RwV3d *out_normal,
                                float *out_t, int *out_surface, int world_only, int start);   /* 0x1a7e68 */
int hit_surface_word(int *object);                 /* 0x1d33e8: the surface type word of the RenderWare object (surface record) at `object`, 0 when its first word is 0 (verified: its definition); callers holding the surface as an int cast it */

/* Callbacks the export merged into collision_update (0x1a7960) and
 * collision_line_nearest's neighbour: separate routines (verified). */
/* What line_clear_hit_cb fills when it is given one (verified from its words; no caller passes one: the one
 * caller, collision_line_clear, passes 0). */
typedef struct LineClearHit {
    RwV3d normal; int pad0;      /* +0x00 the triangle's normal */
    RwV3d point; int pad1;       /* +0x10 the triangle's point */
    char unknown_20[0x34];       /* +0x20..+0x53 neither written nor read (verified: line_clear_hit_cb; no caller
                                  * passes the record) */
    float distance;              /* +0x54 the hit's distance */
} LineClearHit;
void *line_clear_hit_cb(void *intersection, void *sector, void *triangle, float distance, LineClearHit *data) AT_FN(0x1a79e0);   /* sets line_hit_seen and returns 0 (stops the walk); copies the triangle's normal and point and the distance to data when data is set (written in collision_update.c) */
void *line_nearest_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data) AT_FN(0x1a7ab0);   /* keeps the smaller distance in *data */
extern int line_hit_seen AT(0x4112a0);   /* set by line_clear_hit_cb */
void *line_steep_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data) AT_FN(0x1a2b88);   /* collision_line_hits_world's neighbour the export merged (verified: its words): when the triangle's vector has y below 0.99 (steep) stores the distance in *data and returns 0, else returns the triangle; collision_player_probe passes it (inferred) */

/* The Collide/*.bsp hull every collision test uses (verified: collision-research.md). */
extern void *collision_world AT(0x410950);

/* Debug switches (inferred from collision_update): bit 0 skips the post callbacks, bit 1 the body contacts, bit 2 the contact callbacks. */
extern unsigned int collision_debug_flags AT(0x4102c8);

int collision_line_hits_world(void *world, RwV3d *from, RwV3d *to);   /* 0x1a2af0 */
/* The callback collision_line_hits_world passes (a separate routine the export merged; verified): sets *data to 1 and returns 0. */
void *line_any_hit_cb(void *intersection, void *sector, void *triangle, float distance, int *data) AT_FN(0x1a2ae0);
int collision_circle_crosses_segment(RwV3d *a, RwV3d *b, RwV3d *centre, float radius);   /* 0x1a2df8: whether the line a-b meets the circle (x and z) at centre: the discriminant 4AC < B*B (verified) */
int collision_probe_down(RwV3d *from, float *out, float distance);   /* 0x1a3928 (arguments inferred) */
void collision_add_wall_segment(RwV3d *a, RwV3d *b, int kind, float low, float high);   /* 0x1a3c88 */
void body_resolve_contact(Body *a, Body *b);         /* 0x1a49f0 */
void collision_frame_reset(void);                    /* 0x1a3c78 */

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

int collision_line_clear(RwV3d *a, RwV3d *b);   /* 0x1a7a30 */
int collision_line_nearest(void *world, RwV3d *from, RwV3d *to, float *out);
float collision_floor_height_below(RwV3d *p, int *hit, float distance);
void *collision_surface_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data);
int collision_line_hit_point(void *world, RwV3d *from, RwV3d *to, LineHit *hit);

/* The scratch collision_segment_box_entry rebuilds on every call (verified from its stores): the actor's
 * box as 4 vertical faces of 4 corners each, turned and moved into the world, the 4 face normals
 * turned and normalised, and their negatives. Faces: +z, -z, +x, -x of the actor's frame. */
extern RwV3d box_corners[16] AT(0x344228);
extern RwV3d box_corners_saved[16] AT(0x3442e8);       /* a copy of box_corners, kept when the actor's word +0x170 has bit 8 (a debug draw; inferred) */
extern RwV3d box_face_normals[4] AT(0x3443a8);
extern RwV3d box_face_normals_neg[4] AT(0x3443d8);
extern RwV3d box_segment_from AT(0x344408);            /* the segment tested, kept with the corners */
extern RwV3d box_segment_to AT(0x344418);

struct Actor;
float collision_segment_box_entry(struct Actor *box, RwV3d *from, RwV3d *to, RwV3d *hit);   /* 0x1a81e8: the entry parameter of the segment into the actor's box, 0 when it misses (inferred) */

/* Wall geometry in the x/z plane (verified layouts: collision_circle_vs_wall). */
typedef struct XzPoint { float x, z; } XzPoint;
typedef struct XzCircle { float x, z, r; } XzCircle;   /* centre and radius */

/* The wall segments the collision callbacks add each frame (300 of each
 * array; collision_add_wall_segment appends, collision_frame_reset empties;
 * verified). */
#define FRAME_WALLS_MAX 300
typedef struct FrameWalls {
    XzPoint a[FRAME_WALLS_MAX];      /* +0x0000 first end (x, z) */
    XzPoint b[FRAME_WALLS_MAX];      /* +0x0960 second end */
    float low[FRAME_WALLS_MAX];      /* +0x12c0 lowest height the wall covers */
    float high[FRAME_WALLS_MAX];     /* +0x1770 highest */
    int kind[FRAME_WALLS_MAX];       /* +0x1c20 kind mask: collision_gather_wall_segments tests bits 0x40000000 (kind 6 actors skip), 0x20000000 (kind 5), 0x10000000 (kind 7), the sign bit (kind 0x13) */
    int count;                       /* +0x20d0 */
} FrameWalls;
extern FrameWalls frame_walls AT(0x342150);

/* The sphere RpIntersection collision_sweep_world builds (type 3; layout
 * verified, the type's name inferred). */
typedef struct SphereIntersection {
    RwV3d centre;
    float radius;                    /* +0x0c */
    float pad_10[2];                 /* +0x10 the rest of RpIntersection's union, which a sphere does not use
                                      * (inferred: RenderWare's public layout) */
    int type;                        /* +0x18: 3 */
} SphereIntersection;

/* The record collision_sphere_world hands its triangle callback: the sphere's centre, which the callback pushes out of the triangles it touches, and its radius (layout verified from the stores; the callback's use open). */
typedef struct SpherePush {
    RwV3d centre;                /* +0x00 */
    float pad_0c;
    float radius;                /* +0x10 */
} SpherePush;
void *collision_sphere_triangle_cb(void *intersection, void *sector, void *triangle, float distance, void *data);   /* 0x1a6b00: tests the sphere in `data` against a world triangle and pushes its centre out (the port's notes: inferred) */
void collision_sphere_world(RwV3d *centre, RwV3d *out, float radius);   /* 0x1a6f20: pushes a sphere of `radius` (intersected at 1.5 x) out of the collision hull; *out is how far the centre moved */
void body_head_world_test(Body *b);   /* 0x1a7008: the post callback of a joint-sphere body (body_use_joint_sphere) */
void body_head_world_test_alt(Body *b);   /* 0x1a7140: its bounds callback; a debug draw of the head sphere (the port's notes) */

/* The query record the sweep's triangle callback (0x1a2ea8) reads and fills. */
typedef struct SweepQuery {
    float low, high;                 /* +0x00 the height band, ordered (verified) */
    float radius;                    /* +0x08 the sphere's radius (verified) */
    float best;                      /* +0x0c the nearest hit's fraction; 1e37 before (verified) */
    RwV3d hit; float pad_hit;        /* +0x10 where the nearest hit was (verified) */
    RwV3d from; float pad_from;      /* +0x20 the sweep's start (verified) */
    char unknown_30[0x10];           /* +0x30 nothing in the sweep reads or writes it (verified: by name) */
    int flag;                        /* +0x40 the caller's flag (verified, meaning open) */
    WallList *walls;                 /* +0x44 the wall list (verified) */
} SweepQuery;
void *collision_world_triangle_walls(void *intersection, void *sector, void *triangle, float distance, void *data);   /* 0x1a2ea8: collision_sweep_world's line-test callback (once named sweep_world_triangle_cb here; the export names it) */

int collision_sweep_world(RwV3d *from, WallList *walls, RwV3d *out, int flag, float radius, float y0, float y1);   /* 0x1a31e0 */
float collision_segment_closest(XzPoint *a, XzPoint *b, XzPoint *p, XzPoint *out);   /* 0x1a32f8: the nearest point of a-b to p into *out; returns the fraction along a-b, unclamped (verified) */
int collision_circle_vs_wall(WallSegment *wall, XzCircle *c, XzPoint *push, int end_caps);   /* 0x1a3498 */
int collision_push_out_of_walls(XzCircle *c, WallList *walls);   /* 0x1a35f8 */
void *collision_min_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data);   /* 0x1a37b0 */
int collision_line_test(RwV3d *from, RwV3d *to, RwV3d *out, float *fraction);   /* 0x1a37d0 */
int collision_kind_special(Actor *actor);   /* 0x1a3c48: 1 for kinds 9, 0x13 and 0x44 (verified) */
void collision_gather_wall_segments(Actor *actor, RwV3d *at, WallList *walls, float step, float reach);   /* 0x1a3d28 */
void collision_box_walls(Body *b);                    /* 0x1a5d60: a body callback (pre_cb / wall_callback; verified: its definition) */
int body_pair_push_vector(Body *a, Body *b, float *out_push, float *out_depth);   /* 0x1a3f60: nonzero when the two bodies overlap; *out_push gets the push direction (x, z) and *out_depth the penetration depth (verified: its definition) */
WallList *wall_list_init(WallList *walls);           /* 0x1a2998: returns walls (verified) */
void wall_list_clear(WallList *walls);               /* 0x1a29c8 */
void wall_list_add(WallList *walls, XzPoint *a, XzPoint *b);   /* 0x1a29d0 (arguments inferred from the call in collision_gather_wall_segments) */
int collision_segment_in_circle(XzPoint *a, XzPoint *b, XzPoint *c, float radius);   /* 0x1aa2e8 (arguments inferred) */
int collision_circle_rect_push(XzPoint *rect_centre, XzPoint *circle_centre, XzPoint *half, float radius, XzPoint *push, float *depth);   /* 0x1aa8f0: circle against an axis-aligned rectangle; the push direction and depth when they overlap (verified) */
int collision_circle_oriented_rect_push(XzPoint *circle_centre, XzPoint *rect_centre, XzPoint *axis_x, XzPoint *axis_z, XzPoint *half, float radius, XzPoint *push, float *depth);   /* 0x1aaaf8: as above for a rectangle turned to the axes (verified) */

/* A world triangle as the sweep's triangle callback receives it (collision_world_triangle_walls; layout open beyond these fields). */
typedef struct WorldTriangle {
    RwV3d normal;                /* +0x00 the triangle's vector (verified: the callback copies it as the hit) */
    RwV3d point;                 /* +0x0c a point on the triangle (RenderWare's collision triangle layout, inferred; line_clear_hit_cb copies it as a vector, verified) */
    int surface_index;           /* +0x18 the sector surface table entry picked for this triangle (inferred) */
    RwV3d *vertex[3];            /* +0x1c pointers to the three corners (verified) */
} WorldTriangle;

/* A world triangle prepared for the sphere test (layout verified from collision_triangle_sphere_test's loads):
 * each vector is 16 bytes (xyz and a pad word). */
typedef struct SphereTestTriangle {
    PaddedV3 corner[3];          /* +0x00 the three corners */
    PaddedV3 normal;             /* +0x30 the face normal (unit; inferred) */
    PaddedV3 edge_normal[3];     /* +0x40 per edge i (corner i-1 to corner i): the normal pointing out of the triangle in its plane (inferred) */
} SphereTestTriangle;
int collision_clip_polygon_band(PaddedV3 *vertices, int count, PaddedV3 *out, int *out_count, float low, float high);   /* 0x1a98d8: clips the closed polygon (16-byte vertices, height at +4) to low <= y <= high, writing the clipped vertices and their count; returns the count (verified) */
int collision_clip_polygon_band_alt(PaddedV3 *vertices, int count, float low, float high, RwV3d *a, RwV3d *b);   /* 0x1a9cd0: the band clip's other form, for a near-vertical triangle: the two points of the clipped edge (inferred from collision_world_triangle_walls) */
/* Sphere against a triangle: the sphere record has its centre at +0 and radius at +0x10 (a SpherePush). Writes the contact
 * normal (unit, from the nearest point of the triangle to the centre) and the penetration depth; 1 when they touch. */
int collision_triangle_sphere_test(SphereTestTriangle *tri, SpherePush *sphere, RwV3d *out_normal, float *out_depth);   /* 0x1aa418 (verified) */

/* Which side of the band low..high y is on: 0 below, 1 in it, 2 above. */
static __inline__ int band_side(float y, float low, float high)
{
    if (y < low)
        return 0;
    if (y > high)
        return 2;
    return 1;
}

/* o = v's x and z. */
static __inline__ void flat_of(XzPoint *o, RwV3d *v)
{
    float x = v->x;
    float z = v->z;

    o->x = x;
    o->z = z;
}

#endif
