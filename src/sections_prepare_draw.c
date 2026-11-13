/* sections_prepare_draw 0x1e9630: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Sets the render states the section draw uses (states 7, 19 and 5; what they mean is
 * open) and, when the draw's enable word is set and the game camera is inside a section, marks the sections visible
 * from it (verified: the words; the word's role inferred from this use and sections_update_draw's). */
#include "world.h"
#include "camera.h"
#include "renderware.h"

OWN(0x410958, int sections_draw_enabled);   /* gp-0x6618: nonzero: the section draw runs (inferred; read here and in sections_update_draw only) */

void sections_prepare_draw(void)
{
    int section;

    RwRenderStateSet(7, 2);
    RwRenderStateSet(19, 1);
    RwRenderStateSet(5, 1);
    if (sections_draw_enabled) {
        section = camera_section(&game_camera);
        if (section != -1)
            sections_mark_visible(section);
    }
}
