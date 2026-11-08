/* wave_add_far_alt 0x186b28: matching trial (CLOSE 10-of-66 differ, length 64 vs 66, 2026-11-08). Takes a shockwave ring from the free list,
 * initialises it from the 128-byte template record that precedes the wave system, copies the caller's
 * 64-byte matrix into it at +0x30, zeroes progress and prev, and pushes it on the front of the active list. */
#include "bolt.h"

typedef struct WaveRingFull {
    float progress;                  /* +0x00 */
    char data[0x2c];
    char matrix[0x40];               /* +0x30 RwMatrix */
    struct WaveRingFull *prev;       /* +0x70 */
    void *next;       /* +0x74 */
    int pad_78[2];
    long align8[0];
} WaveRingFull;

typedef struct WaveSystemFull {
    char unknown_00[0x500];
    WaveRingFull *free;              /* +0x500 */
    WaveRingFull *active;            /* +0x504 */
} WaveSystemFull;

extern WaveRingFull wave_ring_template AT(0x314070);
extern WaveSystemFull wave_system_full AT(0x3140f0);

void wave_add_far_alt(RwMatrix *m)
{
    WaveRingFull *ring = wave_system_full.free;

    if (ring == 0)
        return;
    wave_system_full.free = ring->next;
    *ring = wave_ring_template;
    *(RwMatrix *)ring->matrix = *m;
    ring->prev = 0;
    ring->progress = 0;
    ring->next = wave_system_full.active;
    if (wave_system_full.active != 0)
        wave_system_full.active->prev = ring;
    wave_system_full.active = ring;
}
