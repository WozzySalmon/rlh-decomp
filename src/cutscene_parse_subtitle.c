/* cutscene_parse_subtitle 0x161128: parses "<spaces><number><spaces>text" and stores a pointer to the text in the
 * subtitle table at that number (no bounds check; verified). */
#include "cutscene.h"

void cutscene_parse_subtitle(char *line)
{
    char buf[16];
    int n;
    char c;

    buf[0] = ' ';
    buf[1] = ' ';
    buf[2] = ' ';
    buf[3] = ' ';
    if (*line == ' ') {
        do
            line++;
        while (*line == ' ');
    }
    n = 0;
    c = *line;
    if (c != ' ') {
        char next;
        do {
            buf[n] = c;
            line++;
            next = *line;
            c = next;
            n++;
        } while (next != ' ');
    }
    sscanf(buf, "%d", &n);   /* the buffer is not terminated: it stops at the space after the number (verified) */
    if (*line == ' ') {
        do
            line++;
        while (*line == ' ');
    }
    cutscene_subtitles[n] = line;
}
