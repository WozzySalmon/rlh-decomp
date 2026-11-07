/* path_actions_serialize 0x1cbd30: saves or loads the run state word
 * (+0x04) of every script action of every path node, in node order;
 * returns the bytes used (verified). */
#include "path.h"

int path_actions_serialize(int mode, char *buffer)
{
    char *start = buffer;
    unsigned int i;
    int j;

    if (path_nodes && path_nodes->count) {
        for (i = 0; i < path_nodes->count; i++) {
            PathNode *node = path_nodes->nodes[i];
            char *action = node->actions;

            for (j = 0; j < node->action_count; j++) {
                buffer += serialize_u32(action + 4, buffer, mode);
                action += 0x84;
            }
        }
    }
    return buffer - start;
}
