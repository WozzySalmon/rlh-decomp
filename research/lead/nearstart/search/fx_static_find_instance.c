/* fx_static_find_instance 0x181790: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 19 words, original
 * 19; the count, the bound and the key pointer sit in other argument registers and the loop's preheader moves come
 * in another order; plain for loops over the table are further off; 2026-11-20: was a forced match, its two
 * register pins and two empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the count
 * and key pointer share a2 with two empty asm barriers keeping the preheader moves in the original's order.
 * The registered growth-effect record whose key is the given atomic, or 0
 * (verified). */
#include "fx_static.h"

FxStaticInstance *fx_static_find_instance(void *key)
{
    int count = *(int *)((fx_static_instances) + 20);
    long limit;
    FxStaticInstance *inst;
    void **kp;
    int i;

    if (count > 0) {
        do { i = 0; } while (0);
        inst = (fx_static_instances);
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
