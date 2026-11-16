/* npc_arm_on_first_update_alt 0x1319b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The same for the second armed kind (verified: disassembly, roles inferred): damage 5, fire setting 119, scale word 0.5; the gun's
 * owner is not set. */
#include "npc.h"
#include "actor_kind.h"
#include "creature.h"
#include "actor_create.h"
#include "attach.h"
#include "system.h"

void npc_arm_on_first_update_alt(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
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
        data.word_20 = 32639;
        data.word_24 = 10;
        data.damage = 5;
        data.word_30 = 1;
        data.word_34 = 100.0f;
        data.word_40 = 0.5f;
        data.word_44 = 1;
        data.word_48 = 1;
        data.fire_setting = 119;
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        at = (RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (RwV3d *)((char *)actor + 0x60));
        gun = actor_create(KIND_WEAPON, 306, pos, at, &data, (int)actor, 0);
        *(Actor **)(d + 0x74) = gun;
        actor->update = npc_update;
        *(int *)(d + 0x6c) = gun->type;
    }
    npc_update(actor);
}
