/* wave_pool_init 0x1863c8: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 29 words, original 29; the loop temp (next record) gets a2 where the original has a3, and because of that the ring_wave_model base gets v0 instead of a2, so the float constant and the clump load are scheduled in a different order).
 * At level load: the free list starts at the first of ten 0x80-byte wave records and the active list is empty; the records are linked in order (prev 0, next the following one, the last one's next 0); then the ring-wave model is taken from model record 707's clump (the 0xc0-byte records at 0x3650c0), stored, and given its effects pipeline data (colour 0x80808080, amount 0.03) by a tail call to actor_fx_pipeline_set (verified words; the roles of the amount and colour are inferred). */
#include "bolt.h"
#include "anim.h"
#include "ammo.h"

void wave_pool_init(void)
{
    void *model;
    WaveRing *next;
    WaveRing *ring;
    int i;

    ring = (WaveRing *)&wave_system;
    wave_system.free = ring;
    wave_system.active = 0;
    i = 8;
    do {
        next = (WaveRing *)((char *)ring + 0x80);   /* the record is 0x80 bytes; WaveRing stops at 0x78 */
        ring->prev = 0;
        ring->next = next;
        ring = next;
    } while (--i >= 0);
    model = model_records[707].clump;
    ring->next = 0;
    ring->prev = 0;
    ring_wave_model = model;
    actor_fx_pipeline_set(model, 0.03f, 0x80808080);
}
