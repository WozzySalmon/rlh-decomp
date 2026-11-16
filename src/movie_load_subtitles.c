/* movie_load_subtitles 0x161590: UNCHECKED (match_check.py: NO MATCH, 14 words differ, ours 67 words, original 67;
 * the tail's schedule: the original lowers -1, the table base and the `slt` before adding the index and keeps both
 * stores to the end, where ours computes the whole address first and stores the `.last` word earlier)
 * Loads the subtitles of a movie (verified: disassembly): walks the language text lines, and for each that
 * starts with "<movie>," (at most 25 characters of the name compared) parses the rest with
 * subtitle_parse_times into the next movie_subtitles record. Marks the last record parsed (`last` = 1;
 * with none parsed that is record -1, as the original does), sets the current subtitle to the first (0, or -1
 * with none) and the subtitle scale to 0.75. */
#include "cutscene.h"

OWN(0x40fb50, int movie_subtitle_current);

void movie_load_subtitles(const char *movie)
{
    int count;
    int i;
    int j;
    int last = -1;

    count = language_get();
    if (count != 0) {
        for (i = 1; i < count + 1; i++) {
            const char *key = movie;
            char *text = inner_thought_find(i);

            for (j = 0; j < 25; j++) {
                if (*text != *key)
                    break;
                text++;
                key++;
                if (*text == ',') {
                    last++;
                    subtitle_parse_times(text + 1, last);
                    break;
                }
            }
        }
    }
    movie_subtitles[last].last = 1;
    movie_subtitle_current = (last > -1) ? 0 : -1;
    movie_subtitle_set_scale(0.75f, 0.75f);
}
