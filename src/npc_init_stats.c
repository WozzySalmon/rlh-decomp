/* npc_init_stats 0x130f58: byte for byte the original's (match_check.py: MATCH, 2026-11-16, each value is read into its own local and the record groups are separated by empty asm statements, and the register pins ($3, $f1, $8, $7, $5) are the original's).
 * Copies a character's stat fields from its type
 * record (floats and one word) and its spawn record into the stat block at
 * actor +0x268, and sets the 16-bit health at +0x26c. Field meanings open.
 * Each value is read into its own local first, and the groups are separated by empty asm statements:
 * that is what makes the compiler emit the original's order (each record's loads before the stores they
 * feed, the zero-cost statements stop the scheduler moving loads across them).
 * The register pins ($3 the stat block, $f1/$8/$7/$5 the four later values) are the original's: without them
 * the allocator reuses v0 for values the original keeps apart. They hold (no call in the function). */
#include "npc.h"

void npc_init_stats(Actor *actor, char *type_record, char *spawn_record)
{
    float f4, f16, f20;
    register float f8 asm("$f1");            /* nudge: the original's run speed is in $f1 */
    int f18;
    register int near asm("$8");             /* nudge: the original's near range is in t0 */
    register unsigned short f02 asm("$7");   /* nudge: the original's field_02 is in a3 */
    register int far asm("$5");              /* nudge: the original's far range is in a1 */
    unsigned short hp, h;
    register NpcStats *s asm("$3");          /* nudge: the original's stat block pointer is in v1 */

    s = ((Npc *)actor)->stats;
    f4 = *(float *)(type_record + 0x04);
    f18 = *(int *)(type_record + 0x18);
    s->walk_speed = f4;
    s->field_18 = f18;
    asm volatile("" ::: "memory");
    f8 = *(float *)(type_record + 0x08);
    near = *(int *)(spawn_record + 0x2c);
    s->run_speed = f8;
    asm volatile("" ::: "memory");
    f16 = *(float *)(type_record + 0x10);
    s->turn_rate = f16;
    asm volatile("" ::: "memory");
    hp = *(unsigned short *)(spawn_record + 0x18);
    f20 = *(float *)(spawn_record + 0x20);
    s->start_health = hp;
    asm volatile("" ::: "memory");
    f02 = *(unsigned short *)(spawn_record + 0x1c);
    s->near_range = near;
    s->field_02 = f02;
    asm volatile("" ::: "memory");
    far = *(int *)(spawn_record + 0x30);
    s->field_20 = f20;
    s->far_range = far;
    asm volatile("" ::: "memory");
    h = *(unsigned short *)(spawn_record + 0x14);
    *(unsigned short *)((char *)actor + 0x26c) = h;
}
