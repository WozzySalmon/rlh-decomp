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
    char unknown_00[0x6c];
    int held_type;               /* +0x6c */
    char unknown_70[0x04];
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
        data.word_0c = 306;
        data.word_00 = 0;
        data.word_04 = -1;
        data.word_1c = 32;
        data.word_20 = 0xffff;
        data.word_24 = 10;
        data.damage = 75;
        data.word_30 = 1;
        data.word_34 = 100.0f;
        data.word_40 = 20.0f;
        data.word_44 = 1;
        data.word_48 = 1;
        data.fire_setting = 120;
        data.word_a0 = 315;
        *(int *)((char *)&data + 0xac) = 402;
        *(int *)((char *)&data + 0xb4) = 405;
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        at = (RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (RwV3d *)((char *)actor + 0x60));
        gun = actor_create(KIND_WEAPON, 306, pos, at, &data, (int)actor, 0);
        d->weapon = gun;
        ACTOR_OWNER(gun) = actor;
        actor->update = npc_update;
        d->held_type = d->weapon->type;
    }
    npc_update(actor);
}
