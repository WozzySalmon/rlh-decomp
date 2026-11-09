/* subtitle_parse_times 0x161458: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Parses a movie subtitle line "<spaces>mm:ss<spaces>text" into movie_subtitles[index] (verified: disassembly;
 * the separators are skipped without being checked): the two minute characters and the two second characters
 * are copied into a two-character buffer and scanned with sscanf (the buffer is not terminated, as in
 * cutscene_parse_subtitle), the text pointer is stored, and the record's `last` word is cleared. */
#include "cutscene.h"

void subtitle_parse_times(char *line, int index)
{
    char buf[16];

    if (*line == ' ') {
        do
            line++;
        while (*line == ' ');
    }
    buf[0] = *line++;
    buf[1] = *line++;
    sscanf(buf, "%d", &movie_subtitles[index].minutes);
    line++;
    buf[0] = *line++;
    buf[1] = *line++;
    sscanf(buf, "%d", &movie_subtitles[index].seconds);
    line++;
    if (*line == ' ') {
        do
            line++;
        while (*line == ' ');
    }
    movie_subtitles[index].text = line;
    movie_subtitles[index].last = 0;
}
