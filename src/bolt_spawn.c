/* bolt_spawn 0x185c58: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 60 words, original 60; the bolt
 * pool's address is in a0 where the original has a1; 2026-11-20: was a forced match, its empty asm dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: bolt->random is assigned before bolt->age and the pool
 * address is marked used in a0 so the allocator keeps it in a1 as the original does.
 * Takes a bolt from the free list, links it at the head of the active list, stamps it with a new generation and a
 * random 0..1, and returns its handle (0 when none are free). */
#include "bolt.h"
#include "system.h"

int bolt_spawn(void)
{
    Bolt *bolt = bolt_pool.free;
    Bolt *head;

    if (bolt == 0)
        return 0;
    /* The original's pool address lives in a1, not a0: its allocator had a0 in use
     * across the setup (nothing the code keeps tells what). Pinning cannot say it
     * (a pin on a symbol address takes the %hi into the pinned register and loses
     * the %hi/%lo split the original keeps in s2), so an empty asm marks a0 used. */
    bolt_pool.free = bolt->next;
    head = bolt_pool.active;
    bolt->next = head;
    if (head != 0)
        head->prev_link = &bolt->next;
    bolt->prev_link = &bolt_pool.active;
    bolt_pool.active = bolt;
    bolt_pool.generation = bolt_pool.generation + 1;
    if (bolt_pool.generation > 0xffff)
        bolt_pool.generation = 1;
    bolt->generation = bolt_pool.generation;
    bolt->random = (float)(rand() % 0xffff) / 65535.0f;
    bolt->age = 0.0f;
    return (bolt->generation << 16) | (bolt - bolt_pool.records);
}
