/* player_init_tuning_tables 0x136700: UNCHECKED (match_check.py: NO MATCH, 175 words differ, ours 606 words,
 * original 606; the default record's 0.0/0.0 and its two stores now match, but each block's store of field_28
 * (+0x28) is still scheduled next to +0x30 where the original keeps it last (in the __extendsfdf2 call's delay
 * slot, which ours fills with +0x2c), and the record pointers come out rotated s0,s2,s1,... where the original's
 * are s0,s1,s0,... (the first block's constants land in f1,f2,f0 instead of f0,f1,f2)).
 * Fills the character stat records at 0x412940-0x412c3f (the MoveProfile layout of move_profile.h; 12 records of
 * 0x40 bytes, the ones npc_type_table points at) with their boot values, a static initialiser like
 * move_set_profile (verified from the disassembly: stores only; roles of the records open). Records 11 down to 3
 * get one set (health 100, walk 0.0446667, run 0.249, turn 6, field_20 90.0, steps 2.68 and 14.94), records 2 and
 * 1 another (health 30, walk 0.0333333, run 0.0666667, 2.0 and 4.0), and the default record 0
 * (npc_default_type_record) is zero but for its 1.0s and a 0.0 / 0.0 (a NaN) in the last two words. As in
 * move_set_profile, the word at +0xc is the walk step unless 0.0 >= 1e-6 (the original compares through the
 * soft-float routine). Each block's last two stores (+0x38, +0x3c) are written after the next block's variables,
 * as the original schedules them. */
#include "move_profile.h"
#include "npc.h"

