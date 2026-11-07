/* player_run_pending_actions 0x139d48: runs the player's pending script action list; when it ends, leaves state 0xc for 1 or 0x29 and runs the path node's actions. */
#include "script.h"
#include "player.h"
#include "path.h"

void player_run_pending_actions(Player *p)
{
    void *script = p->script;
    Actor *result;

    result = (Actor *)script_run_actions(&p->actor, script, p->script_count, p->script_flags, &p->script_cursor);
    if (result != &p->actor && script == p->script) {
        p->script = 0;
        if (p->state == PLAYER_SCRIPTED) {
            if (p->path_state == -1) {
                p->state = PLAYER_IDLE;
            } else {
                p->state = 0x29;
                if (result == 0 && (p->script_flags & 1))
                    path_node_run_actions(&p->actor, (PathNode *)p->path_node);
            }
        }
    }
}
