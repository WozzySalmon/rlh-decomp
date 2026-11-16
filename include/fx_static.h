/* fx_static.h: the growth effect's registered instances (biogrowth): up to 20 records of 0x7c bytes at 0x313318, 0x313cc8 counts them. Offsets from the disassembly (verified); roles from the port's biogrowth.md (inferred). */
#ifndef FX_STATIC_H
#define FX_STATIC_H
#include "rlh.h"
#include "renderware.h"

typedef struct FxStaticInstance {
    float amplitude;             /* +0x00 the ripple's amplitude (growth word 18; verified use: the draw's packet, role from the port's biogrowth notes) */
    float wave_x;                /* +0x04 the ripple's frequency along x (growth word 12; verified use, role inferred) */
    float wave_y;                /* +0x08 (growth word 13) */
    float wave_z;                /* +0x0c (growth word 14) */
    RwV3d phase_start;           /* +0x10 the ripple's starting phases (growth words 9-11); registering copies them to +0x5c (verified use) */
    float step_x;                /* +0x1c added to phase_x at each draw (the model's growth word 15; verified use, role from the port's biogrowth notes) */
    float step_y;                /* +0x20 */
    float step_z;                /* +0x24 */
    int *gloss_texture;          /* +0x28 the gloss pass's texture (the model's growth word 19); its first word is the raster the draw binds (verified use, role inferred) */
    float gloss_weight;          /* +0x2c the gloss colour's scale (growth word 20), carried in a row of the draw's matrix (verified use, role inferred) */
    float gloss_offset_start_x;  /* +0x30 the gloss lookup's starting offset x (growth word 23); registering copies it to +0x68 and leaves +0x6c 0 (verified use) */
    float gloss_turn;            /* +0x34 the gloss offset's turn at each draw, in radians (growth word 24; verified use) */
    float gloss_bias_x;          /* +0x38 the gloss lookup's bias, x (growth word 21; verified use, role inferred) */
    float gloss_bias_y;          /* +0x3c (growth word 22) */
    int *mask_texture;           /* +0x40 the mask pass's texture (growth word 25); its first word is the raster (verified use, role inferred) */
    int *highlight_texture;      /* +0x44 the highlight pass's texture (growth word 26); its first word is the raster (verified use, role inferred) */
    float highlight_weight;      /* +0x48 the highlight colour's scale (growth word 27), carried in a row of the draw's matrix (verified use, role inferred) */
    float highlight_offset_start_x;  /* +0x4c the highlight lookup's starting offset x (growth word 30); registering copies it to +0x70 and leaves +0x74 0 (verified use) */
    float highlight_turn;        /* +0x50 the highlight offset's turn at each draw, in radians (growth word 31; verified use) */
    float highlight_bias_x;      /* +0x54 the highlight lookup's bias, x (growth word 28; verified use, role inferred) */
    float highlight_bias_y;      /* +0x58 (growth word 29) */
    float phase_x;               /* +0x5c the ripple's first phase, kept below 4 (starts at growth word 9; verified) */
    float phase_y;               /* +0x60 */
    float phase_z;               /* +0x64 */
    float gloss_offset_x;        /* +0x68 the gloss offset the draws turn (starts at growth word 23; verified) */
    float gloss_offset_y;        /* +0x6c */
    float highlight_offset_x;    /* +0x70 the highlight offset the draws turn (starts at growth word 30; verified) */
    float highlight_offset_y;    /* +0x74 */
    void *key;                   /* +0x78 the atomic the record belongs to (verified: fx_static_find_instance) */
} FxStaticInstance;
extern FxStaticInstance fx_static_instances[20] AT(0x313318);
extern int fx_static_count AT(0x313cc8);

FxStaticInstance *fx_static_find_instance(void *key);   /* 0x181790: the record keyed by key, 0 when none */

/* Batch 39 of the matching run (addresses from the export; roles inferred). */
int fx_static_register_instance(void *key, void *record);   /* 0x181668: copies the 0x5c-byte record in as the next instance (key stored at +0x78); 1 when the table (20) is full, else 0 (verified) */
extern void *fx_static_built_pipeline AT(0x410080);          /* the finished growth pipeline, kept by fx_static_pipeline_build (verified: its store; role inferred) */
struct ModelInstance;
int fx_static_node_instance(struct ModelInstance *instance, RwMatrix **matrix_out);   /* 0x1817e0: the growth pipeline's instance callback (the export's name; its body is model_instance_setup's after the growth step) */
int fx_static_node_render(struct ModelInstance *instance);            /* 0x181e10: material callback slot 5 of the growth effect's node; takes the instance in a0 and returns 1 (verified: the words) */
void *fx_static_pipeline_make(void);                         /* 0x182f98: creates and locks a pipeline, builds the growth node in it; 0 on failure (verified shape) */
void *fx_static_pipeline_build(void *locked);                /* 0x182d48: builds both nodes of the growth pipeline and returns it, 0 on failure; its argument is ignored (verified: fx_static_pipeline_make passes one) */
void *fx_static_attach(void *material, void *record);          /* 0x181618: registers the material, and when that gave 0 sets its pipeline word (+0x6c) to the growth pipeline; returns the material (verified) */
int fx_static_pipeline_create(void);                         /* 0x1815b8: makes the growth pipeline and keeps it; 1 when it could not be made, else 0 (verified) */

#endif
