/* language_get 0x1eb5e8: the number of text lines loaded (the word at 0x4109dc). */
#include "text.h"
#include "cutscene.h"

int language_get(void)
{
    return text_line_count;
}
