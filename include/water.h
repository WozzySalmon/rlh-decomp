/* water.h: water planes, segments, ripples and the water actor (kind 0x18).
 * Offsets are from the disassembly (verified) unless marked. */
#ifndef WATER_H
#define WATER_H
#include "attach.h"   /* path_point_position */
#include "rlh.h"
#include "actor_kind.h"
#include "gameplay.h"
#include "maths.h"
#include "renderware.h"
#include "system.h"
#include "actor.h"
#include "camera.h"
#include "body.h"

#define WATER_GRID_SLOTS 64      /* ripple grids: 64 slots of 0xc0 bytes at 0x514040 (the port's world-rules.md; verified) */

/* One layer of a grid's mesh (0x1c bytes; verified from water_grid_create). */
typedef struct WaterLayer {
    int uv_mode;                 /* +0x00 1 fixed mid value, 2 normal plus scaled grid position (verified: water_ripple_mesh) */
    int draw_mode;               /* +0x04 2, 0 or 3 from water_init's layer_mode (verified store; role inferred) */
    unsigned char colour[4];     /* +0x08 the layer's colour bytes, from the water's word 13 or water_grid_create's colours (verified use) */
    float uv_scale;              /* +0x0c word 17 of the actor (verified: water_grid_create, water_ripple_mesh) */
    float *uvs;                  /* +0x10 (verified: water_grid_create) */
    void *texture;               /* +0x14 the bitmap slot the layer takes its texture from (verified use: water_grid_create) */
    int raster;                  /* +0x18 that texture's first word, the raster the draw binds (verified use: water_grid_create) */
} WaterLayer;

/* A water ripple grid (0xc0 bytes; offsets from water_grid_create 0x1e32d0,
 * verified; roles inferred where marked). */
typedef struct WaterGrid {
    int used;                    /* +0x00 slot in use (verified) */
    int shape;                   /* +0x04 1 cylinder, 2 or other a plane (verified) */
    int columns;                 /* +0x08 points along a row (verified) */
    int rows;                    /* +0x0c (verified) */
    RwV3d unknown_10;            /* +0x10 zeroed as a vector by water_grid_create; nothing reads it (verified: by name) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    RwV3d normal;                /* +0x20 the plane's unit normal; the cylinder's centre (verified) */
    char pad_2c[0x04];           /* +0x2c the vector's unused fourth word */
    RwV3d corner_a;              /* +0x30 the first corner (verified) */
    char pad_3c[0x04];           /* +0x3c the vector's unused fourth word */
    RwV3d corner_b;              /* +0x40 (verified) */
    char pad_4c[0x04];           /* +0x4c the vector's unused fourth word */
    RwV3d corner_c;              /* +0x50 (verified) */
    char pad_5c[0x04];           /* +0x5c the vector's unused fourth word */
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
    float level;                 /* +0x98 the water level, 1.0 up to 0.0 down (verified: water_update); water_serialize clears it when a down water loads */
    int at_rest;                 /* +0x9c 1 when every height is near zero (cleared by water_add_ripple, set by water_ripple_step) (verified) */
    int mesh_ready;              /* +0xa0 set once water_ripple_mesh has run (verified: water_ripple_step) */
    int sound_a;                 /* +0xa4 handle of the looping sound while not going down (verified: water_update) */
    int sound_b;                 /* +0xa8 handle of a second sound, stopped when the water is hidden (verified) */
    int sound_c;                 /* +0xac handle of the sound played when the water starts going down (verified) */
    float amplitude;             /* +0xb0 the largest clamped height of the last step, over amplitude_limit, at most 1 (verified: water_ripple_step) */
    Actor *owner;                /* +0xb4 the water actor (verified: water_surface_rebuild) */
    char pad_b8[0x08];           /* +0xb8 pads the slot to 0xc0 bytes (inferred) */
} WaterGrid;


extern WaterGrid water_grids[WATER_GRID_SLOTS] AT(0x514040);