void player_init_tuning_tables(void)
{
    MoveProfile *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10, *p11;

    p11 = &npc_type_record_11;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p11->max_health = 100;
        p11->run_step = 0.249f;
        p11->turn_rate = 6.0f;
        p11->field_20 = 90.0f;
        p11->field_30 = 1.0f;
        p11->armor = 0;
        p11->walk_step = walk;
        p11->field_14 = 0;
        p11->field_18 = 0;
        p11->field_1c = 0;
        p11->field_24 = 0;
        p11->field_2c = 0;
        p11->field_28 = 1.0f;
        p11->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p10 = &npc_type_record_10;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p11->field_38 = 2.68f;
        p11->field_3c = 14.94f;
        p10->max_health = 100;
        p10->run_step = 0.249f;
        p10->turn_rate = 6.0f;
        p10->field_20 = 90.0f;
        p10->field_30 = 1.0f;
        p10->armor = 0;
        p10->walk_step = walk;
        p10->field_14 = 0;
        p10->field_18 = 0;
        p10->field_1c = 0;
        p10->field_24 = 0;
        p10->field_2c = 0;
        p10->field_28 = 1.0f;
        p10->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p9 = &npc_type_record_9;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p10->field_38 = 2.68f;
        p10->field_3c = 14.94f;
        p9->max_health = 100;
        p9->run_step = 0.249f;
        p9->turn_rate = 6.0f;
        p9->field_20 = 90.0f;
        p9->field_30 = 1.0f;
        p9->armor = 0;
        p9->walk_step = walk;
        p9->field_14 = 0;
        p9->field_18 = 0;
        p9->field_1c = 0;
        p9->field_24 = 0;
        p9->field_2c = 0;
        p9->field_28 = 1.0f;
        p9->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p8 = &npc_type_record_8;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p9->field_38 = 2.68f;
        p9->field_3c = 14.94f;
        p8->max_health = 100;
        p8->run_step = 0.249f;
        p8->turn_rate = 6.0f;
        p8->field_20 = 90.0f;
        p8->field_30 = 1.0f;
        p8->armor = 0;
        p8->walk_step = walk;
        p8->field_14 = 0;
        p8->field_18 = 0;
        p8->field_1c = 0;
        p8->field_24 = 0;
        p8->field_2c = 0;
        p8->field_28 = 1.0f;
        p8->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p7 = &npc_type_record_7;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p8->field_38 = 2.68f;
        p8->field_3c = 14.94f;
        p7->max_health = 100;
        p7->run_step = 0.249f;
        p7->turn_rate = 6.0f;
        p7->field_20 = 90.0f;
        p7->field_30 = 1.0f;
        p7->armor = 0;
        p7->walk_step = walk;
        p7->field_14 = 0;
        p7->field_18 = 0;
        p7->field_1c = 0;
        p7->field_24 = 0;
        p7->field_2c = 0;
        p7->field_28 = 1.0f;
        p7->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p6 = &npc_type_record_6;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p7->field_38 = 2.68f;
        p7->field_3c = 14.94f;
        p6->max_health = 100;
        p6->run_step = 0.249f;
        p6->turn_rate = 6.0f;
        p6->field_20 = 90.0f;
        p6->field_30 = 1.0f;
        p6->armor = 0;
        p6->walk_step = walk;
        p6->field_14 = 0;
        p6->field_18 = 0;
        p6->field_1c = 0;
        p6->field_24 = 0;
        p6->field_2c = 0;
        p6->field_28 = 1.0f;
        p6->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p5 = &npc_type_record_5;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p6->field_38 = 2.68f;
        p6->field_3c = 14.94f;
        p5->max_health = 100;
        p5->run_step = 0.249f;
        p5->turn_rate = 6.0f;
        p5->field_20 = 90.0f;
        p5->field_30 = 1.0f;
        p5->armor = 0;
        p5->walk_step = walk;
        p5->field_14 = 0;
        p5->field_18 = 0;
        p5->field_1c = 0;
        p5->field_24 = 0;
        p5->field_2c = 0;
        p5->field_28 = 1.0f;
        p5->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p4 = &npc_type_record_4;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p5->field_38 = 2.68f;
        p5->field_3c = 14.94f;
        p4->max_health = 100;
        p4->run_step = 0.249f;
        p4->turn_rate = 6.0f;
        p4->field_20 = 90.0f;
        p4->field_30 = 1.0f;
        p4->armor = 0;
        p4->walk_step = walk;
        p4->field_14 = 0;
        p4->field_18 = 0;
        p4->field_1c = 0;
        p4->field_24 = 0;
        p4->field_2c = 0;
        p4->field_28 = 1.0f;
        p4->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p3 = &npc_type_record_3;
    {
        float walk = 0.044666667f;
        float zero = 0.0f;
        p4->field_38 = 2.68f;
        p4->field_3c = 14.94f;
        p3->max_health = 100;
        p3->run_step = 0.249f;
        p3->turn_rate = 6.0f;
        p3->field_20 = 90.0f;
        p3->field_30 = 1.0f;
        p3->armor = 0;
        p3->walk_step = walk;
        p3->field_14 = 0;
        p3->field_18 = 0;
        p3->field_1c = 0;
        p3->field_24 = 0;
        p3->field_2c = 0;
        p3->field_28 = 1.0f;
        p3->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p2 = &npc_type_record_2;
    {
        float walk = 0.033333335f;
        float zero = 0.0f;
        p3->field_38 = 2.68f;
        p3->field_3c = 14.94f;
        p2->max_health = 30;
        p2->run_step = 0.06666667f;
        p2->turn_rate = 6.0f;
        p2->field_30 = 1.0f;
        p2->armor = 0;
        p2->walk_step = walk;
        p2->field_14 = 0;
        p2->field_18 = 0;
        p2->field_1c = 0;
        p2->field_20 = zero;
        p2->field_24 = 0;
        p2->field_2c = 0;
        p2->field_28 = 1.0f;
        p2->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p1 = &npc_type_record_1;
    {
        float walk = 0.033333335f;
        float zero = 0.0f;
        p2->field_38 = 2.0000002f;
        p2->field_3c = 4.0000005f;
        p1->max_health = 30;
        p1->run_step = 0.06666667f;
        p1->turn_rate = 6.0f;
        p1->field_30 = 1.0f;
        p1->armor = 0;
        p1->walk_step = walk;
        p1->field_14 = 0;
        p1->field_18 = 0;
        p1->field_1c = 0;
        p1->field_20 = zero;
        p1->field_24 = 0;
        p1->field_2c = 0;
        p1->field_28 = 1.0f;
        p1->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p0 = (MoveProfile *)npc_default_type_record;
    {
        float zero = 0.0f;
        p1->field_38 = 2.0000002f;
        p1->field_3c = 4.0000005f;
        p0->max_health = 0;
        p0->field_30 = 1.0f;
        p0->armor = 0;
        p0->walk_step = zero;
        p0->run_step = zero;
        p0->turn_rate = zero;
        p0->field_14 = 0;
        p0->field_18 = 0;
        p0->field_1c = 0;
        p0->field_20 = zero;
        p0->field_24 = 0;
        p0->field_2c = 0;
        p0->field_28 = 1.0f;
        p0->walk_step_again = ((double)zero < 1e-6) ? 0.0f : zero;
        p0->field_3c = p0->field_38 = 0.0f / zero;   /* chained: the original stores +0x3c, then +0x38, from one register */
    }
}
