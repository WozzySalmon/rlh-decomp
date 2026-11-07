/* npc_init_stats 0x130f58: copies a character's stat fields from its type
 * record (floats and one word) and its spawn record into the stat block at
 * actor +0x268, and sets the 16-bit health at +0x26c. Field meanings open. */
#include "gameplay.h"

typedef struct NpcStatBlock {
    unsigned short from_spawn_18;   /* +0x00 spawn +0x18 (verified copy) */
    unsigned short from_spawn_1c;   /* +0x02 spawn +0x1c */
    float from_type_04;             /* +0x04 type +0x04 */
    float from_type_08;             /* +0x08 type +0x08 */
    char unknown_0c[0x04];
    float from_type_10;             /* +0x10 type +0x10 */
    int from_spawn_2c;              /* +0x14 spawn +0x2c */
    int from_type_18;               /* +0x18 type +0x18 */
    int from_spawn_30;              /* +0x1c spawn +0x30 */
    float from_spawn_20;            /* +0x20 spawn +0x20 */
} NpcStatBlock;

void npc_init_stats(Actor *actor, char *type_record, char *spawn_record)
{
    NpcStatBlock *s = *(NpcStatBlock **)((char *)actor + 0x268);

    s->from_type_04 = *(float *)(type_record + 0x04);
    s->from_type_18 = *(int *)(type_record + 0x18);
    s->from_type_08 = *(float *)(type_record + 0x08);
    s->from_type_10 = *(float *)(type_record + 0x10);
    s->from_spawn_18 = *(unsigned short *)(spawn_record + 0x18);
    s->from_spawn_2c = *(int *)(spawn_record + 0x2c);
    s->from_spawn_1c = *(unsigned short *)(spawn_record + 0x1c);
    s->from_spawn_20 = *(float *)(spawn_record + 0x20);
    s->from_spawn_30 = *(int *)(spawn_record + 0x30);
    *(unsigned short *)((char *)actor + 0x26c) = *(unsigned short *)(spawn_record + 0x14);
}
