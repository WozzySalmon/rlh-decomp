/* ammo_contact 0x14f818: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Contact handler of a projectile: when it touched an actor (other) whose class_flags (+0x104) lack bit 0x20 and
 * the projectile's own flags (+0x08) have 0x10000000, it replaces its record's behaviour flags (AmmoRecord.flags,
 * actor +0x1ac) with 0x40000000 (verified from the words; the handler's registration and meaning inferred). */
#include "ammo.h"

void ammo_contact(Actor *ammo, Actor *other)
{
    AmmoRecord *r = (AmmoRecord *)(ACTOR_DATA(ammo));

    if (other == 0)
        return;
    if (other->class_flags & 0x20)
        return;
    if (!(ammo->flags & 0x10000000))
        return;
    r->flags = 0x40000000;
}
