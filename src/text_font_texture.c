/* text_font_texture 0x1b1050: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Which font texture holds a glyph: the constant 25 for every glyph, so the
 * argument is never read (verified from the words: `jr ra` with
 * `addiu v0,zero,25`). */
#include "text.h"

int text_font_texture(int glyph)
{
    return 25;
}
