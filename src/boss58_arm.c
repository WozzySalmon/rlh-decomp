/* boss58_arm 0x1096a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09). Boss 0x58 makes the
 * gun-fire actor (kind 12, 306) it fires with, at its attach point (or its own position and axes), with damage 75
 * and fire setting 123, keeps it in boss58_weapon and makes itself its owner (verified: the stores and calls).
 * The gun reaches boss58_weapon as a 4-byte block copy, not a plain assignment: a plain assignment's store is
 * scheduled after the epilogue loads, the block copy's comes before the owner store as the original's does
 * (verified: both, by compiling them; the original's source is unknown). */
#include "creature_update.h"
#include "actor_kind.h"
#include "system.h"

OWN(0x40f59c, Actor *boss58_weapon);

void boss58_arm(Creature *creature)
{
    GunFireData gun_data;
    RwV3d *pos;
    RwMatrix *at;
    Actor *gun;

    memset(&gun_data, 0, 256);
    gun_data.word_00 = 0;
    gun_data.word_0c = 306;
    gun_data.word_04 = -1;
    gun_data.word_1c = 32;
    gun_data.word_20 = 32639;
    gun_data.word_24 = 1;
    gun_data.word_30 = 0;
    gun_data.word_34 = 100.0f;
    gun_data.word_40 = 0;
    gun_data.word_44 = 1;
    gun_data.word_48 = 1;
    gun_data.fire_setting = 123;
    gun_data.damage = 75;
    pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));
    gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
    memcpy(&boss58_weapon, &gun, sizeof(gun));
    gun->owner = (Actor *)creature;
}
