/* boss57_arm 0x108030: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 65 words, original 65; every instruction is the original's but the store of the weapon into boss57_weapon: the original puts it before the store of the owner, ours schedules it last, after the epilogue loads). Boss 0x57 makes the gun-fire actor (kind 12, 306) it fires with, at its attach point (or its own position and axes), with damage 75 and fire setting 127, keeps it in boss57_weapon and makes itself its owner (verified: the stores and calls). */
#include "creature_update.h"
#include "system.h"

void boss57_arm(Creature *creature)
{
    GunFireData gun_data;
    float *extra = (float *)&gun_data;   /* words +0x38 and +0x3c, which GunFireData leaves unnamed */
    RwV3d *pos;
    RwMatrix *at;

    memset(&gun_data, 0, 256);
    gun_data.word_00 = 0;
    gun_data.word_0c = 306;
    gun_data.word_04 = -1;
    gun_data.word_1c = 32;
    gun_data.word_20 = 32639;
    gun_data.word_24 = 1;
    gun_data.damage = 75;
    gun_data.word_30 = 0;
    gun_data.word_34 = 100.0f;
    gun_data.word_40 = 0;
    gun_data.word_44 = 1;
    gun_data.word_48 = 1;
    gun_data.fire_setting = 127;
    extra[14] = 1.0f;
    extra[15] = 1.0f;
    pos = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    at = (RwMatrix *)(creature->attach ? path_point_position(creature->attach) : (RwV3d *)((char *)creature + 0x60));
    boss57_weapon = actor_create(12, 306, pos, at, &gun_data, (int)creature, 0);
    boss57_weapon->owner = (Actor *)creature;
}
