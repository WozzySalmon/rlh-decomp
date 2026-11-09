/* fx_static.h: the growth effect's registered instances (biogrowth): up to 20 records of 0x7c bytes at 0x313318, 0x313cc8 counts them. Offsets from the disassembly (verified); roles from the port's biogrowth.md (inferred). */
#ifndef FX_STATIC_H
#define FX_STATIC_H
#include "rlh.h"
#include "renderware.h"

typedef struct FxStaticInstance {
    char unknown_00[0x78];
    void *key;                   /* +0x78 the atomic the record belongs to (verified: fx_static_find_instance) */
} FxStaticInstance;
extern FxStaticInstance fx_static_instances[20] AT(0x313318);
extern int fx_static_count AT(0x313cc8);

FxStaticInstance *fx_static_find_instance(void *key);   /* 0x181790: the record keyed by key, 0 when none */

/* Batch 39 of the matching run (addresses from the export; roles inferred). */
int fx_static_register_instance(void *key, void *record);   /* 0x181668: copies the 0x5c-byte record in as the next instance (key stored at +0x78); 1 when the table (20) is full, else 0 (verified) */
extern void *fx_static_built_pipeline AT(0x410080);          /* the finished growth pipeline, kept by fx_static_pipeline_build (verified: its store; role inferred) */
void fx_static_node_instance(void);                           /* 0x1817e0: the growth pipeline's instance callback (the export's name) */
void fx_static_node_render(void);                             /* 0x181e10: material callback slot 5 of the growth effect's node (the export's name) */
void *fx_static_pipeline_make(void);                         /* 0x182f98: creates and locks a pipeline, builds the growth node in it; 0 on failure (verified shape) */
void *fx_static_pipeline_build(void *locked);                /* 0x182d48: builds both nodes of the growth pipeline and returns it, 0 on failure; its argument is ignored (verified: fx_static_pipeline_make passes one) */
void *fx_static_attach(void *material, void *record);          /* 0x181618: registers the material, and when that gave 0 sets its pipeline word (+0x6c) to the growth pipeline; returns the material (verified) */
int fx_static_pipeline_create(void);                         /* 0x1815b8: makes the growth pipeline and keeps it; 1 when it could not be made, else 0 (verified) */

#endif
