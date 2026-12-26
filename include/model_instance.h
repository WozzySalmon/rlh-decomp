/* model_instance.h: the PS2 atomic pipeline's per-model instance record,
 * which model_instance_setup fills each frame it draws, and the globals it
 * reads. Offsets are from the disassembly (verified); roles inferred. */
#ifndef MODEL_INSTANCE_H
#define MODEL_INSTANCE_H
#include "rlh.h"
#include "renderware.h"
#include "maths.h"

/* The data the instance cache holds for a mesh (only what is compared). */
typedef struct MeshInstanceData {
    char res_entry[0x18];        /* +0x00 RenderWare's resource entry header (inferred: LightInstance's entry) */
    int uses;                    /* +0x18 = PacketBuffer.uses (inferred) */
    int register_count;          /* +0x1c = PacketBuffer.count (inferred) */
    char *packet;                /* +0x20 = LightPacketHeader.data (inferred) */
    int vertex_count;            /* +0x24 = LightPacketHeader.count (inferred) */
    unsigned int packed;         /* +0x28 the packed change word last drawn with (verified use) */
    char unknown_2c[0x04];       /* +0x2c nothing uses it by name; its meaning is open */
    int batch_size;              /* +0x30 = LightPacketHeader.batch_size (inferred) */
    char unknown_34[0x08];       /* +0x34 nothing uses it by name; its meaning is open */
    int start_morph_target;      /* +0x3c the atomic's start_morph_target when last drawn (verified use) */
    int end_morph_target;        /* +0x40 the atomic's end_morph_target when last drawn (verified use) */
} MeshInstanceData;

typedef struct MeshInstanceCache {
    int count;                   /* +0x00 how many mesh entries the cache holds (inferred: RenderWare's mesh instance
                                  * cache; set to 1 for the light node's) */
    MeshInstanceData *data;      /* +0x04 0 until built (verified use) */
} MeshInstanceCache;

/* The record model_instance_setup is given (a0). */
typedef struct ModelInstance {
    char unknown_00[0x04];       /* +0x00 nothing reads it (verified: by name) */
    char *shared_record;         /* +0x04 the shared mesh / texture record the node renderers read (verified uses; role inferred) */
    RpAtomic *atomic;            /* +0x08 (verified) */
    MeshHeader *mesh;            /* +0x0c the atomic's geometry's mesh header (verified) */
    MeshInstanceCache *cache;    /* +0x10 (verified) */
    unsigned int flags;          /* +0x14 1 cleared; 2, 4, 8 note what changed since the last draw (verified use, roles inferred) */
    unsigned int packed;         /* +0x18 mesh serial_num | (geometry flags & 0x9f) << 16 | morph count << 24 (verified) */
    float scale;                 /* +0x1c atomic morph_recip_time * morph_position when the geometry has several morph targets (verified) */
    int morph_count;             /* +0x20 (verified) */
    char unknown_24[0x04];       /* +0x24 nothing reads it (verified: by name) */
    unsigned char draw_flags;    /* +0x28 (verified use, roles open) */
    unsigned char draw_type;     /* +0x29 1 to 4, from the mesh flags (verified) */
    unsigned char bit6;          /* +0x2a geometry flags bit 6 (verified) */
    unsigned char texture_index; /* +0x2b packed texture index used to pick the DMA reference
                                  * (verified use: the node renderers) */
    char *mesh_record;           /* +0x2c the mesh record whose +4 is the vertex count and +8 the name word; also
                                  * the first argument of rw_skin_gather_vertex_weights (verified uses) */
} ModelInstance;

/* Offsets of the pipeline's plugin data in an atomic and in a geometry
 * (set at startup; verified as offsets by model_instance_setup). */
extern int atomic_instance_offset AT(0x410dd0);
extern int geometry_instance_offset AT(0x410dcc);
/* The current RwCamera (verified: its view matrix at +0x20 is multiplied in). */
extern char *render_camera AT_ABS(0x3dd000);
/* Offset of the camera's frustum planes' block (the six planes, 0x14 bytes each, start 0x60 into it; inferred). */
extern int camera_frustum_offset AT(0x410fa4);
/* The draw flags every instance starts from (a byte; verified use, role open). */
extern unsigned char instance_base_draw_flags AT(0x410fd4);

void **rwsky_mesh_instance_cache_ensure_size(void *base, int size);   /* 0x22ae40: the export's name; returns the cache slot at base (verified use: model_instance_setup reads its first word) */
int model_instance_setup(ModelInstance *instance, RwMatrix **matrix_out);   /* 0x152278 */
int fx_instance_setup(ModelInstance *instance, RwMatrix **matrix_out);      /* 0x17f518: the effects pipeline's version (it sets two render states first and applies no world lights) */
void atomic_apply_world_lights(int unused0, RpAtomic *atomic, int unused2);   /* 0x1521a0 */

/* The atomic's instance words as one record: the original builds the base
 * (atomic + 0x4c) once and reads all three fields off it (verified). */
typedef struct AtomicInstanceWords {
    unsigned int flags;          /* atomic->instance_flags */
    short a;                     /* atomic->start_morph_target */
    short b;                     /* atomic->end_morph_target */
} AtomicInstanceWords;

/* The mesh cache's change record as this function walks it: the original
 * builds the record's +0x18 base once and reads the fields off it (verified;
 * the header's MeshInstanceData names the same fields at its own offsets). */
typedef struct MeshChangeRecord {
    char unknown_18[0x10];       /* record +0x18..+0x27: the packet pointer, vertex count and RenderWare's words; not
                                  * read here (inferred) */
    unsigned int packed;         /* record +0x28 */
    char unknown_2c[0x10];       /* record +0x2c..+0x3b: batch size and RenderWare's words; not read here (inferred) */
    int start_morph_target;      /* record +0x3c the atomic's start_morph_target when last drawn (verified use) */
    int end_morph_target;        /* record +0x40 the atomic's end_morph_target when last drawn (verified use) */
} MeshChangeRecord;

#endif
