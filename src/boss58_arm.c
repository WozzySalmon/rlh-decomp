/* boss58_arm 0x1096a0: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 60 words, original 60; every instruction is the original's but the store of the gun into boss58_weapon: the original puts it before the store of the owner, ours schedules it last, after the epilogue loads). Boss 0x58 makes the gun-fire actor (kind 12, 306) it fires with, at its attach point (or its own position and axes), with damage 75 and fire setting 123, keeps it in boss58_weapon (an int here; it holds the gun) and makes itself its owner (verified: the stores and calls; the global is a gun actor despite its name here). */
#include "creature_update.h"
#include "system.h"

OWN(0x40f59c, Actor *boss58_weapon);

void boss58_arm(Creature *creature)
{
    GunFireData gun_data;
    RwV3d *pos;
    RwMatrix *at;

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
    boss58_weapon = actor_create(12, 306, pos, at, &gun_data, (int)creature, 0);
    boss58_weapon->owner = (Actor *)creature;
}
