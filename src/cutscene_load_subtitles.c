/* cutscene_load_subtitles 0x161248: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 56 words, original
 * 56; the ',' and the loaded character swap v0 and v1; 2026-11-20: was a forced match, its register pin dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: the -1 written through a word view of the global (the
 * original stores sw -1) and ',' pinned to v0, which nothing else gave.
 * Clears the subtitle table, then parses every language text line that starts "Cutscene,". */
#include "cutscene.h"
#include "text.h"

void cutscene_load_subtitles(void)
{
    int count, i, j;
    int comma;

    *(int *)&cutscene_current_actor = -1;   /* the original stores a word -1 here, so the global is an int, not a
                                             * pointer: written through a word view of it (inferred from the sw) */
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
            comma = ',';
            if (*text == comma) {
                cutscene_parse_subtitle(text + 1);
                break;
            }
            key++;
        }
    }
}
