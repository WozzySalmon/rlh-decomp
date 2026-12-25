/* player_init_tuning_tables 0x136700: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the
 * twelve records are filled by one inline setter, and the last two words are computed from the walk, run and turn
 * values instead of written as constants).
 * Fills the character stat records at 0x412940-0x412c3f (the MoveProfile layout of move_profile.h; 12 records of
 * 0x40 bytes, the ones npc_type_table points at) with their boot values, a static initialiser like
 * move_set_profile (verified from the disassembly: stores only; roles of the records open). Records 11 down to 3
 * get one set (health 100, walk 0.0446667, run 0.249, turn 6, view_angle 90.0), records 2 and 1 another (health 30,
 * walk 0.0333333, run 0.0666667, turn 6, view_angle 0.0), and the default record 0 (npc_default_type_record) is zero
 * but for its 1.0s. As in move_set_profile, the word at +0xc is the walk step unless 0.0 >= 1e-6 (the original
 * compares through the soft-float routine). */
#include "move_profile.h"
#include "npc.h"

/* One record's values. field_38 and field_3c are the walk and run steps times 360 / turn (verified: in single
 * precision these give the original's stored words exactly, 2.68, 14.94, 2.0000002 and 4.0000005, and the
 * default record's turn of 0 gives its 0 / 0, a NaN; the meaning is inferred: the distance walked or run while
 * turning a full circle). The store order is the original's (verified: the words). */
static __inline__ void profile_set(MoveProfile *p, int health, float walk, float run, float turn, float f20)
{
    float again = 0.0f;   /* the +0xc word's own value, 0; below 1e-6 it takes the walk step (role open) */

    p->max_health = health;
    p->armor = 0;
    p->walk_step = walk;
    p->run_step = run;
    p->turn_rate = turn;
    p->near_range = 0;
    p->alarm_radius = 0;
    p->far_range = 0;
    p->view_angle = f20;
    p->reaction_rate_frames = 0;
    p->reaction_slide_frames = 0;
    p->reaction_rate = 1.0f;
    p->knockback_scale = 1.0f;
    p->walk_step_again = ((double)again < 1e-6) ? walk : again;
    p->walk_arc = walk * 360.0f / turn;
    p->run_arc = run * 360.0f / turn;
}

void player_init_tuning_tables(void)
{
    profile_set(&npc_type_record_11, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_10, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_9, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_8, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_7, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_6, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_5, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_4, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_3, 100, 0.044666667f, 0.249f, 6.0f, 90.0f);
    profile_set(&npc_type_record_2, 30, 0.033333335f, 0.06666667f, 6.0f, 0.0f);
    profile_set(&npc_type_record_1, 30, 0.033333335f, 0.06666667f, 6.0f, 0.0f);
    profile_set((MoveProfile *)npc_default_type_record, 0, 0.0f, 0.0f, 0.0f, 0.0f);
}
