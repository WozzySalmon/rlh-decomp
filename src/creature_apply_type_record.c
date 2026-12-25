/* creature_apply_type_record 0x11e180: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it
 * copies through the real field types, as npc_init_stats does: the shorts are the low halves of whole words).
 * Fills the creature's armour record from a type record (words +0x04..+0x30) and the data block's words, and sets
 * its health from the data block's +0x14. */
#include "creature.h"

/* The same copying as npc_init_stats's, with the creature's extra fields. */
void creature_apply_type_record(Creature *creature, char *record, void *data)
{
    ActorArmor *a = creature->armor;

    a->walk_speed = ((ActorArmor *)record)->walk_speed;
    a->reaction_slide_frames = ((ActorArmor *)record)->reaction_slide_frames;
    a->alarm_radius = ((ActorArmor *)record)->alarm_radius;
    a->run_speed = ((ActorArmor *)record)->run_speed;
    a->turn_rate = ((ActorArmor *)record)->turn_rate;
    a->knockback_scale = ((ActorArmor *)record)->knockback_scale;
    a->reaction_rate_frames = ((ActorArmor *)record)->reaction_rate_frames;
    a->reaction_rate = ((ActorArmor *)record)->reaction_rate;
    a->max_health = DATA_OWNER(Creature, data)->max_health;
    a->armor = DATA_OWNER(Creature, data)->armor_value;
    a->near_range = DATA_OWNER(Creature, data)->near_range;
    a->far_range = DATA_OWNER(Creature, data)->far_range;
    a->view_angle = DATA_OWNER(Creature, data)->view_angle;
    creature->health = DATA_OWNER(Creature, data)->spawn_health;
}
