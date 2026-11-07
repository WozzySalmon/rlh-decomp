/* script_resolve_label 0x1c7760: where a goto to `label` lands. With the
 * controlled actor dead (+0x26c, a short, not above 0) the answer is
 * `count` (the end); label -1 gives `fallback`; otherwise the index after
 * the first label action (id 4) with that number, or `fallback` if none
 * (verified). */
#include "script.h"

int script_resolve_label(int fallback, int label, ScriptAction *actions, int count)
{
    int i = 0;

    if (OFS(controlled_actor, short, 0x26c) <= 0)
        return count;
    if (label == -1)
        return fallback;
    while (i < count) {
        ScriptAction *a = &actions[i];
        i++;
        if (a->id == SCRIPT_ACTION_LABEL && a->label == label) {
            fallback = i;
            break;
        }
    }
    return fallback;
}
