/* player_init_tuning_tables 0x136700: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since block-local record pointers and the chained 1.0 stores set the blocks, register float pins place the constants in the original's registers, and records 2 and 1 put their field_20 store after field_1c).
 * Fills the character stat records at 0x412940-0x412c3f (the MoveProfile layout of move_profile.h; 12 records of 0x40 bytes, the ones npc_type_table points at) with their boot values, a static initialiser like move_set_profile (verified from the disassembly: stores only; roles of the records open). Records 11 down to 3 get one set (health 100, walk 0.0446667, run 0.249, turn 6, field_20 90.0, steps 2.68 and 14.94), records 2 and 1 another (health 30, walk 0.0333333, run 0.0666667, 2.0 and 4.0), and the default record 0 (npc_default_type_record) is zero but for its 1.0s and a 0.0 / 0.0 (a NaN) in the last two words. As in move_set_profile, the word at +0xc is the walk step unless 0.0 >= 1e-6 (the original compares through the soft-float routine). Each block's last two stores (+0x38, +0x3c) are written after the next block's variables, as the original schedules them. */
#include "move_profile.h"
#include "npc.h"

void player_init_tuning_tables(void)
{
    {   /* record 11 */
        MoveProfile *p = &npc_type_record_11;
        float walk = 0.044666667f;
        float zero = 0.0f;
        register float run asm("$f0") = 0.249f;  /* nudge: original constant registers */
        register float turn asm("$f1") = 6.0f;
        p->max_health = 100;
        p->run_step = run;
        p->turn_rate = turn;
        p->field_20 = 90.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 10 */
        MoveProfile *p = &npc_type_record_10;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 9 */
        MoveProfile *p = &npc_type_record_9;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 8 */
        MoveProfile *p = &npc_type_record_8;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 7 */
        MoveProfile *p = &npc_type_record_7;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 6 */
        MoveProfile *p = &npc_type_record_6;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 5 */
        MoveProfile *p = &npc_type_record_5;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 4 */
        MoveProfile *p = &npc_type_record_4;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 3 */
        MoveProfile *p = &npc_type_record_3;
        float walk = 0.044666667f;
        float zero = 0.0f;
        p->max_health = 100;
        { register float run asm("$f1") = 0.249f; p->run_step = run; }  /* nudge: original register */
        { register float turn asm("$f2") = 6.0f; p->turn_rate = turn; }  /* nudge: original register */
        { register float near asm("$f3") = 90.0f; p->field_20 = near; }  /* nudge: original register */
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.68f;
        p->field_3c = 14.94f;
    }
    {   /* record 2 */
        MoveProfile *p = &npc_type_record_2;
        float walk = 0.033333335f;
        float zero = 0.0f;
        p->max_health = 30;
        p->run_step = 0.06666667f;
        p->turn_rate = 6.0f;
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_20 = zero;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.0000002f;
        p->field_3c = 4.0000005f;
    }
    {   /* record 1 */
        MoveProfile *p = &npc_type_record_1;
        float walk = 0.033333335f;
        float zero = 0.0f;
        p->max_health = 30;
        p->run_step = 0.06666667f;
        p->turn_rate = 6.0f;
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_20 = zero;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
        p->field_38 = 2.0000002f;
        p->field_3c = 4.0000005f;
    }
    {   /* record 0, the default (npc_default_type_record) */
        MoveProfile *p = (MoveProfile *)npc_default_type_record;
        float zero = 0.0f;
        p->max_health = 0;
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = zero;
        p->run_step = zero;
        p->turn_rate = zero;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_20 = zero;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_30 = p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? 0.0f : zero;
        p->field_3c = p->field_38 = 0.0f / zero;   /* chained: the original stores +0x3c, then +0x38, from one register */
    }
}
