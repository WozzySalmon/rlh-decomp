/* emitter_run_init 0x17e490: takes an emitter record off the free list and zeroes its 0x20 bytes; 0 when none are
 * free. */
#include "effect.h"

EmitterRun *emitter_run_init(void)
{
    EmitterRun *run = effect_system.emitter_free;
    int i;

    if (run == 0)
        return 0;
    effect_system.emitter_free = run->next;
    for (i = 0; i < 2; i++)
        __asm__ __volatile__("sq $0, %0" : "=m"(((char (*)[16])run)[i]));
    return run;
}
