/* npc_init_stats 0x130f58: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Copies a character's stat fields from its type record (floats and one word) and its spawn record into the stat
 * block at actor +0x268, and sets the 16-bit health at +0x26c (verified; field meanings open). Reading the three
 * halfword values through the spawn record's int fields (as declared on Npc) instead of unsigned short casts lets
 * GCC schedule the loads and stores in the original's order and registers without barriers or temps. */
#include "npc.h"

void npc_init_stats(Actor *actor, char *type_record, char *spawn_record)
{
    NpcStats *s = ((Npc *)actor)->stats;

    s->walk_speed = ((ActorArmor *)type_record)->walk_speed;
    s->alarm_radius = ((ActorArmor *)type_record)->alarm_radius;
    s->run_speed = ((ActorArmor *)type_record)->run_speed;
    s->turn_rate = ((ActorArmor *)type_record)->turn_rate;
    s->start_health = DATA_OWNER(Npc, spawn_record)->max_health;
    s->armor = DATA_OWNER(Npc, spawn_record)->armor_value;
    s->near_range = DATA_OWNER(Npc, spawn_record)->near_range;
    s->far_range = DATA_OWNER(Npc, spawn_record)->far_range;
    s->view_angle = DATA_OWNER(Npc, spawn_record)->view_angle;
    ((Npc *)actor)->health = DATA_OWNER(Npc, spawn_record)->spawn_health;
}
