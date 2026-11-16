/* language_get 0x1eb5e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The number of text lines loaded (the word at 0x4109dc). */
#include "text.h"
#include "cutscene.h"

int language_get(void)
{
    return text_line_count;
}
