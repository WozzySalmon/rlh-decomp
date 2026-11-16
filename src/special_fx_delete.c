/* special_fx_delete 0x1d42e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Releases the eight effect-entry slots a special-fx actor holds, in the order the words give (slots 6, 4, 5, 7,
 * 0, 1, 2, 3; the last is a tail call) (verified from the words). */
#include "special_fx.h"

void special_fx_delete(Actor *actor)
{
    SpecialFxData *d = SPECIAL_FX(actor);

    special_fx_slot_release(d->slot[6]);
    special_fx_slot_release(d->slot[4]);
    special_fx_slot_release(d->slot[5]);
    special_fx_slot_release(d->slot[7]);
    special_fx_slot_release(d->slot[0]);
    special_fx_slot_release(d->slot[1]);
    special_fx_slot_release(d->slot[2]);
    special_fx_slot_release(d->slot[3]);
}
