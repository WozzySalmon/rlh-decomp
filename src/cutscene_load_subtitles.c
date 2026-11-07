/* cutscene_load_subtitles 0x161248: clears the subtitle table, then parses every language text line that starts "Cutscene,". */
#include "cutscene.h"
#include "text.h"

void cutscene_load_subtitles(void)
{
    int count, i, j;

    cutscene_current_actor = (void *)-1;
    cutscene_audio_index = 0;
    memset(cutscene_subtitles, 0, 8000);
    count = language_get();   /* the number of text lines */
    if (count == 0)
        return;
    for (i = 1; i < count + 1; i++) {
        const char *key = "Cutscene";
        char *text = inner_thought_find(i);

        for (j = 0; j < 25; j++) {
            if (*text != *key)
                break;
            text++;
            if (*text == ',') {
                cutscene_parse_subtitle(text + 1);
                break;
            }
            key++;
        }
    }
}