/* Where the water is. An enum of its own: water_update loads it past a store to an int, and compares it signed, so
 * one value is negative (verified from its match; that value's name and number inferred). Its switch also has a
 * fifth case that does nothing, for a value over 50 (inferred: only a far value keeps GCC's compare tree). */
enum WaterState {
    WATER_STATE_NONE = -1,
    WATER_UP = 0,
    WATER_GOING_DOWN = 1,
    WATER_DOWN = 2,
    WATER_COMING_UP = 4,
    WATER_STATE_UNUSED = 100
};

/* The Water actor's record (starts at actor +0x168; word N at 4N). */
typedef struct WaterData {
    char unknown_00[0x0c];       /* words 0-2: nothing in the water code reads them (verified: by name) */
    int type;                    /* +0x0c word 3: 0x5f..0x62 (verified) */
    char unknown_10[0x04];       /* +0x10 word 4: nothing reads it (verified: by name) */
    float cylinder_height;       /* +0x14 word 5: height of the type 0x61 cylinder (verified: water_init) */
    float cylinder_radius;       /* +0x18 word 6: its radius (verified: water_init) */
    int columns;                 /* +0x1c word 7: grid points along a row, 2..64 (verified: water_init) */
    int rows;                    /* +0x20 word 8: grid rows, 2..64 (verified: water_init) */
    float amplitude_limit;       /* +0x24 word 9: the grid's amplitude_limit (verified: water_init) */
    float coupling;              /* +0x28 word 10: the grid's coupling (verified: water_init) */
    float damping;               /* +0x2c word 11: the grid's damping (verified: water_init) */
    float velocity_gain;         /* +0x30 word 12: the grid's velocity_gain (verified: water_init) */
    unsigned int colour;                /* +0x34 word 13: vertex colour, red in bits 16-23, green 8-15, blue 0-7 (verified: water_init) */
    int opacity;                 /* +0x38 word 14: alpha percent 0..100, clamped (verified: water_init) */
    int mode;                    /* +0x3c word 15: the draw mode; 3 is the vertex-alpha fade (verified: water_init, water_update) */
    int layer_mode;              /* +0x40 word 16: 0, 1 or else, mapped to 2, 0, 3 and stored at each layer's +0x04 (verified: water_init) */
    float uv_scale;              /* +0x44 word 17: the grid layers' uv_scale (verified: water_init) */
    float fade_width;            /* +0x48 word 18: width of the alpha fade (verified) */
    int corner_node;             /* +0x4c word 19: the path node whose links are the corners; -1 none (verified: water_init) */
    float fade_seconds;          /* +0x50 word 20: seconds the level takes to move; the grid's step is 1/(30 x this) (verified: water_init) */
    int trigger_a;               /* +0x54 word 21: down needs this set (verified) */
    int trigger_b;               /* +0x58 word 22: and this set (verified) */
    int trigger_c;               /* +0x5c word 23: and this clear (verified) */
    int trigger_out;             /* +0x60 word 24: set while the water is not up (verified) */
    enum WaterState state;       /* +0x64 word 25 (verified) */
    char unknown_68[0x04];       /* +0x68 word 26: nothing reads it (verified: by name) */
    int contact_flag;            /* +0x6c word 27: when 0, kind 7 actors do not touch the water (verified: water_contact) */
    int idle_sound;              /* +0x70 word 28: looped while the water is up (verified) */
    int hit_sound;               /* +0x74 word 29 (verified) */
    int contact_sound;           /* +0x78 word 30: played when something ripples the water (verified: water_contact) */
    int down_sound;              /* +0x7c word 31: played when it starts going down (verified) */
    int grid;                    /* +0x80 word 32: 1-based grid slot (verified) */
} WaterData;

#define WATER_DATA(actor) ((WaterData *)((char *)(actor) + 0x168))

