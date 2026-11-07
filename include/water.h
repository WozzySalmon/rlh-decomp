/* water.h: water planes, segments, ripples and the water actor (kind 0x18).
 * Offsets are from the disassembly (verified) unless marked. */
#ifndef WATER_H
#define WATER_H
#include "rlh.h"
#include "maths.h"
#include "system.h"
#include "actor.h"
#include "camera.h"
#include "body.h"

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
    /* water_ripple_step / water_add_ripple / water_surface_rebuild */
    float amplitude_limit;       /* +0x7c heights are clamped to +-this to find the amplitude, which is then divided by it when over 1e-6 (verified: water_ripple_step) */
    float coupling;              /* +0x80 how strongly a point pulls its neighbours (verified) */
    float damping;               /* +0x84 heights are scaled by 1 - this each step (verified) */
    float velocity_gain;         /* +0x88 share of the acceleration added to the height directly (verified) */
    float *accel;                /* +0x8c one float per point, rebuilt each step (verified) */
    float *velocity;             /* +0x90 one float per point (verified) */
    float step;                 /* +0x94 added to / taken from the level each update while it moves (verified: water_update) */
    int visible;                 /* +0x98 cleared by water_serialize when a down water loads (inferred role) */
    int at_rest;                 /* +0x9c 1 when every height is near zero (cleared by water_add_ripple, set by water_ripple_step) (verified) */
    int mesh_ready;              /* +0xa0 set once water_ripple_mesh has run (verified: water_ripple_step) */
    int sound_a;                 /* +0xa4 handle of the looping sound while not going down (verified: water_update) */
    int sound_b;                 /* +0xa8 handle of a second sound, stopped when the water is hidden (verified) */
    int sound_c;                 /* +0xac handle of the sound played when the water starts going down (verified) */
    float amplitude;             /* +0xb0 the largest clamped height of the last step, over amplitude_limit, at most 1 (verified: water_ripple_step) */
    Actor *owner;                /* +0xb4 the water actor (verified: water_surface_rebuild) */
    char unknown_b8[0x08];
} WaterGrid;

/* +0x98 holds a float, the water's level 1.0 up to 0.0 down (verified: water_update); the field above is typed int. */
#define WATER_GRID_LEVEL(g) (*(float *)&(g)->visible)

extern WaterGrid water_grids[WATER_GRID_SLOTS] AT(0x514040);

/* The Water actor's record (starts at actor +0x168; word N at 4N). */
typedef struct WaterData {
    char unknown_00[0x0c];
    int type;                    /* +0x0c word 3: 0x5f..0x62 (verified) */
    char unknown_10[0x2c];
    int mode;                    /* +0x3c word 15: 3 uses the vertex-alpha fade (verified: water_update) */
    char unknown_40[0x08];
    float fade_width;            /* +0x48 word 18: width of the alpha fade (verified) */
    char unknown_4c[0x08];
    int trigger_a;               /* +0x54 word 21: down needs this set (verified) */
    int trigger_b;               /* +0x58 word 22: and this set (verified) */
    int trigger_c;               /* +0x5c word 23: and this clear (verified) */
    int trigger_out;             /* +0x60 word 24: set while the water is not up (verified) */
    int state;                   /* +0x64 word 25: 0 up, 1 going down, 2 down, 4 coming up (verified) */
    char unknown_68[0x04];
    int contact_flag;            /* +0x6c word 27: when 0, kind 7 actors do not touch the water (verified: water_contact) */
    int idle_sound;              /* +0x70 word 28: looped while the water is up (verified) */
    int hit_sound;               /* +0x74 word 29 (verified) */
    int contact_sound;           /* +0x78 word 30: played when something ripples the water (verified: water_contact) */
    int down_sound;              /* +0x7c word 31: played when it starts going down (verified) */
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

/* water_update / water_contact */
void water_update(Actor *actor);                                        /* 0x1e57d8 */
void water_ripple_step(int grid_index, void *model, int flag, int mode);   /* 0x1e46d0 (args inferred from water_update) */
float RwV3dLength(RwV3d *v);                                           /* 0x23f438 */
void actor_sound_stop(int handle, float fade);                         /* 0x195138 */
float rand_float_range(float low, float high);                         /* 0x1cf700 */
int trigger_get(int n);                                                /* 0x192fd0 */
void trigger_set(int n, int value);                                    /* 0x193000 */
RwV3d *path_point_position(void *attach);                              /* 0x192970 */
void body_place_from_matrix(Body *b);                                  /* 0x1a5c28 */
void collision_sheet_walls(Body *b);                                   /* 0x1a60d8 */

void water_contact(Actor *water, Actor *other);                       /* 0x1e5f88 */
void body_offset_position(RwV3d *out, Actor *actor);                   /* 0x194198 */
void actor_move_body(Actor *actor, RwV3d *to);                         /* 0x1941e0 */
RwV3d *actor_target_position(void *target);
float body_radius(Actor *actor);                                       /* 0x1a2a18 */
int actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);   /* 0x18fc40 */
RwV3d *vec3_bounce_off_plane(RwV3d *out, RwV3d *normal, RwV3d *v, float k);   /* 0x1b9778 */

/* water_surface_rebuild / water_ripple_step / water_add_ripple (helper big24) */
void water_surface_rebuild(int grid_index, void *model);              /* 0x1e2a70: rebuilds a grid model's vertex normals and texture coordinates from the heights (verified) */

#endif
