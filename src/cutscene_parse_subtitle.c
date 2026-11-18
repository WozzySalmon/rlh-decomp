/* cutscene_parse_subtitle 0x161128: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * byte's shift is split from its sign extension by an identity asm, putting the space constant between them).
 * Parses "<spaces><number><spaces>text" and stores a pointer to the text in the
 * subtitle table at that number (no bounds check; verified). */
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
    asm("" : "=r"(t) : "0"(t)); /* nudge: keep the shift and the sign extension in separate RTL insns */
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
