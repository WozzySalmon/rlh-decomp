/* model.h: model instances, skinned atomics and the helper atomics of a
 * clump (src/model_*, anim_model_instance, anim_clone_skin_cb). Addresses
 * from the disassembly (verified); roles inferred unless marked. */
#ifndef MODEL_H
#define MODEL_H
#include "rlh.h"
#include "anim.h"
#include "renderware.h"

/* The 0xc0-byte model record of group n (anim.h: ModelRecord, model_records[n]),
 * written from model_groups, which sits 0x40 into it: this form is what the
 * code was compiled from (verified: &model_records[n] builds a different address constant). */
#define MODEL_RECORD(n) ((void *)((char *)model_groups + (n) * 0xc0 - 0x40))

/* RenderWare atomic field offsets used here (verified from the loads):
 * +0x02 byte of flags (bit 2 render, bit 0 collision), +0x04 the frame,
 * +0x18 the geometry. Geometry: +0x10 triangle count, +0x14 vertex count,
 * +0x20 the material list's array, +0x2c triangles, +0x34 the first
 * texture coordinates, +0x68 the morph targets (each: +0x14 vertices,
 * +0x18 normals). */
#define ATOMIC_FLAGS(atomic)    (((unsigned char *)(atomic))[2])
#define ATOMIC_FRAME(atomic)    (*(void **)((char *)(atomic) + 0x04))
#define ATOMIC_GEOMETRY(atomic) (*(void **)((char *)(atomic) + 0x18))
#define ATOMIC_COLLISION 0x1
#define ATOMIC_RENDER    0x4

/* Callbacks of RpClumpForAllAtomics the export doesn't name (verified). */
void *model_find_skin_cb(void *atomic, void **out);       /* 0x1c1d58: stores the atomic's skin in *out (0 too); stops at the first atomic with one */
void *model_first_atomic_cb(void *atomic, void **out) AT(0x1c1dd8);   /* stores the first atomic that has geometry and is rendered; stops there */
void *model_find_geometry(void *clump);                   /* 0x1c1e88 */
void *model_find_geometry_cb(void *atomic, int *best) AT(0x1c1e40);   /* a separate routine the export merged (verified): keeps in best[0] the rendered atomic with the most vertices so far (best[1]) */

/* Atomic callback data of model_helper_box_from_clump: the box and whether it is still empty. */
typedef struct HelperBoxData {
    RwBBox *box;                 /* +0x00 (verified) */
    int empty;                   /* +0x04 1 until the first helper atomic starts the box (verified) */
} HelperBoxData;

void *model_morph_targets_cb(void *atomic, int *max) AT(0x1be540);   /* RpClumpForAllAtomics callback in the export's range of model_tables_init (not written): keeps in *max the largest morph-target count (geometry +0x18) seen; returns the atomic (verified from the words) */
void model_tables_init(void);                           /* 0x1be4f8 */
int model_clump_max_morph_targets(void *clump);         /* 0x1be560 */
int model_box_from_atomics(void *clump, RwBBox *box);       /* 0x1be7a0: the box of the clump's helper atomics with its root frame set to identity meanwhile; 1 when there was one (inferred) */
int model_read_bounds_chunk(void *stream, RwBBox *box);   /* 0x1a0a38: reads a bounds chunk (24 bytes) from a stream into *box; 1 when it was there (inferred) */
void model_group_measure(ModelRecord *record, void *stream, float scale);   /* 0x1be888 */
int model_is_helper_atomic(void *atomic, RwBBox *out);                  /* 0x1be590: the atomic's world box in *out; 0 for a pure green (0,255,0) first material, none or no vertices */
void *model_helper_atomic_add_to_box(void *atomic, HelperBoxData *data);   /* 0x1be6b0 */
int model_helper_box_from_clump(void *clump, RwBBox *box);              /* 0x1be720: 1 when a helper atomic was found; item.h declares it void with a float pointer */
void *anim_clone_skin_cb(void *atomic, AnimState *anim);                /* 0x1c1968 */
void *model_find_skin(void *clump);                                     /* 0x1c1da0 */
void *model_first_atomic(void *clump);   /* 0x1c1e08 */
void *model_create_mesh_clump(int vertex_count, float *positions, int triangle_count, short *indices, float *uvs, int texture, unsigned long colour, int one, int zero);   /* 0x1c2000: a clump of one atomic from the mesh (args from water_grid_create; roles inferred) */
void *model_first_material(void *clump);   /* 0x1c2570: the clump's first material (inferred from its use as a gib's material) */
int model_mesh_arrays(void *clump, void **geometry, int *vertex_count, void **vertices, void **normals,
                      int *triangle_count, void **triangles, void **tex_coords, void **matrix, int find_geometry);   /* 0x1c1ec8 */
void *model_instance_copy(void *to, void *from);                       /* 0x1c2c38: a 0xc0-byte model record */
void model_share_texture(void *a_clump, void *b_clump);                  /* 0x1c25c8 (args from vermin_state_orbit: the owner's clump, then the vermin's; roles open) */
char *model_name_get(void *object);                   /* 0x1d33c0 */

void *model_nth_atomic_cb(void *atomic, int *search) AT(0x1709b0);   /* RpClumpForAllAtomics callback in the export's range of movie_finish_trigger (not written): for a rendered atomic with geometry, when search[1] == search[0] stores it in search[2] and stops, else counts it in search[1] (verified from the words) */
void *model_atomic_at(void *clump, int index);   /* 0x170a00: the Nth rendered atomic of the clump, or 0 (verified) */
void model_set_alpha(void *model, float alpha);   /* 0x1c2720 (arg types inferred from wave_draw) */
void model_render(RwMatrix *matrix, void *model, int a2);   /* 0x1cfe18 (args inferred from wave_draw) */

void model_set_colour(void *model, unsigned int colour);   /* 0x1c2790 (arg types inferred from wave_draw) */

#endif
