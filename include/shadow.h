/* shadow.h: the table of actors that cast a spawned shadow. Offsets are
 * from the disassembly (verified) unless marked. */
#ifndef SHADOW_H
#define SHADOW_H
#include "rlh.h"
#include "actor.h"

#define SHADOW_SLOTS 100        /* the table has 100 entries; shadow_add_spawned fills 75 to 99 (verified) */
#define SHADOW_SPAWNED_FIRST 75

typedef struct ShadowSlot {     /* 0x10 bytes */
    Actor *actor;                /* +0x00 the casting actor, 0 free */
    Actor *light;                /* +0x04 the light actor the projected shadow follows, 0 none (verified: shadow_draw_projected) */
    float weight;                /* +0x08 that light's weight: 1.0 when first taken, else its distance / 5.0 at the switch (verified: shadow_draw_projected; a weight above 1.0 is held to 1.0 there) */
    unsigned short serial;       /* +0x0c the actor's serial when added (Actor.serial, low half) (verified) */
    unsigned char shadow;        /* +0x0e the actor record's shadow byte (the byte at actor +0x1a0) (verified) */
    char pad_0f;                 /* +0x0f pads the slot to 0x10 bytes (inferred) */
} ShadowSlot;
extern ShadowSlot shadow_slots[SHADOW_SLOTS] AT(0x2dae40);

/* Kinds 5 to 7 (player, NPCs, creatures; inferred) carry a shadow word at
 * actor +0x1a0; shadow_add_spawned reads it as a word and a byte. */
typedef struct ShadowCaster {
    Actor actor;
    char unknown_168[0x38];      /* +0x168 the kind's data words 0-13; this view reads only +0x1a0 (verified) */
    int shadow;                  /* +0x1a0 nonzero: casts a spawned shadow (verified) */
} ShadowCaster;

void shadow_add_spawned(Actor *actor);   /* 0x153190 */

#include "renderware.h"

/* The state of the projected shadows, at 0x2dadc0 (inferred from the
 * shadow code's uses; the render targets are made by shadow_create_render_targets). */
typedef struct ShadowState {
    void *target_a;              /* +0x00 the first render target, 128 x 128 (inferred) */
    char unknown_04[0x04];       /* +0x04 nothing reads or writes it (verified: by name) */
    void *target_b;              /* +0x08 the second, 64 x 64 (inferred) */
    void *target_c;              /* +0x0c the third, 64 x 64 (inferred) */
    RwCamera *camera;            /* +0x10 the shadow camera (verified) */
    char pad_14[0x0c];           /* +0x14 brings the matrix to a 16-byte boundary (inferred) */
    RwMatrix projection;         /* +0x20 the projection matrix the camera passes set (verified: shadow_render_actor_silhouette builds it) */
    RwV3d caster_position;       /* +0x60 the caster's position (verified) */
    RwV3d look_at;               /* +0x6c `at` of the shadow camera's frame (verified: shadow_camera_look_along) */
    float strength;              /* +0x78 the shadow's strength, 0 to 135, uploaded with `at` (verified: shadow_receivers_instance) */
} ShadowState;
extern ShadowState shadow_state AT(0x2dadc0);

/* One gathered receiving triangle, 0x30 bytes (verified: shadow_receivers_instance copies its first 9 floats). */
typedef struct ShadowTriangle {
    float position[9];           /* +0x00 three vertex positions */
    char pad_24[0x0c];           /* +0x24 pads the record to 0x30 bytes; only the 9 floats are written and read
                                  * (verified) */
} ShadowTriangle;
extern ShadowTriangle shadow_triangles[] AT(0x2cedc0);

/* What the pipeline hands the instance callback: a pointer to a record whose
 * first word points at a record with a count at +4 (verified), and the vertex
 * buffer at +8. */
typedef struct ShadowInstanceCount { int unknown_00;                 /* +0x00 nothing reads it (verified: by name); the count follows */unsigned int count; } ShadowInstanceCount;
typedef struct ShadowInstanceData { ShadowInstanceCount *counts; } ShadowInstanceData;
typedef struct ShadowInstance {
    ShadowInstanceData *data;    /* +0x00 (verified) */
    char unknown_04[0x04];       /* +0x04 nothing reads it (verified: by name) */
    float *vertices;             /* +0x08 where the triangle positions go (verified) */
} ShadowInstance;

/* The 16 bytes uploaded after the projection: `at` and a strength word. */
typedef struct ShadowUpload { RwV3d at; unsigned int strength; } ShadowUpload;
extern ShadowUpload shadow_upload AT(0x413300);
/* A switch of a type of its own, not an int (verified: shadow_receivers_instance reads it before the int stores ahead
 * of it, which GCC does only for another type; the names are ours). */
