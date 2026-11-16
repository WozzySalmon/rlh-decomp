/* message_box_matrix_init 0x17b160: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/message_box_matrix_init.c)).
 * Resets the message box model's matrix, then scale 1.2 and position (0.07, 0, -0.44) (verified). */
#include "message_box.h"

void message_box_matrix_init(void)
{
    float x;

    matrix_identity(&message_box.matrix);
    x = 0.07f;   /* nudge: from a variable, for the original's order */
    message_box.matrix.pos.z = -0.44f;
    message_box.matrix.pos.x = x;
    message_box.matrix.right.x = 1.2f;
    message_box.matrix.up.y = 1.2f;
    message_box.matrix.pos.y = 0;
    message_box.matrix.at.z = 1.2f;
}
