/* player_run_pending_actions 0x139d48: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * pending-actions words read off the data block at p+0x168, with the script store through the block, which gives
 * it the lower callee-saved register as the original's has).
 * Runs the player's pending script action list; when it ends, leaves PLAYER_SCRIPTED for PLAYER_IDLE or
 * PLAYER_FOLLOW_PATH and runs the path
 * node's actions. */
#include "script.h"
#include "player.h"
#include "path.h"

/* The pending-actions words are read off the player's data block at +0x168, as the
 * original does (verified: its data register is p+0x168): +0x24 path_state, +0x4c
 * script, +0x50 script_count, +0x58 script_flags (the Player fields at those offsets).
 * The store of 0 goes through the block too (the original's store is 76(data)); that
 * is what gives the block the lower callee-saved register, as the original's has. */
#define DATA_WORD(data, off) (*(int *)((char *)(data) + (off)))
#define DATA_PTR(data, off)  (*(void **)((char *)(data) + (off)))

void player_run_pending_actions(Player *p)
{
    char *data = (char *)p + 0x168;
    void *script = DATA_PTR(data, 0x4c);
    Actor *result;

    result = (Actor *)script_run_actions(&p->actor, script, DATA_WORD(data, 0x50),
                                         DATA_WORD(data, 0x58), &p->script_cursor);
    if (result != &p->actor && script == DATA_PTR(data, 0x4c)) {
        DATA_PTR(data, 0x4c) = 0;
        if (p->state == PLAYER_SCRIPTED) {
            if (DATA_WORD(data, 0x24) != -1) {
                p->state = PLAYER_FOLLOW_PATH;
                if (result == 0 && (DATA_WORD(data, 0x58) & 1))
                    path_node_run_actions(&p->actor, (PathNode *)p->path_node);
            } else {
                p->state = PLAYER_IDLE;
            }
        }
    }
}
