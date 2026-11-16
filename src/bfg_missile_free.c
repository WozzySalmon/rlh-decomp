/* bfg_missile_free 0x105100: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Free hook of a BFG missile (actor +0xcc): when its owner (+0xa0) is the BFG (kind 0x4a) lowers the BFG's
 * missiles-in-flight count, then frees the projectile as any ammo (a tail call of ammo_release) (verified:
 * disassembly). */
#include "bfg.h"
#include "actor_kind.h"
#include "ammo.h"

void bfg_missile_free(Actor *missile)
{
    Actor *owner = missile->owner;

    if (owner && owner->kind == KIND_BFG) {
        BfgData *d = BFG(owner);

        d->missiles_in_flight--;
    }
    ammo_release(missile);
}
