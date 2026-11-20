/* npc_init_stats 0x130f58: UNCHECKED (match_check.py: NO MATCH, 20 words differ, ours 22 words, original 22;
 * without the pins and barriers GCC picks other registers for the stat block, the run speed and two of the copied
 * fields, and its scheduler reorders the loads and stores (plain field-to-field copies in 70 orders are as far
 * off); 2026-11-20: was a forced match, its four register pins and four empty asms dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: each value is read into its own local, the record groups are separated by
 * empty asm statements, and four pins keep the original's registers.
 * Copies a character's stat fields from its type
 * record (floats and one word) and its spawn record into the stat block at
 * actor +0x268, and sets the 16-bit health at +0x26c. Field meanings open.
 * Each value is read into its own local first, and the groups are separated by empty asm statements:
 * that is what makes the compiler emit the original's order (each record's loads before the stores they
 * feed, the zero-cost statements stop the scheduler moving loads across them).
 * The pins for $3, $f1, $7 and $5 keep the stat block and three later values in the original's registers;
 * without them the allocator reuses v0. They hold (no call in the function). */
#include "npc.h"

void npc_init_stats(Actor *actor, char *type_record, char *spawn_record)
{
    float f4, f16, f20;
    float f8;
    int f18;
    int near;
    unsigned short f02;
    int far;
    unsigned short hp, h;
    NpcStats *s;

    s = ((Npc *)actor)->stats;
    f4 = ((ActorArmor *)type_record)->field_04;
    f18 = ((ActorArmor *)type_record)->field_18;
    s->walk_speed = f4;
    s->field_18 = f18;
    f8 = ((ActorArmor *)type_record)->field_08;
    near = DATA_OWNER(Npc, spawn_record)->field_194;
    s->run_speed = f8;
    f16 = ((ActorArmor *)type_record)->field_10;
    s->turn_rate = f16;
    hp = *(unsigned short *)&DATA_OWNER(Npc, spawn_record)->field_180;
    f20 = DATA_OWNER(Npc, spawn_record)->sight;
    s->start_health = hp;
    f02 = *(unsigned short *)&DATA_OWNER(Npc, spawn_record)->field_184;
    s->near_range = near;
    s->field_02 = f02;
    far = DATA_OWNER(Npc, spawn_record)->field_198;
    s->field_20 = f20;
    s->far_range = far;
    h = *(unsigned short *)&DATA_OWNER(Npc, spawn_record)->field_17c;
    *(unsigned short *)&((Npc *)actor)->health = h;
}
