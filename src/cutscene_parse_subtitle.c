/* cutscene_parse_subtitle 0x161128: Parses "<spaces><number><spaces>text" and stores a pointer to the text in the
 * subtitle table at that number (no bounds check; verified).
 * Written this way to match: the identity asm between the byte's shift and its sign extension is no longer needed. */
#include "cutscene.h"

void cutscene_parse_subtitle(char *line)
{
    char buf[16];
    int n;
    int c;
    char *spaces = "    ";
    int next;
    int t;
    int spc;                    /* the original loads the space constant beside the sign extension */

    c = *(unsigned char *)line;
    memcpy(buf, spaces, 4);
    if (*line == ' ') {
        do {
            line++;
            c = *(unsigned char *)line;
        } while (*line == ' ');
    }
    c = *(unsigned char *)line;
    t = c << 24;
    spc = ' ';
    n = 0;
    if ((t >> 24) != spc) {
        do {
            buf[n] = c;
            line++;
            next = *line;
            c = next;
            n++;
        } while (next != ' ');
    }
    sscanf(buf, "%d", &n);
    if (*line == ' ') {
        do {
            line++;
        } while (*line == ' ');
    }
    cutscene_subtitles[n] = line;
}
