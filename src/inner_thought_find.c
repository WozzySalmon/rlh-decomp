/* inner_thought_find 0x1eb5a0: the text of the line whose id is `id` (first word of its record), or 0 if there is none. */
#include "text.h"
#include "cutscene.h"

char *inner_thought_find(int id)
{
    TextLine *line = text_lines;
    int i;

    if (line == 0)
        return 0;
    for (i = 0; i < text_line_count; i++, line++)
        if (line->id == id)
            return line->text;
    return 0;
}
