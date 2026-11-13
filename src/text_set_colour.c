/* text_set_colour 0x1b1058: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Sets the current text colour from a 4-byte colour record, or to the default
 * colour at 0x410420 when given null. The current colour is this file's own
 * gp-relative global (verified: the original reaches it with `addiu gp,-27480`
 * = 0x410418, and text_layout_lines does too); the null arm copies the default
 * through a stack record first (verified from the words: the lwl/lwr, swl/swr
 * pairs), the other arm copies straight from the caller's record. */
#include "ui_draw.h"

OWN(0x410418, TextColour text_current_colour);

void text_set_colour(const unsigned char *colour)
{
    TextColour local;

    if (colour == 0) {
        local = text_default_colour;
        text_current_colour = local;
    } else {
        text_current_colour = *(const TextColour *)colour;
    }
}