typedef enum ShadowSwitch { SHADOW_OFF, SHADOW_ON } ShadowSwitch;
extern ShadowSwitch shadow_strength_fixed AT(0x40f9a0);   /* on: the uploaded strength is 0x200 (inferred) */
extern unsigned long long *dma_cursor AT(0x410e94);   /* where the next 128-bit packet word goes; 0 none (verified use) */
extern unsigned int shadow_projected_count AT(0x40f988);   /* triangles gathered; its low half is the count drawn (verified: shadow_blend_projected) */
extern int sector_receiver_plugin_offset AT(0x4110b0);   /* added to a world sector's address, the game's receiver list sits there (verified: shadow_project_onto_world reads it; what sets it is open) */
extern void *shadow_pipeline AT(0x40f9a4);         /* the projected shadow's pipeline (inferred) */
extern RwMatrix shadow_blend_matrix AT(0x4132c0);  /* identity, rebuilt by every shadow_blend_projected (verified) */
extern int shadow_initialised AT(0x40f984);        /* shadow_draw_all made its targets (inferred) */
extern int shadow_drawing AT(0x40f990);            /* 1 while shadow_draw_all runs; atomic_apply_world_lights does nothing then (verified) */
extern int shadow_count_reset AT(0x40f98c);        /* shadow_draw_all clears it at its start (open) */
extern unsigned int shadow_clear_colour[3] AT(0x40f980);   /* 12 bytes the silhouette pass clears the camera with (open) */
extern unsigned char shadow_border_vertices[] AT(0x413150);   /* the five-vertex border template (inferred: shadow_im2d_vertices_init) */

/* The immediate-mode vertex shadow_draw_im2d_quad fills: 0x40 bytes. */
typedef struct ShadowQuadVertex {
    RwV3d position;              /* +0x00 (verified) */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    float u, v;                  /* +0x10 (verified) */
    float rhw;                   /* +0x18 (verified) */
    char pad_1c[0x04];           /* +0x1c pads before the colour (inferred: RenderWare's PS2 2D vertex) */
    float colour[4];             /* +0x20 all 255.0 (verified) */
    char unknown_30[0x10];       /* +0x30 16 bytes shadow_draw_im2d_quad does not write (verified) */
} ShadowQuadVertex;

/* A border vertex as shadow_im2d_vertex_set writes it (the size is open; 0x24 inferred). */
typedef struct ShadowBorderVertex {
    RwV3d position;              /* +0x00 (verified) */
    unsigned char colour[4];     /* +0x0c the colour word's bytes 2, 1, 0, 3 (verified) */
    RwV3d normal;                /* +0x10 the vertex normal, not written here (inferred: Im3DVertex, the same 0x24
                                  * bytes) */
    float u;                     /* +0x1c (verified) */
    float v;                     /* +0x20 (verified) */
} ShadowBorderVertex;

/* The blob's own data at 0x3bc780: two words copied from the `circle` slot's texture when it changes, then
 * the six vertices it draws (verified offsets from shadow_draw_blob's words; what reads the two words back is
 * open). */
typedef struct ShadowBlob {
    void *texture_first;         /* +0x00 the texture's first word, copied with it (open) */
    void *texture;               /* +0x04 the texture the two words hold (open) */
    ShadowBorderVertex vertices[6];   /* +0x08 the square as two triangles, 0x24 bytes each (verified) */
} ShadowBlob;
extern ShadowBlob shadow_blob AT_ABS(0x3bc780);

int shadow_draw_im2d_quad(float x0, float y0, float x1, float y1, float z, float rhw, float uv);   /* 0x153200 */
void shadow_create_render_targets(void);         /* 0x1532e8 */
void shadow_camera_create(void);                 /* 0x1533b0 */
extern Ps2ClusterDef shadow_cluster_xyz AT(0x413310);       /* copies of the library's xyz, uv and rgba clusters (a second xyz at 0x413340) made by shadow_pipeline_create; their flags get (flags & ~0x2000) | 0xd (verified) */
extern Ps2ClusterDef shadow_cluster_uv AT(0x413320);
extern Ps2ClusterDef shadow_cluster_rgba AT(0x413330);
extern Ps2ClusterDef shadow_cluster_xyz_b AT(0x413340);
extern char shadow_pipeline_table[] AT(0x2db4c0);           /* data handed to the pipeline node as its second private word; size and layout open (verified: only the address is used) */
int shadow_pipeline_create(void);                /* 0x155308: 1 on success, 0 on failure (verified) */
void shadow_im2d_vertices_init(void);            /* 0x153438 */
void shadow_camera_set_range(float range);       /* 0x1534b0 */
void shadow_camera_look_along(RwV3d *from, RwV3d *to);   /* 0x153518 */
void shadow_camera_set_origin(RwV3d *point);     /* 0x153660 */
void shadow_draw_texture_border(void);           /* 0x153730 */
void shadow_render_blur_pass_first(void);        /* 0x1537d8 */
void shadow_render_blur_pass_second(void);       /* 0x153908 */
void shadow_render_actor_silhouette(Actor *actor);   /* 0x153a68 */
void shadow_draw_projected(Actor *actor, int slot);  /* 0x153ca8 */
int shadow_draw_blob(Actor *actor);              /* 0x154530: 0 when it gives up, 1 when it draws (verified) */
void shadow_im2d_vertex_set(ShadowBorderVertex *vertex, unsigned int colour, float u, float v, float x, float y, float z);   /* 0x1544d0 */
void shadow_draw_all(void);                      /* 0x1549b0 */
void shadow_project_onto_world(void *world, float *planes);   /* 0x154c20: gathers the world's triangles inside the box `planes` points at (an RwBBox's six floats) into shadow_triangles (inferred: it walks the world's sectors and copies 0x30-byte triangle records; the count goes to shadow_projected_count) */
int shadow_receivers_instance(ShadowInstance *instance);   /* 0x155080 */
void shadow_blend_projected(void);               /* 0x155570 */

#endif
