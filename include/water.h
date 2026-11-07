/* water.h: water planes, segments, ripples and the water actor (kind 0x18).
 * Offsets are from the disassembly (verified) unless marked. */
#ifndef WATER_H
#define WATER_H
#include "rlh.h"
#include "maths.h"
#include "system.h"
#include "actor.h"
#include "camera.h"

#define KIND_WATER 0x18          /* the Water actor's kind (verified) */
#define WATER_GRID_SLOTS 64      /* ripple grids: 64 slots of 0xc0 bytes at 0x514040 (the port's world-rules.md; verified) */

/* One layer of a grid's mesh (0x1c bytes; verified from water_grid_create). */
typedef struct WaterLayer {
    int uv_mode;                 /* +0x00 1 fixed mid value, 2 normal plus scaled grid position (verified: water_ripple_mesh) */
    char unknown_04[0x08];
    float uv_scale;              /* +0x0c word 17 of the actor (verified: water_grid_create, water_ripple_mesh) */
    float *uvs;                  /* +0x10 (verified: water_grid_create) */
    char unknown_14[0x08];
} WaterLayer;

/* A water ripple grid (0xc0 bytes; offsets from water_grid_create 0x1e32d0,
 * verified; roles inferred where marked). */
typedef struct WaterGrid {
    int used;                    /* +0x00 slot in use (verified) */
    int shape;                   /* +0x04 1 cylinder, 2 or other a plane (verified) */
    int columns;                 /* +0x08 points along a row (verified) */
    int rows;                    /* +0x0c (verified) */
    char unknown_10[0x10];
    RwV3d normal;                /* +0x20 the plane's unit normal; the cylinder's centre (verified) */
    char unknown_2c[0x04];
    RwV3d corner_a;              /* +0x30 the first corner (verified) */
    char unknown_3c[0x04];
    RwV3d corner_b;              /* +0x40 (verified) */
    char unknown_4c[0x04];
    RwV3d corner_c;              /* +0x50 (verified) */
    char unknown_5c[0x04];
    float offset;                /* +0x60 the plane's offset d (verified: water_segment_test passes it on; the cylinder's meaning open) */
    int triangles;               /* +0x64 (verified) */
    int vertex_count;            /* +0x68 (verified) */
    float *positions;            /* +0x6c 16 bytes per point (verified) */
    float *heights;              /* +0x70 (inferred) */
    int layer_count;             /* +0x74 (verified) */
    WaterLayer *layers;          /* +0x78 (verified) */
    char unknown_7c[0x1c];
    int visible;                 /* +0x98 cleared by water_serialize when a down water loads (inferred role) */
    char unknown_9c[0x24];
} WaterGrid;

extern WaterGrid water_grids[WATER_GRID_SLOTS] AT(0x514040);

/* The Water actor's record (starts at actor +0x168; word N at 4N). */
typedef struct WaterData {
    char unknown_00[0x0c];
    int type;                    /* +0x0c word 3: 0x5f..0x62 (verified) */
    char unknown_10[0x54];
    int state;                   /* +0x64 word 25: 0 up, 1 going down, 2 down, 4 coming up (verified) */
    char unknown_68[0x0c];
    int hit_sound;               /* +0x74 word 29 (verified) */
    char unknown_78[0x08];
    int grid;                    /* +0x80 word 32: 1-based grid slot (verified) */
} WaterData;

#define WATER_DATA(actor) ((WaterData *)((char *)(actor) + 0x168))

float vec2_rotate_toward(RwV3d *v, RwV3d *target, float max_angle);   /* 0x1e1fb8: turns v about y toward target's direction by at most max_angle (radians), both flattened to xz and unit; returns the signed angle turned (sign of the cross product's y) (inferred) */
void vec_rotate_y_table(RwV3d *v, float angle);                        /* 0x1e2220: rotates v about y by an angle in radians through the sin/cos tables; y becomes 0 (verified) */
float water_plane_distance(RwV3d *normal, RwV3d *point, float offset); /* 0x1e22f8: normal . point + offset (verified) */
int water_plane_segment_hit(RwV3d *start, RwV3d *end, RwV3d *normal, RwV3d *hit, float offset);   /* 0x1e2330: 1 and the crossing in *hit when start->end crosses the plane; else FLT_MAX in *hit (verified) */
float segment_param(RwV3d *a, RwV3d *b, RwV3d *p);                     /* 0x1e2680: where p projects along a -> b, 0 for a segment shorter than 1e-3 (verified) */

void water_ripple_mesh(int grid_index, void *model);                  /* 0x1e2778: rewrites a grid model's texture coordinates (verified) */
int water_serialize(Actor *actor, int mode, char *buffer);             /* 0x1e51b0 */
int water_message(Actor *actor, Actor *sender, int message, int *data, int data2);   /* 0x1e69c0 */
int water_segment_test(Actor *water, RwV3d *from, RwV3d *to, RwV3d *hit);   /* 0x1e6bc0: 1 and the hit point when the segment meets the water */
void water_shot_ripple(Actor *water, RwV3d *point, float strength);    /* 0x1e6dc0 */
int water_cylinder_segment_hit(RwV3d *from, RwV3d *to, RwV3d *centre, RwV3d *hit, float offset);   /* 0x1e2510 */
int water_add_ripple(int grid_index, RwV3d *relative_position, float strength);   /* 0x1e4150 */
void *model_first_atomic(void *clump);                                 /* 0x1c1e08 */
void *RpGeometryLock(void *geometry, int mode);                        /* 0x21ef40 */
void RpGeometryUnlock(void *geometry);                                 /* 0x21dec0 */
int serialize_u32(void *field, char *buffer, int mode);
int serialize_actor_base(Actor *actor, char *buffer, int mode);
int actor_play_sound(int sound, Actor *actor, int a2, int a3, float f12, float f13);
RwV3d *actor_target_position(void *target);
void actor_delete(Actor *actor);

#endif
