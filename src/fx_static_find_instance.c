/* fx_static_find_instance 0x181790: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the count and
 * key pointer share a2 with two empty asm barriers keeping the preheader moves in the original's order).
 * The registered growth-effect record whose key is the given atomic, or 0
 * (verified). */
#include "fx_static.h"

FxStaticInstance *fx_static_find_instance(void *key)
{
    FxStaticInstance *table = fx_static_instances;
    /* nudge: the original keeps the count in a2 until the loop bound is copied. */
    register int count asm("$6") = *(int *)(table + 20);
    int limit;
    FxStaticInstance *inst;
    /* nudge: the key pointer reuses a2 after the count dies; there is no call here. */
    register void **kp asm("$6");
    int i;

    if (count > 0) {
        i = 0;
        /* nudge: these barriers keep the three independent preheader moves in order. */
        asm volatile("");
        inst = table;
        asm volatile("");
        limit = count;
        kp = (void **)((char *)inst + 120);
        do {
            if (*kp == key)
                return inst;
            inst++;
            kp = (void **)((char *)kp + 124);
            i++;
        } while (i < limit);
    }
    return 0;
}
