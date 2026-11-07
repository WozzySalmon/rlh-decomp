/* npc_init_stats 0x130f58: copies a character's stat fields from its type
 * record (floats and one word) and its spawn record into the stat block at
 * actor +0x268, and sets the 16-bit health at +0x26c. Field meanings open. */
#include "npc.h"

void npc_init_stats(Actor *actor, char *type_record, char *spawn_record)
{
    NpcStats *s = ((Npc *)actor)->stats;

    s->walk_speed = *(float *)(type_record + 0x04);
    s->field_18 = *(int *)(type_record + 0x18);
    s->run_speed = *(float *)(type_record + 0x08);
    s->turn_rate = *(float *)(type_record + 0x10);
    s->start_health = *(unsigned short *)(spawn_record + 0x18);
    s->near_range = *(int *)(spawn_record + 0x2c);
    s->field_02 = *(unsigned short *)(spawn_record + 0x1c);
    s->field_20 = *(float *)(spawn_record + 0x20);
    s->far_range = *(int *)(spawn_record + 0x30);
    *(unsigned short *)((char *)actor + 0x26c) = *(unsigned short *)(spawn_record + 0x14);
}
