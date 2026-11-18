/* movie_load_subtitles 0x161590: byte for byte the original's (match_check.py: MATCH, 2026-11-17, a local record
 * view stores the +12 word through a pointer-typed field, giving the store its own alias set and the original's
 * tail schedule).
 * Loads the subtitles of a movie (verified: disassembly): walks the language text lines, and for each that
 * starts with "<movie>," (at most 25 characters of the name compared) parses the rest with
 * subtitle_parse_times into the next movie_subtitles record. Marks the last record parsed (`last` = 1;
 * with none parsed that is record -1, as the original does), sets the current subtitle to the first (0, or -1
 * with none) and the subtitle scale to 0.75. */
#include "cutscene.h"
/* A view of the 16-byte subtitle records that gives the +12 word a pointer alias
 * set. That is what makes the original's tail schedule; the bits stored are the
 * same int 1 as MovieSubtitle.last (verified: match_check.py). */
typedef struct SubtitleRowView {
    char before_last[12];
    void *last;
} SubtitleRowView;

typedef struct SubtitleTableView {
    SubtitleRowView rows[1];
} SubtitleTableView;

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
    ((SubtitleTableView *)movie_subtitles)->rows[last].last = (void *)1;
    movie_subtitle_current = (last > -1) ? 0 : -1;
    movie_subtitle_set_scale(0.75f, 0.75f);
}
