/* movie_subtitle_font_free 0x161d28: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees one slot of the subtitle font table (verified: disassembly): if the slot is closed prints "Font ID(%i) not
 * open" and returns -1; else, if it holds glyphs, frees the second buffer hung off them at +8192 (when there is one)
 * and the glyph table, clears the slot's pointer, and returns 0. */
#include "movie.h"
#include "movie_subtitle.h"
#include "save.h"
#include "system.h"

int movie_subtitle_font_free(int font)
{
    SubtitleFont *slot;

    if (movie_subtitle_fonts[font].closed != 0) {
        printf("Font ID(%i) not open\n", font);
        return -1;
    }
    slot = &movie_subtitle_fonts[font];
    if (slot->glyphs == 0)
        return 0;
    if (slot->glyphs->kerning != 0)
        mem_free_tracked(slot->glyphs->kerning);
    mem_free_tracked(slot->glyphs);
    slot->glyphs = 0;
    return 0;
}