float vec2_rotate_toward(RwV3d *v, RwV3d *target, float max_angle);   /* 0x1e1fb8: turns v about y toward target's direction by at most max_angle (radians), both flattened to xz and unit; returns the signed angle turned (sign of the cross product's y) (inferred) */
float water_plane_distance(RwV3d *normal, RwV3d *point, float offset); /* 0x1e22f8: normal . point + offset (verified) */
int water_plane_segment_hit(RwV3d *start, RwV3d *end, RwV3d *normal, RwV3d *hit, float offset);   /* 0x1e2330: 1 and the crossing in *hit when start->end crosses the plane; else FLT_MAX in *hit (verified) */
float segment_param(RwV3d *a, RwV3d *b, RwV3d *p);                     /* 0x1e2680: where p projects along a -> b, 0 for a segment shorter than 1e-3 (verified) */

void water_ripple_mesh(int grid_index, void *model);                  /* 0x1e2778: rewrites a grid model's texture coordinates (verified) */
int water_serialize(Actor *actor, int mode, char *buffer);             /* 0x1e51b0 */
int water_message(Actor *actor, Actor *sender, int message, int *data, int data2);   /* 0x1e69c0 */
int water_segment_test(Actor *water, RwV3d *from, RwV3d *to, RwV3d *hit);   /* 0x1e6bc0: 1 and the hit point when the segment meets the water */
void water_shot_ripple(Actor *water, RwV3d *point, float strength);    /* 0x1e6dc0 */
int water_cylinder_segment_hit(RwV3d *from, RwV3d *to, RwV3d *centre, RwV3d *hit, float offset);   /* 0x1e2510: the segment's first crossing of the upright cylinder of radius `offset` about centre (x, z only); the point goes to *hit; 1 when it lies within the segment, else 0 (verified) */
extern float water_no_hit_value AT_ABS(0x410934);   /* written to all three of *hit by water_cylinder_segment_hit when the line misses the cylinder (verified use; value open) */
void water_add_ripple(int grid_index, RwV3d *relative_position, float strength);   /* 0x1e4150 */
int water_grid_create(int shape, RwV3d *a, RwV3d *b, RwV3d *c, int columns, int rows, float amplitude_limit, float coupling, float damping, float velocity_gain, int layer_count, int *uv_modes, int *layer_word_4, int *textures, unsigned char *colours, float *uv_scales, Actor *owner);   /* 0x1e32d0: makes a ripple grid in the first free slot and returns its 1-based slot, 0 when none is free or it fails (args from water_init and the stores; roles inferred) */
void water_init(Actor *actor);                                         /* 0x1e5260: builds the water's ripple grid from its record and corner nodes (verified) */
void water_corner_points(int node_index, RwV3d *a, RwV3d *b, RwV3d *c);   /* 0x1e50f8: copies the positions of a path node, its first link and that link's first link not back to the node into *a, *b and *c (inferred from the loads) */
void water_delete(Actor *actor);                                       /* 0x1e68d0: destroys the clump and geometry, stops both sounds and frees the grid (verified) */
void water_free(Actor *actor);                                         /* 0x1e6b18: destroys the clump, geometry and material and frees all grids (verified) */
void water_grid_free(int grid_index);                                  /* 0x1e3fe8: frees the buffers of grid slot grid_index (1-based) and marks it unused (verified) */
void water_grids_free_all(void);                                       /* 0x1e4630: frees all 64 grids and clears the initialised flag (verified) */
void water_grids_init(void);                                           /* 0x1e4678: once only, clears the 0x3000-byte grid table (verified) */

/* water_update / water_contact */
void water_update(Actor *actor);                                        /* 0x1e57d8 */
void water_ripple_step(int grid_index, void *model, int flag, int mode);   /* 0x1e46d0 (args inferred from water_update) */
float RwV3dLength(RwV3d *v);                                           /* 0x23f438 */
void collision_sheet_walls(Body *b);                                   /* 0x1a60d8 */

void water_contact(Actor *water, Actor *other);                       /* 0x1e5f88 */
RwV3d *body_offset_position(RwV3d *out, Actor *actor);
void actor_move_body(Actor *actor, RwV3d *to);                         /* 0x1941e0 */

/* water_surface_rebuild / water_ripple_step / water_add_ripple (helper big24) */
void water_surface_rebuild(int grid_index, void *model);              /* 0x1e2a70: rebuilds a grid model's vertex normals and texture coordinates from the heights (verified) */

#endif
