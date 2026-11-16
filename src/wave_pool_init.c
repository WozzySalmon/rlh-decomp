/* wave_pool_init 0x1863c8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * At level load: the free list starts at the first of ten 0x80-byte wave records and the active list is empty; the records are linked in order (prev 0, next the following one, the last one's next 0); then the ring-wave model is taken from model record 707's clump (the 0xc0-byte records at 0x3650c0), stored, and given its effects pipeline data (colour 0x80808080, amount 0.03) by a tail call to actor_fx_pipeline_set (verified words; the roles of the amount and colour are inferred). */
#include "bolt.h"
#include "anim.h"
#include "ammo.h"

void wave_pool_init(void)
{
    void *model;
    char *model_slot;   /* ring_wave_model's address, built from `system` between the last record's two
                           stores: that gives the loop's temporary the original's register (decomp-permuter,
                           2026-11-10) */
    WaveRing *next;
    WaveRing *ring;
    int i;
    WaveSystem *system;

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
    system = &wave_system;
    ring->prev = 0;
    model_slot = (char *)system + 0x508;   /* ring_wave_model (bolt.h) */
    *(void **)model_slot = model;
    actor_fx_pipeline_set(model, 0.03f, 0x80808080);
}
