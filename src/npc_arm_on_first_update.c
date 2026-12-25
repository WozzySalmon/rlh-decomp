/* npc_arm_on_first_update 0x131860: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * First update of an armed character (flag 2 of Actor.flags; verified: disassembly, roles inferred): creates a gun-fire actor (kind 12,
 * 306) from a 256-byte data block (damage 75, fire setting 120, three more words at +0xa0, +0xac, +0xb4), holds it as the weapon
 * (data +0x74, held type +0x6c from its type), makes it owned by the character, installs npc_update as the update hook and runs it. */
#include "npc.h"
#include "actor_kind.h"
#include "creature.h"
#include "actor_create.h"
#include "attach.h"
#include "system.h"

/* The tail of the character's data block that this function writes (offsets from the actor: held_type +0x1d4, weapon +0x1dc; Npc has both) as a struct based on the data block, as the original reaches them (verified). */
typedef struct NpcDataTail {
    char unknown_00[0x6c];       /* +0x00..+0x6b the character's earlier words (npc.h); this function does not touch
                                  * them through this view (verified) */
    int held_type;               /* +0x6c */
    char unknown_70[0x04];       /* +0x70 the watched actor (Npc.variant_hold); not touched here (verified) */
    Actor *weapon;               /* +0x74 */
} NpcDataTail;

void npc_arm_on_first_update(Actor *actor)
{
    NpcDataTail *d = (NpcDataTail *)(ACTOR_DATA(actor));
    GunFireData data;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    if (actor->flags & 2) {
        memset(&data, 0, 256);
        data.kind = 306;
        data.model = 0;
        data.section = -1;
        data.mode_flags = 32;
        data.tint = 0xffff;
        data.ammo = 10;
        data.damage = 75;
        data.hit_kind = 1;
        data.lock_range = 100.0f;
        data.fire_rate = 20.0f;
        data.capacity = 1;
        data.burst_limit = 1;
        data.fire_setting = 120;
        data.fire_sound = 315;
        data.hit_sound = 402;
        data.creature_hit_sound = 405;
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        at = (RwMatrix *)(actor->attach ? path_point_position(actor->attach) : &((Actor *)actor)->right);
        gun = actor_create(KIND_WEAPON, 306, pos, at, &data, (int)actor, 0);
        d->weapon = gun;
        ACTOR_OWNER(gun) = actor;
        actor->update = npc_update;
        d->held_type = d->weapon->type;
    }
    npc_update(actor);
}
