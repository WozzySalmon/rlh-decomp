/* merge_item_init 0x12a030: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the original's
 * tail jump is a void function's sibling call, where an int-returning one gets a frame and a jal).
 * A merge item starts up like any item. The four words after the jump are
 * dead (the export's range runs past the function); void keeps the sibling
 * call, which leaves item_init's value in v0 as before. */
#include "item.h"

void merge_item_init(Actor *actor)
{
    item_init(actor);
}
