/* fx_static.h: the growth effect's registered instances (biogrowth): up to 20 records of 0x7c bytes at 0x313318, 0x313cc8 counts them. Offsets from the disassembly (verified); roles from the port's biogrowth.md (inferred). */
#ifndef FX_STATIC_H
#define FX_STATIC_H
#include "rlh.h"

typedef struct FxStaticInstance {
    char unknown_00[0x78];
    void *key;                   /* +0x78 the atomic the record belongs to (verified: fx_static_find_instance) */
} FxStaticInstance;
extern FxStaticInstance fx_static_instances[20] AT(0x313318);
extern int fx_static_count AT(0x313cc8);

FxStaticInstance *fx_static_find_instance(void *key);   /* 0x181790: the record keyed by key, 0 when none */

#endif
