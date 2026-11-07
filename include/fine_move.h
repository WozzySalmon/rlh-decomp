/* fine_move.h: the switch for the fine (stick-turn) move, shared by player.h and npc.h. */
#ifndef FINE_MOVE_H
#define FINE_MOVE_H
#include "rlh.h"
extern int player_fine_move_enabled AT(0x40f7b8);   /* nonzero: player_aim_input lets player_fine_move turn him; npc_remote_input sets a remote-controlled character's move state from the stick bits (open) */
#endif
