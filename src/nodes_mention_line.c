/* nodes_mention_line 0x1cbee8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; declared `int`,
 * the return register counted as live at the end and the loop's closing branch was `bnel`, so actor_update.h now
 * says `void`).
 * For message 0x88 runs actions_mention_line over the script actions of every path node, with the line `data` and
 * the answer slot `reply` (verified from the words). actions_mention_line really takes six arguments (reply in t1;
 * its prototype in trigger.h has five), so it is called through a cast. */
#include "actor_update.h"
#include "path.h"
#include "trigger.h"

OWN(0x410594, PathNodeTable *path_nodes);   /* path.h names it */

void nodes_mention_line(Actor *sender, int message, int data, void *reply)
{
    unsigned int i;
    PathNode *node;

    if (path_nodes != 0) {
        if (message == 0x88) {
            if (path_nodes->count != 0) {
                i = 0;
                do {
                    node = path_nodes->nodes[i++];
                    ((void (*)(void *, int, Actor *, int, int, void *))actions_mention_line)(node->actions, node->action_count, sender, message, data, reply);
                } while (i < path_nodes->count);
            }
        }
    }
}
