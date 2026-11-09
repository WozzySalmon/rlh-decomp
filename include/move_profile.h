/* move_profile.h: the two movement profiles at 0x2b5e30 (the player's) and 0x2b5e70 (characters' and some
 * props'), 0x40 bytes each: laid out as the ActorArmor template actors copy to +0x268 (the port's
 * function-map.md, actor_init; ActorArmor stops at +0x30, this has the words after). Filled at boot by
 * move_set_profile (a static initialiser; verified: no callers). */
#ifndef MOVE_PROFILE_H
#define MOVE_PROFILE_H
#include "rlh.h"
#include "actor.h"

typedef struct MoveProfile {
    short max_health;            /* +0x00 100 for the player, 1 for the second (verified store) */
    short armor;                 /* +0x02 0 (verified store) */
    float walk_step;             /* +0x04 0.0446667, units per update (verified; the port's notes) */
    float run_step;              /* +0x08 0.1673 for the player, 0.249 for the second (verified store) */
    float walk_step_again;       /* +0x0c the walk step when 0.0 is below 1e-6, else 0.0 (verified: the code; role open) */
    float turn_rate;             /* +0x10 6.0 degrees per update (the port's notes) */
    int field_14;                /* +0x14 100 for the player, 0 for the second (verified store; role open) */
    int field_18;                /* +0x18 0 (verified store) */
    int field_1c;                /* +0x1c 0 (verified store) */
    float field_20;              /* +0x20 120.0 for the player, 0.0 for the second (verified store; role open) */
    unsigned short field_24;     /* +0x24 0 (verified store) */
    char unknown_26[0x02];
    float field_28;              /* +0x28 1.0 (verified store) */
    unsigned short field_2c;     /* +0x2c 0 (verified store) */
    char unknown_2e[0x02];
    float field_30;              /* +0x30 1.0 (verified store) */
    char unknown_34[0x04];       /* +0x34 not written (open) */
    float field_38;              /* +0x38 2.68 (verified store; role open) */
    float field_3c;              /* +0x3c 10.04 for the player, 14.94 for the second (verified store; role open) */
} MoveProfile;
extern MoveProfile move_profiles[2] AT(0x2b5e30);

/* The character stat records npc_type_table points at: 0x40 bytes each from 0x412940 (npc_default_type_record, index 0), filled by player_init_tuning_tables in the MoveProfile layout (verified stores). */
extern MoveProfile npc_type_record_1 AT(0x412980);   /* the character stat record of index 1 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_2 AT(0x4129c0);   /* the character stat record of index 2 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_3 AT(0x412a00);   /* the character stat record of index 3 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_4 AT(0x412a40);   /* the character stat record of index 4 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_5 AT(0x412a80);   /* the character stat record of index 5 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_6 AT(0x412ac0);   /* the character stat record of index 6 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_7 AT(0x412b00);   /* the character stat record of index 7 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_8 AT(0x412b40);   /* the character stat record of index 8 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_9 AT(0x412b80);   /* the character stat record of index 9 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_10 AT(0x412bc0);   /* the character stat record of index 10 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */
extern MoveProfile npc_type_record_11 AT(0x412c00);   /* the character stat record of index 11 from the default at 0x412940; set by player_init_tuning_tables (verified store; use via npc_type_table) */

void move_set_profile(void);   /* 0x126a00 */

#endif
