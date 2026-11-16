/* screen08_draw 0x16f158: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draw for screen 8: clears the view, then draws the frontend debug text (a tail call) (verified from the words;
 * role inferred). */
#include "screen.h"
#include "ui_draw.h"

void screen08_draw(void)
{
    view_clear();
    frontend_debug_text_draw();
}
