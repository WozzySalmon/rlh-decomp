/* creature_type_records_init 0x125140: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * The boot constructor of the 17 creature type records (0x40 bytes each, from creature_default_type_record up):
 * one inlined initialiser per record, written from record 16 down to 0 (verified from the words). Per record, in
 * this order (the original's, verified from the stores): hit points and armour (the declaration overrides them),
 * walk, run, turn, three ints, a float, the +0x24 and +0x2c shorts, the two +0x28 and +0x30 floats, the alternate
 * walk speed (the walk speed unless a nonzero alternate is given: a compare against 1e-6 done in double through
 * __extendsfdf2 and the library compare, not folded by the game's compiler; verified), and the two arcs walk * 360
 * / turn and run * 360 / turn (a division by the turn, so 0 / 0 for the all-zero records; verified from the
 * div.s). Then a 32-pass loop of four nops, which is part of the original (inferred: a delay; its asm nops are not
 * the original's instructions pasted): the pass count counts down first in the loop body (verified). Only record 3
 * has an alternate walk speed (0.17966667). */
#include "creature.h"

/* The 17 records, from the default (0x411ed0) up; the constructor writes them from 16 down to 0 (verified). */
#define RECORDS ((CreatureTypeRecord *)creature_default_type_record)

static inline void type_record_init(CreatureTypeRecord *r, short hit_points, short armour, float walk, float run,
    float turn, int a14, int a18, int a1c, float a20, short a24, float a28, short a2c, float a30, float alt)
{
    r->max_hit_points = hit_points;
    r->armour = armour;
    r->walk = walk;
    r->run = run;
    r->turn = turn;
    r->unknown_14 = a14;
    r->alarm_radius = a18;
    r->unknown_1c = a1c;
    r->unknown_20 = a20;
    r->reaction_rate_frames = a24;
    r->reaction_slide_frames = a2c;
    r->reaction_rate = a28;
    r->knockback_scale = a30;
    r->walk_alt = alt < 0.000001 ? walk : alt;
    r->walk_arc = walk * 360.0f / turn;
    r->run_arc = run * 360.0f / turn;
}

void creature_type_records_init(void)
{
    int i;

    type_record_init(&RECORDS[16], 100, 45, 0.044666667f, 0.249f, 6.0f, 60, 30, 10, 90.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[15], 25, 200, 0.044666667f, 0.28233334f, 6.0f, 15, 20, 10, 60.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[14], 50, 0, 0.044666667f, 0.249f, 6.0f, 10, 300, 10, 120.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[13], 450, 40, 0.044666667f, 0.249f, 6.0f, 10, 300, 10, 120.0f, 3, 2.5f, 7, 1.0f, 0.0f);
    type_record_init(&RECORDS[12], 25, 200, 0.044666667f, 0.28233334f, 6.0f, 15, 20, 10, 60.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[11], 0, 0, 0.033333335f, 0.06666667f, 6.0f, 0, 0, 0, 0.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[10], 100, 30, 0.044666667f, 0.249f, 6.0f, 15, 30, 10, 90.0f, 1, 1.0f, 30, 2.0f, 0.0f);
    type_record_init(&RECORDS[9], 100, 30, 0.033333335f, 0.06666667f, 6.0f, 15, 30, 10, 90.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[8], 100, 50, 0.044666667f, 0.249f, 6.0f, 80, 100, 30, 90.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[7], 100, 10, 0.044666667f, 0.249f, 6.0f, 25, 30, 25, 90.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[6], 0, 0, 0.0f, 0.0f, 6.0f, 0, 0, 0, 0.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[5], 180, 35, 0.044666667f, 0.249f, 6.0f, 15, 10, 20, 100.0f, 40, 1.0f, 7, 1.0f, 0.0f);
    type_record_init(&RECORDS[4], 0, 0, 0.033333335f, 0.06666667f, 0.0f, 0, 0, 0, 0.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[3], 200, 50, 0.044666667f, 0.249f, 6.0f, 100, 0, 10, 120.0f, 0, 1.0f, 0, 1.0f, 0.17966667f);
    type_record_init(&RECORDS[2], 0, 0, 0.044666667f, 0.249f, 6.0f, 0, 0, 0, 0.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[1], 100, 0, 0.044666667f, 0.249f, 6.0f, 0, 0, 0, 90.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    type_record_init(&RECORDS[0], 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0, 1.0f, 0, 1.0f, 0.0f);
    i = 31;
    do {
        i--;
        asm volatile("nop");
        asm volatile("nop");
        asm volatile("nop");
        asm volatile("nop");
    } while (i != -1);
}
