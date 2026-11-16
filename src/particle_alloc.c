/* particle_alloc 0x17e0f8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the free-list
 * return is the if's else with one shared exit, which keeps the particle in a0 and makes the test a branch-likely
 * one, and the 0x60-byte clear is six 128-bit stores of a zero quad (por and sq) in a while (i--) loop).
 * A particle from the free list; with none free, a pseudo-randomly chosen one of the pool is freed and returned zeroed, and the free list is emptied (verified).
 * The whole 0x60 bytes are zeroed as six 128-bit stores of a zero quad (this compiler builds one with por; verified), and the free-list return shares the function's single exit (the else of the if, not an early return), which is what puts the particle in a0 and makes the test branch-likely (verified). */
#include "effect.h"
#include "system.h"

typedef unsigned int u128 __attribute__((mode(TI)));

Particle *particle_alloc(void)
{
    Particle *p;
    int i, n;
    u128 zero = 0;
    u128 *q;

    p = effect_system.particle_free;
    if (p != 0) {
        effect_system.particle_free = p->next;
    } else {
        particle_random_seed = particle_random_seed * 0x75bcd15 + 0x3ade68b1;
        n = effect_system.particle_count * (particle_random_seed & 0xffff);
        if (n < 0)
            n += 0xffff;
        particle_free(effect_system.particle_pool + (n >> 16));
        p = effect_system.particle_free;
        effect_system.particle_free = 0;
        if (p != 0) {
            q = (u128 *)p;
            i = 6;
            while (i--)
                *q++ = zero;
        }
    }
    return p;
}
