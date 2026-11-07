/* bolt_spawn 0x185c58: takes a bolt from the free list, links it at the head of the active list, stamps it with a new generation and a random 0..1, and returns its handle (0 when none are free). */
#include "bolt.h"
#include "system.h"

int bolt_spawn(void)
{
    Bolt *bolt = bolt_pool.free;
    Bolt *head;

    if (bolt == 0)
        return 0;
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
    bolt->age = 0.0f;
    bolt->random = (float)(rand() % 0xffff) / 65535.0f;
    return (bolt->generation << 16) | (bolt - bolt_pool.records);
}
