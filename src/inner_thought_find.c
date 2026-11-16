/* inner_thought_find 0x1eb5a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the array form
 * text_lines[i] in a plain for loop, which gives the strength-reduced pointer the original has, and the two
 * globals declared OWN: the original reaches them gp-relative, so they are this file's own small data).
 * The text of the line whose id is `id` (its record's word at +0x08), or 0 if there is none. */
#include "text.h"
#include "cutscene.h"

/* the file's own gp-relative data (text.h names them) */
OWN(0x4109ac, TextLine *text_lines);
OWN(0x4109dc, int text_line_count);

char *inner_thought_find(int id)
{
    int i;

    if (text_lines != 0) {
        for (i = 0; i < text_line_count; i++)
            if (text_lines[i].id == id)
                return text_lines[i].text;
    }
    return 0;
}
