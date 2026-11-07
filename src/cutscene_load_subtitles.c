/* cutscene_load_subtitles 0x161248: clears the subtitle table, then parses every language text line that starts "Cutscene,". */
#include "cutscene.h"

void cutscene_load_subtitles(void)
{
    int count, i, j;

    cutscene_current_actor = (void *)-1;
    cutscene_audio_index = 0;
    memset(cutscene_subtitles, 0, 8000);
    count = language_get();
    if (count == 0)
        return;
    for (i = 1; i < count + 1; i++) {
        const char *key = "Cutscene";
        char *p = inner_thought_find(i);

        for (j = 0; j < 25; j++) {
            if (*p != *key)
                break;
            p++;
            if (*p == ',') {
                cutscene_parse_subtitle(p + 1);
                break;
            }
            key++;
        }
    }
}
