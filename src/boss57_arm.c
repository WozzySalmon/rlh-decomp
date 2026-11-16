/* boss57_arm 0x108030: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Boss 0x57 makes the gun-fire actor (kind 12, 306) it fires with, at its attach point (or its own position and
 * axes), with damage 75 and fire setting 127, keeps it in boss57_weapon and makes itself its owner (verified: the
 * stores and calls). */
#include "creature_update.h"
#include "actor_kind.h"
#include "system.h"

void boss57_arm(Creature *creature)
{
    GunFireData gun_data;
    float *extra = (float *)&gun_data;   /* words +0x38 and +0x3c, which GunFireData leaves unnamed */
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
    gun = actor_create(KIND_WEAPON, 306, pos, at, &gun_data, (int)creature, 0);
    /* The 4-byte memcpy, not `boss57_weapon = gun`: with a plain assignment
     * sched1 sinks the global store below the owner store and the epilogue
     * loads; the original has it first (verified: the words). */
    memcpy(&boss57_weapon, &gun, sizeof(gun));
    gun->owner = (Actor *)creature;
}
