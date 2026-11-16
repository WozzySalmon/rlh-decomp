/* fx_static_register_instance 0x181668: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers a growth effect: when the table (20 records of 0x7c bytes) has room, copies the 0x5c-byte input record into the next one, copies the input's phase_start vector (+0x10) to the record's copy (+0x5c), stores the key at +0x78, sets the record's +0x68 and +0x70 from the input's gloss and highlight offset starts (+0x30 and +0x4c) and clears +0x6c and +0x74, and returns 0; returns 1 when the table is full (verified from the words; roles open). */
#include "fx_static.h"

/* The record's layout as this function writes it (offsets verified; roles open). */
typedef struct FxStaticSource {
    struct { int w[8]; } a;      /* +0x00 copied as one piece of 32 bytes */
    struct { int w[2]; } b;      /* +0x20 8 bytes */
    struct { int w[6]; } c;      /* +0x28 24 bytes */
    struct { int w[7]; } e;      /* +0x40 28 bytes */
} FxStaticSource;
typedef struct FxStaticRecord {
    FxStaticSource source;       /* +0x00 the input, copied whole */
    RwV3d copy;                  /* +0x5c a copy of the vector at +0x10 */
    float from_30;               /* +0x68 the float at +0x30 */
    int clear_6c;                /* +0x6c 0 */
    float from_4c;               /* +0x70 the float at +0x4c */
    int clear_74;                /* +0x74 0 */
    void *key;                   /* +0x78 */
} FxStaticRecord;

int fx_static_register_instance(void *key, void *record)
{
    FxStaticInstance *table = fx_static_instances;
    int *count = (int *)(table + 20);   /* the count sits right after the table (0x313cc8) */
    FxStaticRecord *d;
    FxStaticSource *in = record;

    if (*count >= 20)
        return 1;
    d = (FxStaticRecord *)&table[(*count)++];
    d->source.a = in->a;
    d->source.b = in->b;
    d->source.c = in->c;
    d->source.e = in->e;
    d->copy = ((FxStaticInstance *)d)->phase_start;
    d->key = key;
    d->from_30 = ((FxStaticInstance *)d)->gloss_offset_start_x;
    d->from_4c = ((FxStaticInstance *)d)->highlight_offset_start_x;
    d->clear_74 = 0;
    d->clear_6c = 0;
    return 0;
}
