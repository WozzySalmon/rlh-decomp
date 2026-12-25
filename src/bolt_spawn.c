/* bolt_spawn 0x185c58: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 60 words, original 60; four
 * stores around the head test come out in a different order).
 * Written in the natural order (next, its back link, prev_link, active) every instruction is right, but the pool's address
 * is in a0 where the original has a1: one more value lived in a0 there and left no code. Only a pool pointer written back
 * to itself was found to do that, a line that does nothing, so the plain C is kept (the owner, 2026-12-25).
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
    /* Keeping the active-list store above the head test gives the address of
     * bolt_pool to a1, as in the original, with the %hi still kept in s2. */
    bolt_pool.free = bolt->next;
    head = bolt_pool.active;
    bolt_pool.active = bolt;
    if (head != 0)
        head->prev_link = &bolt->next;
    bolt->next = head;
    bolt->prev_link = &bolt_pool.active;
    bolt_pool.generation = bolt_pool.generation + 1;
    if (bolt_pool.generation > 0xffff)
        bolt_pool.generation = 1;
    bolt->generation = bolt_pool.generation;
    bolt->random = (float)(rand() % 0xffff) / 65535.0f;
    bolt->age = 0.0f;
    return (bolt->generation << 16) | (bolt - bolt_pool.records);
}
