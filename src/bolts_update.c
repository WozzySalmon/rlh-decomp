/* bolts_update 0x186098: ages every active bolt by the step and returns those whose age has reached their life to the free list; returns 0. */
#include "bolt.h"

int bolts_update(float step)
{
    Bolt *bolt;
    Bolt *next;

    for (bolt = bolt_pool.active; bolt != 0; bolt = next) {
        next = bolt->next;
        bolt_advance_timer(bolt, step);
        if (bolt->life <= bolt->age) {
            Bolt **link = bolt->prev_link;
            *link = bolt->next;
            if (bolt->next != 0)
                bolt->next->prev_link = link;
            bolt->generation = 0;
            bolt->next = bolt_pool.free;
            bolt_pool.free = bolt;
            bolt->prev_link = 0;
        }
    }
    return 0;
}
