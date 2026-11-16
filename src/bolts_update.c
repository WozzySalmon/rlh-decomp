/* bolts_update 0x186098: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since age is read into a
 * local before the compare, the unlink goes through bolt->prev_link directly, and the generation is cleared last).
 * Ages every active bolt by the step and returns those whose age has reached their life to the free list; returns
 * 0. */
#include "bolt.h"

int bolts_update(float step)
{
    Bolt *bolt;
    Bolt *next;
    float age;

    for (bolt = bolt_pool.active; bolt != 0; bolt = next) {
        next = bolt->next;
        bolt_advance_timer(bolt, step);
        /* nudge: the age is read into a local before the compare (the original loads age, then life) */
        age = bolt->age;
        if (bolt->life <= age) {
            *bolt->prev_link = bolt->next;
            if (bolt->next != 0)
                bolt->next->prev_link = bolt->prev_link;
            bolt->next = bolt_pool.free;
            bolt_pool.free = bolt;
            bolt->prev_link = 0;
            bolt->generation = 0;
        }
    }
    return 0;
}
