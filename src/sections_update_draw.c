/* sections_update_draw 0x1e9698: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The world sections' update and draw for one pass. Sets render states 10 and 11. When the draw's enable word is
 * set, it walks sections 29 down to 0: a section hidden by a portal swap (SECTION_SWAPPED) is skipped; a section
 * not loaded yet is requested: a kept one (SECTION_KEEP) starts a stream read when none is in flight and skips the
 * load, and otherwise a needed one (SECTION_NEEDED) is loaded with section_request_load (and, if that leaves it
 * unloaded, stream-read and loaded again); a needed section is then drawn additively (section_render_additive) and
 * loses SECTION_NEEDED; every section visited gets SECTION_UNNEEDED. When nothing was drawn and the base-world
 * word is set, the base world (section 31) is drawn instead (verified: the words; the two words' roles inferred
 * from these uses). */
#include "world.h"
#include "renderware.h"
#include "script_actions.h"

OWN(0x410958, int sections_draw_enabled);    /* gp-0x6618: nonzero: the section draw runs (inferred; read
                                                here and in sections_prepare_draw only) */
OWN(0x41095c, int base_world_draw_enabled);  /* gp-0x6614: nonzero: the base world is drawn when no section
                                                was (inferred; read here only) */


void sections_update_draw(void)
{
    int section;
    int drawn = 0;

    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    if (sections_draw_enabled) {
        section = WORLD_SECTIONS - 1;
        do {
            /* the offset is added to the table's address (not the reverse), as the original's addu has it */
            WorldSection *s = (WorldSection *)(section * sizeof(WorldSection) + (int)world_sections);

            if (!(s->flags & SECTION_SWAPPED)) {
                if (s->loaded == 0) {
                    if ((s->flags & SECTION_KEEP) && !section_stream_load_pending()) {
                        section_request_stream_load(section);
                    } else if (world_sections[section].flags & SECTION_NEEDED) {
                        section_request_load(section);
                        if (world_sections[section].loaded == 0) {
                            section_request_stream_load(section);
                            section_request_load(section);
                        }
                    }
                }
                if (world_sections[section].flags & SECTION_NEEDED) {
                    section_render_additive(section);
                    drawn = 1;
                    world_sections[section].flags &= ~SECTION_NEEDED;
                }
                world_sections[section].flags |= SECTION_UNNEEDED;
            }
            section--;
        } while (section != -1);
    }
    if (!drawn && base_world_draw_enabled)
        section_render_additive(WORLD_BASE);
}
